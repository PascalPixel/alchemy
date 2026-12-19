// The battle background, its palette and modes, the camera's zoom and the
// units' highlights.

#include "battle_internal.h"
#include "flags.h"
#include "battle/battle_actor.h"
#include "battle/battle_camera.h"
#include "battle/staging.h"
#include "field/field.h"
#include "window/window.h"

// The bit decoder btBackgroundLoad copies to RAM and runs. It returns the
// source after the last halfword it read.
typedef const Uint8 *(*MODEL_DECODER)(const Uint8 *source, void *destination);

// The zoomed background's BG2CNT for the first 256 picture tiles: a 256 by 256
// affine map in screen block 7, 256 colours, priority 2.
#define BACKGROUND_PLANE_UPPER                                                 \
    (BGCNT_SIZE(1) | BGCNT_SCREEN_BASE(7) | BGCNT_256_COLORS                   \
     | BGCNT_CHAR_BASE(2) | BGCNT_PRIORITY(2))
// The same map, reading the remaining picture tiles from character block 3.
#define BACKGROUND_PLANE_LOWER                                                 \
    (BGCNT_SIZE(1) | BGCNT_SCREEN_BASE(7) | BGCNT_256_COLORS                   \
     | BGCNT_CHAR_BASE(3) | BGCNT_PRIORITY(2))
// BG2's setting on the lines the zoomed picture leaves out: its top lines
// outside the command choice (BACKGROUND_PLANE_HIDDEN_LINES), and those below
// BACKGROUND_PLANE_LINES.
#define BACKGROUND_PLANE_OFF                                                   \
    (BGCNT_WRAP | BGCNT_SCREEN_BASE(BATTLE_BG1_SCREEN_BLOCK)                   \
     | BGCNT_256_COLORS | BGCNT_CHAR_BASE(3) | BGCNT_PRIORITY(2))
// The screen lines the plane covers, 0 to 135, above the status window.
#define BACKGROUND_PLANE_LINES        136
// The plane's top lines, left off except while commands are chosen.
#define BACKGROUND_PLANE_HIDDEN_LINES 16
// The picture's lines that BACKGROUND_PLANE_UPPER reads: its first 256 tiles,
// 32 to a row.
#define BACKGROUND_UPPER_HALF_LINES   64

// A battle background resource: its BATTLE_BACKGROUND_COLORS colours, then its
// packed picture.
#define BACKGROUND_PALETTE_BYTES      (BATTLE_BACKGROUND_COLORS * 2)

// The fixed background's sideways pan in 8.8 pixels while the zoom is below 1;
// from 1 on it moves three 8.8 pixels a step of the camera's yaw, so the
// picture turns with the camera, and is the same when the camera faces the
// party's actions (YAW_PARTY_ACTION).
#define BACKGROUND_PAN_X              Q_8_8(8)

// Darkens the battle background's palette by level steps of a sixtieth; level 0
// restores its saved colours.
void btBackgroundSetPaletteLevel(Sint32 unused, Sint32 level)
{
    BATTLE_STATE   *battle  = RamHeapSlots->battleState;
    Uint16         *palette = battle->palette;
    volatile Uint32 ime;

    IRQ_LOCK(ime);

    if (level == 0)
    {
        slDMAXCopy(palette,
                   (void *)BATTLE_BG_PALETTE,
                   DMA_COPY_HALFWORDS(BATTLE_BACKGROUND_COLORS),
                   REG_DMA3);
    }
    else
    {
        btColorBufferScale(palette,
                           BATTLE_BG_PALETTE,
                           battle->brightness =
                               toFIXED(1) - level * BACKGROUND_LEVEL_STEP,
                           BATTLE_BACKGROUND_COLORS);
    }
    slIRQUnlock(&ime);
}

// Switches the battle background's display mode and rebuilds both its maps. A
// nonzero fade darkens the saved palette by taking fade from each colour
// channel, and BATTLE_BACKGROUND_FADE_RESTORE puts it back undarkened; the
// background's id is not read.
void btBackgroundSetMode(Sint32 mode, Sint32 backgroundId, Sint32 fade)
{
    BATTLE_BACKGROUND_STATE *background = RamHeapSlots->battleBg;

    if (background->mode == BATTLE_BACKGROUND_NONE)
        slSetEvent(btBackgroundShowZoomedPage, EVENT_PASS_VBLANK_FIRST);
    background->mode = mode;

    if (mode == BATTLE_BACKGROUND_FIXED)
        IO_WRITE_QUEUE_PUSH(
            (Uint32)&REG_BG1CNT, BATTLE_BG1CNT, IO_WRITE_HALFWORD);

    // The battle windows' second text palette takes the first sprite palette's
    // colours, over the window's background colour.
    slDMAXCopy((void *)OBJ_PLTT,
               (void *)&BG_PLTT_COLOR(BASIC_COLORS_PALETTE, 0),
               DMA_COPY_HALFWORDS(16),
               REG_DMA3);
    BG_PLTT_COLOR(BASIC_COLORS_PALETTE, TEXT_BACKGROUND_COLOR) =
        BG_PLTT_COLOR(WINDOW_PALETTE, WINDOW_BACKGROUND_COLOR);

    if (fade == BATTLE_BACKGROUND_FADE_RESTORE)
    {
        BATTLE_STATE *battle;
        Uint16       *palette;

        battle  = RamHeapSlots->battleState;
        palette = battle->palette;
        slDMAXCopy(palette,
                   (void *)BATTLE_BG_PALETTE,
                   DMA_COPY_HALFWORDS(BATTLE_BACKGROUND_COLORS),
                   REG_DMA3);
    }
    else if (fade != 0)
    {
        BATTLE_STATE *battle;
        Uint16       *src;
        Uint16       *dest;
        Sint32        i;

        battle = RamHeapSlots->battleState;
        src    = battle->palette;
        dest   = BATTLE_BG_PALETTE;

        for (i = 0; i != BATTLE_BACKGROUND_COLORS; i++)
        {
            Sint32 red   = RGB_RED(src[i]);
            Sint32 green = RGB_GREEN(src[i]);
            Sint32 blue  = RGB_BLUE(src[i]);

            if (red > fade)
                red -= fade;
            else
                red = 0;
            if (green > fade)
                green -= fade;
            else
                green = 0;
            if (blue > fade)
                blue -= fade;
            else
                blue = 0;
            dest[i] = RGB(red, green, blue);
        }
    }
    btTransitionBuildAffineTilemap((void *)BG_SCREEN_BLOCK(7));
    btTransitionBuildFlatTilemap(
        (void *)BG_SCREEN_BLOCK(BATTLE_BG1_SCREEN_BLOCK));
}

// Allocates the zoomed background's scanline state.
void btBackgroundInit(void)
{
    void *block = slHeapSlotAllocateEWRAM(HEAP_SLOT_BATTLE_SCANLINES,
                                          sizeof(BATTLE_AFFINE_HDMA));
    BATTLE_BACKGROUND_STATE *background = RamHeapSlots->battleBg;

    IWRAM_FILL_WORDS(block, sizeof(BATTLE_AFFINE_HDMA), 0);
    background->mode = BATTLE_BACKGROUND_NONE;
}

// Frees the zoomed background's scanline state.
void btBackgroundFree(void)
{
    slHeapSlotRelease(HEAP_SLOT_BATTLE_SCANLINES);
}

// Loads a battle background: its picture decoded into BG VRAM, its palette
// darkened by level steps of 1/60 (none when level is negative), its tile table
// and tilemap, and the HBlank scroll the first time.
void btBackgroundLoad(Sint32 mode, Sint32 resource, Sint32 level)
{
    BATTLE_BACKGROUND_STATE *background = RamHeapSlots->battleBg;
    Uint8                   *data       = slResourceGetTableEntry(resource);
    BATTLE_STATE            *battle = (BATTLE_STATE *)RamHeapSlots->battleState;
    MODEL_DECODER            decode;
    Uint16                  *palette;

    RAM_CODE_LOAD(decode, btModelDecodeCode, ModelDecodeCodeSize);
    decode(data + BACKGROUND_PALETTE_BYTES, (void *)BG_CHAR_BLOCK(2));
    slHeapRelease(decode);
    palette = battle->palette;
    slDMAXCopy(
        data, palette, DMA_COPY_WORDS(BACKGROUND_PALETTE_BYTES / 4), REG_DMA3);
    if (level >= 0)
        btColorBufferScale(palette,
                           BATTLE_BG_PALETTE,
                           battle->brightness =
                               toFIXED(1) - level * BACKGROUND_LEVEL_STEP,
                           BATTLE_BACKGROUND_COLORS);
    if (battle->keepBackdropPalette == 0)
    {
        slDMAXCopy((void *)OBJ_PLTT,
                   (void *)&BG_PLTT_COLOR(BASIC_COLORS_PALETTE, 0),
                   DMA_COPY_HALFWORDS(16),
                   REG_DMA3);
        BG_PLTT_COLOR(BASIC_COLORS_PALETTE, TEXT_BACKGROUND_COLOR) =
            BG_PLTT_COLOR(WINDOW_PALETTE, WINDOW_BACKGROUND_COLOR);
    }
    btTransitionBuildAffineTilemap((void *)BG_SCREEN_BLOCK(7));
    btTransitionBuildFlatTilemap(
        (void *)BG_SCREEN_BLOCK(BATTLE_BG1_SCREEN_BLOCK));
    // BG1's last row is left clear.
    slWordsClearEntry((void *)(BG_SCREEN_BLOCK(BATTLE_BG1_SCREEN_BLOCK)
                               + BG_SCREEN_SIZE - BG_SCREEN_WIDTH * 2),
                      BG_SCREEN_WIDTH * 2);
    if (background->mode == BATTLE_BACKGROUND_NONE)
        slSetEvent(btBackgroundShowZoomedPage, EVENT_PASS_VBLANK_FIRST);
    background->mode = mode;
    if (mode == BATTLE_BACKGROUND_FIXED)
        REG_BG1CNT = BATTLE_BG1CNT;
}

// Builds the zoomed background's next page for a zoom of scale about centerX
// and centerY, shifted by offsetX and offsetY, and shows it: below a zoom of 1
// the plane lies flat, from 1 it wraps and turns with the camera.
void btCameraSetRange(
    FIXED centerX, FIXED centerY, Sint32 offsetX, Sint32 offsetY, FIXED scale)
{
    BATTLE_BACKGROUND_STATE *background = RamHeapSlots->battleBg;
    BATTLE_AFFINE_HDMA      *scanlines  = RamHeapSlots->battleScanlines;
    BATTLE_CAMERA           *camera     = RamHeapSlots->cameraState;
    Sint32                   panX;
    Uint16                   wrap;
    Uint16                  *line;
    BATTLE_AFFINE           *affine;
    FIXED                    ratio;
    Sint32                   step;
    FIXED                    x;
    FIXED                    y;
    Uint32                   scanline;
    Uint32                   lowerHalfLine;

    panX  = BACKGROUND_PAN_X;
    wrap  = 0;
    ratio = toFIXED(1);
    if (scale >= ratio)
    {
        wrap = BGCNT_WRAP;
        panX = BACKGROUND_PAN_X + YAW_PARTY_ACTION * 3 + -camera->yaw * 3;
    }
    if (scanlines == NULL)
        return;
    if ((background->mode == BATTLE_BACKGROUND_FIXED
         || background->bg1ScrollMode == BATTLE_BACKGROUND_FIXED)
        && background->busy == 0)
        BgScrollWork[1].x = panX >> 8;
    if (background->mode != BATTLE_BACKGROUND_ZOOMED)
        return;

    // The affine parameters: a plain zoom, the reference point moved so the
    // centre stays put and the picture's top row is the first line below the
    // plane's hidden lines.
    line       = scanlines->lines[scanlines->page ^ 1];
    ratio      = slDivFX(scale, ratio);
    step       = ratio >> 8;
    affine     = &scanlines->affine;
    affine->pa = step;
    affine->pb = 0;
    affine->pc = 0;
    affine->pd = step;
    x          = slMulFX(ratio, slMulFX(centerX, scale - toFIXED(1)));
    y          = slMulFX(ratio, slMulFX(centerY, scale - toFIXED(1)));
    affine->x  = ((x + toFIXED(0.5) - 1) >> 8) + offsetX + panX;
    affine->y  = ((y + toFIXED(0.5) - 1) >> 8) + offsetY
              - Q_8_8(BACKGROUND_PLANE_HIDDEN_LINES);
    // The first line that reaches the picture's lower half at this zoom.
    lowerHalfLine =
        FIXEDtoINT(slDivFX((Sint16)affine->pd,
                           (BACKGROUND_UPPER_HALF_LINES << 8) - affine->y))
        + 1;
    scanline = 0;
    if (!slGameFlagGet(FLAG_CHOOSING_COMMANDS))
    {
        for (; scanline < BACKGROUND_PLANE_HIDDEN_LINES; scanline++)
            *line++ = BACKGROUND_PLANE_OFF;
    }
    if (lowerHalfLine > BACKGROUND_PLANE_LINES)
        lowerHalfLine = BACKGROUND_PLANE_LINES;
    for (; scanline < lowerHalfLine; scanline++)
        *line++ = wrap | BACKGROUND_PLANE_UPPER;
    for (; scanline < BACKGROUND_PLANE_LINES; scanline++)
        *line++ = wrap | BACKGROUND_PLANE_LOWER;
    for (; scanline < DISPLAY_HEIGHT; scanline++)
        *line++ = BACKGROUND_PLANE_OFF;
    scanlines->page ^= 1;
}

// Unused: sets the camera's eye at its stored distance without taking a zoom.
#if FIX_UNINITIALIZED_READ
UNUSED void
btCameraSetViewAtDepth(Sint32 x, Sint32 depth, Sint32 y, Sint32 zoom)
{
#else
UNUSED void btCameraSetViewAtDepth(Sint32 x, Sint32 depth, Sint32 y)
{
#endif
    FIXED focal = BATTLE_CAMERA_DISTANCE;
    // UB: zoom is never set, so the scale is whatever its register held; UBFIX
    // takes it as a parameter.
#if !FIX_UNINITIALIZED_READ
    Sint32 zoom;
#endif
    BATTLE_CAMERA *camera = RamHeapSlots->cameraState;
    Sint32        *focus  = camera->focus;
    FIXED          scale  = toFIXED(zoom) / 100;
    Sint32         eyeOffset[3];
    Sint32         originOnScreen[3];
    Sint32         origin[3];
    FIXED          nearShare;
    FIXED          halfFocal;
    FIXED          zoomedFocal;
    Uint32         nearDepth;

    focus[0]  = x;
    focus[1]  = depth;
    focus[2]  = y;
    origin[0] = 0;
    nearShare = toFIXED(3) / 4;
    origin[1] = 0;
    origin[2] = 0;

    nearDepth = slDivFX(focal, nearShare);
    slSetScreenDist(focal, nearDepth, focal * 2);
    slInitMatrix();
    slMatrixTranslateVector(focus);
    slRotY(camera->yaw);
    slRotX(camera->pitch);
    eyeOffset[0] = 0;
    eyeOffset[1] = 0;
    eyeOffset[2] = camera->distance;
    slCalcPoint(eyeOffset, camera->eye);
    ProjectionWork.centerX = BATTLE_PROJECTION_CENTER_X;
    ProjectionWork.centerY = BATTLE_PROJECTION_CENTER_Y;
    slInitMatrix();
    slLookAtLoad(camera->eye, focus);
    slConvert3Dto2D(origin, originOnScreen);

    btCameraSetRange(toFIXED(BATTLE_PROJECTION_CENTER_X),
                     toFIXED(BATTLE_PROJECTION_CENTER_Y),
                     (BATTLE_PROJECTION_CENTER_X - originOnScreen[0]) << 8,
                     (BATTLE_PROJECTION_CENTER_Y - originOnScreen[1]) << 8,
                     scale);
    halfFocal   = scale * (FIXEDtoINT(BATTLE_CAMERA_DISTANCE) / 2);
    zoomedFocal = halfFocal * 2;
    nearDepth   = slDivFX(zoomedFocal, nearShare);
    slSetScreenDist(zoomedFocal, nearDepth, halfFocal * 4);
}

// Points the battle camera at (x, depth, y) with a zoom in percent, and lines
// the zoomed background up with it: where the battlefield's origin falls on the
// screen moves the plane as much, and the zoom scales the focal length and the
// far depth.
void btCameraSetView(Sint32 x, Sint32 depth, Sint32 y, Sint32 zoom)
{
    BATTLE_CAMERA *camera = RamHeapSlots->cameraState;
    Sint32        *focus  = camera->focus;
    FIXED          scale  = toFIXED(zoom) / 100;
    FIXED          eyeOffset[3];
    Sint32         originOnScreen[3];
    Sint32         origin[3];
    FIXED          focal = BATTLE_CAMERA_DISTANCE;
    FIXED          nearShare;
    FIXED          halfFocal;
    FIXED          zoomedFocal;
    Uint32         nearDepth;

    focus[0]  = x;
    focus[1]  = depth;
    focus[2]  = y;
    origin[0] = 0;
    nearShare = toFIXED(3) / 4;
    origin[1] = 0;
    origin[2] = 0;

    nearDepth = slDivFX(focal, nearShare);
    slSetScreenDist(focal, nearDepth, focal * 2);
    slInitMatrix();
    slMatrixTranslateVector(focus);
    slRotY(camera->yaw);
    slRotX(camera->pitch);
    eyeOffset[0] = 0;
    eyeOffset[1] = 0;
    eyeOffset[2] = focal;
    slCalcPoint(eyeOffset, (Sint32 *)camera);
    ProjectionWork.centerX = BATTLE_PROJECTION_CENTER_X;
    ProjectionWork.centerY = BATTLE_PROJECTION_CENTER_Y;
    slInitMatrix();
    slLookAtLoad(camera->eye, focus);
    slConvert3Dto2D(origin, originOnScreen);

    btCameraSetRange(toFIXED(BATTLE_PROJECTION_CENTER_X),
                     toFIXED(BATTLE_PROJECTION_CENTER_Y),
                     (BATTLE_PROJECTION_CENTER_X - originOnScreen[0]) << 8,
                     (BATTLE_PROJECTION_CENTER_Y - originOnScreen[1]) << 8,
                     scale);
    halfFocal   = scale * (FIXEDtoINT(BATTLE_CAMERA_DISTANCE) / 2);
    zoomedFocal = halfFocal * 2;
    nearDepth   = slDivFX(zoomedFocal, nearShare);
    slSetScreenDist(zoomedFocal, nearDepth, halfFocal * 4);
}

// Points the battle camera at the ground between two units, with a zoom in
// percent.
void btCameraSetViewAtPairMidpoint(Sint32 firstUnitId,
                                   Sint32 secondUnitId,
                                   Sint32 zoom)
{
    MOTION_OBJECT *first   = btObjectGet(firstUnitId)->object;
    MOTION_OBJECT *second  = btObjectGet(secondUnitId)->object;
    FIXED          firstX  = first->x;
    FIXED          secondX = second->x;
    FIXED          firstZ  = first->z;
    FIXED          secondZ = second->z;
    FIXED          x       = (secondX + firstX) / 2;
    FIXED          z       = (secondZ + firstZ) / 2;

    btCameraSetView(x, 0, z, zoom);
}

// Fades BG2 out over the backdrop in eight ticks, its blend weight falling by 2
// a tick from 15, while the backdrop's stays 16. Leaves REG_BLDCNT blending BG2
// over the backdrop.
void btBackgroundFadeAlphaOut(void)
{
    Sint32 step;

    REG_BLDCNT = BLDCNT_TGT1_BG2 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_BD;
    for (step = 1; step <= BLEND_WEIGHT_MAX; step += 2)
    {
        REG_BLDALPHA = BLEND_ALPHA(BLEND_WEIGHT_MAX, BLEND_WEIGHT_MAX) - step;
        slSynch(1);
    }
}

// Fades BG2 in over the backdrop in eight ticks, its blend weight rising by 2 a
// tick from 1, while the backdrop's stays 16. Leaves REG_BLDCNT blending BG2
// over the backdrop.
void btBackgroundFadeAlphaIn(void)
{
    Sint32 step;

    REG_BLDCNT = BLDCNT_TGT1_BG2 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_BD;
    for (step = 1; step <= BLEND_WEIGHT_MAX; step += 2)
    {
        REG_BLDALPHA = step + BLEND_ALPHA(0, BLEND_WEIGHT_MAX);
        slSynch(1);
    }
}

// Unused: sets BLDCNT to brighten every layer and the backdrop.
UNUSED void btBrightenAllLayers(void)
{
    REG_BLDCNT = BLDCNT_TGT1_ALL | BLDCNT_EFFECT_LIGHTEN;
}

// Unused: returns the 16.16 product of a and b.
UNUSED FIXED btMulFX(FIXED a, FIXED b)
{
    return slMulFX(a, b);
}

// Unused: sets matrix to the unit matrix, then puts its old first element plus
// toFIXED(1) in its second, where the unit matrix has 0.
UNUSED void btMatrixSetUnit(MATRIX matrix)
{
    FIXED first = matrix[0];

    slUnitMatrix(matrix);
    matrix[1] = first + matrix[0];
}

// Unused: returns value divided by 16.
UNUSED Sint32 btBackgroundDivideBy16(Sint32 value)
{
    return value / 16;
}

// What Select picks: another value in the Japanese release.
#define DEBUG_VALUE_SELECT   WHEN(DEBUG_VALUE_EDITOR_NEW_SELECT_PRESET, 544, 411)
// What R picks, in every release.
#define DEBUG_VALUE_R        399
// The digits the debug value steps: left and right step its ones, up and down
// its tens, L and R its hundreds.
#define DEBUG_VALUE_TENS     10
#define DEBUG_VALUE_HUNDREDS 100

// Unused debug aid: with Start held, the d-pad and L/R step the battle state's
// debugValue by its ones, tens and hundreds until A takes it; Select held picks
// DEBUG_VALUE_SELECT and R held DEBUG_VALUE_R; otherwise value comes back
// unchanged.
UNUSED Sint32 btAdjustDebugValue(Sint32 value)
{
    if (PerWork.data & KEY_START)
    {
        while (1)
        {
            BATTLE_STATE *battle = RamHeapSlots->battleState;

            if (PerWork.repeat & KEY_LEFT)
                battle->debugValue--;
            if (PerWork.repeat & KEY_RIGHT)
                battle->debugValue++;
            if (PerWork.repeat & KEY_L)
                battle->debugValue -= DEBUG_VALUE_HUNDREDS;
            if (PerWork.repeat & KEY_R)
                battle->debugValue += DEBUG_VALUE_HUNDREDS;
            if (PerWork.repeat & KEY_UP)
                battle->debugValue -= DEBUG_VALUE_TENS;
            if (PerWork.repeat & KEY_DOWN)
                battle->debugValue += DEBUG_VALUE_TENS;
            if (PerWork.push & KEY_A)
            {
                value = battle->debugValue;
                break;
            }
            slSynch(1);
        }
    }
    if (PerWork.data & KEY_SELECT)
        value = DEBUG_VALUE_SELECT;
    if (PerWork.data & KEY_R)
        value = DEBUG_VALUE_R;
    return value;
}

// Sets the sprite mode of a unit's picture and its shadow.
void btHighlightSetSpriteMode(Sint32 unitId, Sint32 mode)
{
    BATTLE_OBJECT *slot = btObjectGet(unitId);
    MOTION_OBJECT *object;
    SPR           *record;
    SPR          **records;
    Sint32         recordIndex;

    if (slot == NULL)
        return;
    object = slot->object;
    if (object == NULL)
        return;
    switch (object->recordStorageKind & ACTOR_SPRITE_KIND_MASK)
    {
        case ACTOR_SPRITE_ONE:
        {
            record                    = object->records;
            record->image.objectMode  = mode;
            record->shadow.objectMode = mode;
            break;
        }
        case ACTOR_SPRITE_GROUP:
        {
            records     = object->records;
            recordIndex = 0;
            do
            {
                record = *records++;
                if (record == NULL)
                    break;
                record->image.objectMode  = mode;
                record->shadow.objectMode = mode;
                recordIndex++;
            } while (recordIndex < ACTOR_SPRITE_GROUP_SIZE);
            break;
        }
    }
}

// Unused: makes every unit's sprites semi-transparent but selectedUnitId's.
UNUSED void btHighlightSetOtherSpriteModes(Sint32 selectedUnitId)
{
    Sint16 unitIds[UNIT_MAX];
    Sint32 unitCount = btUnitListIds(BATTLE_SIDE_MASK_BOTH, unitIds);
    Sint32 unitIndex;

    for (unitIndex = 0; unitIndex < unitCount; unitIndex++)
    {
        if (unitIds[unitIndex] != selectedUnitId)
            btHighlightSetSpriteMode(unitIds[unitIndex],
                                     SPRITE_SEMI_TRANSPARENT);
    }
}

// Returns every unit's sprites to SPRITE_OPAQUE.
void btHighlightClearAllSpriteModes(void)
{
    Sint16 unitIds[UNIT_MAX];
    Sint32 unitCount = btUnitListIds(BATTLE_SIDE_MASK_BOTH, unitIds);
    Sint32 unitIndex;

    for (unitIndex = 0; unitIndex < unitCount; unitIndex++)
        btHighlightSetSpriteMode(unitIds[unitIndex], SPRITE_OPAQUE);
}

extern Sint8 BattleHighlightBlendRamp[];

// The steps of each half of BattleHighlightBlendRamp: the first half plays
// once, then the second over and over.
#define HIGHLIGHT_RAMP_HALF 16

// Steps the highlight's blend: HIGHLIGHT_FADE_IN and HIGHLIGHT_FADE_OUT fade
// the units listed in or out over 32 frames, HIGHLIGHT_PULSE blends them by the
// ramp, and HIGHLIGHT_SELECTED lightens them by it: the first sixteen steps
// once, then the second sixteen over and over.
void btBackgroundStepHighlightBlend(void)
{
    BATTLE_STATE *battle = RamHeapSlots->battleState;

    if (battle != NULL)
    {
        if (battle->highlightMode == HIGHLIGHT_FADE_IN)
        {
            Uint32 level = battle->highlightStep >> 1;

            if (level > BLEND_WEIGHT_MAX)
                level = BLEND_WEIGHT_MAX;
            REG_BLDCNT   = BLEND_SPRITES_OVER_ALL;
            REG_BLDALPHA = ((BLEND_WEIGHT_MAX - level) << 8) | level;
            battle->highlightStep++;
        }
        else if (battle->highlightMode == HIGHLIGHT_FADE_OUT)
        {
            Uint32 level = battle->highlightStep >> 1;

            if (level > BLEND_WEIGHT_MAX)
                level = BLEND_WEIGHT_MAX;
            REG_BLDCNT   = BLEND_SPRITES_OVER_ALL;
            REG_BLDALPHA = (level << 8) | (BLEND_WEIGHT_MAX - level);
            battle->highlightStep++;
        }
        else if (battle->highlightMode == HIGHLIGHT_PULSE)
        {
            REG_BLDCNT = BLEND_SPRITES_OVER_ALL;
            REG_BLDALPHA =
                (BattleHighlightBlendRamp[battle->highlightStep] << 8)
                | (BLEND_WEIGHT_MAX
                   - BattleHighlightBlendRamp[battle->highlightStep]);
            battle->highlightStep =
                ((battle->highlightStep + 1) & (HIGHLIGHT_RAMP_HALF - 1))
                | (battle->highlightStep >= HIGHLIGHT_RAMP_HALF - 1
                       ? HIGHLIGHT_RAMP_HALF
                       : 0);
        }
        else if (battle->highlightMode != HIGHLIGHT_OFF)
        {
            REG_BLDCNT =
                BLDCNT_TGT1_OBJ | BLDCNT_EFFECT_LIGHTEN | BLDCNT_TGT2_ALL;
            REG_BLDALPHA = BLEND_ALPHA(BLEND_WEIGHT_MAX, 0);
            REG_BLDY     = BattleHighlightBlendRamp[battle->highlightStep];
            battle->highlightStep =
                ((battle->highlightStep + 1) & (HIGHLIGHT_RAMP_HALF - 1))
                | (battle->highlightStep >= HIGHLIGHT_RAMP_HALF - 1
                       ? HIGHLIGHT_RAMP_HALF
                       : 0);
        }
    }
}

// Highlights the units in unitIds (up to UNIT_MAX, ended by
// BATTLE_UNIT_LIST_END), the others taking the other blend, or with
// HIGHLIGHT_OFF stops the highlight. Bit 0 of the mode says which are
// semi-transparent: every other unit for HIGHLIGHT_SELECTED, the units listed
// for the rest.
void btHighlightSetModes(Uint16 *unitIds, Sint32 mode)
{
    Sint16        everyUnit[UNIT_MAX];
    BATTLE_STATE *battle = RamHeapSlots->battleState;
    Uint32        count;
    Uint32        i;

    if (mode == HIGHLIGHT_OFF)
    {
        slCloseEvent(btBackgroundStepHighlightBlend);
        IO_WRITE16(mode, &REG_BLDY);
        btHighlightClearAllSpriteModes();
        slSynch(1);
        slIOWriteQueueStore16((Uint32)&REG_BLDCNT, 0);
    }
    if (battle != NULL && mode != HIGHLIGHT_OFF)
    {
        battle->highlightMode = mode;
        battle->highlightStep = 0;
        REG_BLDY              = 0;
        IO_WRITE16(BLEND_ALPHA(BLEND_WEIGHT_MAX, 0), &REG_BLDALPHA);

        count = btUnitListIds(BATTLE_SIDE_MASK_BOTH, (Uint16 *)everyUnit);
        for (i = 0; i < count; i++)
            btHighlightSetSpriteMode(everyUnit[i], mode & 1);

        if (unitIds != NULL)
        {
            Uint32 unitId = *unitIds;

            i             = 0;
            unitIds++;
            if (unitId != BATTLE_UNIT_LIST_END)
            {
                do
                {
                    btHighlightSetSpriteMode(unitId, (mode & 1) ^ 1);
                    i++;
                    if (i >= UNIT_MAX)
                        break;
                    unitId = *unitIds++;
                } while (unitId != BATTLE_UNIT_LIST_END);
            }
        }
        slSynch(1);
        slIOWriteQueueStore16((Uint32)&REG_BLDCNT, 0);
        slSetEvent(btBackgroundStepHighlightBlend, EVENT_PASS_VBLANK);
    }
}
