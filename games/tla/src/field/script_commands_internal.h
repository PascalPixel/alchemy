#ifndef ALCHEMY_SCRIPT_COMMANDS_INTERNAL_H
#define ALCHEMY_SCRIPT_COMMANDS_INTERNAL_H

// Actors, movement and command entry points shared by the field scripts.

#include "system.h"
#include "field/actor.h"
#include "field/field_functions.h"
#include "field/field_engine_functions.h"
#include "field/script_commands.h"
#include "field/stubs.h"
#include "sound/stubs.h"
#include "sounds.h"

UNREAD_RESULT fdEffectCopyWatchedActorPos(ACTOR *actor);
ACTOR        *fdActorFindNearestFacingTarget(ACTOR *self, Sint32 id);
Bool          fdActorIsNotAttachedEffect(ACTOR *actor);

#endif
