#ifndef ALCHEMY_PSYNERGY_HANDS_H
#define ALCHEMY_PSYNERGY_HANDS_H

// The hand effects of Move, Carry and Lift.

#include "field/actor.h"
#include "field/field_effect_scripts.h"
#include "field/stubs.h"

// Move's hand and Carry shed the same short-lived falling particle: it falls
// under a gravity of 0.1 pixel a tick, each tick, and is freed after 12 ticks.
static inline void fdEffectInitFallingFragment(ACTOR *fragment)
{
    // The caller spawns the fragment and places it.
    if (fragment != NULL)
    {
        fragment->motionFlags = ACTOR_FALLS;
        fragment->gravity     = toFIXED(1) / 10;
        fdActorSelectAnimationStub(fragment, 0);
        fragment->wait = 12;
        fdActorStartScriptStub(fragment, FieldEffectReleaseScript);
    }
}

// Sparkles scattered when Lift's and Carry's hands meet.
#define CLAP_SPARKLE_COUNT 24

Sint32 fdInputGetDpadAngle(Uint32 unused);

#endif
