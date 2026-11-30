#ifndef ALCHEMY_BATTLE_ACTOR_H
#define ALCHEMY_BATTLE_ACTOR_H

// The motion object: a battle unit's actor as the battle moves it, and the sprites it draws.

#include "fixed_math.h"
#include "types.h"
#include "static_assert.h"
#include "battle/battle_action.h"
#include "edition.h"

union FIELD_OBJECT;
struct ACTOR;

// An effect object that moves and draws one sprite: its position, scale, velocity and target, and
// its per-tick update. It is one of the object slots the field engine's FIELD_ACTOR also describes.
typedef struct MOTION_OBJECT
{
    // The object script it runs; null when it is free.
    const Sint32 *script;
    // The script cursor, in words.
    Sint16        scriptCursor;
    // 1/65536 turns.
    Uint16        angle;
    // 16.16 fixed-point pixels.
    FIXED         x;
    // 16.16 fixed-point pixels.
    FIXED         y;
    // 16.16 fixed-point pixels.
    FIXED         z;
    // 16.16 fixed-point pixels.
    FIXED         groundHeight;
    // 16.16 fixed point, toFIXED(1) full size.
    FIXED         scaleX;
    // 16.16 fixed point, toFIXED(1) full size.
    FIXED         scaleY;
    // No code names it through this view.
    Uint16        height;
    // The map layer its ground height is read from.
    Uint8         layer;
    // ACTOR_PRIORITY_FLAG bits.
    Uint8         priorityFlags;
    // 16.16 fixed-point pixels per tick.
    FIXED         velocityX;
    // 16.16 fixed-point pixels per tick.
    FIXED         velocityY;
    // 16.16 fixed-point pixels per tick.
    FIXED         velocityZ;
    // 16.16 fixed-point pixels per tick.
    FIXED         speedLimit;
    // Horizontal speed gained each tick towards the target, or lost braking without one, in 16.16
    // fixed-point pixels per tick.
    FIXED         acceleration;
    // 16.16 fixed-point pixels; 0x80000000 for no target.
    FIXED         targetX;
    // 16.16 fixed-point pixels.
    FIXED         targetY;
    // 16.16 fixed-point pixels.
    FIXED         targetZ;
    // With motionFlags bit 1, the 16.16 share of velocityY kept on a bounce.
    FIXED         verticalMotionPhase;
    // Gravity: taken from velocityY each tick above the ground with motionFlags bit 1, in 16.16
    // fixed-point pixels per tick.
    FIXED         verticalMotionStrength;
    // ACTOR's; no battle code names it.
    Sint32        sceneWord;
    // One sprite, or a table of them (recordStorageKind).
    void         *records;
    // bits: 3..0 how records holds the sprites
    Uint8         recordStorageKind;
    // bits: 1 falls under gravity and bounces | 0 follows the terrain
    Uint8         motionFlags;
    // The ARRIVAL_AXIS_* watched for arrival at the target, as ACTOR's.
    Uint8         arrivalAxis;
    // The object script's last flag test.
    Uint8         conditionResult;
    // Nonzero: lands exactly on the target.
    Uint8         snapToTarget;
    // ACTOR_COLLISION_FLAG bits.
    Uint8         collisionFlags;
    // Bit 0 turns the object to face where it moves.
    Uint8         autoFaceMotion;
    // Nonzero: the motion update leaves it where it is.
    Uint8         paused;
    // Keeps its sprite's VRAM cache entry.
    Uint8         retainSpriteCache;
    // The object script's loop count.
    Uint8         repeatCount;
    // The object script's wait, in ticks.
    Sint16        wait;
    // ACTOR's hook; no battle code names it.
    void         *callback;
    // ACTOR's timer and userValue; no battle code names it.
    Sint32        timer;
    struct ACTOR *watchedActor;
    void          (*update)(union FIELD_OBJECT *object);
} MOTION_OBJECT;

// The gravity a battle unit falls under, about 0.67 pixels a tick per tick in 16.16, as
// verticalMotionStrength: btMotionReturnToSpot sets it whenever a unit goes back to its spot, and
// effects that change a unit's gravity for a leap or a lift give it this one back.
#define BATTLE_UNIT_GRAVITY (toFIXED(67) / 100)
STATIC_ASSERT(sizeof(MOTION_OBJECT) == 112);
STATIC_ASSERT(offsetof(MOTION_OBJECT, scaleX) == 24);
STATIC_ASSERT(offsetof(MOTION_OBJECT, x) == 8);
STATIC_ASSERT(offsetof(MOTION_OBJECT, velocityX) == 36);
STATIC_ASSERT(offsetof(MOTION_OBJECT, targetX) == 56);
STATIC_ASSERT(offsetof(MOTION_OBJECT, motionFlags) == 85);
STATIC_ASSERT(offsetof(MOTION_OBJECT, records) == 80);
STATIC_ASSERT(offsetof(MOTION_OBJECT, recordStorageKind) == 84);
STATIC_ASSERT(offsetof(MOTION_OBJECT, update) == 108);
#endif
