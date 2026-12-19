// Treasure Isle, the island cave in the north-east corner of the world, its
// five rooms one overlay. It can be entered early, but finishing it needs Grind
// and Isaac's Lift.
//
// Past the entrance room's three pillars, the chests' room is a lake of small
// islands joined by jumps and a tightrope: a red button on one island raises
// spiky rocks out of the water, which Grind breaks again, and a pillar Moved
// onto a switch in its east part raises one more. The spiky rocks' room beyond
// has another button and three spiky rocks in a row. In Gale's room, boulders
// stand in the way; Lift raises them into the air for good, and Gale, the
// Jupiter Djinni, waits on the west side. In the last rooms, a Venus Djinni
// from The Broken Seal that the party lacks waits in the west room, and in the
// east chamber the Star Magician, the guardian of water, fights for the Azul
// tablet behind it.
#include "edition.h"
#include "macros.h"
#include "field/actor_script.h"
#include "field/metatile_target.h"
#include "field/script_inline.h"
#include "field/field_engine.h"
#include "flags.h"
#include "graphics/palette_buffers.h"
#include "scene/exits/treasure_isle.h"
#include "scene/exits/world_map.h"
#include "text/msg_ids.h"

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

#define EFFECT_SET_MODE   fdActorSelectAnimation
#define EFFECT_SET_SCRIPT fdActorStartScript
#define EFFECT_SPRITE_PRIORITY
#include "shared/field_effect_spawn.c"

// Set as Move pushes the entrance room's pillar n aside from its doorway: 0 the
// middle doorway's, 1 the east doorway's, 2 the chests' room's. scInit sets all
// three on entry, so the doorways always stand open.
#define FLAG_TREASURE_ISLE_ENTRANCE_PILLAR_MOVED(n) (FLAG_AREA_TEMP(0x00) + (n))
// Set as spiky rock n (0 to 4) of the chests' room rises, cleared as Grind
// breaks it (TreasureIsleChestsSpikyRocks).
#define FLAG_TREASURE_ISLE_CHESTS_ROCK_RISEN(n)     (FLAG_AREA_TEMP(0x03) + (n))
// Set as Move pushes the chests' room's stone pillar to its place.
#define FLAG_TREASURE_ISLE_CHESTS_PILLAR_MOVED      FLAG_AREA_TEMP(0x08)
// Set as Move pushes the spiky rocks' room's stone pillar to its place.
#define FLAG_TREASURE_ISLE_SPIKY_ROCKS_PILLAR_MOVED FLAG_AREA_TEMP(0x09)
// Set as spiky rock n (0 to 2) of the spiky rocks' room rises, cleared as Grind
// breaks it (TreasureIsleSpikyRocksRoomRocks).
#define FLAG_TREASURE_ISLE_SPIKY_ROCKS_ROCK_RISEN(n)                           \
    (FLAG_AREA_TEMP(0x0a) + (n))
// Set as Move pushes the stone pillar of Gale's room to its place.
#define FLAG_TREASURE_ISLE_GALE_ROOM_PILLAR_MOVED FLAG_AREA_TEMP(0x0d)
// Set as Lift raises boulder n (0 to 7) of Gale's room; while it is clear the
// boulder stands and the party can jump onto it.
#define FLAG_TREASURE_ISLE_BOULDER_LIFTED(n)      (FLAG_SCENE_TEMP(0x00) + (n))
// Set once the Star Magician, the guardian of water, has been beaten; it is
// gone.
#define FLAG_STAR_MAGICIAN_BEATEN                 0x9bb

// Gale answers from any side in the Japanese edition; from the international
// editions on, only while the leader faces east.
#define GALE_TALK_CUE                                                          \
    WHEN(GALE_TALK_NEEDS_LEADER_FACING_EAST,                                   \
         TALK_CUE_FACING(FACING_EAST),                                         \
         CUE_TALK)

// The entrance room's three stone pillars (TreasureIsleEntrancePlacements),
// placed in the doorways they block and always found pushed aside beside them:
// the hall's middle and east doorways, and the one at the top of the east
// passage into the chests' room. The hall's west doorway has none.
enum
{
    ACTOR_MIDDLE_DOORWAY_PILLAR = ACTOR_FIRST_PLACED,
    ACTOR_EAST_DOORWAY_PILLAR,
    ACTOR_CHESTS_DOORWAY_PILLAR
};

// The chests' and the spiky rocks' rooms' tightrope posts and the stone pillar
// Move pushes; the chests' room has a second pillar.
enum
{
    ACTOR_TIGHTROPE_POST_A = ACTOR_FIRST_PLACED,
    ACTOR_TIGHTROPE_POST_B,
    ACTOR_STONE_PILLAR,
    ACTOR_SECOND_STONE_PILLAR
};

// Gale's room (TreasureIsleGalePlacements): its stone pillar, the eight
// boulders Lift raises, the posts of its three tightropes, and Gale.
typedef enum TREASURE_ISLE_GALE_ROOM_ACTOR_ID
{
    ACTOR_GALE_ROOM_PILLAR = ACTOR_FIRST_PLACED,
    ACTOR_FIRST_BOULDER,
    ACTOR_LAST_BOULDER = ACTOR_FIRST_BOULDER + 7,
    ACTOR_GALE_ROOM_TIGHTROPE_POST_A,
    ACTOR_GALE_ROOM_TIGHTROPE_POST_B,
    ACTOR_GALE_ROOM_TIGHTROPE_POST_C,
    ACTOR_GALE_ROOM_TIGHTROPE_POST_D,
    ACTOR_GALE_ROOM_TIGHTROPE_POST_E,
    ACTOR_GALE_ROOM_TIGHTROPE_POST_F,
    ACTOR_GALE
} TREASURE_ISLE_GALE_ROOM_ACTOR_ID;

// The Star Magician, the guardian of water, in the last room
// (TreasureIsleGuardianPlacements), and the Venus Djinni waiting there: the
// spare DJINNI_EARTH19 stands for one of The Broken Seal's Venus Djinn the
// party lacks (SCENE_STATE_CHOSEN_DJINN), and with none lacking it is not
// placed.
enum
{
    ACTOR_STAR_MAGICIAN = ACTOR_FIRST_PLACED,
    ACTOR_VENUS_DJINNI
};

// Where Move leaves each stone pillar, in pixels: scInit puts a pillar whose
// flag is set back there.
#define MIDDLE_DOORWAY_PILLAR_MOVED_X 264
#define MIDDLE_DOORWAY_PILLAR_MOVED_Z 440
#define EAST_DOORWAY_PILLAR_MOVED_X   328
#define EAST_DOORWAY_PILLAR_MOVED_Z   440
#define CHESTS_DOORWAY_PILLAR_MOVED_X 440
#define CHESTS_DOORWAY_PILLAR_MOVED_Z 344
#define CHESTS_PILLAR_MOVED_X         264
#define CHESTS_PILLAR_MOVED_Z         184
#define SPIKY_ROCKS_PILLAR_MOVED_X    664
#define SPIKY_ROCKS_PILLAR_MOVED_Z    248
#define GALE_ROOM_PILLAR_MOVED_X      696
#define GALE_ROOM_PILLAR_MOVED_Z      600
// The place of the chests' room's second pillar that raises the last spiky
// rock.
#define CHESTS_SECOND_PILLAR_MOVED_X  680
#define CHESTS_SECOND_PILLAR_MOVED_Z  664

// The ways between two parts of one room: each leads to its partner's entrance
// and back.
typedef enum TREASURE_ISLE_WAY
{
    // The entrance hall's three doorways in its north wall, each to a small
    // alcove of two chests.
    HALL_WEST_DOORWAY = 2,
    WEST_ALCOVE,
    HALL_MIDDLE_DOORWAY,
    MIDDLE_ALCOVE,
    HALL_EAST_DOORWAY,
    EAST_ALCOVE,
    CHESTS_ROOM_WEST_PATH = 2,            // The chests' room: the south end of
                                          // the sand path in its west part, to
                                          // the cave mouth over the east part's
                                          // water.
    CHESTS_ROOM_EAST_CAVE_MOUTH,
    SPIKY_ROCKS_ROOM_EAST_CAVE_MOUTH = 3, // The spiky rocks' room: the cave
                                          // mouth over its east part's water,
                                          // to the end of the sand path in its
                                          // west part.
    SPIKY_ROCKS_ROOM_WEST_PATH,
    // Gale's room: the south part's doorways, above the stone pillar and by the
    // chest, to the ends of the north part's paths east and west.
    GALE_ROOM_PILLAR_DOORWAY = 2,
    GALE_ROOM_EAST_PATH,
    GALE_ROOM_CHEST_DOORWAY,
    GALE_ROOM_WEST_PATH,
    GUARDIAN_ROOM_DOORWAY = 2, // The last rooms: the first room's north
                               // doorway, to the foot of the path into the Star
                               // Magician's chamber.
    STAR_MAGICIAN_CHAMBER_PATH
} TREASURE_ISLE_WAY;

// What the rooms' map metatiles do when Felix steps on them or casts at them,
// beside their exits.
enum
{
    CUE_BUTTON               = 30, // The red button in the chests' and the
                                   // spiky rocks' rooms.
    CUE_SWITCH               = 31, // The switch in the chests' room's east
                                   // part, metatile (42, 41).
    CUE_JUMP                 = 35, // A metatile Felix jumps two metatiles on
                                   // from, over a gap in the water.
    CUE_FIRST_BOULDER_JUMP   = 31, // In Gale's room, the metatiles beside its
                                   // first six boulders Felix jumps from, west
                                   // and east in turn, two to a boulder.
    // The metatiles before the Star Magician in the last chamber.
    CUE_BEFORE_STAR_MAGICIAN = 42
};

// The metatiles Grind breaks each spiky rock from, the chests' room's from
// CHESTS_FIRST_ROCK_METATILE and the spiky rocks' room's from
// SPIKY_ROCKS_FIRST_ROCK_METATILE, in the order of their rooms' lists.
#define CHESTS_FIRST_ROCK_METATILE      40
#define SPIKY_ROCKS_FIRST_ROCK_METATILE 50

// A spiky rock's pictures, 3 by 4 metatiles each, side by side from x 0 of row
// 100 of the map: from standing to broken in the water, as Grind breaks it, and
// back as it rises.
enum
{
    SPIKY_ROCK_RISEN  = 0,
    SPIKY_ROCK_HIGH   = 3,
    SPIKY_ROCK_LOW    = 6,
    SPIKY_ROCK_BROKEN = 9
};

// Draws one of a listed spiky rock's pictures over its metatile, on the map's
// upper layer, which the map keeps 64 metatiles east of the ground: from a
// metatile west of the rock and two north.
#define DRAW_SPIKY_ROCK(metatiles, index, picture)                             \
    fdMapGridCopyMetatilesLayered(picture,                                     \
                                  100,                                         \
                                  3,                                           \
                                  4,                                           \
                                  (metatiles)[index].x + 63,                   \
                                  (metatiles)[index].z - 2)

// The two background palettes of water whose colours cycle, and the four
// colours of each that cycle.
#define WATER_PALETTE_A           3
#define WATER_PALETTE_B           10
#define WATER_FIRST_CYCLING_COLOR 2
#define WATER_CYCLING_COLORS      4

static ACTOR_PLACE            TreasureIsleEntrancePlacements[];
static ACTOR_PLACE            TreasureIsleChestsPlacements[];
static ACTOR_PLACE            TreasureIsleSpikyRocksPlacements[];
static ACTOR_PLACE            TreasureIsleGalePlacements[];
static ACTOR_PLACE            TreasureIsleGuardianPlacements[];
static Uint32                 TreasureIsleRockSpray[];

static TREASURE_ISLE_METATILE TreasureIsleChestsSpikyRocks[];
static TREASURE_ISLE_METATILE TreasureIsleSpikyRocksRoomRocks[];
static CUE                    TreasureIsleChestsCues[];
static CUE                    TreasureIsleSpikyRocksCues[];
static CUE                    TreasureIsleGaleCues[];
static CUE                    TreasureIsleGuardianCues[];

static void   scTreasureIsleSetSpikyRock(TREASURE_ISLE_METATILE *metatiles,
                                         Sint16                  index);

static void   scTreasureIsleCycleWaterColors(void);

extern Uint32 FieldEffectShortScript[];
extern Uint32 FieldEffectMediumScript[];
extern Uint32 FieldEffectLongScript[];
static Uint32 TreasureIslePostStill[];
static Uint32 TreasureIsleBoulderScale[];

// One palette's sixteen colours.
typedef struct PALETTE
{
    Uint16 colors[PALETTE_COLORS];
} PALETTE;

PALETTE TreasureIsleSavedWaterColorsA BSS_DATA;
PALETTE TreasureIsleWaterColorsA      BSS_DATA;
PALETTE TreasureIsleSavedWaterColorsB BSS_DATA;
PALETTE TreasureIsleWaterColorsB      BSS_DATA;

const SCENE_ENTRANCE                 *scGetEntrances(void)
{
    return SceneEntrances;
}

const SCENE_REGION *scGetExitRegions(void)
{
    return 0;
}

const Uint32 *scGetExits(void)
{
    return SceneExits;
}

// The actors of the room the party enters.
const ACTOR_PLACE *scGetActorPlacements(void)
{
    Sint32 scene = MainRoutineStateWork.next;

    if (scene == SCENE_TREASURE_ISLE_CHESTS)
        return TreasureIsleChestsPlacements;
    if (scene == SCENE_TREASURE_ISLE_SPIKY_ROCKS)
        return TreasureIsleSpikyRocksPlacements;
    if (scene == SCENE_TREASURE_ISLE_GALE)
        return TreasureIsleGalePlacements;
    if (scene == SCENE_TREASURE_ISLE_GUARDIAN)
        return TreasureIsleGuardianPlacements;
    return TreasureIsleEntrancePlacements;
}

#include "shared/map_metatile_set.c"

// Draws a spiky rock risen at its metatile, blocks the metatile and sets its
// flag.
static void scTreasureIsleSetSpikyRock(TREASURE_ISLE_METATILE *metatiles,
                                       Sint16                  index)
{
    DRAW_SPIKY_ROCK(metatiles, index, SPIKY_ROCK_RISEN);
    fdMapGridCopyMetatileAttributes(
        1, 0, 1, 1, metatiles[index].x, metatiles[index].z);
    fdScriptSetFlag(metatiles[index].flags);
}

// A spiky rock rises out of the water at a listed metatile: the camera goes to
// it, the ground shakes, the water sprays up around it, and
// scTreasureIsleSetSpikyRock leaves it standing.
static void scTreasureIsleRaiseSpikyRock(TREASURE_ISLE_METATILE *metatiles,
                                         Sint16                  index)
{
    EFFECT_OPTIONS options;

    fdCameraSetSpeed(6);
    fdCameraMoveToFX(FIELD_METATILE_CENTER(metatiles[index].x),
                     CAMERA_KEEP,
                     FIELD_METATILE_CENTER(metatiles[index].z),
                     1);
    fdCameraWaitForArrival();
    fdMapGridSetShake(0, 16, 1);
    fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
    fdScriptPlaySound(SE_POUND);
    options.startScaleX = toFIXED(12) / 10;
    options.startScaleY = toFIXED(3) / 2;
    options.priority    = 1;
    options.type        = SPRITE_WATER_SPRAY;
    options.script      = TreasureIsleRockSpray;
    scFieldEffectSpawn(FIELD_METATILE_CENTER(metatiles[index].x),
                       0,
                       FIELD_METATILE_ORIGIN(metatiles[index].z) + toFIXED(20),
                       0,
                       0,
                       0,
                       EFFECT_USE_SCRIPT | EFFECT_USE_TYPE
                           | EFFECT_USE_START_SCALE | EFFECT_USE_PRIORITY,
                       &options);
    options.startScaleX = toFIXED(6) / 10;
    scFieldEffectSpawn(FIELD_METATILE_ORIGIN(metatiles[index].x) - toFIXED(2),
                       0,
                       FIELD_METATILE_CENTER(metatiles[index].z),
                       0,
                       0,
                       0,
                       EFFECT_USE_SCRIPT | EFFECT_USE_TYPE
                           | EFFECT_USE_START_SCALE | EFFECT_USE_PRIORITY,
                       &options);
    scFieldEffectSpawn(FIELD_METATILE_ORIGIN(metatiles[index].x) + toFIXED(18),
                       0,
                       FIELD_METATILE_CENTER(metatiles[index].z),
                       0,
                       0,
                       0,
                       EFFECT_USE_SCRIPT | EFFECT_USE_TYPE
                           | EFFECT_USE_START_SCALE | EFFECT_USE_PRIORITY,
                       &options);
    scFieldScriptWait(10);
    DRAW_SPIKY_ROCK(metatiles, index, SPIKY_ROCK_LOW);
    scFieldScriptWait(10);
    DRAW_SPIKY_ROCK(metatiles, index, SPIKY_ROCK_HIGH);
    scFieldScriptWait(10);
    scTreasureIsleSetSpikyRock(metatiles, index);
}

// One spiky rock of a red button's list: unless it stands already, it rises,
// the button's script starting with the first that does; count counts the rocks
// risen.
#define RAISE_SPIKY_ROCK_UNLESS_RISEN(rocks, index, risenFlag, count)          \
    if (!fdScriptGetFlag(risenFlag))                                           \
    {                                                                          \
        if ((count) == 0)                                                      \
            fdScriptStart();                                                   \
        scFieldScriptEndLastingPsynergy(0);                                    \
        scTreasureIsleRaiseSpikyRock(rocks, index);                            \
        fdScriptSetFlag(risenFlag);                                            \
        (count)++;                                                             \
    }

// Stepping on the red button on a small island in the chests' room's water,
// metatile (9, 15), raises the room's first four spiky rocks out of the water
// one after another, the camera going to each as it bursts up in a spray: at
// metatiles (7, 21), (7, 17), (12, 15) and (9, 11). A rock Grind has broken
// rises again; one still standing is left as it is.
static void scTreasureIslePressChestsRoomButton(void)
{
    Sint16 count = 0;

    RAISE_SPIKY_ROCK_UNLESS_RISEN(TreasureIsleChestsSpikyRocks,
                                  0,
                                  FLAG_TREASURE_ISLE_CHESTS_ROCK_RISEN(0),
                                  count);
    RAISE_SPIKY_ROCK_UNLESS_RISEN(TreasureIsleChestsSpikyRocks,
                                  1,
                                  FLAG_TREASURE_ISLE_CHESTS_ROCK_RISEN(1),
                                  count);
    RAISE_SPIKY_ROCK_UNLESS_RISEN(TreasureIsleChestsSpikyRocks,
                                  2,
                                  FLAG_TREASURE_ISLE_CHESTS_ROCK_RISEN(2),
                                  count);
    RAISE_SPIKY_ROCK_UNLESS_RISEN(TreasureIsleChestsSpikyRocks,
                                  3,
                                  FLAG_TREASURE_ISLE_CHESTS_ROCK_RISEN(3),
                                  count);
    if (count != 0)
        fdScriptEnd();
}

// Stepping on the red button in the spiky rocks' room, metatile (47, 27),
// raises the room's three spiky rocks out of the water in a row, one after
// another, at metatiles (41, 23), (47, 23) and (53, 23). A rock Grind has
// broken rises again.
static void scTreasureIslePressSpikyRocksRoomButton(void)
{
    Sint16 count = 0;

    RAISE_SPIKY_ROCK_UNLESS_RISEN(TreasureIsleSpikyRocksRoomRocks,
                                  0,
                                  FLAG_TREASURE_ISLE_SPIKY_ROCKS_ROCK_RISEN(0),
                                  count);
    RAISE_SPIKY_ROCK_UNLESS_RISEN(TreasureIsleSpikyRocksRoomRocks,
                                  1,
                                  FLAG_TREASURE_ISLE_SPIKY_ROCKS_ROCK_RISEN(1),
                                  count);
    RAISE_SPIKY_ROCK_UNLESS_RISEN(TreasureIsleSpikyRocksRoomRocks,
                                  2,
                                  FLAG_TREASURE_ISLE_SPIKY_ROCKS_ROCK_RISEN(2),
                                  count);
    if (count != 0)
        fdScriptEnd();
}

// Stepping on the switch in the chests' room's east part, metatile (42, 41), or
// pushing its stone pillar onto it, raises a fifth spiky rock out of the water
// at metatile (46, 38), once.
static void scTreasureIsleRaiseLastSpikyRock(void)
{
    if (!fdScriptGetFlag(FLAG_TREASURE_ISLE_CHESTS_ROCK_RISEN(4)))
    {
        fdScriptStart();
        scFieldScriptEndLastingPsynergy(0);
        scTreasureIsleRaiseSpikyRock(TreasureIsleChestsSpikyRocks, 4);
        fdScriptSetFlag(FLAG_TREASURE_ISLE_CHESTS_ROCK_RISEN(4));
        fdScriptEnd();
    }
}

// Move or a push leaving one of the stone pillars where it belongs sets its
// flag, so the pillar is put back there next time; nothing more is seen. The
// pillar in the chests' room's east part, left on its switch, metatile (42,
// 41), raises the fifth spiky rock (scTreasureIsleRaiseLastSpikyRock).
static void scTreasureIsleSettleMovedPillar(Sint32 unused, Sint32 id)
{
    ACTOR *actor = fdActorGet(id);

    if (MainRoutineStateWork.next == SCENE_TREASURE_ISLE_ENTRANCE)
    {
        if (id == ACTOR_MIDDLE_DOORWAY_PILLAR
            && FIELD_METATILE(actor->x.fixed)
                   == FIELD_METATILE(toFIXED(MIDDLE_DOORWAY_PILLAR_MOVED_X)))
            fdScriptSetFlag(FLAG_TREASURE_ISLE_ENTRANCE_PILLAR_MOVED(0));
        if (id == ACTOR_EAST_DOORWAY_PILLAR
            && FIELD_METATILE(actor->x.fixed)
                   == FIELD_METATILE(toFIXED(EAST_DOORWAY_PILLAR_MOVED_X)))
            fdScriptSetFlag(FLAG_TREASURE_ISLE_ENTRANCE_PILLAR_MOVED(1));
        if (id == ACTOR_CHESTS_DOORWAY_PILLAR
            && FIELD_METATILE(actor->x.fixed)
                   == FIELD_METATILE(toFIXED(CHESTS_DOORWAY_PILLAR_MOVED_X)))
            fdScriptSetFlag(FLAG_TREASURE_ISLE_ENTRANCE_PILLAR_MOVED(2));
    }
    if (MainRoutineStateWork.next == SCENE_TREASURE_ISLE_CHESTS)
    {
        if (id == ACTOR_STONE_PILLAR
            && FIELD_HALF_METATILE(actor->x.fixed)
                   == FIELD_HALF_METATILE(toFIXED(CHESTS_PILLAR_MOVED_X)))
            fdScriptSetFlag(FLAG_TREASURE_ISLE_CHESTS_PILLAR_MOVED);
        if (id == ACTOR_SECOND_STONE_PILLAR
            && FIELD_HALF_METATILE(actor->x.fixed)
                   == FIELD_HALF_METATILE(toFIXED(CHESTS_SECOND_PILLAR_MOVED_X))
            && FIELD_HALF_METATILE(actor->z.fixed)
                   == FIELD_HALF_METATILE(
                       toFIXED(CHESTS_SECOND_PILLAR_MOVED_Z)))
            scTreasureIsleRaiseLastSpikyRock();
    }
    if (MainRoutineStateWork.next == SCENE_TREASURE_ISLE_SPIKY_ROCKS)
    {
        if (id == ACTOR_STONE_PILLAR
            && FIELD_HALF_METATILE(actor->x.fixed)
                   == FIELD_HALF_METATILE(toFIXED(SPIKY_ROCKS_PILLAR_MOVED_X)))
            fdScriptSetFlag(FLAG_TREASURE_ISLE_SPIKY_ROCKS_PILLAR_MOVED);
    }
    if (MainRoutineStateWork.next == SCENE_TREASURE_ISLE_GALE)
    {
        if (id == ACTOR_GALE_ROOM_PILLAR
            && FIELD_HALF_METATILE(actor->x.fixed)
                   == FIELD_HALF_METATILE(toFIXED(GALE_ROOM_PILLAR_MOVED_X)))
            fdScriptSetFlag(FLAG_TREASURE_ISLE_GALE_ROOM_PILLAR_MOVED);
    }
}

// Talking to Gale, the Jupiter Djinni, starts its battle.
static void scTreasureIsleFightGale(void)
{
    fdRequestDjinnBattle(ACTOR_GALE, DJINNI_GALE);
}

// Talking to the Venus Djinni waiting in the west room before the Star
// Magician's chamber, metatile (12, 8), makes it join the party without a
// fight. It is one of The Broken Seal's Venus Djinn the party lacks, and is not
// there when none is lacking.
static void scTreasureIsleVenusDjinniJoins(void)
{
    fdDjinnJoinParty(ACTOR_VENUS_DJINNI,
                     DJINNI_EARTH19 / DJINN_PER_ELEMENT,
                     DJINNI_INDEX(DJINNI_EARTH19));
}

// Grind on a spiky rock in the chests' or the spiky rocks' room crushes it back
// into the water in three steps, clearing the way. Grind calls this as it
// plays, with how far it has got in `frame`, and `id` says which rock.
static void scTreasureIsleGrindSpikyRock(Sint32 unused, Sint32 frame, Sint32 id)
{
    TREASURE_ISLE_METATILE *metatiles;

    if (id < SPIKY_ROCKS_FIRST_ROCK_METATILE)
    {
        metatiles  = TreasureIsleChestsSpikyRocks;
        id        -= CHESTS_FIRST_ROCK_METATILE;
    }
    else
    {
        metatiles  = TreasureIsleSpikyRocksRoomRocks;
        id        -= SPIKY_ROCKS_FIRST_ROCK_METATILE;
    }
    if (frame == 15)
    {
        DRAW_SPIKY_ROCK(metatiles, id, SPIKY_ROCK_HIGH);
    }
    else if (frame == 30)
    {
        DRAW_SPIKY_ROCK(metatiles, id, SPIKY_ROCK_LOW);
    }
    else if (frame == 45)
    {
        DRAW_SPIKY_ROCK(metatiles, id, SPIKY_ROCK_BROKEN);
        fdMapGridCopyMetatileAttributes(
            0, 0, 1, 1, metatiles[id].x, metatiles[id].z);
        fdScriptClearFlag(metatiles[id].flags);
    }
}

// Lift on one of Gale's room's boulders raises it into the air out of the way
// for good: its sprite is drawn at priority 1 from then on, no longer by its
// place on the map, and its flag is set. Six stand in two rows of three in the
// room's north part, and while one stands Felix can jump across it from the
// metatiles either side.
#define DEFINE_LIFT_BOULDER(name, n)                                             \
    static void name(void)                                                       \
    {                                                                            \
        ACTOR *boulder                  = fdActorGet(ACTOR_FIRST_BOULDER + (n)); \
        boulder->sprite->image.priority = 1;                                     \
        boulder->priorityFlags &= ~ACTOR_PRIORITY_AUTOMATIC;                     \
        fdScriptSetFlag(FLAG_TREASURE_ISLE_BOULDER_LIFTED(n));                   \
    }

// The south row's east, middle and west boulders, metatiles (20, 20), (13, 19)
// and (6, 20).
DEFINE_LIFT_BOULDER(scTreasureIsleLiftSouthRowEastBoulder, 0)
DEFINE_LIFT_BOULDER(scTreasureIsleLiftSouthRowMiddleBoulder, 1)
DEFINE_LIFT_BOULDER(scTreasureIsleLiftSouthRowWestBoulder, 2)

// The north row's east, middle and west boulders, metatiles (19, 13), (13, 12)
// and (7, 13).
DEFINE_LIFT_BOULDER(scTreasureIsleLiftNorthRowEastBoulder, 3)
DEFINE_LIFT_BOULDER(scTreasureIsleLiftNorthRowMiddleBoulder, 4)
DEFINE_LIFT_BOULDER(scTreasureIsleLiftNorthRowWestBoulder, 5)

// In the south part, the boulder blocking the narrow passage north to the stone
// pillar's doorway, metatile (46, 45), which rises above the passage.
DEFINE_LIFT_BOULDER(scTreasureIsleLiftPillarDoorwayBoulder, 6)

// In the south part, the boulder in the passage north to the doorway by the
// chest, metatile (26, 42).
DEFINE_LIFT_BOULDER(scTreasureIsleLiftChestDoorwayBoulder, 7)

// Walking up the steps to the Star Magician in the last chamber, metatiles (48,
// 10) to (50, 10), until it is beaten: it stirs, the screen glows warm and it
// speaks, then it moves at Felix and the battle with it and its balls starts,
// with no escape.
static void scTreasureIsleMeetStarMagician(void)
{
    ACTOR *leader;

    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    scFieldActorStartRepeatedMotion(ACTOR_STAR_MAGICIAN, 2);
    scFieldScriptWait(20);
    fdPaletteFadeApplySource(toFIXED(1), 0);
    fdPaletteFadeApplyTarget(PALETTE_TINT_WARM, 1);
    fdPaletteFadeInterpolate(60);
    scFieldScriptWait(60);
    // "I am the guardian of water. If you would claim my power, you must prove
    // your worth."
    mnFieldMessageShowCentered((Sint32)MsgIAmTheGuardian, 0, 6);
    fdPaletteFadeApplyTarget(toFIXED(1), 0);
    fdPaletteFadeInterpolate(60);
    scFieldScriptWait(60);
    leader = fdActorGet(MainRoutineStateWork.leaderActorId);
    if (leader != 0)
    {
        fdActorSetDestination(ACTOR_STAR_MAGICIAN,
                              leader->x.part[0].integer,
                              leader->z.part[0].integer);
    }
    scFieldScriptWait(20);
    MainRoutineStateWork.pendingDjinni = IF_FLAG_SET(FLAG_STAR_MAGICIAN_BEATEN);
    SET_BATTLE_TYPE(BATTLE_TYPE_NO_ESCAPE);
    fdRequestBattleFromEncounterTable(ENCOUNTER_ZONE_HIDDEN_BOSSES,
                                      HIDDEN_BOSS_TREASURE_ISLE);
}

static CUE TreasureIsleEntranceCues[];

// The cues of the room the party enters.
const CUE *scGetCues(void)
{
    Sint32 scene = MainRoutineStateWork.next;

    if (scene == SCENE_TREASURE_ISLE_CHESTS)
        return TreasureIsleChestsCues;
    if (scene == SCENE_TREASURE_ISLE_SPIKY_ROCKS)
        return TreasureIsleSpikyRocksCues;
    if (scene == SCENE_TREASURE_ISLE_GALE)
        return TreasureIsleGaleCues;
    if (scene == SCENE_TREASURE_ISLE_GUARDIAN)
        return TreasureIsleGuardianCues;
    return TreasureIsleEntranceCues;
}

// The water colours' cycle tick, -1 until the first tick saves the palettes.
static Sint32 TreasureIsleColorCycleTick;

// An event: cycles four colours of the two water palettes every eight ticks,
// saving both palettes the first time.
static void   scTreasureIsleCycleWaterColors(void)
{
    FIELD_STATE *state = RamHeapSlots->fieldState;
    Sint32       phase;
    Sint32       i;
    Sint32       busy;

    if (state->psynergy != 0)
        return;
    busy = (Sint8)state->revealActive;
    if (busy != 0)
        return;
    if (TreasureIsleColorCycleTick == -1)
    {
        slWordsCopy(TreasureIsleSavedWaterColorsA.colors,
                    (void *)&BG_PLTT_COLOR(WATER_PALETTE_A, 0),
                    sizeof(PALETTE));
        slWordsCopyEntry(TreasureIsleWaterColorsA.colors,
                         TreasureIsleSavedWaterColorsA.colors,
                         sizeof(PALETTE));
        slWordsCopyEntry(TreasureIsleSavedWaterColorsB.colors,
                         (void *)&BG_PLTT_COLOR(WATER_PALETTE_B, 0),
                         sizeof(PALETTE));
        slWordsCopyEntry(TreasureIsleWaterColorsB.colors,
                         TreasureIsleSavedWaterColorsB.colors,
                         sizeof(PALETTE));
        TreasureIsleColorCycleTick = 0;
    }
    phase = TreasureIsleColorCycleTick / 8 % WATER_CYCLING_COLORS;
    for (i = 0; i < WATER_CYCLING_COLORS; i++)
    {
        TreasureIsleWaterColorsA.colors[(phase + i) % WATER_CYCLING_COLORS
                                        + WATER_FIRST_CYCLING_COLOR] =
            TreasureIsleSavedWaterColorsA.colors[i + WATER_FIRST_CYCLING_COLOR];
        TreasureIsleWaterColorsB.colors[(phase + i) % WATER_CYCLING_COLORS
                                        + WATER_FIRST_CYCLING_COLOR] =
            TreasureIsleSavedWaterColorsB.colors[i + WATER_FIRST_CYCLING_COLOR];
    }
    IO_WRITE_QUEUE_PUSH((Uint32)&BG_PLTT_COLOR(WATER_PALETTE_A, 0),
                        (Uint32)TreasureIsleWaterColorsA.colors,
                        DMA_COPY_WORDS(PALETTE_COLORS / 2));
    IO_WRITE_QUEUE_PUSH((Uint32)&BG_PLTT_COLOR(WATER_PALETTE_B, 0),
                        (Uint32)TreasureIsleWaterColorsB.colors,
                        DMA_COPY_WORDS(PALETTE_COLORS / 2));
    TreasureIsleColorCycleTick++;
}

// Treasure Isle's setup for each of its rooms: places the pillars already
// pushed to their places, cycles the water colours in the chests' and the spiky
// rocks' rooms and stands their risen spiky rocks again, and in Gale's room
// strings the tightropes and draws the boulders' shadows at the lowest
// priority.
Sint32 scInit(void)
{
    Sint32 i;

    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
    fdTightropeInit();
    if (MainRoutineStateWork.next == SCENE_TREASURE_ISLE_ENTRANCE)
    {
        // The pillars are always found pushed aside: their flags are set before
        // they are read.
        fdScriptSetFlag(FLAG_TREASURE_ISLE_ENTRANCE_PILLAR_MOVED(0));
        fdScriptSetFlag(FLAG_TREASURE_ISLE_ENTRANCE_PILLAR_MOVED(1));
        fdScriptSetFlag(FLAG_TREASURE_ISLE_ENTRANCE_PILLAR_MOVED(2));
        if (fdScriptGetFlag(FLAG_TREASURE_ISLE_ENTRANCE_PILLAR_MOVED(0)))
            fdActorSetPos(ACTOR_MIDDLE_DOORWAY_PILLAR,
                          MIDDLE_DOORWAY_PILLAR_MOVED_X,
                          MIDDLE_DOORWAY_PILLAR_MOVED_Z);
        if (fdScriptGetFlag(FLAG_TREASURE_ISLE_ENTRANCE_PILLAR_MOVED(1)))
            fdActorSetPos(ACTOR_EAST_DOORWAY_PILLAR,
                          EAST_DOORWAY_PILLAR_MOVED_X,
                          EAST_DOORWAY_PILLAR_MOVED_Z);
        if (fdScriptGetFlag(FLAG_TREASURE_ISLE_ENTRANCE_PILLAR_MOVED(2)))
            fdActorSetPos(ACTOR_CHESTS_DOORWAY_PILLAR,
                          CHESTS_DOORWAY_PILLAR_MOVED_X,
                          CHESTS_DOORWAY_PILLAR_MOVED_Z);
    }
    if (MainRoutineStateWork.next == SCENE_TREASURE_ISLE_CHESTS)
    {
        slSetTickEvent(scTreasureIsleCycleWaterColors, EVENT_PASS_TICK);
        fdTightropePlace(0, ACTOR_TIGHTROPE_POST_A, ACTOR_TIGHTROPE_POST_B);
        if (fdScriptGetFlag(FLAG_TREASURE_ISLE_CHESTS_PILLAR_MOVED))
            fdActorSetPos(ACTOR_STONE_PILLAR,
                          CHESTS_PILLAR_MOVED_X,
                          CHESTS_PILLAR_MOVED_Z);
        if (fdScriptGetFlag(FLAG_TREASURE_ISLE_CHESTS_ROCK_RISEN(0)))
            scTreasureIsleSetSpikyRock(TreasureIsleChestsSpikyRocks, 0);
        if (fdScriptGetFlag(FLAG_TREASURE_ISLE_CHESTS_ROCK_RISEN(1)))
            scTreasureIsleSetSpikyRock(TreasureIsleChestsSpikyRocks, 1);
        if (fdScriptGetFlag(FLAG_TREASURE_ISLE_CHESTS_ROCK_RISEN(2)))
            scTreasureIsleSetSpikyRock(TreasureIsleChestsSpikyRocks, 2);
        if (fdScriptGetFlag(FLAG_TREASURE_ISLE_CHESTS_ROCK_RISEN(3)))
            scTreasureIsleSetSpikyRock(TreasureIsleChestsSpikyRocks, 3);
        if (fdScriptGetFlag(FLAG_TREASURE_ISLE_CHESTS_ROCK_RISEN(4)))
            scTreasureIsleSetSpikyRock(TreasureIsleChestsSpikyRocks, 4);
    }
    if (MainRoutineStateWork.next == SCENE_TREASURE_ISLE_SPIKY_ROCKS)
    {
        slSetTickEvent(scTreasureIsleCycleWaterColors, EVENT_PASS_TICK);
        fdTightropePlace(0, ACTOR_TIGHTROPE_POST_A, ACTOR_TIGHTROPE_POST_B);
        if (fdScriptGetFlag(FLAG_TREASURE_ISLE_SPIKY_ROCKS_PILLAR_MOVED))
            fdActorSetPos(ACTOR_STONE_PILLAR,
                          SPIKY_ROCKS_PILLAR_MOVED_X,
                          SPIKY_ROCKS_PILLAR_MOVED_Z);
        if (fdScriptGetFlag(FLAG_TREASURE_ISLE_SPIKY_ROCKS_ROCK_RISEN(0)))
            scTreasureIsleSetSpikyRock(TreasureIsleSpikyRocksRoomRocks, 0);
        if (fdScriptGetFlag(FLAG_TREASURE_ISLE_SPIKY_ROCKS_ROCK_RISEN(1)))
            scTreasureIsleSetSpikyRock(TreasureIsleSpikyRocksRoomRocks, 1);
        if (fdScriptGetFlag(FLAG_TREASURE_ISLE_SPIKY_ROCKS_ROCK_RISEN(2)))
            scTreasureIsleSetSpikyRock(TreasureIsleSpikyRocksRoomRocks, 2);
    }
    if (MainRoutineStateWork.next == SCENE_TREASURE_ISLE_GALE)
    {
        if (fdScriptGetFlag(FLAG_TREASURE_ISLE_GALE_ROOM_PILLAR_MOVED))
            fdActorSetPos(ACTOR_GALE_ROOM_PILLAR,
                          GALE_ROOM_PILLAR_MOVED_X,
                          GALE_ROOM_PILLAR_MOVED_Z);
        fdTightropePlace(0,
                         ACTOR_GALE_ROOM_TIGHTROPE_POST_A,
                         ACTOR_GALE_ROOM_TIGHTROPE_POST_B);
        fdTightropePlace(1,
                         ACTOR_GALE_ROOM_TIGHTROPE_POST_C,
                         ACTOR_GALE_ROOM_TIGHTROPE_POST_D);
        fdTightropePlace(2,
                         ACTOR_GALE_ROOM_TIGHTROPE_POST_E,
                         ACTOR_GALE_ROOM_TIGHTROPE_POST_F);
        for (i = 0; i <= ACTOR_LAST_BOULDER - ACTOR_FIRST_BOULDER; i++)
            fdActorGet(i + ACTOR_FIRST_BOULDER)->sprite->shadow.priority = 3;
    }
    return 0;
}

Sint32 scPrepareMap(void)
{
    return 0;
}

// Walking towards a gap from one of its jump metatiles, Felix jumps two
// metatiles across it if there is ground to land on: in the chests' room from
// metatile (18, 11) east, in the spiky rocks' room from metatile (43, 15) north
// or east, and in Gale's room across a standing boulder.
static void scTreasureIsleJumpForward(void)
{
    fdTryJumpForward();
}

// clang-format off

static Uint32 TreasureIsleRockSpray[] = {
    SC_ANIMATION(2),
    SC_LABEL(1),
    SC_WAIT(1),
    SC_LOOP(44, SC_TO(1)),
    SC_WAIT(1),
    SC_POSITION(0, 0, 0),
    SC_WAIT(1),
    SC_RELEASE,
    SC_END,
};

const Sint32 *FieldEffectDurationScripts[] = {
    FieldEffectShortScript,
    FieldEffectMediumScript,
    FieldEffectLongScript,
};

// The spiky rocks that rise in the chests' room and the spiky rocks' room: each rock's metatile, a
// number no code reads (in the chests' room, one of its five sea rocks' actor ids), and the flag
// set while it stands.
static TREASURE_ISLE_METATILE TreasureIsleChestsSpikyRocks[] = {
    {7, 21, 12, FLAG_TREASURE_ISLE_CHESTS_ROCK_RISEN(0)},
    {7, 17, 13, FLAG_TREASURE_ISLE_CHESTS_ROCK_RISEN(1)},
    {12, 15, 14, FLAG_TREASURE_ISLE_CHESTS_ROCK_RISEN(2)},
    {9, 11, 15, FLAG_TREASURE_ISLE_CHESTS_ROCK_RISEN(3)},
    {46, 38, 16, FLAG_TREASURE_ISLE_CHESTS_ROCK_RISEN(4)},
};
static TREASURE_ISLE_METATILE TreasureIsleSpikyRocksRoomRocks[] = {
    {41, 23, 11, FLAG_TREASURE_ISLE_SPIKY_ROCKS_ROCK_RISEN(0)},
    {47, 23, 12, FLAG_TREASURE_ISLE_SPIKY_ROCKS_ROCK_RISEN(1)},
    {53, 23, 13, FLAG_TREASURE_ISLE_SPIKY_ROCKS_ROCK_RISEN(2)},
};

#include "shared/scene_entrances_default.c"

Uint32 SceneExits[] = {
    SCENE_EXITS(TreasureIsleEntrance),
    SCENE_EXIT_UNLESS(TREASURE_ISLE_ENTRANCE_WORLD_MAP,
                      WorldMap,
                      WORLD_MAP_TREASURE_ISLE_ENTRANCE,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(HALL_WEST_DOORWAY, TreasureIsleEntrance, WEST_ALCOVE, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(WEST_ALCOVE, TreasureIsleEntrance, HALL_WEST_DOORWAY, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(HALL_MIDDLE_DOORWAY, TreasureIsleEntrance, MIDDLE_ALCOVE, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(MIDDLE_ALCOVE, TreasureIsleEntrance, HALL_MIDDLE_DOORWAY, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(HALL_EAST_DOORWAY, TreasureIsleEntrance, EAST_ALCOVE, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(EAST_ALCOVE, TreasureIsleEntrance, HALL_EAST_DOORWAY, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(TREASURE_ISLE_ENTRANCE_TREASURE_ISLE_CHESTS,
                      TreasureIsleChests,
                      TREASURE_ISLE_CHESTS_TREASURE_ISLE_ENTRANCE,
                      EXIT_FLAG_NONE),
    SCENE_EXITS(TreasureIsleChests),
    SCENE_EXIT_UNLESS(TREASURE_ISLE_CHESTS_TREASURE_ISLE_ENTRANCE,
                      TreasureIsleEntrance,
                      TREASURE_ISLE_ENTRANCE_TREASURE_ISLE_CHESTS,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(CHESTS_ROOM_WEST_PATH,
                      TreasureIsleChests,
                      CHESTS_ROOM_EAST_CAVE_MOUTH,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(CHESTS_ROOM_EAST_CAVE_MOUTH,
                      TreasureIsleChests,
                      CHESTS_ROOM_WEST_PATH,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(TREASURE_ISLE_CHESTS_TREASURE_ISLE_SPIKY_ROCKS_EAST,
                      TreasureIsleSpikyRocks,
                      TREASURE_ISLE_SPIKY_ROCKS_TREASURE_ISLE_CHESTS_EAST,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(TREASURE_ISLE_CHESTS_TREASURE_ISLE_SPIKY_ROCKS_WEST,
                      TreasureIsleSpikyRocks,
                      TREASURE_ISLE_SPIKY_ROCKS_TREASURE_ISLE_CHESTS_WEST,
                      EXIT_FLAG_NONE),
    SCENE_EXITS(TreasureIsleSpikyRocks),
    SCENE_EXIT_UNLESS(TREASURE_ISLE_SPIKY_ROCKS_TREASURE_ISLE_CHESTS_EAST,
                      TreasureIsleChests,
                      TREASURE_ISLE_CHESTS_TREASURE_ISLE_SPIKY_ROCKS_EAST,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(TREASURE_ISLE_SPIKY_ROCKS_TREASURE_ISLE_CHESTS_WEST,
                      TreasureIsleChests,
                      TREASURE_ISLE_CHESTS_TREASURE_ISLE_SPIKY_ROCKS_WEST,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(SPIKY_ROCKS_ROOM_EAST_CAVE_MOUTH,
                      TreasureIsleSpikyRocks,
                      SPIKY_ROCKS_ROOM_WEST_PATH,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(SPIKY_ROCKS_ROOM_WEST_PATH,
                      TreasureIsleSpikyRocks,
                      SPIKY_ROCKS_ROOM_EAST_CAVE_MOUTH,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(TREASURE_ISLE_SPIKY_ROCKS_TREASURE_ISLE_GALE,
                      TreasureIsleGale,
                      TREASURE_ISLE_GALE_TREASURE_ISLE_SPIKY_ROCKS,
                      EXIT_FLAG_NONE),
    SCENE_EXITS(TreasureIsleGale),
    SCENE_EXIT_UNLESS(TREASURE_ISLE_GALE_TREASURE_ISLE_SPIKY_ROCKS,
                      TreasureIsleSpikyRocks,
                      TREASURE_ISLE_SPIKY_ROCKS_TREASURE_ISLE_GALE,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(GALE_ROOM_PILLAR_DOORWAY,
                      TreasureIsleGale,
                      GALE_ROOM_EAST_PATH,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(GALE_ROOM_EAST_PATH,
                      TreasureIsleGale,
                      GALE_ROOM_PILLAR_DOORWAY,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(GALE_ROOM_CHEST_DOORWAY,
                      TreasureIsleGale,
                      GALE_ROOM_WEST_PATH,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(GALE_ROOM_WEST_PATH,
                      TreasureIsleGale,
                      GALE_ROOM_CHEST_DOORWAY,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(TREASURE_ISLE_GALE_TREASURE_ISLE_GUARDIAN,
                      TreasureIsleGuardian,
                      TREASURE_ISLE_GUARDIAN_TREASURE_ISLE_GALE,
                      EXIT_FLAG_NONE),
    SCENE_EXITS(TreasureIsleGuardian),
    SCENE_EXIT_UNLESS(TREASURE_ISLE_GUARDIAN_TREASURE_ISLE_GALE,
                      TreasureIsleGale,
                      TREASURE_ISLE_GALE_TREASURE_ISLE_GUARDIAN,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(GUARDIAN_ROOM_DOORWAY,
                      TreasureIsleGuardian,
                      STAR_MAGICIAN_CHAMBER_PATH,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(STAR_MAGICIAN_CHAMBER_PATH,
                      TreasureIsleGuardian,
                      GUARDIAN_ROOM_DOORWAY,
                      EXIT_FLAG_NONE),
    SCENE_EXITS_END,
};

static Uint32 TreasureIslePostStill[] = {
    SC_ANIMATION(1),
    SC_WAIT(1),
    SC_END,
};

static ACTOR_PLACE TreasureIsleEntrancePlacements[] = {
    ACTOR_PLACEMENT(SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    280, 0, 440, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    344, 0, 440, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    424, 0, 344, FACING_SOUTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

static ACTOR_PLACE TreasureIsleChestsPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, (Sint32)TreasureIslePostStill,
                    600, 0, 616, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, (Sint32)TreasureIslePostStill,
                    680, 0, 616, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    296, 0, 184, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    664, 0, 664, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_SEA_ROCK, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
                    0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_SEA_ROCK, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
                    0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_SEA_ROCK, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
                    0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_SEA_ROCK, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
                    0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_SEA_ROCK, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
                    0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

static ACTOR_PLACE TreasureIsleSpikyRocksPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, (Sint32)TreasureIslePostStill,
                    824, 0, 232, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, (Sint32)TreasureIslePostStill,
                    824, 0, 360, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    696, 0, 248, FACING_SOUTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

static Uint32 TreasureIsleBoulderScale[] = {
    SC_SET(SW_SCALE_X, toFIXED(4) / 5),
    SC_SET(SW_SCALE_Y, toFIXED(4) / 5),
    SC_WAIT(1),
    SC_END,
};

static ACTOR_PLACE TreasureIsleGalePlacements[] = {
    ACTOR_PLACEMENT(SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    728, 0, 600, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_ROUND_BOULDER, CONDITION_ALWAYS, (Sint32)TreasureIsleBoulderScale,
                    328, 0, 328, FACING_NORTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_ROUND_BOULDER, CONDITION_ALWAYS, (Sint32)TreasureIsleBoulderScale,
                    216, 0, 312, FACING_NORTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_ROUND_BOULDER, CONDITION_ALWAYS, (Sint32)TreasureIsleBoulderScale,
                    104, 0, 328, FACING_NORTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_ROUND_BOULDER, CONDITION_ALWAYS, (Sint32)TreasureIsleBoulderScale,
                    312, 0, 216, FACING_NORTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_ROUND_BOULDER, CONDITION_ALWAYS, (Sint32)TreasureIsleBoulderScale,
                    216, 0, 200, FACING_NORTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_ROUND_BOULDER, CONDITION_ALWAYS, (Sint32)TreasureIsleBoulderScale,
                    120, 0, 216, FACING_NORTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_ROUND_BOULDER, CONDITION_ALWAYS, (Sint32)TreasureIsleBoulderScale,
                    744, 0, 728, FACING_NORTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_ROUND_BOULDER, CONDITION_ALWAYS, (Sint32)TreasureIsleBoulderScale,
                    424, 0, 680, FACING_NORTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, (Sint32)TreasureIslePostStill,
                    360, 0, 216, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, (Sint32)TreasureIslePostStill,
                    360, 0, 296, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, (Sint32)TreasureIslePostStill,
                    152, 0, 216, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, (Sint32)TreasureIslePostStill,
                    152, 0, 296, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, (Sint32)TreasureIslePostStill,
                    72, 0, 216, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, (Sint32)TreasureIslePostStill,
                    72, 0, 296, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_JUPITER_DJINNI, FLAG_DJINNI(DJINNI_GALE), MOVEMENT_TYPE_STAND,
                    88, 0, 328, FACING_SOUTH, TALK_FACING_PARTY, 0),
    {SCENE_TABLE_END},
};

static ACTOR_PLACE TreasureIsleGuardianPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_STAR_MAGICIAN, FLAG_STAR_MAGICIAN_BEATEN, MOVEMENT_TYPE_STAND,
                    792, 0, 136, FACING_SOUTH, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_VENUS_DJINNI, FLAG_DJINNI(DJINNI_EARTH19), MOVEMENT_TYPE_STAND,
                    200, 0, 136, FACING_SOUTH, TALK_FACING_PARTY, 0),
    {SCENE_TABLE_END},
};
// clang-format on

static CUE TreasureIsleEntranceCues[] = {
    {CUE_EXIT, 1, CONDITION_ALWAYS, TREASURE_ISLE_ENTRANCE_WORLD_MAP},
    {CUE_EXIT, HALL_WEST_DOORWAY, CONDITION_ALWAYS, HALL_WEST_DOORWAY},
    {CUE_EXIT, WEST_ALCOVE, CONDITION_ALWAYS, WEST_ALCOVE},
    {CUE_EXIT, HALL_MIDDLE_DOORWAY, CONDITION_ALWAYS, HALL_MIDDLE_DOORWAY},
    {CUE_EXIT, MIDDLE_ALCOVE, CONDITION_ALWAYS, MIDDLE_ALCOVE},
    {CUE_EXIT, HALL_EAST_DOORWAY, CONDITION_ALWAYS, HALL_EAST_DOORWAY},
    {CUE_EXIT, EAST_ALCOVE, CONDITION_ALWAYS, EAST_ALCOVE},
    {CUE_EXIT,
     8, CONDITION_ALWAYS,
     TREASURE_ISLE_ENTRANCE_TREASURE_ISLE_CHESTS},
    {CUE_PUSHED,
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scTreasureIsleSettleMovedPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_MIDDLE_DOORWAY_PILLAR, FLAG_TREASURE_ISLE_ENTRANCE_PILLAR_MOVED(0),
     SCRIPT_REF(scTreasureIsleSettleMovedPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_EAST_DOORWAY_PILLAR, FLAG_TREASURE_ISLE_ENTRANCE_PILLAR_MOVED(1),
     SCRIPT_REF(scTreasureIsleSettleMovedPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_CHESTS_DOORWAY_PILLAR, FLAG_TREASURE_ISLE_ENTRANCE_PILLAR_MOVED(2),
     SCRIPT_REF(scTreasureIsleSettleMovedPillar)},
    {CUE_TABLE_END},
};

static CUE TreasureIsleChestsCues[] = {
    {CUE_EXIT,
     1, CONDITION_ALWAYS,
     TREASURE_ISLE_CHESTS_TREASURE_ISLE_ENTRANCE},
    {CUE_EXIT, CHESTS_ROOM_WEST_PATH, CONDITION_ALWAYS, CHESTS_ROOM_WEST_PATH},
    {CUE_EXIT,
     CHESTS_ROOM_EAST_CAVE_MOUTH, CONDITION_ALWAYS,
     CHESTS_ROOM_EAST_CAVE_MOUTH},
    {CUE_EXIT,
     4, CONDITION_ALWAYS,
     TREASURE_ISLE_CHESTS_TREASURE_ISLE_SPIKY_ROCKS_EAST},
    {CUE_EXIT,
     5, CONDITION_ALWAYS,
     TREASURE_ISLE_CHESTS_TREASURE_ISLE_SPIKY_ROCKS_WEST},
    {CUE_STEP,
     CUE_BUTTON, CONDITION_ALWAYS,
     SCRIPT_REF(scTreasureIslePressChestsRoomButton)},
    {CUE_STEP,
     CUE_SWITCH, CONDITION_ALWAYS,
     SCRIPT_REF(scTreasureIsleRaiseLastSpikyRock)},
    {STEP_CUE_WALKING_INTO(FACING_EAST),
     CUE_JUMP, CONDITION_ALWAYS,
     SCRIPT_REF(scTreasureIsleJumpForward)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_GRIND, PSYNERGY_PHASE_ACTS),
     CHESTS_FIRST_ROCK_METATILE, IF_FLAG_SET(FLAG_TREASURE_ISLE_CHESTS_ROCK_RISEN(0)),
     SCRIPT_REF(scTreasureIsleGrindSpikyRock)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_GRIND, PSYNERGY_PHASE_ACTS),
     CHESTS_FIRST_ROCK_METATILE + 1,
     IF_FLAG_SET(FLAG_TREASURE_ISLE_CHESTS_ROCK_RISEN(1)),
     SCRIPT_REF(scTreasureIsleGrindSpikyRock)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_GRIND, PSYNERGY_PHASE_ACTS),
     CHESTS_FIRST_ROCK_METATILE + 2,
     IF_FLAG_SET(FLAG_TREASURE_ISLE_CHESTS_ROCK_RISEN(2)),
     SCRIPT_REF(scTreasureIsleGrindSpikyRock)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_GRIND, PSYNERGY_PHASE_ACTS),
     CHESTS_FIRST_ROCK_METATILE + 3,
     IF_FLAG_SET(FLAG_TREASURE_ISLE_CHESTS_ROCK_RISEN(3)),
     SCRIPT_REF(scTreasureIsleGrindSpikyRock)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_GRIND, PSYNERGY_PHASE_ACTS),
     CHESTS_FIRST_ROCK_METATILE + 4,
     IF_FLAG_SET(FLAG_TREASURE_ISLE_CHESTS_ROCK_RISEN(4)),
     SCRIPT_REF(scTreasureIsleGrindSpikyRock)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_STONE_PILLAR, FLAG_TREASURE_ISLE_CHESTS_PILLAR_MOVED,
     SCRIPT_REF(scTreasureIsleSettleMovedPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_SECOND_STONE_PILLAR, CONDITION_ALWAYS,
     SCRIPT_REF(scTreasureIsleSettleMovedPillar)},
    {CUE_PUSHED,
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scTreasureIsleSettleMovedPillar)},
    {CUE_TABLE_END},
};

static CUE TreasureIsleSpikyRocksCues[] = {
    {CUE_EXIT,
     1, CONDITION_ALWAYS,
     TREASURE_ISLE_SPIKY_ROCKS_TREASURE_ISLE_CHESTS_EAST},
    {CUE_EXIT,
     2, CONDITION_ALWAYS,
     TREASURE_ISLE_SPIKY_ROCKS_TREASURE_ISLE_CHESTS_WEST},
    {CUE_EXIT,
     SPIKY_ROCKS_ROOM_EAST_CAVE_MOUTH, CONDITION_ALWAYS,
     SPIKY_ROCKS_ROOM_EAST_CAVE_MOUTH},
    {CUE_EXIT,
     SPIKY_ROCKS_ROOM_WEST_PATH, CONDITION_ALWAYS,
     SPIKY_ROCKS_ROOM_WEST_PATH},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     5, CONDITION_ALWAYS,
     TREASURE_ISLE_SPIKY_ROCKS_TREASURE_ISLE_GALE},
    {STEP_CUE_WALKING_INTO(FACING_NORTH),
     CUE_JUMP, CONDITION_ALWAYS,
     SCRIPT_REF(scTreasureIsleJumpForward)},
    {STEP_CUE_WALKING_INTO(FACING_EAST),
     CUE_JUMP, CONDITION_ALWAYS,
     SCRIPT_REF(scTreasureIsleJumpForward)},
    {CUE_STEP,
     CUE_BUTTON, CONDITION_ALWAYS,
     SCRIPT_REF(scTreasureIslePressSpikyRocksRoomButton)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_GRIND, PSYNERGY_PHASE_ACTS),
     SPIKY_ROCKS_FIRST_ROCK_METATILE, IF_FLAG_SET(FLAG_TREASURE_ISLE_SPIKY_ROCKS_ROCK_RISEN(0)),
     SCRIPT_REF(scTreasureIsleGrindSpikyRock)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_GRIND, PSYNERGY_PHASE_ACTS),
     SPIKY_ROCKS_FIRST_ROCK_METATILE + 1,
     IF_FLAG_SET(FLAG_TREASURE_ISLE_SPIKY_ROCKS_ROCK_RISEN(1)),
     SCRIPT_REF(scTreasureIsleGrindSpikyRock)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_GRIND, PSYNERGY_PHASE_ACTS),
     SPIKY_ROCKS_FIRST_ROCK_METATILE + 2,
     IF_FLAG_SET(FLAG_TREASURE_ISLE_SPIKY_ROCKS_ROCK_RISEN(2)),
     SCRIPT_REF(scTreasureIsleGrindSpikyRock)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_STONE_PILLAR, FLAG_TREASURE_ISLE_SPIKY_ROCKS_PILLAR_MOVED,
     SCRIPT_REF(scTreasureIsleSettleMovedPillar)},
    {CUE_PUSHED,
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scTreasureIsleSettleMovedPillar)},
    {CUE_TABLE_END},
};

// Gale's room: its exits, the jumps between the pillar tops and boulders while
// each boulder stands, Gale, the stone pillar Move pushes and the boulders Lift
// raises.
static CUE TreasureIsleGaleCues[] = {
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     1, CONDITION_ALWAYS,
     TREASURE_ISLE_GALE_TREASURE_ISLE_SPIKY_ROCKS},
    {CUE_EXIT,
     GALE_ROOM_PILLAR_DOORWAY, CONDITION_ALWAYS,
     GALE_ROOM_PILLAR_DOORWAY},
    {CUE_EXIT, GALE_ROOM_EAST_PATH, CONDITION_ALWAYS, GALE_ROOM_EAST_PATH},
    {CUE_EXIT,
     GALE_ROOM_CHEST_DOORWAY, CONDITION_ALWAYS,
     GALE_ROOM_CHEST_DOORWAY},
    {CUE_EXIT, GALE_ROOM_WEST_PATH, CONDITION_ALWAYS, GALE_ROOM_WEST_PATH},
    {CUE_EXIT, 6, CONDITION_ALWAYS, TREASURE_ISLE_GALE_TREASURE_ISLE_GUARDIAN},
    {STEP_CUE_WALKING_INTO(FACING_WEST),
     CUE_FIRST_BOULDER_JUMP, FLAG_TREASURE_ISLE_BOULDER_LIFTED(0),
     SCRIPT_REF(scTreasureIsleJumpForward)},
    {STEP_CUE_WALKING_INTO(FACING_EAST),
     CUE_FIRST_BOULDER_JUMP + 1,
     FLAG_TREASURE_ISLE_BOULDER_LIFTED(0),
     SCRIPT_REF(scTreasureIsleJumpForward)},
    {STEP_CUE_WALKING_INTO(FACING_WEST),
     CUE_FIRST_BOULDER_JUMP + 2,
     FLAG_TREASURE_ISLE_BOULDER_LIFTED(1),
     SCRIPT_REF(scTreasureIsleJumpForward)},
    {STEP_CUE_WALKING_INTO(FACING_EAST),
     CUE_FIRST_BOULDER_JUMP + 3,
     FLAG_TREASURE_ISLE_BOULDER_LIFTED(1),
     SCRIPT_REF(scTreasureIsleJumpForward)},
    {STEP_CUE_WALKING_INTO(FACING_WEST),
     CUE_FIRST_BOULDER_JUMP + 4,
     FLAG_TREASURE_ISLE_BOULDER_LIFTED(2),
     SCRIPT_REF(scTreasureIsleJumpForward)},
    {STEP_CUE_WALKING_INTO(FACING_EAST),
     CUE_FIRST_BOULDER_JUMP + 5,
     FLAG_TREASURE_ISLE_BOULDER_LIFTED(2),
     SCRIPT_REF(scTreasureIsleJumpForward)},
    {STEP_CUE_WALKING_INTO(FACING_WEST),
     CUE_FIRST_BOULDER_JUMP + 6,
     FLAG_TREASURE_ISLE_BOULDER_LIFTED(3),
     SCRIPT_REF(scTreasureIsleJumpForward)},
    {STEP_CUE_WALKING_INTO(FACING_EAST),
     CUE_FIRST_BOULDER_JUMP + 7,
     FLAG_TREASURE_ISLE_BOULDER_LIFTED(3),
     SCRIPT_REF(scTreasureIsleJumpForward)},
    {STEP_CUE_WALKING_INTO(FACING_WEST),
     CUE_FIRST_BOULDER_JUMP + 8,
     FLAG_TREASURE_ISLE_BOULDER_LIFTED(4),
     SCRIPT_REF(scTreasureIsleJumpForward)},
    {STEP_CUE_WALKING_INTO(FACING_EAST),
     CUE_FIRST_BOULDER_JUMP + 9,
     FLAG_TREASURE_ISLE_BOULDER_LIFTED(4),
     SCRIPT_REF(scTreasureIsleJumpForward)},
    {STEP_CUE_WALKING_INTO(FACING_WEST),
     CUE_FIRST_BOULDER_JUMP + 10,
     FLAG_TREASURE_ISLE_BOULDER_LIFTED(5),
     SCRIPT_REF(scTreasureIsleJumpForward)},
    {STEP_CUE_WALKING_INTO(FACING_EAST),
     CUE_FIRST_BOULDER_JUMP + 11,
     FLAG_TREASURE_ISLE_BOULDER_LIFTED(5),
     SCRIPT_REF(scTreasureIsleJumpForward)},
    {GALE_TALK_CUE,
     ACTOR_GALE, CONDITION_ALWAYS,
     SCRIPT_REF(scTreasureIsleFightGale)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_GALE_ROOM_PILLAR, FLAG_TREASURE_ISLE_GALE_ROOM_PILLAR_MOVED,
     SCRIPT_REF(scTreasureIsleSettleMovedPillar)},
    {CUE_PUSHED,
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scTreasureIsleSettleMovedPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_LIFT),
     ACTOR_FIRST_BOULDER, FLAG_TREASURE_ISLE_BOULDER_LIFTED(0),
     SCRIPT_REF(scTreasureIsleLiftSouthRowEastBoulder)},
    {PSYNERGY_ON_ACTOR(ABILITY_LIFT),
     ACTOR_FIRST_BOULDER + 1,
     FLAG_TREASURE_ISLE_BOULDER_LIFTED(1),
     SCRIPT_REF(scTreasureIsleLiftSouthRowMiddleBoulder)},
    {PSYNERGY_ON_ACTOR(ABILITY_LIFT),
     ACTOR_FIRST_BOULDER + 2,
     FLAG_TREASURE_ISLE_BOULDER_LIFTED(2),
     SCRIPT_REF(scTreasureIsleLiftSouthRowWestBoulder)},
    {PSYNERGY_ON_ACTOR(ABILITY_LIFT),
     ACTOR_FIRST_BOULDER + 3,
     FLAG_TREASURE_ISLE_BOULDER_LIFTED(3),
     SCRIPT_REF(scTreasureIsleLiftNorthRowEastBoulder)},
    {PSYNERGY_ON_ACTOR(ABILITY_LIFT),
     ACTOR_FIRST_BOULDER + 4,
     FLAG_TREASURE_ISLE_BOULDER_LIFTED(4),
     SCRIPT_REF(scTreasureIsleLiftNorthRowMiddleBoulder)},
    {PSYNERGY_ON_ACTOR(ABILITY_LIFT),
     ACTOR_FIRST_BOULDER + 5,
     FLAG_TREASURE_ISLE_BOULDER_LIFTED(5),
     SCRIPT_REF(scTreasureIsleLiftNorthRowWestBoulder)},
    {PSYNERGY_ON_ACTOR(ABILITY_LIFT),
     ACTOR_FIRST_BOULDER + 6,
     FLAG_TREASURE_ISLE_BOULDER_LIFTED(6),
     SCRIPT_REF(scTreasureIsleLiftPillarDoorwayBoulder)},
    {PSYNERGY_ON_ACTOR(ABILITY_LIFT),
     ACTOR_LAST_BOULDER, FLAG_TREASURE_ISLE_BOULDER_LIFTED(7),
     SCRIPT_REF(scTreasureIsleLiftChestDoorwayBoulder)},
    {CUE_TABLE_END},
};

static CUE TreasureIsleGuardianCues[] = {
    {CUE_EXIT, 1, CONDITION_ALWAYS, TREASURE_ISLE_GUARDIAN_TREASURE_ISLE_GALE},
    {CUE_EXIT, GUARDIAN_ROOM_DOORWAY, CONDITION_ALWAYS, GUARDIAN_ROOM_DOORWAY},
    {CUE_EXIT,
     STAR_MAGICIAN_CHAMBER_PATH, CONDITION_ALWAYS,
     STAR_MAGICIAN_CHAMBER_PATH},
    {CUE_STEP,
     CUE_BEFORE_STAR_MAGICIAN, FLAG_STAR_MAGICIAN_BEATEN,
     SCRIPT_REF(scTreasureIsleMeetStarMagician)},
    {CUE_TALK,
     ACTOR_VENUS_DJINNI, CONDITION_ALWAYS,
     SCRIPT_REF(scTreasureIsleVenusDjinniJoins)},
    {CUE_TABLE_END},
};

static Sint32 TreasureIsleColorCycleTick = -1;

#undef GALE_TALK_CUE
#undef EFFECT_SET_MODE
#undef EFFECT_SET_SCRIPT
#undef EFFECT_SPRITE_PRIORITY
#undef DRAW_SPIKY_ROCK
#undef RAISE_SPIKY_ROCK_UNLESS_RISEN
