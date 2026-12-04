// Mercury Lighthouse and its entrance, once Ply has been cast on the goddess:
// standing on the pool's heart
// (METATILE_BEHAVIOR_MERCURY_LIGHTHOUSE_POOL_HEART) gives the leader three
// lights, shown as a column of light over them. Each hop out onto the water
// (the floor's poolBehavior) spends one, and a light flies ahead to hold the
// leader up where they land. A hop into the water with no light left sinks the
// leader, who is put back at the heart. A stepping square
// (METATILE_BEHAVIOR_MERCURY_LIGHTHOUSE_POOL_STEP) takes the lights away, and
// Retreat removes the column.

#include "field/actor.h"
#include "field/field.h"
#include "field/field_effect.h"
#include "field/field_engine_functions.h"
#include "field/field_functions.h"
#include "field/field_state.h"
#include "field/map_grid.h"
#include "field/script.h"
#include "field/sprite.h"
#include "flags.h"
#include "game/game.h"
#include "game/system_call.h"
#include "scene/mercury_lighthouse.h"
#include "scene/mercury_lighthouse_column.h"
#include "scene/mercury_lighthouse_lights.h"
#include "sounds.h"
#include "sprite_ids.h"
#include "system.h"

// The lights the heart gives.
#define MERCURY_LIGHTHOUSE_MAX_LIGHTS 3

// A charging spark rises a pixel a tick for this many ticks, its scale
// following half a turn of sine.
#define SPARK_RISE_TICKS              32

// An actor script call for a charging spark: it rises with the leader, swelling
// and shrinking, and is released after SPARK_RISE_TICKS.
Bool scMercuryLighthouseRiseSpark(ACTOR *effect)
{
    ACTOR *anchor = (ACTOR *)effect->watchedActor;
    Sint16 step   = ++effect->timer;
    FIXED  scale;

    if (step >= SPARK_RISE_TICKS)
    {
        return FALSE;
    }

    scale            = slSin(step * (TRIG_TURN / 2 / SPARK_RISE_TICKS));
    effect->scaleX   = scale;
    effect->scaleY   = scale;
    effect->x.fixed  = anchor->x.fixed;
    effect->y.fixed += toFIXED(1);
    effect->z.fixed  = anchor->z.fixed;
    return TRUE;
}

// An actor script call for the light that flies ahead to a hop's landing
// metatile: it grows to three quarters of its size over 16 ticks.
Bool scMercuryLighthouseGrowLight(ACTOR *actor)
{
    Sint16 tick;

    tick = ++actor->timer;
    if (tick > 16)
    {
        return FALSE;
    }
    actor->scaleX = tick * 3 * (toFIXED(1) / 64);
    actor->scaleY = tick * 3 * (toFIXED(1) / 64);
    return TRUE;
}

// An actor script call for a light that goes out: it swells to half as large
// again over 16 ticks before its script releases it.
Bool scMercuryLighthouseSwellLightOut(ACTOR *actor)
{
    Sint16 tick;

    tick = ++actor->timer;
    if (tick > 16)
    {
        return FALSE;
    }
    actor->scaleX = tick * (toFIXED(1) / 32) + toFIXED(1);
    actor->scaleY = tick * (toFIXED(1) / 32) + toFIXED(1);
    return TRUE;
}

// An actor script call for the column of light: it glides after the leader, an
// eighth of the way each tick up to 2 pixels, and flickers white every two
// ticks.
Sint32 scMercuryLighthouseFollowLeader(ACTOR *actor)
{
    ACTOR *leader;
    FIXED  targetZ;
    FIXED  targetX;
    Sint32 deltaX;
    Sint32 deltaZ;
    Sint32 distance;
    Sint32 moveDistance;

    actor->speedLimit   = toFIXED(2);
    leader              = (ACTOR *)actor->watchedActor;
    actor->acceleration = toFIXED(1);
    targetX             = leader->x.fixed;
    targetZ             = leader->z.fixed;
    actor->targetX      = ACTOR_NO_TARGET;
    actor->targetY      = ACTOR_NO_TARGET;
    actor->targetZ      = ACTOR_NO_TARGET;

    // Measure in whole pixels first; use fixed-point precision near the leader.
    deltaX              = (targetX - actor->x.fixed) / toFIXED(1);
    deltaZ              = (targetZ - actor->z.fixed) / toFIXED(1);
    distance   = (Uint16)slSquartIWRAM(deltaX * deltaX + deltaZ * deltaZ);
    deltaX     = targetX - actor->x.fixed;
    deltaZ     = targetZ - actor->z.fixed;
    distance <<= 16;
    if (distance < toFIXED(64))
        distance =
            slSquartFX(slMulFX(deltaX, deltaX) + slMulFX(deltaZ, deltaZ));
    moveDistance = distance / 8;
    if (moveDistance > actor->speedLimit)
        moveDistance = actor->speedLimit;

    if (distance < toFIXED(1) / 4)
    {
        actor->x.fixed = targetX;
        actor->z.fixed = targetZ;
    }
    else
    {
        if (distance > moveDistance)
        {
            deltaX = slMulFX(slDivFX(distance, deltaX), moveDistance);
            deltaZ = slMulFX(slDivFX(distance, deltaZ), moveDistance);
        }
        actor->x.fixed += deltaX;
        actor->z.fixed += deltaZ;
    }

    {
        SPR           *sprite = actor->sprite;
        SPR_ANIMATION *entry  = sprite->entries[0];

        entry->colorMode      = ((TickCount >> 1) & 1) * SPRITE_COLOR_WHITE;
        sprite->dirty         = 1;
    }
    return 1;
}

// A pair of charging sparks rises around the leader, one in front and one
// behind, with SE_PSYNERGY_START.
static void scMercuryLighthouseSpawnSparkPair(void)
{
    ACTOR *leader;
    ACTOR *spark;
    SPR   *sprite;

    leader = FieldStateWork->actors[MainRoutineStateWork.leaderActorId];
    spark  = scFieldActorCreate(
        SPRITE_GOLDEN_RINGS, leader->x.fixed, leader->y.fixed, leader->z.fixed);
    if (spark != NULL)
    {
        spark->groundHeight = leader->groundHeight;
        sprite              = spark->sprite;
        fdActorStartScript(spark, MercuryLighthouseSparkScript);
        spark->motionFlags  = 0;
        spark->timer        = 0;
        spark->watchedActor = (ACTOR_OR_EFFECT *)leader;
        if (sprite != NULL)
        {
            fdSpriteStartAnimation(sprite, GOLDEN_RINGS_ANIMATION_FRONT_ARC);
            sprite->flags          = 0;
            sprite->image.priority = 1;
        }
    }
    spark = scFieldActorCreate(
        SPRITE_GOLDEN_RINGS, leader->x.fixed, leader->y.fixed, leader->z.fixed);
    if (spark != NULL)
    {
        spark->groundHeight = leader->groundHeight;
        sprite              = spark->sprite;
        fdActorStartScript(spark, MercuryLighthouseSparkScript);
        spark->motionFlags   = 0;
        spark->timer         = 0;
        spark->watchedActor  = (ACTOR_OR_EFFECT *)leader;
        spark->priorityFlags = ACTOR_PRIORITY_UNDERFOOT;
        if (sprite != NULL)
        {
            fdSpriteStartAnimation(sprite, GOLDEN_RINGS_ANIMATION_BACK_ARC);
            sprite->flags = 0;
        }
    }
    slSoundPlay(SE_PSYNERGY_START);
}

// METATILE_BEHAVIOR_MERCURY_LIGHTHOUSE_POOL_HEART, the pool's heart: the column
// of light appears over the leader if it is not there, and grows a stage with
// each pair of sparks, half a second apart, up to
// MERCURY_LIGHTHOUSE_MAX_LIGHTS. The column's metatile is where a sinking
// leader comes back to; FLAG_NO_ENCOUNTERS_IN_AREA is set while the leader has
// lights.
void scMercuryLighthouseChargeLights(void)
{
    MERCURY_LIGHTHOUSE_LIGHTS *state;
    ACTOR                     *leader;
    ACTOR                     *column;
    ACTOR                     *actor;
    Sint32                     step;

    state = *(MERCURY_LIGHTHOUSE_LIGHTS **)HEAP_SLOT_BLOCK(
        HEAP_SLOT_MERCURY_LIGHTHOUSE_LIGHTS);
    leader = FieldStateWork->actors[MainRoutineStateWork.leaderActorId];
    if (state->levels < 0 || state->levels > MERCURY_LIGHTHOUSE_MAX_LIGHTS - 1)
        return;
    fdScriptStart();
    column = state->column;
    if (column == NULL)
    {
        actor = scFieldActorCreate(SPRITE_GOLDEN_RINGS,
                                   leader->x.fixed,
                                   leader->y.fixed + toFIXED(24),
                                   leader->z.fixed);
        if (actor != NULL)
        {
            SPR *sprite         = actor->sprite;

            actor->groundHeight = leader->groundHeight;
            fdActorStartScript(actor, MercuryLighthouseColumnScript);
            actor->watchedActor  = (ACTOR_OR_EFFECT *)leader;
            actor->motionFlags   = ACTOR_FLOATS;
            actor->y.fixed      -= toFIXED(1) / 2;
            if (sprite != NULL)
            {
                sprite->flags          = 0;
                sprite->image.priority = 1;
            }
            // Hidden until the first pair of sparks.
            actor->spriteStorageKind = ACTOR_SPRITE_NONE;
            state->column            = actor;
            column                   = actor;
        }
        else
        {
            column = state->column;
        }
    }
    for (step = state->levels; step <= MERCURY_LIGHTHOUSE_MAX_LIGHTS - 1;
         step++)
    {
        scMercuryLighthouseSpawnSparkPair();
        slSynch(30);
        column->spriteStorageKind = ACTOR_SPRITE_ONE;
        fdActorSelectAnimation(column, GOLDEN_RINGS_ANIMATION_COLUMN(step + 1));
    }
    state->levels  = MERCURY_LIGHTHOUSE_MAX_LIGHTS;
    state->targetX = (column->x.fixed & FIELD_METATILE_MASK) + toFIXED(8);
    state->targetZ = (column->z.fixed & FIELD_METATILE_MASK) + toFIXED(8);
    gmFlagSet(FLAG_NO_ENCOUNTERS_IN_AREA);
    fdScriptEnd();
}

// METATILE_BEHAVIOR_MERCURY_LIGHTHOUSE_POOL_STEP: the leader loses their
// lights, and the column swells and fades away.
void scMercuryLighthouseLoseLights(void)
{
    MERCURY_LIGHTHOUSE_LIGHTS *state =
        *(MERCURY_LIGHTHOUSE_LIGHTS **)HEAP_SLOT_BLOCK(
            HEAP_SLOT_MERCURY_LIGHTHOUSE_LIGHTS);
    ACTOR *column;

    if (state->levels == 0)
    {
        return;
    }

    state->levels = 0;
    gmFlagClear(FLAG_NO_ENCOUNTERS_IN_AREA);

    column = state->column;
    if (column != NULL)
    {
        column->timer = 0;
        fdActorStartScript(column, MercuryLighthouseLightOutScript);
        fdActorSelectAnimation(column, GOLDEN_RINGS_ANIMATION_LIGHT_OUT);
        state->column = NULL;
    }
}

// Pushing against the pool's edge
// (METATILE_BEHAVIOR_MERCURY_LIGHTHOUSE_POOL_HEART,
// METATILE_BEHAVIOR_MERCURY_LIGHTHOUSE_POOL_WATER and
// METATILE_BEHAVIOR_MERCURY_LIGHTHOUSE_POOL_STEP): the leader hops two
// metatiles the way the pad points, unless the hop leads into the pool without
// a light or is blocked. A hop into the pool spends a light, which flies ahead
// to the landing metatile; the column shrinks a stage, or goes with the last
// light. Landing in the pool with no light under them, the leader sinks until a
// key is pressed after half a second, and is put back at the heart.
void scMercuryLighthouseHopAcrossPool(void)
{
    FIELD_STATE               *fieldState;
    MERCURY_LIGHTHOUSE_LIGHTS *state;
    ACTOR                     *actor;
    ACTOR                     *column;
    ACTOR                     *light;
    SPR                       *sprite;
    MAP_GRID_METATILE         *from;
    MAP_GRID_METATILE         *to;
    Uint8                      savedMotionFlags;
    Uint8                     *motionFlags;
    Sint32                     angle;
    Uint32                     keys;
    Sint32                     lightsLeft;
    Sint32                     tick;
    FIELD_COORDINATE           pos[3];

    state = *(MERCURY_LIGHTHOUSE_LIGHTS **)HEAP_SLOT_BLOCK(
        HEAP_SLOT_MERCURY_LIGHTHOUSE_LIGHTS);
    fieldState       = FieldStateWork;
    actor            = fieldState->actors[MainRoutineStateWork.leaderActorId];
    motionFlags      = &actor->motionFlags;
    savedMotionFlags = *motionFlags;
    keys             = PerData;
    angle            = MercuryLighthouseMoveAngles[DPAD_INDEX(keys)];
    if ((Sint16)MercuryLighthouseMoveAngles[DPAD_INDEX(keys)] == -1)
        return;
    pos[0].fixed = (actor->x.fixed & FIELD_METATILE_MASK) + toFIXED(8);
    pos[1].fixed = actor->groundHeight;
    pos[2].fixed = (actor->z.fixed & FIELD_METATILE_MASK) + toFIXED(8);
    from = &MAPGRID_METATILES[(pos[2].fixed / toFIXED(16) * MAPGRID_SIZE)
                              + pos[0].fixed / toFIXED(16)];
    slVectorAddPolarOffset(toFIXED(32), angle, &pos[0].fixed);
    to = &MAPGRID_METATILES[(pos[2].fixed / toFIXED(16) * MAPGRID_SIZE)
                            + pos[0].fixed / toFIXED(16)];
    if (from->behavior != state->poolBehavior
        && to->behavior == state->poolBehavior && state->levels == 0)
        return;

    fdScriptStart();
    if (scFieldActorCheckMovementCollision(actor, (FIELD_POS *)pos) != 0)
        return;
    light = state->poolLight;
    if (light != NULL)
    {
        light->timer = 0;
        fdActorStartScript(light, MercuryLighthouseLightOutScript);
        fdActorSelectAnimation(light, GOLDEN_RINGS_ANIMATION_LIGHT_OUT);
        state->poolLight = NULL;
    }
    if (to->behavior == state->poolBehavior && state->levels != 0)
    {
        column = state->column;
        light  = scFieldActorCreate(SPRITE_GOLDEN_RINGS,
                                   column->x.fixed,
                                   column->y.fixed,
                                   column->z.fixed);
        if (light != NULL)
        {
            sprite              = light->sprite;
            light->groundHeight = column->groundHeight;
            fdActorStartScript(light, MercuryLighthouseGrowLightScript);
            light->motionFlags   = 0;
            light->timer         = 0;
            light->priorityFlags = ACTOR_PRIORITY_UNDERFOOT;
            light->speedLimit    = toFIXED(4);
            light->acceleration  = toFIXED(2);
            scFieldActorSetMoveTargetFX(
                light, pos[0].fixed, pos[1].fixed, pos[2].fixed);
            if (sprite != NULL)
            {
                fdSpriteStartAnimation(sprite,
                                       GOLDEN_RINGS_ANIMATION_POOL_LIGHT);
                sprite->flags = 0;
            }
            state->poolLight = light;
        }
        lightsLeft    = state->levels - 1;
        state->levels = lightsLeft;
        if (lightsLeft == 0)
        {
            fdActorRelease(state->column);
            state->column = NULL;
            gmFlagClear(FLAG_NO_ENCOUNTERS_IN_AREA);
        }
        else if (state->column != NULL)
        {
            fdActorSelectAnimation(state->column,
                                   GOLDEN_RINGS_ANIMATION_COLUMN(lightsLeft));
        }
    }
    fdActorSelectAnimation(actor, ANIM_LEADER_SPRING);
    slSynch(3);
    slSoundPlay(SE_JUMP);
    fdActorSelectAnimation(actor, ANIM_LEADER_LEAP);
    actor->speedLimit    = toFIXED(3);
    actor->acceleration  = toFIXED(2);
    actor->velocityY     = toFIXED(4);
    *motionFlags        &= ACTOR_JUMP_KEEPS_MOTION;
    fdActorSetSpriteFlags(actor, 0);
    fdActorMoveToAndWaitById(
        ACTOR_PARTY_LEADER, pos[0].part[0].integer, pos[2].part[0].integer);
    fdActorSelectAnimation(actor, ANIM_LEADER_SPRING);
    slSynch(2);
    if (to->behavior != state->poolBehavior)
        fdActorSetSpriteFlags(actor, SPRITE_FLAG_SHADOW);
    else
        slSoundPlay(SE_SPLASH_SMALL);
    slSynch(1);
    *motionFlags = savedMotionFlags;
    if (to->behavior == state->poolBehavior && state->poolLight == NULL)
    {
        fdActorSelectAnimation(actor, ANIM_LEADER_BATHE);
        slSoundPlay(SE_WATER_MOVE);
        for (tick = 0;; tick++)
        {
            if ((tick & 15) == 0)
                scMercuryLighthouseSpawnRipple(actor);
            if (tick > 31 && PerPush != 0)
                break;
            slSynch(1);
        }
        slSoundPlay(SE_STOP_ACTION_SE);
        slSynch(1);
        actor->x.fixed = state->targetX;
        actor->z.fixed = state->targetZ;
        fdActorSetSpriteFlags(actor, SPRITE_FLAG_SHADOW);
    }
    state->rippleTimer = 0;
    fdScriptEnd();
    fieldState->walkingDistance +=
        slMulFX(fieldState->walkingDistanceScale, toFIXED(32));
}

// METATILE_BEHAVIOR_MERCURY_LIGHTHOUSE_POOL_WATER: while the leader stands
// there, a blue ripple spreads from them every 10 to 39 ticks.
void scMercuryLighthouseRippleAroundLeader(void)
{
    MERCURY_LIGHTHOUSE_LIGHTS *state;
    ACTOR                     *leader;

    state = *(MERCURY_LIGHTHOUSE_LIGHTS **)HEAP_SLOT_BLOCK(
        HEAP_SLOT_MERCURY_LIGHTHOUSE_LIGHTS);
    leader = FieldStateWork->actors[MainRoutineStateWork.leaderActorId];
    if (state->rippleTimer != 0)
    {
        state->rippleTimer--;
    }
    else
    {
        scMercuryLighthouseSpawnRipple(leader);
        state->rippleTimer = (slRandomBelow(30)) + 10;
    }
}

// Retreat (PSYNERGY_ANYWHERE(ABILITY_RETREAT, PSYNERGY_PHASE_BEFORE_CAST)):
// remove the column of light.
void scMercuryLighthouseRemoveColumnOnRetreat(void)
{
    MERCURY_LIGHTHOUSE_LIGHTS **slot =
        slHeapSlotAllocateEWRAM(HEAP_SLOT_MERCURY_LIGHTHOUSE_LIGHTS,
                                sizeof(MERCURY_LIGHTHOUSE_LIGHTS *));
    MERCURY_LIGHTHOUSE_LIGHTS *state;
    ACTOR                     *column;

    if (slot == NULL)
        return;
    state  = *slot;
    column = state->column;
    if (column == NULL)
        return;
    fdActorRelease(column);
    state->column = NULL;
}
