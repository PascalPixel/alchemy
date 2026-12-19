#ifndef ALCHEMY_PSYNERGY_EFFECTS_H
#define ALCHEMY_PSYNERGY_EFFECTS_H

// Particles and callbacks shared by field Psynergy and Djinn.

#include "field/field_particle.h"

// The steps, one a tick, in which a Psynergy's actor, Douse's rain cloud among
// them, grows out of the caster on its way to the target or shrinks back into
// it: fdEffectInterpolate's tenths.
#define GROW_STEPS       10

// The trailing copies of a moving Djinni or of Force's hand are drawn a little
// smaller than what they follow.
#define AFTERIMAGE_SCALE (toFIXED(15) / 16)

void   fdEffectUpdateRadialBurst(FIELD_PARTICLE *effect);
Sint32 fdMapGridIsCloakMetatile(Sint32 x, Sint32 z, Sint32 layer);
void   fdPsynergyLiftOnTarget(Sint32 targetId);
void   fdPsynergyPlyOnTarget(Sint32 targetId);

#endif
