#ifndef ALCHEMY_SCENE_PUZZLES_H
#define ALCHEMY_SCENE_PUZZLES_H

// Dungeon and room puzzle structs, metatile keys, cracked-tile constants,
// traps, stakes and thawed map offsets shared by scenes.

#include "fixed_math.h"
#include "types.h"
#include "system.h"

// A map metatile, or a step between metatiles, kept as one 8-byte pair.
typedef struct CELL
{
    Sint32 x, z;
} CELL;

// How far a pillar sinks, its top then level with the floor: into the floor as
// Blaze at a torch lowers it in Magma Rock, and into its gap as Move drops it
// in Jupiter Lighthouse.
#define PILLAR_SINK_DEPTH 32

// A row of a scene's trap table, ended by an actor of 0xffff: an actor and its
// flag.
typedef struct TRAP_ENTRY
{
    Uint16 actor;
    Uint16 flags;
} TRAP_ENTRY;

// A flag block: a puddle's actor and the flag set while Frost keeps it frozen
// as an ice pillar, in a list ended by FLAG_BLOCK_LIST_END
// (fdFlagBlockPlaceAll, fdFlagBlockPlaceAllMarkingEdges,
// fdFlagBlockApplyFlags).
typedef struct FLAG_BLOCK
{
    Uint16 actor;
    Sint16 flag;
} FLAG_BLOCK;

#define FLAG_BLOCK_LIST_END {ACTOR_LIST_END, 0}

// The metatile stampers of Air's Rock's and Magma Rock's insides keep the last
// metatile they stamped under the leader in one word, x in the high half and z
// in the low (scAirsRockInsideStampMetatileUnderLeader,
// scMagmaRockInsideStampStepMetatile): the word for metatile (x, z), and the x
// and z a word holds.
#define METATILE_KEY(x, z)  (((x) << 16) + (z))
#define METATILE_KEY_X(key) ((key) >> 16)
#define METATILE_KEY_Z(key) ((key) & 0xffff)
// MapsWork holds Mars Lighthouse's nineteen maps twice, from its outside to its
// Venus ledge: frozen, then again in the colours the lighthouse takes once it
// is thawed (FLAG_MARS_LIGHTHOUSE_THAWED). A frozen map's thawed copy is
// MARS_LIGHTHOUSE_THAWED_MAPS rows on, the distance the linker gives between
// the two first rows (map/resources.s).
extern char MapIndexMarsLighthouseOutside;
extern char MapIndexMarsLighthouseOutsideThawed;
#define MARS_LIGHTHOUSE_THAWED_MAPS                                            \
    ((Sint32)&MapIndexMarsLighthouseOutsideThawed                              \
     - (Sint32)&MapIndexMarsLighthouseOutside)

// The metatile behavior of a cracked tile in the Jupiter Lighthouse rooms with
// cracked floors (the left tower's lower room, the cracked floor room and the
// right tower's upper room), the kind scCrackedTileFind looks for; a tile takes
// the next one up as it cracks.
enum
{
    METATILE_BEHAVIOR_CRACKED_TILE = 33
};

// The fall through such a tile to the floor below, on the room's own map: the
// exit it takes and the entrance it lands at share the number.
enum
{
    THROUGH_CRACKED_TILE = 13
};

// A stake's look in stake.png, the kind its (actor, kind, flag) entry gives.
typedef enum STAKE_KIND
{
    STAKE_WOOD,
    STAKE_STONE,
    STAKE_MOSSY_STONE
} STAKE_KIND;

void scActorsSetMetatilesOpen(const Uint16 *list);
void fdPoundSinkTarget(Uint16 *list, Sint32 mode, Sint32 count);
void fdActorSetMetatileOpen(Sint32 id, Uint32 kind, Sint32 flag, Sint32 layer);
#endif
