#ifndef ALCHEMY_ACTOR_UPDATE_ARM_H
#define ALCHEMY_ACTOR_UPDATE_ARM_H

// The unused ARM copy of the actors' update (actor_update_arm.c), and ACTOR_ARM_VIEW, ACTOR as GCC
// 2.95.2 reads it.

#include "fixed_math.h"
#include "static_assert.h"
#include "types.h"
#include "field/actor.h"

// UB: scripts have variable lengths, so a one-word member cannot describe them.
#if FIX_POINTER_OUTSIDE_OBJECT
typedef Sint32 ACTOR_SCRIPT_WORDS;
#else
// The words of an actor's script, as its script pointer reads them.
typedef struct ACTOR_SCRIPT_WORDS
{
    Sint32 word[1];
} ACTOR_SCRIPT_WORDS;
#endif
// ACTOR, field for field, as fdActorUpdateAll (actor_update_arm.c) reads it. actor_update_arm.c is
// ARM code built with GCC 2.95.2, which cannot read ACTOR's anonymous unions, so it keeps this copy
// of the layout with the script as words and the bounce as a union.
typedef struct ACTOR_ARM_VIEW
{
    // Null when its slot is released.
    const ACTOR_SCRIPT_WORDS *script;
    // In words.
    Sint16                    scriptCursor;
    // 1/65536 turns.
    Uint16                    facing;
    // 16.16 fixed-point pixels.
    FIXED                     x;
    // 16.16 fixed-point pixels.
    FIXED                     y;
    // 16.16 fixed-point pixels.
    FIXED                     z;
    // 16.16 fixed-point pixels.
    FIXED                     groundHeight;
    // Actor's scales and radius; not named here.
    Sint32                    scaleX;
    Sint32                    scaleY;
    Uint16                    radius;
    // The map layer whose ground height it follows.
    Uint8                     layer;
    // Actor's; not named here.
    Uint8                     priorityFlags;
    // 16.16 fixed-point pixels per tick.
    FIXED                     velocityX;
    // 16.16 fixed-point pixels per tick.
    FIXED                     velocityY;
    // 16.16 fixed-point pixels per tick.
    FIXED                     velocityZ;
    // 16.16 fixed-point pixels per tick.
    FIXED                     speedLimit;
    // Added toward the target each tick, or taken off the speed when there is none, in 16.16
    // fixed-point pixels per tick.
    FIXED                     acceleration;
    // 16.16 fixed-point pixels; ACTOR_NO_TARGET when unset.
    FIXED                     targetX;
    // 16.16 fixed-point pixels; ACTOR_NO_TARGET when unset.
    FIXED                     targetY;
    // 16.16 fixed-point pixels; ACTOR_NO_TARGET when unset.
    FIXED                     targetZ;

    union
    {
        // The share of the falling speed kept on landing, 16.16 fixed point.
        FIXED  bounce;
        // A floating actor's step along ActorScriptCycleTable, low six bits.
        Sint32 phase;
    } vertical;

    // Taken off velocityY each tick above the ground, 16.16 fixed-point pixels per tick; also
    // scales a floating actor's bob.
    FIXED                  gravity;
    // Actor's sceneWord, sprite and sprite kind; not named here.
    Sint32                 sceneWord;
    void                  *sprite;
    Uint8                  spriteStorageKind;
    // ACTOR_MOTION_FLAG bits; zero is free flight in 3D.
    Uint8                  motionFlags;
    // The ARRIVAL_AXIS_* that decides arrival.
    Uint8                  arrivalAxis;
    // The actor script's last flag test; not named here.
    Uint8                  conditionResult;
    // Nonzero lands it exactly on its target.
    Uint8                  snapToTarget;
    // Bit 7: a solid actor refuses its move.
    Uint8                  collisionFlags;
    // ACTOR_STEERING_FLAG bits.
    Uint8                  steeringFlags;
    // Nonzero skips its script and motion, not its update function.
    Uint8                  paused;
    // Actor's flag that keeps its sprite's VRAM, and the actor script's SC_LOOP count; not named
    // here.
    Uint8                  retainSpriteCache;
    Uint8                  repeatCount;
    // Ticks left before its script runs again.
    Sint16                 wait;
    // Ticks in a row a solid actor refused its move.
    Uint8                  refused;
    // Nonzero skips steering, terrain, gravity and floating.
    Uint8                  frozen;
    // Actor's two bytes scene code uses, the actor script's parameter, the footprint side and the
    // watched actor; not named here.
    Uint8                  sceneCount;
    Uint8                  sceneByte;
    Sint16                 scriptParameter;
    Sint16                 footprintSide;
    struct ACTOR_ARM_VIEW *watchedActor;
    // Called each tick before its script.
    void                   (*update)(struct ACTOR *actor);
} ACTOR_ARM_VIEW;

STATIC_ASSERT(sizeof(ACTOR_ARM_VIEW) == 112);
STATIC_ASSERT(offsetof(ACTOR_ARM_VIEW, script) == 0);
STATIC_ASSERT(offsetof(ACTOR_ARM_VIEW, scriptCursor) == 4);
STATIC_ASSERT(offsetof(ACTOR_ARM_VIEW, facing) == 6);
STATIC_ASSERT(offsetof(ACTOR_ARM_VIEW, vertical) == 68);
STATIC_ASSERT(offsetof(ACTOR_ARM_VIEW, arrivalAxis) == 86);
STATIC_ASSERT(offsetof(ACTOR_ARM_VIEW, wait) == 94);
STATIC_ASSERT(offsetof(ACTOR_ARM_VIEW, frozen) == 97);
STATIC_ASSERT(offsetof(ACTOR_ARM_VIEW, update) == 108);

void fdActorUpdateAll(void);

#endif
