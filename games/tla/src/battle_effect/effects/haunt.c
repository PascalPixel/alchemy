// Haunt and the orbiting spirals.

#include "../battle_effect_internal.h"

// The spirits scattered at the start, up to 64 pixels from their centre.
#define HAUNT_SCATTERED 512
#define HAUNT_SPIRITS   8  // evil spirits drawn around each target
#define HAUNT_SLOTS     64 // particles reserved for each target

// Evil spirits (SkullSheet's skulls, smeared pink by the ripple) close in on
// each target in turn.
//
// Abilities: Haunt.
void btEffectRunHaunt(BATTLE_EFFECT_PARM *args)
{
    Sint32               k;
    SCREEN_POINT         screenPos;
    FIXED                point[3];
    BATTLE_EFFECT_STATE *state;
    void                *canvas;
    Sint32               frame;
    DRAW_RECTANGLE       draw[2];
    BATTLE_CAMERA       *camera;
    Sint32               i;

    state  = RamHeapSlots->battleEffect;
    canvas = RamHeapSlots->battleCanvas;
    btEffectStartCanvasLayer(0);
    btResourceLoadAndDecompress(RESOURCE_SKULL_SHEET, state->sheet, 1, 1);
    slWordsCopyEntry((void *)BG_PLTT,
                     slResourceGetTableEntry(RESOURCE_PINK_BURST_SHEET),
                     SHEET_PALETTE_BYTES);
    btEffectBuildCanvasBlitters(0, draw);
    slSetEvent(btEffectArmBg2AffineHBlankDMA, EVENT_PASS_VBLANK);
    EFFECT_START_TRANSFER(state, CANVAS_COPY_AND_DARKEN, CANVAS_FILL_WORD(4));

    // Scatter every spirit up to 64 pixels from its centre.
    for (i = 0; i != HAUNT_SCATTERED; i++)
    {
        SET_POSITION(&PARTICLES[i],
                     ((slRandom() & 255) - 127) << 15,
                     ((slRandom() & 255) - 127) << 15,
                     ((slRandom() & 255) - 127) << 15);
    }
    slSoundPlayStub(SE_SWIRL);

    for (frame = 0; frame != args->targetCount * 32 + 64; frame++)
    {
        Sint32 *row;

        camera = RamHeapSlots->cameraState;
        if (frame == 92)
            EFFECT_SHOW_DAMAGE(0);

        // Ripple the canvas line by line.
        row = state->bg2xLines;
        if (args->side == EFFECT_SIDE_ENEMIES)
        {
            for (i = 0; i != DISPLAY_HEIGHT; i++)
                *row++ = CANVAS_WAVE_BG2X(
                    toFIXED(6) - slSin((frame + i) * (TRIG_TURN / 32)) * 6);
        }
        else
        {
            for (i = 0; i != DISPLAY_HEIGHT; i++)
                *row++ =
                    CANVAS_WAVE_BG2X(slSin((frame + i) * (TRIG_TURN / 32)) * 6);
        }

        EFFECT_FOR_EACH_TARGET(k, args)
        {
            MOTION_OBJECT *target = btObjectGetStub(args->targets[k])->object;

            // Spin the spirits about a point 20 pixels above the target.
            EFFECT_VIEW_FROM_CAMERA(camera);
            SET_VECTOR(point, target->x, toFIXED(20), target->z);
            slMatrixTranslateVector(point);
            if (frame > k * 32)
            {
                slRotX(frame << 9);
                if (frame == k * 32 + 32)
                    btEffectTintBattler(args->targets[k],
                                        SPRITE_COLOR_WHITE,
                                        POSE_DAMAGE,
                                        k,
                                        32);

                // Each spirit steps a part of its distance nearer the centre,
                // and is gone once it arrives.
                for (i = 0; i != HAUNT_SPIRITS; i++)
                {
                    PARTICLE *spirit = &PARTICLES[k * HAUNT_SLOTS + i];

                    if (frame > (k * 8 + i) * 4)
                    {
                        Sint32 x        = (spirit->x >> 8) * (spirit->x >> 8);
                        Sint32 y        = (spirit->y >> 8) * (spirit->y >> 8);
                        Sint32 z        = (spirit->z >> 8) * (spirit->z >> 8);
                        Sint32 distance = slSquartIWRAM(x + y + z) >> 8;

                        if (distance != 0)
                        {
                            btEffectPosProjectPoint((Sint32 *)spirit,
                                                    &screenPos);
                            screenPos.x >>= 1;
                            draw[0](canvas,
                                    state->sheet + i % 3 * PICTURE_BYTES(SKULL),
                                    screenPos.x - SKULL_WIDTH / 2,
                                    screenPos.y - SKULL_HEIGHT / 2,
                                    SKULL_WIDTH,
                                    SKULL_HEIGHT);
                            spirit->x -= spirit->x / distance;
                            spirit->y -= spirit->y / distance;
                            spirit->z -= spirit->z / distance;
                            spirit->variant++;
                        }
                    }
                }
            }
        }
        EFFECT_END_TICK(state);
    }

    slCloseEvent(btEffectTransferCanvas);
    slCloseEvent(btEffectArmBg2AffineHBlankDMA);
    EFFECT_RELEASE_BLITTERS();
    btEffectEndCanvasLayer();
}

// The spirals: ORBITING_SPIRALS a quarter turn apart, circling
// ORBITING_SPIRALS_RADIUS pixels out, each target's ORBITING_SPIRALS_INTERVAL
// ticks after the one before and for ORBITING_SPIRALS_LIFE ticks less one.
#define ORBITING_SPIRALS               4
#define ORBITING_SPIRALS_RADIUS        16
#define ORBITING_SPIRALS_INTERVAL      16
#define ORBITING_SPIRALS_LIFE          60
// The canvas's scroll on the party side until the first tick's wave rows
// replace it, 8 pixels short of NARROW_CANVAS_PARTY_X.
#define ORBITING_SPIRALS_PARTY_START_X (NARROW_CANVAS_PARTY_X - 8)

// Unused: no row of AbilityBattleEffects in either game names its kind, and the
// handler table is reached with no other kind (btEffectRunFromTable), so the
// player never sees it. Its code draws the spirals about the point 40 pixels
// above each target, one target after another, turning a 128th of a turn a
// tick; each target takes its damage pose 32 ticks into its turn.
void btEffectRunUnusedOrbitingSpirals(BATTLE_EFFECT_PARM *args)
{
    BATTLE_EFFECT_STATE *state;
    void                *canvas;
    DRAW_RECTANGLE       draw[2];
    FIXED                point[3];
    SCREEN_POINT         screen;
    Sint32               member;
    Sint32               offsetX;
    Sint32               frame;

    state  = RamHeapSlots->battleEffect;
    canvas = RamHeapSlots->battleCanvas;
    EFFECT_START_NARROW_CANVAS(0);
    btResourceLoadAndDecompress(RESOURCE_SPIRAL_SHEET, state->sheet, 1, 1);
    EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, BLITTER_MAX);
    draw[0] = RamHeapSlots->ramCode;
    EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                        EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP,
                        BLITTER_MAX);
    draw[1] = RamHeapSlots->ramCodePaired;
    slSetEvent(btEffectArmBg2AffineHBlankDMA, EVENT_PASS_VBLANK);
    EFFECT_START_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
    if (args->side == EFFECT_SIDE_PARTY)
    {
        REG_BG2X = -(ORBITING_SPIRALS_PARTY_START_X << 8);
        offsetX  = -NARROW_CANVAS_PARTY_X;
    }
    else
    {
        offsetX = 0;
    }

    for (frame = 0;
         frame != (args->targetCount * ORBITING_SPIRALS_INTERVAL) + 48;
         frame++)
    {
        BATTLE_CAMERA *camera;
        Sint32        *row;
        Sint32         i;

        camera = RamHeapSlots->cameraState;
        row    = state->bg2xLines;
        if (args->side == EFFECT_SIDE_ENEMIES)
        {
            for (i = 0; i != DISPLAY_HEIGHT; i++)
                *row++ = CANVAS_WAVE_BG2X(
                    toFIXED(8) - slSin((frame + i) * (TRIG_TURN / 64)) * 8);
        }
        else
        {
            for (i = 0; i != DISPLAY_HEIGHT; i++)
                *row++ =
                    CANVAS_WAVE_BG2X(slSin((frame + i) * (TRIG_TURN / 64)) * 8)
                    - (NARROW_CANVAS_PARTY_X << 8);
        }

        EFFECT_VIEW_FROM_CAMERA(camera);
        EFFECT_FOR_EACH_TARGET(member, args)
        {
            MOTION_OBJECT *target;

            target = btObjectGetStub(args->targets[member])->object;
            if (frame > member * ORBITING_SPIRALS_INTERVAL
                && frame < (member * ORBITING_SPIRALS_INTERVAL)
                               + ORBITING_SPIRALS_LIFE)
            {
                Sint32 spin;

                if (frame == (member * ORBITING_SPIRALS_INTERVAL) + 32)
                    btEffectTintBattler(args->targets[member],
                                        SPRITE_COLOR_NORMAL,
                                        POSE_DAMAGE,
                                        TINT_KEEP,
                                        0);
                SET_VECTOR(point, target->x, toFIXED(40), target->z);
                btEffectPosProjectPoint(point, &screen);

                for (i = 0; i != ORBITING_SPIRALS; i++)
                {
                    Sint32 x;
                    Sint32 y;
                    Sint32 half;

                    spin = frame * (TRIG_TURN / 128)
                         + i * (TRIG_TURN / ORBITING_SPIRALS);
                    x = (screen.x
                         + FIXEDtoINT(slSin(spin) * ORBITING_SPIRALS_RADIUS))
                      + offsetX;
                    y = screen.y
                      + FIXEDtoINT(slCos(spin) * ORBITING_SPIRALS_RADIUS);
                    half = frame / 16;
                    draw[half & 1](canvas,
                                   state->sheet
                                       + (frame / 4 - half * 4)
                                             * PICTURE_BYTES(SPIRAL),
                                   x - SPIRAL_WIDTH / 2,
                                   y - SPIRAL_HEIGHT / 2,
                                   SPIRAL_WIDTH,
                                   SPIRAL_HEIGHT);
                }
            }
        }
        EFFECT_PRESENT_CANVAS(state);
    }

    slCloseEvent(btEffectTransferCanvas);
    slCloseEvent(btEffectArmBg2AffineHBlankDMA);
    EFFECT_RELEASE_BLITTERS();
    btEffectEndCanvasLayer();
}

#undef HAUNT_SCATTERED
#undef HAUNT_SPIRITS
#undef HAUNT_SLOTS
#undef ORBITING_SPIRALS
#undef ORBITING_SPIRALS_RADIUS
#undef ORBITING_SPIRALS_INTERVAL
#undef ORBITING_SPIRALS_LIFE
#undef ORBITING_SPIRALS_PARTY_START_X
