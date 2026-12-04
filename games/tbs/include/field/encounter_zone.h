#ifndef ALCHEMY_ENCOUNTER_ZONE_H
#define ALCHEMY_ENCOUNTER_ZONE_H

// The encounter zones.

#include "types.h"
#include "static_assert.h"

// The number of formations an encounter zone can hold.
enum
{
    ENCOUNTER_GROUP_COUNT = 8
};

// An encounter zone, a row of EncounterZones: its rate, the level it is made
// for, and the formations that can appear with their chances. 28 bytes, the 14
// halfwords fdEncounterGetFormationAtSlot counts a zone as.
typedef struct ENCOUNTER_ZONE
{
    Uint16 rate;                              // The base encounter rate; 0 for
                                              // zone 0 (no encounters) and for
                                              // a zone only scripted battles,
                                              // mimics and Djinn use.
    Uint16 level;                             // The party level the zone is
                                              // made for.
    Uint16 formations[ENCOUNTER_GROUP_COUNT]; // The formations that can appear,
                                              // by formation id
                                              // (battle/formations.c).
    Uint8  weights[ENCOUNTER_GROUP_COUNT];    // Each formation's relative
                                              // chance.
} ENCOUNTER_ZONE;

STATIC_ASSERT(sizeof(ENCOUNTER_ZONE) == 28);
STATIC_ASSERT(offsetof(ENCOUNTER_ZONE, formations) == 4);
STATIC_ASSERT(offsetof(ENCOUNTER_ZONE, weights) == 20);

#endif
