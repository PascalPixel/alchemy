// The element pillar, the shattering opening and element burst, and the
// light-streak backdrop with its halved canvas and dimming background.

#include "../battle_effect_internal.h"
#include "../effect_canvas.h"
#include "../effect_pictures.h"
#include "battle/battle_state.h"

// A point of a streak: x, y and z.
typedef struct STREAK_POINT
{
    Sint32 x;
    Sint32 y;
    Sint32 z;
} STREAK_POINT;

// The head, tail and rotation of one of the 256 element streaks.
typedef struct PLUNGE_STREAK
{
    Sint32 head;
    Sint32 tail;
    Sint32 unusedA;
    Sint32 pitch;
    Sint32 yaw;
    Sint32 roll;
    Sint32 unusedB;
} PLUNGE_STREAK;

// The element streaks' state, which btEffectStartElementStreaks allocates in
// the HEAP_SLOT_BATTLE_EFFECT heap slot in place of the battle effect state.
typedef struct ELEMENT_STREAKS_STATE
{
    Sint32 frame;        // the streaks' tick count (btEffectDrawStreaks)
    Sint32 halvePending; // the streaks are drawn: halve the canvas into VRAM
    Sint32 fadeFrame;    // Ticks of the background's fade left
                         // (btEffectDimBackgroundStep)
    Sint32 fadeStep;     // the fade's steps so far, BACKGROUND_LEVEL_STEP each
} ELEMENT_STREAKS_STATE;

// The element pillar's and element burst's canvas weight over the battle.
#define ELEMENT_BLEND_LEVEL  12
// The motes the element pillar and element burst set up in PARTICLES; the burst
// leaves them undrawn.
#define ELEMENT_SPIRAL_MOTES 128

// The 33 pieces the screen shatters into as Death Plunge opens: their pictures
// and where they start.
extern const Uint8  ShatteringOpeningPieceWidths[];
extern const Uint8  ShatteringOpeningPieceHeights[];
extern const Uint16 ShatteringOpeningPiecePictures[];
extern const Uint8  ShatteringOpeningPieceStartX[];
extern const Uint8  ShatteringOpeningPieceStartY[];
// The element burst's four corner sparks: their places and flips.
extern const Sint8  ElementBurstSparkX[];
extern const Sint8  ElementBurstSparkY[];
extern const Uint8  ElementBurstGlintFlips[];

#define ELEMENT_PILLAR_TICKS       56

// IceTileSheet: the pillar's half in four pictures, then its glow in three.
#define ELEMENT_PILLAR_HALF_WIDTH  17
#define ELEMENT_PILLAR_HALF_HEIGHT 64
#define ELEMENT_PILLAR_GLOW_WIDTH  24
#define ELEMENT_PILLAR_GLOW_HEIGHT 43
#define ELEMENT_PILLAR_GLOW        (4 * PICTURE_BYTES(ELEMENT_PILLAR_HALF))

// The pillar spirals the first ELEMENT_PILLAR_MOTES of its ELEMENT_SPIRAL_MOTES
// up around it, each circling once in ELEMENT_PILLAR_TURN_TICKS.
#define ELEMENT_PILLAR_MOTES       32
#define ELEMENT_PILLAR_TURN_TICKS  64

// The bytes of BlueGlowSheet, the motes' sheet, which the pillar allocates for
// itself.
#define ELEMENT_PILLAR_SHEET_BYTES 1550

// A pillar of light in an element's colours stands at a unit's feet while motes
// spiral up around it. The battle's element glow and the auto battle run it,
// and it sets up its own heap blocks.
void btEffectRunElementPillar(BATTLE_EFFECT_PARM *args)
{
    SCREEN_POINT         ground;
    SCREEN_POINT         screenPos;
    Sint32               point[3];
    BATTLE_EFFECT_STATE *state;
    void                *canvas;
    BLITTER_PAIR         draw;
    Uint8               *sheet;
    BATTLE_CAMERA       *camera;
    Sint32               frame;
    void                *palette;
    Sint32               i;

    state =
        slHeapSlotAllocate(HEAP_SLOT_BATTLE_EFFECT, BATTLE_EFFECT_STATE_SIZE);
    canvas = slHeapSlotAllocate(HEAP_SLOT_BATTLE_CANVAS, CANVAS_BYTES);
    sheet =
        slHeapSlotAllocate(HEAP_SLOT_BATTLE_SHEET, ELEMENT_PILLAR_SHEET_BYTES);
    camera                     = RamHeapSlots->cameraState;
    state->framesSinceTransfer = 1;
    state->args                = args;
    btEffectStartCanvasLayer(0);
    state->fadeFrame = BACKGROUND_DARKEN_TICKS;
    state->fadeStep  = 0;
    REG_BLDALPHA     = EFFECT_BLEND_CANVAS(ELEMENT_BLEND_LEVEL);
    REG_BG2PA        = Q_8_8(1);
    btResourceLoadAndDecompress(RESOURCE_ICE_TILE_SHEET, state->sheet, 1, 0);
    btResourceLoadAndDecompress(RESOURCE_BLUE_GLOW_SHEET, sheet, 0, 0);
    switch (args->kind)
    {
        case ELEMENT_VENUS:
            palette = slResourceGetTableEntry(RESOURCE_YELLOW_PALETTE_A);
            break;
        case ELEMENT_MERCURY:
            palette = slResourceGetTableEntry(RESOURCE_ICE_TILE_SHEET);
            break;
        case ELEMENT_MARS:
            palette = slResourceGetTableEntry(RESOURCE_RED_PALETTE_A);
            break;
        default:
            palette = slResourceGetTableEntry(RESOURCE_VIOLET_PALETTE_A);
            break;
    }
    slWordsCopyEntry((void *)BG_PLTT, palette, SHEET_PALETTE_BYTES);

    // A mote's x is its angle and z its distance from the unit, in sixteenths
    // of a pixel; mote i waits i ticks before it rises.
    for (i = 0; i != ELEMENT_SPIRAL_MOTES; i++)
    {
        PARTICLES[i].y       = 0;
        PARTICLES[i].x       = slRandom() & TRIG_ANGLE_MASK;
        PARTICLES[i].z       = (slRandom() & 0x1ff) + i * 2;
        PARTICLES[i].variant = -i;
    }
    EFFECT_START_TRANSFER(
        state, CANVAS_COPY_AND_FADE, CANVAS_FADE_THREE_QUARTERS);
    EFFECT_LOAD_BLITTER(
        HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, BLITTER_ADDITIVE);
    draw[0] = RamHeapSlots->ramCode;
    // The motes' size grows with the variant, from 1 to 4.
    args->variant++;
    if (args->variant <= 0)
        args->variant = 1;
    if (args->variant > 4)
        args->variant = 4;
    slSoundPlayStub(SE_POWER_UP);

    for (frame = 0; frame != ELEMENT_PILLAR_TICKS; frame++)
    {
        btEffectPosProjectBattler(args->user, &ground);
        REG_BG2X = (CANVAS_SIZE / 2 - ground.x) << 8;
        if (frame > 49)
            REG_BLDALPHA = EFFECT_BLEND_CANVAS(112 - frame * 2);
        if (frame == 16)
            btEffectTintBattler(
                args->targets[0], SPRITE_COLOR_WHITE, TINT_KEEP, 0, 20);

        // The pillar: the left half at x 47, then the right half mirrored at x
        // 64, each with its glow.
        if (frame <= 55)
        {
            Sint32 picture;
            Sint32 flags;

            picture = frame / 2 % 4; // a pillar picture every 2 ticks
            flags   = EFFECT_CLIP_BOUNDS;
            EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED, flags, BLITTER_MAX);
            draw[1] = RamHeapSlots->ramCodePaired;
            draw[1](canvas,
                    state->sheet + picture * PICTURE_BYTES(ELEMENT_PILLAR_HALF),
                    47,
                    ground.y - ELEMENT_PILLAR_HALF_HEIGHT,
                    ELEMENT_PILLAR_HALF_WIDTH,
                    ELEMENT_PILLAR_HALF_HEIGHT);
            picture = frame / 4 % 3; // a glow picture every 4 ticks
            draw[1](canvas,
                    state->sheet + picture * PICTURE_BYTES(ELEMENT_PILLAR_GLOW)
                        + ELEMENT_PILLAR_GLOW,
                    40,
                    ground.y - 36,
                    ELEMENT_PILLAR_GLOW_WIDTH,
                    ELEMENT_PILLAR_GLOW_HEIGHT);
            slHeapSlotRelease(HEAP_SLOT_RAM_CODE_PAIRED);
            flags = EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_X;
            EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED, flags, BLITTER_MAX);
            draw[1] = RamHeapSlots->ramCodePaired;
            picture = frame / 2 % 4;
            draw[1](canvas,
                    state->sheet + picture * PICTURE_BYTES(ELEMENT_PILLAR_HALF),
                    64,
                    ground.y - ELEMENT_PILLAR_HALF_HEIGHT,
                    ELEMENT_PILLAR_HALF_WIDTH,
                    ELEMENT_PILLAR_HALF_HEIGHT);
            picture = frame / 4 % 3;
            draw[1](canvas,
                    state->sheet + picture * PICTURE_BYTES(ELEMENT_PILLAR_GLOW)
                        + ELEMENT_PILLAR_GLOW,
                    64,
                    ground.y - 36,
                    ELEMENT_PILLAR_GLOW_WIDTH,
                    ELEMENT_PILLAR_GLOW_HEIGHT);
            slHeapSlotRelease(HEAP_SLOT_RAM_CODE_PAIRED);
        }
        slInitMatrix();
        slLookAtLoad(camera->eye, camera->focus);

        // Each mote circles, rising 5 pixels and widening 4 pixels a tick.
        for (i = 0; i != ELEMENT_PILLAR_MOTES; i++)
        {
            PARTICLE *mote = &PARTICLES[i];

            if (mote->variant >= 0)
            {
                Sint32 size;

                point[0]  = mote->z * slSin(mote->x) >> 4;
                point[2]  = -(mote->z * slCos(mote->x) >> 4);
                point[1]  = mote->y;
                mote->x  += TRIG_TURN / ELEMENT_PILLAR_TURN_TICKS;
                mote->y  += toFIXED(5);
                mote->z  += 64;
                btEffectPosProjectPoint(point, &screenPos);
                screenPos.x /= 2;
                size         = (i & 1) + args->variant;
                EFFECT_DRAW_FLARE(
                    draw[0], canvas, sheet, screenPos.x, screenPos.y, size);
            }
            mote->variant++;
        }
        EFFECT_END_TICK(state);
    }

    slHeapSlotRelease(HEAP_SLOT_RAM_CODE);
    slCloseEvent(btEffectTransferCanvas);
    btEffectEndCanvasLayer();
    slHeapSlotRelease(HEAP_SLOT_BATTLE_SHEET);
    slHeapSlotRelease(HEAP_SLOT_BATTLE_CANVAS);
    slHeapSlotRelease(HEAP_SLOT_BATTLE_EFFECT);
}

// Unused: nothing refers to it. Shows the cloud swirl (btEffectRunCloudSwirl),
// then the battle background fading in, until A.
void btEffectRunBackgroundFadeIn(BATTLE_EFFECT_PARM *args)
{
    BATTLE_EFFECT_STATE     *state;
    void                    *canvas;
    BATTLE_STATE            *battle;
    BATTLE_BACKGROUND_STATE *view;
    Sint32                   frame;
    Sint32                   i;
    Sint32                   j;
    Sint32                   k;

    state =
        slHeapSlotAllocate(HEAP_SLOT_BATTLE_EFFECT, BATTLE_EFFECT_STATE_SIZE);
    canvas      = slHeapSlotAllocate(HEAP_SLOT_BATTLE_CANVAS, CANVAS_BYTES);
    battle      = RamHeapSlots->battleState;
    view        = RamHeapSlots->battleBg;
    state->args = args;
    state->framesSinceTransfer = 1;
    btEffectRunCloudSwirl(args);

    // Make BG2 a 128x128 canvas, as btEffectStartCanvasLayer does.
    btEffectClearTintTimers();
    view->bg1ScrollMode = BATTLE_BACKGROUND_FIXED;
    BgScrollWork[1].y   = BATTLE_BACKGROUND_SCROLL_Y;
    btBackgroundSetModeStub(BATTLE_BACKGROUND_FIXED, battle->bg, 0);
    REG_BG2CNT = BGCNT_CHAR_BASE(1) | BGCNT_256_COLORS | BGCNT_SCREEN_BASE(7);
    btCameraSetViewStub(0, 0, 0, BATTLE_ZOOM_NORMAL);
    view->bg1ScrollMode = BATTLE_BACKGROUND_NONE;
    REG_BG2X            = 0;
    REG_BG2Y            = -(BATTLE_VIEW_TOP << 8);
    REG_BG2PA           = Q_8_8(0.5);
    REG_BG2PB           = 0;
    REG_BG2PC           = 0;
    REG_BG2PD           = Q_8_8(1);
    EFFECT_SET_BATTLE_WINDOWS();
    REG_WININ = EFFECT_WIN0_LAYERS | WININ_WIN1_BG0 | WININ_WIN1_BG2
              | WININ_WIN1_OBJ | WININ_WIN1_CLR;
    REG_WINOUT = EFFECT_WINOUT;

    i          = 0;
    for (k = 0; k != CANVAS_TILES; k++)
        EFFECT_WRITE_CANVAS_MAP_ROW(k, j, i);

    slWordsClear(canvas, CANVAS_BYTES);
    slWordsClear((void *)BG_CHAR_BLOCK(1), CANVAS_BYTES);
    IO_WRITE_QUEUE_PUSH(
        (Uint32)&REG_DISPCNT, EFFECT_DISPCNT, IO_WRITE_HALFWORD);
    REG_BLDALPHA = EFFECT_BLEND_ADD;
    REG_BLDCNT   = 0;
    EFFECT_START_TRANSFER(state, CANVAS_COPY_AND_CLEAR, 0);
    EFFECT_LOAD_BLITTER(
        HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, BLITTER_TRANSPARENT);
    EFFECT_LOAD_BLITTER(
        HEAP_SLOT_RAM_CODE_PAIRED, EFFECT_CLIP_BOUNDS, BLITTER_MAX);

    // The battle background's image is copied to the map cell buffer, and the
    // copy at once filled with level 1; the battle background shows with its
    // colours black, and the first target flashes.
    slWordsCopy(RamMapMetatileBuffer,
                (void *)BG_CHAR_BLOCK(2),
                BATTLE_BACKGROUND_BYTES);
    slWordsFill(
        RamMapMetatileBuffer, BATTLE_BACKGROUND_BYTES, CANVAS_FILL_WORD(1));
    state->savedBg1X = BgScrollWork[1].x;
    state->savedBg1Y = BgScrollWork[1].y;
    btBackgroundLoadStub(BATTLE_BACKGROUND_FIXED, battle->bg, -1);
    btPaletteBrightenSavedBattleBg(
        -RGB_LEVEL_MAX, -RGB_LEVEL_MAX, -RGB_LEVEL_MAX);
    btEffectTintBattler(args->targets[0], SPRITE_COLOR_WHITE, POSE_CAST, 0, 30);

    // Fade the colours up a shade every two ticks; B starts again, A ends.
    for (frame = 0; frame != 32096; frame++)
    {
        if (PerWork.data & KEY_B)
            frame = 0;
        if (PerWork.data & KEY_A)
            break;
        if (frame <= 63)
            btPaletteBrightenSavedBattleBg(frame / 2 - RGB_LEVEL_MAX,
                                           frame / 2 - RGB_LEVEL_MAX,
                                           frame / 2 - RGB_LEVEL_MAX);
        EFFECT_END_TICK(state);
    }

    // Put the background and the display back.
    EFFECT_RELEASE_BLITTERS();
    slCloseEvent(btEffectTransferCanvas);
    btEffectTintBattler(
        args->targets[0], TINT_KEEP, POSE_STANDING, TINT_KEEP, 0);
    BgScrollWork[1].x = state->savedBg1X;
    BgScrollWork[1].y = BATTLE_BACKGROUND_SCROLL_Y;
    btBackgroundSetModeStub(BATTLE_BACKGROUND_ZOOMED, battle->bg, 0);
    slSynch(1);
    IO_WRITE_QUEUE_PUSH((Uint32)&REG_DISPCNT,
                        DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON
                            | DISPCNT_BG2_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON
                            | DISPCNT_WIN1_ON,
                        IO_WRITE_HALFWORD);
    slHeapSlotRelease(HEAP_SLOT_BATTLE_SHEET);
    slHeapSlotRelease(HEAP_SLOT_BATTLE_CANVAS);
    slHeapSlotRelease(HEAP_SLOT_BATTLE_EFFECT);
}

// Puts colour 2 at (x, y) in the 256x120 8bpp tile sheet (32 tiles wide) in the
// map cell buffer.
#define PLOT(x, y)                                                             \
    (*(RamMapMetatileBuffer + ((x) & 7) + (x) / 8 * 64 + ((y) & 7) * 8         \
       + (y) / 8 * 2048) = 2)

#define SHATTERING_OPENING_TICKS 128

#define SHATTERING_OPENING_FLASHES                                             \
    32                               // flashes floating up once the screen has
                                     // broken
#define SHATTERING_OPENING_FLASH_TICKS                                         \
    40                               // flash float ticks: 6 pictures at 4
                                     // ticks, last held
#define SHATTERING_OPENING_PIECES 33 // pieces the screen breaks into
#define SHATTERING_OPENING_DISC_X                                              \
    96                               // the centre of the grey disc growing over
                                     // the screen
#define SHATTERING_OPENING_DISC_Y                                              \
    60                               // the centre of the grey disc growing over
                                     // the screen

// As the battle with the Doom Dragon opens over the Serpent's stars, the screen
// turns white and breaks into pieces that fly apart and fall, while a grey disc
// grows over it and the battle background's colours return.
void btEffectRunShatteringOpening(BATTLE_EFFECT_PARM *args)
{
    BATTLE_EFFECT_STATE     *state;
    void                    *canvas;
    Sint32                   frame;
    BLITTER_PAIR             draw;
    BATTLE_STATE            *battle;
    Sint32                   j;
    Sint32                   k;
    Sint32                   rmax;
    Sint32                   r;
    Sint32                   d;
    BATTLE_BACKGROUND_STATE *view;
    PARTICLE                *piece;
    Sint32                   i;
    Sint32                   px;
    Sint32                   py;
    Sint32                   x1;
    Sint32                   left;
    Sint32                   spanLeft;
    Sint32                   y1;
    Sint32                   x2;
    Sint32                   y2;
    Sint32                   cx;
    Sint32                   cy;

    state =
        slHeapSlotAllocate(HEAP_SLOT_BATTLE_EFFECT, BATTLE_EFFECT_STATE_SIZE);
    canvas      = slHeapSlotAllocate(HEAP_SLOT_BATTLE_CANVAS, CANVAS_BYTES);
    battle      = RamHeapSlots->battleState;
    view        = RamHeapSlots->battleBg;
    state->args = args;
    state->framesSinceTransfer = 1;

    // Make BG2 a 128x128 canvas, as btEffectStartCanvasLayer does.
    btEffectClearTintTimers();
    view->bg1ScrollMode = BATTLE_BACKGROUND_FIXED;
    BgScrollWork[1].y   = BATTLE_BACKGROUND_SCROLL_Y;
    btBackgroundSetModeStub(BATTLE_BACKGROUND_FIXED, battle->bg, 0);
    REG_BG2CNT = BGCNT_CHAR_BASE(1) | BGCNT_256_COLORS | BGCNT_SCREEN_BASE(7);
    btCameraSetViewStub(0, 0, 0, BATTLE_ZOOM_NORMAL);
    view->bg1ScrollMode = BATTLE_BACKGROUND_NONE;
    REG_BG2X            = 0;
    REG_BG2Y            = -(BATTLE_VIEW_TOP << 8);
    REG_BG2PA           = Q_8_8(0.5);
    REG_BG2PB           = 0;
    REG_BG2PC           = 0;
    REG_BG2PD           = Q_8_8(1);
    EFFECT_SET_BATTLE_WINDOWS();
    REG_WININ = EFFECT_WIN0_LAYERS | WININ_WIN1_BG0 | WININ_WIN1_BG2
              | WININ_WIN1_OBJ | WININ_WIN1_CLR;
    REG_WINOUT = EFFECT_WINOUT;

    i          = 0;
    for (k = 0; k != CANVAS_TILES; k++)
    {
        for (j = 0; j != 8; j++, i += 2)
        {
            Sint16 entry;

            entry = ((k * CANVAS_TILES + j * 2 + 1) << 8) | ((k * 8 + j) * 2);
            *(volatile Sint16 *)(BG_SCREEN_BLOCK(7) + i) = entry;
        }
    }

    slWordsClear(canvas, CANVAS_BYTES);
    slWordsClear((void *)BG_CHAR_BLOCK(1), CANVAS_BYTES);
    IO_WRITE_QUEUE_PUSH(
        (Uint32)&REG_DISPCNT, EFFECT_DISPCNT, IO_WRITE_HALFWORD);
    REG_BLDALPHA = EFFECT_BLEND_ADD;
    REG_BLDCNT   = 0;
    btResourceLoadAndDecompress(
        RESOURCE_SHATTERING_OPENING_SHEET, state->sheet, 1, 1);
    // Each transfer clears the canvas.
    state->transferMode  = CANVAS_COPY_AND_CLEAR;
    state->transferValue = 0;
    slSetEvent(btEffectTransferCanvas, EVENT_PASS_VBLANK);
    EFFECT_LOAD_BLITTER(
        HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, BLITTER_TRANSPARENT);
    draw[0] = RamHeapSlots->ramCode;
    EFFECT_LOAD_BLITTER(
        HEAP_SLOT_RAM_CODE_PAIRED, EFFECT_CLIP_BOUNDS, BLITTER_MAX);
    draw[1] = RamHeapSlots->ramCodePaired;

    // The pieces fly out from (32, 60) at a quarter of their distance a tick.
    r       = 0;
    for (i = 0; i != SHATTERING_OPENING_PIECES; i++)
    {
        FIXED  x, y;
        Sint32 vx, vy;

        piece            = &state->particles[i];
        x                = toFIXED(ShatteringOpeningPieceStartX[i]);
        y                = toFIXED(ShatteringOpeningPieceStartY[i]);
        piece->x         = x;
        piece->y         = y;
        vx               = (x - toFIXED(32)) >> 2;
        vy               = (y - toFIXED(60)) >> 2;
        piece->velocityX = vx;
        piece->velocityY = vy;
    }

    // Copy the battle background's image aside, fill it with colour 1, and make
    // its colours white.
    slWordsCopy(RamMapMetatileBuffer,
                (void *)BG_CHAR_BLOCK(2),
                BATTLE_BACKGROUND_BYTES);
    slWordsFill(
        RamMapMetatileBuffer, BATTLE_BACKGROUND_BYTES, CANVAS_FILL_WORD(1));
    view->busy        = 1;
    state->savedBg1X  = BgScrollWork[1].x;
    state->savedBg1Y  = BgScrollWork[1].y;
    BgScrollWork[1].x = 0;
    IO_WRITE_QUEUE_PUSH((Uint32)&REG_BG1CNT,
                        BGCNT_PRIORITY(1) | BGCNT_256_COLORS
                            | BGCNT_SCREEN_BASE(BATTLE_BG1_SCREEN_BLOCK),
                        IO_WRITE_HALFWORD);
    slWordsFill((void *)&BG_PLTT_COLOR(6, 0),
                BATTLE_BACKGROUND_COLORS * 2,
                COLOR_PAIR(RGB_WHITE));
    slSoundPlayStub(SE_POWER_UP);
    btEffectTintBattler(args->targets[0], SPRITE_COLOR_WHITE, POSE_CAST, 0, 30);

    for (frame = 0; frame != SHATTERING_OPENING_TICKS; frame++)
    {
        if (frame == 2)
            slSoundPlayStub(SE_POWER_UP);
        if (frame == 3)
            slSoundPlayStub(SE_POWER_UP);
        if (frame == 28)
            btEffectTintBattler(
                args->targets[0], TINT_KEEP, POSE_CAST, TINT_KEEP, 0);
        if (frame == 32)
            slSoundPlayStub(SE_MONSTER_ROAR);
        if (frame == 5)
            slSoundPlayStub(SE_CRASH);
        if (frame == 5)
        {
            BgScrollWork[1].x = state->savedBg1X;
            btBackgroundLoadStub(BATTLE_BACKGROUND_FIXED, battle->bg, -1);
        }

        // From tick 8, step each colour of BG palettes 6 to 13 one shade
        // towards the battle background's.
        if (frame > 7)
        {
            Uint16 *palette;

            palette = (Uint16 *)&BG_PLTT_COLOR(6, 0);
            for (i = 0; i != BATTLE_BACKGROUND_COLORS; i++)
            {
                Sint32 red       = RGB_RED(*palette);
                Sint32 green     = RGB_GREEN(*palette);
                Sint32 blue      = RGB_BLUE(*palette);
                Sint32 goalRed   = RGB_RED(battle->palette[i]);
                Sint32 goalGreen = RGB_GREEN(battle->palette[i]);
                Sint32 goalBlue  = RGB_BLUE(battle->palette[i]);

                if (red < goalRed)
                    red++;
                else if (red > goalRed)
                    red--;
                if (green < goalGreen)
                    green++;
                else if (green > goalGreen)
                    green--;
                if (blue < goalBlue)
                    blue++;
                else if (blue > goalBlue)
                    blue--;
                *palette++ = RGB(red, green, blue);
            }
        }

        if (frame == 4)
            slWordsFill((void *)BG_CHAR_BLOCK(2),
                        BATTLE_BACKGROUND_BYTES,
                        CANVAS_FILL_WORD(2));

        // Ticks 0 to 3: widen the circle by 32 pixels of radius, brightening
        // its grey.
        if (frame <= 3)
        {
            Sint32 v;

            v                   = frame * 4 + 8;
            rmax                = frame * 32;
            BG_PLTT_COLOR(0, 2) = RGB(v, v, v);
            cx                  = SHATTERING_OPENING_DISC_X;
            cy                  = SHATTERING_OPENING_DISC_Y;
            for (; r != rmax; r++)
            {
                // The midpoint circle: plot each eighth by symmetry.
                px = r;
                py = 0;
                d  = r;
                for (; px >= py; py++)
                {
                    // BUG: j and k are the tile map's finished counters, 8 and
                    // 16, not the circle's centre.
                    x2 = px + j;
                    x1 = j - px;
                    y2 = py + k;
                    y1 = k - py;
                    if (y1 < 0)
                        y1 = 0;
                    if (y2 > 119)
                        y2 = 119;
                    if (x1 < 0)
                        x1 = 0;
                    if (x2 > 255)
                        x2 = 255;
                    PLOT(x2, y2);
                    PLOT(x2, y1);
                    PLOT(x1, y2);
                    PLOT(x1, y1);
                    left = cx - px;
                    x1   = left + 1;
                    x2   = px + (SHATTERING_OPENING_DISC_X + 1);
                    if (x1 < 0)
                        x1 = 0;
                    if (x2 > 255)
                        x2 = 255;
                    PLOT(x2, y2);
                    PLOT(x2, y1);
                    PLOT(x1, y2);
                    PLOT(x1, y1);

                    x2       = py + cx;
                    x1       = cx - py;
                    spanLeft = x1;
                    y2       = px + cy;
                    y1       = cy - px;
                    if (x1 < 0)
                        x1 = 0;
                    if (x2 > 255)
                        x2 = 255;
                    if (y1 < 0)
                        y1 = 0;
                    if (y2 > 119)
                        y2 = 119;
                    PLOT(x2, y2);
                    PLOT(x2, y1);
                    PLOT(x1, y2);
                    PLOT(x1, y1);
                    x1 = spanLeft + 1;
                    x2 = py + (SHATTERING_OPENING_DISC_X + 1);
                    if (x1 < 0)
                        x1 = 0;
                    if (x2 > 255)
                        x2 = 255;
                    PLOT(x2, y2);
                    PLOT(x2, y1);
                    PLOT(x1, y2);
                    PLOT(x1, y1);

                    d -= py * 2 + 1;
                    if (d < 0)
                    {
                        d += px * 2 - 2;
                        px--;
                    }
                }
            }
            slWordsCopy((void *)BG_CHAR_BLOCK(2),
                        RamMapMetatileBuffer,
                        BATTLE_BACKGROUND_BYTES);
        }

        // Up to tick 50, draw the pieces; from tick 4 they fall.
        if (frame <= 50)
        {
            for (i = 0; i != SHATTERING_OPENING_PIECES; i++)
            {
                piece = &state->particles[i];
                draw[0](canvas,
                        state->sheet + ShatteringOpeningPiecePictures[i],
                        FIXED_INTEGER_PART(piece->x),
                        FIXED_INTEGER_PART(piece->y),
                        ShatteringOpeningPieceWidths[i],
                        ShatteringOpeningPieceHeights[i]);
                if (frame > 3)
                    btParticleAdvanceWithGravity2D(
                        piece, PARTICLE_DAMPING_NONE, toFIXED(1) / 4);
            }
        }

        // Ticks 8 to 50: colour 1 from black to white.
        if (frame >= 8 && frame <= 50)
        {
            Sint32 v;

            v = frame - 8;
            if (v > RGB_LEVEL_MAX)
                v = RGB_LEVEL_MAX;
            BG_PLTT_COLOR(0, 1) = RGB(v, v, v);
        }

        // Tick 51: the flash pictures and colours, and 32 flashes placed at x
        // 32-63, y 80-111.
        if (frame == 51)
        {
            btResourceLoadAndDecompress(
                RESOURCE_FLASH_BURST_SHEET, state->sheet, 1, 0);
            for (i = 1; i != SHEET_PALETTE_COLORS; i++)
            {
                Sint32 v;

                v = i / 2;
                // DEAD: v is never below 0; the ROM keeps the test.
                if (v < 0)
                    v = 0;
                BG_PLTT[i] = RGB(v, v / 2, v);
            }
            REG_BLDCNT =
                BLDCNT_TGT1_BG2 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL;
            for (i = 0; i != SHATTERING_OPENING_FLASHES; i++)
            {
                piece            = &state->particles[i];
                piece->x         = INTtoFIXED((slRandom() & 31) + 32);
                piece->y         = INTtoFIXED((slRandom() & 31) + 80);
                piece->velocityX = ((slRandom() & 0x1ff) - 256) << 12;
                piece->velocityY = 0;
                piece->variant   = 0;
            }
            // From here each transfer halves the canvas, leaving a trail.
            state->transferMode  = CANVAS_COPY_AND_FADE;
            state->transferValue = CANVAS_FADE_HALF;
        }

        // The flashes start i/4 ticks late and rise, a picture every 4 ticks.
        if (frame > 52)
        {
            for (i = 0; i != SHATTERING_OPENING_FLASHES; i++)
            {
                piece = &state->particles[i];
                if (frame >= i / 4 + 52
                    && piece->variant < SHATTERING_OPENING_FLASH_TICKS)
                {
                    Sint32 picture;

                    picture = piece->variant / 4;
                    if (picture > 5)
                        picture = 5;
                    draw[1](
                        canvas,
                        state->sheet + picture * PICTURE_BYTES(FLASH_BURST),
                        FIXED_INTEGER_PART(piece->x) - FLASH_BURST_WIDTH / 2,
                        FIXED_INTEGER_PART(piece->y) - FLASH_BURST_HEIGHT / 2,
                        FLASH_BURST_WIDTH,
                        FLASH_BURST_HEIGHT);
                    btParticleAdvanceWithGravity2D(piece, 60, -toFIXED(1) / 16);
                    piece->variant++;
                }
            }
        }

        EFFECT_END_TICK(state);
    }

    // Put the background and the display back.
    EFFECT_RELEASE_BLITTERS();
    slCloseEvent(btEffectTransferCanvas);
    btEffectTintBattler(
        args->targets[0], TINT_KEEP, POSE_STANDING, TINT_KEEP, 0);
    BgScrollWork[1].x = state->savedBg1X;
    BgScrollWork[1].y = BATTLE_BACKGROUND_SCROLL_Y;
    btBackgroundSetModeStub(BATTLE_BACKGROUND_ZOOMED, battle->bg, 0);
    slSynch(1);
    IO_WRITE_QUEUE_PUSH((Uint32)&REG_DISPCNT,
                        DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON
                            | DISPCNT_BG2_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON
                            | DISPCNT_WIN1_ON,
                        IO_WRITE_HALFWORD);
    slHeapSlotRelease(HEAP_SLOT_BATTLE_SHEET);
    slHeapSlotRelease(HEAP_SLOT_BATTLE_CANVAS);
    slHeapSlotRelease(HEAP_SLOT_BATTLE_EFFECT);
}

#define ELEMENT_BURST_TICKS        56 // ticks of the element burst

// CyanSparkSheet: five small sparks, then the burst's pictures.
#define ELEMENT_BURST_SPARK_WIDTH  32
#define ELEMENT_BURST_SPARK_HEIGHT 32
#define ELEMENT_BURST_BURST_WIDTH  48
#define ELEMENT_BURST_BURST_HEIGHT 48
#define ELEMENT_BURST_BURST        (5 * PICTURE_BYTES(ELEMENT_BURST_SPARK))
// A burst mote's shortest life in ticks; by its index a mote lives up to twice
// as long, less one.
#define ELEMENT_BURST_MOTE_LIFE    16

// Sparks in an element's colours flare at four corners around a unit and motes
// spiral in, then a burst of light plays over it. The battle's element glow
// runs it, and it sets up its own heap blocks.
void btEffectRunElementBurst(BATTLE_EFFECT_PARM *args)
{
    SCREEN_POINT         ground;
    BATTLE_EFFECT_STATE *state;
    void                *canvas;
    BLITTER_PAIR         draw;
    Uint8               *sheet;
    void                *palette;
    Sint32               frame;
    Sint32               i;

    state =
        slHeapSlotAllocate(HEAP_SLOT_BATTLE_EFFECT, BATTLE_EFFECT_STATE_SIZE);
    canvas = slHeapSlotAllocate(HEAP_SLOT_BATTLE_CANVAS, CANVAS_BYTES);
    sheet  = slHeapSlotAllocate(HEAP_SLOT_BATTLE_SHEET, BATTLE_SHEET_BYTES);
    state->framesSinceTransfer = 1;
    state->args                = args;
    btEffectStartCanvasLayer(0);
    state->fadeFrame = BACKGROUND_DARKEN_TICKS;
    state->fadeStep  = 0;
    REG_BLDALPHA     = EFFECT_BLEND_CANVAS(ELEMENT_BLEND_LEVEL);
    REG_BG2PA        = Q_8_8(1);
    btResourceLoadAndDecompress(RESOURCE_CYAN_SPARK_SHEET, state->sheet, 1, 0);
    btResourceLoadAndDecompress(RESOURCE_BLUE_GLOW_SHEET, sheet, 0, 0);
    switch (args->kind)
    {
        case ELEMENT_VENUS:
            palette = slResourceGetTableEntry(RESOURCE_YELLOW_PALETTE_A);
            break;
        case ELEMENT_MERCURY:
            palette = slResourceGetTableEntry(RESOURCE_ICE_TILE_SHEET);
            break;
        case ELEMENT_MARS:
            palette = slResourceGetTableEntry(RESOURCE_RED_PALETTE_A);
            break;
        default:
            palette = slResourceGetTableEntry(RESOURCE_VIOLET_PALETTE_A);
            break;
    }
    slWordsCopy((void *)BG_PLTT, palette, SHEET_PALETTE_BYTES);

    for (i = 0; i != ELEMENT_SPIRAL_MOTES; i++)
    {
        PARTICLES[i].y       = toFIXED(128);
        PARTICLES[i].x       = slRandom() & TRIG_ANGLE_MASK;
        PARTICLES[i].z       = (slRandom() & 0x1ff) + 1024;
        PARTICLES[i].variant = -i;
    }

    // A mote's x is its angle and y its distance from the user; its variant
    // counts down its life.
    for (i = 0; i != ARRAY_COUNT(state->particles); i++)
    {
        state->particles[i].x = slRandom() & TRIG_ANGLE_MASK;
        state->particles[i].y = (slRandom() & 31) + 16;
        state->particles[i].variant =
            (i & (ELEMENT_BURST_MOTE_LIFE - 1)) + ELEMENT_BURST_MOTE_LIFE;
    }
    EFFECT_START_TRANSFER(
        state, CANVAS_COPY_AND_FADE, CANVAS_FADE_THREE_QUARTERS);
    EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE,
                        EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_X,
                        BLITTER_ADDITIVE);
    draw[0] = RamHeapSlots->ramCode;
    slSoundPlayStub(SE_SPIN);

    for (frame = 0; frame != ELEMENT_BURST_TICKS; frame++)
    {
        btEffectPosProjectScaledBattler(args->user, &ground);
        REG_BG2X = (CANVAS_SIZE / 2 - ground.x) << 8;
        if (frame > 49)
            REG_BLDALPHA = EFFECT_BLEND_CANVAS(112 - frame * 2);
        if (frame == 26)
        {
            slSoundPlayStub(SE_POWER_UP);
            btEffectTintBattler(
                args->targets[0], SPRITE_COLOR_WHITE, TINT_KEEP, 0, 20);
        }

        // The burst, a picture every three ticks.
        if (frame >= 28 && frame <= 48)
            draw[0](canvas,
                    state->sheet
                        + (frame - 28) / 3 * PICTURE_BYTES(ELEMENT_BURST_BURST)
                        + ELEMENT_BURST_BURST,
                    40,
                    ground.y - 24,
                    ELEMENT_BURST_BURST_WIDTH,
                    ELEMENT_BURST_BURST_HEIGHT);

        // The corner sparks, each with its own flips.
        if (frame >= 0 && frame <= 14)
        {
            Sint32 picture = frame / 3 % 5;
            Sint32 mode;

            for (i = 0, mode = BLITTER_MAX; i != 4; i++)
            {
                EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                                    ElementBurstGlintFlips[i]
                                        | EFFECT_CLIP_BOUNDS,
                                    mode);
                draw[1] = RamHeapSlots->ramCodePaired;
                draw[1](canvas,
                        state->sheet
                            + picture * PICTURE_BYTES(ELEMENT_BURST_SPARK),
                        ElementBurstSparkX[i] + 32,
                        ground.y + ElementBurstSparkY[i] - 32,
                        ELEMENT_BURST_SPARK_WIDTH,
                        ELEMENT_BURST_SPARK_HEIGHT);
                slHeapSlotRelease(HEAP_SLOT_RAM_CODE_PAIRED);
            }
        }

        // The motes close in 2 pixels a tick.
        if (frame >= 0)
        {
            for (i = 0; i != ARRAY_COUNT(state->particles); i++)
            {
                PARTICLE *mote = &state->particles[i];

                if (mote->variant >= 0 && mote->y > 0)
                {
                    Sint32 size = (mote->variant >> 3) + 1;
                    Sint32 x    = (FIXEDtoINT(mote->y * slSin(mote->x))) + 64;
                    Sint32 y =
                        (FIXEDtoINT(mote->y * slCos(mote->x))) + ground.y;

                    // DEAD: never true, as the variant is not negative here;
                    // the ROM keeps the test and the store.
                    if (size <= 0)
                        size = 1;
                    EFFECT_DRAW_FLARE(draw[0], canvas, sheet, x, y, size);
                    mote->y -= 2;
                    mote->variant--;
                }
            }
        }
        EFFECT_END_TICK(state);
    }

    slHeapSlotRelease(HEAP_SLOT_RAM_CODE);
    slCloseEvent(btEffectTransferCanvas);
    btEffectEndCanvasLayer();
    slHeapSlotRelease(HEAP_SLOT_BATTLE_SHEET);
    slHeapSlotRelease(HEAP_SLOT_BATTLE_CANVAS);
    slHeapSlotRelease(HEAP_SLOT_BATTLE_EFFECT);
}

// Tick callback: when a transfer is pending, writes the canvas to BG character
// block 1 at half brightness.
void btEffectTransferHalvedCanvas(void)
{
    ELEMENT_STREAKS_STATE *state = RamHeapSlots->battleEffect;
    void                  *buf   = RamHeapSlots->battleCanvas;
    Uint32                 ime;

    IRQ_LOCK(ime);
    if (state->halvePending == 1)
    {
        state->halvePending = 0;
        IRQ_UNLOCK(ime);
        {
            void *destination = (void *)BG_CHAR_BLOCK(1);

            slColorBufferHalve(buf, destination, CANVAS_BYTES);
        }
    }
    else
    {
        IRQ_UNLOCK(ime);
    }
}

// The element streaks seeded at the start, and those drawn.
#define STREAK_SEEDS          256
#define STREAKS               64
// A streak's head starts 48 to 63 from the centre, its tail STREAK_LENGTH
// behind it.
#define STREAK_START_DISTANCE 48
#define STREAK_LENGTH         8

// Draws a tick of the element streaks, lines of light closing in on the centre
// of the canvas, and has the canvas halved into VRAM.
void btEffectDrawStreaks(void)
{
    ELEMENT_STREAKS_STATE *state = RamHeapSlots->battleEffect;
    Sint32                 frame;
    Sint32                 i;
    PLUNGE_STREAK         *streak;
    STREAK_POINT           point;
    SCREEN_POINT           head;
    SCREEN_POINT           tail;

    frame = (state->frame)++;
    if (frame == 0)
    {
        for (i = 0; i != STREAK_SEEDS; i++)
        {
            PLUNGE_STREAK *seed = &((PLUNGE_STREAK *)RamMapMetatileBuffer)[i];
            Sint32         r    = slRandom() & 15;

            seed->head          = r + STREAK_START_DISTANCE;
            seed->tail          = r + STREAK_START_DISTANCE - STREAK_LENGTH;
            seed->pitch         = slRandom();
            seed->yaw           = slRandom();
            seed->roll          = slRandom();
        }
    }
    point.y = 0;
    point.z = 0;
    for (i = 0; i != STREAKS; i++)
    {
        streak = &((PLUNGE_STREAK *)RamMapMetatileBuffer)[i];
        if (frame > i / 4 && streak->head > 0)
        {
            Sint32 fade;

            slInitMatrix();
            slRotZ(streak->roll);
            slRotX(streak->pitch);
            slRotY(streak->yaw);
            point.x = streak->head;
            btEffectPosProjectPoint((Sint32 *)&point, &head);
            head.x  += 64;
            head.y  += 80;
            point.x  = streak->tail;
            btEffectPosProjectPoint((Sint32 *)&point, &tail);
            tail.x       += 64;
            tail.y       += 80;
            streak->tail -= 4;
            streak->head -= 4;
            if (streak->tail < 0)
                streak->tail = 0;
            // The tail stops at the centre, and the head goes out once it
            // passes it.
            fade = -streak->tail / 2;
            btEffectDrawClippedCanvasLine(
                tail.x - 1, tail.y, head.x - 1, head.y, fade + 48);
            btEffectDrawClippedCanvasLine(
                tail.x, tail.y - 1, head.x, head.y - 1, fade + 48);
            btEffectDrawClippedCanvasLine(
                tail.x, tail.y, head.x, head.y, fade + 56);
        }
    }
    state->halvePending = 1;
}

// Each tick while ticks are left, darkens the battle background's 128 colours
// by one more BACKGROUND_LEVEL_STEP into BG palettes 6 to 13.
void btEffectDimBackgroundStep(void)
{
    ELEMENT_STREAKS_STATE *state  = RamHeapSlots->battleEffect;
    BATTLE_STATE          *battle = RamHeapSlots->battleState;

    if (state->fadeFrame > 0)
    {
        state->fadeStep++;
        btColorBufferScaleStub(battle->palette,
                               (void *)&BG_PLTT_COLOR(6, 0),
                               toFIXED(1)
                                   - state->fadeStep * BACKGROUND_LEVEL_STEP,
                               BATTLE_BACKGROUND_COLORS);
        state->fadeFrame--;
    }
}

// Starts the element streaks, which then draw by themselves while the battle
// runs on.
void btEffectStartElementStreaks(Sint32 kind)
{
    ELEMENT_STREAKS_STATE   *state;
    void                    *canvas;
    BATTLE_STATE            *battle;
    BATTLE_BACKGROUND_STATE *view;
    Sint32                   id;
    Sint32                   i;
    Sint32                   j;
    Sint32                   k;

    state  = slHeapSlotAllocate(HEAP_SLOT_BATTLE_EFFECT, sizeof *state);
    canvas = slHeapSlotAllocate(HEAP_SLOT_BATTLE_CANVAS, CANVAS_BYTES);
    battle = RamHeapSlots->battleState;
    view   = RamHeapSlots->battleBg;

    // Turn BG2 into a 128x128 canvas, one step a tick.
    btEffectConfigureEffectDisplay();
    view->bg1ScrollMode = BATTLE_BACKGROUND_FIXED;
    slSynch(1);
    REG_BLDCNT = 0;
    IO_WRITE_QUEUE_PUSH((Uint32)&REG_DISPCNT,
                        DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON
                            | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON,
                        IO_WRITE_HALFWORD);
    BgScrollWork[1].y = BATTLE_BACKGROUND_SCROLL_Y;
    slSynch(1);
    btBackgroundSetModeStub(BATTLE_BACKGROUND_FIXED, battle->bg, 0);
    IO_WRITE_QUEUE_PUSH((Uint32)&REG_DISPCNT,
                        DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON
                            | DISPCNT_BG1_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON
                            | DISPCNT_WIN1_ON,
                        IO_WRITE_HALFWORD);
    slSynch(1);
    REG_BG2CNT = BGCNT_CHAR_BASE(1) | BGCNT_256_COLORS | BGCNT_SCREEN_BASE(7);
    IO_WRITE_QUEUE_PUSH((Uint32)&REG_DISPCNT,
                        DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON
                            | DISPCNT_BG1_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON
                            | DISPCNT_WIN1_ON,
                        IO_WRITE_HALFWORD);
    btCameraSetViewStub(0, 0, 0, BATTLE_ZOOM_NORMAL);
    view->bg1ScrollMode = BATTLE_BACKGROUND_NONE;
    slSynch(1);
    btEffectSetupCanvasWindows();
    REG_BG2PA = Q_8_8(1);
    REG_WININ = EFFECT_WIN0_LAYERS | WININ_WIN1_BG0 | WININ_WIN1_BG2
              | WININ_WIN1_OBJ | WININ_WIN1_CLR;
    IO_WRITE_QUEUE_PUSH(
        (Uint32)&REG_DISPCNT, EFFECT_DISPCNT, IO_WRITE_HALFWORD);

    i = 0;
    for (k = 0; k != CANVAS_TILES; k++)
    {
        for (j = 0; j != 8; j++, i += 2)
        {
            Sint32 entry;

            entry = (Sint16)(((k * CANVAS_TILES + j * 2 + 1) << 8)
                             | ((k * 8 + j) * 2));
            *(volatile Uint16 *)(BG_SCREEN_BLOCK(7) + i) = (Uint16)entry;
        }
    }
    slWordsClear(canvas, CANVAS_BYTES);
    slWordsClear((void *)BG_CHAR_BLOCK(1), CANVAS_BYTES);
    slSynch(1);

    switch (kind)
    {
        case ELEMENT_VENUS  : id = RESOURCE_YELLOW_PALETTE_B; break;
        case ELEMENT_MERCURY: id = RESOURCE_CRYSTAL_SHEET; break;
        case ELEMENT_MARS   : id = RESOURCE_EMBER_STREAK_SHEET; break;
        case ELEMENT_JUPITER: id = RESOURCE_VIOLET_PALETTE_D; break;
        case ELEMENT_NONE   :
        default             : id = RESOURCE_DUST_PUFF_SHEET; break;
    }
    slWordsCopyEntry(
        (void *)BG_PLTT, slResourceGetTableEntry(id), SHEET_PALETTE_BYTES);

    // Fade the background over 24 ticks, and draw and halve the streaks every
    // tick.
    state->fadeFrame = BACKGROUND_DARKEN_TICKS;
    state->fadeStep  = 0;
    slSetEvent(btEffectDimBackgroundStep, EVENT_PASS_TICK);
    state->halvePending = 0;
    slSetEvent(btEffectTransferHalvedCanvas, EVENT_PASS_VBLANK);
    state->frame = 0;
    slSetEvent(btEffectDrawStreaks, EVENT_PASS_TICK);
}

// Ends the element streaks: removes their three events, clears the canvas in
// VRAM and frees what they took.
void btEffectEndElementStreaks(void)
{
    slCloseEvent(btEffectDrawStreaks);
    slCloseEvent(btEffectTransferHalvedCanvas);
    slCloseEvent(btEffectDimBackgroundStep);
    slWordsClear((void *)BG_CHAR_BLOCK(1), CANVAS_BYTES);
    slHeapSlotRelease(HEAP_SLOT_BATTLE_CANVAS);
    slHeapSlotRelease(HEAP_SLOT_BATTLE_EFFECT);
}
