#ifndef ALCHEMY_FIELD_RESOURCE_SLOT_H
#define ALCHEMY_FIELD_RESOURCE_SLOT_H

// The field mode routines the field's walking code calls through their stubs (mode_stubs.s):
// whether a metatile can be climbed, the metatile an actor stands on, and what blocks an actor.

#include "types.h"
#include "resource_ids.h"

struct ACTOR;

Sint32 fdMapGridIsClimbableMetatileStub(Sint32 x, Sint32 z, Sint32 kind);
Sint32 fdActorGetMetatileIndexStub(struct ACTOR *actor);
Sint32 fdActorCheckBlockedStub(struct ACTOR *actor);

#endif
