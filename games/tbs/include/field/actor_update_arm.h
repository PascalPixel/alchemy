#ifndef ALCHEMY_ACTOR_UPDATE_ARM_H
#define ALCHEMY_ACTOR_UPDATE_ARM_H

// The unused ARM copy of the actors' update (actor_update_arm.c), and
// ACTOR_ARM_VIEW, ACTOR as GCC 2.95.2 reads it.

#include "fixed_math.h"
#include "static_assert.h"
#include "types.h"
#include "field/actor.h"

struct SPR;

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
// ACTOR, field for field, as fdActorUpdateAll (actor_update_arm.c) reads it.
// actor_update_arm.c is ARM code built with GCC 2.95.2, which cannot read
// ACTOR's anonymous unions, so it keeps this copy of the layout with the script
// as words and the bounce as a union.
typedef struct ACTOR_ARM_VIEW
{
    const ACTOR_SCRIPT_WORDS *script;       // Null when its slot is released.
    Sint16                    scriptCursor; // In words.
    Uint16                    facing;       // 1/65536 turns.
    FIXED                     x;            // 16.16 fixed-point pixels.
    FIXED                     y;            // 16.16 fixed-point pixels.
    FIXED                     z;            // 16.16 fixed-point pixels.
    FIXED                     groundHeight; // 16.16 fixed-point pixels.
    // Actor's scales and radius; not named here.
    Sint32                    scaleX;
    Sint32                    scaleY;
    Uint16                    radius;
    Uint8                     layer;         // The map layer whose ground
                                             // height it follows.
    Uint8                     priorityFlags; // Actor's; not named here.
    FIXED                     velocityX;     // 16.16 fixed-point pixels per
                                             // tick.
    FIXED                     velocityY;     // 16.16 fixed-point pixels per
                                             // tick.
    FIXED                     velocityZ;     // 16.16 fixed-point pixels per
                                             // tick.
    FIXED                     speedLimit;    // 16.16 fixed-point pixels per
                                             // tick.
    FIXED                     acceleration;  // Added toward the target each
                                             // tick, or taken off the speed
                                             // when there is none, in 16.16
                                             // fixed-point pixels per tick.
    FIXED                     targetX;       // 16.16 fixed-point pixels;
                                             // ACTOR_NO_TARGET when unset.
    FIXED                     targetY;       // 16.16 fixed-point pixels;
                                             // ACTOR_NO_TARGET when unset.
    FIXED                     targetZ;       // 16.16 fixed-point pixels;
                                             // ACTOR_NO_TARGET when unset.

    union
    {
        FIXED  bounce; // The share of the falling speed kept on landing, 16.16
                       // fixed point.
        Sint32 phase;  // A floating actor's step along ActorScriptCycleTable,
                       // low six bits.
    } vertical;

    FIXED                  gravity; // Taken off velocityY each tick above the
                                    // ground, 16.16 fixed-point pixels per
                                    // tick; also scales a floating actor's bob.
    // Actor's sceneWord, sprite and sprite kind; not named here.
    Sint32                 sceneWord;
    struct SPR            *sprite;
    Uint8                  spriteStorageKind;
    Uint8                  motionFlags;       // ACTOR_MOTION_FLAG bits; zero is
                                              // free flight in 3D.
    Uint8                  arrivalAxis;       // The ARRIVAL_AXIS_* that decides
                                              // arrival.
    Uint8                  conditionResult;   // The actor script's last flag
                                              // test; not named here.
    Uint8                  snapToTarget;      // Nonzero lands it exactly on its
                                              // target.
    Uint8                  collisionFlags;    // Bit 7: a solid actor refuses
                                              // its move.
    Uint8                  steeringFlags;     // ACTOR_STEERING_FLAG bits.
    Uint8                  paused;            // Nonzero skips its script and
                                              // motion, not its update
                                              // function.
    Uint8                  retainSpriteCache; // Actor's flag that keeps its
                                              // sprite's VRAM, and the actor
                                              // script's SC_LOOP count; not
                                              // named here.
    Uint8                  repeatCount;
    Sint16                 wait;              // Ticks left before its script
                                              // runs again.
    Uint8                  refused;           // Ticks in a row a solid actor
                                              // refused its move.
    Uint8                  frozen;            // Nonzero skips steering,
                                              // terrain, gravity and floating.
    // Actor's two bytes scene code uses, the actor script's parameter, the
    // footprint side and the watched actor; not named here.
    Uint8                  sceneCount;
    Uint8                  sceneByte;
    Sint16                 timer;
    Sint16                 userValue;
    struct ACTOR_ARM_VIEW *watchedActor;
    void (*update)(struct ACTOR *actor); // Called each tick before its script.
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
