// The Doom Dragon's change of form (and two unused no-ops before it).

#include "../battle_effect_internal.h"
#include "../effect_canvas.h"
#include "../effect_models.h"
#include "../effect_pictures.h"
#include "battle/formations.h"

// The form change's four waves: when each starts, how fast it grows and how far
// it is stretched.
extern const Uint8 FormChangeWaveStarts[];
extern const Uint8 FormChangeWaveGrowth[];
extern const Uint8 FormChangeWaveStretch[];

// The form change's flashes, in the effect scratch.
#define FLASHES              ((PARTICLE *)EffectScratch)
// Rays of light that spin out from a point, each a tapered beam that widens and
// narrows over LIGHT_RAY_TICKS.
#define LIGHT_RAYS           16
#define LIGHT_RAY_TICKS      48
// The brightest a band of light is shaded: a quarter of the way to
// MODEL_SHADE_INVISIBLE.
#define BAND_SHADE_BRIGHTEST (MODEL_SHADE_INVISIBLE / 4)

// Unused: does nothing; nothing calls it.
UNUSED void btEffectNoOperationA(void)
{
}

// Unused: does nothing; nothing calls it.
UNUSED void btEffectNoOperationB(void)
{
}

// Where GlowBandTextureA is decoded in the effect's pictures.
#define FORM_CHANGE_GLOW_BAND    12288
// Where BillowTexture, the columns' texture, is decoded in the map cell buffer.
#define FORM_CHANGE_BILLOW       (RamMapMetatileBuffer + 8192)
// The tick the change bursts: the screen shakes, flashes burst and the columns
// start to rise. At FORM_CHANGE_SWAP the battle swaps in the next form.
#define FORM_CHANGE_BURST        48
#define FORM_CHANGE_SWAP         62
// The flashes: FORM_CHANGE_FLASHES of them, two a tick from the burst, each
// thrown at FORM_CHANGE_FLASH_SPEED eighths of a pixel a tick and up to as much
// again at random, and each showing FlashBurstSheet's FLASH_BURST_PICTURE_COUNT
// pictures for FLASH_PICTURE_TICKS apiece. The burst first frees
// FORM_CHANGE_FLASH_SLOTS.
#define FORM_CHANGE_FLASHES      16
#define FORM_CHANGE_FLASH_SLOTS  64
#define FORM_CHANGE_FLASH_SPEED  32
#define FLASH_PICTURE_TICKS      3
// The glow's largest radius: it widens a pixel a tick from 8.
#define FORM_CHANGE_GLOW_RADIUS  64
// How long the change plays; after the last form it runs on while the screen
// whitens.
#define FORM_CHANGE_TICKS        76
#define FORM_CHANGE_FINALE_TICKS 100
// The level the last form's change fills the canvas with after each copy, as
// the screen whitens.
#define FORM_CHANGE_FINALE_LEVEL 16
// How far the columns lean.
#define FORM_CHANGE_COLUMN_TILT  1000

// The Doom Dragon's change of form, played over the dragon once a form is
// beaten. A glow widens over it while rays of light spin out from it, and it
// flashes white; at FORM_CHANGE_BURST the screen shakes, flashes burst upward
// and four columns of light rise from the ground one after another, spinning.
// After its first and second forms (FORMATION_DOOM_DRAGON_A and B) the glow
// stands to its right and to its left, and the battle swaps in the next form at
// FORM_CHANGE_SWAP; after its last (FORMATION_DOOM_DRAGON_C) the glow stands
// over it, the screen whitens, and it puts the battle's view back itself.
void btEffectRunFormChange(BATTLE_EFFECT_PARM *args, Sint32 kind)
{
    SCREEN_POINT         center;
    MODEL_TEXTURE        texture;
    BATTLE_EFFECT_STATE *state;
    void                *canvas;
    DRAW_RECTANGLE       draw[2];
    Sint32               ticks;
    Sint32               frame;
    Sint32               index;
    Sint32               i;

    state =
        slHeapSlotAllocate(HEAP_SLOT_BATTLE_EFFECT, BATTLE_EFFECT_STATE_SIZE);
    canvas = slHeapSlotAllocate(HEAP_SLOT_BATTLE_CANVAS, CANVAS_BYTES);
    state->framesSinceTransfer = 1;
    btEffectStartCanvasLayer(0);
    REG_BLDALPHA = EFFECT_BLEND_ADD;
    EFFECT_LOAD_BLITTER(
        HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, BLITTER_ADDITIVE);
    draw[0] = RamHeapSlots->ramCode;
    btResourceLoadAndDecompress(RESOURCE_FLASH_BURST_SHEET, state->sheet, 1, 0);
    btResourceLoadAndDecompress(RESOURCE_GLOW_BAND_TEXTURE_A,
                                state->sheet + FORM_CHANGE_GLOW_BAND,
                                0,
                                0);
    btResourceLoadAndDecompress(
        RESOURCE_BILLOW_TEXTURE, FORM_CHANGE_BILLOW, 0, 0);
    EFFECT_START_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
    state->fadeFrame = BACKGROUND_DARKEN_TICKS;
    state->fadeStep  = 0;

    ticks            = FORM_CHANGE_FINALE_TICKS;
    if (kind != FORMATION_DOOM_DRAGON_C)
        ticks = FORM_CHANGE_TICKS;
    for (frame = 0; frame != ticks; frame++)
    {
        index = (frame - FORM_CHANGE_BURST) * 2;
        // The effect's centre, beside or above the dragon.
        btEffectPosProjectBattler(args->user, &center);
        if (kind == FORMATION_DOOM_DRAGON_A)
        {
            center.x += 40;
            center.y -= 24;
        }
        else if (kind == FORMATION_DOOM_DRAGON_B)
        {
            center.x -= 16;
            center.y -= 24;
        }
        else
        {
            // LEFTOVER(template): the third arm steps x by 0, as the two
            // sibling Doom Dragon arms above step both x and y; as center.y -=
            // 48 alone.
            center.x += 0;
            center.y -= 48;
        }

        if (frame == 0)
        {
            EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
            if (kind == FORMATION_DOOM_DRAGON_B)
                slWordsCopyEntry(
                    (void *)BG_PLTT,
                    slResourceGetTableEntry(RESOURCE_ORANGE_PALETTE_B),
                    SHEET_PALETTE_BYTES);
            else
                slWordsCopyEntry(
                    (void *)BG_PLTT,
                    slResourceGetTableEntry(RESOURCE_ORANGE_PALETTE_C),
                    SHEET_PALETTE_BYTES);
            // DEAD: inside tick 0's block this test is always true; the ROM
            // keeps its compare.
            if (frame == 0)
                slSoundPlayStub(SE_SPIN);
        }
        if (frame == FORM_CHANGE_BURST)
            slSoundPlayStub(SE_CLATTER);
        // The dragon roars after the burst, and shows white from tick 32 to 68.
        if (frame == 56)
            slSoundPlayStub(SE_BOSS_ROAR);
        if (frame == 32)
            btEffectTintBattler(
                args->user, SPRITE_COLOR_WHITE, TINT_KEEP, TINT_KEEP, -1);
        if (frame == 68)
            btEffectTintBattler(
                args->user, SPRITE_COLOR_NORMAL, TINT_KEEP, TINT_KEEP, -1);
        if (kind == FORMATION_DOOM_DRAGON_C)
        {
            // After the last form the screen whitens.
            if (frame >= FORM_CHANGE_SWAP)
            {
                EFFECT_SET_TRANSFER(state,
                                    CANVAS_COPY_AND_CLEAR,
                                    CANVAS_FILL_WORD(FORM_CHANGE_FINALE_LEVEL));
                btPaletteBrightenBgEntries(2, 2, 2);
            }
        }
        else if (frame == FORM_CHANGE_SWAP)
        {
            btChangeEnemyFormStub(kind);
        }

        // The burst: shake, flash the canvas, and burst two flashes a tick from
        // a point near the centre.
        if (frame >= FORM_CHANGE_BURST)
        {
            PARTICLE *flashes;

            if (frame == FORM_CHANGE_BURST)
            {
                {
                    Uint8 *variant = PARTICLE_VARIANTS(FLASHES);

                    for (i = 0; i != FORM_CHANGE_FLASH_SLOTS; i++)
                    {
                        btWriteParticleVariant(variant, -1);
                        btAdvanceParticleVariant(&variant);
                    }
                }
                state->shakeFrame = 8;
                slWordsFillEntry(canvas,
                                 CANVAS_VIEW_BYTES,
                                 CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
            }
            flashes = FLASHES;
            if (frame >= FORM_CHANGE_BURST
                && frame < FORM_CHANGE_BURST + FORM_CHANGE_FLASHES / 2)
            {
                Sint32    x = toFIXED((slRandom() & 63) + center.x / 2 - 32);
                Sint32    y = toFIXED((slRandom() & 31) + center.y);
                Sint32    k = 0;
                // Each flash starts within 8 pixels of the point.
                Sint32    spread = 15;
                PARTICLE *burst  = &flashes[index];

                for (; k != 2; k++)
                {
                    PARTICLE *flash = &burst[k];
                    Sint32    speed = FORM_CHANGE_FLASH_SPEED - 1;
                    Sint32    angle;

                    speed    &= slRandom();
                    angle     = slRandom();

                    flash->x  = x + toFIXED((slRandom() & spread) - 8);
                    flash->y  = y + toFIXED((slRandom() & spread) - 8);
                    flash->velocityX =
                        slSin(angle) * (speed + FORM_CHANGE_FLASH_SPEED) >> 3;
                    flash->velocityY =
                        slCos(angle) * (speed + FORM_CHANGE_FLASH_SPEED) >> 3;
                    flash->variant = 0;
                }
            }
            {
                PARTICLE *flash = flashes;

                for (i = 0; i != FORM_CHANGE_FLASHES; i++, flash++)
                {
                    if (flash->variant >= 0
                        && flash->variant < FLASH_BURST_PICTURE_COUNT
                                                * FLASH_PICTURE_TICKS)
                    {
                        draw[0](canvas,
                                state->sheet
                                    + flash->variant / FLASH_PICTURE_TICKS
                                          * PICTURE_BYTES(FLASH_BURST),
                                FIXED_INTEGER_PART(flash->x) - 16,
                                FIXED_INTEGER_PART(flash->y) - 48,
                                FLASH_BURST_WIDTH,
                                FLASH_BURST_HEIGHT);
                        btParticleAdvanceWithGravity2D(
                            flash, 62, -toFIXED(1) / 32);
                        flash->variant++;
                    }
                }
            }
        }

        // DEAD: tick never falls below 0; the ROM keeps the compare and branch.
        if (frame >= 0)
        {
            FIXED         cx = toFIXED(center.x / 2);
            FIXED         cy = toFIXED(center.y);
            RENDER_MODEL *model;
            void         *corners;
            Sint32        shade;

            // The glow widens until it reaches FORM_CHANGE_GLOW_RADIUS, and
            // shows until tick 64.
            if (frame <= 63)
            {
                Sint32 size   = FORM_CHANGE_GLOW_RADIUS * 2;
                Sint32 radius = frame + 8;

                if (radius <= FORM_CHANGE_GLOW_RADIUS)
                {
                    size = radius * 2;
                    btEffectDrawShadedDiscQuarter(
                        RamMapMetatileBuffer, size, toFIXED(1));
                }
                btCanvasBlitMirroredQuarters(
                    RamMapMetatileBuffer, FIXEDtoINT(cx), FIXEDtoINT(cy), size);
            }

            // Each ray has an angle (x), a spin (y) and an age (variant), each
            // starting 2 ticks after the last.
            if (frame == 0)
            {
                for (i = 0; i != LIGHT_RAYS; i++)
                {
                    PARTICLE *ray = &state->particles[i];

                    ray->x        = slRandom() & TRIG_ANGLE_MASK;
                    ray->y        = (slRandom() & 255) + 128;
                    if (slRandom() & 1)
                        ray->y = -ray->y;
                    ray->variant = -4 * i;
                }
            }

            corners           = slHeapAllocateEWRAM(512);
            model             = btRenderAllocateModelList(1);
            texture.logWidth  = 5;
            shade             = 0;
            model->shade      = shade;
            texture.logHeight = 2;
            texture.pixels    = state->sheet + FORM_CHANGE_GLOW_BAND;
            model->kind       = MODEL_SHADED_ADDITIVE;
            model->texture    = &texture;
            model->mesh       = BattleEffectSmallSquareMesh;
            model->vertices   = corners;

            // The rays spin twice as fast as Eclipse's and widen and narrow in
            // 24 ticks.
            for (i = 0; i != LIGHT_RAYS; i++)
            {
                PARTICLE *ray  = &state->particles[i];

                ray->variant  += 2;
                ray->x        += ray->y * 2;
                if (ray->variant >= 0 && ray->variant < LIGHT_RAY_TICKS)
                {
                    slInitMatrix();
                    {
                        Sint32 column = i & 3;

                        slTranslate(cx + INTtoFIXED(column * 2 + 2)
                                        - toFIXED(64),
                                    cy - INTtoFIXED(column + 2) - toFIXED(64),
                                    0);
                    }
                    slScale(toFIXED(1) / 2, toFIXED(1), toFIXED(1));
                    slRotZ(ray->x);
                    slScale(
                        slSin(ray->variant * (TRIG_TURN / 2 / LIGHT_RAY_TICKS))
                            + toFIXED(1),
                        toFIXED(2),
                        toFIXED(1));
                    btRenderTransformVertices(
                        BattleEffectTaperedBeamCorners, corners, 4);
                    btRenderDrawModelList(model);
                }
            }

            // The four columns rise from the ground after the burst.
            model->texture    = &texture;
            model->vertices   = corners;
            texture.logWidth  = 6;
            texture.pixels    = FORM_CHANGE_BILLOW;
            model->kind       = MODEL_SHADED_ADDITIVE;
            texture.logHeight = 6;
            model->mesh       = BattleEffectRingMesh;
            for (i = 0; i != 4; i++)
            {
                Sint32 start   = FormChangeWaveStarts[i] + FORM_CHANGE_BURST;

                model->scrollV = (frame * 8 + i * 32) & TEXTURE_SCROLL_MASK;
                if (frame > start)
                {
                    shade = (start - frame) * 8 + 56;
                    if (shade > BAND_SHADE_BRIGHTEST)
                        shade = BAND_SHADE_BRIGHTEST;
                    if (shade > MODEL_SHADE_INVISIBLE)
                    {
                        Sint32 growth =
                            (frame - start) * FormChangeWaveGrowth[i] * 2000
                            + toFIXED(1) / 4;

                        model->shade = shade;
                        slInitMatrix();
                        slTranslate(INTtoFIXED(btEffectCenteredViewX(center.x)),
                                    toFIXED(32),
                                    0);
                        slScale(growth * 2,
                                FormChangeWaveStretch[i] * growth + toFIXED(4),
                                growth / 4);
                        slRotX(FORM_CHANGE_COLUMN_TILT);
                        if (i & 1)
                            slRotY((i * 8 + frame) * (TRIG_TURN / 64));
                        else
                            slRotY((i * 8 - frame) * (TRIG_TURN / 64));
                        btRenderTransformVertices(
                            BattleEffectRingCorners, corners, 32);
                        btRenderDrawModelList(model);
                    }
                }
            }
            slHeapRelease(model);
            slHeapRelease(corners);
        }

        btCameraShake(8, 8);
        EFFECT_END_TICK(state);
    }

    slCloseEvent(btEffectTransferCanvas);
    slHeapSlotRelease(HEAP_SLOT_RAM_CODE);
    if (kind == FORMATION_DOOM_DRAGON_C)
    {
        // Put the battle's view back by hand.
        slSoundPlayStub(SOUND_FADE_OUT_ACTION_SE);
        BgScrollWork[1].x      = state->savedBg1X;
        BgScrollWork[1].y      = state->savedBg1Y;
        ProjectionWork.centerX = BATTLE_PROJECTION_CENTER_X;
        ProjectionWork.centerY = BATTLE_PROJECTION_CENTER_Y;
        slCloseEvent(btEffectDarkenBackgroundStep);
    }
    else
    {
        btEffectEndCanvasLayer();
    }
    slHeapSlotRelease(HEAP_SLOT_BATTLE_CANVAS);
    slHeapSlotRelease(HEAP_SLOT_BATTLE_EFFECT);
}
