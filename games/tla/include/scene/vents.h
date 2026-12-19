#ifndef ALCHEMY_SCENE_VENTS_H
#define ALCHEMY_SCENE_VENTS_H

#include "fixed_math.h"
#include "types.h"

// The vents of Aqua Rock and Taopo Swamp (VENT_WORK, shared/vent_*.c): the most
// vents a room has, and the most actors besides the leader their puffs land on.
#define VENT_MAX     16
#define VENT_IDS_MAX 4

// One vent: whether it blows, the ticks to its next puff, its position and its
// gust's speed, in 16.16 pixels a tick.
typedef struct VENT_ENTRY
{
    Sint16 active;
    Sint16 timer;
    FIXED  x;
    FIXED  y;
    FIXED  z;
    FIXED  value;
} VENT_ENTRY;

// The vents of the room, in the inventory snapshot's spare space (VENT_STATE):
// their tick counter, the room's hook run each tick, its vents and the actors
// their puffs land on, besides the leader.
typedef struct VENT_WORK
{
    Sint32     count;
    Sint32     (*hook)(void);
    VENT_ENTRY entries[VENT_MAX];
    Uint16     ids[VENT_IDS_MAX];
} VENT_WORK;

// The vents' state, kept in the inventory snapshot's spare space.
#define VENT_STATE ((VENT_WORK *)(InventorySnapshot + INVENTORY_SNAPSHOT_SPARE))

// How far apart a and b are, never negative, as a vent's thrown object tests
// whether it rests on another in x and z (scene/shared/actor_vent_bounce.c).
// Each is read twice.
#define DIFF(a, b) ((a) - (b) >= 0 ? (a) - (b) : (b) - (a))

// Vent index's entry: `state` moved on by index entries and read as the first,
// as the vents' accessors (scVentSetBlowing, scVentSetGust) read it.
#define VENT_AT(state, index)                                                  \
    ((VENT_WORK *)((Uint8 *)(state) + (index) * sizeof(VENT_ENTRY)))

Sint32 scVentAdvanceCounter(Sint32 limit);
void   scVentSetGust(Sint32 index, Sint32 value);
void   scVentSetId(Sint32 i, Sint32 id);

#endif
