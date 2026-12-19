#ifndef ALCHEMY_PSYNERGY_EFFECTS_H
#define ALCHEMY_PSYNERGY_EFFECTS_H

// Particles and callbacks shared by field Psynergy and Djinn.

#include "field/field_psynergy_state.h"
#include "field/field_engine_functions.h"
#include "system/globals.h"
#include "system/heap.h"

// The field effect sprites of a field Psynergy (FIELD_EFFECT_STATE.particles).
#define PSYNERGY_EFFECT_SLOT_COUNT 24

// The steps, one a tick, in which an object grows out of the caster on its way
// to the target or shrinks back into it: fdEffectInterpolate's tenths.
#define GROW_STEPS                 10

// The trailing copies of a moving Djinni or Force's hand are drawn a little
// smaller than what they follow.
#define AFTERIMAGE_SCALE           (toFIXED(15) / 16)

// Runs the update of each of the 24 field effect sprites.
static __inline__ void fdEffectUpdateEffectSlots(void)
{
    FIELD_PARTICLE *particles =
        ((FIELD_EFFECT_STATE *)FieldEffectStateWork)->particles;
    Sint32 i;

    for (i = 0; i < PSYNERGY_EFFECT_SLOT_COUNT; i++)
        fdParticleUpdate(&particles[i]);
}

#define PSYNERGY_EFFECT_HEIGHT toFIXED(16) // 16 pixels up

// The states of a particle that flies out and back: Halt's, Force's and Move's
// (fdEffectUpdateHaltParticle, fdEffectUpdateRadialBurst,
// fdEffectUpdateOutAndBack).
typedef enum OUT_AND_BACK_STATE
{
    OUT_AND_BACK_AIM_OUT     = 0, // picks the point it flies out to
    OUT_AND_BACK_FLYING_OUT  = 1, // waits to arrive there
    OUT_AND_BACK_AIM_BACK    = 2, // picks the point it comes back to
    OUT_AND_BACK_FLYING_BACK = 3  // frees its slot once it arrives
} OUT_AND_BACK_STATE;

#endif
