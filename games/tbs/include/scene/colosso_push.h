#ifndef ALCHEMY_COLOSSO_PUSH_H
#define ALCHEMY_COLOSSO_PUSH_H

// The rocks, weights and stone pillars Isaac pushes on the stages of the three
// Colosso finals matches (shared/colosso_push.c).

#include "field/actor.h"
#include "field/scene_tables.h"
#include "types.h"

// Returns the placed actor on the metatile and height of pos, or 0.
void *scActorFindAtPos(const FIELD_POS *pos, void *self);
// The leader pushes the actor standing ahead one metatile on.
void  scColossoPushActorAhead(void);
// Returns the placed actor one metatile, or else two, ahead of the one the
// player moves, or 0.
void *scColossoFindActorAhead(void);

#endif
