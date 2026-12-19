// Plasma, and the spark groups of Blast and Dynamite.

#include "../battle_effect_internal.h"
#include "../effect_canvas.h"
#include "../effect_modes.h"
#include "../effect_pictures.h"
#include "battle_effect/battle_effect_table.h"

// Plasma: the sparks and shake of each lightning pillar, the columns, and the
// counts, by variant.
extern const Uint16     PlasmaSparks[];
extern const Uint8      PlasmaColumns[];
extern const Uint8      PlasmaCounts[];
// The spark groups' shapes, by variant: sparks in a group, groups and each
// group's x.
extern ROM_TABLE Uint16 SparkGroupsShapes[][5];
// Plasma's flash burst picture for each three ticks of a flash.
extern const Uint8      PlasmaFlashPictures[];

// The lightning pillars throw their sparks into one pool in PARTICLES, as
// Volcano's fire pillars do.
#define PLASMA_SPARK_COUNT            PARTICLE_POOL_COUNT
// The ground the sparks fly up from and bounce off.
#define PLASMA_GROUND_Y               104

#define PLASMA_SPACING                8 // ticks between pillars
// The second picture in the sprite sheet, after the first 48x112 one.
#define PLASMA_SECOND_PICTURE         PICTURE_BYTES(LIGHTNING_PILLAR)
// The canvas level a strike floods the whole canvas with: the flash that tints
// the battle as each pillar comes down.
#define PLASMA_FLASH_LEVEL            16

// PlasmaColumns has seven pillars for each side.
#define PLASMA_COLUMN_X(side, pillar) PlasmaColumns[(pillar) + (side) * 7]

// Each Plasma variant's pair in PlasmaSparks: the sparks per pillar and the
// ticks of shake.
#define PLASMA_SPARKS                 0 // sparks each lightning pillar throws
// ticks the screen shakes at each strike
#define PLASMA_SHAKE_TICKS            1

// Pillars of lightning strike one after another, each with a flash, throwing
// sparks up from the ground and knocking the targets back.
//
// Abilities: Plasma, Shine Plasma, Spark Plasma, Thunderclap, Thunderbolt,
// Thunderhead.
void btEffectRunPlasma(BATTLE_EFFECT_PARM *args)
{
    DRAW_RECTANGLE       draw[2];
    BATTLE_EFFECT_STATE *state;
    void                *canvas;
    Sint32               i;
    Uint8               *sprites;
    Sint32               count;
    Sint32               frame;
    Sint32               k;
    Sint32               start;
    PARTICLE            *spark;
    PARTICLE            *sparks;

    state   = RamHeapSlots->battleEffect;
    canvas  = RamHeapSlots->battleCanvas;
    sprites = RamHeapSlots->battleSheet;
    btEffectStartCanvasLayer(BGCNT_PRIORITY(1));
    REG_BLDALPHA = EFFECT_BLEND_ADD;
    EFFECT_LOAD_BLITTER(
        HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, BLITTER_ADDITIVE);
    draw[0] = RamHeapSlots->ramCode;
    EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                        EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_X,
                        BLITTER_MAX);
    draw[1] = RamHeapSlots->ramCodePaired;
    btResourceLoadAndDecompress(
        RESOURCE_LIGHTNING_PILLAR_SHEET, state->sheet, 1, 1);
    btResourceLoadAndDecompress(RESOURCE_YELLOW_GLOW_SHEET, sprites, 0, 0);
    if (args->variant != EFFECT_VARIANT_STRONGEST)
    {
        LOAD_BG_PALETTE(RESOURCE_VIOLET_PALETTE_B);
    }

    for (k = 0; k != PLASMA_SPARK_COUNT; k++)
        PARTICLES[k].variant = 0;
    sparks = PARTICLES;
    EFFECT_START_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
    count = PlasmaCounts[args->variant];

    for (frame = 0; frame != count * 8 - count + 42; frame++)
    {
        if (args->variant == EFFECT_VARIANT_STRONGEST && frame <= 63)
        {
            BATTLE_CAMERA *camera = RamHeapSlots->cameraState;
            Sint32         speed;

            // A 256th of a turn a tick, slowing from tick 56.
            if (frame <= 55)
                speed = TRIG_TURN / 256;
            else
                speed = TRIG_TURN / 256 - (frame - 56) * 8;
            if (args->side == EFFECT_SIDE_PARTY)
                camera->yaw -= speed;
            else
                camera->yaw += speed;
        }
        if (frame == 24)
            EFFECT_SHOW_DAMAGE(SE_HEAVY_IMPACT);

        // Each pillar strikes with a flash.
        for (i = 0; i != count; i++)
        {
            start = i * PLASMA_SPACING;
            if (frame == start)
            {
                slSoundPlayStub(SE_HEAVY_IMPACT);
                slWordsFillEntry(
                    canvas, CANVAS_BYTES, CANVAS_FILL_WORD(PLASMA_FLASH_LEVEL));
            }
            if (frame >= start && frame < start + 9)
            {
                if (frame >= start + 1 && frame < start + 2)
                    draw[0](canvas,
                            state->sheet,
                            PLASMA_COLUMN_X(args->side, i)
                                - LIGHTNING_PILLAR_WIDTH / 2,
                            0,
                            LIGHTNING_PILLAR_WIDTH,
                            LIGHTNING_PILLAR_HEIGHT);
                if (frame >= start + 2 && frame < start + 4)
                    draw[0](canvas,
                            state->sheet + PLASMA_SECOND_PICTURE,
                            PLASMA_COLUMN_X(args->side, i)
                                - LIGHTNING_PILLAR_WIDTH / 2,
                            0,
                            LIGHTNING_PILLAR_WIDTH,
                            LIGHTNING_PILLAR_HEIGHT);

                // Sparks fly up from the pillar's foot, and the screen shakes.
                if (frame == start + 2)
                {
                    Sint32 spawned = 0;

                    for (k = 0; k != PLASMA_SPARK_COUNT; k++)
                    {
                        spark = &sparks[k];
                        if (spark->variant == 0)
                        {
                            Sint32 speed;
                            Sint32 angle;

                            speed    = (slRandom() & 0x3ff) + 32;
                            angle    = (slRandom() & 0x7fff) - DEGtoANG(90);

                            spark->x = toFIXED(PLASMA_COLUMN_X(args->side, i));
                            spark->y = toFIXED(PLASMA_GROUND_Y);
                            spark->velocityX = (slSin(angle) * speed) >> 7;
                            spark->velocityY =
                                -((slCos(angle) * speed) << 1) >> 7;
                            spark->variant = (slRandom() & 7) + 32;
                            spawned++;
                            if (spawned
                                == PlasmaSparks[args->variant * 2
                                                + PLASMA_SPARKS])
                                break;
                        }
                    }
                    state->shakeFrame =
                        PlasmaSparks[args->variant * 2 + PLASMA_SHAKE_TICKS];
                }
            }
            // The targets recoil.
            if (frame == start + 4)
            {
                EFFECT_FOR_EACH_TARGET(k, args)
                {
                    btMotionApplyKnockbackStub(args->targets[k], KNOCKBACK_HOP);
                    btEffectTintBattler(args->targets[k],
                                        SPRITE_COLOR_WHITE,
                                        POSE_DAMAGE,
                                        k,
                                        8);
                }
            }
        }

        // Sparks fall, bounce and shrink as they die.
        for (k = 0; k != PLASMA_SPARK_COUNT; k++)
        {
            spark = &sparks[k];
            if (spark->variant > 0)
            {
                spark->variant--;
                btParticleAdvanceWithGravity2D(spark, 60, toFIXED(1) / 16);
                if (spark->y > toFIXED(PLASMA_GROUND_Y))
                {
                    spark->velocityY = -spark->velocityY / 2;
                }
                else
                {
                    Sint32 x = FIXEDtoINT(spark->x);
                    Sint32 y;
                    Sint32 size;

                    if (spark->x >= 0 && x <= 119 && spark->y >= 0)
                    {
                        y    = FIXEDtoINT(spark->y);
                        size = spark->variant / 8 + 1;
                        EFFECT_DRAW_MOTE(
                            draw[k & 1], canvas, sprites, x, y, size);
                    }
                }
            }
        }

        btCameraShake(8, 16);
        EFFECT_END_TICK(state);
    }

    EFFECT_FINISH_CANVAS();
}

// Bursts go off behind the battle's first layer.
//
// Abilities: Blast, Nova, Supernova, Fire Bomb, Cluster Bomb, Carpet Bomb.
void btEffectRunNova(BATTLE_EFFECT_PARM *args)
{
    btEffectRunSparkGroups(args, SPARK_GROUPS_NOVA);
}

// Orange bursts go off in front of the battle, which darkens behind them.
//
// Abilities: Dynamite, Angry Mine.
void btEffectRunDynamite(BATTLE_EFFECT_PARM *args)
{
    btEffectRunSparkGroups(args, SPARK_GROUPS_DYNAMITE);
}

// Each spark group variant's row of SparkGroupsShapes: sparks per burst,
// bursts, and from SPARK_GROUPS_OFFSET each burst's offset across.
#define SPARK_GROUPS_SPARKS      0  // sparks each burst throws
#define SPARK_GROUPS_BURSTS      1  // bursts, SPARK_GROUPS_SPACING ticks apart
#define SPARK_GROUPS_OFFSET      2  // burst i's offset across, at [2 + i]

#define SPARK_GROUPS_FLASHES     16 // flashes kept per burst
#define SPARK_GROUPS_SPACING     8  // ticks between bursts
#define SPARK_GROUPS_RING        12 // of which drawn as the ring
#define SPARK_GROUPS_FLASH_DRAWN 18 // a flash is drawn over its final 18 ticks
#define SPARK_GROUPS_FLASH_LIFE                                                \
    25                              // a ring flash's ticks, one more every
                                    // second flash out
#define SPARK_GROUPS_GROUND_Y     108 // the ground the sparks bounce off

// Burst i is centred at the origin plus its offset less this, across the
// screen; when the party casts, at the origin less its offset plus this.
#define SPARK_GROUPS_CENTRE_SHIFT 28

// One to three bursts go off: each flashes, rings itself with smaller flashes
// that fade, and throws out sparks that bounce on the ground, knocking the
// targets back.
void btEffectRunSparkGroups(BATTLE_EFFECT_PARM *args, Sint32 mode)
{
    SCREEN_POINT         screenPos;
    DRAW_RECTANGLE       draw[2];
    BATTLE_EFFECT_STATE *state;
    void                *canvas;
    Sint32               i;
    Sint32               frame;
    Uint8               *graphics;
    Sint32               originX;
    Sint32               originY;
    Sint32               j;
    Sint32               start;
    PARTICLE            *sparks;

    state    = RamHeapSlots->battleEffect;
    canvas   = RamHeapSlots->battleCanvas;
    graphics = RamHeapSlots->battleSheet;

    if (mode == SPARK_GROUPS_NOVA)
    {
        btEffectStartCanvasLayer(BGCNT_PRIORITY(1));
        originX = 60;
        originY = 48;
    }
    else if (mode == SPARK_GROUPS_DYNAMITE)
    {
        btEffectStartCanvasLayer(0);
        originX          = 60;
        originY          = 64;
        state->fadeFrame = BACKGROUND_DARKEN_TICKS;
        state->fadeStep  = 0;
    }
    else
    {
        btEffectStartCanvasLayer(0);
        btEffectPosProjectScaledBattler(args->user, &screenPos);
        originX = screenPos.x / 2;
        originY = screenPos.y + 48;
    }

    REG_BLDALPHA = EFFECT_BLEND_ADD;
    btEffectBuildCanvasBlitters(0, draw);
    btResourceLoadAndDecompress(RESOURCE_FLASH_BURST_SHEET, state->sheet, 1, 1);
    btResourceLoadAndDecompress(RESOURCE_YELLOW_GLOW_SHEET, graphics, 0, 0);
    if (mode == SPARK_GROUPS_DYNAMITE)
    {
        LOAD_BG_PALETTE(RESOURCE_ORANGE_PALETTE_B);
    }
    else if (mode == SPARK_GROUPS_RISING)
    {
        LOAD_BG_PALETTE(RESOURCE_LIGHTNING_BOLT_SHEET);
    }

    sparks = PARTICLES;

    for (i = 0; i != SparkGroupsShapes[args->variant][SPARK_GROUPS_BURSTS]; i++)
    {
        for (j = 0; j != SPARK_GROUPS_FLASHES; j++)
        {
            PARTICLE *point;
            Sint32    radius;
            Sint32    angle;

            point          = &state->particles[i * SPARK_GROUPS_FLASHES + j];
            radius         = j * 2;
            angle          = slRandom() & TRIG_ANGLE_MASK;
            point->x       = slSin(angle) * radius;
            point->y       = -(slCos(angle) * radius);
            point->variant = j / 2 + SPARK_GROUPS_FLASH_LIFE;
        }
        for (j = 0; j != SparkGroupsShapes[args->variant][SPARK_GROUPS_SPARKS];
             j++)
        {
            PARTICLE *spark;
            Sint32    speed;
            Sint32    angle;

            spark = sparks
                  + i * SparkGroupsShapes[args->variant][SPARK_GROUPS_SPARKS]
                  + j;
            speed = (slRandom() & 0x3ff) + 32;
            angle = slRandom() & TRIG_ANGLE_MASK;
            if (args->side == EFFECT_SIDE_PARTY)
                spark->x = INTtoFIXED(
                    originX
                    - SparkGroupsShapes[args->variant][SPARK_GROUPS_OFFSET + i]
                    + SPARK_GROUPS_CENTRE_SHIFT);
            else
                spark->x = INTtoFIXED(
                    originX
                    + SparkGroupsShapes[args->variant][SPARK_GROUPS_OFFSET + i]
                    - SPARK_GROUPS_CENTRE_SHIFT);
            spark->y         = toFIXED(originY);
            spark->velocityX = (slSin(angle) * speed) >> 6;
            spark->velocityY = -((slCos(angle) * speed) << 1) >> 6;
            spark->variant   = (slRandom() & 7) + 32;
        }
    }
    EFFECT_START_TRANSFER(
        state, CANVAS_COPY_AND_FADE, CANVAS_FADE_THREE_QUARTERS);

    for (frame = 0; frame
                    != SparkGroupsShapes[args->variant][SPARK_GROUPS_BURSTS]
                               * SPARK_GROUPS_SPACING
                           + 40;
         frame++)
    {
        BATTLE_CAMERA *camera = RamHeapSlots->cameraState;

        // The strongest variant turns the camera.
        if (args->variant == EFFECT_VARIANT_STRONGEST && frame <= 51)
        {
            if (args->side == EFFECT_SIDE_ENEMIES)
                camera->yaw += TRIG_TURN / 256;
            else
                camera->yaw -= TRIG_TURN / 256;
        }
        // Severe Blow's flash.
        if (args->variant == SPARK_GROUPS_SEVERE_BLOW && frame == 4)
            slWordsFillEntry(
                canvas, CANVAS_BYTES, CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));

        if (mode == SPARK_GROUPS_DYNAMITE || mode == SPARK_GROUPS_RISING)
        {
            if (frame == 2)
            {
                slSoundPlayStub(SE_CRASH);
                EFFECT_SHOW_DAMAGE(SE_CRASH);
            }
        }
        else
        {
            if (frame == 2)
                slSoundPlayStub(SE_CRASH);
            if (frame == 24)
                EFFECT_SHOW_DAMAGE(SE_HEAVY_IMPACT);
        }

        // Each burst flashes, then its ring and sparks, and the targets reel.
        for (i = 0; i != SparkGroupsShapes[args->variant][SPARK_GROUPS_BURSTS];
             i++)
        {
            start = i * SPARK_GROUPS_SPACING;
            if (frame == start)
                state->shakeFrame = 12;

            if (frame >= start && frame < start + 2)
            {
                if (args->side == EFFECT_SIDE_PARTY)
                    DRAW_CENTERED_RECTANGLE(
                        draw[0],
                        canvas,
                        state->sheet,
                        originX
                            - SparkGroupsShapes[args->variant]
                                               [SPARK_GROUPS_OFFSET + i]
                            + SPARK_GROUPS_CENTRE_SHIFT,
                        originY,
                        FLASH_BURST_WIDTH,
                        FLASH_BURST_HEIGHT);
                else
                    DRAW_CENTERED_RECTANGLE(
                        draw[0],
                        canvas,
                        state->sheet,
                        originX
                            + SparkGroupsShapes[args->variant]
                                               [SPARK_GROUPS_OFFSET + i]
                            - SPARK_GROUPS_CENTRE_SHIFT,
                        originY,
                        FLASH_BURST_WIDTH,
                        FLASH_BURST_HEIGHT);
            }

            if (frame >= start)
            {
                for (j = 0; j != SPARK_GROUPS_RING; j++)
                {
                    PARTICLE *point;
                    Sint32    x;
                    Sint32    y;

                    point = &state->particles[i * SPARK_GROUPS_FLASHES + j];
                    y     = FIXED_INTEGER_PART(point->y) + originY;
                    if (args->side == EFFECT_SIDE_PARTY)
                        x = FIXED_INTEGER_PART(point->x) + originX
                          - SparkGroupsShapes[args->variant]
                                             [SPARK_GROUPS_OFFSET + i]
                          + SPARK_GROUPS_CENTRE_SHIFT;
                    else
                        x = FIXED_INTEGER_PART(point->x) + originX
                          + SparkGroupsShapes[args->variant]
                                             [SPARK_GROUPS_OFFSET + i]
                          - SPARK_GROUPS_CENTRE_SHIFT;
                    if (point->variant >= 0
                        && point->variant < SPARK_GROUPS_FLASH_DRAWN)
                        DRAW_CENTERED_RECTANGLE(
                            draw[0],
                            canvas,
                            state->sheet
                                + PlasmaFlashPictures[point->variant / 3]
                                      * PICTURE_BYTES(FLASH_BURST),
                            x,
                            y,
                            FLASH_BURST_WIDTH,
                            FLASH_BURST_HEIGHT);
                    if (point->variant > 0)
                        point->variant--;
                    else
                        point->variant = -1;
                }
            }

            // The sparks fly and fall (or rise, for SPARK_GROUPS_RISING).
            if (frame > start + 5)
            {
                FIXED gravity;

                if (mode == SPARK_GROUPS_RISING)
                    gravity = -toFIXED(1) / 16;
                else
                    gravity = toFIXED(1) / 16;
                for (j = 0;
                     j != SparkGroupsShapes[args->variant][SPARK_GROUPS_SPARKS];
                     j++)
                {
                    PARTICLE *spark =
                        sparks
                        + i
                              * SparkGroupsShapes[args->variant]
                                                 [SPARK_GROUPS_SPARKS]
                        + j;
                    if (spark->variant > 0)
                    {
                        btParticleAdvanceWithGravity2D(spark, 60, gravity);
                        spark->variant--;
                        if (spark->y > toFIXED(SPARK_GROUPS_GROUND_Y))
                        {
                            spark->velocityY = -spark->velocityY / 2;
                        }
                        else if (spark->x >= 0 && spark->x < toFIXED(127)
                                 && spark->y >= 0)
                        {
                            Sint16 y    = FIXEDtoINT(spark->y);
                            Sint16 x    = FIXEDtoINT(spark->x);
                            Sint32 size = spark->variant / 5 + 1;

                            EFFECT_DRAW_MOTE(
                                draw[j & 1], canvas, graphics, x, y, size);
                        }
                    }
                }
            }

            EFFECT_FOR_EACH_TARGET(j, args)
            {
                if (frame == start + 6)
                {
                    EFFECT_STRIKE_TARGET(args, j, 10, KNOCKBACK_HURL);
                }
            }
        }

        btCameraShake(16, 16);
        EFFECT_END_TICK(state);
    }

    EFFECT_FINISH_CANVAS();
}
