// The Tiamat summon and Dragon Driver.

#include "../battle_effect_internal.h"
#include "../effect_canvas.h"
#include "../effect_pictures.h"
#include "../effect_summons.h"
#include "battle/battle_actor.h"
#include "field/field.h"
#include "field/stubs.h"
#include "sprite_ids.h"

// Tiamat: the embers' speeds and sizes, a spark's two pixels, and the flame
// streak's six pictures.
extern ROM_TABLE Uint8 TiamatEmberSpeeds[];
extern const Uint8     TiamatSparkPixels[];
extern const Uint8     TiamatEmberSizes[];
extern const Uint8     TiamatEmberStreakWidths[];
extern const Uint8     TiamatEmberStreakHeights[];
extern ROM_TABLE Uint8 TiamatEmberStreakBiasY[];
extern const Uint16    TiamatEmberStreakPictures[];

// Who breathes the dragon's fire (btEffectRunDragonFire).
typedef enum DRAGON_FIRE_MODE
{
    DRAGON_FIRE_TIAMAT,       // Tiamat lands beside the targets and breathes
                              // the fire, then bursts away
                              // (btEffectRunImpactBurst)
    DRAGON_FIRE_DRAGON_DRIVER // no dragon is drawn: the breath starts just in
                              // front of the targets, in the LightningBolt
                              // colours
} DRAGON_FIRE_MODE;

// Fireballs rain on the targets and a blast of fire sweeps across them, in the
// LightningBolt colours.
//
// Abilities: Dragon Driver.
void btEffectRunDragonDriver(BATTLE_EFFECT_PARM *args)
{
    btEffectRunDragonFire(args, DRAGON_FIRE_DRAGON_DRIVER);
}

// Tiamat lands while fireballs rain on the targets, breathes fire across them,
// and bursts away.
//
// Abilities: Tiamat.
void btEffectRunTiamat(BATTLE_EFFECT_PARM *args)
{
    btEffectRunDragonFire(args, DRAGON_FIRE_TIAMAT);
}

#define DRAGON_FIRE_TICKS          208
// The breath of fire, then the flash that ends it.
#define DRAGON_FIRE_BREATH_TICK    128
#define DRAGON_FIRE_FLASH_TICK     160
#define DRAGON_FIRE_FLASH_END_TICK 176
// The sprites that draw Tiamat.
#define DRAGON_FIRE_TIAMAT_SPRITES 8
// Falling fireballs.
#define DRAGON_FIRE_FIREBALLS      16
// The first in state->particles.
#define DRAGON_FIRE_FIRST_FIREBALL 24
// The first spark in state->particles.
#define DRAGON_FIRE_FIRST_SPARK    40
// Embers in PARTICLES.
#define DRAGON_FIRE_EMBERS         512
// Puffs of breath, state->particles 0 to 23.
#define DRAGON_FIRE_BREATH         24
// Sparks, state->particles 40 to 63.
#define DRAGON_FIRE_SPARKS         24
// The flames a fireball burns with where it lands, in the sprite sheet.
#define DRAGON_FIRE_FLAME_PICTURES 12288
// A puff of breath shows the flash burst's six pictures, four ticks each.
#define DRAGON_FIRE_PUFF_PICTURES  6
#define DRAGON_FIRE_PUFF_TICKS     4
// A landed fireball's flame burns through its six pictures, two ticks each,
// over and over.
#define DRAGON_FIRE_BURN_PICTURES  6
#define DRAGON_FIRE_BURN_TICKS     2
// Ticks a spark flies.
#define DRAGON_FIRE_SPARK_LIFE     48
// Ticks an ember rises.
#define DRAGON_FIRE_EMBER_LIFE     256
// The level the canvas is cleared to each tick of the flash, until its last two
// ticks turn it CANVAS_LEVEL_BRIGHTEST.
#define DRAGON_FIRE_FLASH_LEVEL    16
// A spark's heading is a random one from DRAGON_FIRE_HEADING, about 110
// degrees, to an eighth of a turn past it; a puff of breath's from about 110
// degrees the other way.
#define DRAGON_FIRE_HEADING        20000

// Tiamat's pieces (state->sprites), each showing its own picture of the sprite
// sheet: piece n shows animation n. As it breathes, its head, horns, jaw and
// throat show the fire-lit pictures of its open mouth.
typedef enum TIAMAT_PIECE
{
    TIAMAT_HEAD   = 0,
    TIAMAT_HORNS  = 1,
    TIAMAT_JAW    = 3,
    TIAMAT_THROAT = 4,
} TIAMAT_PIECE;

// The animations of Tiamat's pieces as it breathes fire, the fire-lit pictures
// of its open mouth.
typedef enum TIAMAT_ANIMATION
{
    TIAMAT_HEAD_BREATHING = 8,
    TIAMAT_HORNS_BREATHING,
    TIAMAT_JAW_BREATHING,
    TIAMAT_THROAT_BREATHING,
} TIAMAT_ANIMATION;

// Fireballs rain on the targets and burn where they land while embers rise from
// the ground; then a blast of fire sweeps across them and the screen flares
// white. Against a two-part enemy Tiamat is drawn at the formations' usual
// scale rather than its large one, and stands 8 pixels further right and lower,
// with its sparks and breath.
void btEffectRunDragonFire(BATTLE_EFFECT_PARM *args, Sint32 mode)
{
    SCREEN_POINT         origin;
    BLITTER_PAIR         draw;
    void                *canvas;
    BATTLE_CAMERA       *camera;
    BATTLE_EFFECT_STATE *state;
    Sint32               tick;
    Uint8               *sheet;
    Sint32               i;

    canvas = RamHeapSlots->battleCanvas;
    camera = RamHeapSlots->cameraState;
    state  = RamHeapSlots->battleEffect;
    sheet  = RamHeapSlots->battleSheet;

    btEffectStartCanvasLayer(0);
    REG_BLDALPHA = EFFECT_BLEND_ADD;
    REG_BG2CNT   = BGCNT_CHAR_BASE(1) | BGCNT_256_COLORS | BGCNT_SCREEN_BASE(7);
    btEffectBuildCanvasBlitters(0, draw);
    btResourceLoadAndDecompress(RESOURCE_FLASH_BURST_SHEET, state->sheet, 1, 1);
    btResourceLoadAndDecompress(RESOURCE_EMBER_STREAK_SHEET,
                                state->sheet + DRAGON_FIRE_FLAME_PICTURES,
                                1,
                                0);
    btResourceLoadAndDecompress(RESOURCE_YELLOW_GLOW_SHEET, sheet, 0, 0);
    if (mode == DRAGON_FIRE_DRAGON_DRIVER)
    {
        LOAD_BG_PALETTE(RESOURCE_LIGHTNING_BOLT_SHEET);
    }
    EFFECT_START_TRANSFER(
        state, CANVAS_COPY_AND_FADE, CANVAS_FADE_THREE_QUARTERS);
    {
        VECTOR2 focus;
        Sint32  direction;
        Sint32  twoPartTarget;

        twoPartTarget = 0;
        if (btObjectGetStub(args->targets[0])->object->recordStorageKind
            == ACTOR_SPRITE_GROUP)
            twoPartTarget = 1;

        if (mode == DRAGON_FIRE_TIAMAT)
            direction = 1;
        else if (args->side == EFFECT_SIDE_PARTY)
            direction = -1;
        else
            direction = 1;
        if (mode == DRAGON_FIRE_DRAGON_DRIVER)
        {
            btEffectPosProjectScaledBattler(args->user, &origin);
            // DEAD: the halved x is replaced below; the ROM keeps the halving
            // and its store.
            origin.x /= 2;
            origin.y  = 66;
            if (args->side == EFFECT_SIDE_PARTY)
                origin.x = 76;
            else
                origin.x = 44;
        }

        if (twoPartTarget == 1)
        {
            focus.x = toFIXED(220);
            focus.y = -toFIXED(52);
        }
        else
        {
            focus.x = toFIXED(212);
            focus.y = -toFIXED(60);
        }
        EFFECT_FREE_PARTICLES(i, state->particles, 64);
        for (i = 0; i != DRAGON_FIRE_FIREBALLS; i++)
        {
            PARTICLE *fireball =
                &state->particles[DRAGON_FIRE_FIRST_FIREBALL + i];

            if (direction == 1)
                fireball->x = (slRandom() & 127) + 128;
            else
                fireball->x = (slRandom() & 127) - 128;
            fireball->y       = (slRandom() & 7) - 72;
            fireball->variant = -(slRandom() & 31);
        }
        EFFECT_FREE_PARTICLES(i, PARTICLES, DRAGON_FIRE_EMBERS);
        if (mode == DRAGON_FIRE_TIAMAT)
        {
            btEffectShowLivingTargets(state->args);
            slSynch(1);
            btEffectCreateSprites(DRAGON_FIRE_TIAMAT_SPRITES, SPRITE_TIAMAT, 2);
        }

        for (tick = 0; tick != DRAGON_FIRE_TICKS; tick++)
        {
            // A or B skips to the flash.
            if ((PerWork.repeat & (KEY_A | KEY_B)) && tick > 48
                && tick < DRAGON_FIRE_FLASH_TICK)
            {
                // What the breath would have done: Tiamat opens its jaws and
                // the targets reel.
                if (mode == DRAGON_FIRE_TIAMAT)
                {
                    fdSpriteStartAnimationStub(state->sprites[TIAMAT_HEAD],
                                               TIAMAT_HEAD_BREATHING);
                    fdSpriteStartAnimationStub(state->sprites[TIAMAT_HORNS],
                                               TIAMAT_HORNS_BREATHING);
                    fdSpriteStartAnimationStub(state->sprites[TIAMAT_JAW],
                                               TIAMAT_JAW_BREATHING);
                    fdSpriteStartAnimationStub(state->sprites[TIAMAT_THROAT],
                                               TIAMAT_THROAT_BREATHING);
                }
                EFFECT_FOR_EACH_TARGET(i, args)
                {
                    btEffectTintBattler(args->targets[i],
                                        SPRITE_COLOR_RED_TINT,
                                        POSE_DAMAGE,
                                        TINT_KEEP,
                                        0);
                    btMotionApplyKnockbackStub(args->targets[i],
                                               KNOCKBACK_HURL);
                }
                tick = DRAGON_FIRE_FLASH_TICK;
            }
            EFFECT_VIEW_FROM_CAMERA(camera);
            if (tick == 178)
                EFFECT_SHOW_DAMAGE(SE_HEAVY_IMPACT);

            if (tick == DRAGON_FIRE_BREATH_TICK)
                state->transferValue = CANVAS_FADE_HALF;
            if (tick == DRAGON_FIRE_FLASH_END_TICK)
            {
                EFFECT_SET_TRANSFER(
                    state, CANVAS_COPY_AND_DARKEN, CANVAS_FILL_WORD(2));
                slWordsCopyEntry(
                    (void *)BG_PLTT,
                    slResourceGetTableEntry(RESOURCE_EMBER_STREAK_SHEET),
                    SHEET_PALETTE_BYTES);
            }
            else if (tick >= DRAGON_FIRE_FLASH_TICK
                     && tick < DRAGON_FIRE_FLASH_END_TICK)
            {
                EFFECT_SET_TRANSFER(state,
                                    CANVAS_COPY_AND_CLEAR,
                                    CANVAS_FILL_WORD(DRAGON_FIRE_FLASH_LEVEL));
                if (tick > 173)
                    state->transferValue =
                        CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST);
                btPaletteBrightenBgEntries(2, 2, 2);
            }

            // Embers rise from the ground.
            if (tick >= 33 && tick < DRAGON_FIRE_FLASH_END_TICK)
            {
                Sint32 spawned = 0;
                Sint32 limit   = 1;

                if (tick > 103)
                    limit = 8;
                for (i = 0; i != DRAGON_FIRE_EMBERS; i++)
                {
                    PARTICLE *ember = &PARTICLES[i];

                    if (ember->variant == -1)
                    {
                        ember->x = toFIXED((slRandom() & 255) - 32);
                        ember->y = toFIXED(112);
                        ember->velocityX =
                            ((slRandom() & 127) + TiamatEmberSpeeds[i & 3])
                            << 9;
                        ember->velocityY =
                            -((slRandom() & 127) + TiamatEmberSpeeds[i & 3])
                            << 11;
                        ember->variant = 0;
                        spawned++;
                        if (spawned == limit)
                            break;
                    }
                }
            }

            // Sparks fly up from Tiamat's head, or in Dragon Driver from where
            // the breath starts.
            if (tick >= 41 && tick < DRAGON_FIRE_BREATH_TICK)
            {
                Sint32 spawned = 0;

                if (tick & 1)
                {
                    for (i = 0; i != DRAGON_FIRE_SPARKS; i++)
                    {
                        PARTICLE *spark =
                            &state->particles[DRAGON_FIRE_FIRST_SPARK + i];

                        if (spark->variant == -1)
                        {
                            Sint32 speed = (slRandom() & 255) + 128;
                            Sint32 angle =
                                (slRandom() & 0x1fff) + DRAGON_FIRE_HEADING;

                            if (mode == DRAGON_FIRE_TIAMAT)
                            {
                                if (twoPartTarget == 1)
                                {
                                    spark->x =
                                        INTtoFIXED((slRandom() & 7) + 78);
                                    spark->y = toFIXED(78);
                                }
                                else
                                {
                                    spark->x =
                                        INTtoFIXED((slRandom() & 7) + 78);
                                    spark->y = toFIXED(70);
                                }
                            }
                            else
                            {
                                spark->x =
                                    toFIXED((slRandom() & 7) + origin.x - 8);
                                spark->y = toFIXED(origin.y);
                            }
                            spark->velocityX = speed * slSin(angle) >> 9;
                            spark->velocityY = speed * slCos(angle) >> 9;
                            spark->variant   = 0;
                            spawned++;
                            if (spawned == 1)
                                break;
                        }
                    }
                }
            }
            if (tick == 48)
                slSoundPlayStub(SE_RUMBLE);
            if (tick == DRAGON_FIRE_BREATH_TICK)
                slSoundPlayStub(SE_CRASH);

            // Breath: puffs of fire thrown across the targets.
            if (tick > DRAGON_FIRE_BREATH_TICK
                && tick < DRAGON_FIRE_FLASH_END_TICK)
            {
                Sint32 spawned = 0;

                for (i = 0; i != DRAGON_FIRE_BREATH; i++)
                {
                    PARTICLE *puff = &state->particles[i];

                    if (puff->variant == -1)
                    {
                        Sint32 speed = (slRandom() & 255) + 128;
                        Sint32 angle =
                            (slRandom() & 0x1fff) - DRAGON_FIRE_HEADING;

                        if (mode == DRAGON_FIRE_TIAMAT)
                        {
                            if (twoPartTarget == 1)
                            {
                                puff->x = toFIXED(72);
                                puff->y = toFIXED(72);
                            }
                            else
                            {
                                puff->x = toFIXED(68);
                                puff->y = toFIXED(64);
                            }
                        }
                        else
                        {
                            puff->x = toFIXED(origin.x);
                            puff->y = toFIXED(origin.y);
                        }
                        puff->velocityX = speed * slSin(angle) >> 6;
                        puff->velocityY = speed * slCos(angle) >> 6;
                        puff->variant   = 0;
                        spawned++;
                        if (spawned == 1)
                            break;
                    }
                }
            }

            if (tick < DRAGON_FIRE_FLASH_END_TICK)
            {
                for (i = 0; i != DRAGON_FIRE_BREATH; i++)
                {
                    PARTICLE *puff = &state->particles[i];

                    if (puff->variant >= 0)
                    {
                        draw[0](canvas,
                                state->sheet
                                    + (puff->variant >> 2)
                                          * PICTURE_BYTES(FLASH_BURST),
                                FIXED_INTEGER_PART(puff->x)
                                    - FLASH_BURST_WIDTH / 2,
                                FIXED_INTEGER_PART(puff->y)
                                    - FLASH_BURST_HEIGHT / 2,
                                FLASH_BURST_WIDTH,
                                FLASH_BURST_HEIGHT);
                        puff->x += puff->velocityX * direction;
                        puff->y += puff->velocityY;
                        puff->variant++;
                        if (puff->variant
                            == DRAGON_FIRE_PUFF_PICTURES
                                   * DRAGON_FIRE_PUFF_TICKS)
                            puff->variant = -1;
                    }
                }
            }

            for (i = 0; i != DRAGON_FIRE_SPARKS; i++)
            {
                PARTICLE *spark =
                    &state->particles[DRAGON_FIRE_FIRST_SPARK + i];
                Sint32 size = 1;

                if (spark->variant >= 0)
                {
                    draw[1](canvas,
                            TiamatSparkPixels,
                            FIXED_INTEGER_PART(spark->x),
                            FIXED_INTEGER_PART(spark->y) - size,
                            size,
                            size * 2);
                    spark->x         += spark->velocityX * direction;
                    spark->y         += spark->velocityY;
                    spark->velocityY += -toFIXED(1) / 64;
                    spark->variant++;
                    if (spark->variant == DRAGON_FIRE_SPARK_LIFE)
                        spark->variant = -1;
                }
            }

            // Embers rise, then curve away.
            if (tick < DRAGON_FIRE_FLASH_END_TICK)
            {
                for (i = 0; i != DRAGON_FIRE_EMBERS; i++)
                {
                    PARTICLE *ember = &PARTICLES[i];

                    if (ember->variant >= 0)
                    {
                        Uint8 size = TiamatEmberSizes[i & 3];

                        draw[0](canvas,
                                sheet + BattleEffectMotePictures[size - 1],
                                FIXED_INTEGER_PART(ember->x) - size / 2,
                                FIXED_INTEGER_PART(ember->y) - size,
                                size,
                                size * 2);
                        ember->x += ember->velocityX * direction;
                        ember->y += ember->velocityY;
                        if (tick > DRAGON_FIRE_BREATH_TICK)
                        {
                            if (i & 1)
                                ember->velocityX += -toFIXED(1) / 2;
                            else
                                ember->velocityX += -toFIXED(1) / 8;
                        }
                        else
                        {
                            ember->velocityY += -toFIXED(1) / 64;
                        }
                        ember->variant++;
                        if (ember->variant == DRAGON_FIRE_EMBER_LIFE)
                            ember->variant = -1;
                    }
                }
            }

            if (tick == DRAGON_FIRE_BREATH_TICK)
                state->shakeFrame = 48;
            if (mode == DRAGON_FIRE_TIAMAT && tick == 48)
                state->shakeFrame = 8;

            // Tiamat swoops down.
            if (tick >= 40 && tick <= 47)
            {
                focus.x += -toFIXED(8);
                focus.y += toFIXED(16);
            }
            if (mode == DRAGON_FIRE_TIAMAT)
            {
                if (tick == DRAGON_FIRE_BREATH_TICK)
                {
                    fdSpriteStartAnimationStub(state->sprites[TIAMAT_HEAD],
                                               TIAMAT_HEAD_BREATHING);
                    fdSpriteStartAnimationStub(state->sprites[TIAMAT_HORNS],
                                               TIAMAT_HORNS_BREATHING);
                    fdSpriteStartAnimationStub(state->sprites[TIAMAT_JAW],
                                               TIAMAT_JAW_BREATHING);
                    fdSpriteStartAnimationStub(state->sprites[TIAMAT_THROAT],
                                               TIAMAT_THROAT_BREATHING);
                }
                if (tick == DRAGON_FIRE_FLASH_END_TICK)
                {
                    fdSpriteStartAnimationStub(state->sprites[TIAMAT_HEAD],
                                               TIAMAT_HEAD);
                    fdSpriteStartAnimationStub(state->sprites[TIAMAT_HORNS],
                                               TIAMAT_HORNS);
                    fdSpriteStartAnimationStub(state->sprites[TIAMAT_JAW],
                                               TIAMAT_JAW);
                    fdSpriteStartAnimationStub(state->sprites[TIAMAT_THROAT],
                                               TIAMAT_THROAT);
                }
                if (twoPartTarget == 1)
                    btEffectPlaceFormationSprites(
                        SUMMON_FORMATION_TIAMAT_ALTERNATE, focus.x, focus.y);
                else
                    btEffectPlaceFormationSprites(
                        SUMMON_FORMATION_TIAMAT, focus.x, focus.y);
            }
            if (tick == 138)
            {
                EFFECT_FOR_EACH_TARGET(i, args)
                {
                    btEffectTintBattler(args->targets[i],
                                        SPRITE_COLOR_RED_TINT,
                                        POSE_DAMAGE,
                                        TINT_KEEP,
                                        0);
                    btMotionApplyKnockbackStub(args->targets[i],
                                               KNOCKBACK_HURL);
                }
            }

            if (tick < DRAGON_FIRE_FLASH_END_TICK)
            {
                for (i = 0; i != DRAGON_FIRE_FIREBALLS; i++)
                {
                    PARTICLE *fireball =
                        &state->particles[DRAGON_FIRE_FIRST_FIREBALL + i];

                    if (fireball->y > 55)
                    {
                        if (fireball->variant >= 0
                            && fireball->variant < DRAGON_FIRE_BURN_PICTURES
                                                       * DRAGON_FIRE_BURN_TICKS)
                        {
                            Sint32 picture =
                                fireball->variant / DRAGON_FIRE_BURN_TICKS;

                            draw[0](canvas,
                                    state->sheet
                                        + TiamatEmberStreakPictures[picture]
                                        + DRAGON_FIRE_FLAME_PICTURES,
                                    fireball->x
                                        - TiamatEmberStreakWidths[picture] / 2,
                                    fireball->y
                                        + TiamatEmberStreakBiasY[picture],
                                    TiamatEmberStreakWidths[picture],
                                    TiamatEmberStreakHeights[picture]);
                        }
                        fireball->variant++;
                        if (fireball->variant
                            == DRAGON_FIRE_BURN_PICTURES
                                   * DRAGON_FIRE_BURN_TICKS)
                            fireball->variant = 0;
                    }
                    else if (fireball->variant == 0)
                    {
                        Sint32 size  = MOTE_PICTURES;

                        fireball->x -= direction * 6;
                        fireball->y += 6;
                        if (tick <= 47 && fireball->y > 55)
                            slSoundPlayStub(SE_WHOOSH);
                        draw[0](canvas,
                                sheet + BattleEffectMotePictures[size - 1],
                                fireball->x - size / 2,
                                fireball->y + 30,
                                size,
                                size * 2);
                    }
                    else
                    {
                        fireball->variant++;
                    }
                }
            }
            btCameraShake(8, 8);
            EFFECT_END_TICK(state);
        }

        slCloseEvent(btEffectTransferCanvas);
        EFFECT_RELEASE_BLITTERS();
        if (mode == DRAGON_FIRE_TIAMAT)
        {
            if (twoPartTarget == 1)
                btEffectRunImpactBurst(
                    SUMMON_FORMATION_TIAMAT_ALTERNATE, focus.x, focus.y);
            else
                btEffectRunImpactBurst(
                    SUMMON_FORMATION_TIAMAT, focus.x, focus.y);
        }
        if (mode == DRAGON_FIRE_TIAMAT)
        {
            for (i = 0; i != DRAGON_FIRE_TIAMAT_SPRITES; i++)
                fdSpriteDestroyStub(state->sprites[i]);
        }
    }
    btEffectEndCanvasLayer();
}
