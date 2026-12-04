// Helm Splitter.

#include "../battle_effect_internal.h"

#define HELM_SPLITTER_TICKS         70
#define HELM_SPLITTER_STRIKE_TICK   18 // the swirl strikes the target
// Where PinkStarSheet's stars begin in the sheet, in bytes, after the swirl.
#define HELM_SPLITTER_STAR_PICTURES 16000
// PinkStarSheet's six stars, each 16 pixels square.
#define HELM_SPLITTER_STAR_SIZE     16
#define HELM_SPLITTER_CLEARED_SLOTS                                            \
    PARTICLE_POOL_COUNT               // PARTICLES slots freed first
#define HELM_SPLITTER_SPARKS      16  // sparks scattered by the strike
#define HELM_SPLITTER_SPARK_SLOTS 128 // spark slots moved and drawn

// The user leaps at the first target and strikes through a fire swirl; the
// target reels and sparks scatter, bouncing off the ground.
//
// Abilities: Helm Splitter.
void btEffectRunHelmSplitter(BATTLE_EFFECT_PARM *args)
{
    BATTLE_EFFECT_STATE *state;
    void                *canvas;
    Uint8               *graphics;
    DRAW_RECTANGLE       draw[2];
    SCREEN_POINT         pos;

    PARTICLE            *sparks;
    PARTICLE            *spark;
    Sint32               tick;
    Sint32               i;

    state       = HEAP_SLOT_BLOCK(HEAP_SLOT_BATTLE_EFFECT);
    canvas      = HEAP_SLOT_BLOCK(HEAP_SLOT_BATTLE_CANVAS);
    graphics    = HEAP_SLOT_BLOCK(HEAP_SLOT_BATTLE_SHEET);
    state->args = args;
    EFFECT_START_NARROW_CANVAS(0);
    btResourceLoadAndDecompress(RESOURCE_YELLOW_GLOW_SHEET, graphics, 0, 0);
    btResourceLoadAndDecompress(RESOURCE_FIRE_SWIRL_SHEET, state->sheet, 1, 1);
    btResourceLoadAndDecompress(RESOURCE_PINK_STAR_SHEET,
                                state->sheet + HELM_SPLITTER_STAR_PICTURES,
                                1,
                                0);
    btEffectBuildCanvasBlitters(state->args->side, draw);
    EFFECT_START_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);

    for (i = 0; i != HELM_SPLITTER_CLEARED_SLOTS; i++)
        PARTICLES[i].variant = 0;
    sparks = PARTICLES;

    {
        ACTOR *actor       = btObjectGetStub(state->args->user)->actor;
        ACTOR *target      = btObjectGetStub(state->args->targets[0])->actor;
        FIXED  differenceX = target->x.fixed - actor->x.fixed;
        FIXED  startX      = actor->x.fixed;
        FIXED  deltaX      = differenceX * 80 / 100;
        FIXED  differenceZ = target->z.fixed - actor->z.fixed;
        FIXED  startZ      = actor->z.fixed;
        FIXED  deltaZ      = differenceZ * 80 / 100;
        FIXED  x           = startX + deltaX;
        FIXED  z           = startZ + deltaZ;
        // The run in 8.8 pixels, so that its squares fit.
        Sint32 shortX      = deltaX >> 8;
        Sint32 shortZ      = deltaZ >> 8;
        Sint32 distance;

        distance             = slSquartIWRAM(shortX * shortX + shortZ * shortZ);
        distance             = (distance << 8) / 20;
        actor->acceleration  = distance;
        actor->speedLimit    = distance;
        actor->snapToTarget  = 1;
        actor->velocityY     = toFIXED(7);
        actor->gravity       = toFIXED(87) / 100;
        actor->bounce        = 0;
        actor->steeringFlags = 1;
        fdActorStartIdleStub(actor);
        fdActorSetMoveTargetStub(actor, x, 0, z);
        fdActorSelectAnimationStub(actor, POSE_LEAP);
    }

    // Play the swirl and impact, then let the sparks bounce and fade.
    for (tick = 0; tick != HELM_SPLITTER_TICKS; tick++)
    {
        btProjectionUnit(state->args->user, &pos);
        REG_BG2X = (80 - pos.x) << 8;
        if (tick >= 8 && tick <= 23)
        {
            Sint32 picture = (tick - 8) / 2;

            if (picture > 6)
                picture = 6;
            if (state->args->side == EFFECT_SIDE_ENEMIES)
            {
                draw[0](canvas,
                        state->sheet + HelmSplitterPictures[picture],
                        HelmSplitterPictureBiasX[picture] + 30,
                        HelmSplitterPictureBiasY[picture] + pos.y - 60,
                        HelmSplitterPictureWidths[picture],
                        HelmSplitterPictureHeights[picture]);
            }
            else
            {
                draw[0](canvas,
                        state->sheet + HelmSplitterPictures[picture],
                        -HelmSplitterPictureBiasX[picture]
                            - HelmSplitterPictureWidths[picture] + 108,
                        HelmSplitterPictureBiasY[picture] + pos.y - 60,
                        HelmSplitterPictureWidths[picture],
                        HelmSplitterPictureHeights[picture]);
            }
        }
        // The strike.
        if (tick == HELM_SPLITTER_STRIKE_TICK)
        {
            EFFECT_SHOW_DAMAGE(SE_HEAVY_IMPACT);
            btEffectTintBattler(
                state->args->targets[0], SPRITE_COLOR_WHITE, POSE_DAMAGE, 0, 8);
            btMotionApplyKnockbackStub(state->args->targets[0],
                                       KNOCKBACK_BOUNCE);
            state->shakeFrame = 4;
            for (i = 0; i != HELM_SPLITTER_SPARKS; i++)
            {
                Sint32 force     = (slRandom() & 63) + 256;
                Sint32 angle     = slRandom() & TRIG_ANGLE_MASK;

                spark            = &sparks[i];
                spark->x         = toFIXED(64);
                spark->y         = toFIXED(80);
                spark->velocityX = (slSin(angle) * force) >> 7;
                spark->velocityY = -(slCos(angle) * force) >> 6;
                spark->variant   = (slRandom() & 15) + 16;
            }
        }
        for (i = 0; i != HELM_SPLITTER_SPARK_SLOTS; i++)
        {
            spark = &sparks[i];
            if (spark->variant > 0)
            {
                spark->variant--;
                btParticleAdvanceWithGravity2D(spark, 60, 0);
                if (spark->y > toFIXED(104))
                {
                    spark->velocityY = -spark->velocityY / 2;
                }
                else if ((spark->x >= 0 && spark->x <= toFIXED(127) - 1)
                         && spark->y >= 0)
                {
                    Sint32 starX = FIXEDtoINT(spark->x);
                    Sint32 starY = FIXEDtoINT(spark->y);

                    draw[0](canvas,
                            state->sheet + HELM_SPLITTER_STAR_PICTURES
                                + (tick + i) / 4 % 6
                                      * (HELM_SPLITTER_STAR_SIZE
                                         * HELM_SPLITTER_STAR_SIZE),
                            starX - HELM_SPLITTER_STAR_SIZE / 2,
                            starY - HELM_SPLITTER_STAR_SIZE / 2,
                            HELM_SPLITTER_STAR_SIZE,
                            HELM_SPLITTER_STAR_SIZE);
                }
            }
        }
        btCameraShake(8, 8);
        EFFECT_END_TICK(state);
    }

    EFFECT_FINISH_CANVAS();
}

#undef HELM_SPLITTER_TICKS
#undef HELM_SPLITTER_STRIKE_TICK
#undef HELM_SPLITTER_STAR_PICTURES
#undef HELM_SPLITTER_STAR_SIZE
#undef HELM_SPLITTER_CLEARED_SLOTS
#undef HELM_SPLITTER_SPARKS
#undef HELM_SPLITTER_SPARK_SLOTS
