// Condemn.

#include "../battle_effect_internal.h"
#include "../effect_canvas.h"
#include "../effect_pictures.h"
#include "resource_ids.h"
#include "battle/battle_actor.h"
#include "battle/battle_camera.h"
#include "battle/battle_state.h"
#include "field/actor.h"
#include "field/stubs.h"
#include "sound/stubs.h"

#define CONDEMN_TICKS                      132
// The reaper's first two passes, in ticks; it fades out, rippling harder, over
// the last CONDEMN_FADE_TICKS of each.
#define CONDEMN_PASS_TICKS                 32
#define CONDEMN_FADE_TICKS                 16
// The reaper swings, in a white flash.
#define CONDEMN_SWING_TICK                 88
// The falling target bounces.
#define CONDEMN_BOUNCE_TICK                120
// How far the reaper sways across and up and down as it circles, in pixels.
#define CONDEMN_SWAY_X                     16
#define CONDEMN_SWAY_Y                     4

// Where `picture`, one of the reaper's seven pictures, is drawn
// (REAPER_PICTURE_X), by the casting side's `column` and `row`.
#define CONDEMN_PICTURE_X(column, picture) CondemnPictureX[(column)][(picture)]
#define CONDEMN_PICTURE_Y(row, picture)    CondemnPictureY[(row)][(picture)]

// A hooded reaper with a scythe sways across the screen three times, fading out
// through a ripple, the last pass over the first target; the screen flashes
// white, the reaper swings, and the red crescent its scythe leaves fades while
// the target is knocked back.
//
// Abilities: Condemn.
void btEffectRunCondemn(BATTLE_EFFECT_PARM *args)
{
    void               **slots  = &HeapSlots[HEAP_SLOT_BATTLE_EFFECT];
    void               **cursor = slots;
    BATTLE_EFFECT_STATE *state  = *cursor++;
    void                *canvas = *cursor;
    Uint8               *sheet;
    void                *cells;
    BLITTER_PAIR         draw;
    ACTOR               *target;
    // LEFTOVER(frame): position[1], which the ROM's frame reserves and never
    // * touches.
    SCREEN_POINT         pos[2];
    FIXED                swayCenter[2];
    Sint32               drawReaper;
    Sint32               pictureColumn;
    Uint8                pictureRow;
    Sint32               enemyIndex = 0;
    Sint32               frame;

    {
        // The canvas is cleared to 0 as the transfer starts.
        Sint32 transferValue = 0;

        state->args          = args;
        btEffectStartTiledCanvas(0);
        REG_BG2PA    = Q_8_8(1);
        REG_BLDALPHA = EFFECT_BLEND_ADD;

        sheet        = slResourceGetTableEntry(RESOURCE_REAPER_SHEET);
        slWordsCopy(BG_PLTT, sheet, SHEET_PALETTE_BYTES);
        sheet = sheet + SHEET_PALETTE_BYTES;
        slDecompressTaggedLZ(sheet, state->sheet);
        cells = RamMapGridMetatileBuffer;
        sheet = slResourceGetTableEntry(RESOURCE_RED_CRESCENT_SHEET_A);
        sheet = sheet + SHEET_PALETTE_BYTES;
        slDecompressTaggedLZ(sheet, cells);
        EFFECT_LOAD_BLITTER(
            HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, COMPOSITE_TRANSPARENT);
        draw[0] = EFFECT_BLITTER(HEAP_SLOT_RAM_CODE);
        EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                            EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_X,
                            COMPOSITE_TRANSPARENT);
        draw[1] = EFFECT_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED);
        slSetEvent(btEffectArmBg2AffineHBlankDMA, EVENT_PASS_VBLANK);
        EFFECT_START_TRANSFER(state, CANVAS_COPY_AND_CLEAR, transferValue);
    }
    drawReaper = 1;
    if (state->args->side == EFFECT_SIDE_PARTY)
    {
        swayCenter[0] = -toFIXED(80);
    }
    else
    {
        swayCenter[0] = toFIXED(112);
    }
    swayCenter[1] = -toFIXED(32);
    for (frame = 0; frame != CONDEMN_TICKS; frame++)
    {
        Sint32  spin;
        Sint32  screenX;
        Sint32  screenY;
        Sint32  ripple;
        Sint32  lineOffset;
        Sint32  angle;
        Sint32  i;
        Sint32 *scanline;

        spin    = frame * (TRIG_TURN / 128);
        screenX = FIXEDtoINT(swayCenter[0])
                + FIXEDtoINT(slSin(spin) * CONDEMN_SWAY_X) + 48;
        screenY = FIXEDtoINT(swayCenter[1])
                + FIXEDtoINT(slCos(spin) * CONDEMN_SWAY_Y) + 16;
        if (frame == CONDEMN_SWING_TICK)
        {
            slSoundPlayStub(SE_HEAVY_IMPACT);
        }
        // The second pass, lower and further across.
        if (frame == CONDEMN_PASS_TICKS)
        {
            if (state->args->side == EFFECT_SIDE_PARTY)
            {
                swayCenter[0] = -toFIXED(32);
            }
            else
            {
                swayCenter[0] = toFIXED(72);
            }
            swayCenter[1] = toFIXED(24);
            drawReaper    = 0;
        }
        if (frame == CONDEMN_PASS_TICKS + 1)
        {
            REG_BLDALPHA = EFFECT_BLEND_ADD;
            drawReaper   = 1;
        }
        // The last pass, on the first target.
        if (frame == 2 * CONDEMN_PASS_TICKS)
        {
            btProjectionScaledUnit(state->args->targets[0], pos);
            if (state->args->side == EFFECT_SIDE_PARTY)
            {
                swayCenter[0] = INTtoFIXED(pos[0].x - 128);
            }
            else
            {
                swayCenter[0] = INTtoFIXED(pos[0].x - 64);
            }
            swayCenter[1] = 0;
            drawReaper    = 0;
        }
        if (frame == 2 * CONDEMN_PASS_TICKS + 1)
        {
            REG_BLDALPHA = EFFECT_BLEND_ADD;
            drawReaper   = 1;
        }
        // Each of the first two passes ripples harder as the reaper fades out.
        scanline = state->bg2xLines;
        ripple   = 0;
        if (frame < CONDEMN_PASS_TICKS)
        {
            if (frame >= CONDEMN_PASS_TICKS - CONDEMN_FADE_TICKS)
            {
                ripple =
                    (frame - (CONDEMN_PASS_TICKS - CONDEMN_FADE_TICKS)) * 2;
                REG_BLDALPHA =
                    EFFECT_BLEND_CANVAS(CONDEMN_PASS_TICKS - 1 - frame);
            }
        }
        else if (frame < 2 * CONDEMN_PASS_TICKS)
        {
            if (frame >= 2 * CONDEMN_PASS_TICKS - CONDEMN_FADE_TICKS)
            {
                ripple =
                    (frame - (2 * CONDEMN_PASS_TICKS - CONDEMN_FADE_TICKS)) * 2;
                REG_BLDALPHA =
                    EFFECT_BLEND_CANVAS(2 * CONDEMN_PASS_TICKS - 1 - frame);
            }
        }
        if (ripple < 0)
        {
            ripple = 0;
        }

        // The reaper moves by scrolling the canvas line by line, not by where
        // it is drawn.
        i          = 0;
        lineOffset = (6 - screenX) << 8;
        angle      = frame * (TRIG_TURN / 32);
        for (; i != DISPLAY_HEIGHT; i++)
        {
            *scanline++  = lineOffset - CANVAS_WAVE_BG2X(slSin(angle) * ripple);
            angle       += TRIG_TURN / 32;
        }
        if (drawReaper != 0)
        {
            // Enemies use the first set of offsets on both axes. The party
            // changes only the horizontal offsets.
            if (state->args->side == EFFECT_SIDE_ENEMIES)
            {
                pictureColumn = enemyIndex;
                pictureRow    = enemyIndex;
            }
            else
            {
                pictureColumn = 1;
                pictureRow    = 0;
            }
            if (frame < CONDEMN_SWING_TICK)
            {
                draw[state->args->side](canvas,
                                        state->sheet,
                                        CONDEMN_PICTURE_X(pictureColumn, 0),
                                        CONDEMN_PICTURE_Y(pictureRow, 0)
                                            + screenY,
                                        REAPER_SHEET_RAISED_WIDTH,
                                        REAPER_SHEET_RAISED_HEIGHT);
            }
            else
            {
                if (frame <= 91)
                {
                    draw[state->args->side](canvas,
                                            state->sheet,
                                            CONDEMN_PICTURE_X(pictureColumn, 0),
                                            CONDEMN_PICTURE_Y(pictureRow, 0)
                                                + screenY,
                                            REAPER_SHEET_RAISED_WIDTH,
                                            REAPER_SHEET_RAISED_HEIGHT);
                }
                EFFECT_DRAW_PICTURE(draw[state->args->side],
                                    canvas,
                                    state->sheet,
                                    REAPER_SHEET_SWUNG,
                                    CONDEMN_PICTURE_X(pictureColumn, 1),
                                    CONDEMN_PICTURE_Y(pictureRow, 1) + screenY);
                // Two ticks each: the white flash, the swung crescent, then the
                // crescent fading in four pictures.
                if (frame >= 88 && frame <= 89)
                {
                    slWordsFill(canvas,
                                CANVAS_BYTES,
                                CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
                }
                if (frame >= 90 && frame <= 91)
                {
                    EFFECT_DRAW_PICTURE(draw[state->args->side],
                                        canvas,
                                        state->sheet,
                                        REAPER_SHEET_CRESCENT,
                                        CONDEMN_PICTURE_X(pictureColumn, 2),
                                        CONDEMN_PICTURE_Y(pictureRow, 2)
                                            + screenY);
                }
                if (frame >= 92 && frame <= 93)
                {
                    EFFECT_DRAW_PICTURE(draw[state->args->side],
                                        canvas,
                                        RamMapGridMetatileBuffer,
                                        RED_CRESCENT_FADE_A,
                                        CONDEMN_PICTURE_X(pictureColumn, 3),
                                        CONDEMN_PICTURE_Y(pictureRow, 3)
                                            + screenY);
                }
                if (frame >= 94 && frame <= 95)
                {
                    EFFECT_DRAW_PICTURE(draw[state->args->side],
                                        canvas,
                                        RamMapGridMetatileBuffer,
                                        RED_CRESCENT_FADE_B,
                                        CONDEMN_PICTURE_X(pictureColumn, 4),
                                        CONDEMN_PICTURE_Y(pictureRow, 4)
                                            + screenY);
                }
                if (frame >= 96 && frame <= 97)
                {
                    EFFECT_DRAW_PICTURE(draw[state->args->side],
                                        canvas,
                                        RamMapGridMetatileBuffer,
                                        RED_CRESCENT_FADE_C,
                                        CONDEMN_PICTURE_X(pictureColumn, 5),
                                        CONDEMN_PICTURE_Y(pictureRow, 5)
                                            + screenY);
                }
                if (frame >= 98 && frame <= 99)
                {
                    EFFECT_DRAW_PICTURE(draw[state->args->side],
                                        canvas,
                                        RamMapGridMetatileBuffer,
                                        RED_CRESCENT_FADE_D,
                                        CONDEMN_PICTURE_X(pictureColumn, 6),
                                        CONDEMN_PICTURE_Y(pictureRow, 6)
                                            + screenY);
                }
            }
        }
        // Knock the target back.
        if (frame == CONDEMN_SWING_TICK)
        {
            target            = btObjectGetStub(state->args->targets[0])->actor;
            target->velocityY = toFIXED(1);
            target->acceleration  = toFIXED(2);
            target->speedLimit    = toFIXED(2);
            target->gravity       = 0;
            target->steeringFlags = 0;
            target->snapToTarget  = 0;
            fdActorSetMoveTargetStub(
                target, target->x.fixed << 1, 0, target->z.fixed);
            btEffectTintBattler(
                state->args->targets[0], TINT_KEEP, POSE_DAMAGE, TINT_KEEP, 0);
        }
        if (frame == CONDEMN_BOUNCE_TICK)
        {
            btObjectGetStub(state->args->targets[0])->actor->gravity =
                BATTLE_UNIT_GRAVITY;
        }
        EFFECT_PRESENT_CANVAS(state);
    }
    // Finish: the events, then the battle background reloaded, darkened as a
    // canvas leaves it, which repairs nothing this effect changed. XXX (no
    // evidence): why Condemn reloads the background; the reload puts back the
    // picture already there, so nothing the game shows says why.
    slCloseEvent(btEffectTransferCanvas);
    slCloseEvent(btEffectArmBg2AffineHBlankDMA);
    btBackgroundLoadStub(BATTLE_BACKGROUND_FIXED,
                         BattleStateWork->bg,
                         BACKGROUND_DARKENED_LEVEL);
    EFFECT_RELEASE_BLITTERS();
    btEffectEndCanvasLayer();
}
