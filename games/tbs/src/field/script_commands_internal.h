#ifndef ALCHEMY_SCRIPT_COMMANDS_INTERNAL_H
#define ALCHEMY_SCRIPT_COMMANDS_INTERNAL_H

// Actors, movement and command entry points shared by the field scripts.

#include "system.h"
#include "field/actor.h"
#include "field/field_functions.h"
#include "field/script_commands.h"
#include "field/stubs.h"
#include "sound/stubs.h"
#include "sounds.h"

// Sends an actor toward the point magnitude (16.16 pixels) away from it in
// direction angle (actor_polar_target.h).
void fdActorSetTargetPosFromMagnitudeAngle(ACTOR *actor,
                                           Sint32 magnitude,
                                           Sint32 angle);

// Resident update callbacks instantiated in frost.c and whirlwind.c.
void fdEffectUpdateFrostGlint(struct ACTOR *actor);
void scFieldEffectAdvanceMotion(struct ACTOR *actor);

#endif
