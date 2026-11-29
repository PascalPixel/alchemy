#ifndef ALCHEMY_SCENE_ORBIT_H
#define ALCHEMY_SCENE_ORBIT_H

// Orbiting actors and the sparks that circle and rise when learning a Psynergy
// (shared/orbiter_spiral.c, shared/orbit_spark_spawn.c, shared/orbit_update.c).

#include "fixed_math.h"
#include "types.h"

struct ACTOR;

// An actor spiralling round its anchor (scOrbiterSpiral): the circle it keeps in the actor's
// scene-owned words, and the ticks it has left.
typedef struct ORBITER
{
    const Sint32 *script;
    Sint16        scriptCursor;
    Uint16        facing;
    // Position (x, y, z), in 16.16 fixed-point pixels.
    FIXED         x;
    FIXED         y;
    FIXED         z;
    FIXED         groundHeight;
    FIXED         scaleX;
    FIXED         scaleY;
    Uint16        radius;
    Uint8         layer;
    Uint8         priorityFlags;
    FIXED         velocityX;
    FIXED         velocityY;
    FIXED         velocityZ;
    FIXED         speedLimit;
    FIXED         acceleration;
    FIXED         targetX;
    FIXED         targetY;
    FIXED         targetZ;
    FIXED         bounce;
    FIXED         gravity;
    // 16.16 fixed-point pixels, in sceneWord.
    FIXED         orbitRadius;
    void         *sprite;
    Uint8         spriteStorageKind;
    Uint8         motionFlags;
    Uint8         arrivalAxis;
    Uint8         conditionResult;
    Uint8         snapToTarget;
    Uint8         collisionFlags;
    Uint8         steeringFlags;
    Uint8         paused;
    Uint8         retainSpriteCache;
    Uint8         repeatCount;
    Sint16        wait;
    Uint8         refused;
    Uint8         frozen;
    // Ticks left of the spiral.
    Uint8         countdown;
    Uint8         sceneByte;
    // Its place on the circle, 1/65536 turns.
    Sint16        angle;
    // Twice its turn a tick, 1/65536 turns.
    Uint16        speed;
    // The actor it circles, in watchedActor.
    struct ACTOR *anchor;
} ORBITER;

// An actor circling a centre on a growing circle (scOrbitUpdate), its centre, radius and turn kept
// in the actor's scene-owned words.
typedef struct ORBIT
{
    const Sint32 *script;
    Sint16        scriptCursor;
    Uint16        facing;
    // Position (x, y, z), in 16.16 fixed-point pixels.
    FIXED         x;
    FIXED         y;
    FIXED         z;
    FIXED         groundHeight;
    FIXED         scaleX;
    FIXED         scaleY;
    Uint16        radius;
    Uint8         layer;
    Uint8         priorityFlags;
    FIXED         velocityX;
    FIXED         velocityY;
    FIXED         velocityZ;
    FIXED         speedLimit;
    FIXED         acceleration;
    FIXED         targetX;
    FIXED         targetY;
    FIXED         targetZ;
    // 16.16 fixed-point pixels, in bounce.
    FIXED         centreX;
    // 16.16 fixed-point pixels, in gravity.
    FIXED         centreZ;
    // 16.16 fixed-point pixels, in sceneWord.
    FIXED         orbitRadius;
    void         *sprite;
    Uint8         spriteStorageKind;
    Uint8         motionFlags;
    Uint8         arrivalAxis;
    Uint8         conditionResult;
    Uint8         snapToTarget;
    Uint8         collisionFlags;
    Uint8         steeringFlags;
    Uint8         paused;
    Uint8         retainSpriteCache;
    Uint8         repeatCount;
    Sint16        wait;
    Uint8         refused;
    Uint8         frozen;
    // Where the circle's growth starts, 1/64 turns.
    Uint8         phase;
    // Grows by 10 every other tick up to 141.
    Uint8         growth;
    // Its place on the circle, 1/65536 turns.
    Sint16        angle;
    // Its turn a tick, slowed by 128 a tick once grown.
    Sint16        speed;
} ORBIT;

// Half a turn of an Orbit's phase, 64 to the turn: the sparks that rise round one who learns a
// Psynergy take every other phase short of it, one each 2 pixels up a column round him, so their
// circles widen and narrow again up the column.
#define ORBIT_HALF_TURN      32

// The sparks that rise from a Psynergy's tablet as it lifts, flashing.
#define TABLET_RISING_SPARKS 16

// The LEARN_SPARKS that circle the one who learns a Psynergy start LEARN_SPARK_INTERVAL ticks
// apart, 122 pixels out, and close 8 pixels a tick (scOrbiterSpiral) to 2 pixels in
// LEARN_SPIRAL_TICKS; each one's countdown ends with the last's.
#define LEARN_SPARKS         16
#define LEARN_SPARK_INTERVAL 8
#define LEARN_SPIRAL_TICKS   15
#endif
