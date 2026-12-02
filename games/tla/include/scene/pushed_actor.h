#ifndef ALCHEMY_SCENE_PUSHED_ACTOR_H
#define ALCHEMY_SCENE_PUSHED_ACTOR_H

// The packed push step the scenes' push tables are written in, how many kinds
// of thing they push, and the target a push works out before rolling.

#include "fixed_math.h"
#include "static_assert.h"
#include "types.h"

// One step of the leader as he pushes, packed as one word: x pixels in the
// upper halfword, z in the lower. Packed through Uint32, so a negative step is
// its two's-complement bits.
#define PUSH_STEP(x, z)   (((Uint32)(x) << 16) | ((Uint32)(z) & 0xffff))
// A PUSH_STEP's x, in pixels.
#define PUSH_STEP_X(step) ((Sint32)(step) >> 16)
// A PUSH_STEP's z, in pixels.
#define PUSH_STEP_Z(step) ((Sint16)(step))
// The kinds of thing the leader can push, each with its rectangle: the rows of
// a scene's PushKinds and PushRectangles, a log, a pipe and a fallen column,
// each lying west to east and north to south.
#define PUSH_KINDS        6

// A push, as scPushTargetFindStop works it out: where the pushed actor comes to
// rest, how big it is and which actor it is.
typedef struct PUSH_TARGET
{
    // Where it stops, in 16.16 fixed-point pixels: as far as it slides before
    // it would run into something, its height as it stood.
    FIXED  x;
    FIXED  y;
    FIXED  z;
    Sint32 rectangle; // Its footprint, a row of PushRectangles.
    Sint32 id;        // The pushed actor.
    void  *callback;  // Run as the leader follows it; scPushTargetFindStop
                      // leaves none.
} PUSH_TARGET;

STATIC_ASSERT(sizeof(PUSH_TARGET) == 24);
STATIC_ASSERT(offsetof(PUSH_TARGET, rectangle) == 12);
STATIC_ASSERT(offsetof(PUSH_TARGET, id) == 16);
#endif
