// The Moloch and Iris summons: Moloch's snowstorm and frosty breath, and Iris's
// opening, petals, drops, pillars and fountain of light, with the diagonal
// canvas line her light bars are drawn with.

#include "../battle_effect_internal.h"
#include "../effect_canvas.h"
#include "../effect_models.h"
#include "../effect_pictures.h"
#include "../effect_sprites.h"
#include "../effect_summons.h"
#include "battle/battle_actor.h"
#include "battle/battle_side.h"
#include "battle/battle_state.h"
#include "field/stubs.h"
#include "sprite_ids.h"

// Moloch's motes' sizes, by a mote's number's low three bits.
extern const Uint8        MolochMoteSizes[];
// Iris's scale while she rises.
extern const SCALE        IrisUnitScale;

// Moloch's rings: when each starts, how fast it grows, and its height.
extern const Uint8        MolochRingStarts[4];
extern const Uint8        MolochRingGrowth[];
extern const Sint8        MolochRingHeights[];
// Iris: the splashes, the pillar and particle models, the sound ticks, the
// streaks, the drops, the strips and the cone.
extern const Sint32       IrisSplashRadii[];
extern const Uint8        IrisSplashOffsetsY[];
extern const Uint16       IrisPillarMesh[];
extern const MODEL_VERTEX IrisParticleCorners[];
extern const Uint16       IrisParticleMesh[];
extern const Uint8        IrisPsynergySoundTicks[];
extern const Uint16       IrisDoorSoundTicks[];
extern const Uint16       IrisPowerUpSoundTicks[];
extern const Sint8        IrisStreakX[];
extern const Uint8        IrisStreakY[];
extern const Uint16       IrisStreakAngles[];
extern const Sint16       IrisStreakSpeeds[];
extern const Uint8        IrisLineShades[];
extern const Sint32       IrisMoteSizes[];
extern const Uint16       IrisSplashStarts[];
extern const Uint16       IrisSplashEnds[];
extern const Uint8        IrisSplashX[];
extern const Uint8        IrisSplashY[];
extern const Uint8        IrisSplashSmall[];
extern const Uint8        IrisDropSpeeds[];
extern const Uint8        IrisDropTicks[];
extern const Uint8        IrisDropPictureSteps[];
extern const MODEL_VERTEX IrisLeftStripCorners[];
extern const MODEL_VERTEX IrisRightStripCorners[];
extern const Uint16       IrisStripMesh[];
extern const MODEL_VERTEX IrisConeCorners[];
extern const Uint16       IrisConeMesh[];

struct RENDER_MODEL;

extern const MODEL_VERTEX IrisPillarVertices[6];

// Moloch's ticks, and the tick A or B skips to.
#define MOLOCH_TICKS             296
#define MOLOCH_SKIP_TO           232
// The snowflakes, in the map cell buffer; the snow cloud, billows rising in
// columns four pixels apart from MOLOCH_BILLOW_LEFT (MOLOCH_BILLOWS_SET_UP are
// set up, the first MOLOCH_BILLOWS drawn); the puffs of Moloch's frosty breath,
// from state->particles[MOLOCH_FIRST_BREATH_PUFF]; and Moloch's own sprites.
#define MOLOCH_SNOWFLAKES        256
#define MOLOCH_BILLOWS           12
#define MOLOCH_BILLOWS_SET_UP    16
#define MOLOCH_BILLOW_LEFT       44
#define MOLOCH_FIRST_BREATH_PUFF 24
#define MOLOCH_BREATH_PUFFS      16
#define MOLOCH_SPRITES           12
// A billow or a puff of breath lives four ticks on each of FlashBurstSheet's
// six pictures; the rings' texture follows them.
#define MOLOCH_PUFF_LIFE         (6 * 4)
#define MOLOCH_RING_TEXTURE      (6 * PICTURE_BYTES(FLASH_BURST))
// The snowflakes land here; each falls a quarter pixel a tick for every pixel
// of its size.
#define MOLOCH_GROUND_Y          114
// The snow gathers into a cloud. The cloud parts four ticks before
// Moloch appears. The breath starts with a sound cue and strikes eight
// times before the damage is shown.
#define MOLOCH_CLOUD_TICK        91
#define MOLOCH_SPREAD_TICK       136
#define MOLOCH_APPEAR_TICK       140
#define MOLOCH_BREATH_TICK       200
#define MOLOCH_FIRST_HIT_TICK    212
#define MOLOCH_HIT_INTERVAL      8
#define MOLOCH_HITS              8
#define MOLOCH_WHITEN_TICK       256
#define MOLOCH_DAMAGE_TICK       272
// How far the rings lean back.
#define MOLOCH_RING_TILT         3000
// The level the canvas is cleared to each tick as the screen whitens, before
// its last two ticks at the brightest.
#define MOLOCH_WHITENING_LEVEL   16

// How a billow of the snow cloud is drawn (its velocityZ): over the canvas
// keeping the brighter level, then while the cloud thickens added to it, and at
// last no more.
typedef enum MOLOCH_BILLOW_DRAW
{
    MOLOCH_BILLOW_BRIGHTER,
    MOLOCH_BILLOW_ADDED,
    MOLOCH_BILLOW_DONE
} MOLOCH_BILLOW_DRAW;

// Snow falls over the battle and, from tick 91, drifts toward the middle; from
// tick 97 a white cloud of snow billows up, and at tick 136 it parts on Moloch,
// a great white horned beast, as rings spread out about it. From tick 201 it
// breathes frost to the left, the foes are struck in turn from tick 212, and
// the screen whitens before the battle returns. A or B skips to tick 232.
//
// Abilities: Moloch.
void btEffectRunMoloch(BATTLE_EFFECT_PARM *args)
{
    DRAW_RECTANGLE       draw[2];
    void                *canvas;
    BATTLE_EFFECT_STATE *state;
    Uint8               *graphics;
    PARTICLE            *flake;
    PARTICLE            *puff;
    PARTICLE            *flakes;
    Sint32               i;

    canvas   = RamHeapSlots->battleCanvas;
    state    = RamHeapSlots->battleEffect;
    graphics = RamHeapSlots->battleSheet;
    btEffectStartCanvasLayer(0);
    REG_BLDALPHA = EFFECT_BLEND_ADD;
    btEffectBuildCanvasBlitters(0, draw);
    btResourceLoadAndDecompress(RESOURCE_FLASH_BURST_SHEET, state->sheet, 1, 0);
    btResourceLoadAndDecompress(
        RESOURCE_FLAME_BAND_TEXTURE, state->sheet + MOLOCH_RING_TEXTURE, 0, 0);
    btResourceLoadAndDecompress(RESOURCE_YELLOW_GLOW_SHEET, graphics, 0, 0);
    btGraphicsLoadGreyRamp();
    EFFECT_START_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
    {
        VECTOR2 focus;
        Sint32  tick;

        focus.x = toFIXED(128);
        focus.y = toFIXED(64);
        btEffectShowLivingTargets(state->args);
        slSynch(1);
        btEffectCreateSprites(MOLOCH_SPRITES, SPRITE_MOLOCH, 2);

        tick = 0;
        do
        {
            if ((PerWork.repeat & (KEY_A | KEY_B)) && tick < MOLOCH_SKIP_TO
                && tick > 15)
            {
                slSoundPlayStub(SE_CLATTER);
                tick = MOLOCH_SKIP_TO;
            }

            if (tick == 0)
            {
                EFFECT_FREE_PARTICLES(i, state->particles, 64);

                // The snowflakes start along the top, each after its own delay.
                flakes = (PARTICLE *)MapGridMetatileBuffer;
                for (i = 0; i != MOLOCH_SNOWFLAKES; i++)
                {
                    flake = &flakes[i];
                    slRandom(); // a number drawn and not used
                    flake->variant   = i;
                    flake->x         = toFIXED((slRandom() & 255) - 64);
                    flake->y         = 0;
                    flake->velocityX = 0;
                    flake->velocityY = 0;
                }

                // The snow cloud's billows rise from y = 72.
                for (i = 0; i != MOLOCH_BILLOWS_SET_UP; i++)
                {
                    puff    = &state->particles[i];
                    puff->x = INTtoFIXED(i * 3 + i + MOLOCH_BILLOW_LEFT);
                    puff->y = toFIXED(72);
                    puff->velocityX = 0;
                    puff->velocityY = INTtoFIXED(-((slRandom() & 3) + 2));
                    puff->velocityZ = MOLOCH_BILLOW_BRIGHTER;
                    puff->variant   = -i - (slRandom() & 15);
                }

                // Moloch's breath leaves its mouth at (54, 56).
                for (i = 0; i != MOLOCH_BREATH_PUFFS; i++)
                {
                    puff    = &state->particles[MOLOCH_FIRST_BREATH_PUFF + i];
                    puff->x = toFIXED(54);
                    puff->y = toFIXED(56);
                    puff->variant   = i * -2;
                    puff->velocityX = -(toFIXED(slRandom() & 3) + toFIXED(2));
                    puff->velocityY = -(slRandom() & 3) << 15;
                }
            }

            if (tick < MOLOCH_DAMAGE_TICK)
            {
                flakes = (PARTICLE *)MapGridMetatileBuffer;
                for (i = 0; i != MOLOCH_SNOWFLAKES; i++)
                {
                    flake = &flakes[i];
                    if (flake->variant == 0)
                    {
                        Sint32 size = MolochMoteSizes[i & 7];

                        draw[0](canvas,
                                graphics + BattleEffectMotePictures[size - 1],
                                FIXED_INTEGER_PART(flake->x) - (size >> 1),
                                FIXED_INTEGER_PART(flake->y) - size,
                                size,
                                size * 2);

                        // Ticks 91-119: flakes still falling straight head for
                        // a random point of the middle, timed to arrive as they
                        // reach the ground.
                        if ((Uint32)(tick - MOLOCH_CLOUD_TICK) <= 28
                            && flake->velocityX == 0
                            && FIXED_INTEGER_PART(flake->y) < MOLOCH_GROUND_Y)
                        {
                            Sint32 dx;

                            flake->velocityX =
                                toFIXED(slRandom() & 63) + toFIXED(56);
                            dx = flake->velocityX - flake->x;
                            flake->velocityX =
                                dx
                                / ((toFIXED(MOLOCH_GROUND_Y) - flake->y)
                                   / (size * (toFIXED(1) / 4)));
                        }

                        // Ticks 142-161: they swirl about the centre line.
                        if ((Uint32)(tick - 142) <= 19)
                        {
                            FIXED distance = flake->x - toFIXED(96);
                            FIXED pull;

                            if (distance < 0)
                                distance = -distance;
                            pull = (flake->y / 2 - distance
                                    + (Sint32)toFIXED(slRandom() & 31)
                                    + toFIXED(96))
                                 / 32;
                            if (flake->x < toFIXED(96) && pull > 0)
                                pull = -pull;
                            if (flake->x > toFIXED(96) && pull < 0)
                                pull = -pull;
                            flake->velocityX += pull / 8;
                        }

                        flake->x += flake->velocityX + slSin(flake->y >> 5) / 5;
                        flake->y += flake->velocityY + size * (toFIXED(1) / 4);
                        if (flake->y > toFIXED(MOLOCH_GROUND_Y))
                        {
                            if (tick > 215)
                            {
                                // Late flakes blow back in from the right.
                                flake->variant = 0;
                                flake->x       = toFIXED(120);
                                flake->y = toFIXED((slRandom() & 127) - 32);
                                flake->velocityX =
                                    toFIXED((slRandom() & 3) - 8);
                                flake->velocityY = 0;
                            }
                            else
                            {
                                flake->variant = slRandom() & 255;
                                flake->x = toFIXED((slRandom() & 255) - 64);
                                flake->y = -toFIXED(8);
                                flake->velocityX = 0;
                                flake->velocityY = 0;
                            }
                        }
                    }
                    else
                    {
                        flake->variant--;
                    }

                    // Ticks 217-245: the wind turns, blowing the snow down and
                    // to the left.
                    if ((Uint32)(tick - 217) <= 28)
                    {
                        flake->velocityX -= toFIXED(1) / 8;
                        flake->velocityY += toFIXED(1) / 8;
                    }
                }
            }

            // Ticks 91-255: the snow cloud, each billow a picture for every
            // four ticks of its life.
            if ((Uint32)(tick - MOLOCH_CLOUD_TICK)
                < MOLOCH_WHITEN_TICK - MOLOCH_CLOUD_TICK)
            {
                for (i = 0; i != MOLOCH_BILLOWS; i++)
                {
                    puff = &state->particles[i];
                    if (puff->velocityZ != MOLOCH_BILLOW_DONE)
                    {
                        if ((Uint32)puff->variant < MOLOCH_PUFF_LIFE)
                        {
                            draw[puff->velocityZ](
                                canvas,
                                state->sheet
                                    + (puff->variant >> 2)
                                          * PICTURE_BYTES(FLASH_BURST),
                                FIXED_INTEGER_PART(puff->x),
                                FIXED_INTEGER_PART(puff->y),
                                FLASH_BURST_WIDTH,
                                FLASH_BURST_HEIGHT);
                            puff->x += puff->velocityX;
                            puff->y += puff->velocityY;
                        }
                        if (++puff->variant == MOLOCH_PUFF_LIFE)
                        {
                            puff->x =
                                INTtoFIXED(i * 3 + i + MOLOCH_BILLOW_LEFT);
                            puff->y       = toFIXED(72);
                            puff->variant = 0;
                            puff->velocityY =
                                INTtoFIXED(-((slRandom() & 3) + 2));
                            puff->velocityZ = MOLOCH_BILLOW_BRIGHTER;
                            if ((Uint32)(tick - 97) <= 42)
                                puff->velocityZ = MOLOCH_BILLOW_ADDED;
                            else if (tick > MOLOCH_APPEAR_TICK)
                                puff->velocityZ = MOLOCH_BILLOW_DONE;
                        }
                        if (tick == MOLOCH_SPREAD_TICK)
                        {
                            if (puff->x < toFIXED(80))
                                puff->velocityX -= toFIXED(4);
                            else
                                puff->velocityX += toFIXED(4);
                        }
                    }
                }
            }

            // Ticks 201-271: Moloch's frosty breath, blown out to the left.
            if ((Uint32)(tick - MOLOCH_BREATH_TICK)
                < MOLOCH_DAMAGE_TICK - MOLOCH_BREATH_TICK)
            {
                if (tick > MOLOCH_BREATH_TICK)
                {
                    for (i = 0; i != MOLOCH_BREATH_PUFFS; i++)
                    {
                        puff = &state->particles[MOLOCH_FIRST_BREATH_PUFF + i];
                        if ((Uint32)puff->variant < MOLOCH_PUFF_LIFE)
                        {
                            draw[0](canvas,
                                    state->sheet
                                        + (puff->variant >> 2)
                                              * PICTURE_BYTES(FLASH_BURST),
                                    FIXED_INTEGER_PART(puff->x),
                                    FIXED_INTEGER_PART(puff->y),
                                    FLASH_BURST_WIDTH,
                                    FLASH_BURST_HEIGHT);
                            puff->x += puff->velocityX;
                            puff->y += puff->velocityY;
                        }
                        if (++puff->variant == MOLOCH_PUFF_LIFE)
                        {
                            puff->x = toFIXED(54);
                            puff->y = toFIXED(56);
                            puff->velocityX =
                                -(toFIXED(slRandom() & 3) + toFIXED(2));
                            puff->variant = 0;
                        }
                    }
                }
            }

            // Four rings, each starting at its own tick, grow and fade out over
            // eight ticks.
            if (tick >= MOLOCH_SPREAD_TICK)
            {
                void         *projected;
                RENDER_MODEL *model;
                MODEL_TEXTURE texture;

                // Room for 128 projected corners; a ring has 32.
                projected = slHeapAllocateEWRAM(128 * sizeof(PROJECTED_VERTEX));
                model     = btRenderAllocateModelList(1);
                texture.logWidth  = 7;
                texture.logHeight = 5;
                texture.pixels    = state->sheet + MOLOCH_RING_TEXTURE;
                model->mesh       = BattleEffectCylinderMesh;
                model->kind       = MODEL_SHADED_ADDITIVE;
                model->texture    = &texture;
                model->vertices   = projected;
                model->scrollU    = 0;
                model->scrollV    = 0;
                for (i = 0; i != ARRAY_COUNT(MolochRingStarts); i++)
                {
                    Sint32 start = MolochRingStarts[i] + MOLOCH_SPREAD_TICK;
                    FIXED  scale;
                    Sint32 shade;

                    if (tick <= start)
                        continue;
                    scale = (tick - start) * MolochRingGrowth[i] * 2000
                          + toFIXED(1) / 2;
                    shade = (start - tick) * 8 + 56;
                    if (shade > 0)
                        shade = 0;
                    if (shade <= MODEL_SHADE_INVISIBLE)
                        continue;
                    model->shade = shade;
                    slInitMatrix();
                    slTranslate(toFIXED(16), toFIXED(MolochRingHeights[i]), 0);
                    slScale(scale, scale, scale);
                    slRotX(MOLOCH_RING_TILT);
                    model->scrollU = ((tick + i * 5) & 7) << 4;
                    btRenderTransformVertices(
                        BattleEffectCylinderCorners, projected, 32);
                    btRenderDrawModelList(model);
                }
                slHeapRelease(model);
                slHeapRelease(projected);
            }

            if (tick >= MOLOCH_APPEAR_TICK)
                btEffectPlaceFormationSprites(
                    SUMMON_FORMATION_MOLOCH, focus.x, focus.y);

            // Ticks 212-268, every eight: the targets flash and are thrown
            // back, each strike's reach 16 percent further than the last's.
            for (i = 0; i != MOLOCH_HITS; i++)
            {
                if (tick == i * MOLOCH_HIT_INTERVAL + MOLOCH_FIRST_HIT_TICK)
                {
                    Sint32 k;

                    for (k = 0; k != state->args->targetCount; k++)
                    {
                        btEffectTintBattler(state->args->targets[k],
                                            SPRITE_COLOR_WHITE,
                                            POSE_DAMAGE,
                                            k,
                                            8);
                        btEffectStartActorMotion(args->targets[k],
                                                 TRUE,
                                                 toFIXED(1),
                                                 toFIXED(4),
                                                 toFIXED(1),
                                                 100 + i * 16);
                    }
                }
            }
            if ((Uint32)(tick - 201) <= 54)
                state->shakeFrame = 2;

            if (tick == 32)
                slSoundPlayStub(SE_GLITTER);
            if (tick == 90)
                slSoundPlayStub(SE_CLOUD_BILLOWS);
            if (tick == MOLOCH_APPEAR_TICK)
                slSoundPlayStub(SE_CAST);
            if (tick == MOLOCH_BREATH_TICK)
                slSoundPlayStub(SE_BANE_ESCAPE);
            if (tick == MOLOCH_SKIP_TO)
                slSoundPlayStub(SE_CLATTER);

            // Ticks 256-271 brighten the whole screen to white; at 272 the
            // damage shows and the canvas fades back.
            if (tick == MOLOCH_DAMAGE_TICK)
            {
                EFFECT_SHOW_DAMAGE(SE_HEAVY_IMPACT);
                EFFECT_SET_TRANSFER(
                    state, CANVAS_COPY_AND_DARKEN, CANVAS_FILL_WORD(2));
                btGraphicsLoadGreyRamp();
            }
            else if ((Uint32)(tick - MOLOCH_WHITEN_TICK)
                     < MOLOCH_DAMAGE_TICK - MOLOCH_WHITEN_TICK)
            {
                EFFECT_SET_TRANSFER(state,
                                    CANVAS_COPY_AND_CLEAR,
                                    CANVAS_FILL_WORD(MOLOCH_WHITENING_LEVEL));
                if (tick >= MOLOCH_DAMAGE_TICK - 2)
                    state->transferValue =
                        CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST);
                btPaletteBrightenBgEntries(2, 2, 2);
            }

            btCameraShake(4, 8);
            btEffectCountDownBattlerTints();
            tick++;
            EFFECT_PRESENT_CANVAS(state);
        } while (tick != MOLOCH_TICKS);

        slCloseEvent(btEffectTransferCanvas);
        EFFECT_RELEASE_BLITTERS();
        btEffectRunImpactBurst(SUMMON_FORMATION_MOLOCH, focus.x, focus.y);
        for (i = 0; i != MOLOCH_SPRITES; i++)
            fdSpriteDestroyStub(state->sprites[i]);
    }
    btEffectEndCanvasLayer();
}

// Iris's change of backdrop, made behind the wipe: each target is set over the
// middle, a little above the ground and halfway nearer, no actors stand on the
// field, and the violet sky is loaded with its 128 colours (BG palette entries
// 96 on) darkened and their channels turned round (red to green, green to blue,
// blue to red).
void btIrisChangeBackdrop(void)
{
    BATTLE_BACKGROUND_STATE *transition = RamHeapSlots->battleBg;
    BATTLE_EFFECT_STATE     *state      = RamHeapSlots->battleEffect;
    Sint16                   list[UNIT_MAX];
    Uint16                  *palette;
    Sint32                   i;

    REG_BG1HOFS            = 0;
    ProjectionWork.centerY = SUMMON_PROJECTION_CENTER_Y;

    // The targets fall in from just above the ground, halfway closer in depth.
    for (i = 0; i != state->args->targetCount; i++)
    {
        MOTION_OBJECT *object =
            btObjectGetStub(state->args->targets[i])->object;

        object->x                       = 0;
        object->y                       = toFIXED(16 - (slRandom() & 15));
        object->z                      /= 2;
        object->verticalMotionStrength  = 0;
    }

    // No actor objects over the new backdrop.
    list[0] = BATTLE_UNIT_LIST_END;
    btActorSpawnObjectsForListStub(list, 0);
    btBackgroundLoadStub(
        BATTLE_BACKGROUND_FIXED, RESOURCE_VIOLET_SKY_BACKDROP, 0);

    palette = (Uint16 *)&BG_PLTT_COLOR(6, 0);
    for (i = 0; i != BATTLE_BACKGROUND_COLORS; i++)
    {
        Sint32 color  = *palette;
        Sint32 blue   = RGB_BLUE((Uint16)color);
        Sint32 green  = RGB_GREEN((Uint16)color);
        Sint32 red    = RGB_LEVEL_MAX;

        red          &= color;
        red          -= 16;
        green        -= 24;
        blue         -= 20;

        if (red < 0)
            red = 0;
        if (green < 0)
            green = 0;
        if (blue < 0)
            blue = 0;
        *palette++ = RGB(blue, red, green);
    }
    transition->busy  = 1;
    BgScrollWork[1].x = 0;
}

// Iris's sprite sheet, state->sheet: the mote set and its fading copies, then
// the drops' pictures (eight of each size, each a shaded circle mirrored and
// dimmer than the last), later overwritten by the strips' and the glow's 32x64
// textures.
#define IRIS_MOTE_FADES          8
#define IRIS_DROPS               6930
#define IRIS_DROP_WIDTH          20
#define IRIS_DROP_HEIGHT         40
#define IRIS_SMALL_DROPS         19474
#define IRIS_SMALL_DROP_WIDTH    12
#define IRIS_SMALL_DROP_HEIGHT   24
#define IRIS_DROP_PICTURES       8
#define IRIS_TEXTURES            (IRIS_MOTE_FADES * MOTE_SET_BYTES)
#define IRIS_TEXTURE_WIDTH       32
#define IRIS_TEXTURE_HEIGHT      64
#define IRIS_TEXTURE_BYTES       PICTURE_BYTES(IRIS_TEXTURE)
// The pillars' 16x16 texture follows the first mote set; its shaded circle is
// drawn first at IRIS_PILLAR_CIRCLE and mirrored into it.
#define IRIS_PILLAR_TEXTURE      MOTE_SET_BYTES
#define IRIS_PILLAR_TEXTURE_SIZE 16
#define IRIS_PILLAR_CIRCLE       1000

// The splashes' pictures, in the particle sprite sheet
// (RamHeapSlots->battleSheet): IRIS_RING_FADES fades each of a large and a
// small ring mote, IRIS_DOT_FADES of a dot and the spray's column.
#define IRIS_RING_FADES          3
#define IRIS_DOT_FADES           8
// How much dimmer each fade of a ring mote and of a dot is than the last.
#define IRIS_RING_FADE_STEP      16
#define IRIS_DOT_FADE_STEP       8
#define IRIS_LARGE_RING_WIDTH    7
#define IRIS_LARGE_RING_HEIGHT   14
#define IRIS_SMALL_RING_WIDTH    5
#define IRIS_SMALL_RING_HEIGHT   10
#define IRIS_DOT_WIDTH           2
#define IRIS_DOT_HEIGHT          4
#define IRIS_SPRAY_WIDTH         8
#define IRIS_SPRAY_HEIGHT        32

// Where each run of the splashes' pictures starts in the particle sprite sheet,
// in bytes.
typedef enum IRIS_SPLASH_PICTURE
{
    IRIS_LARGE_RINGS = 0,
    IRIS_SMALL_RINGS =
        IRIS_LARGE_RINGS + IRIS_RING_FADES * PICTURE_BYTES(IRIS_LARGE_RING),
    IRIS_DOTS =
        IRIS_SMALL_RINGS + IRIS_RING_FADES * PICTURE_BYTES(IRIS_SMALL_RING),
    IRIS_SPRAY = IRIS_DOTS + IRIS_DOT_FADES * PICTURE_BYTES(IRIS_DOT)
} IRIS_SPLASH_PICTURE;

// A splash's rings of dots are drawn at this many points around; its ring motes
// turn about it as spokes, taking their next picture every
// IRIS_RING_FADE_TICKS.
#define IRIS_SPLASHES                                                          \
    6 // drops that fall, each with its row of IrisSplashStarts and kin
#define IRIS_SPLASH_POINTS   64
#define IRIS_SPLASH_SPOKES   8
#define IRIS_RING_FADE_TICKS 12
// An angle of n 64ths of a turn (TRIG_TURN / 64 each): a splash's ring has
// IRIS_SPLASH_POINTS points about a turn.
#define IRIS_TURN_64THS(n)   ((n) << 10)
// The splash's spinning ring spokes and their outer echoes at 3/2 the angle.
#define IRIS_SPLASH_SPOKE_ANGLE(spoke, t)                                      \
    ((spoke) * (TRIG_TURN / IRIS_SPLASH_SPOKES) + ((t) * 5 << 9))
#define IRIS_SPLASH_OUTER_ANGLE(spoke, t)                                      \
    (IRIS_SPLASH_SPOKE_ANGLE(spoke, t)                                         \
     + (IRIS_SPLASH_SPOKE_ANGLE(spoke, t) >> 1))

// Iris: draws one falling drop at (x, y), large (20x40) when small is 0 and
// small (12x24) otherwise, its animation picture chosen by tick / 2, and under
// it a trail of particles every half size down to row 112.
void btIrisDrawDrop(Uint32 tick, Sint32 x, Sint32 y, Sint32 small)
{
    DRAW_RECTANGLE       draw[2];
    BATTLE_EFFECT_STATE *state;
    void                *canvas;
    Uint32               size;
    Uint32               half;
    Sint32               i;
    Sint32               trailY;

    state   = RamHeapSlots->battleEffect;
    canvas  = RamHeapSlots->battleCanvas;
    draw[0] = RamHeapSlots->ramCode;
    draw[1] = RamHeapSlots->ramCodePaired;

    // The drop: one picture of its eight, large or small.
    if (small == 0)
        draw[1](canvas,
                state->sheet + IRIS_DROPS + tick / 2 * PICTURE_BYTES(IRIS_DROP),
                x - IRIS_DROP_WIDTH / 2,
                y - IRIS_DROP_HEIGHT / 2,
                IRIS_DROP_WIDTH,
                IRIS_DROP_HEIGHT);
    else
        draw[1](canvas,
                state->sheet + IRIS_SMALL_DROPS
                    + tick / 2 * PICTURE_BYTES(IRIS_SMALL_DROP),
                x - IRIS_SMALL_DROP_WIDTH / 2,
                y - IRIS_SMALL_DROP_HEIGHT / 2,
                IRIS_SMALL_DROP_WIDTH,
                IRIS_SMALL_DROP_HEIGHT);

    // The trail: particles of size 8 (6 for a small drop), half a size apart.
    size   = 8 - small * 2;
    half   = size / 2;
    i      = 1;
    trailY = y + i * half;
    if (trailY > 112)
        return;
next:
    draw[0](
        canvas,
        state->sheet
            + (BattleEffectMotePictures[size - 1] + tick / 2 * MOTE_SET_BYTES),
        x - size / 2,
        trailY,
        size,
        size * 2);
    i++;
    trailY = y + i * half;
    if (trailY <= 112)
        goto next;
}

// Iris: draws one rising pillar, a textured strip of six vertices whose two
// lower rows come from IrisPillarVertices and whose top row is raised to
// height. x is the pillar's screen column (63 is the centre); the base sits
// height pixels below row 63, so the pillar grows upward from there.
void btIrisDrawPillar(Sint32 halfWidth, Sint32 x, Sint32 height)
{
    BATTLE_EFFECT_STATE *state = RamHeapSlots->battleEffect;
    void                *projected;
    RENDER_MODEL        *model;
    MODEL_VERTEX         vertices[6];
    MODEL_TEXTURE        texture;
    VECTOR3              pos;

    projected = slHeapAllocateEWRAM(48);
    model     = btRenderAllocateModelList(1);
    memcpy(vertices, IrisPillarVertices, sizeof(vertices));

    texture.logWidth  = 4;
    texture.logHeight = 4;
    texture.pixels    = state->sheet + IRIS_PILLAR_TEXTURE;

    // Each row is halfWidth to either side; the top row reaches height.
    vertices[0].x     = -halfWidth;
    vertices[1].x     = halfWidth;
    vertices[2].x     = -halfWidth;
    vertices[3].x     = halfWidth;
    vertices[4].x     = -halfWidth;
    vertices[5].x     = halfWidth;
    vertices[5].y     = height;
    vertices[4].y     = height;

    slInitMatrix();
    SET_POSITION(&pos, toFIXED(x) - toFIXED(63), toFIXED(63 - height), 0);
#if FIX_POINTER_OUTSIDE_OBJECT
    slMatrixTranslateVector(pos.coordinates);
#else
    slMatrixTranslateVector(&pos.x);
#endif

    model->kind     = MODEL_TEXTURED_MAX;
    model->texture  = &texture;
    model->mesh     = IrisPillarMesh;
    model->vertices = projected;
    btRenderTransformVertices(vertices, projected, 6);
    btRenderDrawModelList(model);
    slHeapRelease(model);
    slHeapRelease(projected);
}

#define DIAGONAL_LINE_MAX 48 // the most pixels a diagonal line runs

// Draws a 45-degree canvas line from (x + length / 2, y - length / 2) down-left
// toward (x, y), at most DIAGONAL_LINE_MAX pixels long, in the given colour.
void btEffectDrawDiagonalCanvasLine(Sint32 x,
                                    Sint32 y,
                                    Sint32 length,
                                    Uint8  color)
{
    Sint32 half = length >> 1;
    Sint32 endX;
    Sint32 endY;

    x += half;
    y -= half;
    if (half > DIAGONAL_LINE_MAX)
        half = DIAGONAL_LINE_MAX;
    endY = y + half;
    endX = x - half;
    btEffectDrawClippedCanvasLine(x, y, endX, endY, color);
}

// Iris's runs: the pink petals (PinkPetalsTiles, fifteen pictures of a petal
// tumbling), the motes in state->particles, and the opening's streaks, each a
// head and the points that trail it.
#define IRIS_PETALS               36
#define IRIS_PETAL_PICTURES       15
// A petal's 16-colour sprite, in IRIS_PETAL_PALETTE.
#define IRIS_PETAL_SIZE           16
#define IRIS_PETAL_BYTES          (IRIS_PETAL_SIZE * IRIS_PETAL_SIZE / 2)
#define IRIS_PETAL_PALETTE        15
// One tick of a petal's life, which counts down in its high byte; the petal is
// drawn at twice its life's scale.
#define IRIS_PETAL_TICK           (1 << 8)
// As she appears her petals fly out, shrinking a 32nd of their size (toFIXED(1)
// / 32) every two ticks; IRIS_PETAL_SHRINK is how much after so many ticks.
#define IRIS_PETAL_SHRINK(ticks)  (((ticks) >> 1) * (toFIXED(1) / 32))
// A canvas x as a 16.16 x on the screen, where the canvas is shown at twice its
// width.
#define IRIS_SCREEN_X_FX(canvasX) ((canvasX) * toFIXED(2))
#define IRIS_MOTES                32
// A mote's variant: its size in pixels in the low bits; IRIS_MOTE_FADING to
// fade through the faded mote sets once it is IRIS_MOTE_FADE_AGE ticks old;
// IRIS_MOTE_GLOWING to be drawn instead as a glow, a textured quad that grows
// and fades through the IRIS_GLOW_TEXTURES once it is IRIS_GLOW_FADE_AGE ticks
// old.
#define IRIS_MOTE_SIZE            0xf
#define IRIS_MOTE_FADING          0x10
#define IRIS_MOTE_GLOWING         0x100
#define IRIS_MOTE_FADE_AGE        32
#define IRIS_GLOW_FADE_AGE        24
#define IRIS_GLOW_TEXTURES        8
// The motes that burst from her as she appears, half each way, and the random
// part of their speed, in sixteenths of a pixel a tick.
#define IRIS_FIRST_MOTES          12
#define IRIS_MOTE_DRIFT_MASK      31
#define IRIS_STREAKS              15
#define IRIS_STREAK_LENGTH        10
// Iris herself, RobedGoddessTiles as a 4 x 4 grid of 32x32 sprites.
#define IRIS_GODDESS_COLUMNS      4
#define IRIS_GODDESS_ROWS         4
#define IRIS_GODDESS_SPRITES      (IRIS_GODDESS_COLUMNS * IRIS_GODDESS_ROWS)
#define IRIS_GODDESS_TILE         32
// A sprite of her 256-colour figure, a byte a pixel.
#define IRIS_GODDESS_SPRITE_BYTES (IRIS_GODDESS_TILE * IRIS_GODDESS_TILE)
// Whether tick is one of first to last, both included.
#define IRIS_DURING(tick, first, last)                                         \
    ((Uint32)((tick) - (first)) <= (Uint32)((last) - (first)))
// The summon's milestones. The opening's circle of light and streaks run to
// IRIS_APPEAR_TICK, when she appears; A or B skips the opening to it.
#define IRIS_APPEAR_TICK                 176
// She comes to rest, and the next tick the drops' pictures are made.
#define IRIS_ARRIVAL_TICK                229
#define IRIS_DROPS_TICK                  230
// The sunset darkens from here.
#define IRIS_DARKEN_TICK                 240
// She turns white and sinks, then rises away, and is gone.
#define IRIS_LEAVE_TICK                  351
#define IRIS_RISE_TICK                   366
#define IRIS_GONE_TICK                   386
// The petals the splashes throw fly from the first splash's
// (IrisSplashStarts[0] + 48) to ten ticks into the band of light's rise.
#define IRIS_SPLASH_PETALS_TICK          279
#define IRIS_SPLASH_PETALS_END_TICK      411
// The pillars of light climb, until a band of light rises over them, from
// IRIS_BAND_TICK, and the sunset behind fades darker.
#define IRIS_PILLARS_TICK                370
#define IRIS_BAND_TICK                   401
#define IRIS_BAND_END_TICK               431
#define IRIS_PILLARS_END_TICK            422
// The fountain starts under the starfield; A or B after her appearance skips to
// it.
#define IRIS_FOUNTAIN_TICK               446
// The fountain's two white strips throw petals every eight ticks, and the right
// one motes every four up from the bottom of the screen. Each strip fades away
// from its foot from its own tick, its picture stepping back through the fading
// textures; the right strip's petals stop at IRIS_RIGHT_STRIP_PETALS_END_TICK,
// its motes rise from a narrower spread after IRIS_WIDE_MOTES_END_TICK, and
// both strips are gone after IRIS_STRIPS_END_TICK.
#define IRIS_RIGHT_STRIP_FADE_TICK       470
#define IRIS_LEFT_STRIP_FADE_TICK        500
#define IRIS_RIGHT_STRIP_PETALS_END_TICK 501
#define IRIS_WIDE_MOTES_END_TICK         509
#define IRIS_STRIPS_END_TICK             563
// The rings of the healing; a launch sound six times, twelve ticks apart, as
// they spread.
#define IRIS_HEAL_TICK                   639
#define IRIS_LAUNCH_SOUND_TICK           644
#define IRIS_LAUNCH_SOUNDS               6
#define IRIS_LAUNCH_SOUND_GAP            12
// The glow's textures are made; the canvas flashes white for three ticks, the
// cone of light reaches out a tick later, and the tall ring of motes follows.
#define IRIS_GLOW_TICK                   754
#define IRIS_CONE_TICK                   759
#define IRIS_TALL_RING_TICK              783
// The backdrop whitens, with the bane escape sound three ticks in, and the
// summon ends.
#define IRIS_WHITE_OUT_TICK              817
#define IRIS_END_TICK                    850
// From her appearance to IRIS_ARRIVAL_TICK she drops into place on a sine, a
// 1024th of a turn a tick and 64 pixels high; this is how far it has carried
// her by then, taken off so that she comes to rest there.
#define IRIS_ARRIVAL_DROP                toFIXED(20.4453125)
// The five light bars of the fountain, 45-degree lines growing a pixel a tick
// up and right from where they start. Each lasts IRIS_BAR_TICKS from its own
// first tick, fading over its last 31.
#define IRIS_BAR_TICKS                   210
#define IRIS_CORNER_BAR_TICK             513
#define IRIS_INNER_LEFT_BAR_TICK         522
#define IRIS_INNER_LOWER_BAR_TICK        531
#define IRIS_OUTER_LEFT_BAR_TICK         535
#define IRIS_OUTER_LOWER_BAR_TICK        554
#define IRIS_BAR_SHOWN(tick, start)                                            \
    IRIS_DURING(tick, start, (start) + IRIS_BAR_TICKS - 1)
#define IRIS_BAR_SHADE(tick, start)  ((start) + IRIS_BAR_TICKS - (tick))
#define IRIS_BAR_LENGTH(tick, start) ((tick) - ((start) - 1))
// The opening's streaks rise until their heads reach this row.
#define IRIS_STREAK_TOP              59
// The sounds at the ticks of IrisPsynergySoundTicks, IrisDoorSoundTicks and
// IrisPowerUpSoundTicks.
#define IRIS_PSYNERGY_SOUNDS         11
#define IRIS_DOOR_SOUNDS             5
#define IRIS_POWER_UP_SOUNDS         6
// As she appears, a ring of IRIS_APPEAR_RING_POINTS motes spreads about her, a
// pixel a tick.
#define IRIS_APPEAR_RING_POINTS      256
// Its motes' size.
#define IRIS_APPEAR_RING_MOTE        4
// The share of each pixel's level her canvas keeps a tick: any share but
// CANVAS_FADE_HALF keeps three quarters.
#define IRIS_CANVAS_FADE_SHARE       70
// The bands of light that rise up the canvas, eight rows a tick.
#define IRIS_BAND_HEIGHT             40
// The fountain's first tick draws three shaded circles from this size, two
// pixels apart, that the mote fades overwrite before they are seen.
#define IRIS_UNSEEN_CIRCLE_SIZE      14
// The pillars of light: those that widen or narrow change width every so many
// pixels they rise.
#define IRIS_WIDENING_STEP           19
#define IRIS_NARROWING_STEP          21
// The healing's rings: IRIS_HEAL_RINGS of IRIS_HEAL_RING_POINTS motes each,
// IRIS_HEAL_RING_GAP ticks apart; then a wide arc and a tall ring of motes,
// IRIS_SWEEP_STEP apart, of IRIS_SWEEP_MOTE pixels.
#define IRIS_HEAL_RINGS              10
#define IRIS_HEAL_RING_GAP           8
// Each ring's life.
#define IRIS_HEAL_RING_TICKS         31
#define IRIS_HEAL_RING_POINTS        128
#define IRIS_WIDE_ARC_MOTES          96
#define IRIS_TALL_RING_MOTES         197
#define IRIS_SWEEP_STEP              (TRIG_TURN * 3 / 512)
#define IRIS_SWEEP_MOTE              6
// A speed of n half pixels a tick, as 16.16 (toFIXED(n) / 2).
#define IRIS_HALF_PIXELS_FX(n)       ((n) << 15)
// The cone of light's texture, after the glow textures.
#define IRIS_CONE_TEXTURE                                                      \
    (IRIS_TEXTURES + IRIS_GLOW_TEXTURES * IRIS_TEXTURE_BYTES)
#define IRIS_CONE_TEXTURE_SIZE  32
// How far the cone stretches toward its full size (toFIXED(1)) in so many
// ticks: a 64th a tick.
#define IRIS_CONE_GROWTH(ticks) ((ticks) << 10)
// The battle camera's yaw (BATTLE_CAMERA.yaw), read as a signed halfword of the
// camera state.
#define IRIS_CAMERA_YAW         (offsetof(BATTLE_CAMERA, yaw) / sizeof(Sint16))
// The 128 background colours the scene fades (entries 96 to 223).
#define IRIS_FADE_COLORS        128
// The colour they step toward, a level at a time, once the circle of light
// widens.
#define IRIS_FADE_TARGET_RED    23
#define IRIS_FADE_TARGET_GREEN  1
#define IRIS_FADE_TARGET_BLUE   15

// The petal objects' state, in the map cell buffer at byte 8000.
typedef struct IRIS_PETAL_SET
{
    Sint16 life[IRIS_PETALS];    // high byte: ticks left; 0 frees the slot
    Uint16 tiles[IRIS_PETAL_PICTURES];
    Uint16 picture[IRIS_PETALS]; // which of the tumbling pictures it shows
    Sint32 x[IRIS_PETALS];
    Sint32 y[IRIS_PETALS];
    Sint32 vx[IRIS_PETALS];
    Sint32 vy[IRIS_PETALS];
} IRIS_PETAL_SET;

// A point of a streak: the head moves, the other nine trail it.
typedef struct IRIS_POINT
{
    union
    {
        Sint32 x;

        struct
        {
            Uint16 xFraction;
            Sint16 xPixels;
        };
    };

    union
    {
        Sint32 y;

        struct
        {
            Uint16 yFraction;
            Sint16 yPixels;
        };
    };

    Sint32 angle;
    Sint32 speed;
    Sint32 unused; // cleared as the opening starts; nothing reads it
} IRIS_POINT;

// The opening's circle of light and its fifteen streaks, at byte 12000.
typedef struct IRIS_OPENING
{
    union
    {
        Sint32 x;

        struct
        {
            Uint16 xFraction;
            Sint16 xPixels;
        };
    };

    union
    {
        Sint32 y;

        struct
        {
            Uint16 yFraction;
            Sint16 yPixels;
        };
    };

    Sint32 unused[2]; // nothing reads or writes them

    union
    {
        Sint32 radius;

        struct
        {
            Uint16 radiusFraction;
            Sint16 radiusPixels;
        };
    };

    IRIS_POINT streaks[IRIS_STREAKS][IRIS_STREAK_LENGTH];
} IRIS_OPENING;

// Iris's state, laid out in the map cell buffer: the petals, the opening's
// circle, and the streaks' points.
#define IRIS_PETAL_STATE   (*(IRIS_PETAL_SET *)(RamMapMetatileBuffer + 8000))
#define IRIS_OPENING_STATE (*(IRIS_OPENING *)(RamMapMetatileBuffer + 12000))
#define IRIS_STREAK_POINTS                                                     \
    ((IRIS_POINT(*)[IRIS_STREAK_LENGTH])(RamMapMetatileBuffer + 12000          \
                                         + offsetof(IRIS_OPENING, streaks)))

extern const FIVE_WIDTHS  IrisRisingPillarWidths;
extern const SEVEN_WIDTHS IrisWideningPillarWidths;
extern const SEVEN_WIDTHS IrisNarrowingPillarWidths;
extern const FOUR_SPANS   IrisLeftStripSpans;
extern const FOUR_SPANS   IrisRightStripSpans;

// Point j of streak i of the iris's streaks.
#define STREAK(i, j)                                                           \
    (((IRIS_POINT *)IRIS_STREAK_POINTS)[(i) * IRIS_STREAK_LENGTH + (j)])
// BG palette 6, where the fade's colours are written.
#define FADE_PLTT ((Uint16 *)&BG_PLTT_COLOR(6, 0))

// The petals and first motes start in squares centred on their launch points.
#define IRIS_SPAWN_COORD(center, width)                                        \
    (toFIXED(slRandom() % (width)) + toFIXED((center) - (width) / 2))

// A splash where a drop lands: rings spread from (x, y) for twice the splash's
// duration, then a smaller pair of rings and a column of spray rises while the
// screen shakes; the drop itself is drawn last.
static inline void btIrisDrawSplash(Sint32 t, Sint32 x, Sint32 y, Sint32 small)
{
    BATTLE_EFFECT_STATE *state  = RamHeapSlots->battleEffect;
    Uint8               *canvas = RamHeapSlots->battleCanvas;
    BLITTER_PAIR         draw;
    Uint8               *sprites;
    Sint32               fade;
    Sint32               dotPicture;
    Sint32               moteFade;
    Sint32               point;
    Sint32               segment;

    sprites = RamHeapSlots->battleSheet;
    draw[0] = RamHeapSlots->ramCode;
    draw[1] = RamHeapSlots->ramCodePaired;
    if (t < *(IrisSplashRadii + small) * 2)
    {
        Sint32 radius = *(IrisSplashRadii + small) * 2 - t;

        fade          = radius / 6;
        dotPicture    = fade * PICTURE_BYTES(IRIS_DOT);
        moteFade      = fade * MOTE_SET_BYTES;
        for (point = 0; point != IRIS_SPLASH_POINTS; point++)
        {
            Sint32 px =
                FIXEDtoINT(radius
                           * slSin(point * (TRIG_TURN / IRIS_SPLASH_POINTS))
                           / 2)
                + x;
            Sint32 py =
                FIXEDtoINT(radius
                           * slCos(point * (TRIG_TURN / IRIS_SPLASH_POINTS)))
                + y;
            draw[0](canvas,
                    sprites + dotPicture + IRIS_DOTS,
                    px,
                    py - IRIS_DOT_HEIGHT / 2,
                    IRIS_DOT_WIDTH,
                    IRIS_DOT_HEIGHT);
        }
        if (small == 0)
        {
            Sint32 offset = 0;
            Sint32 spoke;

            if (t < IRIS_RING_FADE_TICKS)
                offset = IRIS_LARGE_RINGS + 2 * PICTURE_BYTES(IRIS_LARGE_RING);
            else if (t < 2 * IRIS_RING_FADE_TICKS)
                offset = IRIS_LARGE_RINGS + PICTURE_BYTES(IRIS_LARGE_RING);

            for (spoke = 0; spoke != IRIS_SPLASH_SPOKES; spoke++)
            {
                Sint32 px =
                    FIXEDtoINT(radius
                               * slSin(IRIS_SPLASH_SPOKE_ANGLE(spoke, t)))
                    + x;
                Sint32 py =
                    FIXEDtoINT(radius * slCos(IRIS_SPLASH_SPOKE_ANGLE(spoke, t))
                               * 2)
                    + y;
                draw[0](canvas,
                        sprites + offset,
                        px - IRIS_LARGE_RING_WIDTH / 2,
                        py - IRIS_LARGE_RING_HEIGHT / 2,
                        IRIS_LARGE_RING_WIDTH,
                        IRIS_LARGE_RING_HEIGHT);
                px = FIXEDtoINT(slMulFX(
                         toFIXED(5) / 2,
                         radius * slSin(IRIS_SPLASH_OUTER_ANGLE(spoke, t)) / 2))
                   + x;
                py = FIXEDtoINT(slMulFX(
                         toFIXED(5),
                         radius * slCos(IRIS_SPLASH_OUTER_ANGLE(spoke, t)) / 2))
                   + y;
                draw[0](canvas,
                        sprites + offset,
                        px - IRIS_LARGE_RING_WIDTH / 2,
                        py - IRIS_LARGE_RING_HEIGHT / 2,
                        IRIS_LARGE_RING_WIDTH,
                        IRIS_LARGE_RING_HEIGHT);
            }
            draw[0](canvas,
                    state->sheet + (BattleEffectMotePictures[9 - 1] + moteFade),
                    x - 9 / 2,
                    y - 18 / 2,
                    9,
                    18);
        }
        else
        {
            Sint32 offset = IRIS_SMALL_RINGS;
            Sint32 spoke;

            if (t < IRIS_RING_FADE_TICKS)
                offset = IRIS_SMALL_RINGS + 2 * PICTURE_BYTES(IRIS_SMALL_RING);
            else if (t < 2 * IRIS_RING_FADE_TICKS)
                offset = IRIS_SMALL_RINGS + PICTURE_BYTES(IRIS_SMALL_RING);

            for (spoke = 0; spoke != IRIS_SPLASH_SPOKES; spoke++)
            {
                Sint32 px =
                    FIXEDtoINT(radius
                               * slSin(IRIS_SPLASH_SPOKE_ANGLE(spoke, t)))
                    + x;
                Sint32 py =
                    FIXEDtoINT(radius * slCos(IRIS_SPLASH_SPOKE_ANGLE(spoke, t))
                               * 2)
                    + y;
                draw[0](canvas,
                        sprites + offset,
                        px - IRIS_SMALL_RING_WIDTH / 2,
                        py - IRIS_SMALL_RING_HEIGHT / 2,
                        IRIS_SMALL_RING_WIDTH,
                        IRIS_SMALL_RING_HEIGHT);
                px = FIXEDtoINT(slMulFX(
                         toFIXED(5) / 2,
                         radius * slSin(IRIS_SPLASH_OUTER_ANGLE(spoke, t)) / 2))
                   + x;
                py = FIXEDtoINT(slMulFX(
                         toFIXED(5),
                         radius * slCos(IRIS_SPLASH_OUTER_ANGLE(spoke, t)) / 2))
                   + y;
                draw[0](canvas,
                        sprites + offset,
                        px - IRIS_SMALL_RING_WIDTH / 2,
                        py - IRIS_SMALL_RING_HEIGHT / 2,
                        IRIS_SMALL_RING_WIDTH,
                        IRIS_SMALL_RING_HEIGHT);
            }
            draw[0](canvas,
                    state->sheet + (BattleEffectMotePictures[7 - 1] + moteFade),
                    x - 7 / 2,
                    y - 14 / 2,
                    7,
                    14);
        }
    }
    else
    {
        if (t < *(IrisSplashRadii + small) * 2 + *(IrisSplashRadii + small))
        {
            Sint32 radius;
            Sint32 dots;

            radius = t - *(IrisSplashRadii + small) * 2;
            dots   = radius / 3 * PICTURE_BYTES(IRIS_DOT);
            if (dots == IRIS_DOT_FADES * PICTURE_BYTES(IRIS_DOT))
                dots = (IRIS_DOT_FADES - 1) * PICTURE_BYTES(IRIS_DOT);
            dots += IRIS_DOTS;
            for (point = 0; point != IRIS_SPLASH_POINTS; point++)
            {
                Sint32 px =
                    FIXEDtoINT(
                        radius
                        * slSin(point * (TRIG_TURN / IRIS_SPLASH_POINTS)))
                    + x;
                Sint32 py =
                    FIXEDtoINT(radius
                               * slCos(point * (TRIG_TURN / IRIS_SPLASH_POINTS))
                               * 2)
                    + y;
                draw[0](canvas,
                        sprites + dots,
                        px - IRIS_DOT_WIDTH / 2,
                        py - IRIS_DOT_HEIGHT / 2,
                        IRIS_DOT_WIDTH,
                        IRIS_DOT_HEIGHT);
            }
            for (point = 0; point != IRIS_SPLASH_POINTS; point++)
            {
                Sint32 px =
                    FIXEDtoINT(radius
                               * slSin(point * (TRIG_TURN / IRIS_SPLASH_POINTS))
                               * 2)
                    + x;
                Sint32 py =
                    FIXEDtoINT(
                        radius
                        * slCos(point * (TRIG_TURN / IRIS_SPLASH_POINTS)))
                    + y + IrisSplashOffsetsY[small] * 2;
                draw[0](canvas,
                        sprites + dots,
                        px - IRIS_DOT_WIDTH / 2,
                        py - IRIS_DOT_HEIGHT / 2,
                        IRIS_DOT_WIDTH,
                        IRIS_DOT_HEIGHT);
            }
        }
        for (segment = 0; segment < t - *(IrisSplashRadii + small) * 2
                          && y + segment * IRIS_SPRAY_HEIGHT <= 112;
             segment++)
            draw[0](canvas,
                    sprites + IRIS_SPRAY,
                    x - IRIS_SPRAY_WIDTH / 2,
                    y + segment * IRIS_SPRAY_HEIGHT,
                    IRIS_SPRAY_WIDTH,
                    IRIS_SPRAY_HEIGHT);
        if (t < *(IrisSplashRadii + small) * 2 + 8)
        {
            Sint32 shake = (*(IrisSplashRadii + small) * 2 - t + 8) >> 1;
            typeof(BgScrollWork[0]) *scroll = BgScrollWork;
            Sint16                   base   = BATTLE_BACKGROUND_SCROLL_Y;

            // DEAD: both arms below set it again; the ROM keeps the store.
            scroll[1].y                     = base;
            if (t & 1)
                scroll[1].y = shake + BATTLE_BACKGROUND_SCROLL_Y;
            else
                scroll[1].y = base - shake;
        }
        if (small == 0)
            draw[1](canvas,
                    state->sheet + IRIS_DROPS,
                    x - IRIS_DROP_WIDTH / 2,
                    y - IRIS_DROP_HEIGHT / 2,
                    IRIS_DROP_WIDTH,
                    IRIS_DROP_HEIGHT);
        else
            draw[1](canvas,
                    state->sheet + IRIS_SMALL_DROPS,
                    x - IRIS_SMALL_DROP_WIDTH / 2,
                    y - IRIS_SMALL_DROP_HEIGHT / 2,
                    IRIS_SMALL_DROP_WIDTH,
                    IRIS_SMALL_DROP_HEIGHT);
    }
}

// Iris: a circle of light opens over a dark field while fifteen streaks swirl
// up out of it; Iris herself appears, a 4 x 4 grid of sprites, amid two bursts
// of pink petals and later rises away; drops fall and splash in rings; pillars
// of light climb, the scene fills with rising motes, rays turn about the
// centre, and the screen whitens as she heals the party.
//
// The scene runs by tick, its phases named in the IRIS_*_TICK list above: the
// opening to IRIS_APPEAR_TICK; her arrival to IRIS_ARRIVAL_TICK; the drops and
// splashes from IRIS_DROPS_TICK under a darkening sunset; her leaving from
// IRIS_LEAVE_TICK; the pillars and the band of light from IRIS_PILLARS_TICK;
// the fountain over the starfield from IRIS_FOUNTAIN_TICK, with its strips and
// light bars; the healing's rings from IRIS_HEAL_TICK; the glow, the cone of
// light and the tall ring from IRIS_GLOW_TICK; and the white-out from
// IRIS_WHITE_OUT_TICK to IRIS_END_TICK.
void btEffectRunIris(BATTLE_EFFECT_PARM *args)
{
    IRIS_OPENING *circle                     = &IRIS_OPENING_STATE;
    IRIS_POINT(*streaks)[IRIS_STREAK_LENGTH] = IRIS_STREAK_POINTS;
    Uint8               *canvas              = RamHeapSlots->battleCanvas;
    BATTLE_EFFECT_STATE *state               = RamHeapSlots->battleEffect;
    SPR                **objects             = (SPR **)MapGridMetatileBuffer;
    Uint8               *sprites             = RamHeapSlots->battleSheet;
    IRIS_PETAL_SET      *petals              = &IRIS_PETAL_STATE;
    BATTLE_STATE        *battle              = RamHeapSlots->battleState;
    Sint32               savedScroll         = BgScrollWork[1].x;
    Sint16              *camera              = RamHeapSlots->cameraState;
    Sint32               savedYaw;
    Sint32               tick;
    DRAW_RECTANGLE       draw[2];

    // The first petal slot with no life left, or -1.
    Sint32               FindFreePetal(void)
    {
        Sint32 i;
        Sint32 slot = IRIS_PETALS;

        for (i = 0; i != IRIS_PETALS; i++)
        {
            if (petals->life[i] == 0)
            {
                slot = i;
                break;
            }
        }
        if (slot == IRIS_PETALS)
            slot = -1;
        return slot;
    }

    // Each live petal: placed at its size, moved, dropped when it leaves the
    // screen, otherwise animated and aged.
    void UpdatePetals(void)
    {
        SCALE  scale;
        Sint32 place[4];
        Sint32 i;

        for (i = 0; i != IRIS_PETALS; i++)
        {
            if (petals->life[i] != 0)
            {
                scale.x = scale.y = petals->life[i] * 2;
                place[3]          = 0;
                place[1]          = toFIXED(255);
                place[0]          = petals->x[i];
                place[2]          = petals->y[i];
                fdRenderApplyProjectedPlacementStub(
                    objects[i], place, (Sint32 *)&scale, 0);
                petals->x[i] += petals->vx[i];
                petals->y[i] += petals->vy[i];
                if (petals->x[i] < -toFIXED(16) || petals->x[i] > toFIXED(240)
                    || petals->y[i] < 0 || petals->y[i] > toFIXED(160))
                {
                    petals->life[i] = 0;
                    continue;
                }
                if (!(tick & 3))
                    petals->picture[i]++;
                if (petals->picture[i] >= IRIS_PETAL_PICTURES)
                    petals->picture[i] = 0;
                objects[i]->image.tile  = petals->tiles[petals->picture[i]];
                petals->life[i]        -= IRIS_PETAL_TICK;
            }
        }
    }

    // The first free mote of IRIS_MOTES, or -1.
    Sint32 FindFreeMote(void)
    {
        Sint32 i;
        Sint32 slot = IRIS_MOTES;

        for (i = 0; i != IRIS_MOTES; i++)
        {
            if (state->particles[i].variant == 0)
            {
                slot = i;
                break;
            }
        }
        if (slot == IRIS_MOTES)
            slot = -1;
        return slot;
    }

    // The motes: a picture of their size that fades once IRIS_MOTE_FADE_AGE
    // ticks old when IRIS_MOTE_FADING, or as IRIS_MOTE_GLOWING a glow that
    // grows and fades.
    void DrawMotes(void)
    {
        MODEL_TEXTURE texture;
        Sint32        place[3];
        Sint32        i;

        for (i = 0; i != IRIS_MOTES; i++)
        {
            if (state->particles[i].variant != 0)
            {
                Sint32 size   = state->particles[i].variant & IRIS_MOTE_SIZE;
                Sint32 px     = FIXEDtoINT(state->particles[i].x);
                Sint32 py     = FIXEDtoINT(state->particles[i].y);
                Sint32 offset = 0;

                if (state->particles[i].x < 0
                    || state->particles[i].x > toFIXED(127)
                    || state->particles[i].y < 0
                    || state->particles[i].y > toFIXED(127))
                {
                    state->particles[i].variant = 0;
                    continue;
                }
                if (state->particles[i].variant & IRIS_MOTE_FADING)
                {
                    Sint32 age = tick - state->particles[i].z;

                    if (age > IRIS_MOTE_FADE_AGE)
                        offset = (age - IRIS_MOTE_FADE_AGE) * MOTE_SET_BYTES;
                    if (offset == IRIS_MOTE_FADES * MOTE_SET_BYTES)
                    {
                        state->particles[i].variant = 0;
                        continue;
                    }
                }
                if (state->particles[i].variant & IRIS_MOTE_GLOWING)
                {
                    void         *vertices = slHeapAllocateEWRAM(32);
                    RENDER_MODEL *model    = btRenderAllocateModelList(1);
                    Sint32        age;

                    offset = 0;
                    age    = tick - state->particles[i].z;
                    if (age > IRIS_GLOW_FADE_AGE)
                        offset =
                            (age - IRIS_GLOW_FADE_AGE) * IRIS_TEXTURE_BYTES;
                    texture.logWidth  = 5;
                    texture.logHeight = 6;
                    texture.pixels    = state->sheet + IRIS_TEXTURES + offset;
                    slUnitMatrixCurrent();
                    place[0] = state->particles[i].x - toFIXED(64);
                    place[1] = state->particles[i].y - toFIXED(64);
                    place[2] = 0;
                    slMatrixTranslateVector(place);
                    place[1] = place[0] = state->particles[i].velocityZ;
                    place[2]            = 0;
                    slMatrixScaleVector(place);
                    state->particles[i].velocityZ += toFIXED(1) / 8;
                    model->kind                    = MODEL_TEXTURED_MAX;
                    model->texture                 = &texture;
                    model->mesh                    = IrisParticleMesh;
                    model->vertices                = vertices;
                    btRenderTransformVertices(IrisParticleCorners, vertices, 4);
                    btRenderDrawModelList(model);
                    slHeapRelease(model);
                    slHeapRelease(vertices);
                    if (offset == (IRIS_GLOW_TEXTURES - 1) * IRIS_TEXTURE_BYTES)
                        state->particles[i].variant = 0;
                }
                else
                {
                    draw[0](canvas,
                            state->sheet
                                + (BattleEffectMotePictures[size - 1] + offset),
                            px - size / 2,
                            py - size,
                            size,
                            size * 2);
                }
                state->particles[i].x += state->particles[i].velocityX;
                state->particles[i].y += state->particles[i].velocityY;
            }
        }
    }

    Uint8        *tileBuf;
    FIXED         pos[4];
    SCALE         scale;
    SCALE         shrink;
    MODEL_TEXTURE texture;
    MODEL_TEXTURE coneTexture;
    Sint32        i;
    Sint32        j;
    Sint32        m;
    Sint32        offset;
    Uint8        *tiles;

    state->args = args;
    btEffectStartCanvasLayer(BGCNT_WRAP);
    btEffectConfigureEffectDisplay();
    PLTT_BACKDROP       = 0;
    BG_PLTT_COLOR(0, 1) = 0;
    EFFECT_START_TRANSFER(state, CANVAS_COPY, CANVAS_FADE_THREE_QUARTERS);
    REG_DISPCNT  = EFFECT_DISPCNT;
    REG_BG2CNT   = BGCNT_CHAR_BASE(1) | BGCNT_256_COLORS | BGCNT_SCREEN_BASE(7);
    REG_BG2PA    = Q_8_8(0.5);
    REG_BLDALPHA = EFFECT_BLEND_ADD;
    REG_BLDCNT   = BLDCNT_TGT1_BG2 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL;
    btIrisWipeScreen(0, 4, btIrisChangeBackdrop);
    IWRAM_FILL_WORDS(canvas, CANVAS_BYTES, 0);
    while (((volatile DMA_REGISTERS *)REG_DMA3)->control & DMA_BUSY)
    {
    }
    EFFECT_PRESENT_CANVAS(state);
    REG_BG2PA    = Q_8_8(0.5);
    REG_BG2X     = 0;
    REG_BLDALPHA = EFFECT_BLEND_ADD;
    REG_BLDCNT   = BLDCNT_TGT1_BG2 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL;
    EFFECT_SET_TRANSFER(
        state, CANVAS_COPY_AND_FADE, CANVAS_FADE_THREE_QUARTERS);
    // The camera is turned a quarter turn, the other way on the party's side,
    // until the summon ends.
    savedYaw = camera[IRIS_CAMERA_YAW];
    if (args->side == EFFECT_SIDE_ENEMIES)
    {
        Sint32 yaw              = DEGtoANG(90);

        camera[IRIS_CAMERA_YAW] = yaw;
    }
    else
    {
        Sint32 yaw              = TRIG_TURN * 3 / 4;

        camera[IRIS_CAMERA_YAW] = yaw;
    }
    tileBuf = IrisTileBuffer;
    EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, BLITTER_MAX);
    EFFECT_LOAD_BLITTER(
        HEAP_SLOT_RAM_CODE_PAIRED, EFFECT_CLIP_BOUNDS, BLITTER_ADDITIVE);
    draw[0] = RamHeapSlots->ramCode;
    draw[1] = RamHeapSlots->ramCodePaired;
    btResourceLoadAndDecompress(RESOURCE_YELLOW_GLOW_SHEET, tileBuf, 0, 0);
    btResourceLoadAndDecompress(RESOURCE_YELLOW_GLOW_SHEET, sprites, 0, 0);
    for (i = 0; i != MOTE_SET_BYTES; i++)
        sprites[i] >>= 1;
    btEffectDrawShadedDiscQuarter(state->sheet, 32, toFIXED(1));
    btGraphicsLoadGreyRamp();
    tick = 0;
    slHeapSlotRelease(HEAP_SLOT_RAM_CODE_PAIRED);
    slInitMatrix();

    // The opening, sunset and fountain share one timeline. Skipping to
    // either backdrop still runs its first tick to set up the new scene.
    for (;;)
    {
        Sint32 motesMask = IRIS_MOTE_DRIFT_MASK;

        // A or B jumps to Iris, to the fountain, or out of the summon.
        if (PerWork.repeat & (KEY_A | KEY_B))
        {
            if (tick < IRIS_APPEAR_TICK)
            {
                tick = IRIS_APPEAR_TICK;
            }
            else if (IRIS_DURING(
                         tick, IRIS_APPEAR_TICK + 1, IRIS_FOUNTAIN_TICK - 1))
            {
                REG_BLDALPHA = EFFECT_BLEND_ADD;
                IWRAM_FILL_WORDS(canvas,
                                 CANVAS_BYTES,
                                 CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
                EFFECT_PRESENT_CANVAS(state);
                if (tick <= IRIS_GONE_TICK)
                {
                    for (i = 0; i != IRIS_GODDESS_SPRITES; i++)
                        fdSpriteDestroyStub(state->sprites[i]);
                    btEffectShowLivingTargets(state->args);
                    slPaletteLoadBasicSpriteColors();
                    for (i = 0; i != state->args->targetCount; i++)
                        btEffectTintBattler(state->args->targets[i],
                                            TINT_KEEP,
                                            POSE_DAMAGE,
                                            TINT_KEEP,
                                            0);
                }
                tick = IRIS_FOUNTAIN_TICK;
            }
            else
            {
                slWordsFillEntry(canvas,
                                 CANVAS_BYTES,
                                 CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
                EFFECT_PRESENT_CANVAS(state);
                break;
            }
        }
        if (tick == IRIS_END_TICK)
            break;

        if (tick == 0)
            slSoundPlayStub(SE_CURSE_FALL);
        for (i = 0; i != IRIS_PSYNERGY_SOUNDS; i++)
            if (tick == IrisPsynergySoundTicks[i])
                slSoundPlayStub(SE_PSYNERGY_START);
        if (tick == IRIS_APPEAR_TICK - 1)
            slSoundPlayStub(SE_POWER_UP);
        for (i = 0; i != IRIS_DOOR_SOUNDS; i++)
            if (tick == IrisDoorSoundTicks[i])
                slSoundPlayStub(SE_MERCURY_LIGHTHOUSE_DOOR_OPEN);
        for (i = 0; i != IRIS_POWER_UP_SOUNDS; i++)
            if (tick == IrisPowerUpSoundTicks[i])
                slSoundPlayStub(SE_POWER_UP);
        if (tick == IRIS_PILLARS_TICK - 1)
            slSoundPlayStub(SE_CURSE_FALL);
        for (i = 0; i != IRIS_LAUNCH_SOUNDS; i++)
            if (tick == IRIS_LAUNCH_SOUND_TICK + i * IRIS_LAUNCH_SOUND_GAP)
                slSoundPlayStub(SE_LAUNCH);
        if (tick == IRIS_GLOW_TICK + 1)
            slSoundPlayStub(SE_POWER_UP);
        for (i = 0; i != 6; i++)
            if (tick == IRIS_CONE_TICK + i * 9)
                slSoundPlayStub(SE_CRASH);
        if (tick == IRIS_WHITE_OUT_TICK + 3)
            slSoundPlayStub(SE_BANE_ESCAPE);

        // The opening: the circle and the streaks.
        if (tick == 0)
        {
            circle->x      = toFIXED(60);
            circle->y      = toFIXED(128);
            circle->radius = toFIXED(12);
            for (i = 0; i != IRIS_STREAKS; i++)
            {
                streaks[i][0].x      = toFIXED(IrisStreakX[i]);
                streaks[i][0].y      = toFIXED(IrisStreakY[i]);
                streaks[i][0].angle  = IrisStreakAngles[i];
                streaks[i][0].speed  = IrisStreakSpeeds[i];
                streaks[i][0].unused = 0;
                for (j = 1; j != IRIS_STREAK_LENGTH; j++)
                {
                    STREAK(i, j).x = toFIXED(150);
                    STREAK(i, j).y = toFIXED(150);
                }
            }
            EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
        }
        if (tick < IRIS_APPEAR_TICK)
        {
            EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                                EFFECT_CLIP_BOUNDS,
                                BLITTER_ADDITIVE);
            draw[1] = RamHeapSlots->ramCodePaired;
            for (i = 0; i != IRIS_STREAKS; i++)
            {
                if (!(tick & 1))
                {
                    for (j = IRIS_STREAK_LENGTH - 1; j != 0; j--)
                    {
                        STREAK(i, j).x = STREAK(i, j - 1).x;
                        STREAK(i, j).y = STREAK(i, j - 1).y;
                    }
                }
                if (tick >= i * 8 + 24)
                {
                    if (STREAK(i, 0).yPixels > IRIS_STREAK_TOP)
                    {
                        Sint32 size;

                        STREAK(i, 0).x     += slSin(STREAK(i, 0).angle) * 3 / 2;
                        STREAK(i, 0).y     -= slCos(STREAK(i, 0).angle) * 3 / 2;
                        STREAK(i, 0).angle += STREAK(i, 0).speed * 2 / 3;
                        size                = (i & 3) + 5;
                        for (j = 0; j != IRIS_STREAK_LENGTH; j++)
                        {
                            draw[1](canvas,
                                    sprites
                                        + BattleEffectMotePictures[size - 1],
                                    STREAK(i, j).xPixels - (size >> 1),
                                    STREAK(i, j).yPixels - size,
                                    size,
                                    size * 2);
                        }
                    }
                }
            }
            // To tick 71 the circle rises and narrows while the background
            // brightens a level every 16 ticks; then it widens, and every eight
            // ticks each background colour steps toward
            // RGB(IRIS_FADE_TARGET_RED, IRIS_FADE_TARGET_GREEN,
            // IRIS_FADE_TARGET_BLUE), a deep magenta.
            if (tick <= 71)
            {
                circle->y      -= toFIXED(1);
                circle->radius -= toFIXED(1) / 16;
                if (!(tick & 15))
                {
                    {
                        Uint16 *fade = FADE_PLTT;

                        for (i = 0; i != IRIS_FADE_COLORS; i++)
                        {
                            Sint32 b = RGB_BLUE(*fade);
                            Sint32 g = RGB_GREEN(*fade);
                            Sint32 r = RGB_RED(*fade) + 1;

                            *fade++  = RGB(r, g + 1, b + 1);
                        }
                    }
                }
            }
            else
            {
                circle->radius += toFIXED(1) / 8;
                if (!(tick & 7))
                {
                    {
                        Uint16 *fade = FADE_PLTT;

                        for (i = 0; i != IRIS_FADE_COLORS; i++)
                        {
                            Sint32 b = RGB_BLUE(*fade);
                            Sint32 g = RGB_GREEN(*fade);
                            Sint32 r = RGB_RED(*fade);

                            if (r < IRIS_FADE_TARGET_RED)
                                r++;
                            if (g > IRIS_FADE_TARGET_GREEN)
                                g--;
                            if (b < IRIS_FADE_TARGET_BLUE)
                                b++;
                            {
                                Uint16 v = RGB(r, g, b);

                                *fade++  = v;
                            }
                        }
                    }
                }
            }
            slHeapSlotRelease(HEAP_SLOT_RAM_CODE_PAIRED);
            {
                Sint32 size = circle->radiusPixels * 2;

                btEffectDrawShadedDiscQuarter(state->sheet, size, toFIXED(1));
                btCanvasBlitMirroredQuarters(
                    state->sheet, circle->xPixels, circle->yPixels, size);
            }
            if (tick == IRIS_APPEAR_TICK - 1)
            {
                REG_BG2CNT = BGCNT_PRIORITY(1) | BGCNT_CHAR_BASE(1)
                           | BGCNT_256_COLORS | BGCNT_SCREEN_BASE(7);
                IWRAM_FILL_WORDS(canvas,
                                 CANVAS_BYTES,
                                 CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
                IWRAM_FILL_WORDS(FADE_PLTT, 256, COLOR_PAIR(RGB_WHITE));
            }
        }

        // Sunset. IrisTileBuffer trades the opening's glow sheet for
        // Iris's sixteen sprites. The petal tiles go in state->sheet.
        if (tick == IRIS_APPEAR_TICK)
        {
            Uint8 *colors;

            slWordsFillEntry(
                canvas, CANVAS_BYTES, CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
            EFFECT_PRESENT_CANVAS(state);
            battle->keepBackdropPalette = TRUE;
            btBackgroundLoadStub(
                BATTLE_BACKGROUND_FIXED, RESOURCE_SUNSET_BACKDROP, 0);
            colors = slResourceGetTableEntry(RESOURCE_ROBED_GODDESS_TILES);
            slDMAXCopy(colors,
                       (void *)OBJ_PLTT,
                       DMA_COPY_WORDS(OBJ_PLTT_SIZE / 4),
                       REG_DMA3);
            colors += OBJ_PLTT_SIZE;
            slDecompressTaggedLZ(colors, tileBuf);
            tiles = IrisTileBuffer;
            for (i = 0; i != IRIS_GODDESS_SPRITES; i++)
            {
                SPR *object = btEffectSpriteCreateWithTiles(
                    IRIS_GODDESS_TILE,
                    IRIS_GODDESS_TILE,
                    OBJ_SIZE_32X32 | OBJ_256_COLORS,
                    0);

                state->sprites[i]      = object;
                object->image.priority = 1;
                slDMAXCopy(tiles + i * IRIS_GODDESS_SPRITE_BYTES,
                           (void *)OBJ_TILES(object),
                           DMA_COPY_WORDS(IRIS_GODDESS_SPRITE_BYTES / 4),
                           REG_DMA3);
            }
            colors = slResourceGetTableEntry(RESOURCE_PINK_PETALS_TILES);
            // The petals are white: their palette is filled, not loaded.
            IWRAM_FILL_WORDS((void *)&OBJ_PLTT_COLOR(IRIS_PETAL_PALETTE, 0),
                             PALETTE_BANK_BYTES,
                             -1);
            colors += PALETTE_BANK_BYTES;
            slDecompressTaggedLZ(colors, state->sheet);
            for (i = 0; i != IRIS_PETAL_PICTURES; i++)
            {
                objects[i] = btEffectSpriteCreateWithTiles(
                    IRIS_PETAL_SIZE,
                    IRIS_PETAL_SIZE,
                    OBJ_SIZE_16X16,
                    OBJ_PALETTE(IRIS_PETAL_PALETTE));
                objects[i]->image.priority = 1;
                petals->tiles[i]           = objects[i]->image.tile;
                petals->picture[i]         = i;
                slDMAXCopy(state->sheet + i * IRIS_PETAL_BYTES,
                           (void *)OBJ_TILES(objects[i]),
                           DMA_COPY_WORDS(IRIS_PETAL_BYTES / 4),
                           REG_DMA3);
            }
            for (; i != IRIS_PETALS; i++)
            {
                objects[i] =
                    btEffectSpriteAcquire(IRIS_PETAL_SIZE,
                                          IRIS_PETAL_SIZE,
                                          OBJ_SIZE_16X16,
                                          OBJ_PALETTE(IRIS_PETAL_PALETTE));
                slDMAXCopy(objects[0], objects[i], DMA_COPY_WORDS(6), REG_DMA3);
                petals->picture[i]     = slRandom() % IRIS_PETAL_PICTURES;
                objects[i]->image.tile = petals->tiles[petals->picture[i]];
            }
            for (i = 0; i != IRIS_PETALS / 2; i++)
            {
                petals->x[i]  = IRIS_SPAWN_COORD(64, 15);
                petals->y[i]  = IRIS_SPAWN_COORD(86, 15);
                petals->vx[i] = ((slRandom() & 63) - 32) * (toFIXED(1) / 16);
                petals->vy[i] = ((slRandom() & 63) - 32) * (toFIXED(1) / 16);
            }
            for (; i != IRIS_PETALS; i++)
            {
                petals->x[i]  = IRIS_SPAWN_COORD(176, 15);
                petals->y[i]  = IRIS_SPAWN_COORD(86, 15);
                petals->vx[i] = ((slRandom() & 63) - 32) * (toFIXED(1) / 16);
                petals->vy[i] = ((slRandom() & 63) - 32) * (toFIXED(1) / 16);
            }
            btResourceLoadAndDecompress(
                RESOURCE_YELLOW_GLOW_SHEET, state->sheet, 0, 0);
            for (i = 0; i != IRIS_FIRST_MOTES / 2; i++)
            {
                state->particles[i].x = IRIS_SPAWN_COORD(40, 15);
                state->particles[i].y = IRIS_SPAWN_COORD(64, 15);
                state->particles[i].velocityX =
                    -(slRandom() & motesMask) * (toFIXED(1) / 16);
            }
            for (; i != IRIS_FIRST_MOTES; i++)
            {
                state->particles[i].x = IRIS_SPAWN_COORD(88, 15);
                state->particles[i].y = IRIS_SPAWN_COORD(64, 15);
                state->particles[i].velocityX =
                    (slRandom() & motesMask) * (toFIXED(1) / 16);
            }
            EFFECT_SET_TRANSFER(
                state, CANVAS_COPY_AND_FADE, IRIS_CANVAS_FADE_SHARE);
        }
        if (IRIS_DURING(tick, IRIS_APPEAR_TICK + 1, IRIS_GONE_TICK + 7))
        {
            Sint32 lift;

            scale  = IrisUnitScale;
            pos[3] = 0;
            pos[1] = toFIXED(255);
            lift   = 0;
            if (tick >= IRIS_LEAVE_TICK)
            {
                Uint16 *palette = (Uint16 *)OBJ_PLTT;

                // Every sprite colour but the last steps toward white.
                for (i = 0; i != OBJ_PLTT_SIZE / 2 - 1; i++)
                {
                    Sint32 r = RGB_RED(*palette);
                    Sint32 g = RGB_GREEN(*palette);
                    Sint32 b = RGB_BLUE(*palette);

                    if (r != RGB_LEVEL_MAX)
                        r++;
                    if (g != RGB_LEVEL_MAX)
                        g++;
                    if (b != RGB_LEVEL_MAX)
                        b++;
                    *palette++ = RGB(r, g, b);
                }
            }
            // She drops into place on a sine until IRIS_ARRIVAL_TICK; from
            // IRIS_LEAVE_TICK she sinks 64 pixels on a sine, a 64th of a turn a
            // tick, then from IRIS_RISE_TICK rises away ten pixels a tick.
            if (tick < IRIS_GONE_TICK)
            {
                Sint32 column;

                if (IRIS_DURING(tick, IRIS_LEAVE_TICK, IRIS_RISE_TICK - 1))
                    lift = slSin(IRIS_TURN_64THS(tick - (IRIS_LEAVE_TICK - 1)))
                         * 64;
                else if (tick >= IRIS_RISE_TICK)
                    lift = (IRIS_RISE_TICK - tick) * toFIXED(10) + toFIXED(64);
                if (tick <= IRIS_ARRIVAL_TICK)
                    lift = (slSin((tick * 64) - (IRIS_APPEAR_TICK * 64)) * 64)
                         - IRIS_ARRIVAL_DROP;
                for (j = 0; j != IRIS_GODDESS_ROWS; j++)
                {
                    for (column = 0; column != IRIS_GODDESS_COLUMNS; column++)
                    {
                        pos[0] =
                            toFIXED(72) + column * toFIXED(IRIS_GODDESS_TILE);
                        pos[2] =
                            lift + toFIXED(56) + j * toFIXED(IRIS_GODDESS_TILE);
                        fdRenderApplyProjectedPlacementStub(
                            state->sprites[j * IRIS_GODDESS_COLUMNS + column],
                            pos,
                            (Sint32 *)&scale,
                            0);
                    }
                }
            }
            // She is gone: the targets show again, in their damage pose.
            if (tick == IRIS_GONE_TICK)
            {
                for (i = 0; i != IRIS_GODDESS_SPRITES; i++)
                    fdSpriteDestroyStub(state->sprites[i]);
                btEffectShowLivingTargets(state->args);
                slPaletteLoadBasicSpriteColors();
                for (i = 0; i != state->args->targetCount; i++)
                    btEffectTintBattler(state->args->targets[i],
                                        TINT_KEEP,
                                        POSE_DAMAGE,
                                        TINT_KEEP,
                                        0);
            }
            // For her first ticks a line of light crosses the canvas's middle,
            // three rows of it.
            if (tick <= IRIS_APPEAR_TICK + 15)
            {
                for (i = 0; i != 3; i++)
                {
                    Sint32 y = i + 62;
                    Uint8  v = tick + (i & 1) * 47 + 80;
                    Sint32 offset;
                    Sint32 x;
                    Sint32 m;

                    offset = CANVAS_ROW_OFFSET(y);
                    for (x = 0; x != CANVAS_SIZE; x += 8)
                    {
                        for (m = x; m != x + 8; m++)
                        {
                            if (canvas[offset] < v)
                                canvas[offset] = v;
                            offset++;
                        }
                        offset += CANVAS_TILE_BYTES - 8;
                    }
                }
            }
        }
        // As she appears her petals fly out, shrinking.
        if (IRIS_DURING(tick, IRIS_APPEAR_TICK + 1, IRIS_APPEAR_TICK + 47))
        {
            for (i = 0; i != IRIS_PETALS; i++)
            {
                shrink.x = shrink.y =
                    toFIXED(1)
                    - IRIS_PETAL_SHRINK(tick - (IRIS_APPEAR_TICK + 1));
                pos[3] = 0;
                pos[1] = toFIXED(255);
                pos[0] = petals->x[i];
                pos[2] = petals->y[i];
                fdRenderApplyProjectedPlacementStub(
                    objects[i], pos, (Sint32 *)&shrink, 0);
                petals->x[i] += petals->vx[i];
                petals->y[i] += petals->vy[i];
                if (!(tick & 3))
                    petals->picture[i]++;
                if (petals->picture[i] >= IRIS_PETAL_PICTURES)
                    petals->picture[i] = 0;
                objects[i]->image.tile = petals->tiles[petals->picture[i]];
            }
        }
        // A ring of motes spreads about her and the first motes fly out, while
        // the canvas's weight over the battle falls.
        if (IRIS_DURING(tick, IRIS_APPEAR_TICK + 3, IRIS_APPEAR_TICK + 41))
        {
            Sint32 radius = tick - (IRIS_APPEAR_TICK - 6);

            for (i = 0; i != IRIS_APPEAR_RING_POINTS; i++)
            {
                Sint32 px =
                    slSin(i * (TRIG_TURN / IRIS_APPEAR_RING_POINTS)) * radius;
                Sint32 py =
                    slCos(i * (TRIG_TURN / IRIS_APPEAR_RING_POINTS)) * radius;

                draw[0](
                    canvas,
                    state->sheet
                        + BattleEffectMotePictures[IRIS_APPEAR_RING_MOTE - 1],
                    (FIXEDtoINT(px)) + 58,
                    (FIXEDtoINT(py * 2)) + 48,
                    IRIS_APPEAR_RING_MOTE,
                    2 * IRIS_APPEAR_RING_MOTE);
            }
            for (i = 0; i != IRIS_FIRST_MOTES; i++)
            {
                draw[0](canvas,
                        state->sheet + BattleEffectMotePictures[1],
                        (FIXEDtoINT(state->particles[i].x)) - 2,
                        (FIXEDtoINT(state->particles[i].y)) - 2,
                        2,
                        4);
                state->particles[i].x += state->particles[i].velocityX;
            }
        }
        if (IRIS_DURING(tick, IRIS_APPEAR_TICK + 3, IRIS_APPEAR_TICK + 34))
            REG_BLDALPHA =
                EFFECT_BLEND_CANVAS((IRIS_APPEAR_TICK + 34 - tick) >> 1);

        // The drops: the motes' fading sets, the drops' pictures and the
        // spray's column.
        if (tick == IRIS_DROPS_TICK)
        {
            Uint8 *dest;

            REG_BLDALPHA = EFFECT_BLEND_ADD;
            REG_BG2CNT =
                BGCNT_CHAR_BASE(1) | BGCNT_256_COLORS | BGCNT_SCREEN_BASE(7);
            for (i = 1; i != IRIS_MOTE_FADES; i++)
            {
                for (j = 0; j != MOTE_PICTURES; j++)
                {
                    Uint8 *src = state->sheet + BattleEffectMotePictures[j];
                    Uint8 *out =
                        state->sheet
                        + (BattleEffectMotePictures[j] + i * MOTE_SET_BYTES);
                    Sint32 offset = 0;

                    for (; offset != ((j + 1) << 1) * (j + 1); offset++)
                    {
                        Uint8 v = *src - i * 8;

                        if (v > CANVAS_LEVEL_BRIGHTEST)
                            v = 0;
                        *out = v;
                        src++;
                        out++;
                    }
                }
            }
            for (i = 0; i != IRIS_DROP_PICTURES; i++)
            {
                btEffectDrawShadedDisc(
                    state->sheet + IRIS_DROPS + i * PICTURE_BYTES(IRIS_DROP),
                    IRIS_DROP_WIDTH,
                    toFIXED(1) - i * (toFIXED(1) / IRIS_DROP_PICTURES));
                btEffectDrawShadedDisc(
                    state->sheet + IRIS_SMALL_DROPS
                        + i * PICTURE_BYTES(IRIS_SMALL_DROP),
                    IRIS_SMALL_DROP_WIDTH,
                    toFIXED(1) - i * (toFIXED(1) / IRIS_DROP_PICTURES));
            }
            for (i = 0; i != IRIS_PETALS; i++)
                petals->life[i] = 0;
            btResourceLoadAndDecompress(
                RESOURCE_YELLOW_GLOW_SHEET, sprites, 0, 0);
            for (i = 0; i != IRIS_SPRAY_HEIGHT; i++)
                for (j = 0; j != IRIS_SPRAY_WIDTH; j++)
                    sprites[IRIS_SPRAY + i * IRIS_SPRAY_WIDTH + j] =
                        IrisLineShades[j];
            dest = sprites;
            for (i = 0; i != 2; i++)
            {
                const Sint32 *const moteSizes = IrisMoteSizes;
                for (j = 0; j != IRIS_RING_FADES; j++)
                {
                    Uint8 *src = state->sheet
                               + BattleEffectMotePictures[moteSizes[i] - 1];

                    for (m = 0; m != moteSizes[i] * moteSizes[i] * 2; m++)
                    {
                        Sint32 v = *src - j * IRIS_RING_FADE_STEP;

                        if (v < 0)
                            v = 0;
                        *dest = v;
                        dest++;
                        src++;
                    }
                }
            }
            for (j = 0; j != IRIS_DOT_FADES; j++)
            {
                Uint8 *src =
                    state->sheet + BattleEffectMotePictures[IRIS_DOT_WIDTH - 1];

                for (m = 0; m != PICTURE_BYTES(IRIS_DOT); m++)
                {
                    Sint32 v = *src - j * IRIS_DOT_FADE_STEP;

                    if (v < 0)
                        v = 0;
                    *dest = v;
                    src++;
                    dest++;
                }
            }
        }
        EFFECT_LOAD_BLITTER(
            HEAP_SLOT_RAM_CODE_PAIRED, EFFECT_CLIP_BOUNDS, BLITTER_ADDITIVE);
        // The sunset steps darker every 16 ticks, to seven levels below its own
        // colours.
        if (IRIS_DURING(tick, IRIS_DARKEN_TICK, IRIS_DARKEN_TICK + 127)
            && !(tick & 15))
        {
            Sint32 v = (IRIS_DARKEN_TICK - tick) / 16;

            btPaletteBrightenSavedBattleBg(v, v, v);
        }
        for (j = 0; j != IRIS_SPLASHES; j++)
        {
            if (tick > IrisSplashStarts[j])
            {
                if (tick < IrisSplashEnds[j])
                {
                    btIrisDrawSplash(tick - IrisSplashStarts[j],
                                     IrisSplashX[j],
                                     IrisSplashY[j],
                                     IrisSplashSmall[j]);
                    if (IrisSplashStarts[j] - IrisSplashSmall[j] * 16 + 48
                        == tick)
                    {
                        for (i = 0; i != 6; i++)
                        {
                            Sint32 slot        = FindFreePetal();

                            petals->life[slot] = 121 * IRIS_PETAL_TICK;
                            petals->x[slot] = IRIS_SCREEN_X_FX(IrisSplashX[j]);
                            petals->y[slot] =
                                toFIXED(IrisSplashY[j]) + toFIXED(32);
                            petals->vx[slot] =
                                ((slRandom() & 31) - 16) * (toFIXED(1) / 16);
                            petals->vy[slot] =
                                -(slRandom() & 31) * (toFIXED(1) / 16);
                        }
                    }
                }
                else if (tick < IrisSplashEnds[j] + IrisDropTicks[j])
                {
                    Sint32 t = tick - IrisSplashEnds[j];

                    btIrisDrawDrop(t / IrisDropPictureSteps[j],
                                   IrisSplashX[j],
                                   IrisSplashY[j] - IrisDropSpeeds[j] * t / 2,
                                   IrisSplashSmall[j]);
                }
            }
        }
        if (IRIS_DURING(
                tick, IRIS_SPLASH_PETALS_TICK, IRIS_SPLASH_PETALS_END_TICK)
            || tick > IRIS_FOUNTAIN_TICK)
            UpdatePetals();
        slHeapSlotRelease(HEAP_SLOT_RAM_CODE_PAIRED);

        // The pillars of light.
        if (tick == IRIS_PILLARS_TICK)
        {
            btEffectDrawShadedDiscQuarter(state->sheet + IRIS_PILLAR_CIRCLE,
                                          IRIS_PILLAR_TEXTURE_SIZE,
                                          toFIXED(1));
            for (i = 0; i != IRIS_PILLAR_TEXTURE_SIZE; i++)
            {
                slDMAXCopy(state->sheet + IRIS_PILLAR_CIRCLE + (i << 3),
                           state->sheet + IRIS_PILLAR_TEXTURE + (i << 4),
                           DMA_COPY_HALFWORDS(8),
                           REG_DMA3);
                for (j = 0; j != 8; j++)
                    state->sheet[IRIS_PILLAR_TEXTURE + 8
                                 + i * IRIS_PILLAR_TEXTURE_SIZE + j] =
                        state->sheet[IRIS_PILLAR_CIRCLE + 7 + i * 8 - j];
            }
            REG_BLDALPHA = EFFECT_BLEND_CANVAS(8);
        }
        // Over the pillars' last eight ticks the canvas's weight rises from 8
        // to 15.
        if (IRIS_DURING(
                tick, IRIS_PILLARS_END_TICK - 8, IRIS_PILLARS_END_TICK - 1))
        {
            Sint32 alpha = tick - (IRIS_PILLARS_END_TICK - 16);
            REG_BLDALPHA = BLEND_ALPHA(alpha, BLEND_WEIGHT_MAX);
        }
        // Once she is gone the projection's centre climbs six lines a tick from
        // SUMMON_PROJECTION_CENTER_Y, past the battle's own at tick 406.
        if (tick >= IRIS_GONE_TICK)
            ProjectionWork.centerY =
                SUMMON_PROJECTION_CENTER_Y + IRIS_GONE_TICK * 6 - tick * 6;
        if (tick <= IRIS_PILLARS_END_TICK)
        {
            if (tick > IRIS_PILLARS_TICK)
            {
                Sint32 rise = (tick - IRIS_PILLARS_TICK) << 3;

                if (rise > CANVAS_SIZE - 1)
                    rise = CANVAS_SIZE - 1;
                btIrisDrawPillar(3, 34, rise);
            }
            if (tick > IRIS_PILLARS_TICK + 5)
            {
                FIVE_WIDTHS widths = IrisRisingPillarWidths;
                Sint32      rise   = (tick - (IRIS_PILLARS_TICK + 5)) << 3;

                if (rise > CANVAS_SIZE - 1)
                    rise = CANVAS_SIZE - 1;
                btIrisDrawPillar(
                    widths.widths[rise >> 5], (rise >> 5) * 2 + 94, rise);
            }
            if (tick > IRIS_PILLARS_TICK + 10)
            {
                SEVEN_WIDTHS widths = IrisWideningPillarWidths;
                Sint32       rise   = (tick - (IRIS_PILLARS_TICK + 10)) << 2;

                if (rise > CANVAS_SIZE - 1)
                    rise = CANVAS_SIZE - 1;
                btIrisDrawPillar(widths.widths[rise / IRIS_WIDENING_STEP],
                                 rise / IRIS_WIDENING_STEP + 12,
                                 rise);
            }
            if (tick > IRIS_PILLARS_TICK + 12)
            {
                SEVEN_WIDTHS widths = IrisNarrowingPillarWidths;
                Sint32       rise   = (tick - (IRIS_PILLARS_TICK + 12)) << 3;

                if (rise > CANVAS_SIZE - 1)
                    rise = CANVAS_SIZE - 1;
                btIrisDrawPillar(widths.widths[rise / IRIS_NARROWING_STEP],
                                 rise / IRIS_NARROWING_STEP * 2 + 70,
                                 rise);
            }
            if (tick > IRIS_PILLARS_TICK + 15)
            {
                Sint32 rise = (tick - (IRIS_PILLARS_TICK + 15)) << 2;

                if (rise > CANVAS_SIZE - 1)
                    rise = CANVAS_SIZE - 1;
                btIrisDrawPillar(14, (rise >> 3) + 48, rise);
            }
            if (tick == IRIS_PILLARS_END_TICK)
            {
                EFFECT_SET_TRANSFER(state, CANVAS_COPY, 0);
                REG_BLDALPHA = EFFECT_BLEND_ADD;
            }
        }
        // A band of light rises up the canvas.
        if (IRIS_DURING(
                tick, IRIS_PILLARS_END_TICK + 1, IRIS_PILLARS_END_TICK + 20))
        {
            Sint32 step   = tick - IRIS_PILLARS_END_TICK;
            Sint32 top    = CANVAS_SIZE - 8;
            Sint32 first  = top - step * 8;
            // Default: the start of the canvas until the first visible row.
            Sint32 offset = 0;
            Sint32 k;
            Sint32 m;

            top = first;
            for (i = first; i != top + IRIS_BAND_HEIGHT; i++)
            {
                Uint8 v = i * 2u - top * 2;

                if (i >= CANVAS_SIZE)
                    break;
                if (i >= 0)
                {
                    if (v > CANVAS_LEVEL_BRIGHTEST)
                        v = CANVAS_LEVEL_BRIGHTEST;
                    offset = CANVAS_ROW_OFFSET(i);
                    for (k = 0; k != CANVAS_SIZE; k += 8)
                    {
                        for (m = 0; m != 8; m++)
                        {
                            if (canvas[offset] < v)
                                canvas[offset] = v;
                            offset++;
                        }
                        offset += CANVAS_TILE_BYTES - 8;
                    }
                }
            }
        }
        // As the band of light rises the sunset fades darker, two levels every
        // other tick.
        if (IRIS_DURING(tick, IRIS_BAND_TICK, IRIS_BAND_END_TICK) && (tick & 1))
        {
            // DEAD: the violet sky's entry is looked up and not used; the ROM
            // keeps the call.
            slResourceGetTableEntry(RESOURCE_VIOLET_SKY_BACKDROP);
            {
                Uint16 *fade = FADE_PLTT;

                for (i = 0; i != IRIS_FADE_COLORS; i++)
                {
                    Sint32 r = RGB_RED(*fade);
                    Sint32 g = RGB_GREEN(*fade);
                    Sint32 b = RGB_BLUE(*fade);

                    if (r > 3)
                        r -= 2;
                    if (g > 3)
                        g -= 2;
                    if (b > 3)
                        b -= 2;
                    *fade++ = RGB(r, g, b);
                }
            }
        }

        // Fountain. Keep the petal sprites but clear their lifetimes
        // and the mote pool as the starfield replaces the sunset.
        if (tick == IRIS_FOUNTAIN_TICK)
        {
            slWordsFillEntry(
                canvas, CANVAS_BYTES, CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
            slInitMatrix();
            btBackgroundLoadStub(
                BATTLE_BACKGROUND_FIXED, RESOURCE_STARFIELD_FLARE_BACKDROP, 0);
            offset = MOTE_SET_BYTES;
            {
                Uint16 *fade = FADE_PLTT;
                Sint32  red  = RGB_LEVEL_MAX;

                for (i = 0; i != IRIS_FADE_COLORS; i++)
                {
                    Sint32 r = red & *fade;
                    Sint32 g = RGB_GREEN(*fade) + 1;
                    Sint32 b = RGB_BLUE(*fade);

                    *fade++  = RGB(r + 1, g, b + 1);
                }
            }
            btGraphicsLoadGreyRamp();
            // DEAD: the mote fades below overwrite these three circles before
            // anything draws them; the ROM keeps their drawing.
            for (i = 0; i != 6; i += 2)
            {
                Sint32 n = i + IRIS_UNSEEN_CIRCLE_SIZE;
                Sint32 w = n * 2;

                btEffectDrawShadedDiscQuarter(
                    state->sheet + offset, n, toFIXED(1));
                offset += n * w;
            }
            IWRAM_FILL_WORDS(
                state->sheet + IRIS_TEXTURES, 2 * IRIS_TEXTURE_BYTES, 0);
            btEffectBuildSteepShadeRampWave(state->sheet + IRIS_TEXTURES
                                                + IRIS_TEXTURE_BYTES,
                                            16,
                                            IRIS_TEXTURE_HEIGHT,
                                            toFIXED(1));
            btEffectBuildSteepShadeRampWave(state->sheet + IRIS_TEXTURES
                                                + 2 * IRIS_TEXTURE_BYTES,
                                            16,
                                            IRIS_TEXTURE_HEIGHT,
                                            toFIXED(1));
            {
                Uint8 *ramp = state->sheet + IRIS_TEXTURES + IRIS_TEXTURE_BYTES;

                for (i = 0; i != IRIS_TEXTURE_HEIGHT; i++)
                {
                    for (j = 0; j != IRIS_TEXTURE_WIDTH; j++)
                    {
                        if (*ramp > i)
                            *ramp = i;
                        ramp++;
                    }
                }
            }
            for (i = 0; i != IRIS_PETALS; i++)
                petals->life[i] = 0;
            for (i = 0; i != IRIS_MOTES; i++)
                state->particles[i].variant = 0;
            for (i = 1; i != IRIS_MOTE_FADES; i++)
            {
                for (j = 0; j != MOTE_PICTURES; j++)
                {
                    Uint8 *src = state->sheet + BattleEffectMotePictures[j];
                    Uint8 *out =
                        state->sheet
                        + (BattleEffectMotePictures[j] + i * MOTE_SET_BYTES);
                    Sint32 offset = 0;

                    for (; offset != ((j + 1) << 1) * (j + 1); offset++)
                    {
                        Uint8 v = *src - i * 8;

                        if (v > CANVAS_LEVEL_BRIGHTEST)
                            v = 0;
                        *out = v;
                        src++;
                        out++;
                    }
                }
            }
            EFFECT_SET_TRANSFER(
                state, CANVAS_COPY_AND_FADE, IRIS_CANVAS_FADE_SHARE);
        }
        if (IRIS_DURING(tick, IRIS_FOUNTAIN_TICK + 1, IRIS_FOUNTAIN_TICK + 16))
        {
            Sint32 step = tick - IRIS_FOUNTAIN_TICK;
            Sint32 top;
            Sint32 offset;
            Sint32 x;
            Sint32 m;

            top = CANVAS_SIZE + 8 - step * 8;
            for (i = top; i != 0; i--)
            {
                Uint8 v = (top - i) * 2;

                if (i <= CANVAS_SIZE - 1)
                {
                    if (v > CANVAS_LEVEL_BRIGHTEST)
                        v = CANVAS_LEVEL_BRIGHTEST;
                    if (top - 8 < i)
                        v = 0;
                    offset = CANVAS_ROW_OFFSET(i);
                    for (x = 0; x != CANVAS_SIZE; x += 8)
                    {
                        for (m = 0; m != 8; m++)
                        {
                            if (canvas[offset] < v)
                                canvas[offset] = v;
                            offset++;
                        }
                        offset += CANVAS_TILE_BYTES - 8;
                    }
                }
            }
        }
        if (tick > IRIS_FOUNTAIN_TICK)
            DrawMotes();
        if (IRIS_DURING(tick, IRIS_FOUNTAIN_TICK + 1, IRIS_FOUNTAIN_TICK + 195))
        {
            void         *vertices = slHeapAllocateEWRAM(80);
            RENDER_MODEL *model    = btRenderAllocateModelList(1);
            Sint32        scroll;
            FOUR_SPANS    leftSpans;
            FOUR_SPANS    rightSpans;

            texture.logWidth  = 5;
            texture.logHeight = 6;
            slUnitMatrixCurrent();
            model->kind     = MODEL_TEXTURED_MAX;
            model->mesh     = IrisStripMesh;
            model->vertices = vertices;
            if (tick <= IRIS_STRIPS_END_TICK)
            {
                scroll = 2 * IRIS_TEXTURE_BYTES;
                if (tick > IRIS_LEFT_STRIP_FADE_TICK)
                {
                    scroll =
                        (Sint16)(scroll
                                 - (tick - IRIS_LEFT_STRIP_FADE_TICK) * 64);
                    if (scroll < 0)
                        scroll = 0;
                }
                texture.pixels = state->sheet + IRIS_TEXTURES + scroll;
                if (!(tick & 7))
                {
                    Sint32 slot;

                    leftSpans = IrisLeftStripSpans;
                    slot      = FindFreePetal();

                    if (slot != -1)
                    {
                        Sint32 r           = slRandom() & 127;

                        petals->life[slot] = -124 * IRIS_PETAL_TICK;
                        petals->x[slot] =
                            (leftSpans.spans[(r + 1) >> 5].left
                             + slRandom() % leftSpans.spans[(r + 1) >> 5].width)
                            * toFIXED(1);
                        petals->y[slot] = toFIXED(r) + toFIXED(16);
                        petals->vx[slot] =
                            (slRandom() & 15) * 3 * (toFIXED(1) / 32);
                        petals->vy[slot] =
                            -toFIXED(0.5)
                            - (slRandom() & 31) * 3 * (toFIXED(1) / 32);
                    }
                }
                model->texture = &texture;
                btRenderTransformVertices(IrisLeftStripCorners, vertices, 10);
                btRenderDrawModelList(model);
            }
            if (tick <= IRIS_STRIPS_END_TICK)
            {
                scroll = 2 * IRIS_TEXTURE_BYTES;
                if (tick > IRIS_RIGHT_STRIP_FADE_TICK)
                {
                    scroll =
                        (Sint16)(scroll
                                 - (tick - IRIS_RIGHT_STRIP_FADE_TICK) * 64);
                    if (scroll < 0)
                        scroll = 0;
                }
                texture.pixels = state->sheet + IRIS_TEXTURES + scroll;
                if (!(tick & 7) && tick <= IRIS_RIGHT_STRIP_PETALS_END_TICK)
                {
                    Sint32 slot;

                    rightSpans = IrisRightStripSpans;
                    slot       = FindFreePetal();

                    if (slot != -1)
                    {
                        Sint32 r           = slRandom() & 127;

                        petals->life[slot] = -124 * IRIS_PETAL_TICK;
                        petals->x[slot] =
                            (rightSpans.spans[(r + 1) >> 5].left
                             + slRandom()
                                   % rightSpans.spans[(r + 1) >> 5].width)
                            * toFIXED(1);
                        petals->y[slot] = toFIXED(r) + toFIXED(16);
                        petals->vx[slot] =
                            (slRandom() & 15) * 3 * (toFIXED(1) / 32);
                        petals->vy[slot] =
                            -toFIXED(0.5)
                            - (slRandom() & 31) * 3 * (toFIXED(1) / 32);
                    }
                }
                if (!(tick & 3))
                {
                    Sint32 slot = FindFreeMote();

                    if (slot != -1)
                    {
                        state->particles[slot].x = toFIXED(32);
                        if (tick <= IRIS_WIDE_MOTES_END_TICK)
                            state->particles[slot].x +=
                                toFIXED(slRandom() & 63);
                        else
                            state->particles[slot].x +=
                                toFIXED(slRandom() & motesMask);
                        state->particles[slot].y = toFIXED(127);
                        state->particles[slot].velocityX =
                            (slRandom() & 15) * (toFIXED(1) / 16);
                        state->particles[slot].velocityY =
                            -toFIXED(1) / 2
                            - (slRandom() & 31) * 7 * (toFIXED(1) / 32);
                        state->particles[slot].variant = (slRandom() & 3) + 1;
                    }
                }
                model->texture = &texture;
                btRenderTransformVertices(IrisRightStripCorners, vertices, 10);
                btRenderDrawModelList(model);
            }
            slHeapRelease(model);
            slHeapRelease(vertices);
        }

        // The five light bars, each from its own tick: the corner's, then an
        // inner and an outer pair either side of it, one starting on the
        // canvas's left edge and slipping down it, one on its bottom edge and
        // slipping left.
        if (IRIS_BAR_SHOWN(tick, IRIS_CORNER_BAR_TICK))
        {
            Sint16 shade = IRIS_BAR_SHADE(tick, IRIS_CORNER_BAR_TICK);

            if (shade < 0 || shade > CANVAS_LEVEL_BRIGHTEST)
                shade = CANVAS_LEVEL_BRIGHTEST;
            btEffectDrawDiagonalCanvasLine(
                0, 127, IRIS_BAR_LENGTH(tick, IRIS_CORNER_BAR_TICK), shade);
        }
        if (IRIS_BAR_SHOWN(tick, IRIS_INNER_LEFT_BAR_TICK))
        {
            Sint16 shade = IRIS_BAR_SHADE(tick, IRIS_INNER_LEFT_BAR_TICK);

            if (shade < 0 || shade > CANVAS_LEVEL_BRIGHTEST)
                shade = CANVAS_LEVEL_BRIGHTEST;
            btEffectDrawDiagonalCanvasLine(
                0,
                FIXEDtoINT(
                    slMulFX(IRIS_BAR_LENGTH(tick, IRIS_INNER_LEFT_BAR_TICK)
                                * toFIXED(1),
                            toFIXED(1) / 64)
                    + toFIXED(123)),
                IRIS_BAR_LENGTH(tick, IRIS_INNER_LEFT_BAR_TICK),
                shade);
        }
        if (IRIS_BAR_SHOWN(tick, IRIS_INNER_LOWER_BAR_TICK))
        {
            Sint32 x     = toFIXED(4);
            Sint16 shade = IRIS_BAR_SHADE(tick, IRIS_INNER_LOWER_BAR_TICK);

            if (shade < 0 || shade > CANVAS_LEVEL_BRIGHTEST)
                shade = CANVAS_LEVEL_BRIGHTEST;
            x -= slMulFX(IRIS_BAR_LENGTH(tick, IRIS_INNER_LOWER_BAR_TICK)
                             * toFIXED(1),
                         toFIXED(1) / 64);
            btEffectDrawDiagonalCanvasLine(
                FIXEDtoINT(x),
                127,
                IRIS_BAR_LENGTH(tick, IRIS_INNER_LOWER_BAR_TICK),
                shade);
        }
        if (IRIS_BAR_SHOWN(tick, IRIS_OUTER_LEFT_BAR_TICK))
        {
            Sint16 shade = IRIS_BAR_SHADE(tick, IRIS_OUTER_LEFT_BAR_TICK);

            if (shade < 0 || shade > CANVAS_LEVEL_BRIGHTEST)
                shade = CANVAS_LEVEL_BRIGHTEST;
            btEffectDrawDiagonalCanvasLine(
                0,
                FIXEDtoINT(
                    slMulFX(IRIS_BAR_LENGTH(tick, IRIS_OUTER_LEFT_BAR_TICK)
                                * toFIXED(1),
                            toFIXED(3) / 128)
                    + toFIXED(120)),
                IRIS_BAR_LENGTH(tick, IRIS_OUTER_LEFT_BAR_TICK),
                shade);
        }
        if (IRIS_BAR_SHOWN(tick, IRIS_OUTER_LOWER_BAR_TICK))
        {
            Sint32 x     = toFIXED(6);
            Sint16 shade = IRIS_BAR_SHADE(tick, IRIS_OUTER_LOWER_BAR_TICK);

            if (shade < 0 || shade > CANVAS_LEVEL_BRIGHTEST)
                shade = CANVAS_LEVEL_BRIGHTEST;
            x -= slMulFX(IRIS_BAR_LENGTH(tick, IRIS_OUTER_LOWER_BAR_TICK)
                             * toFIXED(1),
                         toFIXED(3) / 128);
            btEffectDrawDiagonalCanvasLine(
                FIXEDtoINT(x),
                127,
                IRIS_BAR_LENGTH(tick, IRIS_OUTER_LOWER_BAR_TICK),
                shade);
        }

        // The healing: rings turning about the centre, then the great glow.
        if (IRIS_DURING(tick, IRIS_HEAL_TICK, IRIS_HEAL_TICK + 110))
        {
            Sint32 sinT = slSin(TRIG_TURN * 15 / 32);
            Sint32 cosT = slCos(TRIG_TURN * 15 / 32);

            for (j  = 0; j != IRIS_HEAL_RINGS * IRIS_HEAL_RING_GAP;
                 j += IRIS_HEAL_RING_GAP)
            {
                if (IRIS_HEAL_TICK - 1 + j < tick
                    && tick < IRIS_HEAL_TICK + IRIS_HEAL_RING_TICKS + j)
                {
                    Sint32 t    = tick - j - (IRIS_HEAL_TICK - 1);
                    Sint32 ry   = t >> 1;
                    Sint32 tile = BattleEffectMotePictures[1 - 1]
                                + t / 4 * MOTE_SET_BYTES;

                    for (i = 0; i != IRIS_HEAL_RING_POINTS; i++)
                    {
                        Sint32 sx =
                            slSin(i * (TRIG_TURN / IRIS_HEAL_RING_POINTS))
                            * (ry >> 1);
                        Sint32 sy =
                            slCos(i * (TRIG_TURN / IRIS_HEAL_RING_POINTS)) * ry;
                        Sint32 px = slMulFX(sx, cosT) - slMulFX(sy * 2, sinT);
                        Sint32 py = slMulFX(sx, sinT) + slMulFX(sy * 2, cosT);
                        Sint32 rowY;

                        px   = (FIXEDtoINT(px)) + (j >> 1) + CANVAS_SIZE / 2;
                        rowY = (FIXEDtoINT(py)) - (j >> 1) + 63;
                        draw[0](canvas, state->sheet + tile, px, rowY, 1, 2);
                    }
                }
            }
        }
        // The canvas flashes white for three ticks after the glow is made, and
        // once before the tall ring.
        if (IRIS_DURING(tick, IRIS_GLOW_TICK + 1, IRIS_GLOW_TICK + 3)
            || tick == IRIS_TALL_RING_TICK - 2)
            IWRAM_FILL_WORDS(
                canvas, CANVAS_BYTES, CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
        if (tick == IRIS_GLOW_TICK)
        {
            Sint32 white;
            btEffectBuildSteepShadeRampWave(state->sheet + IRIS_CONE_TEXTURE,
                                            16,
                                            IRIS_CONE_TEXTURE_SIZE,
                                            toFIXED(1));
            btEffectDrawShadedDiscQuarter(state->sheet + IRIS_TEXTURES
                                              + IRIS_TEXTURE_BYTES / 2,
                                          IRIS_TEXTURE_WIDTH,
                                          toFIXED(1));
            // The glow: the shaded circle's half laid into the top half's left
            // side and mirrored across, then the top half mirrored down; each
            // later texture is the same capped eight levels dimmer.
            for (i = 0; i != IRIS_TEXTURE_HEIGHT / 2; i++)
            {
                slDMAXCopy(state->sheet + (i << 4) + IRIS_TEXTURES
                               + IRIS_TEXTURE_BYTES / 2,
                           state->sheet + (i << 5) + IRIS_TEXTURES,
                           DMA_COPY_WORDS(8),
                           REG_DMA3);
                for (j = 0; j != IRIS_TEXTURE_WIDTH / 2; j++)
                    state->sheet[IRIS_TEXTURES + IRIS_TEXTURE_WIDTH / 2
                                 + i * IRIS_TEXTURE_WIDTH + j] =
                        state->sheet[IRIS_TEXTURES + IRIS_TEXTURE_WIDTH / 2 - 1
                                     + i * IRIS_TEXTURE_WIDTH - j];
            }
            for (i = 0; i != IRIS_TEXTURE_HEIGHT / 2; i++)
                slDMAXCopy(state->sheet + IRIS_TEXTURES + IRIS_TEXTURE_BYTES / 2
                               - IRIS_TEXTURE_WIDTH - (i << 5),
                           state->sheet + IRIS_TEXTURES + IRIS_TEXTURE_BYTES / 2
                               + (i << 5),
                           DMA_COPY_WORDS(16),
                           REG_DMA3);
            white = CANVAS_LEVEL_BRIGHTEST + 1;
            for (i = 1; i != IRIS_GLOW_TEXTURES; i++)
            {
                Uint8 *src = state->sheet + IRIS_TEXTURES;
                Uint8 *out =
                    state->sheet + IRIS_TEXTURES + i * IRIS_TEXTURE_BYTES;
                Uint8 v;

                j = 0;
                v = white - i * 8;
                for (; j != IRIS_TEXTURE_BYTES; j++)
                {
                    if (v < *src)
                        *out = v;
                    else
                        *out = *src;
                    out++;
                    src++;
                }
            }
        }
        // The wide arc of motes, spreading with the cone.
        if (IRIS_DURING(tick, IRIS_CONE_TICK, IRIS_CONE_TICK + 30))
        {
            Sint32 sinT = slSin(TRIG_TURN * 11 / 32);
            Sint32 cosT = slCos(TRIG_TURN * 11 / 32);
            Sint32 t    = tick - (IRIS_CONE_TICK - 1);
            Sint32 tile = BattleEffectMotePictures[IRIS_SWEEP_MOTE - 1]
                        + t / 4 * MOTE_SET_BYTES;

            for (i = 0; i != IRIS_WIDE_ARC_MOTES; i++)
            {
                Sint32 sx = slSin(i * IRIS_SWEEP_STEP) * (t << 1);
                Sint32 sy = slCos(i * IRIS_SWEEP_STEP) * t;
                Sint32 px = FIXEDtoINT(slMulFX(sx, cosT) - slMulFX(sy, sinT));
                Sint32 py = FIXEDtoINT(slMulFX(sx, sinT) + slMulFX(sy, cosT));

                draw[0](canvas,
                        state->sheet + tile,
                        px + 101,
                        py + 26,
                        IRIS_SWEEP_MOTE,
                        2 * IRIS_SWEEP_MOTE);
            }
        }
        // The tall ring of motes.
        if (IRIS_DURING(tick, IRIS_TALL_RING_TICK, IRIS_TALL_RING_TICK + 46))
        {
            FIXED  sinT = slSin(TRIG_TURN * 29 / 32);
            FIXED  cosT = slCos(TRIG_TURN * 7 / 8);
            Sint32 t    = tick - (IRIS_TALL_RING_TICK - 1);
            Sint32 tile = BattleEffectMotePictures[IRIS_SWEEP_MOTE - 1]
                        + t / 6 * MOTE_SET_BYTES;

            for (i = 0; i != IRIS_TALL_RING_MOTES; i++)
            {
                Sint32 a  = i * IRIS_SWEEP_STEP;
                FIXED  sx = slSin(a) * (t >> 1);
                FIXED  sy = slCos(a) * (t << 1);
                Sint32 px = FIXEDtoINT(slMulFX(sx, cosT) - slMulFX(sy, sinT));
                Sint32 py = FIXEDtoINT(slMulFX(sx, sinT) + slMulFX(sy, cosT));

                draw[0](canvas,
                        state->sheet + tile,
                        px + 93,
                        py + 32,
                        IRIS_SWEEP_MOTE,
                        2 * IRIS_SWEEP_MOTE);
            }
        }
        // The cone of light, stretching out to its full length over 64 ticks.
        if (tick >= IRIS_CONE_TICK)
        {
            void         *vertices = slHeapAllocateEWRAM(64);
            RENDER_MODEL *model    = btRenderAllocateModelList(1);
            FIXED         place[3];
            Sint32        grow[3];
            Sint32        slot;

            coneTexture.logWidth  = 5;
            coneTexture.logHeight = 5;
            coneTexture.pixels    = state->sheet + IRIS_CONE_TEXTURE;
            slUnitMatrixCurrent();
            place[0] = toFIXED(32);
            place[1] = -toFIXED(24);
            place[2] = 0;
            slMatrixTranslateVector(place);
            slRotZ(TRIG_TURN * 19 / 32);
            grow[0] = toFIXED(1);
            grow[1] = IRIS_CONE_GROWTH(tick - (IRIS_CONE_TICK - 1));
            if (grow[1] > toFIXED(1))
                grow[1] = toFIXED(1);
            grow[2] = 0;
            slMatrixScaleVector(grow);
            model->kind     = MODEL_TEXTURED_MAX;
            model->mesh     = IrisConeMesh;
            model->texture  = &coneTexture;
            model->vertices = vertices;
            btRenderTransformVertices(IrisConeCorners, vertices, 8);
            btRenderDrawModelList(model);
            slHeapRelease(model);
            slHeapRelease(vertices);
            slot = FindFreePetal();
            if (slot != -1)
            {
                petals->life[slot] = (slRandom() & 15) << 15;
                petals->x[slot]    = toFIXED(239);
                petals->y[slot]    = toFIXED(slRandom() & 255);
                petals->vx[slot]   = -(slRandom() & 31) * (toFIXED(1) / 16);
                petals->vy[slot] = ((slRandom() & 31) - 16) * (toFIXED(1) / 16);
            }
            // Every four ticks a mote flies out along the cone, one to two and
            // a half pixels a tick, and a glow drifts down and to the left.
            if (!(tick & 3))
            {
                Sint32 slot = FindFreeMote();

                if (slot != -1)
                {
                    Sint32 speed             = slRandom() & 3;

                    state->particles[slot].x = toFIXED(96);
                    state->particles[slot].y =
                        toFIXED(slRandom() & 7) + toFIXED(36);
                    state->particles[slot].z = tick;
                    state->particles[slot].velocityX =
                        slMulFX(IRIS_HALF_PIXELS_FX(speed + 2),
                                slSin(TRIG_TURN * 19 / 32));
                    state->particles[slot].velocityY =
                        -slMulFX(IRIS_HALF_PIXELS_FX(speed + 2),
                                 slCos(TRIG_TURN * 19 / 32));
                    state->particles[slot].variant =
                        (slRandom() & 3) | IRIS_MOTE_FADING;
                }
                slot = FindFreeMote();
                if (slot != -1)
                {
                    state->particles[slot].x =
                        toFIXED(slRandom() & 31) + toFIXED(96);
                    state->particles[slot].y = toFIXED(slRandom() & 31);
                    state->particles[slot].z = tick;
                    state->particles[slot].velocityX =
                        -((slRandom() & 15) * (toFIXED(1) / 8));
                    state->particles[slot].velocityY =
                        (slRandom() & 15) * (toFIXED(1) / 4);
                    state->particles[slot].velocityZ = toFIXED(1) / 2;
                    state->particles[slot].variant   = ((slRandom() & 3) + 1)
                                                   | IRIS_MOTE_GLOWING
                                                   | IRIS_MOTE_FADING;
                }
            }
        }
        // From the tall ring on the battle background shakes up and down.
        if (tick >= IRIS_TALL_RING_TICK)
        {
            if (tick & 2)
                BgScrollWork[1].y = BgScrollWork[1].y + (tick & 1) + 2;
            else
                BgScrollWork[1].y = BgScrollWork[1].y - (tick & 1) - 2;
        }
        // At the end the battle background's colours step to white.
        if (tick >= IRIS_WHITE_OUT_TICK)
        {
            {
                Uint16 *fade = FADE_PLTT;

                for (i = 0; i != BATTLE_BACKGROUND_COLORS; i++)
                {
                    Sint32 c = *fade;
                    Sint32 b = RGB_BLUE((Uint16)c);
                    Sint32 g = RGB_GREEN((Uint16)c);
                    Sint32 r = RGB_RED(c);

                    if (r < RGB_LEVEL_MAX)
                        r++;
                    if (g < RGB_LEVEL_MAX)
                        g++;
                    if (b < RGB_LEVEL_MAX)
                        b++;
                    {
                        Uint16 v = RGB(r, g, b);

                        *fade++  = v;
                    }
                }
            }
        }
        tick++;
        EFFECT_PRESENT_CANVAS(state);
    }

    camera[IRIS_CAMERA_YAW] = savedYaw;
    slHeapSlotRelease(HEAP_SLOT_RAM_CODE);
    btIrisRestoreBattle();
    IWRAM_FILL_WORDS(canvas, CANVAS_BYTES, 0);
    while (((volatile DMA_REGISTERS *)REG_DMA3)->control & DMA_BUSY)
    {
    }
    EFFECT_PRESENT_CANVAS(state);
    REG_BG2PA         = Q_8_8(0.5);
    REG_BG2X          = 0;
    BgScrollWork[1].x = savedScroll;
    for (i = 0; i != IRIS_PETALS; i++)
        fdSpriteDestroyStub(objects[i]);
    slCloseEvent(btEffectTransferCanvas);
    btEffectEndCanvasLayer();
}
