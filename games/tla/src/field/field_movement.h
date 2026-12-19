#ifndef ALCHEMY_FIELD_MOVEMENT_H
#define ALCHEMY_FIELD_MOVEMENT_H

#include "macros.h"
#include "system.h"
#include "field/actor.h"
#include "field/sprite.h"

// How far off its heading the leader's pad movement probes for a clear way: a
// sixteenth of a turn, 22.5 degrees, and three times that.
#define FIELD_PROBE_ANGLE      (TRIG_TURN / 16)
// The most a blocked actor turns toward its heading in one tick.
#define FIELD_BLOCKED_TURN_MAX (TRIG_TURN / 16)
// Two 16.16 coordinates fall in the same 16-pixel metatile, rounding to
// nearest.
#define SAME_METATILE(a, b)    ((((a) - (b) + toFIXED(8)) >> 20) == 0)

// The leader's sprite, or a ripple's (SPR), as the player's movement sets them,
// a byte at a time, under SPR's names.
typedef struct PLAYER_SPR
{
    // No code names it.
    Uint8          unused[5];
    Uint8          affine     : 2;
    Uint8          objectMode : 2;
    Uint8          mosaic     : 1;
    Uint8          fullColor  : 1;
    Uint8          shape      : 2;
    Uint8          unusedAfterShape[3]; // No code names it.
    // Tile number bits 9..8.
    Uint8          tileHigh : 2;
    Uint8          priority : 2;
    Uint8          palette  : 4;
    Uint8          unusedAfterPalette[7]; // No code names it.
    Uint8          cacheFlags : 2;        // SPR's retainCacheEntry and
                                          // useOwnScale.
    Uint8          sunkRows   : 6;        // The rows SPRITE_FLAG_SUNK sinks the
                                          // sprite by, or SPRITE_FLAG_SHADED
                                          // shades.
    Uint16         rotation;
    // No code names it.
    Uint8          unusedAfterRotation[5];
    Uint8          dirty;
    Uint8          flags;
    Uint8          unusedAfterFlags[17]; // No code names it.
    SPR_ANIMATION *secondLayer;          // The sprite's second animation
                                         // (entries[1]), drawn only at a
                                         // priority of 0 to 3: the world map
                                         // draws the leader's only in forest.
} PLAYER_SPR;

// What stopped the leader's step this tick (fdActorUpdatePlayerControl,
// fdActorMoveOnWorldMap, fdActorUpdateHoverControl and the climbing and rope
// controls).
typedef enum PLAYER_STEP_BLOCK
{
    PLAYER_STEP_BLOCKED_BY_MAP   = 1, // every heading tried runs into the map
    PLAYER_STEP_BLOCKED_BY_ACTOR = 2, // a solid actor ahead, or one with no
                                      // room to be pushed
    PLAYER_STEP_BLOCKED          = 3, // either of the two
    PLAYER_STEP_STOPPED          = 4  // no step, not blocked: pad not held or
                                      // climb meets a wall
} PLAYER_STEP_BLOCK;

// The footprints the leader leaves in snow and sand, and the leader's userValue
// that asks for the pair next. Every function that moves the leader by the pad
// sets it on a stop.
typedef enum FOOTPRINT_ANIMATION
{
    FOOTPRINT_ONE_FOOT  = 1, // one print, fading
    FOOTPRINT_BOTH_FEET = 2  // two prints side by side, fading: laid first
                             // after a stop
} FOOTPRINT_ANIMATION;

// How far ahead of the leader the field map and the world map test the ground,
// 16.16 pixels.
#define FIELD_PROBE_RADIUS     toFIXED(8)
#define WORLD_MAP_PROBE_RADIUS toFIXED(8)

// The leader's speeds and accelerations, in pixels a tick as 16.16 fixed point.
#define FIELD_WALK_SPEED       toFIXED(1)       // 1 pixel a tick
#define FIELD_ACCELERATION     (toFIXED(1) / 4) // a quarter pixel faster each tick

// The world map camera turns toward the pad's yaw by at most about 2.8 degrees
// a tick, snapping within WORLD_MAP_YAW_SNAP.
#define WORLD_MAP_YAW_STEP_MAX (TRIG_TURN / 128)
#define WORLD_MAP_YAW_SNAP     16

// Sets position radius out from actor along heading and tests it with check
// (fdMapGridCheckCollision, fdWorldMapIsSailable and the like, 0 where the way
// is open); true when it is open.
#define PROBE_CLEAR(check, actor, radius, heading, position)                   \
    (SET_POSITION(                                                             \
         position, (actor)->x.fixed, (actor)->y.fixed, (actor)->z.fixed),      \
     slVectorAddPolarOffset(radius, heading, position),                        \
     check(actor, position) == 0)
// The four probes beside heading, FIELD_PROBE_ANGLE and 45 degrees to each
// side, made in probe: true when all four are open, so the actor moving along
// heading grazes nothing it passes.
#define SIDE_PROBES_CLEAR(check, actor, radius, heading, probe)                \
    (PROBE_CLEAR(check, actor, radius, (heading) + FIELD_PROBE_ANGLE, probe)   \
     && PROBE_CLEAR(                                                           \
         check, actor, radius, (heading) - FIELD_PROBE_ANGLE, probe)           \
     && PROBE_CLEAR(check, actor, radius, (heading) + DEGtoANG(45), probe)     \
     && PROBE_CLEAR(check, actor, radius, (heading) - DEGtoANG(45), probe))

// Moving counts down to the next footprint, splash or puff of sand. A timer
// stays at zero until the effect starts it again.
#define FIELD_STEP_TRAIL_TIMER(actor, timer)                                   \
    {                                                                          \
        ACTOR *trailActor = (actor);                                           \
        if (trailActor->timer != 0)                                            \
            trailActor->timer--;                                               \
    }

// Turns a blocked actor toward angle, the heading the pad asks for, by at most
// FIELD_BLOCKED_TURN_MAX.
static inline void fdTurnToward(ACTOR *actor, Uint16 angle)
{
    Sint16 delta = angle - actor->facing;

    if (delta > FIELD_BLOCKED_TURN_MAX)
        delta = FIELD_BLOCKED_TURN_MAX;
    if (delta < -FIELD_BLOCKED_TURN_MAX)
        delta = -FIELD_BLOCKED_TURN_MAX;
    actor->facing += delta;
}

#endif
