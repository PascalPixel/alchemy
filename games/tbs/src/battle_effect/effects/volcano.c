// Volcano.

#include "../battle_effect_internal.h"

#define VOLCANO_TICKS             96
// The strongest variant's pillars.
#define VOLCANO_MOST_PILLARS      4
// The ticks the pillars burn, and the strongest variant's camera turns.
#define VOLCANO_PILLAR_TICKS      64
// The camera's turn each of those ticks: three sixteenths of a turn in all.
#define VOLCANO_CAMERA_SPIN       (TRIG_TURN * 3 / 16 / VOLCANO_PILLAR_TICKS)
// Sparks thrown as a pillar starts.
#define VOLCANO_ERUPTION          200
// Sparks thrown each tick after.
#define VOLCANO_TRICKLE           4
// Sparks in PARTICLES.
#define VOLCANO_SPARK_POOL        PARTICLE_POOL_COUNT
// The flame on odd ticks, then on even ticks, after the 34x104 column.
#define VOLCANO_FLAME_PICTURE_ODD PICTURE_BYTES(FIRE_PILLAR)
#define VOLCANO_FLAME_PICTURE_EVEN                                             \
    (VOLCANO_FLAME_PICTURE_ODD + PICTURE_BYTES(FIRE_PILLAR_FLAME))
// How much faster a spark falls each tick: a sixteenth of a pixel a tick.
#define VOLCANO_SPARK_GRAVITY    (Q_8_8(1) / 16)
// The mote size a spark is drawn at: a size smaller every 8 ticks of its life,
// and the smallest for its last 32, which is all of a trickled spark's.
#define VOLCANO_SPARK_SIZE(life) (((life) - 17) / 8)

// One, two or four columns of fire rise among the targets, each erupting in a
// fountain of sparks and knocking the targets back.
//
// Abilities: Volcano, Eruption, Pyroclasm, Lava Shower, Molten Bath, Magma
// Storm.
void btEffectRunVolcano(BATTLE_EFFECT_PARM *args)
{
    BATTLE_EFFECT_STATE *state;
    void                *canvas;
    Sint32               frame;
    Sint32               pillar;
    Uint8               *sheet;
    SCREEN_POINT         screen;
    BLITTER_PAIR         draw;
    ACTOR               *actor;
    Sint32               i;

    state       = HEAP_SLOT_BLOCK(HEAP_SLOT_BATTLE_EFFECT);
    canvas      = HEAP_SLOT_BLOCK(HEAP_SLOT_BATTLE_CANVAS);
    sheet       = HEAP_SLOT_BLOCK(HEAP_SLOT_BATTLE_SHEET);
    state->args = args;
    btEffectStartCanvasLayer(BGCNT_PRIORITY(1));
    REG_BLDALPHA = EFFECT_BLEND_ADD;
    btResourceLoadAndDecompress(
        RESOURCE_FIRE_PILLAR_SHEET_A, state->sheet, 1, 1);
    btResourceLoadAndDecompress(RESOURCE_YELLOW_GLOW_SHEET, sheet, 0, 0);
    if (state->args->variant == EFFECT_VARIANT_BASIC)
        slWordsCopy(BG_PLTT,
                    slResourceGetTableEntry(RESOURCE_VOLCANO_RED_PALETTE),
                    SHEET_PALETTE_BYTES);
    else if (state->args->variant == EFFECT_VARIANT_STRONGEST)
        slWordsCopy(BG_PLTT,
                    slResourceGetTableEntry(RESOURCE_VOLCANO_ORANGE_PALETTE),
                    SHEET_PALETTE_BYTES);
    EFFECT_LOAD_BLITTER(
        HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, COMPOSITE_LIGHTEN);
    draw[0] = EFFECT_BLITTER(HEAP_SLOT_RAM_CODE);
    EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                        EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_X,
                        COMPOSITE_LIGHTEN);
    draw[1] = EFFECT_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED);

    for (i = 0; i != VOLCANO_SPARK_POOL; i++)
        PARTICLES[i].variant = 0;

    actor = btObjectGetStub(state->args->targets[0])->actor;
    // Each pillar stands 72 to 87 pixels out on the first target's side of the
    // field, at its own depth.
    for (i = 0; i != VOLCANO_MOST_PILLARS; i++)
    {
        PARTICLE *foot = &state->particles[i];
        Sint32    x;

        x       = INTtoFIXED((slRandom() & 15) + 72);
        foot->y = 0;
        foot->x = x;
        foot->z = toFIXED(VolcanoDepths[state->args->variant][i]);
        if (actor->x.fixed < 0)
            foot->x = -x;
    }

    EFFECT_START_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);

    for (frame = 0; frame != VOLCANO_TICKS; frame++)
    {
        BATTLE_CAMERA *camera = BattleCameraWork;

        if (state->args->variant == EFFECT_VARIANT_STRONGEST
            && frame < VOLCANO_PILLAR_TICKS)
        {
            if (state->args->side == EFFECT_SIDE_ENEMIES)
                camera->yaw += VOLCANO_CAMERA_SPIN;
            else
                camera->yaw -= VOLCANO_CAMERA_SPIN;
        }
        if (frame == 16)
            EFFECT_SHOW_DAMAGE(SE_HEAVY_IMPACT);
        EFFECT_VIEW_FROM_CAMERA(camera);

        if (frame < VOLCANO_PILLAR_TICKS)
        {
            for (pillar = 0; pillar != VolcanoCounts[state->args->variant];
                 pillar++)
            {
                btProjectionPoint(&state->particles[pillar], &screen);
                screen.x /= 2;
                screen.y -= 8;
                if (frame == VolcanoStartTicks[pillar])
                    slSoundPlayStub(SE_CRASH);
                // The column scrolls up over its flickering flame.
                if (frame >= VolcanoStartTicks[pillar] + 4)
                {
                    Sint32 scroll =
                        (frame * 16 + pillar * 25) % FIRE_PILLAR_HEIGHT;

                    draw[pillar & 1](canvas,
                                     state->sheet,
                                     screen.x - FIRE_PILLAR_WIDTH / 2,
                                     screen.y - scroll - FIRE_PILLAR_HEIGHT,
                                     FIRE_PILLAR_WIDTH,
                                     FIRE_PILLAR_HEIGHT);
                    draw[pillar & 1](canvas,
                                     state->sheet,
                                     screen.x - FIRE_PILLAR_WIDTH / 2,
                                     screen.y - scroll,
                                     FIRE_PILLAR_WIDTH,
                                     scroll);
                    if (frame & 1)
                    {
                        draw[0](canvas,
                                state->sheet + VOLCANO_FLAME_PICTURE_ODD,
                                screen.x - FIRE_PILLAR_FLAME_WIDTH,
                                screen.y - 24,
                                FIRE_PILLAR_FLAME_WIDTH,
                                FIRE_PILLAR_FLAME_HEIGHT);
                        draw[1](canvas,
                                state->sheet + VOLCANO_FLAME_PICTURE_ODD,
                                screen.x,
                                screen.y - 24,
                                FIRE_PILLAR_FLAME_WIDTH,
                                FIRE_PILLAR_FLAME_HEIGHT);
                    }
                    else
                    {
                        draw[0](canvas,
                                state->sheet + VOLCANO_FLAME_PICTURE_EVEN,
                                screen.x - FIRE_PILLAR_FLAME_WIDTH,
                                screen.y - 24,
                                FIRE_PILLAR_FLAME_WIDTH,
                                FIRE_PILLAR_FLAME_HEIGHT);
                        draw[1](canvas,
                                state->sheet + VOLCANO_FLAME_PICTURE_EVEN,
                                screen.x,
                                screen.y - 24,
                                FIRE_PILLAR_FLAME_WIDTH,
                                FIRE_PILLAR_FLAME_HEIGHT);
                    }
                }
                // Sparks: a fountain at the start, then a few a tick.
                if (frame == VolcanoStartTicks[pillar]
                    || frame >= VolcanoStartTicks[pillar] + 16)
                {
                    Sint32 spawned = 0;

                    for (i = 0; i != VOLCANO_SPARK_POOL; i++)
                    {
                        PARTICLE *spark = &PARTICLES[i];

                        if (spark->variant == 0)
                        {
                            Sint32 speed;
                            Sint32 angle;

                            speed = (slRandom() & 0x3ff) + 32;
                            angle = (slRandom() & 0x7fff) - DEGtoANG(90);
                            SET_POSITION(
                                spark,
                                screen.x << 8,
                                (screen.y << 8) + (16 << 8),
                                FIXEDtoINT_TWICE(slSin(angle) * speed));
                            spark->velocityY =
                                FIXEDtoINT_TWICE(-(slCos(angle) * speed * 2));
                            spawned++;
                            if (frame == VolcanoStartTicks[pillar])
                            {
                                spark->variant = (slRandom() & 7) + 48;
                                if (spawned == VOLCANO_ERUPTION)
                                    break;
                            }
                            else
                            {
                                spark->variant = (slRandom() & 7) + 24;
                                if (spawned == VOLCANO_TRICKLE)
                                    break;
                            }
                        }
                    }
                }
                if (frame == VolcanoStartTicks[pillar])
                {
                    state->shakeFrame = 2;
                    EFFECT_FOR_EACH_TARGET(i, state->args)
                    {
                        btEffectTintBattler(state->args->targets[i],
                                            SPRITE_COLOR_RED_TINT,
                                            POSE_DAMAGE,
                                            i,
                                            8);
                        btMotionApplyKnockbackStub(state->args->targets[i],
                                                   KNOCKBACK_HOP);
                    }
                }
            }
        }

        // The sparks, in 24.8 fixed point (z holds the speed across).
        for (i = 0; i != VOLCANO_SPARK_POOL; i++)
        {
            PARTICLE *spark = &PARTICLES[i];
            Sint32    life  = spark->variant;

            if (life > 0)
            {
                FIXED  x;
                Sint32 y;
                Sint32 drawY;

                spark->variant = life - 1;
                x = spark->x += spark->z;
                y = spark->y     += spark->velocityY;
                spark->z          = spark->z * 60 / DAMPING_SCALE;
                spark->velocityY  = spark->velocityY * 60 / DAMPING_SCALE
                                 - VOLCANO_SPARK_GRAVITY;
                drawY = y / 256;
                // A spark bounces at half its speed off the foot of the battle
                // view.
                if (drawY > BATTLE_VIEW_HEIGHT)
                {
                    spark->velocityY = -spark->velocityY / 2;
                }
                else if (x >= 0 && x >> 8 <= 126 && y >= 0)
                {
                    Sint32 drawX = x >> 8;
                    Sint32 size  = VOLCANO_SPARK_SIZE(life);

                    if (size <= 0)
                        size = 1;
                    EFFECT_DRAW_MOTE(
                        draw[i & 1], canvas, sheet, drawX, drawY, size);
                }
            }
        }
        btCameraShake(16, 16);
        EFFECT_END_TICK(state);
    }

    EFFECT_RELEASE_BLITTERS();
    slCloseEvent(btEffectTransferCanvas);
    btEffectEndCanvasLayer();
}

#undef VOLCANO_TICKS
#undef VOLCANO_MOST_PILLARS
#undef VOLCANO_PILLAR_TICKS
#undef VOLCANO_CAMERA_SPIN
#undef VOLCANO_SPARK_GRAVITY
#undef VOLCANO_SPARK_SIZE
#undef VOLCANO_ERUPTION
#undef VOLCANO_TRICKLE
#undef VOLCANO_SPARK_POOL
#undef VOLCANO_FLAME_PICTURE_ODD
#undef VOLCANO_FLAME_PICTURE_EVEN
