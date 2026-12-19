#ifndef ALCHEMY_SCENE_AIRS_ROCK_H
#define ALCHEMY_SCENE_AIRS_ROCK_H

// What Air's Rock's outside (airs_rock.c) and inside (airs_rock_inside.c)
// share: the whirlwinds the statues breathe and the leader rides.

// Set while the leader rides a statue's whirlwind (scAirsRockRideWhirlwind,
// scAirsRockInsideRideWhirlwind): the statues breathe theirs without a flare.
#define FLAG_RIDING_WHIRLWIND  FLAG_SCENE_TEMP(0x50)

// How near across the ground a statue's whirlwind comes to pick up the leader,
// in pixels; on Air's Rock's outside, also how near it comes to another actor
// to end on it.
#define WHIRLWIND_REACH        8

// A statue breathes a whirlwind every this many ticks.
#define WHIRLWIND_BREATH_TICKS 240

#endif
