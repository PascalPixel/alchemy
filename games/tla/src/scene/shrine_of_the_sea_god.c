// The Shrine of the Sea God east of Daila, in eleven rooms that share this
// overlay (SceneIdShrineOfTheSeaGodEntrance to
// SceneIdShrineOfTheSeaGodRightProng).
//
// On the first visit Tavi is stuck on a ledge in the entrance and Riki cannot
// throw him the rope; Riki goes off to the side room by the plank bridge, and
// Lash ties the rope so Tavi climbs down. Past the crossroads, where the Djinni
// Breath is first seen, its footprints cross the room below and it is chased
// round a ledge (Breath's room) until the torch pushed against the north wall
// traps it. On the second visit, with Frost on the puddles, Move on the pillar
// over the hole, Lash, and the broken bridges whose planks drop the party into
// the stream, the party hops across the stones in the water, Reveal showing the
// seventh in the middle of the hexagon of rocks, to the island. The Sea God's
// Tear used on its crystal statue raises the water to the statue room, and
// three ladders more lead up to the Right Prong.
#include "field/field.h"
#include "field/field_effect.h"
#include "item_ids.h"
#include "macros.h"
#include "field/actor_script.h"
#include "field/call.h"
#include "field/script_inline.h"
#include "field/field_engine.h"
#include "flags.h"
#include "scene/ground_effects.h"
#include "scene/scene_actors.h"

static void scActorsSetDrawn(Sint32 show, Sint32 first, Uint32 count);
#include "scene/exits/shrine_of_the_sea_god.h"
#include "scene/exits/world_map.h"
#include "text/msg_ids.h"

// A footprint of the Shrine of the Sea God (ShrineOfTheSeaGodFootprintsTable):
// where it lies in 16.16 pixels, its scale and its turn.
typedef struct SHRINE_OF_THE_SEA_GOD_SPOT
{
    Sint32 x;
    Sint32 z;
    Sint32 scaleX;
    Sint32 rotation;
} SHRINE_OF_THE_SEA_GOD_SPOT;

static void scShrineOfTheSeaGodDjinniRunsWest(void);
static void scShrineOfTheSeaGodSetUpFloatingLog(Sint32 actor);
static void scShrineOfTheSeaGodStartleRiki(void);
static void scShrineOfTheSeaGodOpenFieldMenu(void);
static void scShrineOfTheSeaGodUseSeaGodsTear(void);
static void scShrineOfTheSeaGodSinkWithWater(void);
static void scShrineOfTheSeaGodFreezeFirstPuddle(void);
static void scShrineOfTheSeaGodFreezeSecondPuddle(void);
static void scShrineOfTheSeaGodFreezeThirdPuddle(void);
static void scShrineOfTheSeaGodLiftBlock(void);
static void scShrineOfTheSeaGodSetDownTorch(void);
static void scShrineOfTheSeaGodMovePillar(void);
static void scShrineOfTheSeaGodDrawLeaderInFront(void);
static void scShrineOfTheSeaGodDrawLeaderBehind(void);
static void scShrineOfTheSeaGodBreakCrossroadsBridge(void);
static void scShrineOfTheSeaGodBreakFirstBridge(void);
static void scShrineOfTheSeaGodHideStone(void);
static void scShrineOfTheSeaGodThrowRopeAgain(void);
static void scShrineOfTheSeaGodLashRope(void);
static void scShrineOfTheSeaGodDjinniFleesEast(void);
static void scShrineOfTheSeaGodDjinniFleesSouth(void);
static void scShrineOfTheSeaGodDjinniRunsNorth(void);
static void scShrineOfTheSeaGodDjinniHopsOntoLedge(void);
static void scShrineOfTheSeaGodChaseDjinni(void);
static void scShrineOfTheSeaGodCastSand(void);
static void scShrineOfTheSeaGodEndSand(void);
static void scShrineOfTheSeaGodLandBrokenBridge(struct ACTOR *actor,
                                                Sint32        base);
static void scShrineOfTheSeaGodKeepFirstBridgeWithLeader(void);
static void scShrineOfTheSeaGodKeepSecondBridgeWithLeader(void);
static void scShrineOfTheSeaGodHideBlocks(void);
static void scShrineOfTheSeaGodTrackUpperLevel(void);
static void scShrineOfTheSeaGodLayerCrossroadsBridges(void);
static void scShrineOfTheSeaGodKeepFlameOnTorch(void);
static void scShrineOfTheSeaGodSetUpPuddle(Sint32 actorId);
static void scShrineOfTheSeaGodInitEntrance(void);
static void scShrineOfTheSeaGodInitSideRoom(void);
static void scShrineOfTheSeaGodInitCrossroads(void);
static void scShrineOfTheSeaGodInitFootprints(void);
static void scShrineOfTheSeaGodInitBreath(void);
static void scShrineOfTheSeaGodInitExterior(void);
static void scShrineOfTheSeaGodInitBrokenBridges(void);
static void scShrineOfTheSeaGodInitIsland(void);
static void scShrineOfTheSeaGodInitStatue(void);
static void scShrineOfTheSeaGodInitRightProng(void);
static void scShrineOfTheSeaGodLowerWater(void);
static void scShrineOfTheSeaGodRiseOnWater(void);

// Move pushed the crossroads' pillar
#define FLAG_CROSSROADS_PILLAR_MOVED     0x84c
// Riki missed with the rope, went off
#define FLAG_RIKI_GAVE_UP                0x872
// the Djinni ran east in the crossroads
#define FLAG_DJINNI_FLED_EAST            0x874
#define FLAG_DJINNI_FLED_SOUTH           0x875 // and ran on, out of it
#define FLAG_DJINNI_RAN_PAST             0x876 // its footprints are gone
#define FLAG_DJINNI_BY_LEDGE             0x877 // it waits by the ledge
#define FLAG_DJINNI_ON_LEDGE             0x87c // it hopped up onto the ledge

// Frost froze the puddle at (8, 18).
#define FLAG_SHRINE_FIRST_PUDDLE_FROZEN  FLAG_SCENE_TEMP(0x00)
// Frost froze the puddle at (10, 18).
#define FLAG_SHRINE_SECOND_PUDDLE_FROZEN FLAG_SCENE_TEMP(0x01)
// Frost froze the puddle at (10, 17).
#define FLAG_SHRINE_THIRD_PUDDLE_FROZEN  FLAG_SCENE_TEMP(0x02)
// Lash tied the entrance's rope, or the broken bridges room's south rope.
#define FLAG_SHRINE_ROPE_TIED            FLAG_SCENE_TEMP(0x03)
// Lash tied the north rope.
#define FLAG_SHRINE_SECOND_ROPE_TIED     FLAG_SCENE_TEMP(0x04)
// Breath is caught, or its battle begun.
#define FLAG_DJINNI_CHASE_OVER           FLAG_SCENE_TEMP(0x05)
// The torch has stopped Breath on the north side.
#define FLAG_DJINNI_TRAPPED              FLAG_SCENE_TEMP(0x06)
// The torch stands where it traps Breath.
#define FLAG_TORCH_AT_NORTH_WALL         FLAG_SCENE_TEMP(0x07)
// The exterior's unseen blocks are drawn.
#define FLAG_BLOCKS_SHOWN                FLAG_SCENE_TEMP(0x08)
// Felix is drawn in front of the crossroads' bridges.
#define FLAG_LEADER_IN_FRONT             FLAG_SCENE_TEMP(0x0a)
// A broken bridge's middle has fallen into the stream below.
#define FLAG_CROSSROADS_BRIDGE_BROKEN    FLAG_SCENE_TEMP(0x30)
#define FLAG_FIRST_BRIDGE_BROKEN         FLAG_SCENE_TEMP(0x31)
#define FLAG_SECOND_BRIDGE_BROKEN        FLAG_SCENE_TEMP(0x32)
#define FLAG_PILLAR_IN_HOLE              FLAG_AREA_TEMP(0x01)
// Set as the battle with Breath starts, with where it was trapped, so the scene
// puts it back there once it is beaten.
#define FLAG_FIGHTING_BREATH             FLAG_AREA_TEMP(0x40)
#define FLAG_BREATH_TRAPPED_EAST         FLAG_AREA_TEMP(0x41)
#define FLAG_BREATH_TRAPPED_WEST         FLAG_AREA_TEMP(0x42)

static void scShrineOfTheSeaGodSetBlocksShown(Sint32 show);
static void scShrineOfTheSeaGodKeepWithLeader(ACTOR *actor);

// The entrance's actors (SceneIdShrineOfTheSeaGodEntrance), numbering the rows
// of ShrineOfTheSeaGodEntranceActorPlacements.
typedef enum SHRINE_OF_THE_SEA_GOD_ENTRANCE_ACTOR_ID
{
    ACTOR_ENTRANCE_FIRST_LOG = ACTOR_FIRST_PLACED, // Two logs floating on the
                                                   // room's water.
    ACTOR_ENTRANCE_SECOND_LOG,
    // The posts of the rope Riki cannot throw up to Tavi: his own, the rope
    // wound round it, which Lash ties, and the one on Tavi's ledge.
    ACTOR_ENTRANCE_EAST_POST,
    ACTOR_ENTRANCE_WEST_POST,
    ACTOR_RIKI,
    ACTOR_TAVI, // Tavi, stuck on the ledge.
    ACTOR_ENTRANCE_KRADEN
} SHRINE_OF_THE_SEA_GOD_ENTRANCE_ACTOR_ID;

// The torch Move pushes, the first row of the side room
// (SceneIdShrineOfTheSeaGodSideRoom) and of the ledge room
// (SceneIdShrineOfTheSeaGodBreath): a pedestal whose flame is its own
// animation. The second row is an unseen actor kept where the flame burns
// (scShrineOfTheSeaGodKeepFlameOnTorch).
typedef enum SHRINE_OF_THE_SEA_GOD_TORCH_ACTOR_ID
{
    ACTOR_TORCH = ACTOR_FIRST_PLACED,
    ACTOR_TORCH_FLAME_MARKER
} SHRINE_OF_THE_SEA_GOD_TORCH_ACTOR_ID;

// The rest of the side room's actors.
typedef enum SHRINE_OF_THE_SEA_GOD_SIDE_ROOM_ACTOR_ID
{
    ACTOR_SIDE_ROOM_BRIDGE = ACTOR_TORCH_FLAME_MARKER + 1, // The plank bridge
                                                           // over the stream.
    ACTOR_SIDE_ROOM_RIKI,    // Riki, who has come here looking for something to
                             // help Tavi with.
    ACTOR_SIDE_ROOM_DISABLED // The actor after Riki, which the room disables
                             // though no row places it.
} SHRINE_OF_THE_SEA_GOD_SIDE_ROOM_ACTOR_ID;

// The crossroads' actors (SceneIdShrineOfTheSeaGodCrossroads), numbering the
// rows of ShrineOfTheSeaGodCrossroadsActorPlacements.
typedef enum SHRINE_OF_THE_SEA_GOD_CROSSROADS_ACTOR_ID
{
    ACTOR_CROSSROADS_PILLAR = ACTOR_FIRST_PLACED, // The stone pillar Move
                                                  // pushes aside.
    // The room's bridges, the first two logs side by side, drawn in front of or
    // behind the leader by the level it stands on
    // (scShrineOfTheSeaGodLayerCrossroadsBridges).
    ACTOR_CROSSROADS_LOG_BRIDGE,
    ACTOR_CROSSROADS_FIRST_BRIDGE,
    ACTOR_CROSSROADS_SECOND_BRIDGE,
    ACTOR_CROSSROADS_THIRD_BRIDGE,
    ACTOR_CROSSROADS_BROKEN_BRIDGE_ENDS, // A broken bridge: its two ends on
                                         // their legs, and its middle, which
                                         // drops into the water below under the
                                         // leader.
    ACTOR_CROSSROADS_BROKEN_BRIDGE_MIDDLE,
    ACTOR_CROSSROADS_BREATH              // Breath, the Jupiter Djinni, first
                                         // seen here.
} SHRINE_OF_THE_SEA_GOD_CROSSROADS_ACTOR_ID;

// The room below's actors (SceneIdShrineOfTheSeaGodFootprints): Breath's
// footprints, sixteen of them, left and right feet in turn.
typedef enum SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_ACTOR_ID
{
    ACTOR_FIRST_FOOTPRINT = ACTOR_FIRST_PLACED,
    ACTOR_LAST_FOOTPRINT  = ACTOR_FIRST_FOOTPRINT + 15
} SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_ACTOR_ID;

// The rest of the ledge room's actors (SceneIdShrineOfTheSeaGodBreath).
typedef enum SHRINE_OF_THE_SEA_GOD_LEDGE_ROOM_ACTOR_ID
{
    // The puddles Frost freezes into pillars of ice.
    ACTOR_FIRST_PUDDLE = ACTOR_TORCH_FLAME_MARKER + 1,
    ACTOR_SECOND_PUDDLE,
    ACTOR_THIRD_PUDDLE,
    ACTOR_LEDGE_ROOM_BRIDGE, // The plank bridge over the gap south of the
                             // ledge.
    ACTOR_BREATH             // Breath, chased round the ledge until it is
                             // trapped.
} SHRINE_OF_THE_SEA_GOD_LEDGE_ROOM_ACTOR_ID;

// The exterior's actors (SceneIdShrineOfTheSeaGodExterior).
typedef enum SHRINE_OF_THE_SEA_GOD_EXTERIOR_ACTOR_ID
{
    ACTOR_EXTERIOR_PILLAR = ACTOR_FIRST_PLACED, // The pillar Move pushes into
                                                // the hole.
    // Three unseen blocks the room draws or not together
    // (scShrineOfTheSeaGodSetBlocksShown).
    ACTOR_EXTERIOR_FIRST_BLOCK,
    ACTOR_EXTERIOR_SECOND_BLOCK,
    ACTOR_EXTERIOR_THIRD_BLOCK
} SHRINE_OF_THE_SEA_GOD_EXTERIOR_ACTOR_ID;

// The broken bridges room's actors (SceneIdShrineOfTheSeaGodBrokenBridges),
// numbering the rows of ShrineOfTheSeaGodBrokenBridgesActorPlacements.
typedef enum SHRINE_OF_THE_SEA_GOD_BROKEN_BRIDGES_ACTOR_ID
{
    // The plank bridges between the rock pillars, and a bridge of two logs.
    ACTOR_BROKEN_BRIDGES_FIRST_BRIDGE = ACTOR_FIRST_PLACED,
    ACTOR_BROKEN_BRIDGES_SECOND_BRIDGE,
    ACTOR_BROKEN_BRIDGES_THIRD_BRIDGE,
    ACTOR_BROKEN_BRIDGES_FOURTH_BRIDGE,
    ACTOR_BROKEN_BRIDGES_LOG_BRIDGE,
    // The two broken bridges' ends, then their middles, which drop into the
    // stream under the leader and carry him down it.
    ACTOR_FIRST_BROKEN_BRIDGE_ENDS,
    ACTOR_SECOND_BROKEN_BRIDGE_ENDS,
    ACTOR_FIRST_BROKEN_BRIDGE_MIDDLE,
    ACTOR_SECOND_BROKEN_BRIDGE_MIDDLE,
    // The posts of the room's two ropes; Lash ties each by the post its rope is
    // wound round, the south rope's east one and the north rope's west one.
    ACTOR_SOUTH_ROPE_EAST_POST,
    ACTOR_SOUTH_ROPE_WEST_POST,
    ACTOR_NORTH_ROPE_WEST_POST,
    ACTOR_NORTH_ROPE_EAST_POST,
    // The splashes each bridge's middle throws up as it lands, two apiece.
    ACTOR_FIRST_BRIDGE_SPLASH,
    ACTOR_FIRST_BRIDGE_OTHER_SPLASH,
    ACTOR_SECOND_BRIDGE_SPLASH,
    ACTOR_SECOND_BRIDGE_OTHER_SPLASH,
    // In a render of the room with the leader on its ladder, under the chest,
    // taking each marker away changes nothing on screen. Unseen markers behind
    // the chest at the top of the room's ladder; talking to one opens the field
    // menu, as talking to nothing does.
    ACTOR_CHEST_NORTHWEST_MARKER,
    ACTOR_CHEST_NORTHEAST_MARKER,
    ACTOR_CHEST_NORTH_MARKER
} SHRINE_OF_THE_SEA_GOD_BROKEN_BRIDGES_ACTOR_ID;

// The island room's actors (SceneIdShrineOfTheSeaGodIsland): three logs
// floating on the water the Sea God's Tear raises.
typedef enum SHRINE_OF_THE_SEA_GOD_ISLAND_ACTOR_ID
{
    ACTOR_ISLAND_FIRST_LOG = ACTOR_FIRST_PLACED,
    ACTOR_ISLAND_SECOND_LOG,
    ACTOR_ISLAND_THIRD_LOG
} SHRINE_OF_THE_SEA_GOD_ISLAND_ACTOR_ID;

// Where Breath stands on the ledge, kept in its ACTOR.sceneCount: at a corner,
// or stopped beside the torch on the north side, facing it.
typedef enum SHRINE_OF_THE_SEA_GOD_BREATH_PLACE
{
    BREATH_AT_SOUTHEAST_CORNER,
    BREATH_AT_NORTHEAST_CORNER,
    BREATH_AT_NORTHWEST_CORNER,
    BREATH_AT_SOUTHWEST_CORNER,
    BREATH_STOPPED_EAST_OF_TORCH,
    BREATH_STOPPED_WEST_OF_TORCH
} SHRINE_OF_THE_SEA_GOD_BREATH_PLACE;

// The ledge room's step cues round the ledge, each sending Breath on
// (scShrineOfTheSeaGodChaseDjinni): the ways up at its south-east and
// south-west corners, and two places on each of its other sides.
typedef enum SHRINE_OF_THE_SEA_GOD_LEDGE_STEP
{
    STEP_LEDGE_SOUTHEAST_WAY_UP = 13,
    STEP_LEDGE_EAST_SIDE_SOUTH,
    STEP_LEDGE_EAST_SIDE_NORTH,
    STEP_LEDGE_NORTH_SIDE_EAST,
    STEP_LEDGE_NORTH_SIDE_WEST,
    STEP_LEDGE_WEST_SIDE_NORTH,
    STEP_LEDGE_WEST_SIDE_SOUTH,
    STEP_LEDGE_SOUTHWEST_WAY_UP
} SHRINE_OF_THE_SEA_GOD_LEDGE_STEP;

// The metatiles that run the other rooms' scripts, each room numbering its own
// after the numbers of its exits.
typedef enum SHRINE_OF_THE_SEA_GOD_METATILE
{
    RIKI_THROWS_ROPE_METATILE              = 10, // The entrance's metatiles
                                                 // (14, 20) to (18, 20) and
                                                 // (18, 21), where Riki tries
                                                 // the rope again.
    CROSSROADS_BRIDGE_END_METATILE         = 10, // The crossroads' metatiles at
                                                 // the ends of its bridges and
                                                 // by its north doorways: (15,
                                                 // 12), (14, 16) to (16, 16),
                                                 // (23, 13), (23, 20), (34, 13)
                                                 // to (34, 15) and (35, 20) to
                                                 // (35, 22).
    CROSSROADS_LADDER_FOOT_METATILE        = 11, // The foot of the crossroads'
                                                 // ladder below the bridges,
                                                 // metatile (29, 22).
    CROSSROADS_BREATH_FLEES_SOUTH_METATILE = 12, // Where Breath, seen again
                                                 // east of the bridges, flees
                                                 // south.
    CROSSROADS_BROKEN_BRIDGE_METATILE      = 15, // The crossroads' broken
                                                 // bridge.
    LEDGE_ROOM_SOUTH_STAIRS_METATILE       = 10, // The ledge room's stairs up
                                                 // from the south, where Breath
                                                 // runs north under the bridge.
    LEDGE_ROOM_SOUTH_PATH_METATILE         = 11, // South of the ledge,
                                                 // metatiles (19, 34) to (21,
                                                 // 34), where Breath runs west
                                                 // past the leader.
    LEDGE_ROOM_WAY_UP_METATILE             = 12, // The path up toward the
                                                 // ledge's south-west corner,
                                                 // metatiles (15, 20) to (18,
                                                 // 23), where Breath hops onto
                                                 // the ledge.
    FIRST_BROKEN_BRIDGE_METATILE           = 5,  // The broken bridges room's
                                                 // first broken bridge,
                                                 // metatile (20, 13).
    SECOND_BROKEN_BRIDGE_METATILE          = 6,  // Its second broken bridge,
                                                 // metatile (25, 22).
    ISLAND_STATUE_METATILE                 = 10, // Before the crystal statue on
                                                 // the island, metatile (15,
                                                 // 9).
    // Before the crystal statue in the room above the island, metatile (21,
    // 15).
    STATUE_ROOM_STATUE_METATILE            = 1
} SHRINE_OF_THE_SEA_GOD_METATILE;

// Talking to Breath from up on the ledge, once the torch has stopped it, starts
// its battle.
static void scShrineOfTheSeaGodFightBreath(void)
{
    ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    Uint8 *place  = &fdActorGetById(ACTOR_BREATH)->sceneCount;
    FIXED  y;

    if ((Uint8)(*place - BREATH_STOPPED_EAST_OF_TORCH)
        > BREATH_STOPPED_WEST_OF_TORCH - BREATH_STOPPED_EAST_OF_TORCH)
        return;
    y = leader->y.fixed;
    if (y > toFIXED(12))
    {
        slGameFlagSet(FLAG_FIGHTING_BREATH);
        if (*place == BREATH_STOPPED_EAST_OF_TORCH)
            slGameFlagSet(FLAG_BREATH_TRAPPED_EAST);
        else if (*place == BREATH_STOPPED_WEST_OF_TORCH)
            slGameFlagSet(FLAG_BREATH_TRAPPED_WEST);
        fdRequestDjinnBattle(ACTOR_BREATH, DJINNI_BREATH);
    }
}

static SCENE_REGION   ShrineOfTheSeaGodStatueExitRegions[];
static SCENE_REGION   ShrineOfTheSeaGodLaddersExitRegions[];
static SCENE_REGION   ShrineOfTheSeaGodRightProngExitRegions[];

const SCENE_ENTRANCE *scGetEntrances(void)
{
    return SceneEntrances;
}

// The regions of the rooms whose exits are rectangles: the statue room, the
// ladders and the Right Prong's room.
const SCENE_REGION *scGetExitRegions(void)
{
    Sint16 scene = MainRoutineStateWork.next;

    if (scene == SCENE_SHRINE_OF_THE_SEA_GOD_STATUE)
        return ShrineOfTheSeaGodStatueExitRegions;
    if (scene == SCENE_SHRINE_OF_THE_SEA_GOD_LADDERS)
        return ShrineOfTheSeaGodLaddersExitRegions;
    if (scene == SCENE_SHRINE_OF_THE_SEA_GOD_RIGHT_PRONG)
        return ShrineOfTheSeaGodRightProngExitRegions;
    return 0;
}

static ACTOR_PLACE ShrineOfTheSeaGodPlacements[];
static ACTOR_PLACE ShrineOfTheSeaGodEntranceActorPlacements[];
static ACTOR_PLACE ShrineOfTheSeaGodSideRoomActorPlacements[];
static ACTOR_PLACE ShrineOfTheSeaGodCrossroadsActorPlacements[];
static ACTOR_PLACE ShrineOfTheSeaGodFootprintsActorPlacements[];
static ACTOR_PLACE ShrineOfTheSeaGodBreathActorPlacements[];
static ACTOR_PLACE ShrineOfTheSeaGodExteriorActorPlacements[];
static ACTOR_PLACE ShrineOfTheSeaGodBrokenBridgesActorPlacements[];
static ACTOR_PLACE ShrineOfTheSeaGodIslandActorPlacements[];
static CUE         ShrineOfTheSeaGodCues[];
static CUE         ShrineOfTheSeaGodEntranceCues[];
static CUE         ShrineOfTheSeaGodSideRoomCues[];
static CUE         ShrineOfTheSeaGodCrossroadsCues[];
static CUE         ShrineOfTheSeaGodFootprintsCues[];
static CUE         ShrineOfTheSeaGodBreathCues[];
static CUE         ShrineOfTheSeaGodExteriorCues[];
static CUE         ShrineOfTheSeaGodBrokenBridgesCues[];
static CUE         ShrineOfTheSeaGodIslandCues[];
static CUE         ShrineOfTheSeaGodStatueCues[];

const Uint32      *scGetExits(void)
{
    return SceneExits;
}

// The current room's actors.
const ACTOR_PLACE *scGetActorPlacements(void)
{
    Sint16 scene = MainRoutineStateWork.next;

    if (scene == SCENE_SHRINE_OF_THE_SEA_GOD_ENTRANCE)
        return (const ACTOR_PLACE *)ShrineOfTheSeaGodEntranceActorPlacements;
    if (scene == SCENE_SHRINE_OF_THE_SEA_GOD_SIDE_ROOM)
        return (const ACTOR_PLACE *)ShrineOfTheSeaGodSideRoomActorPlacements;
    if (scene == SCENE_SHRINE_OF_THE_SEA_GOD_CROSSROADS)
        return (const ACTOR_PLACE *)ShrineOfTheSeaGodCrossroadsActorPlacements;
    if (scene == SCENE_SHRINE_OF_THE_SEA_GOD_FOOTPRINTS)
        return (const ACTOR_PLACE *)ShrineOfTheSeaGodFootprintsActorPlacements;
    if (scene == SCENE_SHRINE_OF_THE_SEA_GOD_BREATH)
        return (const ACTOR_PLACE *)ShrineOfTheSeaGodBreathActorPlacements;
    if (scene == SCENE_SHRINE_OF_THE_SEA_GOD_EXTERIOR)
        return (const ACTOR_PLACE *)ShrineOfTheSeaGodExteriorActorPlacements;
    if (scene == SCENE_SHRINE_OF_THE_SEA_GOD_BROKEN_BRIDGES)
        return (
            const ACTOR_PLACE *)ShrineOfTheSeaGodBrokenBridgesActorPlacements;
    if (scene == SCENE_SHRINE_OF_THE_SEA_GOD_ISLAND)
        return (const ACTOR_PLACE *)ShrineOfTheSeaGodIslandActorPlacements;
    return (const ACTOR_PLACE *)ShrineOfTheSeaGodPlacements;
}

// The current room's cues.
const CUE *scGetCues(void)
{
    Sint16 scene = MainRoutineStateWork.next;

    if (scene == SCENE_SHRINE_OF_THE_SEA_GOD_ENTRANCE)
        return ShrineOfTheSeaGodEntranceCues;
    if (scene == SCENE_SHRINE_OF_THE_SEA_GOD_SIDE_ROOM)
        return ShrineOfTheSeaGodSideRoomCues;
    if (scene == SCENE_SHRINE_OF_THE_SEA_GOD_CROSSROADS)
        return ShrineOfTheSeaGodCrossroadsCues;
    if (scene == SCENE_SHRINE_OF_THE_SEA_GOD_FOOTPRINTS)
        return ShrineOfTheSeaGodFootprintsCues;
    if (scene == SCENE_SHRINE_OF_THE_SEA_GOD_BREATH)
        return ShrineOfTheSeaGodBreathCues;
    if (scene == SCENE_SHRINE_OF_THE_SEA_GOD_EXTERIOR)
        return ShrineOfTheSeaGodExteriorCues;
    if (scene == SCENE_SHRINE_OF_THE_SEA_GOD_BROKEN_BRIDGES)
        return ShrineOfTheSeaGodBrokenBridgesCues;
    if (scene == SCENE_SHRINE_OF_THE_SEA_GOD_ISLAND)
        return ShrineOfTheSeaGodIslandCues;
    if (scene == SCENE_SHRINE_OF_THE_SEA_GOD_STATUE)
        return ShrineOfTheSeaGodStatueCues;
    return ShrineOfTheSeaGodCues;
}

static Uint32 ShrineOfTheSeaGodRikiLooksAround[];

// Examining the crystal statue, on the island or in the room above it: it looks
// like the one in Daila's Sanctum.
static void   scShrineOfTheSeaGodExamineStatue(void)
{
    FIELD_STATE *state = RamHeapSlots->fieldState;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    // "This statue looks a lot like the one in Daila's Sanctum."
    mnFieldMessageShow((Sint32)MsgFieldStatueLikeDailaShrine, 1);
    state->fieldMenu = 1;
    fdScriptEnd();
}

// Talking to Riki from behind in the side room startles him; he is busy trying
// to help Tavi.
static void scShrineOfTheSeaGodStartleRiki(void)
{
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdActorStop(ACTOR_SIDE_ROOM_RIKI);
    scFieldActorShowEmote(
        ACTOR_SIDE_ROOM_RIKI, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 20);
    fdActorFaceActorById(
        ACTOR_SIDE_ROOM_RIKI, MainRoutineStateWork.leaderActorId, 0);
    fdScriptSetMessageId((Sint32)MsgFieldStartledCompanion);
    // "Wah! You scared me!"
    fdScriptShowMessageAndWait(ACTOR_SIDE_ROOM_RIKI, 0);
    // "I thought you were one of the grown-ups from Daila... So, who are you?"
    fdScriptShowMessageAndWait(ACTOR_SIDE_ROOM_RIKI, 0);
    fdActorSetAnimationById(ACTOR_SIDE_ROOM_RIKI, 4);
    // "Look, I'm kinda busy trying to help my pal Tavi right now, OK?"
    fdScriptShowMessageThenWait(ACTOR_SIDE_ROOM_RIKI, 0, 20);
    fdActorSetMovementTypeById(ACTOR_SIDE_ROOM_RIKI,
                               ShrineOfTheSeaGodRikiLooksAround);
    fdScriptEnd();
}

// Talking to an unseen marker behind the broken bridges room's chest opens the
// field menu, as talking to nothing does.
static void scShrineOfTheSeaGodOpenFieldMenu(void)
{
    FIELD_STATE *state = RamHeapSlots->fieldState;

    state->fieldMenu   = 1;
}

// The island room's water rises a step, lifting Felix, the camera and the
// floating logs with it.
static void scShrineOfTheSeaGodLiftWithWater(void)
{
    MAP_STATE *map        = RamHeapSlots->mapGrid;
    MAP_LAYER *water      = &map->layers[0];
    MAP_LAYER *ground     = &map->layers[1];
    MAP_LAYER *groundTop  = &map->layers[2];
    ACTOR     *leader     = fdActorGetById(MainRoutineStateWork.leaderActorId);
    ACTOR     *camera     = fdCameraGetActor();
    ACTOR     *firstLog   = fdActorGetById(ACTOR_ISLAND_FIRST_LOG);
    ACTOR     *secondLog  = fdActorGetById(ACTOR_ISLAND_SECOND_LOG);
    ACTOR     *thirdLog   = fdActorGetById(ACTOR_ISLAND_THIRD_LOG);

    water->offsetY       -= toFIXED(1) / 2;
    ground->offsetY      += toFIXED(1) / 2;
    groundTop->offsetY   += toFIXED(1) / 2;
    leader->z.fixed      -= toFIXED(1) / 2;
    camera->y.fixed      -= toFIXED(1) / 2;
    firstLog->z.fixed    -= toFIXED(1) / 2;
    secondLog->z.fixed   -= toFIXED(1) / 2;
    thirdLog->z.fixed    -= toFIXED(1) / 2;
    slSynch(4);
}

// The water's layer moves a pixel as the water rises, then waits four ticks.
static void scShrineOfTheSeaGodRaiseWaterLayer(void)
{
    MAP_STATE *map    = RamHeapSlots->mapGrid;
    MAP_LAYER *layer  = &map->layers[0];

    layer->offsetY   += -toFIXED(1);
    slSynch(4);
}

// Copies the next band of the risen water's metatiles, 6 by 56 from (x, y) to
// (18, 6), then moves the water and ground layers two pixels over 16 ticks.
static void scShrineOfTheSeaGodRaiseWaterBand(Sint32 x, Sint32 y)
{
    MAP_STATE *map    = RamHeapSlots->mapGrid;
    MAP_LAYER *water  = &map->layers[0];
    MAP_LAYER *ground = &map->layers[1];
    Uint8      i;

    fdMapGridCopyMetatilesTo(x, y, 6, 56, 18, 6);
    for (i = 0; i < 16; i++)
    {
        water->offsetY  -= toFIXED(1) / 8;
        ground->offsetY -= toFIXED(1) / 8;
        slSynch(1);
    }
}

// After its bands, the island room's water rises a pixel a step for this many
// steps, then lifts the party half a pixel a step for as many again.
#define WATER_RISE_STEPS 24

// Using the Sea God's Tear on the crystal statue on the island: the room
// rumbles, the water rises round the island over the stepping stones, and it
// carries Felix up to the room above (scShrineOfTheSeaGodRiseOnWater).
static void scShrineOfTheSeaGodUseSeaGodsTear(void)
{
    Uint32 i;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdBlendScriptSuspend();
    fdActorFaceDirectionById(
        MainRoutineStateWork.leaderActorId, FACING_SOUTH, 0);
    fdCameraMoveWithinMapBounds(toFIXED(248), -1, toFIXED(168), 1);
    fdCameraWaitForArrival();
    slSoundPlay(SE_SANDSTORM);
    IO_WRITE16(BLEND_ALPHA(1, 16), &REG_BLDALPHA);
    slSynch(10);
    IO_WRITE16(BLEND_ALPHA(2, 16), &REG_BLDALPHA);
    slSynch(10);
    IO_WRITE16(BLEND_ALPHA(3, 16), &REG_BLDALPHA);
    slSynch(10);
    IO_WRITE16(BLEND_ALPHA(4, 16), &REG_BLDALPHA);
    slSynch(10);
    fdMapGridSetShakeFX(0, toFIXED(1), toFIXED(1));
    fdMapGridCopyMetatilesTo(59, 124, 9, 12, 12, 3);
    fdActorGetById(MainRoutineStateWork.leaderActorId)->motionFlags = 0;
    fdActorSetSpritePriority(MainRoutineStateWork.leaderActorId, 1);
    fdActorSetSpritePriority(ACTOR_ISLAND_FIRST_LOG, 1);
    fdActorSetSpritePriority(ACTOR_ISLAND_SECOND_LOG, 1);
    fdActorSetSpritePriority(ACTOR_ISLAND_THIRD_LOG, 1);
    fdMapGridCopyMetatilesTo(46, 51, 6, 56, 18, 25);
    slSynch(10);
    fdMapGridSetShakeFX(toFIXED(1), toFIXED(1), toFIXED(1));
    scShrineOfTheSeaGodRaiseWaterBand(65, 51);
    scShrineOfTheSeaGodRaiseWaterBand(65, 58);
    IO_WRITE16(BLEND_ALPHA(5, 15), &REG_BLDALPHA);
    scShrineOfTheSeaGodRaiseWaterBand(65, 65);
    scShrineOfTheSeaGodRaiseWaterBand(65, 72);
    IO_WRITE16(BLEND_ALPHA(6, 14), &REG_BLDALPHA);
    scShrineOfTheSeaGodRaiseWaterBand(65, 79);
    scShrineOfTheSeaGodRaiseWaterBand(65, 86);
    IO_WRITE16(BLEND_ALPHA(7, 13), &REG_BLDALPHA);
    scShrineOfTheSeaGodRaiseWaterBand(65, 93);
    scShrineOfTheSeaGodRaiseWaterBand(65, 100);
    IO_WRITE16(BLEND_ALPHA(8, 12), &REG_BLDALPHA);
    scShrineOfTheSeaGodRaiseWaterBand(84, 51);
    scShrineOfTheSeaGodRaiseWaterBand(84, 58);
    IO_WRITE16(BLEND_ALPHA(9, 11), &REG_BLDALPHA);
    scShrineOfTheSeaGodRaiseWaterBand(84, 65);
    scShrineOfTheSeaGodRaiseWaterBand(84, 72);
    IO_WRITE16(BLEND_ALPHA(10, 10), &REG_BLDALPHA);
    scShrineOfTheSeaGodRaiseWaterBand(84, 79);
    scShrineOfTheSeaGodRaiseWaterBand(84, 86);
    IO_WRITE16(BLEND_ALPHA(11, 9), &REG_BLDALPHA);
    scShrineOfTheSeaGodRaiseWaterBand(84, 93);
    scShrineOfTheSeaGodRaiseWaterBand(84, 100);
    IO_WRITE16(BLEND_ALPHA(12, 8), &REG_BLDALPHA);
    for (i = 0; i < WATER_RISE_STEPS; i++)
        scShrineOfTheSeaGodRaiseWaterLayer();
    for (i = 0; i < WATER_RISE_STEPS; i++)
        scShrineOfTheSeaGodLiftWithWater();
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_LEADER);
    fdScriptFinishScreenTransition();
    fdScriptWaitTransitionTicks();
    fdScriptSetExitRequest(
        SHRINE_OF_THE_SEA_GOD_ISLAND_SHRINE_OF_THE_SEA_GOD_STATUE);
}

// The island room's water falls a step, lowering Felix, the camera and the
// floating logs with it.
static void scShrineOfTheSeaGodLowerWithWater(void)
{
    MAP_STATE *map        = RamHeapSlots->mapGrid;
    MAP_LAYER *water      = &map->layers[0];
    MAP_LAYER *ground     = &map->layers[1];
    MAP_LAYER *groundTop  = &map->layers[2];
    ACTOR     *leader     = fdActorGetById(MainRoutineStateWork.leaderActorId);
    ACTOR     *camera     = fdCameraGetActor();
    ACTOR     *firstLog   = fdActorGetById(ACTOR_ISLAND_FIRST_LOG);
    ACTOR     *secondLog  = fdActorGetById(ACTOR_ISLAND_SECOND_LOG);
    ACTOR     *thirdLog   = fdActorGetById(ACTOR_ISLAND_THIRD_LOG);

    water->offsetY       += toFIXED(1) / 2;
    ground->offsetY      -= toFIXED(1) / 2;
    groundTop->offsetY   -= toFIXED(1) / 2;
    leader->z.fixed      += toFIXED(1) / 2;
    camera->y.fixed      += toFIXED(1) / 2;
    firstLog->z.fixed    += toFIXED(1) / 2;
    secondLog->z.fixed   += toFIXED(1) / 2;
    thirdLog->z.fixed    += toFIXED(1) / 2;
    slSynch(4);
}

// The water's layer moves a pixel as the water falls, then waits four ticks.
static void scShrineOfTheSeaGodLowerWaterLayer(void)
{
    MAP_STATE *map    = RamHeapSlots->mapGrid;
    MAP_LAYER *layer  = &map->layers[0];

    layer->offsetY   += toFIXED(1);
    slSynch(4);
}

// Copies the next band of the falling water's metatiles, 6 by 56 from (x, y) to
// (18, 6), then moves the water and ground layers back two pixels over 16
// ticks.
static void scShrineOfTheSeaGodLowerWaterBand(Sint32 x, Sint32 y)
{
    MAP_STATE *map    = RamHeapSlots->mapGrid;
    MAP_LAYER *water  = &map->layers[0];
    MAP_LAYER *ground = &map->layers[1];
    Uint8      i;

    fdMapGridCopyMetatilesTo(x, y, 6, 56, 18, 6);
    for (i = 0; i < 16; i++)
    {
        water->offsetY  += toFIXED(1) / 8;
        ground->offsetY += toFIXED(1) / 8;
        slSynch(1);
    }
}

// Back on the island after using the Tear in the room above, the water drains
// away round Felix until the stepping stones show again.
static void scShrineOfTheSeaGodLowerWater(void)
{
    MAP_STATE *map       = RamHeapSlots->mapGrid;
    MAP_LAYER *water     = &map->layers[0];
    MAP_LAYER *ground    = &map->layers[1];
    MAP_LAYER *groundTop = &map->layers[2];
    ACTOR     *leader    = fdActorGetById(MainRoutineStateWork.leaderActorId);
    ACTOR     *camera    = fdCameraGetActor();
    ACTOR     *firstLog  = fdActorGetById(ACTOR_ISLAND_FIRST_LOG);
    ACTOR     *secondLog = fdActorGetById(ACTOR_ISLAND_SECOND_LOG);
    ACTOR     *thirdLog  = fdActorGetById(ACTOR_ISLAND_THIRD_LOG);
    Uint32     i;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdCameraMoveTo(CAMERA_KEEP, CAMERA_KEEP, CAMERA_KEEP, 0);
    fdActorGetById(MainRoutineStateWork.leaderActorId)->motionFlags = 0;
    fdActorSetSpritePriority(MainRoutineStateWork.leaderActorId, 1);
    fdActorSetSpritePriority(ACTOR_ISLAND_FIRST_LOG, 1);
    fdActorSetSpritePriority(ACTOR_ISLAND_SECOND_LOG, 1);
    fdActorSetSpritePriority(ACTOR_ISLAND_THIRD_LOG, 1);
    fdBlendScriptSuspend();
    slSynch(1);
    fdMapGridCopyMetatilesTo(46, 51, 6, 56, 18, 25);
    fdMapGridCopyMetatilesTo(84, 100, 6, 56, 18, 6);
    fdMapGridCopyMetatilesTo(59, 124, 9, 12, 12, 3);
    IO_WRITE16(BLEND_ALPHA(12, 8), &REG_BLDALPHA);
    slSynch(1);
    water->offsetY     += -toFIXED(68);
    ground->offsetY    += -toFIXED(20);
    groundTop->offsetY += toFIXED(12);
    leader->z.fixed    += -toFIXED(12);
    camera->y.fixed    += -toFIXED(12);
    firstLog->z.fixed  += -toFIXED(12);
    secondLog->z.fixed += -toFIXED(12);
    thirdLog->z.fixed  += -toFIXED(12);
    fdMapGridCenterOnFollowedPoint();
    slSynch(4);
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_LEADER);
    fdScriptStartScreenTransition();
    fdScriptWaitTransitionTicks();
    fdMapGridSetShakeFX(toFIXED(1), toFIXED(1), toFIXED(1));
    slSoundPlay(SE_AMBIENT_STREAM);
    // One step more of each than the rise took: the water's layer ends a pixel
    // and a half from where it began, the ground's half a pixel.
    i = 0;
    do
    {
        i++;
        scShrineOfTheSeaGodLowerWithWater();
    } while (i <= WATER_RISE_STEPS);
    i = 0;
    do
    {
        i++;
        scShrineOfTheSeaGodLowerWaterLayer();
    } while (i <= WATER_RISE_STEPS);
    scShrineOfTheSeaGodLowerWaterBand(84, 93);
    scShrineOfTheSeaGodLowerWaterBand(84, 86);
    IO_WRITE16(BLEND_ALPHA(11, 9), &REG_BLDALPHA);
    scShrineOfTheSeaGodLowerWaterBand(84, 79);
    scShrineOfTheSeaGodLowerWaterBand(84, 72);
    IO_WRITE16(BLEND_ALPHA(10, 10), &REG_BLDALPHA);
    scShrineOfTheSeaGodLowerWaterBand(84, 65);
    scShrineOfTheSeaGodLowerWaterBand(84, 58);
    IO_WRITE16(BLEND_ALPHA(9, 11), &REG_BLDALPHA);
    scShrineOfTheSeaGodLowerWaterBand(84, 51);
    scShrineOfTheSeaGodLowerWaterBand(65, 100);
    IO_WRITE16(BLEND_ALPHA(8, 12), &REG_BLDALPHA);
    scShrineOfTheSeaGodLowerWaterBand(65, 93);
    scShrineOfTheSeaGodLowerWaterBand(65, 86);
    IO_WRITE16(BLEND_ALPHA(7, 13), &REG_BLDALPHA);
    scShrineOfTheSeaGodLowerWaterBand(65, 79);
    scShrineOfTheSeaGodLowerWaterBand(65, 72);
    IO_WRITE16(BLEND_ALPHA(6, 14), &REG_BLDALPHA);
    scShrineOfTheSeaGodLowerWaterBand(65, 65);
    scShrineOfTheSeaGodLowerWaterBand(65, 58);
    IO_WRITE16(BLEND_ALPHA(5, 15), &REG_BLDALPHA);
    scShrineOfTheSeaGodLowerWaterBand(65, 51);
    fdMapGridSetShakeFX(0, toFIXED(1), toFIXED(1));
    IO_WRITE16(BLEND_ALPHA(4, 16), &REG_BLDALPHA);
    slSynch(10);
    slSoundPlay(SOUND_FADE_OUT_ACTION_SE);
    fdMapGridSetShakeFX(-1, -1, toFIXED(9) / 10);
    IO_WRITE16(BLEND_ALPHA(3, 16), &REG_BLDALPHA);
    slSynch(10);
    IO_WRITE16(BLEND_ALPHA(2, 16), &REG_BLDALPHA);
    slSynch(10);
    IO_WRITE16(BLEND_ALPHA(1, 16), &REG_BLDALPHA);
    slSynch(10);
    IO_WRITE16(BLEND_ALPHA(0, 16), &REG_BLDALPHA);
    fdMapGridCopyMetatilesTo(103, 51, 6, 56, 18, 25);
    fdMapGridCopyMetatilesTo(46, 108, 9, 12, 12, 3);
    slSynch(10);
    fdMapGridWaitForShakeToSettle();
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
    scShrineOfTheSeaGodSetUpFloatingLog(ACTOR_ISLAND_FIRST_LOG);
    scShrineOfTheSeaGodSetUpFloatingLog(ACTOR_ISLAND_SECOND_LOG);
    scShrineOfTheSeaGodSetUpFloatingLog(ACTOR_ISLAND_THIRD_LOG);
    fdActorGetById(MainRoutineStateWork.leaderActorId)->priorityFlags |=
        ACTOR_PRIORITY_AUTOMATIC;
    leader->motionFlags  = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    leader->y.fixed      = 0;
    leader->groundHeight = 0;
    fdScriptEnd();
}

static Sint16 ShrineOfTheSeaGodPushedActors[];

// How far the water carries the leader between the island and the statue room,
// in pixels, half a pixel every two ticks.
#define STATUE_ROOM_RISE        50
// Sinking back to the island, the steps of half a pixel left when the screen
// starts to close.
#define STATUE_ROOM_CLOSE_STEPS 10

// Arriving in the room above the island, Felix rises up through the floor on
// the crystal statue's platform as the screen opens. The platform is the ground
// layer, which starts STATUE_ROOM_RISE pixels down with him.
static void scShrineOfTheSeaGodRiseOnWater(void)
{
    MAP_STATE *map = RamHeapSlots->mapGrid;
    MAP_LAYER *layer;
    ACTOR     *leader;
    Uint32     i;

    layer  = &map->layers[1];
    leader = fdActorGetById(MainRoutineStateWork.leaderActorId);

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    slSoundPlay(SE_SANDSTORM);
    fdCameraMoveTo(CAMERA_KEEP, CAMERA_KEEP, CAMERA_KEEP, 0);
    fdCameraMoveWithinMapBounds(toFIXED(344), -1, toFIXED(248), 0);
    fdMapGridCopyMetatilesTo(62, 77, 62, 18, 19, 6);
    slSynch(1);
    fdActorSetSpritePriority(MainRoutineStateWork.leaderActorId, 2);
    leader->motionFlags   = 0;
    leader->y.fixed       = -toFIXED(STATUE_ROOM_RISE);
    leader->groundHeight  = -toFIXED(STATUE_ROOM_RISE);
    layer->offsetY       += -toFIXED(STATUE_ROOM_RISE);
    fdMapGridCenterOnFollowedPoint();
    slSynch(1);
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_CIRCLE);
    fdScriptStartScreenTransition();
    fdMapGridSetShakeFX(toFIXED(1), toFIXED(1), toFIXED(1));
    for (i = 0; i < STATUE_ROOM_RISE * 2; i++)
    {
        leader->y.fixed      += toFIXED(1) / 2;
        leader->groundHeight += toFIXED(1) / 2;
        layer->offsetY       += toFIXED(1) / 2;
        slSynch(2);
    }
    slSoundPlay(SE_STOP_ACTION_SE);
    slSoundPlay(SOUND_FADE_OUT_ACTION_SE);
    fdMapGridSetScreenShake(0, 0, 0);
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_LEADER);
    fdActorGetById(MainRoutineStateWork.leaderActorId)->priorityFlags |=
        ACTOR_PRIORITY_AUTOMATIC;
    fdMapGridCopyMetatilesTo(62, 69, 62, 18, 19, 6);
    slSynch(1);
    fdScriptEnd();
}

// Using the Sea God's Tear on the crystal statue in the room above the island
// takes Felix back down: he turns to face south, the statue's platform sinks
// into the floor with him, the screen closes round him, and he is back on the
// island, where the water drains away (scShrineOfTheSeaGodLowerWater). The
// platform is the ground layer, lowered STATUE_ROOM_RISE pixels with him.
static void scShrineOfTheSeaGodSinkWithWater(void)
{
    MAP_STATE *map = RamHeapSlots->mapGrid;
    MAP_LAYER *layer;
    ACTOR     *actor;
    Uint32     i;

    layer = &map->layers[1];
    actor = fdActorGetById(MainRoutineStateWork.leaderActorId);

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdCameraMoveTo(CAMERA_KEEP, CAMERA_KEEP, CAMERA_KEEP, 0);
    fdCameraMoveWithinMapBounds(toFIXED(344), -1, toFIXED(248), 1);
    fdMapGridCopyMetatilesTo(62, 77, 62, 18, 19, 6);
    fdActorFaceDirectionById(
        MainRoutineStateWork.leaderActorId, FACING_SOUTH, 20);
    fdActorSetSpritePriority(MainRoutineStateWork.leaderActorId, 2);
    actor->motionFlags = 0;
    slSoundPlay(SE_AMBIENT_STREAM);
    fdMapGridSetShakeFX(toFIXED(1), toFIXED(1), toFIXED(1));
    for (i = 0; i < STATUE_ROOM_RISE * 2; i++)
    {
        actor->y.fixed      -= toFIXED(1) / 2;
        actor->groundHeight -= toFIXED(1) / 2;
        layer->offsetY      -= toFIXED(1) / 2;
        slSynch(2);
        if (i == STATUE_ROOM_RISE * 2 - STATUE_ROOM_CLOSE_STEPS)
        {
            FieldStateWork->transition =
                SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_CIRCLE);
            fdScriptFinishScreenTransition();
        }
    }
    fdScriptSetExitRequest(
        SHRINE_OF_THE_SEA_GOD_STATUE_SHRINE_OF_THE_SEA_GOD_ISLAND);
}

// Sets up one of the ledge room's puddles, its ice pillar not shown until Frost
// freezes it.
static void scShrineOfTheSeaGodSetUpPuddle(Sint32 actor)
{
    fdActorDisableById(actor);
    fdActorGetById(actor)->priorityFlags |= ACTOR_PRIORITY_IGNORES_RISES;
}

// Frost on the westernmost of the three puddles west of Breath's ledge,
// metatile (8, 18), freezes it into a pillar of ice. Felix hops along the three
// ice pillars to the way out at the room's north-west, metatile (7, 12), to the
// exterior, with the pillar over the hole; each frozen metatile is given the
// hop of the spare metatile in the map's corner, (0, 0).
static void scShrineOfTheSeaGodFreezeFirstPuddle(void)
{
    fdMapGridCopyMetatileAttributes(0, 0, 1, 1, 8, 18);
    slGameFlagSet(FLAG_SHRINE_FIRST_PUDDLE_FROZEN);
}

// Frost on the puddle two metatiles east of the first, metatile (10, 18), the
// south one of the pair beside it, freezes it into a pillar of ice to hop
// along.
static void scShrineOfTheSeaGodFreezeSecondPuddle(void)
{
    fdMapGridCopyMetatileAttributes(0, 0, 1, 1, 10, 18);
    slGameFlagSet(FLAG_SHRINE_SECOND_PUDDLE_FROZEN);
}

// Frost on the north puddle of that pair, metatile (10, 17), freezes it into a
// pillar of ice to hop along.
static void scShrineOfTheSeaGodFreezeThirdPuddle(void)
{
    fdMapGridCopyMetatileAttributes(0, 0, 1, 1, 10, 17);
    slGameFlagSet(FLAG_SHRINE_THIRD_PUDDLE_FROZEN);
}

// Move lifts the room's torch, or in the crossroads its stone pillar.
static void scShrineOfTheSeaGodLiftBlock(void)
{
    fdActorLiftTargetBlock(ShrineOfTheSeaGodPushedActors);
}

// Sets the torch down, noting whether it stands against the north wall where it
// traps Breath.
static void scShrineOfTheSeaGodSetDownTorch(void)
{
    ACTOR *actor;

    fdActorPlaceMovedBlock();
    actor = fdActorGetById(ACTOR_TORCH);
    if (FIELD_METATILE(actor->x.fixed) == 21
        && FIELD_METATILE(actor->z.fixed) == 13)
        slGameFlagSet(FLAG_TORCH_AT_NORTH_WALL);
    else
        slGameFlagClear(FLAG_TORCH_AT_NORTH_WALL);
}

// Sets the crossroads' stone pillar down; pushed all the way west, it stays
// there.
static void scShrineOfTheSeaGodMovePillar(void)
{
    ACTOR *actor = fdActorGetById(ACTOR_CROSSROADS_PILLAR);

    fdActorPlaceMovedBlock();
    if (FIELD_METATILE(actor->x.fixed) == 12)
        slGameFlagSet(FLAG_CROSSROADS_PILLAR_MOVED);
}

// Lets a pillar fall to the ground with a thump.
static void scShrineOfTheSeaGodDropPillar(ACTOR *actor)
{
    actor->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    do
    {
        slSynch(1);
    } while (actor->velocityY != 0);
    slSoundPlay(SE_THUMP);
    slSynch(10);
    actor->motionFlags = 0;
}

// Pushed onto the hole, the pillar drops in and fills it.
static void scShrineOfTheSeaGodPushPillarIntoHole(void)
{
    ACTOR *actor = fdActorGetById(ACTOR_EXTERIOR_PILLAR);
    Sint32 z     = FIELD_METATILE(actor->z.fixed);

    if (z == 16)
    {
        fdScriptStart();
        fdScriptEndLastingPsynergy(0);
        scShrineOfTheSeaGodDropPillar(actor);
        fdMapCopyMetatileAttributeRect(0, 0, 1, 1, 15, z);
        fdActorSetSpritePriority(ACTOR_EXTERIOR_PILLAR, 3);
        fdScriptEnd();
        slGameFlagSet(FLAG_PILLAR_IN_HOLE);
    }
}

// The crossroads' event: its bridges are drawn under the leader when he is up
// on them, in front of him below.
static void scShrineOfTheSeaGodLayerCrossroadsBridges(void)
{
    ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    Uint32 id;

    for (id = ACTOR_CROSSROADS_LOG_BRIDGE;
         id <= ACTOR_CROSSROADS_BROKEN_BRIDGE_ENDS;
         id++)
    {
        ACTOR *actor = fdActorGetById(id);

        if (leader->y.fixed > toFIXED(16))
        {
            fdActorSetSpritePriority(id, 2);
            actor->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;
        }
        else
        {
            fdActorSetSpritePriority(id, 1);
            actor->priorityFlags &= ~ACTOR_PRIORITY_UNDERFOOT;
        }
    }
}

// Notes whether the leader stands on the upper level of the room.
static void scShrineOfTheSeaGodTrackUpperLevel(void)
{
    ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);

    fdActorGetMetatileIndex(leader);
    if (leader->y.fixed < toFIXED(16))
        MainRoutineStateWork.onUpperLevel = 0;
    else
        MainRoutineStateWork.onUpperLevel = 1;
}

// The ledge room's event: the puddles are drawn behind or in front of the
// leader by where it stands.
static void scShrineOfTheSeaGodLayerPuddles(void)
{
    ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    FIXED  y;
    FIXED  z;

    y = leader->y.fixed;
    if (y < toFIXED(16))
    {
        z = leader->z.fixed;
        if (z < toFIXED(296))
        {
            fdActorSetSpritePriority(ACTOR_FIRST_PUDDLE, 1);
            fdActorSetSpritePriority(ACTOR_SECOND_PUDDLE, 1);
            fdActorSetSpritePriority(ACTOR_THIRD_PUDDLE, 2);
        }
        else
        {
            fdActorSetSpritePriority(ACTOR_FIRST_PUDDLE, 2);
            fdActorSetSpritePriority(ACTOR_SECOND_PUDDLE, 2);
            fdActorSetSpritePriority(ACTOR_THIRD_PUDDLE, 3);
        }
    }
    else
    {
        fdActorSetSpritePriority(ACTOR_FIRST_PUDDLE, 2);
        fdActorSetSpritePriority(ACTOR_SECOND_PUDDLE, 2);
        fdActorSetSpritePriority(ACTOR_THIRD_PUDDLE, 3);
    }
}

// Keeps the marker on the torch's flame, 20 pixels up, as Move carries the
// torch.
static void scShrineOfTheSeaGodKeepFlameOnTorch(void)
{
    ACTOR *torch  = fdActorGetById(ACTOR_TORCH);
    ACTOR *marker = fdActorGetById(ACTOR_TORCH_FLAME_MARKER);

    SET_ACTOR_POSITION(marker, torch->x.fixed, toFIXED(20), torch->z.fixed);
}

// field_actors.c's priority update answers what ACTOR_PRIORITY_IGNORES_RISES
// does: with it, an actor takes only the priority of the metatiles under its
// feet, and ground rising a metatile or two in front of it never puts it
// further back. Unused: lets the leader be put behind rising ground again,
// undoing what the exterior sets on arrival (ACTOR_PRIORITY_IGNORES_RISES).
static UNUSED void scShrineOfTheSeaGodClearLeaderIgnoresRises(void)
{
    fdActorGetById(MainRoutineStateWork.leaderActorId)->priorityFlags &=
        ~ACTOR_PRIORITY_IGNORES_RISES;
}

// Unused: keeps the leader in front of rising ground, as the exterior does.
static UNUSED void scShrineOfTheSeaGodSetLeaderIgnoresRises(void)
{
    fdActorGetById(MainRoutineStateWork.leaderActorId)->priorityFlags |=
        ACTOR_PRIORITY_IGNORES_RISES;
}

// Draws (show 1) or stops drawing the exterior's three unseen blocks.
static void scShrineOfTheSeaGodSetBlocksShown(Sint32 show)
{
    if (MainRoutineStateWork.next == SCENE_SHRINE_OF_THE_SEA_GOD_EXTERIOR)
        scActorsSetDrawn(show,
                         ACTOR_EXTERIOR_FIRST_BLOCK,
                         ACTOR_EXTERIOR_THIRD_BLOCK - ACTOR_EXTERIOR_FIRST_BLOCK
                             + 1);
}

// Unused: draws the exterior's unseen blocks and notes them shown.
static UNUSED void scShrineOfTheSeaGodShowBlocks(void)
{
    scShrineOfTheSeaGodSetBlocksShown(1);
    slGameFlagSet(FLAG_BLOCKS_SHOWN);
}

// Stops drawing the exterior's unseen blocks.
static void scShrineOfTheSeaGodHideBlocks(void)
{
    scShrineOfTheSeaGodSetBlocksShown(0);
    slGameFlagClear(FLAG_BLOCKS_SHOWN);
}

#include "shared/actors_set_hidden.c"

// Nothing visible happens when Felix steps onto a metatile at the end of one of
// the crossroads' bridges or by its north doorways. The game sets him to be
// drawn in front of the bridges from then on, so that he shows on top of the
// one he walks across, until he comes down the ladder below them.
static void scShrineOfTheSeaGodDrawLeaderInFront(void)
{
    fdActorSetSpritePriority(MainRoutineStateWork.leaderActorId, 1);
    slGameFlagSet(FLAG_LEADER_IN_FRONT);
}

// Nothing visible happens when Felix comes down to the foot of the crossroads'
// ladder below the bridges, metatile (29, 22). The game lets the ground under
// him decide again how he is drawn, so that he passes behind the bridges
// overhead.
static void scShrineOfTheSeaGodDrawLeaderBehind(void)
{
    fdActorSetSpritePriority(MainRoutineStateWork.leaderActorId, 2);
    fdActorGetById(MainRoutineStateWork.leaderActorId)->priorityFlags |=
        ACTOR_PRIORITY_AUTOMATIC;
    slGameFlagClear(FLAG_LEADER_IN_FRONT);
}

#include "../field/field_effect_advance_motion.c"

// The broken bridge's middle less the leader's place, 16.16 pixels, as he rocks
// on it.
FIXED       ShrineOfTheSeaGodBridgeOffset[3] BSS_DATA;

// On a broken bridge's middle the leader sways twice, the middle dipping under
// him, and loses his shadow; the middle's place against him is kept for the
// fall (scShrineOfTheSeaGodKeepWithLeader).
static void scShrineOfTheSeaGodRockOnBridge(ACTOR *leader, ACTOR *middle)
{
    SPR   *sprite = leader->sprite;
    Uint32 n;
    Uint32 i;

    fdEffectSetAttached(MainRoutineStateWork.leaderActorId,
                        ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    slSoundPlay(SE_HIDDEN_PASSAGE_OPEN);
    leader->motionFlags = 0;
    for (n = 0; n <= 1; n++)
    {
        middle->y.fixed -= toFIXED(1);
        for (i = 0; i <= 3; i++)
        {
            sprite->rotation += TRIG_TURN / 512;
            slSynch(1);
        }
        middle->y.fixed += toFIXED(1);
        for (i = 0; i <= 7; i++)
        {
            sprite->rotation -= TRIG_TURN / 512;
            slSynch(1);
        }
        middle->y.fixed -= toFIXED(1);
        for (i = 0; i <= 3; i++)
        {
            sprite->rotation += TRIG_TURN / 512;
            slSynch(1);
        }
    }
    middle->y.fixed += toFIXED(1);
    slSynch(20);
    ShrineOfTheSeaGodBridgeOffset[0] = middle->x.fixed - leader->x.fixed;
    ShrineOfTheSeaGodBridgeOffset[1] = middle->y.fixed - leader->y.fixed;
    ShrineOfTheSeaGodBridgeOffset[2] = middle->z.fixed - leader->z.fixed;
    fdActorSetSpriteFlags(fdActorGetById(MainRoutineStateWork.leaderActorId),
                          0);
}

// Keeps a broken bridge's middle where it lies against the leader as he falls.
static void scShrineOfTheSeaGodKeepWithLeader(ACTOR *actor)
{
    ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    FIXED *offset = ShrineOfTheSeaGodBridgeOffset;

    SET_ACTOR_POSITION(actor,
                       leader->x.fixed + offset[0],
                       leader->y.fixed + offset[1],
                       leader->z.fixed + offset[2]);
}

// The event that carries the crossroads' broken bridge's middle along with the
// leader.
static void scShrineOfTheSeaGodKeepCrossroadsBridgeWithLeader(void)
{
    scShrineOfTheSeaGodKeepWithLeader(
        fdActorGetById(ACTOR_CROSSROADS_BROKEN_BRIDGE_MIDDLE));
}

void scFieldEffectSpawn(Sint32                x,
                        Sint32                y,
                        Sint32                z,
                        Sint32                velocityX,
                        Sint32                velocityY,
                        Sint32                velocityZ,
                        Uint32                flags,
                        const EFFECT_OPTIONS *options);

// The spray the crossroads' bridge throws up as it hits the water: a drop every
// sixteenth of a turn, the first direction thrown twice.
#define SPRAY_DIRECTIONS 16

// On the crossroads' broken bridge the leader sways until its middle drops with
// him into the water below, throwing up spray, and tips there.
static void scShrineOfTheSeaGodBreakCrossroadsBridge(void)
{
    ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    ACTOR *middle = fdActorGetById(ACTOR_CROSSROADS_BROKEN_BRIDGE_MIDDLE);
    SPR   *sprite = middle->sprite;
    EFFECT_OPTIONS options;
    Uint32         i;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdActorWalkToAndWaitById(MainRoutineStateWork.leaderActorId, 408, 328);
    scShrineOfTheSeaGodRockOnBridge(leader, middle);
    fdMapGridCopyMetatileAttributes(0, 50, 3, 1, 24, 70);
    slGameFlagSet(FLAG_CROSSROADS_BRIDGE_BROKEN);
    slSynch(1);
    leader->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    fdActorSetSpritePriority(ACTOR_CROSSROADS_BROKEN_BRIDGE_MIDDLE, 3);
    middle->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;
    scFieldSetTickEvent(scShrineOfTheSeaGodKeepCrossroadsBridgeWithLeader,
                        EVENT_PASS_TICK);
    do
        slSynch(1);
    while (leader->velocityY != 0);
    slSoundPlay(SE_TOPPLE);
    fdMapGridSetShakeFX(toFIXED(1), toFIXED(2), toFIXED(1));
    options.palette     = SPRITE_COLOR_WHITE;
    options.update      = fdEffectAdvanceMotion;
    options.startScaleX = toFIXED(64) / 100;
    options.startScaleY = toFIXED(64) / 100;
    for (i = 0; i <= SPRAY_DIRECTIONS;)
    {
        FIXED velocity[3];

        velocity[0]  = slCos(i * (TRIG_TURN / SPRAY_DIRECTIONS));
        velocity[1]  = 0;
        velocity[2]  = slSin(i * (TRIG_TURN / SPRAY_DIRECTIONS));
        velocity[0] += velocity[0] >> 1;
        velocity[0] += slRandomBelow(toFIXED(3) / 4);
        i++;
        velocity[0] += -(toFIXED(3) / 8);
        velocity[2] += slRandomBelow(toFIXED(3) / 8) - toFIXED(3) / 16;
        scFieldEffectSpawn(leader->x.fixed,
                           leader->y.fixed - toFIXED(4),
                           leader->z.fixed,
                           velocity[0],
                           velocity[1],
                           velocity[2],
                           EFFECT_USE_UPDATE | EFFECT_USE_START_SCALE
                               | EFFECT_USE_PALETTE | EFFECT_SCRIPT_MEDIUM,
                           &options);
    }
    leader->velocityY = toFIXED(4);
    slSynch(2);
    fdMapGridSetShakeFX(-1, -1, toFIXED(9) / 10);
    slCloseEvent(scShrineOfTheSeaGodKeepCrossroadsBridgeWithLeader);
    for (i = 0; i < 8; i++)
    {
        sprite->rotation += TRIG_TURN / 128;
        middle->z.fixed  += toFIXED(1);
        slSynch(1);
    }
    fdMapGridWaitForShakeToSettle();
    fdActorSetSpriteFlags(fdActorGetById(MainRoutineStateWork.leaderActorId),
                          SPRITE_FLAG_SHADOW);
    leader->layer = 0;
    slSynch(10);
    fdScriptEnd();
}

// Waits for the leader, falling with a broken bridge's middle, to land in the
// stream, then throws up the bridge's two splashes there; bridge counts the
// splashes from ACTOR_FIRST_BRIDGE_SPLASH.
static void scShrineOfTheSeaGodLandBrokenBridge(ACTOR *actor, Sint32 bridge)
{
    do
    {
        slSynch(1);
    } while (actor->velocityY != 0);
    slSoundPlay(SE_LOG_FALL);
    fdActorSetSpritePriority(ACTOR_FIRST_BRIDGE_SPLASH + bridge, 3);
    fdActorSetSpritePriority(ACTOR_FIRST_BRIDGE_OTHER_SPLASH + bridge, 3);
    fdActorSetPosAndResetMotion(
        fdActorGetById(ACTOR_FIRST_BRIDGE_SPLASH + bridge),
        actor->x.fixed,
        0,
        actor->z.fixed);
    fdActorSetPosAndResetMotion(
        fdActorGetById(ACTOR_FIRST_BRIDGE_OTHER_SPLASH + bridge),
        actor->x.fixed,
        0,
        actor->z.fixed - toFIXED(16));
    fdActorSetAnimationById(ACTOR_FIRST_BRIDGE_SPLASH + bridge, 1);
    fdActorSetAnimationById(ACTOR_FIRST_BRIDGE_OTHER_SPLASH + bridge, 1);
    slSynch(20);
}

// The event that carries the broken bridges room's first broken bridge's middle
// along with the leader.
static void scShrineOfTheSeaGodKeepFirstBridgeWithLeader(void)
{
    scShrineOfTheSeaGodKeepWithLeader(
        fdActorGetById(ACTOR_FIRST_BROKEN_BRIDGE_MIDDLE));
}

// On the broken bridges room's first broken bridge the leader sways until its
// middle drops with him into the stream, which carries him south on it.
static void scShrineOfTheSeaGodBreakFirstBridge(void)
{
    ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    ACTOR *middle = fdActorGetById(ACTOR_FIRST_BROKEN_BRIDGE_MIDDLE);

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdActorWalkToAndWaitById(MainRoutineStateWork.leaderActorId, 328, 216);
    scShrineOfTheSeaGodRockOnBridge(leader, middle);
    fdMapCopyMetatileAttributeRect(0, 0, 3, 1, 19, 13);
    fdMapCopyMetatileAttributeRect(40, 0, 2, 1, 19, 33);
    slSynch(1);
    leader->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    fdActorSetSpritePriority(ACTOR_FIRST_BROKEN_BRIDGE_MIDDLE, 3);
    middle->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;
    scFieldSetTickEvent(scShrineOfTheSeaGodKeepFirstBridgeWithLeader,
                        EVENT_PASS_TICK);
    scShrineOfTheSeaGodLandBrokenBridge(leader, 0);
    // Down in the stream, the bridges it passes under are drawn over him.
    fdActorSetSpritePriority(ACTOR_BROKEN_BRIDGES_SECOND_BRIDGE, 1);
    fdActorGetById(ACTOR_BROKEN_BRIDGES_SECOND_BRIDGE)->priorityFlags &=
        ~ACTOR_PRIORITY_UNDERFOOT;
    fdActorSetSpritePriority(ACTOR_BROKEN_BRIDGES_FOURTH_BRIDGE, 1);
    fdActorGetById(ACTOR_BROKEN_BRIDGES_FOURTH_BRIDGE)->priorityFlags &=
        ~ACTOR_PRIORITY_UNDERFOOT;
    leader->motionFlags = 0;
    fdActorSetSpriteFlags(fdActorGetById(MainRoutineStateWork.leaderActorId),
                          SPRITE_FLAG_SHADOW);
    fdActorSetSpeedAndAcceleration(
        MainRoutineStateWork.leaderActorId, 0.6, 0.1);
    fdActorMoveToAndWaitById(MainRoutineStateWork.leaderActorId, 328, 224);
    fdActorMoveToAndWait(MainRoutineStateWork.leaderActorId, 321, 256);
    fdActorSetHorizontalPosWithTerrain(ACTOR_FIRST_BRIDGE_SPLASH, 0, 0);
    fdActorSetHorizontalPosWithTerrain(ACTOR_FIRST_BRIDGE_OTHER_SPLASH, 0, 0);
    fdActorMoveToAndWait(MainRoutineStateWork.leaderActorId, 321, 320);
    fdActorMoveToAndWait(MainRoutineStateWork.leaderActorId, 321, 400);
    fdActorMoveToAndWait(MainRoutineStateWork.leaderActorId, 321, 480);
    fdActorMoveToAndWaitById(MainRoutineStateWork.leaderActorId, 321, 536);
    slSoundPlay(SE_RATTLE);
    fdActorSetSpritePriority(ACTOR_BROKEN_BRIDGES_SECOND_BRIDGE, 2);
    fdActorGetById(ACTOR_BROKEN_BRIDGES_SECOND_BRIDGE)->priorityFlags |=
        ACTOR_PRIORITY_UNDERFOOT;
    fdActorSetSpritePriority(ACTOR_BROKEN_BRIDGES_FOURTH_BRIDGE, 2);
    fdActorGetById(ACTOR_BROKEN_BRIDGES_FOURTH_BRIDGE)->priorityFlags |=
        ACTOR_PRIORITY_UNDERFOOT;
    leader->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    slCloseEvent(scShrineOfTheSeaGodKeepFirstBridgeWithLeader);
    slSynch(1);
    fdScriptEnd();
    slGameFlagSet(FLAG_FIRST_BRIDGE_BROKEN);
}

// The event that carries the broken bridges room's second broken bridge's
// middle along with the leader.
static void scShrineOfTheSeaGodKeepSecondBridgeWithLeader(void)
{
    scShrineOfTheSeaGodKeepWithLeader(
        fdActorGetById(ACTOR_SECOND_BROKEN_BRIDGE_MIDDLE));
}

// On the broken bridges room's second broken bridge the leader sways until its
// middle drops with him into the stream, which carries him a little way south.
static void scShrineOfTheSeaGodBreakSecondBridge(void)
{
    ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    ACTOR *middle = fdActorGetById(ACTOR_SECOND_BROKEN_BRIDGE_MIDDLE);

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdActorWalkToAndWait(MainRoutineStateWork.leaderActorId, 408, 360);
    scShrineOfTheSeaGodRockOnBridge(leader, middle);
    fdMapCopyMetatileAttributeRect(0, 0, 3, 1, 24, 22);
    fdMapCopyMetatileAttributeRect(40, 0, 2, 1, 24, 24);
    slSynch(1);
    leader->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    fdActorSetSpritePriority(ACTOR_SECOND_BROKEN_BRIDGE_MIDDLE, 3);
    middle->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;
    scFieldSetTickEvent(scShrineOfTheSeaGodKeepSecondBridgeWithLeader,
                        EVENT_PASS_TICK);
    scShrineOfTheSeaGodLandBrokenBridge(
        leader, ACTOR_SECOND_BRIDGE_SPLASH - ACTOR_FIRST_BRIDGE_SPLASH);
    fdActorSetSpriteFlags(fdActorGetById(MainRoutineStateWork.leaderActorId),
                          SPRITE_FLAG_SHADOW);
    fdActorSetSpeedAndAcceleration(
        MainRoutineStateWork.leaderActorId, 0.6, 0.1);
    fdActorMoveToAndWaitById(MainRoutineStateWork.leaderActorId, 406, 360);
    fdActorMoveToAndWaitById(MainRoutineStateWork.leaderActorId, 400, 392);
    slSoundPlay(SE_RATTLE);
    fdActorSetHorizontalPosWithTerrain(ACTOR_SECOND_BRIDGE_SPLASH, 0, 0);
    fdActorSetHorizontalPosWithTerrain(ACTOR_SECOND_BRIDGE_OTHER_SPLASH, 0, 0);
    slCloseEvent(scShrineOfTheSeaGodKeepSecondBridgeWithLeader);
    slSynch(1);
    fdScriptEnd();
    slGameFlagSet(FLAG_SECOND_BRIDGE_BROKEN);
}

// Reveal shows the seventh stepping stone in the hexagon of rocks.
static void scShrineOfTheSeaGodRevealStone(void)
{
    fdMapGridCopyMetatilesTo(42, 1, 15, 14, 1, 2);
    fdMapGridCopyMetatileAttributes(0, 0, 1, 1, 15, 14);
}

// As Reveal fades, the seventh stone is hidden again.
static void scShrineOfTheSeaGodHideStone(void)
{
    fdMapGridCopyMetatilesTo(15, 9, 15, 14, 1, 2);
    fdMapGridCopyMetatileAttributes(14, 14, 1, 1, 15, 14);
}

// Back in the entrance, Riki tries to throw the rope up to Tavi again, misses
// and goes off; Kraden joins the leader.
static void scShrineOfTheSeaGodThrowRopeAgain(void)
{
    ACTOR *leader;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdScriptSetMessageId((Sint32)MsgFieldRopeThrownAgain);
    // "All right! I'm gonna throw the rope again!"
    fdScriptShowMessageAndWait(SPEAKER_PORTRAIT_RIGHT | ACTOR_RIKI, 0);
    fdActorSetSpeed(MainRoutineStateWork.leaderActorId, 0.8);
    fdActorSetSpeed(ACTOR_ENTRANCE_KRADEN, 0.8);
    fdActorWalkToAndWait(MainRoutineStateWork.leaderActorId, 272, 336);
    fdActorFaceDirection(MainRoutineStateWork.leaderActorId, FACING_NORTH, 0);
    fdActorSetHorizontalPosWithTerrain(
        ACTOR_ENTRANCE_KRADEN, toFIXED(272), toFIXED(336));
    slSynch(1);
    fdActorWalkToAndWait(ACTOR_ENTRANCE_KRADEN, 256, 336);
    fdActorFaceDirectionById(ACTOR_ENTRANCE_KRADEN, FACING_EAST, 0);
    fdActorFaceDirection(MainRoutineStateWork.leaderActorId, FACING_WEST, 40);
    fdActorFaceDirection(ACTOR_ENTRANCE_KRADEN, FACING_NORTH_NORTHEAST, 0);
    fdActorFaceDirectionById(
        MainRoutineStateWork.leaderActorId, FACING_NORTH, 0);
    fdCameraMoveTo(CAMERA_KEEP, CAMERA_KEEP, CAMERA_KEEP, 0);
    fdCameraSetSpeed(4.8);
    fdCameraMoveTo(288, CAMERA_KEEP, 126, 1);
    fdCameraWaitForArrival();
    fdActorJump(ACTOR_TAVI, 4, 20);
    // "Just don't miss this time!"
    fdScriptShowMessage(SPEAKER_WINDOW_BELOW | ACTOR_TAVI, 0);
    fdActorSetAnimationAndWait(ACTOR_RIKI, 3);
    fdScriptWait(20);
    fdActorRunRepeatedMotion(ACTOR_RIKI, 2);
    fdActorJump(ACTOR_RIKI, 6, 80);
    // "Aww, no! You missed again!"
    fdScriptShowMessage(SPEAKER_WINDOW_BELOW | ACTOR_TAVI, 0);
    fdActorSetAnimationById(ACTOR_RIKI, 4);
    // "Sorry, Tavi... I can't do it!"
    fdScriptShowMessage(SPEAKER_WINDOW_ABOVE | ACTOR_RIKI, 0);
    fdActorFaceDirection(ACTOR_TAVI, FACING_SOUTH_SOUTHEAST, 0);
    scFieldActorShowEmote(ACTOR_TAVI, EMOTE_IN_FRONT | EMOTE_SWEAT_DROP, 20);
    // "I thought I got lucky when that wave carried me up here..."
    fdScriptShowMessage(SPEAKER_WINDOW_BELOW | ACTOR_TAVI, 0);
    // "What are you, crazy? It knocked you stupid for a good ten minutes!"
    fdScriptShowMessage(SPEAKER_WINDOW_ABOVE | ACTOR_RIKI, 0);
    fdActorFaceDirectionById(ACTOR_TAVI, FACING_EAST, 0);
    fdEffectSetAttached(ACTOR_TAVI,
                        ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    fdScriptWait(20);
    // "Yeah, yeah! Just find some way to get me down from here!"
    fdScriptShowMessageAndWait(SPEAKER_WINDOW_BELOW | ACTOR_TAVI, 0);
    fdActorSetAnimationAndWait(ACTOR_RIKI, 3);
    // "Fine! Just don't jump down or do anything dumb, OK?"
    fdScriptShowMessageAndWait(SPEAKER_WINDOW_ABOVE | ACTOR_RIKI, 0);
    fdCameraSetSpeed(3.2);
    fdCameraMoveTo(420, CAMERA_KEEP, 200, 1);
    fdActorSetSpeed(ACTOR_RIKI, 1.6);
    fdActorWalkToAndWait(ACTOR_RIKI, 346, 186);
    fdActorWalkToAndWait(ACTOR_RIKI, 374, 192);
    fdActorWalkToAndWait(ACTOR_RIKI, 392, 224);
    fdActorWalkToAndWait(ACTOR_RIKI, 394, 246);
    fdActorWalkToAndWait(ACTOR_RIKI, 420, 268);
    fdActorWalkToAndWait(ACTOR_RIKI, 456, 268);
    fdActorWalkToAndWait(ACTOR_RIKI, 488, 240);
    fdActorWalkToAndWait(ACTOR_RIKI, 488, 226);
    fdActorSetHorizontalPosWithTerrain(ACTOR_RIKI, 0, 0);
    fdCameraSetSpeed(4.8);
    fdCameraMoveWithinMapBounds(toFIXED(264), -1, toFIXED(320), 1);
    fdCameraWaitForArrival();
    fdActorFaceDirectionById(
        MainRoutineStateWork.leaderActorId, FACING_WEST, 0);
    fdActorFaceDirectionById(ACTOR_ENTRANCE_KRADEN, FACING_EAST, 20);
    fdActorSetAnimationById(MainRoutineStateWork.leaderActorId, ANIM_NOD);
    fdActorSetAnimationAndWait(ACTOR_ENTRANCE_KRADEN, 3);
    fdActorSetAnimationById(ACTOR_ENTRANCE_KRADEN, 2);
    leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    if (leader != NULL)
        fdActorSetDestinationById(ACTOR_ENTRANCE_KRADEN,
                                  leader->x.part[0].integer,
                                  leader->z.part[0].integer);
    fdActorWaitForMoveById(ACTOR_ENTRANCE_KRADEN);
    fdActorSetHorizontalPosWithTerrain(ACTOR_ENTRANCE_KRADEN, 0, 0);
    fdActorSetHorizontalPosWithTerrain(ACTOR_TAVI, 0, 0);
    slGameFlagSet(FLAG_RIKI_GAVE_UP);
    fdScriptEnd();
}

static Uint32 ShrineOfTheSeaGodBoysGoHome[];

// Lash ties the boys' rope, Tavi climbs down and both meet the party.
static void   scShrineOfTheSeaGodLashRope(void)
{
    ACTOR      *tavi;
    ACTOR      *leader;
    SPR        *sprite;
    const void *callback;

    if (fdScriptGetFlag(FLAG_TAVI_RESCUED))
        return;
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdCameraGetActor()->motionFlags = 0;
    fdCameraMoveTo(340, CAMERA_KEEP, 176, 1);
    fdActorSetSpeed(MainRoutineStateWork.leaderActorId, 0.8);
    fdActorSetSpeed(ACTOR_ENTRANCE_KRADEN, 0.8);
    fdActorWalkToAndWait(MainRoutineStateWork.leaderActorId, 344, 184);
    fdActorFaceDirection(
        MainRoutineStateWork.leaderActorId, FACING_SOUTHEAST, 0);
    fdActorSetPos(ACTOR_ENTRANCE_KRADEN, 344, 184);
    slSynch(1);
    fdActorWalkToAndWait(ACTOR_ENTRANCE_KRADEN, 356, 196);
    fdActorFaceDirectionAndWait(ACTOR_ENTRANCE_KRADEN, FACING_NORTH_NORTHWEST);
    fdScriptSetMessageId((Sint32)MsgFieldPraiseRopeWork);
    // "Excellent work, Felix!"
    fdScriptShowMessage(ACTOR_ENTRANCE_KRADEN, 0);
    fdActorSetAnimationAndWait(MainRoutineStateWork.leaderActorId, ANIM_NOD);
    // "Hey, the rope!"
    fdScriptShowMessage(ACTOR_TAVI, 0);
    fdActorSetPos(ACTOR_TAVI, 184, 168);
    fdActorFaceDirection(MainRoutineStateWork.leaderActorId, FACING_WEST, 0);
    fdActorFaceDirection(ACTOR_ENTRANCE_KRADEN, FACING_WEST, 0);
    fdCameraSetSpeed(4.8);
    fdCameraMoveTo(232, 64, 176, 1);
    fdActorSetSpeed(ACTOR_TAVI, 1.6);
    fdActorWalkToAndWait(ACTOR_TAVI, 232, 168);
    fdScriptWait(20);
    // "Awesome, Riki! Way to go!"
    fdScriptShowMessage(ACTOR_TAVI, 0);
    fdCameraSetSpeed(1.2);
    fdCameraMoveTo(348, CAMERA_KEEP, 216, 1);
    tavi   = fdActorGetById(ACTOR_TAVI);
    sprite = tavi->sprite;
    fdActorSetSpritePriority(ACTOR_TAVI, 1);
    fdActorSetSpeed(ACTOR_TAVI, 1.6);
    fdActorJump(ACTOR_TAVI, 4, 0);
    fdActorMoveToAndWait(ACTOR_TAVI, 248, 168);
    fdActorSetAnimationById(ACTOR_TAVI, 6);
    tavi->scaleX       = -toFIXED(1);
    sprite->rotation   = TRIG_TURN * 13 / 16;
    tavi->motionFlags  = 0;
    tavi->y.fixed     += toFIXED(6);
    fdActorSetSpriteFlags(fdActorGetById(ACTOR_TAVI), 0);
    fdActorSetSpeed(ACTOR_TAVI, 0.4);
    scFieldActorSetMoveTarget(tavi, 328, 38, 168);
    fdActorWaitForMoveById(ACTOR_TAVI);
    tavi->motionFlags  = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    tavi->groundHeight = toFIXED(32);
    tavi->scaleX       = toFIXED(1);
    sprite->rotation   = 0;
    fdActorSetAnimationById(ACTOR_TAVI, 1);
    fdActorSetSpriteFlags(fdActorGetById(ACTOR_TAVI), SPRITE_FLAG_SHADOW);
    fdActorSetSpeed(ACTOR_TAVI, 1.6);
    fdActorJump(ACTOR_TAVI, 4, 0);
    fdActorMoveToAndWait(ACTOR_TAVI, 328, 184);
    fdActorFaceDirection(ACTOR_TAVI, FACING_EAST, 20);
    scFieldActorShowEmote(ACTOR_TAVI, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 40);
    fdActorSetSpritePriority(ACTOR_TAVI, 2);
    // "Who are you?"
    fdScriptShowMessage(SPEAKER_WINDOW_ABOVE | ACTOR_TAVI, 0);
    // "We're just passing through."
    fdScriptShowMessage(SPEAKER_PORTRAIT_RIGHT | ACTOR_ENTRANCE_KRADEN, 0);
    scFieldActorShowEmote(ACTOR_TAVI, EMOTE_IN_FRONT | EMOTE_QUESTION, 20);
    // "How come you threw me the rope?"
    fdScriptShowMessage(SPEAKER_WINDOW_ABOVE | ACTOR_TAVI, 0);
    fdActorFaceDirection(ACTOR_ENTRANCE_KRADEN, FACING_NORTH_NORTHWEST, 40);
    fdActorFaceDirection(ACTOR_ENTRANCE_KRADEN, FACING_WEST, 0);
    // "We'd heard that you needed some assistance."
    fdScriptShowMessageThenWait(
        SPEAKER_PORTRAIT_RIGHT | ACTOR_ENTRANCE_KRADEN, 0, 60);
    // "Well, whatever. Thanks anyway."
    fdScriptShowMessage(SPEAKER_WINDOW_ABOVE | ACTOR_TAVI, 0);
    fdActorSetAnimationById(ACTOR_TAVI, 3);
    fdActorSetPos(ACTOR_RIKI, 394, 286);
    slSynch(1);
    fdActorSetSpeed(ACTOR_RIKI, 1.6);
    fdActorWalkToAndWait(ACTOR_RIKI, 394, 248);
    fdActorFaceDirection(ACTOR_RIKI, FACING_NORTH_NORTHWEST, 0);
    fdActorJump(ACTOR_RIKI, 4, 20);
    // "Hey, Tavi!"
    fdScriptShowMessage(SPEAKER_WINDOW_ABOVE | ACTOR_RIKI, 0);
    scFieldActorShowEmote(ACTOR_TAVI, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 0);
    fdActorFaceDirection(ACTOR_TAVI, FACING_SOUTH_SOUTHEAST, 0);
    fdActorFaceDirection(
        MainRoutineStateWork.leaderActorId, FACING_SOUTHEAST, 0);
    fdActorFaceDirection(ACTOR_ENTRANCE_KRADEN, FACING_SOUTH_SOUTHEAST, 0);
    fdCameraSetSpeed(4.8);
    fdCameraMoveTo(376, CAMERA_KEEP, 264, 1);
    fdCameraWaitForArrival();
    // "How'd ya get down from there?"
    fdScriptShowMessage(ACTOR_RIKI, 0);
    fdCameraSetSpeed(2.4);
    fdCameraMoveTo(348, CAMERA_KEEP, 216, 1);
    fdActorWatchAndSetScript(MainRoutineStateWork.leaderActorId, ACTOR_RIKI);
    fdActorWatchAndSetScript(ACTOR_ENTRANCE_KRADEN, ACTOR_RIKI);
    fdActorWatchAndSetScript(ACTOR_TAVI, ACTOR_RIKI);
    fdActorWalkToAndWait(ACTOR_RIKI, 394, 220);
    fdActorWalkToAndWait(ACTOR_RIKI, 370, 198);
    fdActorSetSpeed(ACTOR_ENTRANCE_KRADEN, 1.6);
    fdActorMoveToAndWait(ACTOR_ENTRANCE_KRADEN, 368, 180);
    fdActorWatchAndSetScript(ACTOR_ENTRANCE_KRADEN, ACTOR_RIKI);
    fdActorWalkToAndWait(ACTOR_RIKI, 336, 198);
    fdActorFaceDirection(ACTOR_RIKI, FACING_NORTH_NORTHWEST, 0);
    fdActorStop(ACTOR_TAVI);
    // "These guys threw me the rope..."
    fdScriptShowMessage(SPEAKER_WINDOW_ABOVE | ACTOR_TAVI, 0);
    fdActorFaceDirectionById(ACTOR_RIKI, FACING_NORTH_NORTHEAST, 0);
    // "Really? These grown-ups?"
    fdScriptShowMessage(ACTOR_RIKI, 0);
    fdActorFaceDirectionAndWait(ACTOR_RIKI, FACING_NORTH_NORTHWEST);
    fdActorJump(ACTOR_RIKI, 4, 20);
    // "Well, whatever. Now we can go nab that critter we saw!"
    fdScriptShowMessageThenWait(ACTOR_RIKI, 0, 20);
    scFieldActorShowEmote(ACTOR_TAVI, EMOTE_IN_FRONT | EMOTE_ELLIPSIS, 40);
    scFieldActorShowEmote(ACTOR_RIKI, EMOTE_IN_FRONT | EMOTE_QUESTION, 60);
    // "What? What is it?"
    fdScriptShowMessage(ACTOR_RIKI, 0);
    fdActorSetAnimationById(ACTOR_TAVI, 4);
    // "That little guy's so fast, I can't catch him!"
    fdScriptShowMessage(SPEAKER_WINDOW_ABOVE | ACTOR_TAVI, 0);
    scFieldActorShowEmote(ACTOR_RIKI, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 20);
    // "Do you think we could catch him together?"
    fdScriptShowMessage(ACTOR_RIKI, 0);
    fdActorFaceDirection(ACTOR_TAVI, FACING_WEST, 20);
    // "Well, yeah, except that every time I'm about to grab him, he flies off!"
    fdScriptShowMessage(SPEAKER_WINDOW_ABOVE | ACTOR_TAVI, 0);
    fdActorFaceDirection(ACTOR_RIKI, FACING_WEST, 0);
    // "So I guess it wouldn't matter if we worked together or not."
    fdScriptShowMessage(ACTOR_RIKI, 0);
    fdActorSetAnimationAndWait(ACTOR_TAVI, 4);
    // "Yeah, I guess not."
    fdScriptShowMessage(SPEAKER_WINDOW_ABOVE | ACTOR_TAVI, 0);
    scFieldActorShowEmote(ACTOR_RIKI, EMOTE_IN_FRONT | EMOTE_SWEAT_DROP, 40);
    // "Well, that's too bad."
    fdScriptShowMessage(ACTOR_RIKI, 0);
    scFieldActorShowEmote(ACTOR_RIKI, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 0);
    scFieldActorShowEmote(ACTOR_TAVI, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 0);
    fdActorFaceDirection(ACTOR_RIKI, FACING_NORTH_NORTHWEST, 0);
    fdActorFaceDirection(ACTOR_TAVI, FACING_SOUTH_SOUTHEAST, 40);
    fdActorJump(ACTOR_TAVI, 4, 40);
    // "Hey, I'm really hungry! I haven't eaten since before I got stuck!"
    fdScriptShowMessage(SPEAKER_WINDOW_ABOVE | ACTOR_TAVI, 0);
    fdActorSetAnimationById(ACTOR_RIKI, 3);
    // "Yeah, same here... My stomach's growling up a storm!"
    fdScriptShowMessage(ACTOR_RIKI, 0);
    fdActorSetAnimationAndWait(ACTOR_TAVI, 3);
    // "Let's go home, Riki."
    fdScriptShowMessage(SPEAKER_WINDOW_ABOVE | ACTOR_TAVI, 0);
    // "Sounds good, Tavi."
    fdScriptShowMessage(ACTOR_RIKI, 0);
    fdActorSetAnimationById(ACTOR_RIKI, 3);
    fdActorSetAnimationAndWait(ACTOR_TAVI, 3);
    fdActorSetSpeed(ACTOR_RIKI, 1.2);
    fdActorSetSpeed(ACTOR_TAVI, 1.2);
    callback = ShrineOfTheSeaGodBoysGoHome;
    fdActorSetMovementTypeById(ACTOR_RIKI, callback);
    fdScriptWait(10);
    fdActorSetMovementTypeAndWaitById(ACTOR_TAVI, callback);
    fdScriptWait(40);
    fdActorStop(MainRoutineStateWork.leaderActorId);
    fdActorStop(ACTOR_ENTRANCE_KRADEN);
    slSynch(1);
    // "They're gone..."
    fdScriptShowMessageThenWait(ACTOR_ENTRANCE_KRADEN, 0, 40);
    fdActorSetPosFX(ACTOR_TAVI, 0, 0);
    fdActorSetPosFX(ACTOR_RIKI, 0, 0);
    // "Well, it was good of you to help them."
    fdScriptShowMessage(ACTOR_ENTRANCE_KRADEN, 0);
    fdActorFaceDirection(MainRoutineStateWork.leaderActorId, FACING_EAST, 0);
    fdActorFaceDirection(ACTOR_ENTRANCE_KRADEN, FACING_WEST, 20);
    // "We should be going, too."
    fdScriptShowMessage(ACTOR_ENTRANCE_KRADEN, 0);
    fdActorSetAnimationById(ACTOR_ENTRANCE_KRADEN, 2);
    leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    if (leader != NULL)
        fdActorSetDestinationById(ACTOR_ENTRANCE_KRADEN,
                                  FIXEDtoINT(leader->x.fixed),
                                  FIXEDtoINT(leader->z.fixed));
    fdActorWaitForMoveById(ACTOR_ENTRANCE_KRADEN);
    fdActorSetPosFX(ACTOR_ENTRANCE_KRADEN, 0, 0);
    slGameFlagSet(FLAG_TAVI_RESCUED);
    fdScriptEnd();
}

// Breath, first seen in the crossroads, startles and runs east.
static void scShrineOfTheSeaGodDjinniFleesEast(void)
{
    Uint8 off = 0;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdCameraGetActor()->motionFlags = off;
    fdCameraMoveWithinMapBounds(toFIXED(480), toFIXED(32), toFIXED(340), 1);
    fdCameraWaitForArrival();
    fdActorFaceActorById(
        ACTOR_CROSSROADS_BREATH, MainRoutineStateWork.leaderActorId, 0);
    fdActorShowEmoteById(
        ACTOR_CROSSROADS_BREATH, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 40);
    fdActorSetSpritePriority(ACTOR_CROSSROADS_BREATH, 1);
    fdActorGetById(ACTOR_CROSSROADS_BREATH)->motionFlags = off;
    fdActorSetSpeed(ACTOR_CROSSROADS_BREATH, 1.6);
    fdActorWalkToAndWait(ACTOR_CROSSROADS_BREATH, 500, 344);
    fdActorWalkToAndWait(ACTOR_CROSSROADS_BREATH, 580, 344);
    fdActorWatchAndSetScript(ACTOR_CROSSROADS_BREATH,
                             MainRoutineStateWork.leaderActorId);
    fdScriptWait(20);
    slGameFlagSet(FLAG_DJINNI_FLED_EAST);
    fdScriptEnd();
}

// In the crossroads, Breath flees south out of the room.
static void scShrineOfTheSeaGodDjinniFleesSouth(void)
{
    Uint8 off = 0;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdActorStop(ACTOR_CROSSROADS_BREATH);
    fdCameraGetActor()->motionFlags = off;
    fdCameraMoveWithinMapBounds(toFIXED(564), toFIXED(32), toFIXED(344), 1);
    fdCameraWaitForArrival();
    fdActorFaceActorById(
        ACTOR_CROSSROADS_BREATH, MainRoutineStateWork.leaderActorId, 0);
    fdActorShowEmoteById(
        ACTOR_CROSSROADS_BREATH, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 40);
    fdActorSetSpritePriority(ACTOR_CROSSROADS_BREATH, 1);
    fdActorGetById(ACTOR_CROSSROADS_BREATH)->motionFlags = off;
    fdActorSetSpeed(ACTOR_CROSSROADS_BREATH, 1.6);
    fdActorWalkToAndWait(ACTOR_CROSSROADS_BREATH, 616, 376);
    fdActorWalkToAndWait(ACTOR_CROSSROADS_BREATH, 616, 460);
    fdActorSetHorizontalPosWithTerrain(ACTOR_CROSSROADS_BREATH, 0, 0);
    fdScriptWait(20);
    slGameFlagSet(FLAG_DJINNI_FLED_SOUTH);
    fdScriptEnd();
}

// The Djinni runs up from the south stairs, under the bridge, and waits by the
// ledge.
static void scShrineOfTheSeaGodDjinniRunsNorth(void)
{
    ACTOR *bridge = fdActorGetById(ACTOR_LEDGE_ROOM_BRIDGE);
    Sint32 angle;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdActorShowEmoteById(MainRoutineStateWork.leaderActorId,
                         EMOTE_IN_FRONT | EMOTE_EXCLAMATION,
                         0);
    fdCameraGetActor()->motionFlags = 0;
    fdCameraMoveTo(328, 32, 552, 1);
    fdCameraWaitForArrival();
    fdActorSetPosAndFacing(
        ACTOR_BREATH, toFIXED(328), toFIXED(624), FACING_NORTH);
    slSynch(1);
    fdActorWatchAndSetScript(MainRoutineStateWork.leaderActorId, ACTOR_BREATH);
    bridge->priorityFlags &= ~ACTOR_PRIORITY_UNDERFOOT;
    fdActorSetSpritePriority(ACTOR_BREATH, 3);
    fdActorSetSpeed(ACTOR_BREATH, 1.6);
    fdActorWalkToAndWait(ACTOR_BREATH, 328, 568);
    fdActorWalkToAndWait(ACTOR_BREATH, 328, 496);
    fdActorWalkToAndWaitById(ACTOR_BREATH, 280, 432);
    fdActorStop(MainRoutineStateWork.leaderActorId);
    slSynch(1);
    angle = FACING_SOUTH;
    fdActorSetPosAndFacing(ACTOR_BREATH, toFIXED(280), toFIXED(328), angle);
    fdActorSetSpritePriority(ACTOR_BREATH, 2);
    fdActorGetById(ACTOR_BREATH)->priorityFlags |= ACTOR_PRIORITY_AUTOMATIC;
    bridge->priorityFlags                       |= ACTOR_PRIORITY_UNDERFOOT;
    slSynch(1);
    slGameFlagSet(FLAG_DJINNI_RAN_PAST);
    slGameFlagSet(FLAG_DJINNI_BY_LEDGE);
    fdScriptEnd();
}

// In the ledge room, Breath runs west past the leader.
static void scShrineOfTheSeaGodDjinniRunsWest(void)
{
    Sint32 done = fdScriptGetFlag(FLAG_DJINNI_RAN_PAST);

    if (done == 0)
    {
        fdScriptStart();
        fdScriptEndLastingPsynergy(0);
        fdActorShowEmoteById(MainRoutineStateWork.leaderActorId,
                             EMOTE_IN_FRONT | EMOTE_EXCLAMATION,
                             0);
        fdCameraGetActor()->motionFlags = done;
        fdCameraMoveWithinMapBounds(toFIXED(328), toFIXED(48), toFIXED(552), 1);
        fdCameraWaitForArrival();
        done = FACING_SOUTH;
        fdActorSetPosAndFacing(ACTOR_BREATH, toFIXED(424), toFIXED(520), done);
        slSynch(1);
        fdActorWatchAndSetScript(MainRoutineStateWork.leaderActorId,
                                 ACTOR_BREATH);
        fdActorSetSpritePriority(ACTOR_BREATH, 1);
        fdActorSetSpeed(ACTOR_BREATH, 1.6);
        fdActorWalkToAndWait(ACTOR_BREATH, 380, 552);
        fdActorWalkToAndWait(ACTOR_BREATH, 264, 552);
        fdActorWalkToAndWaitById(ACTOR_BREATH, 264, 540);
        fdActorStop(MainRoutineStateWork.leaderActorId);
        slSynch(1);
        fdActorSetHorizontalPosWithTerrain(ACTOR_BREATH, 0, 0);
        fdActorSetSpritePriority(ACTOR_BREATH, 2);
        fdActorGetById(ACTOR_BREATH)->priorityFlags |= ACTOR_PRIORITY_AUTOMATIC;
        slSynch(1);
        slGameFlagSet(FLAG_DJINNI_RAN_PAST);
        fdScriptEnd();
    }
}

// Breath hops up onto the ledge, where the chase round it begins.
static void scShrineOfTheSeaGodDjinniHopsOntoLedge(void)
{
    Uint8 off;

    if (slGameFlagGet(FLAG_DJINNI_BY_LEDGE))
    {
        fdScriptStart();
        fdScriptEndLastingPsynergy(0);
        off                             = 0;
        fdCameraGetActor()->motionFlags = off;
        fdCameraMoveWithinMapBounds(toFIXED(320), -1, toFIXED(300), 1);
        scFieldActorShowEmote(
            ACTOR_BREATH, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 40);
        fdActorSetSpeed(ACTOR_BREATH, 1.2);
        fdActorWalkToAndWait(ACTOR_BREATH, 345, 296);
        fdActorWalkToAndWait(ACTOR_BREATH, 392, 296);
        fdActorWatchAndSetScript(ACTOR_BREATH,
                                 MainRoutineStateWork.leaderActorId);
        fdActorGetById(ACTOR_BREATH)->sceneCount = off;
        slSynch(10);
        slGameFlagSet(FLAG_DJINNI_ON_LEDGE);
        fdScriptEnd();
    }
}

// Starts one of Breath's dashes: the camera and Breath stop, and Breath picks
// up speed.
static void scShrineOfTheSeaGodStartDjinniDash(void)
{
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdCameraGetActor()->motionFlags = 0;
    fdActorStop(ACTOR_BREATH);
    slSynch(1);
    fdActorSetSpeed(ACTOR_BREATH, 2.4);
}

// Ends one of Breath's dashes: Breath watches the leader again.
static void scShrineOfTheSeaGodEndDjinniDash(void)
{
    fdActorWatchAndSetScript(ACTOR_BREATH, MainRoutineStateWork.leaderActorId);
    fdScriptWait(5);
    fdScriptEnd();
}

// A dash of Breath's along the ledge to (toX, toZ), where it stands at place.
#define DEFINE_DJINNI_DASH(name, toX, toZ, place)                              \
    static void name(void)                                                     \
    {                                                                          \
        scShrineOfTheSeaGodStartDjinniDash();                                  \
        fdCameraMoveWithinMapBounds(                                           \
            toFIXED(toX), toFIXED(16), toFIXED(toZ), 1);                       \
        fdActorWalkToAndWaitById(ACTOR_BREATH, toX, toZ);                      \
        fdActorGetById(ACTOR_BREATH)->sceneCount = place;                      \
        scShrineOfTheSeaGodEndDjinniDash();                                    \
    }

// With Breath at the ledge's south-east corner, the leader comes up the south-
// east way: Breath dashes north to the north-east corner.
DEFINE_DJINNI_DASH(scShrineOfTheSeaGodDjinniSouthEastToNorthEast,
                   392,
                   216,
                   BREATH_AT_NORTHEAST_CORNER)

// Breath runs along the ledge's north side to stopX, beside the torch's place
// at the north wall. With the torch there, it turns to face it and stops
// (stoppedPlace), trapped; otherwise it leaps over to landX and runs on to the
// corner at cornerX (cornerPlace).
#define DEFINE_DJINNI_WALK_AND_JUMP(                                           \
    name, stopX, turnTo, stoppedPlace, cornerX, landX, cornerPlace)            \
    static void name(void)                                                     \
    {                                                                          \
        ACTOR *djinni = fdActorGetById(ACTOR_BREATH);                          \
        Uint8 *place;                                                          \
        Sint32 flag;                                                           \
        scShrineOfTheSeaGodStartDjinniDash();                                  \
        fdCameraMoveToFX(toFIXED(stopX), toFIXED(16), toFIXED(216), 1);        \
        fdActorWalkToAndWait(ACTOR_BREATH, stopX, 216);                        \
        flag  = slGameFlagGet(FLAG_TORCH_AT_NORTH_WALL);                       \
        place = &djinni->sceneCount;                                           \
        if (flag)                                                              \
        {                                                                      \
            djinni->facing = turnTo;                                           \
            fdActorSetAttachedEffect(ACTOR_BREATH,                             \
                                     ATTACHED_EFFECT_IN_FRONT                  \
                                         | ATTACHED_EFFECT_ONCE);              \
            fdScriptWait(20);                                                  \
            *place = stoppedPlace;                                             \
            slGameFlagSet(FLAG_DJINNI_TRAPPED);                                \
        }                                                                      \
        else                                                                   \
        {                                                                      \
            fdScriptWait(5);                                                   \
            fdCameraMoveWithinMapBounds(                                       \
                toFIXED(cornerX), toFIXED(16), toFIXED(216), 1);               \
            slSoundPlay(SE_HIGH_JUMP);                                         \
            fdActorSetSpriteFlags(fdActorGetById(ACTOR_BREATH), 0);            \
            fdActorSetSpeed(ACTOR_BREATH, 4.8);                                \
            djinni->velocityY = toFIXED(8);                                    \
            fdActorMoveToAndWaitById(ACTOR_BREATH, landX, 216);                \
            fdActorSetSpriteFlags(fdActorGetById(ACTOR_BREATH),                \
                                  SPRITE_FLAG_SHADOW);                         \
            fdScriptWait(10);                                                  \
            fdActorSetSpeed(ACTOR_BREATH, 1.6);                                \
            fdActorWalkToAndWait(ACTOR_BREATH, cornerX, 216);                  \
            *place = cornerPlace;                                              \
        }                                                                      \
        scShrineOfTheSeaGodEndDjinniDash();                                    \
    }

// With Breath at the north-east corner, the leader steps onto the east side's
// north end: Breath runs west along the north side and leaps the torch's place
// to the north-west corner, unless the torch stands there.
DEFINE_DJINNI_WALK_AND_JUMP(scShrineOfTheSeaGodDjinniNorthEastJumpsWest,
                            360,
                            FACING_WEST,
                            BREATH_STOPPED_EAST_OF_TORCH,
                            296,
                            328,
                            BREATH_AT_NORTHWEST_CORNER)

// A dash of Breath's from the corner at fromX round the ledge's side, by its
// middle row, to (toX, toZ), where it stands at place.
#define DEFINE_DJINNI_DASH_AROUND(name, toX, toZ, fromX, place)                \
    static void name(void)                                                     \
    {                                                                          \
        scShrineOfTheSeaGodStartDjinniDash();                                  \
        fdCameraMoveWithinMapBounds(                                           \
            toFIXED(toX), toFIXED(16), toFIXED(toZ), 1);                       \
        fdActorWalkToAndWait(ACTOR_BREATH, fromX, 248);                        \
        fdActorWalkToAndWait(ACTOR_BREATH, toX, 248);                          \
        fdActorWalkToAndWaitById(ACTOR_BREATH, toX, toZ);                      \
        fdActorGetById(ACTOR_BREATH)->sceneCount = place;                      \
        scShrineOfTheSeaGodEndDjinniDash();                                    \
    }

// With Breath at the north-west corner, the leader steps onto the north side's
// west end: Breath dashes round to the south-west corner.
DEFINE_DJINNI_DASH_AROUND(scShrineOfTheSeaGodDjinniNorthWestToSouthWest,
                          280,
                          296,
                          296,
                          BREATH_AT_SOUTHWEST_CORNER)

// With Breath at the south-west corner, the leader steps onto the west side's
// south end: Breath dashes east to the south-east corner.
DEFINE_DJINNI_DASH(scShrineOfTheSeaGodDjinniSouthWestToSouthEast,
                   392,
                   296,
                   BREATH_AT_SOUTHEAST_CORNER)

// With Breath at the south-east corner, the leader steps onto the east side's
// south end: Breath dashes west to the south-west corner.
DEFINE_DJINNI_DASH(scShrineOfTheSeaGodDjinniSouthEastToSouthWest,
                   280,
                   296,
                   BREATH_AT_SOUTHWEST_CORNER)

// With Breath at the south-west corner, the leader comes up the south-west way:
// Breath dashes round to the north-west corner.
DEFINE_DJINNI_DASH_AROUND(scShrineOfTheSeaGodDjinniSouthWestToNorthWest,
                          296,
                          216,
                          280,
                          BREATH_AT_NORTHWEST_CORNER)

// With Breath at the north-west corner, the leader steps onto the west side's
// north end: Breath runs east along the north side and leaps the torch's place
// to the north-east corner, unless the torch stands there.
DEFINE_DJINNI_WALK_AND_JUMP(scShrineOfTheSeaGodDjinniNorthWestJumpsEast,
                            328,
                            FACING_EAST,
                            BREATH_STOPPED_WEST_OF_TORCH,
                            392,
                            360,
                            BREATH_AT_NORTHEAST_CORNER)

// With Breath at the north-east corner, the leader steps onto the north side's
// east end: Breath dashes south to the south-east corner.
DEFINE_DJINNI_DASH(scShrineOfTheSeaGodDjinniNorthEastToSouthEast,
                   392,
                   296,
                   BREATH_AT_SOUTHEAST_CORNER)

// As DEFINE_DJINNI_WALK_AND_JUMP for Breath already beside the torch's place.
#define DEFINE_DJINNI_JUMP(                                                    \
    name, turnTo, stoppedPlace, cornerX, landX, cornerPlace)                   \
    static void name(void)                                                     \
    {                                                                          \
        ACTOR *djinni = fdActorGetById(ACTOR_BREATH);                          \
        Uint8 *place;                                                          \
        Sint32 flag;                                                           \
        scShrineOfTheSeaGodStartDjinniDash();                                  \
        flag  = slGameFlagGet(FLAG_TORCH_AT_NORTH_WALL);                       \
        place = &djinni->sceneCount;                                           \
        if (flag)                                                              \
        {                                                                      \
            djinni->facing = turnTo;                                           \
            fdActorSetAttachedEffect(ACTOR_BREATH,                             \
                                     ATTACHED_EFFECT_IN_FRONT                  \
                                         | ATTACHED_EFFECT_ONCE);              \
            fdScriptWait(20);                                                  \
            *place = stoppedPlace;                                             \
            slGameFlagSet(FLAG_DJINNI_TRAPPED);                                \
        }                                                                      \
        else                                                                   \
        {                                                                      \
            fdCameraMoveWithinMapBounds(                                       \
                toFIXED(cornerX), toFIXED(16), toFIXED(216), 1);               \
            slSoundPlay(SE_HIGH_JUMP);                                         \
            fdActorSetSpriteFlags(fdActorGetById(ACTOR_BREATH), 0);            \
            fdActorSetSpeed(ACTOR_BREATH, 4.8);                                \
            djinni->velocityY = toFIXED(8);                                    \
            fdActorMoveToAndWaitById(ACTOR_BREATH, landX, 216);                \
            fdActorSetSpriteFlags(fdActorGetById(ACTOR_BREATH),                \
                                  SPRITE_FLAG_SHADOW);                         \
            fdScriptWait(10);                                                  \
            fdActorSetSpeed(ACTOR_BREATH, 1.6);                                \
            fdActorWalkToAndWait(ACTOR_BREATH, cornerX, 216);                  \
            *place = cornerPlace;                                              \
        }                                                                      \
        scShrineOfTheSeaGodEndDjinniDash();                                    \
    }

// Breath, stopped east of the torch's place, tries the leap west again as the
// leader steps onto the east side's north end.
DEFINE_DJINNI_JUMP(scShrineOfTheSeaGodTrappedDjinniJumpsWest,
                   FACING_WEST,
                   BREATH_STOPPED_EAST_OF_TORCH,
                   296,
                   328,
                   BREATH_AT_NORTHWEST_CORNER)

// Breath, stopped east of the torch, dashes back to the north-east corner as
// the leader steps onto the north side's west end.
DEFINE_DJINNI_DASH(scShrineOfTheSeaGodTrappedDjinniToNorthEast,
                   392,
                   216,
                   BREATH_AT_NORTHEAST_CORNER)

// Breath, stopped west of the torch, dashes back to the north-west corner as
// the leader steps onto the north side's east end.
DEFINE_DJINNI_DASH(scShrineOfTheSeaGodTrappedDjinniToNorthWest,
                   296,
                   216,
                   BREATH_AT_NORTHWEST_CORNER)

// Breath, stopped west of the torch's place, tries the leap east again as the
// leader steps onto the west side's north end.
DEFINE_DJINNI_JUMP(scShrineOfTheSeaGodTrappedDjinniJumpsEast,
                   FACING_EAST,
                   BREATH_STOPPED_WEST_OF_TORCH,
                   392,
                   360,
                   BREATH_AT_NORTHEAST_CORNER)

// Each step onto or round the ledge sends Breath away from the leader to
// another corner, leaping the north side where the torch's place is, unless the
// torch stands there and stops it.
static void scShrineOfTheSeaGodChaseDjinni(void)
{
    FIELD_STATE *state;
    ACTOR       *actor;

    if (!slGameFlagGet(FLAG_DJINNI_ON_LEDGE))
        return;
    if (slGameFlagGet(FLAG_DJINNI(DJINNI_BREATH)))
        return;
    state = RamHeapSlots->fieldState;
    actor = fdActorGetById(ACTOR_BREATH);
    switch (state->stepCue)
    {
        case STEP_LEDGE_SOUTHEAST_WAY_UP:
            if (actor->sceneCount == BREATH_AT_SOUTHEAST_CORNER)
                scShrineOfTheSeaGodDjinniSouthEastToNorthEast();
            slGameFlagClear(FLAG_DJINNI_TRAPPED);
            break;
        case STEP_LEDGE_EAST_SIDE_SOUTH:
            if (actor->sceneCount == BREATH_AT_SOUTHEAST_CORNER)
                scShrineOfTheSeaGodDjinniSouthEastToSouthWest();
            break;
        case STEP_LEDGE_EAST_SIDE_NORTH:
        {
            Uint8 current = actor->sceneCount;

            if (current == BREATH_AT_NORTHEAST_CORNER)
                scShrineOfTheSeaGodDjinniNorthEastJumpsWest();
            else if (current == BREATH_STOPPED_EAST_OF_TORCH
                     && !slGameFlagGet(FLAG_DJINNI_TRAPPED))
                scShrineOfTheSeaGodTrappedDjinniJumpsWest();
        }
        break;
        case STEP_LEDGE_NORTH_SIDE_EAST:
        {
            Uint8 current = actor->sceneCount;

            if (current == BREATH_AT_NORTHEAST_CORNER)
                scShrineOfTheSeaGodDjinniNorthEastToSouthEast();
            else if (current == BREATH_STOPPED_WEST_OF_TORCH)
                scShrineOfTheSeaGodTrappedDjinniToNorthWest();
        }
        break;
        case STEP_LEDGE_NORTH_SIDE_WEST:
        {
            Uint8 current = actor->sceneCount;

            if (current == BREATH_AT_NORTHWEST_CORNER)
                scShrineOfTheSeaGodDjinniNorthWestToSouthWest();
            else if (current == BREATH_STOPPED_EAST_OF_TORCH)
                scShrineOfTheSeaGodTrappedDjinniToNorthEast();
        }
        break;
        case STEP_LEDGE_WEST_SIDE_NORTH:
        {
            Uint8 current = actor->sceneCount;

            if (current == BREATH_AT_NORTHWEST_CORNER)
                scShrineOfTheSeaGodDjinniNorthWestJumpsEast();
            else if (current == BREATH_STOPPED_WEST_OF_TORCH
                     && !slGameFlagGet(FLAG_DJINNI_TRAPPED))
                scShrineOfTheSeaGodTrappedDjinniJumpsEast();
        }
        break;
        case STEP_LEDGE_WEST_SIDE_SOUTH:
            if (actor->sceneCount == BREATH_AT_SOUTHWEST_CORNER)
                scShrineOfTheSeaGodDjinniSouthWestToSouthEast();
            break;
        case STEP_LEDGE_SOUTHWEST_WAY_UP:
            if (actor->sceneCount == BREATH_AT_SOUTHWEST_CORNER)
                scShrineOfTheSeaGodDjinniSouthWestToNorthWest();
            slGameFlagClear(FLAG_DJINNI_TRAPPED);
            break;
    }
}

static SHRINE_OF_THE_SEA_GOD_SPOT ShrineOfTheSeaGodFootprintsTable[];

// Lights the torch: the pedestal in its burning animation, and the marker on
// its flame in its empty picture, disabled.
static void                       scShrineOfTheSeaGodLightTorch(void)
{
    fdActorSetAnimationById(ACTOR_TORCH, 2);
    fdActorSetAnimationById(ACTOR_TORCH_FLAME_MARKER, 0);
    fdActorDisableById(ACTOR_TORCH_FLAME_MARKER);
}

// Casting Sand in the entrance turns Felix to sand as anywhere, and here also
// moves him onto the map's overhead layer. That layer's metatiles here
// (behaviour 232, ringed by metatiles 16 pixels down) mark out a winding way
// under the ridge of rock round the south ladder, metatiles (13, 21) to (25,
// 23) and (21, 18) to (20, 27), reaching the floor west of the ridge, the
// corridor south of it and the ledge east of it. Cast on the floor west of the
// ridge, at metatile (17, 21), Felix sinks into a mound of sand; steered east,
// then north, then east, the mound slides in under the ridge's rocky rim, comes
// out on its east side and goes on east along the floor to the room's east wall
// below the east ladder, still sand. Steered north off the way onto the floor
// by the water, he rises out of the sand. Cast off the way, as by the south
// ladder, he sinks and rises again in place a second later, whatever key is
// held (fdPsynergySand).
static void scShrineOfTheSeaGodCastSand(void)
{
    fdActorGetById(MainRoutineStateWork.leaderActorId)->layer = 2;
}

// As Sand wears off, Felix rises out of the sand and walks on the ground layer
// again.
static void scShrineOfTheSeaGodEndSand(void)
{
    fdActorGetById(MainRoutineStateWork.leaderActorId)->layer = 0;
}

// Sets up the room being entered.
Sint32 scInit(void)
{
    Sint16 scene;

    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
    scene = MainRoutineStateWork.next;
    if (scene == SCENE_SHRINE_OF_THE_SEA_GOD_ENTRANCE)
        scShrineOfTheSeaGodInitEntrance();
    else if (scene == SCENE_SHRINE_OF_THE_SEA_GOD_SIDE_ROOM)
        scShrineOfTheSeaGodInitSideRoom();
    else if (scene == SCENE_SHRINE_OF_THE_SEA_GOD_CROSSROADS)
        scShrineOfTheSeaGodInitCrossroads();
    else if (scene == SCENE_SHRINE_OF_THE_SEA_GOD_FOOTPRINTS)
        scShrineOfTheSeaGodInitFootprints();
    else if (scene == SCENE_SHRINE_OF_THE_SEA_GOD_BREATH)
        scShrineOfTheSeaGodInitBreath();
    else if (scene == SCENE_SHRINE_OF_THE_SEA_GOD_EXTERIOR)
        scShrineOfTheSeaGodInitExterior();
    else if (scene == SCENE_SHRINE_OF_THE_SEA_GOD_BROKEN_BRIDGES)
        scShrineOfTheSeaGodInitBrokenBridges();
    else if (scene == SCENE_SHRINE_OF_THE_SEA_GOD_ISLAND)
        scShrineOfTheSeaGodInitIsland();
    else if (scene == SCENE_SHRINE_OF_THE_SEA_GOD_STATUE)
        scShrineOfTheSeaGodInitStatue();
    else if (scene == SCENE_SHRINE_OF_THE_SEA_GOD_RIGHT_PRONG)
        scShrineOfTheSeaGodInitRightProng();
    return 0;
}

// Sets up a bridge: twelve pixels up, drawn under the leader, disabled.
static ACTOR *scShrineOfTheSeaGodSetUpBridge(Sint32 id)
{
    ACTOR *actor          = fdActorGetById(id);

    actor->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;
    actor->y.fixed        = toFIXED(12);
    fdActorDisableById(id);
    return actor;
}

#include "shared/actor_hide.c"

// Back in the exterior with the party kept where it was, stops drawing its
// unseen blocks unless they were drawn; on a fresh arrival, notes them drawn.
static void scRunUnlessFlag(void)
{
    if (slGameFlagGet(FLAG_KEEP_PARTY_POSITION))
    {
        if (slGameFlagGet(FLAG_BLOCKS_SHOWN) == 0)
            scShrineOfTheSeaGodHideBlocks();
    }
    else
    {
        slGameFlagSet(FLAG_BLOCKS_SHOWN);
    }
}

// Hides the exterior's three unseen blocks behind the room.
static void scShrineOfTheSeaGodSetUpBlocks(void)
{
    Uint32 i;

    for (i = 0; i <= ACTOR_EXTERIOR_THIRD_BLOCK - ACTOR_EXTERIOR_FIRST_BLOCK;
         i++)
        scActorHide(ACTOR_EXTERIOR_FIRST_BLOCK + i);
    scRunUnlessFlag();
}

// Lays the Djinni's footprints across the room below the crossroads, drawn dark
// on the sand.
static void scShrineOfTheSeaGodPlaceFootprints(void)
{
    const SHRINE_OF_THE_SEA_GOD_SPOT *spot = ShrineOfTheSeaGodFootprintsTable;
    Uint32                            i;

    for (i = 0; i <= ACTOR_LAST_FOOTPRINT - ACTOR_FIRST_FOOTPRINT; i++)
    {
        Sint32 id    = i + ACTOR_FIRST_FOOTPRINT;
        ACTOR *actor = fdActorGetById(id);
        SPR   *sprite;

        fdActorDisableById(id);
        fdActorSetAnimationById(id, 0);
        fdActorSetSpritePriority(id, 3);
        actor->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;
        fdActorSetSpriteColor(fdActorGetById(id), SPRITE_COLOR_DARK);
        sprite           = actor->sprite;
        actor->x.fixed   = spot->x;
        actor->z.fixed   = spot->z;
        actor->scaleX    = spot->scaleX;
        sprite->rotation = spot->rotation;
        spot++;
    }
}

// Sets up the entrance: its floating logs, the rope, and Riki and Tavi gone
// once Riki has given up.
static void scShrineOfTheSeaGodInitEntrance(void)
{
    MAP_STATE *map = RamHeapSlots->mapGrid;

    scShrineOfTheSeaGodSetUpFloatingLog(ACTOR_ENTRANCE_FIRST_LOG);
    scShrineOfTheSeaGodSetUpFloatingLog(ACTOR_ENTRANCE_SECOND_LOG);
    fdMapSetUpperLevelWading(map);
    scFieldSetTickEvent(scShrineOfTheSeaGodTrackUpperLevel, EVENT_PASS_TICK);
    fdRopeInit();
    fdRopePlace(0,
                FLAG_SHRINE_ROPE_TIED,
                ACTOR_ENTRANCE_EAST_POST,
                ACTOR_ENTRANCE_WEST_POST);
    if (slGameFlagGet(FLAG_RIKI_GAVE_UP))
    {
        fdActorSetHorizontalPosWithTerrain(ACTOR_RIKI, 0, 0);
        fdActorSetHorizontalPosWithTerrain(ACTOR_TAVI, 0, 0);
    }
}

// In renders of the room once Riki has given up on the rope, A pressed beside
// him from the west opens the field menu, and from the east, behind him, he
// says "Wah! You scared me!". The side room's event: Riki, looking west, can be
// talked to and read only from behind; while he stands east of the leader he is
// no target.
static void scShrineOfTheSeaGodUpdateRikiTarget(void)
{
    ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    ACTOR *riki   = fdActorGetById(ACTOR_SIDE_ROOM_RIKI);

    if (riki->x.fixed > leader->x.fixed)
        riki->collisionFlags |= ACTOR_NOT_TARGETED;
    else
        riki->collisionFlags &= ~ACTOR_NOT_TARGETED;
}

// Sets up the side room: the plank bridge down over the stream, the torch, and
// Riki looking around once he has given up on the rope.
static void scShrineOfTheSeaGodInitSideRoom(void)
{
    scShrineOfTheSeaGodSetUpBridge(ACTOR_SIDE_ROOM_BRIDGE)->y.fixed =
        -toFIXED(16);
    fdActorSetSpritePriority(ACTOR_SIDE_ROOM_BRIDGE, 3);
    fdActorPlaceBlocks(ShrineOfTheSeaGodPushedActors);
    scShrineOfTheSeaGodLightTorch();
    scFieldSetTickEvent(scShrineOfTheSeaGodKeepFlameOnTorch, EVENT_PASS_TICK);
    fdActorDisableById(ACTOR_SIDE_ROOM_RIKI);
    // UB: the room places no ACTOR_SIDE_ROOM_DISABLED, so fdActorGetById
    // returns NULL and these stores go through it.
#if !FIX_NULL_DEREFERENCE
    fdActorDisableById(ACTOR_SIDE_ROOM_DISABLED);
    fdActorGetById(ACTOR_SIDE_ROOM_DISABLED)->motionFlags = 0;
#endif
    fdMapGridCopyMetatileAttributes(3, 15, 1, 1, 6, 15);
    if (slGameFlagGet(FLAG_TAVI_RESCUED))
    {
        fdActorSetHorizontalPosWithTerrain(ACTOR_SIDE_ROOM_RIKI, 0, 0);
    }
    else if (slGameFlagGet(FLAG_RIKI_GAVE_UP))
    {
        fdActorSetPosAndFacing(
            ACTOR_SIDE_ROOM_RIKI, toFIXED(328), toFIXED(200), FACING_WEST);
        slSynch(1);
        fdActorSetMovementTypeById(ACTOR_SIDE_ROOM_RIKI,
                                   ShrineOfTheSeaGodRikiLooksAround);
        fdActorSetSpriteFlags(fdActorGetById(ACTOR_SIDE_ROOM_RIKI),
                              SPRITE_FLAG_SHADOW);
        fdActorGetById(ACTOR_SIDE_ROOM_RIKI)->collisionFlags = ACTOR_SOLID;
    }
    scFieldSetTickEvent(scShrineOfTheSeaGodUpdateRikiTarget, EVENT_PASS_TICK);
}

// Sets up the crossroads: its bridges, the broken one's middle down in the
// water once it has fallen, the stone pillar where Move left it, and Breath
// where it fled.
static void scShrineOfTheSeaGodInitCrossroads(void)
{
    ACTOR *middle;

    scShrineOfTheSeaGodSetUpBridge(ACTOR_CROSSROADS_LOG_BRIDGE);
    scShrineOfTheSeaGodSetUpBridge(ACTOR_CROSSROADS_FIRST_BRIDGE);
    scShrineOfTheSeaGodSetUpBridge(ACTOR_CROSSROADS_SECOND_BRIDGE);
    scShrineOfTheSeaGodSetUpBridge(ACTOR_CROSSROADS_THIRD_BRIDGE);
    scShrineOfTheSeaGodSetUpBridge(ACTOR_CROSSROADS_BROKEN_BRIDGE_ENDS);
    middle =
        scShrineOfTheSeaGodSetUpBridge(ACTOR_CROSSROADS_BROKEN_BRIDGE_MIDDLE);
    fdActorSetAnimationById(ACTOR_CROSSROADS_LOG_BRIDGE, 0);
    fdActorSetAnimationById(ACTOR_CROSSROADS_BROKEN_BRIDGE_ENDS, 0);
    fdActorSetAnimationById(ACTOR_CROSSROADS_BROKEN_BRIDGE_MIDDLE, 2);
    fdActorSetSpritePriority(ACTOR_CROSSROADS_LOG_BRIDGE, 1);
    fdActorSetSpritePriority(ACTOR_CROSSROADS_FIRST_BRIDGE, 1);
    fdActorSetSpritePriority(ACTOR_CROSSROADS_SECOND_BRIDGE, 1);
    fdActorSetSpritePriority(ACTOR_CROSSROADS_THIRD_BRIDGE, 1);
    fdActorSetSpritePriority(ACTOR_CROSSROADS_BROKEN_BRIDGE_ENDS, 1);
    fdActorSetSpritePriority(ACTOR_CROSSROADS_BROKEN_BRIDGE_MIDDLE, 1);
    scFieldSetTickEvent(scShrineOfTheSeaGodLayerCrossroadsBridges,
                        EVENT_PASS_TICK);
    if (slGameFlagGet(FLAG_CROSSROADS_BRIDGE_BROKEN))
    {
        scFieldActorSetPosAndResetMotion(
            middle, toFIXED(408), -toFIXED(13), toFIXED(336));
        middle->sprite->rotation = TRIG_TURN / 16;
        fdActorSetSpritePriority(ACTOR_CROSSROADS_BROKEN_BRIDGE_MIDDLE, 3);
        middle->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;
        fdMapGridCopyMetatileAttributes(0, 50, 3, 1, 24, 70);
    }
    if (slGameFlagGet(FLAG_CROSSROADS_PILLAR_MOVED))
        scFieldActorSetPosAndResetMotion(
            fdActorGetById(ACTOR_CROSSROADS_PILLAR),
            toFIXED(200),
            0,
            toFIXED(296));
    fdActorPlaceBlocks(ShrineOfTheSeaGodPushedActors);
    if (slGameFlagGet(FLAG_DJINNI_FLED_SOUTH))
        fdActorSetHorizontalPosWithTerrain(ACTOR_CROSSROADS_BREATH, 0, 0);
    else if (slGameFlagGet(FLAG_DJINNI_FLED_EAST))
    {
        fdActorSetPosAndFacing(
            ACTOR_CROSSROADS_BREATH, toFIXED(580), toFIXED(344), FACING_SOUTH);
    }
    fdEffectStartBlankOverlay(0);
    slSynch(1);
}

// Sets up the room below: Breath's footprints until it has run past.
static void scShrineOfTheSeaGodInitFootprints(void)
{
    MAP_STATE *map = RamHeapSlots->mapGrid;

    if (slGameFlagGet(FLAG_DJINNI_RAN_PAST) == 0)
        scShrineOfTheSeaGodPlaceFootprints();
    fdMapSetUpperLevelWading(map);
    scFieldSetTickEvent(scShrineOfTheSeaGodTrackUpperLevel, EVENT_PASS_TICK);
}

// Sets up the ledge room: the bridge, under the leader when he comes up the
// north-east or west stairs and over him otherwise, the puddles, frozen or not,
// the torch, and Breath where the chase left it.
static void scShrineOfTheSeaGodInitBreath(void)
{
    ACTOR *bridge = scShrineOfTheSeaGodSetUpBridge(ACTOR_LEDGE_ROOM_BRIDGE);

    if (MainRoutineStateWork.entrance
            >= SHRINE_OF_THE_SEA_GOD_BREATH_SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_NORTHEAST
        && MainRoutineStateWork.entrance
               <= SHRINE_OF_THE_SEA_GOD_BREATH_SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_WEST)
    {
        fdActorSetSpritePriority(ACTOR_LEDGE_ROOM_BRIDGE, 3);
        bridge->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;
    }
    else
    {
        fdActorSetSpritePriority(ACTOR_LEDGE_ROOM_BRIDGE, 1);
        bridge->priorityFlags &= ~ACTOR_PRIORITY_UNDERFOOT;
    }
    scShrineOfTheSeaGodSetUpPuddle(ACTOR_FIRST_PUDDLE);
    scShrineOfTheSeaGodSetUpPuddle(ACTOR_SECOND_PUDDLE);
    scShrineOfTheSeaGodSetUpPuddle(ACTOR_THIRD_PUDDLE);
    if (slGameFlagGet(FLAG_SHRINE_FIRST_PUDDLE_FROZEN))
        fdMapGridCopyMetatileAttributes(0, 0, 1, 1, 8, 18);
    if (slGameFlagGet(FLAG_SHRINE_SECOND_PUDDLE_FROZEN))
        fdMapGridCopyMetatileAttributes(0, 0, 1, 1, 10, 18);
    if (slGameFlagGet(FLAG_SHRINE_THIRD_PUDDLE_FROZEN))
        fdMapGridCopyMetatileAttributes(0, 0, 1, 1, 10, 17);
    scFieldSetTickEvent(scShrineOfTheSeaGodLayerPuddles, EVENT_PASS_TICK);
    fdActorPlaceBlocks(ShrineOfTheSeaGodPushedActors);
    scShrineOfTheSeaGodLightTorch();
    scFieldSetTickEvent(scShrineOfTheSeaGodKeepFlameOnTorch, EVENT_PASS_TICK);
    if (slGameFlagGet(FLAG_DJINNI(DJINNI_BREATH))
        || slGameFlagGet(FLAG_FIGHTING_BREATH))
    {
        slGameFlagSet(FLAG_DJINNI_CHASE_OVER);
    }
    else if (slGameFlagGet(FLAG_DJINNI_ON_LEDGE))
    {
        ACTOR *djinni = fdActorGetById(ACTOR_BREATH);
        Sint32 moved  = slGameFlagGet(FLAG_KEEP_PARTY_POSITION);

        // A fresh arrival finds Breath back at the south-east corner.
        if (moved == 0)
        {
            djinni->sceneCount = moved;
            fdActorSetPos(ACTOR_BREATH, 392, 296);
        }
        fdActorWatchAndSetScript(ACTOR_BREATH,
                                 MainRoutineStateWork.leaderActorId);
    }
    else if (slGameFlagGet(FLAG_DJINNI_BY_LEDGE))
    {
        fdActorSetPosAndFacing(
            ACTOR_BREATH, toFIXED(280), toFIXED(328), FACING_SOUTH);
    }
}

// Sets up the exterior: the pillar, in its hole once pushed there, and the
// unseen blocks hidden; the leader stays in front of rising ground.
static void scShrineOfTheSeaGodInitExterior(void)
{
    Sint32 open;

    fdActorGetById(MainRoutineStateWork.leaderActorId)->priorityFlags |=
        ACTOR_PRIORITY_IGNORES_RISES;
    fdActorSetSpriteFlags(fdActorGetById(ACTOR_EXTERIOR_PILLAR), 0);
    open = slGameFlagGet(FLAG_PILLAR_IN_HOLE);
    if (open)
    {
        fdActorSetPos(ACTOR_EXTERIOR_PILLAR, 248, 264);
        fdActorSetSpritePriority(ACTOR_EXTERIOR_PILLAR, 3);
        fdActorGetById(ACTOR_EXTERIOR_PILLAR)->motionFlags = 0;
        fdMapGridCopyMetatileAttributes(0, 0, 1, 1, 15, 16);
        fdActorDisableById(ACTOR_EXTERIOR_PILLAR);
    }
    else
    {
        fdActorSetSpritePriority(ACTOR_EXTERIOR_PILLAR, 1);
        fdActorGetById(ACTOR_EXTERIOR_PILLAR)->motionFlags = open;
    }
    scShrineOfTheSeaGodSetUpBlocks();
}

// Sets up the broken bridges room: its bridges, the broken ones' middles down
// in the stream once fallen, the room's two ropes, and the splashes, out of
// sight.
static void scShrineOfTheSeaGodInitBrokenBridges(void)
{
    ACTOR *firstSplash;
    ACTOR *secondSplash;

    fdMapSetUpperLevelWading((MAP_STATE *)RamHeapSlots->mapGrid);
    scShrineOfTheSeaGodSetUpBridge(ACTOR_BROKEN_BRIDGES_FIRST_BRIDGE);
    scShrineOfTheSeaGodSetUpBridge(ACTOR_BROKEN_BRIDGES_SECOND_BRIDGE);
    scShrineOfTheSeaGodSetUpBridge(ACTOR_BROKEN_BRIDGES_THIRD_BRIDGE);
    scShrineOfTheSeaGodSetUpBridge(ACTOR_BROKEN_BRIDGES_FOURTH_BRIDGE);
    scShrineOfTheSeaGodSetUpBridge(ACTOR_BROKEN_BRIDGES_LOG_BRIDGE);
    scShrineOfTheSeaGodSetUpBridge(ACTOR_FIRST_BROKEN_BRIDGE_ENDS);
    scShrineOfTheSeaGodSetUpBridge(ACTOR_SECOND_BROKEN_BRIDGE_ENDS);
    scShrineOfTheSeaGodSetUpBridge(ACTOR_FIRST_BROKEN_BRIDGE_MIDDLE);
    scShrineOfTheSeaGodSetUpBridge(ACTOR_SECOND_BROKEN_BRIDGE_MIDDLE);
    fdActorSetAnimationById(ACTOR_FIRST_BROKEN_BRIDGE_ENDS, 0);
    fdActorSetAnimationById(ACTOR_SECOND_BROKEN_BRIDGE_ENDS, 0);
    fdActorSetAnimationById(ACTOR_FIRST_BROKEN_BRIDGE_MIDDLE, 2);
    fdActorSetAnimationById(ACTOR_SECOND_BROKEN_BRIDGE_MIDDLE, 2);
    if (slGameFlagGet(FLAG_FIRST_BRIDGE_BROKEN))
    {
        fdMapCopyMetatileAttributeRect(0, 0, 3, 1, 19, 13);
        fdMapCopyMetatileAttributeRect(40, 0, 2, 1, 19, 33);
        fdActorSetPosAndResetMotion(
            fdActorGetById(ACTOR_FIRST_BROKEN_BRIDGE_MIDDLE),
            toFIXED(320),
            -toFIXED(21),
            toFIXED(534));
        fdActorSetSpritePriority(ACTOR_FIRST_BROKEN_BRIDGE_MIDDLE, 3);
    }
    if (slGameFlagGet(FLAG_SECOND_BRIDGE_BROKEN))
    {
        fdMapCopyMetatileAttributeRect(0, 0, 3, 1, 24, 22);
        fdMapCopyMetatileAttributeRect(40, 0, 2, 1, 24, 24);
        fdActorSetPosAndResetMotion(
            fdActorGetById(ACTOR_SECOND_BROKEN_BRIDGE_MIDDLE),
            toFIXED(400),
            -toFIXED(21),
            toFIXED(390));
        fdActorSetSpritePriority(ACTOR_SECOND_BROKEN_BRIDGE_MIDDLE, 3);
    }
    fdRopeInit();
    Call4((void (*)())fdRopePlace,
          0,
          FLAG_SHRINE_ROPE_TIED,
          ACTOR_SOUTH_ROPE_EAST_POST,
          ACTOR_SOUTH_ROPE_WEST_POST);
    fdRopePlace(1,
                FLAG_SHRINE_SECOND_ROPE_TIED,
                ACTOR_NORTH_ROPE_WEST_POST,
                ACTOR_NORTH_ROPE_EAST_POST);
    fdActorDisableById(ACTOR_FIRST_BRIDGE_SPLASH);
    fdActorGetById(ACTOR_FIRST_BRIDGE_SPLASH)->motionFlags = 0;
    firstSplash = fdActorGetById(ACTOR_FIRST_BRIDGE_OTHER_SPLASH);
    fdActorDisableById(ACTOR_FIRST_BRIDGE_OTHER_SPLASH);
    firstSplash->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;
    firstSplash->motionFlags    = 0;
    fdActorDisableById(ACTOR_SECOND_BRIDGE_SPLASH);
    fdActorGetById(ACTOR_SECOND_BRIDGE_SPLASH)->motionFlags = 0;
    secondSplash = fdActorGetById(ACTOR_SECOND_BRIDGE_OTHER_SPLASH);
    fdActorDisableById(ACTOR_SECOND_BRIDGE_OTHER_SPLASH);
    secondSplash->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;
    secondSplash->motionFlags    = 0;
}

// Sets up the island room: its floating logs, and the water sinking back when
// the party comes down from the statue room.
static void scShrineOfTheSeaGodInitIsland(void)
{
    scShrineOfTheSeaGodSetUpFloatingLog(ACTOR_ISLAND_FIRST_LOG);
    scShrineOfTheSeaGodSetUpFloatingLog(ACTOR_ISLAND_SECOND_LOG);
    scShrineOfTheSeaGodSetUpFloatingLog(ACTOR_ISLAND_THIRD_LOG);
    if (MainRoutineStateWork.entrance
            == SHRINE_OF_THE_SEA_GOD_ISLAND_SHRINE_OF_THE_SEA_GOD_STATUE
        && slGameFlagGet(FLAG_KEEP_PARTY_POSITION) == 0)
        scShrineOfTheSeaGodLowerWater();
}

// Sets up the statue room: the party rises on the water when it comes up from
// the island.
static void scShrineOfTheSeaGodInitStatue(void)
{
    if (MainRoutineStateWork.entrance
            == SHRINE_OF_THE_SEA_GOD_STATUE_SHRINE_OF_THE_SEA_GOD_ISLAND
        && slGameFlagGet(FLAG_KEEP_PARTY_POSITION) == 0)
        scShrineOfTheSeaGodRiseOnWater();
}

#include "shared/prong_sparkle.c"

// Sets up the Right Prong's room: the Prong floats above its place, shedding
// sparkles.
static void scShrineOfTheSeaGodInitRightProng(void)
{
    ACTOR     *actor  = fdActorGetById(FIELD_TREASURE_ACTOR);
    MAP_STATE *map    = RamHeapSlots->mapGrid;
    MAP_LAYER *layer  = &map->layers[2];

    layer->offsetX   += toFIXED(128);
    fdMapGridCenterOnFollowedPoint();
    slSynch(1);
    if (actor != NULL)
    {
        actor->motionFlags = 0;
        actor->y.fixed     = toFIXED(66);
        actor->update      = scProngSparkle;
    }
}

// Sets up a floating log: flat on the water, behind the leader, disabled.
static void scShrineOfTheSeaGodSetUpFloatingLog(Sint32 id)
{
    ACTOR *actor = fdActorGetById(id);

    fdActorSetSpritePriority(id, 3);
    fdActorDisableById(id);
    actor->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;
    actor->motionFlags    = 0;
    actor->scaleX         = toFIXED(8) / 10;
    actor->scaleY         = toFIXED(9) / 10;
}

// Back from the battle with Breath: once it is beaten, the one enemy defeated,
// it is put back where the torch trapped it, facing away.
Sint32 scPrepareMap(void)
{
    if (slGameFlagGet(FLAG_FIGHTING_BREATH))
    {
        if (MainRoutineStateWork.engineResult == 1)
        {
            if (slGameFlagGet(FLAG_BREATH_TRAPPED_EAST))
                fdActorSetPosAndFacing(
                    ACTOR_BREATH, toFIXED(360), toFIXED(216), FACING_EAST);
            else if (slGameFlagGet(FLAG_BREATH_TRAPPED_WEST))
            {
                fdActorSetPosAndFacing(
                    ACTOR_BREATH, toFIXED(328), toFIXED(216), FACING_WEST);
            }
        }
        slGameFlagClear(FLAG_FIGHTING_BREATH);
        slGameFlagClear(FLAG_BREATH_TRAPPED_EAST);
        slGameFlagClear(FLAG_BREATH_TRAPPED_WEST);
    }
    return 0;
}

#undef DEFINE_DJINNI_DASH
#undef DEFINE_DJINNI_WALK_AND_JUMP
#undef DEFINE_DJINNI_DASH_AROUND
#undef DEFINE_DJINNI_JUMP

extern Uint32 FieldEffectShortScript[];
extern Uint32 FieldEffectLongScript[];

// clang-format off

const Sint32 *FieldEffectDurationScripts[] = {
    FieldEffectShortScript,
    FieldEffectMediumScript,
    FieldEffectLongScript,
};

// Riki looks about the room, north-north-west, south-south-west and west, for ever.
static Uint32 ShrineOfTheSeaGodRikiLooksAround[] = {
    SC_SET(SW_FACING, FACING_NORTH_NORTHWEST),
    SC_WAIT(80),
    SC_SET(SW_FACING, FACING_SOUTH_SOUTHWEST),
    SC_WAIT(80),
    SC_SET(SW_FACING, FACING_WEST),
    SC_WAIT(120),
    SC_LOOP(SC_FOREVER, SC_TOP),
};

// The boys walk home, out by the room's south way.
static Uint32 ShrineOfTheSeaGodBoysGoHome[] = {
    SC_ANIMATION(2),
    SC_MOVE(344, 0, 198),
    SC_SYNC,
    SC_MOVE(378, 0, 198),
    SC_SYNC,
    SC_MOVE(392, 0, 220),
    SC_SYNC,
    SC_MOVE(392, 0, 284),
    SC_SYNC,
    SC_ANIMATION(1),
    SC_END,
};

// What a push or Move lifts and sets down: each room's first placed actor, the torch, or in the
// crossroads its stone pillar.
static Sint16 ShrineOfTheSeaGodPushedActors[] = {
    ACTOR_TORCH, -1,
};

// The Djinni's footprints, laid by scShrineOfTheSeaGodPlaceFootprints: where each lies, mirrored (a
// scale of -1) or not, and its turn.
static SHRINE_OF_THE_SEA_GOD_SPOT ShrineOfTheSeaGodFootprintsTable[] = {
    {toFIXED(316), toFIXED(136), -toFIXED(1), TRIG_TURN * 16 / 32},
    {toFIXED(318), toFIXED(142), toFIXED(1), TRIG_TURN * 14 / 32},
    {toFIXED(324), toFIXED(154), -toFIXED(1), TRIG_TURN * 12 / 32},
    {toFIXED(330), toFIXED(158), toFIXED(1), TRIG_TURN * 10 / 32},
    {toFIXED(338), toFIXED(166), -toFIXED(1), TRIG_TURN * 9 / 32},
    {toFIXED(344), toFIXED(166), toFIXED(1), TRIG_TURN * 9 / 32},
    {toFIXED(288), toFIXED(240), toFIXED(1), TRIG_TURN * 27 / 32},
    {toFIXED(284), toFIXED(236), -toFIXED(1), TRIG_TURN * 27 / 32},
    {toFIXED(272), toFIXED(232), toFIXED(1), TRIG_TURN * 25 / 32},
    {toFIXED(266), toFIXED(230), -toFIXED(1), TRIG_TURN * 25 / 32},
    {toFIXED(256), toFIXED(238), toFIXED(1), TRIG_TURN * 22 / 32},
    {toFIXED(248), toFIXED(238), -toFIXED(1), TRIG_TURN * 23 / 32},
    {toFIXED(240), toFIXED(250), toFIXED(1), TRIG_TURN * 21 / 32},
    {toFIXED(234), toFIXED(252), -toFIXED(1), TRIG_TURN * 22 / 32},
    {toFIXED(224), toFIXED(262), toFIXED(1), TRIG_TURN * 21 / 32},
    {toFIXED(220), toFIXED(262), -toFIXED(1), TRIG_TURN * 21 / 32},
};

// Unused: the halfwords after the last footprint.
Sint16 ShrineOfTheSeaGodFootprintsEnd[] = {-1, 0};

#include "shared/scene_entrances_default.c"

static SCENE_REGION ShrineOfTheSeaGodStatueExitRegions[] = {
    {256, 32, 192, 272, 48, 208, CONDITION_ALWAYS,
     SHRINE_OF_THE_SEA_GOD_STATUE_SHRINE_OF_THE_SEA_GOD_LADDERS_SOUTH},
    {-1},
};

static SCENE_REGION ShrineOfTheSeaGodLaddersExitRegions[] = {
    {720, -38, 238, 736, -22, 254, CONDITION_ALWAYS,
     SHRINE_OF_THE_SEA_GOD_LADDERS_TO_SHRINE_OF_THE_SEA_GOD_STATUE_SOUTH},
    {864, 32, 208, 880, 48, 224, CONDITION_ALWAYS,
     SHRINE_OF_THE_SEA_GOD_LADDERS_TO_SHRINE_OF_THE_SEA_GOD_RIGHT_PRONG_WEST},
    {-1},
};

static SCENE_REGION ShrineOfTheSeaGodRightProngExitRegions[] = {
    {784, -38, 160, 800, -22, 176, CONDITION_ALWAYS,
     SHRINE_OF_THE_SEA_GOD_RIGHT_PRONG_TO_SHRINE_OF_THE_SEA_GOD_LADDERS_EAST},
    {-1},
};

Uint32 SceneExits[] = {
    SCENE_EXITS(ShrineOfTheSeaGodEntrance),
    SCENE_EXIT(SHRINE_OF_THE_SEA_GOD_ENTRANCE_SHRINE_OF_THE_SEA_GOD_CROSSROADS,
               ShrineOfTheSeaGodCrossroads,
               SHRINE_OF_THE_SEA_GOD_CROSSROADS_SHRINE_OF_THE_SEA_GOD_ENTRANCE),
    SCENE_EXIT(SHRINE_OF_THE_SEA_GOD_ENTRANCE_SHRINE_OF_THE_SEA_GOD_SIDE_ROOM,
               ShrineOfTheSeaGodSideRoom,
               SHRINE_OF_THE_SEA_GOD_SIDE_ROOM_SHRINE_OF_THE_SEA_GOD_ENTRANCE),
    SCENE_EXIT(SHRINE_OF_THE_SEA_GOD_ENTRANCE_WORLD_MAP, WorldMap,
               WORLD_MAP_SHRINE_OF_THE_SEA_GOD_ENTRANCE),
    SCENE_EXITS(ShrineOfTheSeaGodSideRoom),
    SCENE_EXIT(SHRINE_OF_THE_SEA_GOD_SIDE_ROOM_SHRINE_OF_THE_SEA_GOD_ENTRANCE,
               ShrineOfTheSeaGodEntrance,
               SHRINE_OF_THE_SEA_GOD_ENTRANCE_SHRINE_OF_THE_SEA_GOD_SIDE_ROOM),
    SCENE_EXITS(ShrineOfTheSeaGodCrossroads),
    SCENE_EXIT(SHRINE_OF_THE_SEA_GOD_CROSSROADS_SHRINE_OF_THE_SEA_GOD_BROKEN_BRIDGES,
               ShrineOfTheSeaGodBrokenBridges,
               SHRINE_OF_THE_SEA_GOD_BROKEN_BRIDGES_SHRINE_OF_THE_SEA_GOD_CROSSROADS),
    SCENE_EXIT(SHRINE_OF_THE_SEA_GOD_CROSSROADS_SHRINE_OF_THE_SEA_GOD_ISLAND_WEST,
               ShrineOfTheSeaGodIsland,
               SHRINE_OF_THE_SEA_GOD_ISLAND_SHRINE_OF_THE_SEA_GOD_CROSSROADS_WEST),
    SCENE_EXIT(SHRINE_OF_THE_SEA_GOD_CROSSROADS_SHRINE_OF_THE_SEA_GOD_ISLAND_EAST,
               ShrineOfTheSeaGodIsland,
               SHRINE_OF_THE_SEA_GOD_ISLAND_SHRINE_OF_THE_SEA_GOD_CROSSROADS_EAST),
    SCENE_EXIT(SHRINE_OF_THE_SEA_GOD_CROSSROADS_SHRINE_OF_THE_SEA_GOD_FOOTPRINTS,
               ShrineOfTheSeaGodFootprints,
               SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_SHRINE_OF_THE_SEA_GOD_CROSSROADS),
    SCENE_EXIT(SHRINE_OF_THE_SEA_GOD_CROSSROADS_SHRINE_OF_THE_SEA_GOD_ENTRANCE,
               ShrineOfTheSeaGodEntrance,
               SHRINE_OF_THE_SEA_GOD_ENTRANCE_SHRINE_OF_THE_SEA_GOD_CROSSROADS),
    SCENE_EXITS(ShrineOfTheSeaGodFootprints),
    SCENE_EXIT(SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_SHRINE_OF_THE_SEA_GOD_CROSSROADS,
               ShrineOfTheSeaGodCrossroads,
               SHRINE_OF_THE_SEA_GOD_CROSSROADS_SHRINE_OF_THE_SEA_GOD_FOOTPRINTS),
    SCENE_EXIT(SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_SHRINE_OF_THE_SEA_GOD_BREATH_NORTHEAST,
               ShrineOfTheSeaGodBreath,
               SHRINE_OF_THE_SEA_GOD_BREATH_SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_NORTHEAST),
    SCENE_EXIT(SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_SHRINE_OF_THE_SEA_GOD_BREATH_SOUTHEAST,
               ShrineOfTheSeaGodBreath,
               SHRINE_OF_THE_SEA_GOD_BREATH_SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_SOUTHEAST),
    SCENE_EXIT(SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_SHRINE_OF_THE_SEA_GOD_BREATH_WEST,
               ShrineOfTheSeaGodBreath,
               SHRINE_OF_THE_SEA_GOD_BREATH_SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_WEST),
    SCENE_EXITS(ShrineOfTheSeaGodBreath),
    SCENE_EXIT(SHRINE_OF_THE_SEA_GOD_BREATH_SHRINE_OF_THE_SEA_GOD_EXTERIOR,
               ShrineOfTheSeaGodExterior,
               SHRINE_OF_THE_SEA_GOD_EXTERIOR_SHRINE_OF_THE_SEA_GOD_BREATH),
    SCENE_EXIT(SHRINE_OF_THE_SEA_GOD_BREATH_SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_NORTHEAST,
               ShrineOfTheSeaGodFootprints,
               SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_SHRINE_OF_THE_SEA_GOD_BREATH_NORTHEAST),
    SCENE_EXIT(SHRINE_OF_THE_SEA_GOD_BREATH_SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_WEST,
               ShrineOfTheSeaGodFootprints,
               SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_SHRINE_OF_THE_SEA_GOD_BREATH_WEST),
    SCENE_EXIT(SHRINE_OF_THE_SEA_GOD_BREATH_SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_SOUTHEAST,
               ShrineOfTheSeaGodFootprints,
               SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_SHRINE_OF_THE_SEA_GOD_BREATH_SOUTHEAST),
    SCENE_EXITS(ShrineOfTheSeaGodExterior),
    SCENE_EXIT(SHRINE_OF_THE_SEA_GOD_EXTERIOR_SHRINE_OF_THE_SEA_GOD_BREATH,
               ShrineOfTheSeaGodBreath,
               SHRINE_OF_THE_SEA_GOD_BREATH_SHRINE_OF_THE_SEA_GOD_EXTERIOR),
    SCENE_EXIT(SHRINE_OF_THE_SEA_GOD_EXTERIOR_SHRINE_OF_THE_SEA_GOD_BROKEN_BRIDGES,
               ShrineOfTheSeaGodBrokenBridges,
               SHRINE_OF_THE_SEA_GOD_BROKEN_BRIDGES_SHRINE_OF_THE_SEA_GOD_EXTERIOR),
    SCENE_EXITS(ShrineOfTheSeaGodBrokenBridges),
    SCENE_EXIT(SHRINE_OF_THE_SEA_GOD_BROKEN_BRIDGES_SHRINE_OF_THE_SEA_GOD_EXTERIOR,
               ShrineOfTheSeaGodExterior,
               SHRINE_OF_THE_SEA_GOD_EXTERIOR_SHRINE_OF_THE_SEA_GOD_BROKEN_BRIDGES),
    SCENE_EXIT(SHRINE_OF_THE_SEA_GOD_BROKEN_BRIDGES_SHRINE_OF_THE_SEA_GOD_CROSSROADS,
               ShrineOfTheSeaGodCrossroads,
               SHRINE_OF_THE_SEA_GOD_CROSSROADS_SHRINE_OF_THE_SEA_GOD_BROKEN_BRIDGES),
    SCENE_EXITS(ShrineOfTheSeaGodIsland),
    SCENE_EXIT(SHRINE_OF_THE_SEA_GOD_ISLAND_SHRINE_OF_THE_SEA_GOD_CROSSROADS_WEST,
               ShrineOfTheSeaGodCrossroads,
               SHRINE_OF_THE_SEA_GOD_CROSSROADS_SHRINE_OF_THE_SEA_GOD_ISLAND_WEST),
    SCENE_EXIT(SHRINE_OF_THE_SEA_GOD_ISLAND_SHRINE_OF_THE_SEA_GOD_CROSSROADS_EAST,
               ShrineOfTheSeaGodCrossroads,
               SHRINE_OF_THE_SEA_GOD_CROSSROADS_SHRINE_OF_THE_SEA_GOD_ISLAND_EAST),
    SCENE_EXIT(SHRINE_OF_THE_SEA_GOD_ISLAND_SHRINE_OF_THE_SEA_GOD_STATUE,
               ShrineOfTheSeaGodStatue,
               SHRINE_OF_THE_SEA_GOD_STATUE_SHRINE_OF_THE_SEA_GOD_ISLAND),
    SCENE_EXITS(ShrineOfTheSeaGodStatue),
    SCENE_EXIT(SHRINE_OF_THE_SEA_GOD_STATUE_SHRINE_OF_THE_SEA_GOD_ISLAND,
               ShrineOfTheSeaGodIsland,
               SHRINE_OF_THE_SEA_GOD_ISLAND_SHRINE_OF_THE_SEA_GOD_STATUE),
    SCENE_EXIT(SHRINE_OF_THE_SEA_GOD_STATUE_SHRINE_OF_THE_SEA_GOD_LADDERS_SOUTH,
               ShrineOfTheSeaGodLadders,
               SHRINE_OF_THE_SEA_GOD_LADDERS_FROM_SHRINE_OF_THE_SEA_GOD_STATUE_NORTH),
    SCENE_EXITS(ShrineOfTheSeaGodLadders),
    SCENE_EXIT(SHRINE_OF_THE_SEA_GOD_LADDERS_TO_SHRINE_OF_THE_SEA_GOD_STATUE_SOUTH,
               ShrineOfTheSeaGodStatue,
               SHRINE_OF_THE_SEA_GOD_STATUE_SHRINE_OF_THE_SEA_GOD_LADDERS_SOUTH),
    SCENE_EXIT(SHRINE_OF_THE_SEA_GOD_LADDERS_TO_SHRINE_OF_THE_SEA_GOD_RIGHT_PRONG_WEST,
               ShrineOfTheSeaGodRightProng,
               SHRINE_OF_THE_SEA_GOD_RIGHT_PRONG_FROM_SHRINE_OF_THE_SEA_GOD_LADDERS_WEST),
    SCENE_EXITS(ShrineOfTheSeaGodRightProng),
    SCENE_EXIT(SHRINE_OF_THE_SEA_GOD_RIGHT_PRONG_TO_SHRINE_OF_THE_SEA_GOD_LADDERS_EAST,
               ShrineOfTheSeaGodLadders,
               SHRINE_OF_THE_SEA_GOD_LADDERS_FROM_SHRINE_OF_THE_SEA_GOD_RIGHT_PRONG_EAST),
    SCENE_EXITS_END,
};

static ACTOR_PLACE ShrineOfTheSeaGodPlacements[] = {
    {SCENE_TABLE_END},
};

static ACTOR_PLACE ShrineOfTheSeaGodEntranceActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_FLOATING_LOG_WEST_EAST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    224, 0, 216, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_FLOATING_LOG_WEST_EAST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    256, 0, 280, FACING_SOUTH, TALK_FACING_KEEP,
                    ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 328, 0, 168,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 248, 0, 168,
                    FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_RIKI, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 340, 0, 168, FACING_WEST,
                    TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_TAVI, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 232, 0, 168, FACING_EAST,
                    TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_KRADEN, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 0, 0, 0, FACING_SOUTH,
                    TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

static ACTOR_PLACE ShrineOfTheSeaGodSideRoomActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_FLAME_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 328, 0, 184,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_EXCLAMATION_BUBBLE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 0, 0, 0,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_PLANK_BRIDGE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 216, 0, 272,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_RIKI, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 0, 0, 0, FACING_SOUTH,
                    TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

static ACTOR_PLACE ShrineOfTheSeaGodCrossroadsActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 216, 0, 296,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_LOG_PAIR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 248, 0, 216,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_PLANK_BRIDGE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 408, 0, 216,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_PLANK_BRIDGE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 520, 0, 232,
                    FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_PLANK_BRIDGE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 536, 0, 344,
                    FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_PLANK_BRIDGE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 408, 0, 328,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_PLANK_BRIDGE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 408, 0, 328,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_JUPITER_DJINNI, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 472, 0, 328,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

static ACTOR_PLACE ShrineOfTheSeaGodFootprintsActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_FOOTPRINTS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 0, 0, 0, FACING_SOUTH,
                    TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_FOOTPRINTS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 0, 0, 0, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_FOOTPRINTS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 0, 0, 0, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_FOOTPRINTS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 0, 0, 0, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_FOOTPRINTS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 0, 0, 0, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_FOOTPRINTS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 0, 0, 0, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_FOOTPRINTS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 0, 0, 0, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_FOOTPRINTS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 0, 0, 0, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_FOOTPRINTS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 0, 0, 0, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_FOOTPRINTS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 0, 0, 0, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_FOOTPRINTS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 0, 0, 0, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_FOOTPRINTS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 0, 0, 0, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_FOOTPRINTS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 0, 0, 0, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_FOOTPRINTS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 0, 0, 0, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_FOOTPRINTS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 0, 0, 0, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_FOOTPRINTS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 0, 0, 0, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    {SCENE_TABLE_END},
};

static ACTOR_PLACE ShrineOfTheSeaGodBreathActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_FLAME_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 344, 0, 248,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_EXCLAMATION_BUBBLE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 0, 0, 0,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_PUDDLE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 136, 0, 296, FACING_SOUTH,
                    TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_PUDDLE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 168, 0, 296, FACING_SOUTH,
                    TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_PUDDLE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 168, 0, 280, FACING_SOUTH,
                    TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_PLANK_BRIDGE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 328, 0, 552,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_JUPITER_DJINNI, FLAG_DJINNI(DJINNI_BREATH), MOVEMENT_TYPE_STAND, 0, 0, 0,
                    FACING_SOUTH, TALK_FACING_PARTY, 0),
    {SCENE_TABLE_END},
};

static ACTOR_PLACE ShrineOfTheSeaGodExteriorActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 248, 0, 248,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_BLOCK, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 232, 0, 424,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_BLOCK, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 232, 0, 408,
                    FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_BLOCK, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 232, 0, 392,
                    FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    {SCENE_TABLE_END},
};

static ACTOR_PLACE ShrineOfTheSeaGodBrokenBridgesActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_PLANK_BRIDGE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 216, 0, 248,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_PLANK_BRIDGE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 312, 0, 264,
                    FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_PLANK_BRIDGE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 408, 0, 232,
                    FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_PLANK_BRIDGE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 312, 0, 376,
                    FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_LOG_PAIR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 360, 0, 424,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_PLANK_BRIDGE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 328, 0, 216,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_PLANK_BRIDGE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 408, 0, 360,
                    FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_PLANK_BRIDGE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 328, 0, 216,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_PLANK_BRIDGE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 408, 0, 360,
                    FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 344, 0, 616,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 296, 0, 616,
                    FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 456, 0, 392,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 504, 0, 392,
                    FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_SPLASH, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 0, 0, 0, FACING_SOUTH,
                    TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_SPLASH, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 0, 0, 0, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_SPLASH, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 0, 0, 0, FACING_SOUTH,
                    TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_SPLASH, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 0, 0, 0, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_MARKER, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
                    448, 0, 248, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_MARKER, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
                    464, 0, 248, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_MARKER, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
                    456, 0, 240, FACING_SOUTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

static ACTOR_PLACE ShrineOfTheSeaGodIslandActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_FLOATING_LOG_WEST_EAST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    160, 0, 202, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_FLOATING_LOG_WEST_EAST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    176, 0, 298, FACING_SOUTH, TALK_FACING_KEEP,
                    ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_FLOATING_LOG_WEST_EAST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    320, 0, 218, FACING_SOUTH, TALK_FACING_KEEP,
                    ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    {SCENE_TABLE_END},
};

static CUE ShrineOfTheSeaGodCues[] = {
    {CUE_TABLE_END},
};

static CUE ShrineOfTheSeaGodEntranceCues[] = {
    {CUE_EXIT, SHRINE_OF_THE_SEA_GOD_ENTRANCE_SHRINE_OF_THE_SEA_GOD_CROSSROADS, CONDITION_ALWAYS,
     SHRINE_OF_THE_SEA_GOD_ENTRANCE_SHRINE_OF_THE_SEA_GOD_CROSSROADS},
    {CUE_EXIT, SHRINE_OF_THE_SEA_GOD_ENTRANCE_SHRINE_OF_THE_SEA_GOD_SIDE_ROOM, CONDITION_ALWAYS,
     SHRINE_OF_THE_SEA_GOD_ENTRANCE_SHRINE_OF_THE_SEA_GOD_SIDE_ROOM},
    {CUE_EXIT, SHRINE_OF_THE_SEA_GOD_ENTRANCE_WORLD_MAP, CONDITION_ALWAYS,
     SHRINE_OF_THE_SEA_GOD_ENTRANCE_WORLD_MAP},
    {PSYNERGY_ON_ACTOR(ABILITY_LASH), ACTOR_ENTRANCE_EAST_POST, FLAG_SHRINE_ROPE_TIED,
     SCRIPT_REF(scShrineOfTheSeaGodLashRope)},
    {PSYNERGY_ANYWHERE(ABILITY_SAND, PSYNERGY_PHASE_AFTER_CAST), 0, CONDITION_ALWAYS,
     SCRIPT_REF(scShrineOfTheSeaGodCastSand)},
    {PSYNERGY_ANYWHERE(ABILITY_SAND, PSYNERGY_PHASE_FADES), 0, CONDITION_ALWAYS,
     SCRIPT_REF(scShrineOfTheSeaGodEndSand)},
    {CUE_STEP, RIKI_THROWS_ROPE_METATILE, FLAG_RIKI_GAVE_UP,
     SCRIPT_REF(scShrineOfTheSeaGodThrowRopeAgain)},
    {CUE_TABLE_END},
};

static CUE ShrineOfTheSeaGodSideRoomCues[] = {
    {CUE_EXIT, SHRINE_OF_THE_SEA_GOD_SIDE_ROOM_SHRINE_OF_THE_SEA_GOD_ENTRANCE, CONDITION_ALWAYS,
     SHRINE_OF_THE_SEA_GOD_SIDE_ROOM_SHRINE_OF_THE_SEA_GOD_ENTRANCE},
    {TALK_CUE_FACING(FACING_WEST), ACTOR_SIDE_ROOM_RIKI, CONDITION_ALWAYS,
     SCRIPT_REF(scShrineOfTheSeaGodStartleRiki)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ), ACTOR_SIDE_ROOM_RIKI, CONDITION_ALWAYS,
     MSGNO(MsgFieldICantFindAnythingAroundHere)},
    {CUE_TABLE_END},
};

static CUE ShrineOfTheSeaGodCrossroadsCues[] = {
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     SHRINE_OF_THE_SEA_GOD_CROSSROADS_SHRINE_OF_THE_SEA_GOD_BROKEN_BRIDGES, CONDITION_ALWAYS,
     SHRINE_OF_THE_SEA_GOD_CROSSROADS_SHRINE_OF_THE_SEA_GOD_BROKEN_BRIDGES},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     SHRINE_OF_THE_SEA_GOD_CROSSROADS_SHRINE_OF_THE_SEA_GOD_ISLAND_WEST, CONDITION_ALWAYS,
     SHRINE_OF_THE_SEA_GOD_CROSSROADS_SHRINE_OF_THE_SEA_GOD_ISLAND_WEST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     SHRINE_OF_THE_SEA_GOD_CROSSROADS_SHRINE_OF_THE_SEA_GOD_ISLAND_EAST, CONDITION_ALWAYS,
     SHRINE_OF_THE_SEA_GOD_CROSSROADS_SHRINE_OF_THE_SEA_GOD_ISLAND_EAST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     SHRINE_OF_THE_SEA_GOD_CROSSROADS_SHRINE_OF_THE_SEA_GOD_FOOTPRINTS, CONDITION_ALWAYS,
     SHRINE_OF_THE_SEA_GOD_CROSSROADS_SHRINE_OF_THE_SEA_GOD_FOOTPRINTS},
    {CUE_EXIT, SHRINE_OF_THE_SEA_GOD_CROSSROADS_SHRINE_OF_THE_SEA_GOD_ENTRANCE, CONDITION_ALWAYS,
     SHRINE_OF_THE_SEA_GOD_CROSSROADS_SHRINE_OF_THE_SEA_GOD_ENTRANCE},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST), ACTOR_CROSSROADS_PILLAR,
     FLAG_CROSSROADS_PILLAR_MOVED, SCRIPT_REF(scShrineOfTheSeaGodLiftBlock)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_CROSSROADS_PILLAR, FLAG_CROSSROADS_PILLAR_MOVED,
     SCRIPT_REF(scShrineOfTheSeaGodMovePillar)},
    {CUE_STEP, CROSSROADS_BRIDGE_END_METATILE, FLAG_LEADER_IN_FRONT,
     SCRIPT_REF(scShrineOfTheSeaGodDrawLeaderInFront)},
    {CUE_STEP, CROSSROADS_LADDER_FOOT_METATILE, IF_FLAG_SET(FLAG_LEADER_IN_FRONT),
     SCRIPT_REF(scShrineOfTheSeaGodDrawLeaderBehind)},
    {CUE_STEP, CROSSROADS_BROKEN_BRIDGE_METATILE, FLAG_CROSSROADS_BRIDGE_BROKEN,
     SCRIPT_REF(scShrineOfTheSeaGodBreakCrossroadsBridge)},
    {CUE_STEP, CROSSROADS_LADDER_FOOT_METATILE, FLAG_DJINNI_FLED_EAST,
     SCRIPT_REF(scShrineOfTheSeaGodDjinniFleesEast)},
    {CUE_STEP, CROSSROADS_BREATH_FLEES_SOUTH_METATILE, FLAG_DJINNI_FLED_SOUTH,
     SCRIPT_REF(scShrineOfTheSeaGodDjinniFleesSouth)},
    {CUE_TABLE_END},
};

static CUE ShrineOfTheSeaGodFootprintsCues[] = {
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_SHRINE_OF_THE_SEA_GOD_CROSSROADS, CONDITION_ALWAYS,
     SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_SHRINE_OF_THE_SEA_GOD_CROSSROADS},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_SHRINE_OF_THE_SEA_GOD_BREATH_NORTHEAST, CONDITION_ALWAYS,
     SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_SHRINE_OF_THE_SEA_GOD_BREATH_NORTHEAST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_SHRINE_OF_THE_SEA_GOD_BREATH_SOUTHEAST, CONDITION_ALWAYS,
     SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_SHRINE_OF_THE_SEA_GOD_BREATH_SOUTHEAST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_SHRINE_OF_THE_SEA_GOD_BREATH_WEST, CONDITION_ALWAYS,
     SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_SHRINE_OF_THE_SEA_GOD_BREATH_WEST},
    {CUE_TABLE_END},
};
// clang-format on

static CUE    ShrineOfTheSeaGodBreathCues[] = {
    {CUE_EXIT,
     SHRINE_OF_THE_SEA_GOD_BREATH_SHRINE_OF_THE_SEA_GOD_EXTERIOR, CONDITION_ALWAYS,
     SHRINE_OF_THE_SEA_GOD_BREATH_SHRINE_OF_THE_SEA_GOD_EXTERIOR},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     SHRINE_OF_THE_SEA_GOD_BREATH_SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_NORTHEAST, CONDITION_ALWAYS,
     SHRINE_OF_THE_SEA_GOD_BREATH_SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_NORTHEAST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     SHRINE_OF_THE_SEA_GOD_BREATH_SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_WEST, CONDITION_ALWAYS,
     SHRINE_OF_THE_SEA_GOD_BREATH_SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_WEST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     SHRINE_OF_THE_SEA_GOD_BREATH_SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_SOUTHEAST, CONDITION_ALWAYS,
     SHRINE_OF_THE_SEA_GOD_BREATH_SHRINE_OF_THE_SEA_GOD_FOOTPRINTS_SOUTHEAST},
    {PSYNERGY_ON_ACTOR(ABILITY_FROST),
     ACTOR_FIRST_PUDDLE, FLAG_SHRINE_FIRST_PUDDLE_FROZEN,
     SCRIPT_REF(scShrineOfTheSeaGodFreezeFirstPuddle)},
    {PSYNERGY_ON_ACTOR(ABILITY_FROST),
     ACTOR_SECOND_PUDDLE, FLAG_SHRINE_SECOND_PUDDLE_FROZEN,
     SCRIPT_REF(scShrineOfTheSeaGodFreezeSecondPuddle)},
    {PSYNERGY_ON_ACTOR(ABILITY_FROST),
     ACTOR_THIRD_PUDDLE, FLAG_SHRINE_THIRD_PUDDLE_FROZEN,
     SCRIPT_REF(scShrineOfTheSeaGodFreezeThirdPuddle)},
    {CUE_PUSH, 0, CONDITION_ALWAYS, SCRIPT_REF(scShrineOfTheSeaGodLiftBlock)},
    {CUE_PUSHED,
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scShrineOfTheSeaGodSetDownTorch)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_TORCH, CONDITION_ALWAYS,
     SCRIPT_REF(scShrineOfTheSeaGodLiftBlock)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_TORCH, CONDITION_ALWAYS,
     SCRIPT_REF(scShrineOfTheSeaGodSetDownTorch)},
    {CUE_STEP,
     LEDGE_ROOM_SOUTH_STAIRS_METATILE, FLAG_DJINNI_BY_LEDGE,
     SCRIPT_REF(scShrineOfTheSeaGodDjinniRunsNorth)},
    {CUE_STEP,
     LEDGE_ROOM_SOUTH_PATH_METATILE, FLAG_DJINNI_BY_LEDGE,
     SCRIPT_REF(scShrineOfTheSeaGodDjinniRunsWest)},
    {CUE_STEP,
     LEDGE_ROOM_WAY_UP_METATILE, FLAG_DJINNI_ON_LEDGE,
     SCRIPT_REF(scShrineOfTheSeaGodDjinniHopsOntoLedge)},
    {CUE_STEP,
     STEP_LEDGE_SOUTHEAST_WAY_UP, FLAG_DJINNI_CHASE_OVER,
     SCRIPT_REF(scShrineOfTheSeaGodChaseDjinni)},
    {CUE_STEP,
     STEP_LEDGE_EAST_SIDE_SOUTH, FLAG_DJINNI_CHASE_OVER,
     SCRIPT_REF(scShrineOfTheSeaGodChaseDjinni)},
    {CUE_STEP,
     STEP_LEDGE_EAST_SIDE_NORTH, FLAG_DJINNI_CHASE_OVER,
     SCRIPT_REF(scShrineOfTheSeaGodChaseDjinni)},
    {CUE_STEP,
     STEP_LEDGE_NORTH_SIDE_EAST, FLAG_DJINNI_CHASE_OVER,
     SCRIPT_REF(scShrineOfTheSeaGodChaseDjinni)},
    {CUE_STEP,
     STEP_LEDGE_NORTH_SIDE_WEST, FLAG_DJINNI_CHASE_OVER,
     SCRIPT_REF(scShrineOfTheSeaGodChaseDjinni)},
    {CUE_STEP,
     STEP_LEDGE_WEST_SIDE_NORTH, FLAG_DJINNI_CHASE_OVER,
     SCRIPT_REF(scShrineOfTheSeaGodChaseDjinni)},
    {CUE_STEP,
     STEP_LEDGE_WEST_SIDE_SOUTH, FLAG_DJINNI_CHASE_OVER,
     SCRIPT_REF(scShrineOfTheSeaGodChaseDjinni)},
    {CUE_STEP,
     STEP_LEDGE_SOUTHWEST_WAY_UP, FLAG_DJINNI_CHASE_OVER,
     SCRIPT_REF(scShrineOfTheSeaGodChaseDjinni)},
    {CUE_TALK,
     ACTOR_BREATH, CONDITION_ALWAYS,
     SCRIPT_REF(scShrineOfTheSeaGodFightBreath)},
    {CUE_TABLE_END},
};

static CUE ShrineOfTheSeaGodExteriorCues[] = {
    {CUE_EXIT,
     SHRINE_OF_THE_SEA_GOD_EXTERIOR_SHRINE_OF_THE_SEA_GOD_BREATH, CONDITION_ALWAYS,
     SHRINE_OF_THE_SEA_GOD_EXTERIOR_SHRINE_OF_THE_SEA_GOD_BREATH},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     SHRINE_OF_THE_SEA_GOD_EXTERIOR_SHRINE_OF_THE_SEA_GOD_BROKEN_BRIDGES, CONDITION_ALWAYS,
     SHRINE_OF_THE_SEA_GOD_EXTERIOR_SHRINE_OF_THE_SEA_GOD_BROKEN_BRIDGES},
    {CUE_PUSHED,
     0, FLAG_PILLAR_IN_HOLE,
     SCRIPT_REF(scShrineOfTheSeaGodPushPillarIntoHole)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_EXTERIOR_PILLAR, FLAG_PILLAR_IN_HOLE,
     SCRIPT_REF(scShrineOfTheSeaGodPushPillarIntoHole)},
    {CUE_TABLE_END},
};

static CUE ShrineOfTheSeaGodBrokenBridgesCues[] = {
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     SHRINE_OF_THE_SEA_GOD_BROKEN_BRIDGES_SHRINE_OF_THE_SEA_GOD_EXTERIOR, CONDITION_ALWAYS,
     SHRINE_OF_THE_SEA_GOD_BROKEN_BRIDGES_SHRINE_OF_THE_SEA_GOD_EXTERIOR},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     SHRINE_OF_THE_SEA_GOD_BROKEN_BRIDGES_SHRINE_OF_THE_SEA_GOD_CROSSROADS, CONDITION_ALWAYS,
     SHRINE_OF_THE_SEA_GOD_BROKEN_BRIDGES_SHRINE_OF_THE_SEA_GOD_CROSSROADS},
    {PSYNERGY_ON_ACTOR(ABILITY_LASH),
     ACTOR_SOUTH_ROPE_EAST_POST, FLAG_SHRINE_ROPE_TIED,
     0},
    {PSYNERGY_ON_ACTOR(ABILITY_LASH),
     ACTOR_NORTH_ROPE_WEST_POST, FLAG_SHRINE_SECOND_ROPE_TIED,
     0},
    {CUE_STEP,
     FIRST_BROKEN_BRIDGE_METATILE, FLAG_FIRST_BRIDGE_BROKEN,
     SCRIPT_REF(scShrineOfTheSeaGodBreakFirstBridge)},
    {CUE_STEP,
     SECOND_BROKEN_BRIDGE_METATILE, FLAG_SECOND_BRIDGE_BROKEN,
     SCRIPT_REF(scShrineOfTheSeaGodBreakSecondBridge)},
    {CUE_TALK,
     ACTOR_CHEST_NORTHWEST_MARKER, CONDITION_ALWAYS,
     SCRIPT_REF(scShrineOfTheSeaGodOpenFieldMenu)},
    {CUE_TALK,
     ACTOR_CHEST_NORTHEAST_MARKER, CONDITION_ALWAYS,
     SCRIPT_REF(scShrineOfTheSeaGodOpenFieldMenu)},
    {CUE_TALK,
     ACTOR_CHEST_NORTH_MARKER, CONDITION_ALWAYS,
     SCRIPT_REF(scShrineOfTheSeaGodOpenFieldMenu)},
    {CUE_TABLE_END},
};

static CUE ShrineOfTheSeaGodIslandCues[] = {
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     SHRINE_OF_THE_SEA_GOD_ISLAND_SHRINE_OF_THE_SEA_GOD_CROSSROADS_WEST, CONDITION_ALWAYS,
     SHRINE_OF_THE_SEA_GOD_ISLAND_SHRINE_OF_THE_SEA_GOD_CROSSROADS_WEST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     SHRINE_OF_THE_SEA_GOD_ISLAND_SHRINE_OF_THE_SEA_GOD_CROSSROADS_EAST, CONDITION_ALWAYS,
     SHRINE_OF_THE_SEA_GOD_ISLAND_SHRINE_OF_THE_SEA_GOD_CROSSROADS_EAST},
    {CUE_EXAMINE,
     ISLAND_STATUE_METATILE, CONDITION_ALWAYS,
     SCRIPT_REF(scShrineOfTheSeaGodExamineStatue)},
    {USE_ITEM(ITEM_SEA_GODS_TEAR),
     ISLAND_STATUE_METATILE, CONDITION_ALWAYS,
     SCRIPT_REF(scShrineOfTheSeaGodUseSeaGodsTear)},
    {PSYNERGY_ANYWHERE(ABILITY_REVEAL, PSYNERGY_PHASE_ACTS),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scShrineOfTheSeaGodRevealStone)},
    {PSYNERGY_ANYWHERE(ABILITY_REVEAL, PSYNERGY_PHASE_FADES),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scShrineOfTheSeaGodHideStone)},
    {CUE_TABLE_END},
};

static CUE ShrineOfTheSeaGodStatueCues[] = {
    {CUE_EXAMINE,
     STATUE_ROOM_STATUE_METATILE, CONDITION_ALWAYS,
     SCRIPT_REF(scShrineOfTheSeaGodExamineStatue)},
    {USE_ITEM(ITEM_SEA_GODS_TEAR),
     STATUE_ROOM_STATUE_METATILE, CONDITION_ALWAYS,
     SCRIPT_REF(scShrineOfTheSeaGodSinkWithWater)},
    {CUE_TABLE_END},
};
