#ifndef ALCHEMY_SCENE_PUZZLES_H
#define ALCHEMY_SCENE_PUZZLES_H

// Dungeon and room puzzle structs, metatile keys, cracked-tile constants,
// traps, springs, doors and thawed map offsets shared by scenes.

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

// One of the eight sprites the sand draws: where it starts, how the level moves
// it, and its OAM entry as slOAMAddSpriteAtDepthClamped takes it.
typedef struct ANKOHL_RUINS_SPR
{
    Sint32 x;
    Sint32 z;
    Sint32 y;
    Uint32 kind; // which way the level moves it
    Uint32 oam[3];
} ANKOHL_RUINS_SPR;

// Ankohl Ruins' sand (AnkohlRuinsSand): its sprites' VRAM cache entry, its
// level, map layer 1's offset before it rose, and its eight sprites.
typedef struct ANKOHL_RUINS_SPR_STATE
{
    Sint16           unused; // No code names it as the sand's; the entrance
                             // tests read through the type so that their load
                             // stays behind a store to the sand.
    Sint16           tile;   // The VRAM cache entry of the sprites' tiles.
    Sint32           level;  // 16.16 pixels the sand has risen.
    // Map layer 1's offset when the sand started, which the level is added to.
    FIXED            baseOffsetX;
    FIXED            baseOffsetY;
    ANKOHL_RUINS_SPR sprites[8];
} ANKOHL_RUINS_SPR_STATE;

// A block of metatiles the sand fills in Ankohl Ruins once its level reaches
// `level`: `width` by `height` metatiles from (`x`, `z`).
typedef struct ANKOHL_RUINS_SAND_ROW
{
    Uint8 level;
    Uint8 width;
    Uint8 height;
    Uint8 x;
    Uint8 z;
    Uint8 unused[3];
} ANKOHL_RUINS_SAND_ROW;

// A metatile of Gabomba Statue's channel puzzle: its kind, whether it is
// blocked, its shape and what stands on it.
typedef struct PUZZLE_METATILE
{
    Uint8 kind;
    Uint8 blocked;
    Uint8 state;
    Uint8 occupied;
} PUZZLE_METATILE;

// A row of a scene's trap table, ended by an actor of 0xffff: an actor and its
// flag.
typedef struct TRAP_ENTRY
{
    Uint16 actor;
    Uint16 flags;
} TRAP_ENTRY;

// Lemuria spring's toss (LemuriaSpringToss): the tick the coin is let go, its
// trail of positions and its shadow, its velocity, and the ticks the spring
// still draws it in.
typedef struct SPRING_TOSS_MOTION
{
    Uint8   unused[2];
    Sint16  launchFrame;
    VECTOR3 trail[4];
    VECTOR3 shadow;
    VECTOR3 velocity;
    Sint32  attractionFrame;
} SPRING_TOSS_MOTION;

// One of the spring's moving obstacles: its position and heading, and the
// timers its motion and its hits keep.
typedef struct SPRING_OBSTACLE
{
    VECTOR3 pos;
    Sint16  heading;
    Sint16  pauseOrPhase;
    Sint16  speedMode;
    Sint16  reactionFrame;
    Sint16  hitCooldownFrame;
} SPRING_OBSTACLE;

// A door of the Lemurian ship: the step cue it answers, its opening's metatile
// animation and the metatile it opens at.
typedef struct LEMURIAN_SHIP_WARP
{
    Uint16 exit;
    Sint32 value;
    Uint16 x;
    Uint16 z;
} LEMURIAN_SHIP_WARP;

// A place on the Sea of Time's lap, in 16.16 pixels.
typedef struct SPOT
{
    Sint32 x;
    Sint32 z;
} SPOT;

// The six places of the Sea of Time's lap where spray rises once the lap has
// been run more than three times.
typedef struct SPOTS
{
    SPOT spot[6];
} SPOTS;

// The 14 colours of BG palette 3 (entries 1 to 14) that the fade returns to,
// copied from palette RAM by scInit and rotated by scSeaOfTimeAnimateSea in
// step with BG palette entries 49 to 62.
typedef struct SAVED_COL
{
    Uint16 colors[14];
} SAVED_COL;

// A spiky rock's metatile on Treasure Isle (scTreasureIsleRaiseSpikyRock).
typedef struct TREASURE_ISLE_METATILE
{
    Sint32 x;                // in 16-pixel metatiles
    Sint32 z;                // in 16-pixel metatiles
    Sint32 unusedAfterZ;     // no code names it; 12 onwards, one a rock
    Uint16 flags;            // set once the rock has risen
                             // (scTreasureIsleSetSpikyRock)
    Uint16 unusedAfterFlags; // no code names it
} TREASURE_ISLE_METATILE;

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
