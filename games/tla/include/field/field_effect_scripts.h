#ifndef ALCHEMY_FIELD_EFFECT_SCRIPTS_H
#define ALCHEMY_FIELD_EFFECT_SCRIPTS_H

// The actor scripts field effects give their particles and fragments.

#include "types.h"

// Releases the actor at once; from its second word, waits for it to arrive and
// then releases it.
extern const Sint32 FieldEffectReleaseScript[];

// Waits for the actor to arrive, slows it, and releases it 10 ticks later.
extern const Sint32 FieldEffectFragmentScript[];
#endif
