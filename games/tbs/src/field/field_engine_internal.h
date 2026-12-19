#ifndef ALCHEMY_FIELD_ENGINE_INTERNAL_H
#define ALCHEMY_FIELD_ENGINE_INTERNAL_H

#include "field/field_engine.h"
#include "field/scene_tables.h"
#include "system/event.h"

// A position slVectorAddPolarOffset moves: as a vector, or as its three
// coordinates.
typedef union POLAR_OFFSET_POS
{
    VECTOR3 vector;
    Sint32  coordinates[3];
} POLAR_OFFSET_POS;

STATIC_ASSERT(sizeof(POLAR_OFFSET_POS) == 12);

// No user named: fdUsePsynergy takes ISAAC, and fdUseItem whoever holds the
// item in the most inventory slots.
#define UNIT_NONE 15

// The party leader's actor placement table (actor_placement.c), which
// fdActorResetForLeader copies into the field state.
extern const ACTOR_PLACE FieldDefaultActorPlacements[2];

#endif
