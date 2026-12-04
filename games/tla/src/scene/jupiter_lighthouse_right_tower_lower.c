// The lower rooms of Jupiter Lighthouse's right tower, past its stone archer
// statue. In the big east hall the Jupiter Djinni Whorl waits on a ledge
// (scJupiterLighthouseFightWhorl). Two energy path blocks, one carrying a
// straight piece of the path and one a corner, pushed or Moved into two of the
// three gaps in its floor (scJupiterLighthousePlacePathBlock), light the path
// to new Hover pads and raise a cone-shaped stake; Pound on the stake throws
// the blocks back out of their gaps to try another layout
// (scJupiterLighthouseRaiseBlocksFromGaps), and one layout reaches Whorl. In
// the west hall a third block, pushed into the gap at metatile (8, 12), lights
// the path under six grey blocks, which rise so that Felix can jump across from
// block to block, and the west stake Pounded throws it out again. Down in the
// room of the pit, the stone pillar pushed or Moved one metatile west onto the
// purple button lays the bridge across the pit for good, a shortcut.

// This file declares fdMapGridGetMetatileBehavior its own way, below.
#define OWN_fdMapGridGetMetatileBehavior

#include "field/field_effect.h"
#include "field/field_engine.h"
#include "field/script_inline.h"
#include "game/game.h"
#include "field/call.h"
#include "scene/scene.h"
#include "field/metatile_target.h"
#include "macros.h"
#include "field/actor_script.h"
#include "scene/lighthouse_palettes.h"

void          fdPoundSinkTarget(Uint16 *list, Sint32 mode, Sint32 count);
void          scLightSpritesSetPriority(Uint16 value);

extern Sint16 JupiterLighthouseWestPathMetatiles[][2];

void          scJupiterLighthouseLightWestPath(Sint32 how);
void          scJupiterLighthouseThrowOutBlock(
             Sint32 id, Sint32 x, Sint32 z, Sint32 dx, Sint32 dz);
void scLeaderCenterInMetatile(void);

// Where the first two path blocks lie, each block in each of the east hall's
// three gaps: the block's flag after FLAG_PATH_BLOCK_PLACED(0), and what
// scJupiterLighthouseFindBlockGap returns.
typedef enum PATH_BLOCK_PLACE
{
    STRAIGHT_BLOCK_IN_EAST_GAP,
    CORNER_BLOCK_IN_EAST_GAP,
    STRAIGHT_BLOCK_IN_WEST_GAP,
    CORNER_BLOCK_IN_WEST_GAP,
    STRAIGHT_BLOCK_IN_NORTH_GAP,
    CORNER_BLOCK_IN_NORTH_GAP,
} PATH_BLOCK_PLACE;

// A path block lies in a gap of the east hall, a flag for each PATH_BLOCK_PLACE
// from the first.
#define FLAG_PATH_BLOCK_PLACED_FIRST  0xa10
#define FLAG_PATH_BLOCK_PLACED(place) (FLAG_PATH_BLOCK_PLACED_FIRST + (place))
// The east stake is down in the floor: Pounded, or not yet raised by the two
// blocks both lying in gaps.
#define FLAG_EAST_STAKE_SUNK          0xa16
// The west stake is down in the floor, Pounded; the third block is then out of
// its gap.
#define FLAG_WEST_STAKE_SUNK          0xa17
// The third path block lies in its gap below the west hall's north door.
#define FLAG_THIRD_BLOCK_IN_GAP       0xa1a
// The pillar stands on the button by the pit: the bridge stays across it.
#define FLAG_BUTTON_PILLAR_PLACED     0xa1b
// Set while Felix stands on the button, which holds the bridge across.
#define FLAG_BRIDGE_BUTTON_HELD       FLAG_SCENE_TEMP(0x02)

// The east hall's three gaps, by metatile.
#define EAST_GAP_METATILE_X           35
#define EAST_GAP_METATILE_Z           15
#define WEST_GAP_METATILE_X           31
#define WEST_GAP_METATILE_Z           16
#define NORTH_GAP_METATILE_X          33
#define NORTH_GAP_METATILE_Z          10
// The third block's gap, by metatile.
#define THIRD_GAP_METATILE_X          8
#define THIRD_GAP_METATILE_Z          12
// The button by the pit, by metatile.
#define BUTTON_METATILE_X             8
#define BUTTON_METATILE_Z             37

// The rooms' own metatile behaviors.
typedef enum JUPITER_LIGHTHOUSE_RIGHT_TOWER_LOWER_METATILE_BEHAVIOR
{
    METATILE_BEHAVIOR_BRIDGE_BUTTON = 20,   // The purple button by the pit,
                                            // metatile (8, 37), and the eight
                                            // metatiles round it.
    METATILE_BEHAVIOR_OFF_BRIDGE_BUTTON,
    METATILE_BEHAVIOR_GREY_BLOCK_JUMP = 30, // The west hall's floor among the
                                            // grey blocks, (8, 16) to (15, 20),
                                            // where Felix jumps from block to
                                            // block while they stand raised.
    // The metatiles beside the gaps, each named for the side of the gap it is
    // on: walking into the gap from it pushes a block or jumps across.
    METATILE_BEHAVIOR_EAST_OF_GAP     = 40,
    METATILE_BEHAVIOR_SOUTH_OF_GAP,
    METATILE_BEHAVIOR_WEST_OF_GAP,
    METATILE_BEHAVIOR_NORTH_OF_GAP
} JUPITER_LIGHTHOUSE_RIGHT_TOWER_LOWER_METATILE_BEHAVIOR;

// A gap's floor, 16 pixels below the hall's, where a thrown block starts.
#define GAP_FLOOR_HEIGHT    toFIXED(-16)
// The most ticks the room waits for a block to come down.
#define BLOCK_LANDING_TICKS 30

// The ways between the rooms: stairs down from the west hall's north doorway to
// the east hall's, and back up; a doorway from the east hall's south end into
// the hall of three doorways, and on from that hall's south side into the
// archer statue's room; stairs up from the doorway hall's east doorway to the
// room of the pit, through the pit room's east arch; and from the pit room's
// west arch into the west hall's south end. A way's exit, the metatile that
// takes it and the entrance at its mouth share its number, so the way back is
// the entrance the exit leads to.
typedef enum JUPITER_LIGHTHOUSE_RIGHT_TOWER_LOWER_WAY
{
    WAY_WEST_HALL_DOWN_TO_EAST_HALL = 2,
    WAY_EAST_HALL_UP_TO_WEST_HALL,
    WAY_EAST_HALL_TO_DOORWAY_HALL,
    WAY_DOORWAY_HALL_TO_EAST_HALL,
    WAY_DOORWAY_HALL_TO_ARCHER_ROOM,
    WAY_ARCHER_ROOM_TO_DOORWAY_HALL,
    WAY_DOORWAY_HALL_UP_TO_PIT_ROOM = 9,
    WAY_PIT_ROOM_DOWN_TO_DOORWAY_HALL,
    WAY_PIT_ROOM_TO_WEST_HALL,
    WAY_WEST_HALL_TO_PIT_ROOM
} JUPITER_LIGHTHOUSE_RIGHT_TOWER_LOWER_WAY;

// The path blocks' glows, pictures of FieldPathGlowTiles: the lit channel of a
// straight north-south path piece, of a corner joining north and east, and of a
// straight east-west piece.
enum
{
    GLOW_PATH_NORTH_SOUTH,
    GLOW_PATH_NORTH_EAST,
    GLOW_PATH_EAST_WEST
};

// How the bridge is laid across the pit or the west hall's path lit or
// darkened: at once, as the rooms are set up, or before the player's eyes, the
// bridge with a thud and the grey blocks rising or sinking.
enum
{
    SHOW_AT_ONCE,
    SHOW_GRADUALLY
};

// What Felix walks towards from beside a gap: an empty gap, a block he can
// push, or a gap a block already fills.
enum
{
    AHEAD_EMPTY_GAP,
    AHEAD_BLOCK,
    AHEAD_FILLED_GAP
};

// The right tower's lower rooms' actors, numbering their placement table.
typedef enum JUPITER_LIGHTHOUSE_RIGHT_TOWER_LOWER_ACTOR_ID
{
    ACTOR_ARCHER_STATUE = ACTOR_FIRST_PLACED,
    ACTOR_WEST_STAKE,
    // The six grey blocks; those on the west hall's path rise while it is lit.
    ACTOR_FIRST_GREY_BLOCK,
    ACTOR_LAST_GREY_BLOCK = ACTOR_FIRST_GREY_BLOCK + 5,
    ACTOR_BUTTON_PILLAR,
    ACTOR_EAST_STAKE,
    ACTOR_STRAIGHT_PATH_BLOCK,
    ACTOR_CORNER_PATH_BLOCK,
    ACTOR_THIRD_PATH_BLOCK,
    ACTOR_WHORL
} JUPITER_LIGHTHOUSE_RIGHT_TOWER_LOWER_ACTOR_ID;

extern Sint16                JupiterLighthouseRightTowerLowerPoundTargets[];
extern Sint32                PaletteCyclePausesInScripts;
// The state of the code every Jupiter Lighthouse room's overlay keeps its own
// copy of: a whirlwind's ride (shared/whirlwind_*.c), the palette cycle
// (shared/palette_cycle_step.c), the lit actors' sprites
// (shared/light_sprites_*.c) and the cracked tiles (shared/cracked_tile_*.c).
// These rooms have neither whirlwind nor cracked tile, but their copies of that
// code keep their state here all the same.
Sint32 WhirlwindRiding       BSS_DATA;
Uint16                       PaletteCycleColors[16] BSS_DATA;
// Palette 13's first two colors; it is copied whole, with the unlit colors
// after them.
Uint16                       PaletteCycleUnlitPalette[2] BSS_DATA;
Uint16                       PaletteCycleUnlitColors[14] BSS_DATA;
Sint16 LightSpriteTile       BSS_DATA;
Sint16 LightSpriteCount      BSS_DATA;
Uint32                       LightSpriteActors[16] BSS_DATA;
LIGHT_OAM                    LightSpriteOams[16] BSS_DATA;
Sint16 LightSpritesLarge     BSS_DATA;
Sint16 LightSpritePriority   BSS_DATA;
METATILE_TARGET CrackedTiles BSS_DATA;
void                         scJupiterLighthouseLayBridge(Sint32 how);
void                         scJupiterLighthouseStandBridgeUp(void);
void                         scJupiterLighthouseCheckPillarOnButton(void);

// Felix talks to Whorl on its ledge in the east hall, facing north: the Jupiter
// Djinni fights the party.
void                         scJupiterLighthouseFightWhorl(void)
{
    fdRequestDjinnBattle(ACTOR_WHORL, DJINNI_WHORL);
}

const SCENE_ENTRANCE *scGetEntrances(void)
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

const ACTOR_PLACE *scGetActorPlacements(void)
{
    return ActorPlacements;
}

// The bridge's two panels, standing on end at the pit's sides, swing down to
// lie across it: with a thud and a picture halfway down, or at once.
void scJupiterLighthouseLayBridge(Sint32 how)
{
    if (how == SHOW_GRADUALLY)
    {
        fdScriptPlaySound(SE_IMPACT);
        fdMapGridCopyMetatilesLayered(76, 42, 4, 3, 76, 35);
        slSynch(6);
    }
    fdMapGridCopyMetatilesLayered(81, 42, 4, 3, 76, 35);
    fdMapGridCopyMetatileAttributes(12, 41, 4, 1, 12, 35);
}

// The bridge's two panels swing back up on end with a heavy thud.
void scJupiterLighthouseStandBridgeUp(void)
{
    fdScriptPlaySound(SE_HEAVY_IMPACT);
    fdMapGridCopyMetatilesLayered(76, 42, 4, 3, 76, 35);
    slSynch(6);
    fdMapGridCopyMetatilesLayered(71, 42, 4, 3, 76, 35);
    fdMapGridCopyMetatileAttributes(12, 36, 4, 1, 12, 35);
}

// Lays the bridge across the pit for good once the pillar stands on the button.
void scJupiterLighthouseCheckPillarOnButton(void)
{
    ACTOR *actor = fdActorGet(ACTOR_BUTTON_PILLAR);

    if (!fdScriptGetFlag(FLAG_BUTTON_PILLAR_PLACED)
        && FIELD_METATILE(actor->x.fixed) == BUTTON_METATILE_X
        && FIELD_METATILE(actor->z.fixed) == BUTTON_METATILE_Z)
    {
        fdScriptSetFlag(FLAG_BUTTON_PILLAR_PLACED);
        scJupiterLighthouseLayBridge(SHOW_GRADUALLY);
    }
}

// Felix steps onto the purple button by the pit, metatile (8, 37): the bridge's
// panels swing down across the pit with a thud, and stay while he stands there.
void scJupiterLighthouseStepOnButton(void)
{
    if (!fdScriptGetFlag(FLAG_BRIDGE_BUTTON_HELD))
    {
        fdScriptSetFlag(FLAG_BRIDGE_BUTTON_HELD);
        scJupiterLighthouseLayBridge(SHOW_GRADUALLY);
    }
}

// Felix steps off the purple button by the pit: the bridge's panels swing back
// up on end with a heavy thud. If the stone pillar has just been pushed onto
// the button, the bridge stays across the pit for good instead.
void scJupiterLighthouseStepOffButton(void)
{
    if (fdScriptGetFlag(FLAG_BRIDGE_BUTTON_HELD) == 1)
    {
        fdScriptClearFlag(FLAG_BRIDGE_BUTTON_HELD);
        scJupiterLighthouseStandBridgeUp();
    }
    scJupiterLighthouseCheckPillarOnButton();
}

// The stone pillar beside the purple button by the pit, Moved one metatile west
// onto the button at metatile (8, 37), holds the bridge across the pit for
// good, a shortcut back through the tower. Moved anywhere else, it does
// nothing.
void scJupiterLighthouseMoveButtonPillar(void)
{
    slSynch(10);
    scJupiterLighthouseCheckPillarOnButton();
}

// Marks the gap the first two blocks have just come to rest in; returns where
// the block lies, or -1 for no gap.
Sint32 scJupiterLighthouseFindBlockGap(void)
{
    Sint32 x, z, place;
    ACTOR *corner;
    ACTOR *straight;

    straight = fdActorGet(ACTOR_STRAIGHT_PATH_BLOCK);
    corner   = fdActorGet(ACTOR_CORNER_PATH_BLOCK);
    place    = -1;
    x        = FIELD_METATILE(straight->x.fixed);
    z        = FIELD_METATILE(straight->z.fixed);
    if (x == EAST_GAP_METATILE_X && z == EAST_GAP_METATILE_Z
        && !fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_EAST_GAP)))
    {
        fdScriptSetFlag(FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_EAST_GAP));
        place = STRAIGHT_BLOCK_IN_EAST_GAP;
    }
    if (x == WEST_GAP_METATILE_X && z == WEST_GAP_METATILE_Z
        && !fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_WEST_GAP)))
    {
        fdScriptSetFlag(FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_WEST_GAP));
        place = STRAIGHT_BLOCK_IN_WEST_GAP;
    }
    if (x == NORTH_GAP_METATILE_X && z == NORTH_GAP_METATILE_Z
        && !fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_NORTH_GAP)))
    {
        fdScriptSetFlag(FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_NORTH_GAP));
        place = STRAIGHT_BLOCK_IN_NORTH_GAP;
    }
    x = FIELD_METATILE(corner->x.fixed);
    z = FIELD_METATILE(corner->z.fixed);
    if (x == EAST_GAP_METATILE_X && z == EAST_GAP_METATILE_Z
        && !fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_EAST_GAP)))
    {
        fdScriptSetFlag(FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_EAST_GAP));
        place = CORNER_BLOCK_IN_EAST_GAP;
    }
    if (x == WEST_GAP_METATILE_X && z == WEST_GAP_METATILE_Z
        && !fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_WEST_GAP)))
    {
        fdScriptSetFlag(FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_WEST_GAP));
        place = CORNER_BLOCK_IN_WEST_GAP;
    }
    if (x == NORTH_GAP_METATILE_X && z == NORTH_GAP_METATILE_Z
        && !fdScriptGetFlag(
            FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_NORTH_GAP)))
    {
        fdScriptSetFlag(FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_NORTH_GAP));
        place = CORNER_BLOCK_IN_NORTH_GAP;
    }
    return place;
}

// How many of the first two blocks lie in gaps.
Sint32 scJupiterLighthouseCountBlocksInGaps(void)
{
    Sint32 count = 0;

    if (fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_EAST_GAP))
        || fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_WEST_GAP))
        || fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_NORTH_GAP)))
        count = 1;
    if (fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_EAST_GAP))
        || fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_WEST_GAP))
        || fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_NORTH_GAP)))
        count++;
    return count;
}

// Draws the east hall's floor for the blocks that lie in gaps: each filled gap,
// the path lit between them, and the Hover tiles that path reaches.
void scJupiterLighthouseDrawBlocksInGaps(void)
{
    // Every gap empty, two height steps deep, and no Hover tile.
    fdMapGridCopyMetatilesLayered(94, 60, 9, 8, 94, 10);
    Call4((void (*)())fdMapGridSetMetatileHeight,
          toFIXED(560),
          toFIXED(240),
          MAPGRID_LAYER_GROUND,
          -2);
    Call4((void (*)())fdMapGridSetMetatileHeight,
          toFIXED(496),
          toFIXED(256),
          MAPGRID_LAYER_GROUND,
          -2);
    Call4((void (*)())fdMapGridSetMetatileHeight,
          toFIXED(528),
          toFIXED(160),
          MAPGRID_LAYER_GROUND,
          -2);
    scFieldMapGridSetMetatileBehavior(toFIXED(608),
                                      toFIXED(160),
                                      MAPGRID_LAYER_OVERHEAD,
                                      METATILE_BEHAVIOR_NORMAL);
    scFieldMapGridSetMetatileBehavior(toFIXED(496),
                                      toFIXED(160),
                                      MAPGRID_LAYER_OVERHEAD,
                                      METATILE_BEHAVIOR_NORMAL);
    scFieldMapGridSetMetatileBehavior(toFIXED(496),
                                      toFIXED(224),
                                      MAPGRID_LAYER_OVERHEAD,
                                      METATILE_BEHAVIOR_NORMAL);
    if (fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_EAST_GAP))
        || fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_EAST_GAP)))
        fdMapGridSetMetatileHeight(
            toFIXED(560), toFIXED(240), MAPGRID_LAYER_GROUND, 0);
    if (fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_WEST_GAP))
        || fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_WEST_GAP)))
        fdMapGridSetMetatileHeight(
            toFIXED(496), toFIXED(256), MAPGRID_LAYER_GROUND, 0);
    if (fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_NORTH_GAP))
        || fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_NORTH_GAP)))
        fdMapGridSetMetatileHeight(
            toFIXED(528), toFIXED(160), MAPGRID_LAYER_GROUND, 0);
    // The straight block in the east gap carries the light from the hall's east
    // side west along its south end: the corner block in the west gap turns it
    // north to a Hover pad at metatile (31, 14), and in the north gap it only
    // shows filled.
    if (fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_EAST_GAP)))
    {
        fdMapGridCopyMetatilesLayered(96, 56, 7, 2, 96, 15);
        fdMapGridCopyMetatilesLayered(111, 51, 1, 1, 99, 15);
        if (fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_WEST_GAP)))
        {
            fdMapGridCopyMetatilesLayered(105, 51, 1, 3, 95, 14);
            scFieldMapGridSetMetatileBehavior(toFIXED(496),
                                              toFIXED(224),
                                              MAPGRID_LAYER_OVERHEAD,
                                              METATILE_BEHAVIOR_HOVER);
        }
        if (fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_NORTH_GAP)))
            fdMapGridCopyMetatilesLayered(111, 53, 1, 1, 97, 10);
    }
    // The corner block in the east gap turns the light north to a Hover pad at
    // metatile (38, 10), and the straight block in the north gap carries it on
    // west to a second pad at (31, 10); in the west gap it only shows filled.
    else if (fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_EAST_GAP)))
    {
        fdMapGridCopyMetatilesLayered(98, 51, 5, 1, 98, 10);
        fdMapGridCopyMetatilesLayered(99, 52, 4, 5, 99, 11);
        scFieldMapGridSetMetatileBehavior(toFIXED(608),
                                          toFIXED(160),
                                          MAPGRID_LAYER_OVERHEAD,
                                          METATILE_BEHAVIOR_HOVER);
        if (fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_WEST_GAP)))
            fdMapGridCopyMetatilesLayered(106, 53, 1, 1, 95, 16);
        if (fdScriptGetFlag(
                FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_NORTH_GAP)))
        {
            fdMapGridCopyMetatilesLayered(109, 51, 3, 1, 95, 10);
            scFieldMapGridSetMetatileBehavior(toFIXED(496),
                                              toFIXED(160),
                                              MAPGRID_LAYER_OVERHEAD,
                                              METATILE_BEHAVIOR_HOVER);
        }
    }
    // With the east gap empty no light reaches the others: a block there only
    // shows filled.
    else
    {
        if (fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_WEST_GAP)))
            fdMapGridCopyMetatilesLayered(106, 53, 1, 1, 95, 16);
        if (fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_WEST_GAP)))
            fdMapGridCopyMetatilesLayered(107, 53, 1, 1, 95, 16);
        if (fdScriptGetFlag(
                FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_NORTH_GAP)))
            fdMapGridCopyMetatilesLayered(111, 52, 1, 1, 97, 10);
        if (fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_NORTH_GAP)))
            fdMapGridCopyMetatilesLayered(111, 53, 1, 1, 97, 10);
    }
}

// Whether the actor stands on one of the metatiles of the west hall's path.
Bool scJupiterLighthouseIsOnWestPath(ACTOR *actor)
{
    Sint32 i;

    for (i = 0; JupiterLighthouseWestPathMetatiles[i][0] != -1; i++)
    {
        if (JupiterLighthouseWestPathMetatiles[i][0]
                == FIELD_METATILE(actor->x.fixed)
            && JupiterLighthouseWestPathMetatiles[i][1]
                   == FIELD_METATILE(actor->z.fixed))
            return TRUE;
    }
    return FALSE;
}

// Lights or darkens the west hall's path as the third block lies in its gap or
// not, raising the grey blocks that stand on it or letting them down.
void scJupiterLighthouseLightWestPath(Sint32 how)
{
    ACTOR *actor;
    Sint32 i, frame;

    if (!fdScriptGetFlag(FLAG_THIRD_BLOCK_IN_GAP))
    {
        fdMapGridCopyMetatilesLayered(80, 46, 1, 7, 72, 9);
        fdMapGridCopyMetatilesLayered(80, 53, 8, 5, 72, 16);
        fdMapGridCopyMetatilesLayered(78, 47, 1, 1, 8, 74);
        fdMapGridSetMetatileHeight(
            toFIXED(128), toFIXED(192), MAPGRID_LAYER_GROUND, 4);
        if (how == SHOW_GRADUALLY)
        {
            for (frame = 0; frame <= 15; frame++)
            {
                for (i = 0; i <= 5; i++)
                {
                    actor = fdActorGet(ACTOR_FIRST_GREY_BLOCK + i);
                    if (scJupiterLighthouseIsOnWestPath(actor))
                    {
                        actor->motionFlags  = 0;
                        actor->y.fixed     -= toFIXED(2);
                    }
                }
                slSynch(1);
            }
        }
        i = 0;
        do
        {
            actor              = fdActorGet(ACTOR_FIRST_GREY_BLOCK + i);
            actor->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
            i++;
            actor->y.fixed = actor->groundHeight;
        } while (i <= 5);
    }
    else
    {
        fdMapGridCopyMetatilesLayered(72, 46, 1, 7, 72, 9);
        fdMapGridCopyMetatilesLayered(72, 53, 8, 5, 72, 16);
        fdMapGridCopyMetatilesLayered(70, 47, 1, 1, 8, 74);
        fdMapGridSetMetatileHeight(
            toFIXED(128), toFIXED(192), MAPGRID_LAYER_GROUND, 6);
        scFieldActorStop(MainRoutineStateWork.leaderActorId);
        fdActorSetPos(ACTOR_THIRD_PATH_BLOCK, 0, 0);
        if (how == SHOW_GRADUALLY)
        {
            for (frame = 0; frame <= 15; frame++)
            {
                for (i = 0; i <= 5; i++)
                {
                    actor = fdActorGet(ACTOR_FIRST_GREY_BLOCK + i);
                    if (scJupiterLighthouseIsOnWestPath(actor))
                    {
                        actor->motionFlags  = 0;
                        actor->y.fixed     += toFIXED(2);
                    }
                }
                slSynch(1);
            }
        }
        for (i = 0; i <= 5; i++)
        {
            actor = fdActorGet(ACTOR_FIRST_GREY_BLOCK + i);
            if (scJupiterLighthouseIsOnWestPath(actor))
            {
                actor->motionFlags = ACTOR_FLOATS;
                actor->y.fixed     = toFIXED(65) / 2;
            }
        }
    }
}

// Nothing visible happens as Felix starts to push or Move an energy path block.
// When it is the west hall's block, the metatile it leaves becomes plain floor
// again, no longer a step to jump onto.
void scJupiterLighthouseLiftPathBlock(Sint32 unused, Sint32 id)
{
    ACTOR *actor = fdActorGet(id);

    if (id == ACTOR_THIRD_PATH_BLOCK)
    {
        fdMapGridSetMetatileHeight(
            actor->x.fixed, actor->z.fixed, MAPGRID_LAYER_GROUND, 6);
        fdMapGridClearAttributeBBitsAt(actor->x.fixed,
                                       actor->z.fixed,
                                       MAPGRID_LAYER_GROUND,
                                       MAP_METATILE_JUMP);
    }
}

Sint32 fdMapGetTerrainHeight(Sint32 layer, Sint32 x, Sint32 z);

// An energy path block, pushed or Moved, comes to rest, landing with a thump if
// it dropped off a ledge. In one of the east hall's three gaps, (35, 15), (31,
// 16) or (33, 10), it sinks in and lights the path through it, with a sound
// where the lit path reaches it; once both blocks lie in gaps, the camera turns
// to the cone-shaped stake as it rises. The west hall's block, in its gap at
// metatile (8, 12), lights the path under the grey blocks and raises the west
// stake. Set down anywhere else, the west hall's block stands as a step Felix
// can jump onto.
void   scJupiterLighthousePlacePathBlock(Sint32 unused, Sint32 id)
{
    ACTOR *actor = fdActorGetById(id);
    Sint32 place;
    Sint32 i;

    if (actor->groundHeight
        != fdMapGetTerrainHeight(actor->layer, actor->x.fixed, actor->z.fixed))
    {
        actor->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
        slSynch(2);
        i = 0;
        if (actor->y.fixed > actor->groundHeight || actor->velocityY != 0)
        {
            do
            {
                slSynch(1);
                i++;
                if (i >= BLOCK_LANDING_TICKS)
                    break;
            } while (actor->y.fixed > actor->groundHeight
                     || actor->velocityY != 0);
        }
        fdScriptPlaySound(SE_THUMP);
        actor->motionFlags = 0;
    }
    if (id == ACTOR_STRAIGHT_PATH_BLOCK || id == ACTOR_CORNER_PATH_BLOCK)
    {
        place = scJupiterLighthouseFindBlockGap();
        if (place == -1)
            return;
        fdActorSetSpriteFlags(fdActorGetById(id), 0);
        fdScriptWait(30);
        scJupiterLighthouseDrawBlocksInGaps();
        // A sound as the lit path reaches the block.
        if (place == STRAIGHT_BLOCK_IN_EAST_GAP)
            fdScriptPlaySound(SE_MAP_TRANSITION);
        if (place == CORNER_BLOCK_IN_EAST_GAP)
            fdScriptPlaySound(SE_MAP_TRANSITION);
        if (place == CORNER_BLOCK_IN_WEST_GAP
            && fdScriptGetFlag(
                FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_EAST_GAP)))
            fdScriptPlaySound(SE_MAP_TRANSITION);
        if (place == STRAIGHT_BLOCK_IN_NORTH_GAP
            && fdScriptGetFlag(
                FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_EAST_GAP)))
            fdScriptPlaySound(SE_MAP_TRANSITION);
        // The block is drawn into the floor now, its actor put away.
        fdActorStop(MainRoutineStateWork.leaderActorId);
        fdActorSetPos(id, 0, 0);
        if (scJupiterLighthouseCountBlocksInGaps() != 2
            || !fdScriptGetFlag(FLAG_EAST_STAKE_SUNK))
            return;
        actor = fdActorGetById(ACTOR_EAST_STAKE);
        fdScriptClearFlag(FLAG_EAST_STAKE_SUNK);
        fdScriptWait(10);
        fdScriptStart();
        scFieldScriptEndLastingPsynergy(0);
        fdCameraMoveTo(664, CAMERA_KEEP, 136, 1);
        fdCameraWaitForArrival();
        fdScriptWait(20);
        fdScriptPlaySound(SE_LIGHT_APPEAR);
        fdActorSelectAnimation(actor, 3);
        actor->priorityFlags &= ~ACTOR_PRIORITY_UNDERFOOT;
        scFieldMapGridSetMetatileBehavior(actor->x.fixed,
                                          actor->z.fixed,
                                          actor->layer,
                                          METATILE_BEHAVIOR_WALL);
        fdScriptWait(30);
        scScriptCameraFollowActor(MainRoutineStateWork.leaderActorId, 1);
        fdCameraWaitForArrival();
        fdScriptEnd();
        return;
    }
    if (id != ACTOR_THIRD_PATH_BLOCK)
        return;
    if (FIELD_METATILE(actor->x.fixed) == THIRD_GAP_METATILE_X
        && FIELD_METATILE(actor->z.fixed) == THIRD_GAP_METATILE_Z)
    {
        fdScriptSetFlag(FLAG_THIRD_BLOCK_IN_GAP);
        fdActorSetSpriteFlags(fdActorGetById(ACTOR_THIRD_PATH_BLOCK), 0);
        fdScriptWait(30);
        fdScriptPlaySound(SE_MAP_TRANSITION);
        scJupiterLighthouseLightWestPath(SHOW_GRADUALLY);
        if (!fdScriptGetFlag(FLAG_WEST_STAKE_SUNK))
            return;
        actor = fdActorGetById(ACTOR_WEST_STAKE);
        fdScriptClearFlag(FLAG_WEST_STAKE_SUNK);
        fdScriptWait(20);
        fdScriptPlaySound(SE_LIGHT_APPEAR);
        fdActorSelectAnimation(actor, 3);
        actor->priorityFlags &= ~ACTOR_PRIORITY_UNDERFOOT;
        scFieldMapGridSetMetatileBehavior(actor->x.fixed,
                                          actor->z.fixed,
                                          actor->layer,
                                          METATILE_BEHAVIOR_WALL);
    }
    else
    {
        fdMapGridSetMetatileHeight(
            actor->x.fixed, actor->z.fixed, MAPGRID_LAYER_GROUND, 8);
        fdMapGridSetMetatileAttributeBitsAt(actor->x.fixed,
                                            actor->z.fixed,
                                            MAPGRID_LAYER_GROUND,
                                            MAP_METATILE_JUMP);
    }
}

// Nothing visible happens as Felix starts to cast Pound on the east hall's
// stake; whatever the hall was still doing is settled first
// (`fdScriptEndLastingPsynergy`).
void scJupiterLighthouseStartPound(void)
{
    fdScriptEndLastingPsynergy(0);
}

// Pound hammers the cone-shaped stake in the east or the west hall down into
// the floor.
void scJupiterLighthouseSinkPoundTarget(Sint32 stage, Sint32 tick)
{
    fdPoundSinkTarget(
        JupiterLighthouseRightTowerLowerPoundTargets, stage, tick);
}

// Throws a block up out of its gap at metatile (x, z) to land beside it.
void scJupiterLighthouseThrowOutBlock(
    Sint32 id, Sint32 x, Sint32 z, Sint32 dx, Sint32 dz)
{
    ACTOR *actor = fdActorGet(id);

    fdActorSetPosFX(id, FIELD_METATILE_CENTER(x), FIELD_METATILE_CENTER(z));
    actor->motionFlags  = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    actor->groundHeight = GAP_FLOOR_HEIGHT;
    actor->y.fixed      = GAP_FLOOR_HEIGHT;
    actor->velocityY    = toFIXED(8);
    fdActorSetSpeed(id, 1.6);
    fdActorSetDestinationOffset(id, dx, dz);
    fdScriptPlaySound(SE_WHIRLWIND);
}

// Once Pound has hammered the east hall's stake down, the camera turns to the
// gaps and the two energy path blocks fly up out of them with a rush of wind,
// each landing on the floor beside its gap, and the path goes dark.
void scJupiterLighthouseRaiseBlocksFromGaps(void)
{
    ACTOR *actor;
    Sint32 i;

    if (fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_EAST_GAP))
            + fdScriptGetFlag(
                FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_WEST_GAP))
            + fdScriptGetFlag(
                FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_NORTH_GAP))
            + fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_EAST_GAP))
            + fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_WEST_GAP))
            + fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_NORTH_GAP))
        == 0)
        return;
    fdCameraMoveTo(592, CAMERA_KEEP, 248, 1);
    fdCameraWaitForArrival();
    scFieldScriptWait(10);
    if (fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_EAST_GAP)))
        scJupiterLighthouseThrowOutBlock(ACTOR_STRAIGHT_PATH_BLOCK,
                                         EAST_GAP_METATILE_X,
                                         EAST_GAP_METATILE_Z,
                                         -16,
                                         0);
    if (fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_EAST_GAP)))
        scJupiterLighthouseThrowOutBlock(ACTOR_CORNER_PATH_BLOCK,
                                         EAST_GAP_METATILE_X,
                                         EAST_GAP_METATILE_Z,
                                         -16,
                                         0);
    if (fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_WEST_GAP)))
        scJupiterLighthouseThrowOutBlock(ACTOR_STRAIGHT_PATH_BLOCK,
                                         WEST_GAP_METATILE_X,
                                         WEST_GAP_METATILE_Z,
                                         16,
                                         0);
    if (fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_WEST_GAP)))
        scJupiterLighthouseThrowOutBlock(ACTOR_CORNER_PATH_BLOCK,
                                         WEST_GAP_METATILE_X,
                                         WEST_GAP_METATILE_Z,
                                         16,
                                         0);
    if (fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_NORTH_GAP)))
        scJupiterLighthouseThrowOutBlock(ACTOR_STRAIGHT_PATH_BLOCK,
                                         NORTH_GAP_METATILE_X,
                                         NORTH_GAP_METATILE_Z,
                                         -16,
                                         0);
    if (fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_NORTH_GAP)))
        scJupiterLighthouseThrowOutBlock(ACTOR_CORNER_PATH_BLOCK,
                                         NORTH_GAP_METATILE_X,
                                         NORTH_GAP_METATILE_Z,
                                         -16,
                                         0);
    fdScriptClearFlag(FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_EAST_GAP));
    fdScriptClearFlag(FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_EAST_GAP));
    fdScriptClearFlag(FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_WEST_GAP));
    fdScriptClearFlag(FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_WEST_GAP));
    fdScriptClearFlag(FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_NORTH_GAP));
    fdScriptClearFlag(FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_NORTH_GAP));
    scJupiterLighthouseDrawBlocksInGaps();
    slSynch(2);
    actor = fdActorGet(ACTOR_STRAIGHT_PATH_BLOCK);
    i     = 0;
    if (actor->y.fixed > actor->groundHeight || actor->velocityY != 0)
    {
        do
        {
            slSynch(1);
            i++;
            if (i >= BLOCK_LANDING_TICKS)
                break;
        } while (actor->y.fixed > actor->groundHeight || actor->velocityY != 0);
    }
    actor->motionFlags = 0;
    actor              = fdActorGet(ACTOR_CORNER_PATH_BLOCK);
    i                  = 0;
    if (actor->y.fixed > actor->groundHeight || actor->velocityY != 0)
    {
        do
        {
            slSynch(1);
            i++;
            if (i >= BLOCK_LANDING_TICKS)
                break;
        } while (actor->y.fixed > actor->groundHeight || actor->velocityY != 0);
    }
    actor->motionFlags = 0;
    scFieldScriptWait(30);
    scScriptCameraFollowActor(MainRoutineStateWork.leaderActorId, 1);
    fdCameraWaitForArrival();
}

// Once Pound has hammered the west hall's stake down, its energy path block
// flies up out of its gap at metatile (8, 12) and lands beside it, and the path
// under the grey blocks goes dark, letting them down.
void scJupiterLighthouseRaiseThirdBlockFromGap(void)
{
    ACTOR *actor;
    Sint32 i;

    if (fdScriptGetFlag(FLAG_THIRD_BLOCK_IN_GAP))
        scJupiterLighthouseThrowOutBlock(ACTOR_THIRD_PATH_BLOCK,
                                         THIRD_GAP_METATILE_X,
                                         THIRD_GAP_METATILE_Z,
                                         16,
                                         0);
    fdScriptClearFlag(FLAG_THIRD_BLOCK_IN_GAP);
    scJupiterLighthouseLightWestPath(SHOW_GRADUALLY);
    slSynch(2);
    actor = fdActorGet(ACTOR_THIRD_PATH_BLOCK);
    for (i = 0; i < BLOCK_LANDING_TICKS; i++)
    {
        if (actor->y.fixed <= actor->groundHeight && actor->velocityY == 0)
            break;
        slSynch(1);
    }
    actor->motionFlags = 0;
}

// Felix walks towards a gap from a metatile beside it, in the east hall or
// round the west hall's gap: a block in front of him he pushes; an empty gap he
// jumps across, where there is floor to land on; over a gap a block fills, he
// walks on.
void scJupiterLighthouseJumpOrPushBlock(void)
{
    ACTOR *leader   = fdActorGet(MainRoutineStateWork.leaderActorId);
    ACTOR *straight = fdActorGet(ACTOR_STRAIGHT_PATH_BLOCK);
    ACTOR *corner   = fdActorGet(ACTOR_CORNER_PATH_BLOCK);
    FIXED  pos[3];
    Sint32 found = AHEAD_EMPTY_GAP;
    Sint32 x;
    Sint32 z;
    Sint32 facing;

    facing = (leader->facing + DEGtoANG(45)) & TRIG_TURN * 3 / 4;
    pos[0] = leader->x.fixed;
    pos[1] = leader->y.fixed;
    pos[2] = leader->z.fixed;
    scFieldVectorAddPolarOffset(16, facing, pos);
    x = FIELD_METATILE(pos[0]);
    z = FIELD_METATILE(pos[2]);
    if (straight->y.fixed == 0 && x == FIELD_METATILE(straight->x.fixed)
        && z == FIELD_METATILE(straight->z.fixed))
        found = AHEAD_BLOCK;
    if (corner->y.fixed == 0 && x == FIELD_METATILE(corner->x.fixed)
        && z == FIELD_METATILE(corner->z.fixed))
        found = AHEAD_BLOCK;
    if (found == AHEAD_EMPTY_GAP)
    {
        if (x == EAST_GAP_METATILE_X && z == EAST_GAP_METATILE_Z
            && (fdScriptGetFlag(
                    FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_EAST_GAP))
                || fdScriptGetFlag(
                    FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_EAST_GAP))))
            found = AHEAD_FILLED_GAP;
        if (x == WEST_GAP_METATILE_X && z == WEST_GAP_METATILE_Z
            && (fdScriptGetFlag(
                    FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_WEST_GAP))
                || fdScriptGetFlag(
                    FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_WEST_GAP))))
            found = AHEAD_FILLED_GAP;
        if (x == NORTH_GAP_METATILE_X && z == NORTH_GAP_METATILE_Z
            && (fdScriptGetFlag(
                    FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_NORTH_GAP))
                || fdScriptGetFlag(
                    FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_NORTH_GAP))))
            found = AHEAD_FILLED_GAP;
        if (found == AHEAD_EMPTY_GAP)
        {
            fdTryJumpForward();
            return;
        }
    }
    if (found == AHEAD_BLOCK)
        fdLeaderPushObjectAhead();
}

// Felix walks among the raised grey blocks in the west hall, between metatiles
// (8, 16) and (15, 20), while its path is lit: he jumps forward onto the next
// block, where there is one to land on.
void scJupiterLighthouseJumpForward(void)
{
    fdTryJumpForward();
}

const CUE *scGetCues(void)
{
    return SceneCues;
}

void   scActorsSetMetatilesOpen(const Uint16 *list);
void   scLightSpritesInitPathGlows(void);
void   scLightSpritesAddCounted(Sint32 id, Sint32 frame);

// Sets up the rooms as the party enters: the archer statue at three quarters of
// its size, the stakes and the bridge as their flags leave them, the blocks'
// glow, and the grey blocks as platforms. Returns 0.
Sint32 scInit(void)
{
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
    // In the east hall the leader is drawn by the metatiles under him, never
    // hidden behind the rises in front.
    if (MainRoutineStateWork.entrance >= WAY_EAST_HALL_UP_TO_WEST_HALL
        && MainRoutineStateWork.entrance <= WAY_EAST_HALL_TO_DOORWAY_HALL)
        fdActorGet(MainRoutineStateWork.leaderActorId)->priorityFlags |=
            ACTOR_PRIORITY_IGNORES_RISES;
    fdActorGet(ACTOR_ARCHER_STATUE)->scaleX = toFIXED(3) / 4;
    fdActorGet(ACTOR_ARCHER_STATUE)->scaleY = toFIXED(3) / 4;
    scActorsSetMetatilesOpen(
        (const Uint16 *)JupiterLighthouseRightTowerLowerPoundTargets);
    if (fdScriptGetFlag(FLAG_BUTTON_PILLAR_PLACED))
    {
        fdActorSetPos(ACTOR_BUTTON_PILLAR, 136, 600);
        scJupiterLighthouseLayBridge(SHOW_AT_ONCE);
    }
    if (fdScriptGetFlag(FLAG_BRIDGE_BUTTON_HELD))
    {
        scJupiterLighthouseLayBridge(SHOW_AT_ONCE);
    }
    scLightSpritesInitPathGlows();
    scLightSpritesSetPriority(2);
    scLightSpritesAddCounted(ACTOR_STRAIGHT_PATH_BLOCK, GLOW_PATH_EAST_WEST);
    scLightSpritesAddCounted(ACTOR_CORNER_PATH_BLOCK, GLOW_PATH_NORTH_EAST);
    scLightSpritesAddCounted(ACTOR_THIRD_PATH_BLOCK, GLOW_PATH_NORTH_SOUTH);
    if (fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_EAST_GAP))
        || fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_WEST_GAP))
        || fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_NORTH_GAP)))
        fdActorSetPos(ACTOR_STRAIGHT_PATH_BLOCK, 0, 0);
    if (fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_EAST_GAP))
        || fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_WEST_GAP))
        || fdScriptGetFlag(FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_NORTH_GAP)))
        fdActorSetPos(ACTOR_CORNER_PATH_BLOCK, 0, 0);
    fdActorGet(MainRoutineStateWork.leaderActorId)->priorityFlags |=
        ACTOR_PRIORITY_WALKS_ON_PLATFORMS;
    fdActorGet(ACTOR_FIRST_GREY_BLOCK)->priorityFlags |=
        ACTOR_PRIORITY_PLATFORM;
    fdActorGet(ACTOR_FIRST_GREY_BLOCK + 1)->priorityFlags |=
        ACTOR_PRIORITY_PLATFORM;
    fdActorGet(ACTOR_FIRST_GREY_BLOCK + 2)->priorityFlags |=
        ACTOR_PRIORITY_PLATFORM;
    fdActorGet(ACTOR_FIRST_GREY_BLOCK + 3)->priorityFlags |=
        ACTOR_PRIORITY_PLATFORM;
    fdActorGet(ACTOR_FIRST_GREY_BLOCK + 4)->priorityFlags |=
        ACTOR_PRIORITY_PLATFORM;
    fdActorGet(ACTOR_LAST_GREY_BLOCK)->priorityFlags |= ACTOR_PRIORITY_PLATFORM;
    return 0;
}

// Lays out the blocks as the map is drawn: the first two stay in their gaps
// only when both lie in them or the party comes back to where it left, the
// third lies in its gap while the west stake stands, and the floor and the west
// hall's path follow. Returns 0.
Sint32 scPrepareMap(void)
{
    ACTOR *actor;
    Sint32 height;

    scSetArrivalFlags(0);
    scJupiterLighthouseLoadPalettes(LIGHTHOUSE_PALETTES_LIT);
    // Arriving from the room of the pit, the grey blocks stand afresh on six of
    // the west hall's path metatiles.
    if (MainRoutineStateWork.entrance == WAY_WEST_HALL_TO_PIT_ROOM)
    {
        fdActorSetPos(ACTOR_FIRST_GREY_BLOCK, 168, 264);
        fdActorSetPos(ACTOR_FIRST_GREY_BLOCK + 1, 200, 264);
        fdActorSetPos(ACTOR_FIRST_GREY_BLOCK + 2, 232, 264);
        fdActorSetPos(ACTOR_FIRST_GREY_BLOCK + 3, 168, 296);
        fdActorSetPos(ACTOR_FIRST_GREY_BLOCK + 4, 136, 328);
        fdActorSetPos(ACTOR_LAST_GREY_BLOCK, 168, 328);
    }
    if (!fdScriptGetFlag(FLAG_KEEP_PARTY_POSITION)
        && scJupiterLighthouseCountBlocksInGaps() != 2)
    {
        fdScriptClearFlag(FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_EAST_GAP));
        fdScriptClearFlag(FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_WEST_GAP));
        fdScriptClearFlag(FLAG_PATH_BLOCK_PLACED(STRAIGHT_BLOCK_IN_NORTH_GAP));
        fdScriptClearFlag(FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_EAST_GAP));
        fdScriptClearFlag(FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_WEST_GAP));
        fdScriptClearFlag(FLAG_PATH_BLOCK_PLACED(CORNER_BLOCK_IN_NORTH_GAP));
    }
    if (scJupiterLighthouseCountBlocksInGaps() == 2)
        fdScriptClearFlag(FLAG_EAST_STAKE_SUNK);
    else
        fdScriptSetFlag(FLAG_EAST_STAKE_SUNK);
    if (fdScriptGetFlag(FLAG_WEST_STAKE_SUNK))
        fdScriptClearFlag(FLAG_THIRD_BLOCK_IN_GAP);
    else
        fdScriptSetFlag(FLAG_THIRD_BLOCK_IN_GAP);
    fdActorGet(ACTOR_STRAIGHT_PATH_BLOCK)->motionFlags = 0;
    fdActorGet(ACTOR_CORNER_PATH_BLOCK)->motionFlags   = 0;
    fdActorGet(ACTOR_THIRD_PATH_BLOCK)->motionFlags    = 0;
    scJupiterLighthouseDrawBlocksInGaps();
    if (!fdScriptGetFlag(FLAG_THIRD_BLOCK_IN_GAP))
    {
        actor  = fdActorGet(ACTOR_THIRD_PATH_BLOCK);
        height = fdMapGridGetMetatileHeight(
            actor->x.fixed, actor->z.fixed, MAPGRID_LAYER_GROUND);
        fdMapGridSetMetatileHeight(
            actor->x.fixed, actor->z.fixed, MAPGRID_LAYER_GROUND, height + 2);
        fdMapGridSetMetatileAttributeBitsAt(actor->x.fixed,
                                            actor->z.fixed,
                                            MAPGRID_LAYER_GROUND,
                                            MAP_METATILE_JUMP);
    }
    scJupiterLighthouseLightWestPath(SHOW_AT_ONCE);
    return 0;
}

#include "shared/scene_set_arrival_flags.c"

#include "shared/palette_cycle_set_pauses_in_scripts.c"

extern Sint32      PaletteCycleTick;

// Restarts the palette cycle at the given tick.
static inline void scPaletteCycleSetTick(Sint32 value)
{
    PaletteCycleTick = value;
}

#include "shared/palette_cycle_step.c"
#include "shared/jupiter_lighthouse_load_palettes.c"
#include "shared/actor_raise_from_metatile.c"
#include "shared/whirlwind_carry_leader.c"
#include "shared/position_flat_distance.c"

extern Sint32 WhirlwindEndScript[];
// These rooms read the metatile behavior back as a whole Sint32; the field
// defines it returning a Uint8.
Sint32        fdMapGridGetMetatileBehavior(Sint32 x, Sint32 z, Sint32 layer);

#include "shared/whirlwind_update.c"

struct METATILE_TARGET;
struct METATILE_TARGET_ENTRY;
struct LIGHT_OAM;

extern Uint32 FieldEffectShortScript[];
extern Uint32 FieldEffectMediumScript[];
extern Uint32 FieldEffectLongScript[];

void fdActorSetMetatileOpen(Sint32 id, Uint32 mode, Sint32 flag, Sint32 layer);

void scCrackedTileCrack(METATILE_TARGET *table, METATILE_TARGET_ENTRY *entry);

void scCrackedTileFall(METATILE_TARGET *table, METATILE_TARGET_ENTRY *entry);

void scWhirlwindUpdate(ACTOR *self);
void scFieldEffectSpawn(Sint32                x,
                        Sint32                y,
                        Sint32                z,
                        Sint32                velocityX,
                        Sint32                velocityY,
                        Sint32                velocityZ,
                        Uint32                flags,
                        const EFFECT_OPTIONS *options);

#include "shared/whirlwind_spawn.c"
#include "shared/actor_emit_smoke.c"
#include "shared/jupiter_lighthouse_place_raised_actors.c"
#include "shared/actors_set_metatiles_open.c"
#include "shared/pound_sink_target.c"
#include "shared/actor_set_metatile_open.c"
#include "shared/light_sprites_draw.c"
#include "shared/light_sprites_init_channel_pieces.c"
#include "shared/light_sprites_init_path_glows.c"
#include "shared/light_sprites_init_energy_block_glow.c"
#include "shared/light_sprites_add_counted.c"

// Sets the priority the lit actors' sprites are drawn at.
void scLightSpritesSetPriority(Uint16 value)
{
    LightSpritePriority = value;
}

#include "shared/actor_set_sprite_priority.c"
#include "../field/field_effect_move.c"

extern const Sint32 *FieldEffectDurationScripts[];

#define EFFECT_SET_MODE   fdActorSelectAnimation
#define EFFECT_SET_SCRIPT fdActorStartScript
#include "shared/field_effect_spawn.c"

#define METATILE_PUSH_SLOT_ENTRY slOAMAddSpriteAtDepthClamped
#include "shared/cracked_tile_mask.c"
#include "shared/cracked_tile_find.c"
#include "shared/leader_center_in_metatile.c"
#include "shared/cracked_tile_crack.c"

struct METATILE_TARGET_ENTRY;

#include "shared/cracked_tile_fall.c"
#include "../field/field_effect_advance_motion.c"

#undef METATILE_PUSH_SLOT_ENTRY
void scFieldEffectSpawn(Sint32                x,
                        Sint32                y,
                        Sint32                z,
                        Sint32                velocityX,
                        Sint32                velocityY,
                        Sint32                velocityZ,
                        Uint32                flags,
                        const EFFECT_OPTIONS *options);

#include "shared/cracked_tile_drop_in.c"


#include "shared/cracked_tile_step.c"
#include "shared/cracked_tile_place_landing.c"

// The metatiles of the west hall's path, ending at an x of -1.
// clang-format off
Sint16 JupiterLighthouseWestPathMetatiles[][2] = {
    {8, 16}, {10, 16}, {11, 16}, {12, 16}, {14, 16}, {15, 16}, {10, 18},
    {12, 18}, {13, 18}, {8, 20},  {10, 20}, {13, 20}, {15, 20}, {-1, 0},
};
// clang-format on

// clang-format off
#define FIELD_EFFECT_DURATION_SCRIPT_SECTION LATE_DATA
#include "shared/field_effect_duration_scripts.c"

// The two stakes Pound sinks: each stake, its kind and the flag set once it is sunk, ended by -1.
LATE_DATA Sint16 JupiterLighthouseRightTowerLowerPoundTargets[] = {
    ACTOR_EAST_STAKE, STAKE_STONE, FLAG_EAST_STAKE_SUNK,
    ACTOR_WEST_STAKE, STAKE_STONE, FLAG_WEST_STAKE_SUNK,
    -1, 0,
};

#define SCENE_ENTRANCES_SECTION LATE_DATA
#include "shared/scene_entrances_default.c"

LATE_DATA Uint32 SceneExits[] = {
    SCENE_EXITS(JupiterLighthouseRightTowerLower),
    SCENE_EXIT(JUPITER_LIGHTHOUSE_RIGHT_TOWER_LOWER_JUPITER_LIGHTHOUSE_RIGHT_TOWER_UPPER,
               JupiterLighthouseRightTowerUpper,
               JUPITER_LIGHTHOUSE_RIGHT_TOWER_UPPER_JUPITER_LIGHTHOUSE_RIGHT_TOWER_LOWER),
    SCENE_EXIT(WAY_WEST_HALL_DOWN_TO_EAST_HALL, JupiterLighthouseRightTowerLower,
               WAY_EAST_HALL_UP_TO_WEST_HALL),
    SCENE_EXIT(WAY_EAST_HALL_UP_TO_WEST_HALL, JupiterLighthouseRightTowerLower,
               WAY_WEST_HALL_DOWN_TO_EAST_HALL),
    SCENE_EXIT(WAY_EAST_HALL_TO_DOORWAY_HALL, JupiterLighthouseRightTowerLower,
               WAY_DOORWAY_HALL_TO_EAST_HALL),
    SCENE_EXIT(WAY_DOORWAY_HALL_TO_EAST_HALL, JupiterLighthouseRightTowerLower,
               WAY_EAST_HALL_TO_DOORWAY_HALL),
    SCENE_EXIT(WAY_DOORWAY_HALL_TO_ARCHER_ROOM, JupiterLighthouseRightTowerLower,
               WAY_ARCHER_ROOM_TO_DOORWAY_HALL),
    SCENE_EXIT(WAY_ARCHER_ROOM_TO_DOORWAY_HALL, JupiterLighthouseRightTowerLower,
               WAY_DOORWAY_HALL_TO_ARCHER_ROOM),
    SCENE_EXIT(JUPITER_LIGHTHOUSE_RIGHT_TOWER_LOWER_JUPITER_LIGHTHOUSE_TERRACES,
               JupiterLighthouseTerraces,
               JUPITER_LIGHTHOUSE_TERRACES_JUPITER_LIGHTHOUSE_RIGHT_TOWER_LOWER),
    SCENE_EXIT(WAY_DOORWAY_HALL_UP_TO_PIT_ROOM, JupiterLighthouseRightTowerLower,
               WAY_PIT_ROOM_DOWN_TO_DOORWAY_HALL),
    SCENE_EXIT(WAY_PIT_ROOM_DOWN_TO_DOORWAY_HALL, JupiterLighthouseRightTowerLower,
               WAY_DOORWAY_HALL_UP_TO_PIT_ROOM),
    SCENE_EXIT(WAY_PIT_ROOM_TO_WEST_HALL, JupiterLighthouseRightTowerLower,
               WAY_WEST_HALL_TO_PIT_ROOM),
    SCENE_EXIT(WAY_WEST_HALL_TO_PIT_ROOM, JupiterLighthouseRightTowerLower,
               WAY_PIT_ROOM_TO_WEST_HALL),
    SCENE_EXITS_END,
};

LATE_DATA ACTOR_PLACE ActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_ARCHER_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 564, 0, 712,
                    FACING_SOUTHWEST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 72, 0, 216,
                    FACING_SOUTHWEST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_BALANCE_PLATFORM, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 136, 0, 264,
                    FACING_EAST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_BALANCE_PLATFORM, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 232, 0, 264,
                    FACING_EAST, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_BALANCE_PLATFORM, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 168, 0, 376,
                    FACING_EAST, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_BALANCE_PLATFORM, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 184, 0, 376,
                    FACING_EAST, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_BALANCE_PLATFORM, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 200, 0, 376,
                    FACING_EAST, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_BALANCE_PLATFORM, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 216, 0, 376,
                    FACING_EAST, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_YELLOW_BLOCK, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 152, 0, 600,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 680, 0, 136,
                    FACING_SOUTHWEST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STONE_BLOCK, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 520, 0, 152,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STONE_BLOCK, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 696, 0, 232,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STONE_BLOCK, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 152, 0, 200,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_JUPITER_DJINNI, FLAG_DJINNI(DJINNI_WHORL), MOVEMENT_TYPE_STAND,
                    440, 0, 216, FACING_SOUTH, TALK_FACING_PARTY, 0),
    {SCENE_TABLE_END},
};

LATE_DATA CUE SceneCues[] = {
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     JUPITER_LIGHTHOUSE_RIGHT_TOWER_LOWER_JUPITER_LIGHTHOUSE_RIGHT_TOWER_UPPER, CONDITION_ALWAYS,
     JUPITER_LIGHTHOUSE_RIGHT_TOWER_LOWER_JUPITER_LIGHTHOUSE_RIGHT_TOWER_UPPER},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN, WAY_WEST_HALL_DOWN_TO_EAST_HALL,
     CONDITION_ALWAYS, WAY_WEST_HALL_DOWN_TO_EAST_HALL},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP, WAY_EAST_HALL_UP_TO_WEST_HALL,
     CONDITION_ALWAYS, WAY_EAST_HALL_UP_TO_WEST_HALL},
    {CUE_EXIT, WAY_EAST_HALL_TO_DOORWAY_HALL,
     CONDITION_ALWAYS, WAY_EAST_HALL_TO_DOORWAY_HALL},
    {CUE_EXIT, WAY_DOORWAY_HALL_TO_EAST_HALL,
     CONDITION_ALWAYS, WAY_DOORWAY_HALL_TO_EAST_HALL},
    {CUE_EXIT, WAY_DOORWAY_HALL_TO_ARCHER_ROOM,
     CONDITION_ALWAYS, WAY_DOORWAY_HALL_TO_ARCHER_ROOM},
    {CUE_EXIT, WAY_ARCHER_ROOM_TO_DOORWAY_HALL,
     CONDITION_ALWAYS, WAY_ARCHER_ROOM_TO_DOORWAY_HALL},
    {CUE_EXIT, JUPITER_LIGHTHOUSE_RIGHT_TOWER_LOWER_JUPITER_LIGHTHOUSE_TERRACES,
     CONDITION_ALWAYS, JUPITER_LIGHTHOUSE_RIGHT_TOWER_LOWER_JUPITER_LIGHTHOUSE_TERRACES},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP, WAY_DOORWAY_HALL_UP_TO_PIT_ROOM,
     CONDITION_ALWAYS, WAY_DOORWAY_HALL_UP_TO_PIT_ROOM},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN, WAY_PIT_ROOM_DOWN_TO_DOORWAY_HALL,
     CONDITION_ALWAYS, WAY_PIT_ROOM_DOWN_TO_DOORWAY_HALL},
    {CUE_EXIT, WAY_PIT_ROOM_TO_WEST_HALL,
     CONDITION_ALWAYS, WAY_PIT_ROOM_TO_WEST_HALL},
    {CUE_EXIT, WAY_WEST_HALL_TO_PIT_ROOM,
     CONDITION_ALWAYS, WAY_WEST_HALL_TO_PIT_ROOM},
    {STEP_CUE_WALKING, METATILE_BEHAVIOR_GREY_BLOCK_JUMP, IF_FLAG_SET(FLAG_THIRD_BLOCK_IN_GAP),
     SCRIPT_REF(scJupiterLighthouseJumpForward)},
    {CUE_STEP, METATILE_BEHAVIOR_BRIDGE_BUTTON, FLAG_BUTTON_PILLAR_PLACED,
     SCRIPT_REF(scJupiterLighthouseStepOnButton)},
    {CUE_STEP, METATILE_BEHAVIOR_OFF_BRIDGE_BUTTON, FLAG_BUTTON_PILLAR_PLACED,
     SCRIPT_REF(scJupiterLighthouseStepOffButton)},
    {STEP_CUE_WALKING_INTO(FACING_WEST), METATILE_BEHAVIOR_EAST_OF_GAP, CONDITION_ALWAYS,
     SCRIPT_REF(scJupiterLighthouseJumpOrPushBlock)},
    {STEP_CUE_WALKING_INTO(FACING_NORTH), METATILE_BEHAVIOR_SOUTH_OF_GAP, CONDITION_ALWAYS,
     SCRIPT_REF(scJupiterLighthouseJumpOrPushBlock)},
    {STEP_CUE_WALKING_INTO(FACING_EAST), METATILE_BEHAVIOR_WEST_OF_GAP, CONDITION_ALWAYS,
     SCRIPT_REF(scJupiterLighthouseJumpOrPushBlock)},
    {STEP_CUE_WALKING_INTO(FACING_SOUTH), METATILE_BEHAVIOR_NORTH_OF_GAP, CONDITION_ALWAYS,
     SCRIPT_REF(scJupiterLighthouseJumpOrPushBlock)},
    {TALK_CUE_FACING(FACING_NORTH), ACTOR_WHORL, CONDITION_ALWAYS,
     SCRIPT_REF(scJupiterLighthouseFightWhorl)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST), ACTOR_STRAIGHT_PATH_BLOCK,
     CONDITION_ALWAYS, SCRIPT_REF(scJupiterLighthouseLiftPathBlock)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_STRAIGHT_PATH_BLOCK, CONDITION_ALWAYS,
     SCRIPT_REF(scJupiterLighthousePlacePathBlock)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST), ACTOR_CORNER_PATH_BLOCK,
     CONDITION_ALWAYS, SCRIPT_REF(scJupiterLighthouseLiftPathBlock)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_CORNER_PATH_BLOCK, CONDITION_ALWAYS,
     SCRIPT_REF(scJupiterLighthousePlacePathBlock)},
    // A push cue answers a push on any actor; its subject is not read.
    {CUE_PUSH, 35, CONDITION_ALWAYS, SCRIPT_REF(scJupiterLighthouseLiftPathBlock)},
    {CUE_PUSHED, 35, CONDITION_ALWAYS, SCRIPT_REF(scJupiterLighthousePlacePathBlock)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST), ACTOR_THIRD_PATH_BLOCK,
     CONDITION_ALWAYS, SCRIPT_REF(scJupiterLighthouseLiftPathBlock)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_THIRD_PATH_BLOCK, CONDITION_ALWAYS,
     SCRIPT_REF(scJupiterLighthousePlacePathBlock)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_FIRST_GREY_BLOCK, CONDITION_ALWAYS, 0},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_FIRST_GREY_BLOCK + 1, CONDITION_ALWAYS, 0},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_FIRST_GREY_BLOCK + 2, CONDITION_ALWAYS, 0},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_FIRST_GREY_BLOCK + 3, CONDITION_ALWAYS, 0},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_FIRST_GREY_BLOCK + 4, CONDITION_ALWAYS, 0},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_LAST_GREY_BLOCK, CONDITION_ALWAYS, 0},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_BUTTON_PILLAR, FLAG_BUTTON_PILLAR_PLACED,
     SCRIPT_REF(scJupiterLighthouseMoveButtonPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_FIRST), ACTOR_EAST_STAKE,
     FLAG_EAST_STAKE_SUNK, SCRIPT_REF(scJupiterLighthouseStartPound)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS), ACTOR_EAST_STAKE,
     FLAG_EAST_STAKE_SUNK, SCRIPT_REF(scJupiterLighthouseSinkPoundTarget)},
    {PSYNERGY_ON_ACTOR(ABILITY_POUND), ACTOR_EAST_STAKE, FLAG_EAST_STAKE_SUNK,
     SCRIPT_REF(scJupiterLighthouseRaiseBlocksFromGaps)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS), ACTOR_WEST_STAKE,
     FLAG_WEST_STAKE_SUNK, SCRIPT_REF(scJupiterLighthouseSinkPoundTarget)},
    {PSYNERGY_ON_ACTOR(ABILITY_POUND), ACTOR_WEST_STAKE, FLAG_WEST_STAKE_SUNK,
     SCRIPT_REF(scJupiterLighthouseRaiseThirdBlockFromGap)},
    {CUE_TABLE_END},
};

LATE_DATA Sint32 PaletteCycleTick = -1;

LATE_DATA Sint32 PaletteCyclePausesInScripts = 1;

LATE_DATA Sint32 WhirlwindEndScript[] = {
    SC_ANIMATION(5),
    SC_WAIT(12),
    SC_RELEASE,
};
// clang-format on

LATE_DATA const Sint32 *FieldEffectDurationScripts[] = {
    FieldEffectShortScript,
    FieldEffectMediumScript,
    FieldEffectLongScript,
};
