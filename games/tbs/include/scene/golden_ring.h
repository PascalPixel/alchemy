#ifndef ALCHEMY_GOLDEN_RING_H
#define ALCHEMY_GOLDEN_RING_H

// The particles that rise round a glowing actor, in Vale and on the World Map
// (shared/golden_ring.c).

#include "types.h"

struct ACTOR;

// The rising ring halves' update callbacks (shared/field_effect_vertical.c).
void scFieldEffectRiseRingBackHalf(struct ACTOR *actor);
void scFieldEffectRiseRingFrontHalf(struct ACTOR *actor);

// Attaches two rising particles to the actor.
void scSpawnGoldenRing(struct ACTOR *parent);

#endif
