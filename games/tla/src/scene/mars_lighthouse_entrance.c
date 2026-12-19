// The Mars Lighthouse from its doors up to the dragons' hall: the steps outside
// in the storm and the frozen lower floors inside, in seven scenes that share
// this overlay.
//
// Felix climbs the ladders outside in the rain to the doors. Inside is the main
// hall, a maze of ice cones that Pound hammers flat, with arched doorways along
// its north wall. Up the stairs from one of them, at a dead end, a shaft of ice
// pokes through the floor: Grind on it sends a crack down into the ice wall in
// the small room east of the main hall, and Burst then blows that wall away.
// Behind it a room holds a teleport circle, and west of that a chamber of
// dragon heads breathes fire down at the floor until a white dragon statue,
// pushed all the way east, blocks the last of them. Past black ice where Felix
// slides until something stops him, white urn torches lit by Blaze send
// fireballs that crack a sheet of ice for Burst and melt the ice in their path,
// and Reveal shows a hidden circle in a room of stone posts. Balm, the Mercury
// Djinni, waits at the end of a black ice slide, and the Teleport Lapis lies in
// a chest on a ledge above the first room's circle. Teleport from the hidden
// circle leads on to the dragon face's rooms, where a dragon face wakes and
// crawls west breathing fire while Felix crosses the ice ahead of it, and holes
// in the floor drop him to the dragons' hall; the jumping puzzle round the Sol
// Blade chest has cracked tiles that do the same. Last of all, Blaze at the
// main hall's westernmost torch cracks its big sheet of ice, on the way to the
// Mars Djinni Fugue.

#include "graphics/palette_buffers.h"
#include "scene/flame_throwers.h"
#include "field/field_engine.h"
#include "field/script_inline.h"
#include "field/metatile_target.h"
#include "scene/scene_puzzles.h"

struct MAP_METATILE;

static Sint32 fdLeaderKnockBack(void);
static Sint32 scActorAttach(Sint32      torchId,
                            Sint32      sparkleId,
                            Sint32      fireballId,
                            Sint32      facing,
                            const void *path);
static void   scActorRollAndCrumble(struct ACTOR *actor);
Sint32        scFlameThrowersHasHitLeader(void);
static void
scFlameThrowerSendForward(Sint32 *pos, Sint32 speed, Sint32 offScreen);
static void
scFlameThrowerSendBackward(Sint32 *pos, Sint32 speed, Sint32 offScreen);
static void scFlameThrowerSendEast(Sint32 *pos, Sint32 speed, Sint32 offScreen);
static void scFlameThrowerSendWest(Sint32 *pos, Sint32 speed, Sint32 offScreen);
static void scLeaderSlideOnIceFromEdge(void);
static void fdLeaderSlideOnIce(void);
static void fdLeaderSlideOnIceAhead(void);
static void fdLeaderStopIfPending(void);
static void scTeleportStartShimmer(void);
static void scTeleportStopShimmer(void);
static void scTeleportArriveWhirling(void);
static Bool fdActorIsTouching(struct ACTOR *a, struct ACTOR *b);
static Bool fdActorIsBeside(struct ACTOR *a, struct ACTOR *b);
static Sint32 scListCountEntries(Uint16 *list);
static void   fdPaletteCycleFade(void);

static void   scMarsLighthouseEntranceBlazeTorch(void);
static void   scMarsLighthouseEntranceShootFireballAtIceSheet(void);
static void   scMarsLighthouseEntranceCrackIceSheet(void);
static void   scMarsLighthouseEntranceDrawCrackedSheet(void);
static void   scMarsLighthouseEntranceCheckIce(void);
static void   scMarsLighthouseEntranceBlockRetreatAtChest(void);
static void   scMarsLighthouseEntranceTeleportFromNorthCircle(void);
static void   scMarsLighthouseEntranceShootBalmFireball(void);
static void   scMarsLighthouseEntranceTeleportFromBalm(void);
static void   scMarsLighthouseEntranceTeleportFromHiddenCircle(void);
static void   scMarsLighthouseEntranceRevealTeleportCircle(void);
static void   scMarsLighthouseEntranceHideTeleportCircle(void);
static void   scMarsLighthouseEntranceBlazeHiddenCircleWestTorch(void);
static void   scMarsLighthouseEntranceShootFireballAtHiddenCircleIceSheet(void);
static void   scMarsLighthouseEntranceWatchFireballCrackHiddenCircleIce(void);
static void   scMarsLighthouseEntranceCrackHiddenCircleIceSheet(void);
static void   scMarsLighthouseEntranceBlazeHiddenCircleEastTorch(void);
static void   scMarsLighthouseEntranceShootFireballThroughIce(void);
static void   scMarsLighthouseEntranceWatchFireballMeltIce(void);
static void   scMarsLighthouseEntranceMeltIceInPath(void);
static void   scMarsLighthouseEntranceWakeDragonFace(void);
static void   scMarsLighthouseEntranceShootDragonFaceLowerFireball(void);
static void   scMarsLighthouseEntranceClearFireballRow(void);
static void   scMarsLighthouseEntranceSlideFromEdge(void);
static Bool   scMarsLighthouseEntranceRideFireballIfHit(void);
static Sint32 scMarsLighthouseEntranceRideFireball(void);
static void   scMarsLighthouseEntranceTeleportFromDragonFaceNorth(void);
static void   scMarsLighthouseEntranceTeleportFromDragonFaceSouth(void);
static void   scMarsLighthouseEntranceStartPoundIceCone(Sint32 phase,
                                                        Sint32 frame);
static void   scMarsLighthouseEntranceScatterIceChips(Sint32 id);
static void   scMarsLighthouseEntranceFlingIceCone(struct ACTOR *actor);
static void
scMarsLighthouseEntranceFallThroughCrack(const struct MAP_METATILE *metatile);
static void scMarsLighthouseEntranceDrawHoleMask(void);
static void scLeaderSetSlideStopped(Sint32 stopped);
#include "scene/exits/mars_lighthouse.h"
#include "scene/exits/world_map.h"
#include "field/field_psynergy_state.h"
#include "scene/scene_actors.h"
#include "field/field_effect.h"
#include "scene/mars_lighthouse_shared.h"
#include "edition.h"
#include "macros.h"
#include "scene/script_check_spheres_overlap.h"
#include "field/actor_script.h"
#include "text/msg_ids.h"

#if FIX_FUNCTION_SIGNATURES
void scFieldEffectSpawn(Sint32                x,
                        Sint32                y,
                        Sint32                z,
                        Sint32                velocityX,
                        Sint32                velocityY,
                        Sint32                velocityZ,
                        Uint32                flags,
                        const EFFECT_OPTIONS *options);
#endif
static UNREAD_RESULT scFlameThrowerSet(Sint32 index, Sint32 value);
static void          scFlameThrowersCreate(void);
static void          scFlameThrowersSetMode(Sint16 value);

// Felix has teleported from the north circle once.
#define FLAG_TELEPORTED_ONCE                  0xa36
// Grind on the shaft of ice cracked the ice sheet a floor below.
#define FLAG_ICE_SHAFT_GROUND                 0xa3e
#define FLAG_ENTRANCE_SHEET_BURST             0xa3f
#define FLAG_ENTRANCE_SECOND_SHEET_BURST      0xa47
// A fireball cracked it.
#define FLAG_ENTRANCE_SECOND_SHEET_CRACKED    0xa48
// The fireball melted the ice in its path.
#define FLAG_HIDDEN_CIRCLE_ICE_MELTED         0xa49
#define FLAG_HIDDEN_CIRCLE_SHEET_CRACKED      0xa4c
#define FLAG_HIDDEN_CIRCLE_SHEET_BURST        0xa4d
#define FLAG_DRAGON_FACE_STATUE_BLOCKS_FLAMES 0xa4e
#define FLAG_ENTRANCE_STATUE_BLOCKS_FLAMES    0xa4f
#define FLAG_ENTRANCE_SHEET_CRACKED           FLAG_SCENE_TEMP(0x30)
#define FLAG_ENTRANCE_SECOND_SHEET_SHOWN      FLAG_SCENE_TEMP(0x31)
#define FLAG_HIDDEN_CIRCLE_SHEET_SHOWN        FLAG_SCENE_TEMP(0x32)
#define FLAG_DRAGON_FACE_AWAKE                FLAG_SCENE_TEMP(0x34)

// The teleport circles that lead within one scene, each the metatile behaviour
// of its circle, the exit Teleport takes from it and the entrance on it. In the
// entrance rooms the south circle is the one behind the burst ice wall and the
// north circle the one by the Teleport Lapis chest; in the dragon face's rooms
// the north circle is in the room by the long hall and the south one below it,
// by a dragon head on the wall. Each circle sends the party to the other of its
// pair.
typedef enum MARS_LIGHTHOUSE_ENTRANCE_TELEPORT_CIRCLE
{
    ENTRANCE_SOUTH_CIRCLE    = 17,
    ENTRANCE_NORTH_CIRCLE    = 18,
    DRAGON_FACE_NORTH_CIRCLE = 12,
    DRAGON_FACE_SOUTH_CIRCLE = 13
} MARS_LIGHTHOUSE_ENTRANCE_TELEPORT_CIRCLE;

// The other metatile behaviours this overlay's cue rows answer, besides the
// circles' and the holes' (a hole's behaviour is the exit Felix drops through).
// Black ice Felix slides across; the cracked ice room's cracked tiles, of which
// those with MAP_METATILE_FLOOR_HOLE give way, and its pillar tops; the
// metatile at the head of the dragon face rooms' slide that wakes the dragon
// face; the ice wall Grind cracks and the sheet over the lower passage, and the
// main hall's big sheet of ice, each answering Burst.
enum
{
    METATILE_BEHAVIOR_BLACK_ICE        = 30,
    METATILE_BEHAVIOR_CRACKED_ICE_TILE = 31,
    METATILE_BEHAVIOR_PILLAR_TOP       = 35,
    METATILE_BEHAVIOR_WAKE_DRAGON_FACE = 35,
    METATILE_BEHAVIOR_CRACKED_ICE_WALL = 80,
    METATILE_BEHAVIOR_BIG_ICE_SHEET    = 81
};

// Balm's room's entrance at the north end of its east hall, where the flame
// thrower is, which the set-up reads.
enum
{
    BALM_EAST_HALL_NORTH_ENTRANCE = 10
};

// The dragon face rooms' entrances that the set-up reads: onto its southwest
// floor from the southeast and the middle east floors, and onto its north floor
// from the middle west one.
enum
{
    DRAGON_FACE_SOUTHWEST_FROM_SOUTHEAST   = 2,
    DRAGON_FACE_SOUTHWEST_FROM_MIDDLE_EAST = 4,
    DRAGON_FACE_NORTH_FROM_MIDDLE_WEST     = 11
};

// The passages between the parts of a scene's map
// (scene/exits/mars_lighthouse.h names only the exits between scenes). An exit
// and the entrance on its side share a number; most join a doorway in one
// part's north wall to the foot of a passage leading south out of another.

// The ice shaft scene's passages between its parts: the east room, where the
// shaft stands, the west room and the corridors north-west and north-east of
// them.
enum
{
    ICE_SHAFT_EAST_TO_NORTHWEST = 3,
    ICE_SHAFT_NORTHWEST_TO_EAST,
    ICE_SHAFT_WEST_TO_NORTHWEST = 7,
    ICE_SHAFT_NORTHWEST_TO_WEST,
    ICE_SHAFT_EAST_TO_NORTHEAST,
    ICE_SHAFT_NORTHEAST_TO_EAST,
    ICE_SHAFT_NORTHWEST_FROM_EAST = 4,
    ICE_SHAFT_WEST_FROM_NORTHWEST = 7,
    ICE_SHAFT_NORTHWEST_FROM_WEST,
    ICE_SHAFT_EAST_FROM_NORTHEAST,
    ICE_SHAFT_NORTHEAST_FROM_EAST
};

// The entrance rooms' passages between their parts: the south-west hall, the
// room south-east of it, the north rooms and the flame chamber north-west of
// them.
enum
{
    ENTRANCE_SOUTHWEST_TO_SOUTHEAST_WEST = 6,
    ENTRANCE_SOUTHEAST_TO_SOUTHWEST_WEST,
    ENTRANCE_SOUTHWEST_TO_SOUTHEAST_EAST,
    ENTRANCE_SOUTHEAST_TO_SOUTHWEST_EAST,
    ENTRANCE_SOUTHEAST_TO_NORTH,
    ENTRANCE_NORTH_TO_SOUTHEAST,
    ENTRANCE_NORTH_TO_FLAME_CHAMBER_WEST,
    ENTRANCE_FLAME_CHAMBER_TO_NORTH_WEST,
    ENTRANCE_NORTH_TO_FLAME_CHAMBER_EAST,
    ENTRANCE_FLAME_CHAMBER_TO_NORTH_EAST,
    ENTRANCE_SOUTHWEST_FROM_SOUTHEAST_WEST = 6,
    ENTRANCE_SOUTHEAST_FROM_SOUTHWEST_WEST,
    ENTRANCE_SOUTHWEST_FROM_SOUTHEAST_EAST,
    ENTRANCE_SOUTHEAST_FROM_SOUTHWEST_EAST,
    ENTRANCE_SOUTHEAST_FROM_NORTH,
    ENTRANCE_NORTH_FROM_SOUTHEAST,
    ENTRANCE_NORTH_FROM_FLAME_CHAMBER_WEST,
    ENTRANCE_FLAME_CHAMBER_FROM_NORTH_WEST,
    ENTRANCE_NORTH_FROM_FLAME_CHAMBER_EAST,
    ENTRANCE_FLAME_CHAMBER_FROM_NORTH_EAST
};

// Balm's rooms' passages into the long corridor between their south-west room
// and their east hall.
enum
{
    BALM_SOUTHWEST_TO_CORRIDOR = 8,
    BALM_CORRIDOR_TO_SOUTHWEST,
    BALM_EAST_HALL_TO_CORRIDOR,
    BALM_CORRIDOR_TO_EAST_HALL,
    BALM_SOUTHWEST_FROM_CORRIDOR = 8,
    BALM_CORRIDOR_FROM_SOUTHWEST,
    BALM_CORRIDOR_FROM_EAST_HALL = 11
};

// The hidden circle rooms' passages between their parts: the south hall, the
// north-east room, the north-west room, the middle room below it and the
// south-east room.
enum
{
    HIDDEN_CIRCLE_SOUTH_TO_NORTHEAST = 3,
    HIDDEN_CIRCLE_NORTHEAST_TO_SOUTH,
    HIDDEN_CIRCLE_NORTHEAST_TO_MIDDLE = 6,
    HIDDEN_CIRCLE_MIDDLE_TO_NORTHEAST,
    HIDDEN_CIRCLE_NORTHWEST_TO_MIDDLE_EAST,
    HIDDEN_CIRCLE_MIDDLE_TO_NORTHWEST_EAST,
    HIDDEN_CIRCLE_NORTHWEST_TO_MIDDLE_WEST,
    HIDDEN_CIRCLE_MIDDLE_TO_NORTHWEST_WEST,
    HIDDEN_CIRCLE_MIDDLE_TO_SOUTHEAST,
    HIDDEN_CIRCLE_SOUTHEAST_TO_MIDDLE,
    HIDDEN_CIRCLE_SOUTH_FROM_NORTHEAST = 3,
    HIDDEN_CIRCLE_NORTHEAST_FROM_SOUTH,
    HIDDEN_CIRCLE_NORTHEAST_FROM_MIDDLE = 6,
    HIDDEN_CIRCLE_MIDDLE_FROM_NORTHEAST,
    HIDDEN_CIRCLE_NORTHWEST_FROM_MIDDLE_EAST,
    HIDDEN_CIRCLE_MIDDLE_FROM_NORTHWEST_EAST,
    HIDDEN_CIRCLE_NORTHWEST_FROM_MIDDLE_WEST,
    HIDDEN_CIRCLE_MIDDLE_FROM_NORTHWEST_WEST,
    HIDDEN_CIRCLE_MIDDLE_FROM_SOUTHEAST,
    HIDDEN_CIRCLE_SOUTHEAST_FROM_MIDDLE
};

// The dragon face rooms' other passages between their floors: south-west,
// south-east, middle east, middle west and north.
enum
{
    DRAGON_FACE_SOUTHWEST_TO_SOUTHEAST = 2,
    DRAGON_FACE_SOUTHEAST_TO_SOUTHWEST,
    DRAGON_FACE_SOUTHWEST_TO_MIDDLE_EAST,
    DRAGON_FACE_MIDDLE_EAST_TO_SOUTHWEST,
    DRAGON_FACE_MIDDLE_WEST_TO_NORTH = 10,
    DRAGON_FACE_NORTH_TO_MIDDLE_WEST,
    DRAGON_FACE_MIDDLE_EAST_TO_MIDDLE_WEST = 14,
    DRAGON_FACE_MIDDLE_WEST_TO_MIDDLE_EAST,
    DRAGON_FACE_SOUTHEAST_FROM_SOUTHWEST     = 3,
    DRAGON_FACE_MIDDLE_EAST_FROM_SOUTHWEST   = 5,
    DRAGON_FACE_MIDDLE_WEST_FROM_NORTH       = 10,
    DRAGON_FACE_MIDDLE_EAST_FROM_MIDDLE_WEST = 14,
    DRAGON_FACE_MIDDLE_WEST_FROM_MIDDLE_EAST
};

// The cracked ice rooms' passages between the south-west room of cracked tiles,
// the corridor north of it and the north-west room of the two dragon statues.
enum
{
    CRACKED_ICE_SOUTHWEST_TO_NORTH = 2,
    CRACKED_ICE_NORTH_TO_SOUTHWEST,
    CRACKED_ICE_NORTH_TO_NORTHWEST,
    CRACKED_ICE_NORTHWEST_TO_NORTH   = 6,
    CRACKED_ICE_SOUTHWEST_FROM_NORTH = 2,
    CRACKED_ICE_NORTH_FROM_SOUTHWEST,
    CRACKED_ICE_NORTH_FROM_NORTHWEST,
    CRACKED_ICE_NORTHWEST_FROM_NORTH = 6
};

// The Mars Star rooms' passages from their hall to the corridor south-west of
// it and from that to the small room north of it, as
// mars_lighthouse_star_room.c names them.
enum
{
    STAR_ROOM_HALL_TO_CORRIDOR = 1,
    STAR_ROOM_CORRIDOR_TO_HALL,
    STAR_ROOM_CORRIDOR_TO_SMALL_ROOM,
    STAR_ROOM_SMALL_ROOM_TO_CORRIDOR,
    STAR_ROOM_HALL_FROM_CORRIDOR = 1,
    STAR_ROOM_CORRIDOR_FROM_HALL,
    STAR_ROOM_CORRIDOR_FROM_SMALL_ROOM,
    STAR_ROOM_SMALL_ROOM_FROM_CORRIDOR
};

// The attribute bit that makes a floor metatile here a hole Felix drops through
// to the room below; the field engine reads it elsewhere as
// MAP_METATILE_CLIMBABLE.
#define MAP_METATILE_FLOOR_HOLE MAP_METATILE_CLIMBABLE

// The pose of the ice cone sprite (SPRITE_STAKE) that a standing cone takes;
// the next is the cone Pound has flattened.
enum
{
    ICE_CONE_STANDING = 7
};

// The ticks Felix takes to shrink and sink out of sight through a hole.
#define SINK_TICKS 40

// The metatile columns where a pushed white dragon statue stands in the flames'
// way: under the last dragon head at the east end of the flame chamber, and
// under the dragon head on the wall of the dragon face rooms' urn torch.
enum
{
    ENTRANCE_STATUE_BLOCKING_COLUMN    = 20,
    DRAGON_FACE_STATUE_BLOCKING_COLUMN = 5
};

// The metatile columns Balm's room's dragon statue stops in on the black ice:
// pushed west from its place, from where it slides on to the ice's west end,
// and pushed east from there, from where it slides back.
enum
{
    ICE_STATUE_PUSHED_WEST_COLUMN = 11,
    ICE_STATUE_PUSHED_EAST_COLUMN = 10
};

// The rooms up the main hall's doorways (the ice shaft scene): two ice cones,
// the first placed out of sight at the map's corner, the shaft of ice Grind
// cracks (an unseen marker on it) and Fugue.
typedef enum MARS_LIGHTHOUSE_ICE_SHAFT_ACTOR_ID
{
    ACTOR_ICE_SHAFT_ICE_CONE_A = ACTOR_FIRST_PLACED,
    ACTOR_ICE_SHAFT_ICE_CONE_B,
    ACTOR_ICE_SHAFT,
    ACTOR_FUGUE
} MARS_LIGHTHOUSE_ICE_SHAFT_ACTOR_ID;

// The main hall and the rooms behind it (the entrance scene): the white dragon
// statue pushed into the flames, the flame chamber's four dragon heads, the urn
// torches at the main hall's west end (one lit in the same place as an unlit
// one, each shown by whether the lighthouse has thawed), two ice cones, the
// first placed out of sight at the map's corner, and the two ice sheets.
typedef enum MARS_LIGHTHOUSE_ENTRANCE_ACTOR_ID
{
    ACTOR_PUSHED_STATUE = ACTOR_FIRST_PLACED,
    ACTOR_ENTRANCE_FLAME_THROWER_A,
    ACTOR_ENTRANCE_FLAME_THROWER_B,
    ACTOR_ENTRANCE_FLAME_THROWER_C,
    ACTOR_ENTRANCE_FLAME_THROWER_D,
    ACTOR_ENTRANCE_TORCH_A,
    ACTOR_ENTRANCE_TORCH_B,
    ACTOR_LIT_TORCH,
    ACTOR_ENTRANCE_ICE_CONE_A,
    ACTOR_ENTRANCE_ICE_CONE_B,
    ACTOR_ICE_SHEET,
    ACTOR_UNLIT_TORCH,
    ACTOR_SECOND_ICE_SHEET,
    ACTOR_ENTRANCE_SPARKLE,         // the sparkle that leaves the lit torch
    ACTOR_ENTRANCE_FIREBALL,        // the fireball the sparkle sets rolling
    ACTOR_TELEPORT_LAPIS_CHEST = 64 // the Teleport Lapis chest, first actor its
                                    // map's chests make
} MARS_LIGHTHOUSE_ENTRANCE_ACTOR_ID;

// Balm's rooms: the dragon head and the urn torch its flames light, which sends
// fireballs down the corridor of ice cones, the two white dragon statues beside
// the doorway onto the black ice, five ice cones and Balm.
typedef enum MARS_LIGHTHOUSE_BALM_ACTOR_ID
{
    ACTOR_BALM_FLAME_THROWER = ACTOR_FIRST_PLACED,
    ACTOR_BALM_TORCH,
    ACTOR_BALM_WEST_STATUE,
    ACTOR_BALM_EAST_STATUE,
    ACTOR_BALM_ICE_CONE_A,
    ACTOR_BALM_ICE_CONE_B,
    ACTOR_BALM_ICE_CONE_C,
    ACTOR_BALM_ICE_CONE_D,
    ACTOR_BALM_ICE_CONE_E,
    ACTOR_BALM,
    ACTOR_BALM_SPARKLE,        // the sparkle that leaves the lit torch
    ACTOR_BALM_SECOND_SPARKLE, // placed, and sent nowhere
    ACTOR_BALM_FIREBALL        // the fireball the sparkle sets rolling
} MARS_LIGHTHOUSE_BALM_ACTOR_ID;

// The hidden circle's rooms: on each side a lit urn torch and the urn torch
// Blaze sends a fireball from, and the ice sheet the west fireball cracks.
typedef enum MARS_LIGHTHOUSE_HIDDEN_CIRCLE_ACTOR_ID
{
    ACTOR_WEST_LIT_TORCH = ACTOR_FIRST_PLACED,
    ACTOR_WEST_TORCH,
    ACTOR_EAST_LIT_TORCH,
    ACTOR_EAST_TORCH,
    ACTOR_HIDDEN_CIRCLE_ICE_SHEET,
    ACTOR_HIDDEN_CIRCLE_SPARKLE, // the sparkle that leaves the lit torch
    ACTOR_HIDDEN_CIRCLE_FIREBALL // the fireball the sparkle sets rolling
} MARS_LIGHTHOUSE_HIDDEN_CIRCLE_ACTOR_ID;

// The dragon face's rooms: the white dragon statue pushed into the flames, the
// dragon head on the wall and its urn torch, the dragon face that wakes and the
// torch below it, six ice cones, and the sparkle and fireball a torch sends.
typedef enum MARS_LIGHTHOUSE_DRAGON_FACE_ACTOR_ID
{
    ACTOR_UPPER_FLAME_THROWER = ACTOR_FIRST_PLACED + 1,
    ACTOR_UPPER_TORCH,
    ACTOR_DRAGON_FACE,
    ACTOR_LOWER_TORCH,
    ACTOR_DRAGON_FACE_ICE_CONE_A,
    ACTOR_DRAGON_FACE_ICE_CONE_B,
    ACTOR_DRAGON_FACE_ICE_CONE_C,
    ACTOR_DRAGON_FACE_ICE_CONE_D,
    ACTOR_DRAGON_FACE_ICE_CONE_E,
    ACTOR_DRAGON_FACE_ICE_CONE_F,
    ACTOR_DRAGON_FACE_SPARKLE, // the sparkle that leaves the lit torch
    ACTOR_DRAGON_FACE_FIREBALL // the fireball the sparkle sets rolling
} MARS_LIGHTHOUSE_DRAGON_FACE_ACTOR_ID;

// An urn torch's script call: the torches stand without a shadow.
static Sint32 scMarsLighthouseEntranceSetUpTorch(ACTOR *actor)
{
    fdActorSetSpriteFlags(actor, 0);
    return 0;
}

// Talking to the Mars Djinni Fugue, east of the shaft of ice in the room at the
// dead end up the main hall's stairs, from its east or south side, starts the
// battle with it.
static void scMarsLighthouseEntranceFightFugue(void)
{
    fdRequestDjinnBattle(ACTOR_FUGUE, DJINNI_FUGUE);
}

// Talking to the Mercury Djinni Balm, at the west end of the black ice below
// the two white dragon statues, starts the battle with it.
static void scMarsLighthouseEntranceFightBalm(void)
{
    fdRequestDjinnBattle(ACTOR_BALM, DJINNI_BALM);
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

static ACTOR_PLACE MarsLighthouseEntranceEmptyPlacements[];
static ACTOR_PLACE MarsLighthouseOutsidePlacements[];
static ACTOR_PLACE MarsLighthouseIceShaftPlacements[];
static ACTOR_PLACE MarsLighthouseEntrancePlacements[];
static ACTOR_PLACE MarsLighthouseBalmPlacements[];
static ACTOR_PLACE MarsLighthouseHiddenCirclePlacements[];
static ACTOR_PLACE MarsLighthouseDragonFacePlacements[];
static ACTOR_PLACE MarsLighthouseCrackedIcePlacements[];

// The waking dragon face in the dragon face rooms' long hall has crawled to its
// west end and stops breathing fire.
static Sint32      scMarsLighthouseEntranceDryDragonFace(void)
{
    scFlameThrowerSet(0, FLAME_THROWER_DRY | 1);
    return 0;
}

const ACTOR_PLACE *scGetActorPlacements(void)
{
    if (MainRoutineStateWork.next == SCENE_MARS_LIGHTHOUSE_OUTSIDE)
        return MarsLighthouseOutsidePlacements;
    if (MainRoutineStateWork.next == SCENE_MARS_LIGHTHOUSE_ICE_SHAFT)
        return MarsLighthouseIceShaftPlacements;
    if (MainRoutineStateWork.next == SCENE_MARS_LIGHTHOUSE_ENTRANCE)
        return MarsLighthouseEntrancePlacements;
    if (MainRoutineStateWork.next == SCENE_MARS_LIGHTHOUSE_BALM)
        return MarsLighthouseBalmPlacements;
    if (MainRoutineStateWork.next == SCENE_MARS_LIGHTHOUSE_HIDDEN_CIRCLE)
        return MarsLighthouseHiddenCirclePlacements;
    if (MainRoutineStateWork.next == SCENE_MARS_LIGHTHOUSE_DRAGON_FACE)
        return MarsLighthouseDragonFacePlacements;
    if (MainRoutineStateWork.next == SCENE_MARS_LIGHTHOUSE_CRACKED_ICE)
        return MarsLighthouseCrackedIcePlacements;
    return MarsLighthouseEntranceEmptyPlacements;
}

// Unused: as the dragon hall's, makes the next cast of Blaze a long spray
// (FIELD_STATE.blazeLongSpray): cast at a target, Blaze then takes
// BLAZE_LONG_SPRAY over BLAZE_SPRAY, and each cast clears it as it starts.
static UNUSED void scMarsLighthouseEntranceStartBlazeOnStatue(void)
{
    FIELD_STATE *state    = RamHeapSlots->fieldState;

    state->blazeLongSpray = 1;
}

#include "shared/map_metatile_get.c"
#include "shared/map_metatile_set.c"

#include "shared/actor_set_sprite_priority.c"

void                                                  fdTeleportPlayWhirl(void);
// Set while a whirlwind carries the leader in the two Jupiter Lighthouse rooms
// that raise one (jupiter_lighthouse_terraces.c and
// jupiter_lighthouse_right_tower_upper.c); shared/whirlwind_update.c clears it
// as the ride ends. The rooms of this overlay have no whirlwind, and nothing
// here but scInit's clear touches it.
Sint32 WhirlwindRiding                                BSS_DATA;
// The teleport circle's shimmer, a palette cycle that fdPaletteCycleFade steps.
Uint16 PaletteCycleBright                             BSS_DATA;
Uint16 *PaletteCycleSlots                             BSS_DATA;
Uint16 PaletteCycleTimer                              BSS_DATA;
Uint16 PaletteCycleDelay BSS_DATA                     ALIGNED(4);
Uint16 *PaletteSlots                                  BSS_DATA;
Uint16 *PaletteColors                                 BSS_DATA;
Uint16 *PaletteCycleColors                            BSS_DATA;
Uint16 PaletteCycleLength                             BSS_DATA;
Uint16 PaletteCycleIndex BSS_DATA                     ALIGNED(4);
Sint16 MarsLighthouseEntranceDragonFireTimer BSS_DATA ALIGNED(4);
Uint16 MarsLighthouseEntranceHoleMaskVram             BSS_DATA;
Uint32 MarsLighthouseEntranceHoleMaskSprite[3] BSS_DATA;
volatile Sint16 SlideOnIceStopped BSS_DATA;
METATILE_TARGET CrackedTiles      BSS_DATA;

static Sint32 scMapMetatileGetAttributes(Uint32 layer, Sint32 x, Sint32 z);
Sint32        fdMapGetTerrainHeight(Sint32 layer, Sint32 x, Sint32 z);
void          scSetActorSpritePriority(void *actor, Sint32 priority);

// Sets the metatiles under an ice cone: standing, it blocks the way, the ground
// there is raised and it is drawn in front; flattened (its flag, ACTOR.flag,
// set), the metatiles are clear and the ground is lowered again.
static void   scMarsLighthouseEntranceSetIceConeMetatiles(ACTOR *actor)
{
    Sint32 z, upperMetatile, height, groundMetatile, x;
    ACTOR *cone;
    Uint8 *layer;

    cone           = actor;
    x              = FIELD_METATILE(cone->x.fixed);
    z              = FIELD_METATILE(cone->z.fixed);
    groundMetatile = scMapMetatileGetAttributes(0, x, z);
    upperMetatile  = scMapMetatileGetAttributes(2, x, z);
    layer          = &cone->layer;
    height         = METATILE_HEIGHT_STEPS(
        fdMapGetTerrainHeight(cone->layer, cone->x.fixed, cone->z.fixed));
    if (fdScriptGetFlag(cone->flag))
    {
        upperMetatile  &= ~METATILE_CODE_BITS;
        groundMetatile &= ~MAP_METATILE_JUMP;
        if (METATILE_HEIGHT_STEPS(cone->groundHeight) != height)
            height -= 4;
    }
    else
    {
        upperMetatile  &= METATILE_ATTRIBUTE_BITS;
        upperMetatile  |= METATILE_ATTRIBUTES(METATILE_BEHAVIOR_WALL, 0);
        groundMetatile |= MAP_METATILE_JUMP;
        height         += 4;
        scSetActorSpritePriority(cone, 2);
    }
    scMapMetatileSetAttributes(0, x, z, groundMetatile);
    scMapMetatileSetAttributes(2, x, z, upperMetatile);
    fdMapGridSetMetatileHeight(
        FIELD_METATILE_ORIGIN(x), FIELD_METATILE_ORIGIN(z), *layer, height);
}

// Places the ice cones of a list ended by ACTOR_LIST_END, each row three
// halfwords: the cone, its standing pose and the flag set once Pound has
// flattened it, which picks the flattened pose after it.
static void scMarsLighthouseEntrancePlaceIceCones(Uint16 *table)
{
    Uint16      *row;
    FIELD_ACTOR *object;
    Sint16       flag;
    Sint16       animation;

    if (table[0] == ACTOR_LIST_END)
        return;
    for (row = table; row[0] != ACTOR_LIST_END; row += 3)
    {
        object    = (FIELD_ACTOR *)fdActorGet(row[0]);
        animation = row[1];
        flag      = row[2];

        fdActorSetSpriteFlags(object, 0);
        fdActorSelectAnimation(
            object, (Uint16)animation + fdScriptGetFlag((Uint16)flag));
        object->motionFlags     = 0;
        object->collisionFlags &= ~ACTOR_SOLID;
        object->timer           = flag;
        scMarsLighthouseEntranceSetIceConeMetatiles((ACTOR *)object);
    }
}

// Each tick of Pound on an ice cone: while the great fist falls, eight ticks,
// the cone grows shorter and a chip of blue ice flies off it, lower each time;
// once the fist has landed the cone is gone, its flag set and its metatiles
// cleared (scMarsLighthouseEntranceSetIceConeMetatiles), so Felix can walk over
// the spot.
static void scMarsLighthouseEntrancePoundIceCone(Sint32 stage, Sint32 tick)
{
    FIELD_EFFECT_STATE *effectState = RamHeapSlots->fieldEffectState;
    ACTOR              *actor       = fdActorGet(effectState->targetId);

    if (tick <= 7)
    {
        EFFECT_OPTIONS options;

        options.priority    = 0;
        options.type        = SPRITE_BLUE_CRYSTAL;
        options.startScaleX = options.startScaleY = toFIXED(1);
        options.targetScaleX = options.targetScaleY = toFIXED(1) / 2;
        options.rotation                            = (slRandom() & 15) << 12;
        scFieldEffectSpawn(actor->x.fixed,
                           actor->y.fixed - tick * 3 * toFIXED(1) + toFIXED(16),
                           actor->z.fixed,
                           ((slRandom() & 15) - 8) << 13,
                           0,
                           0,
                           EFFECT_USE_ROTATION | EFFECT_USE_TYPE
                               | EFFECT_USE_START_SCALE | EFFECT_USE_PRIORITY,
                           &options);
        actor->scaleY -= toFIXED(31) / 256;
    }
    if (stage == POUND_STAGE_LANDED)
    {
        actor->scaleY = toFIXED(1);
        fdScriptSetFlag(actor->flag);
        scMarsLighthouseEntranceSetIceConeMetatiles(
            fdActorGet(effectState->targetId));
        actor->x.fixed = actor->y.fixed = actor->z.fixed = 0;
    }
}

// Felix casts Pound on one of the ice cones that stand on the lighthouse's
// frozen floors (one up the main hall's stairs, one in the main hall, five in
// the corridor of Balm's rooms, six in the dragon face rooms' long hall): a
// great fist beats it down into the floor, chips of ice flying, until it is
// gone and the way is clear. Each tick comes here with Pound's stage and the
// tick's count, and scMarsLighthouseEntrancePoundIceCone does the work.
static void scMarsLighthouseEntranceStartPoundIceCone(Sint32 stage, Sint32 tick)
{
    scMarsLighthouseEntrancePoundIceCone(stage, tick);
}

extern Uint32 DebrisScript[];

// Throws six chips of ice from an actor as its ice cracks or breaks, as the
// star room's scMarsLighthouseStarRoomScatterIceChips does; each overlay keeps
// its own, this one creating them through its other import row.
static void   scMarsLighthouseEntranceScatterIceChips(Sint32 id)
{
    ACTOR *source = fdActorGet(id);
    Sint32 i;

    for (i = 0; i < 6; i++)
    {
        FIXED  x     = source->x.fixed + (slRandom() << 4) - (slRandom() << 4);
        ACTOR *actor = scFieldActorCreate(
            SPRITE_WIND_STONE,
            x,
            (slRandom() << 3) + source->y.fixed + toFIXED(4),
            source->z.fixed + (slRandom() << 4) - (slRandom() << 4));

        if (actor != NULL)
        {
            Sint32 heading;
            Sint32 speed;
            Sint32 scale;

            heading = slRandom();
            speed   = slRandom();
            scale   = (slRandom() >> 1) + toFIXED(1) / 4;
            fdActorStartScript(actor, DebrisScript);
            fdActorSetSpriteFlags(actor, 0);
            actor->velocityY    = heading * 4 + toFIXED(2);
            actor->velocityZ    = slMulFX(speed * 8, slCos(heading));
            actor->velocityX    = slMulFX(speed * 8, slSin(heading));
            actor->acceleration = 0;
            actor->gravity      = toFIXED(33) / 100;
            actor->scaleX       = scale;
            actor->scaleY       = scale;
            actor->bounce       = toFIXED(1) / 2;
            fdActorSetSpriteColorMode(actor, SPRITE_COLOR_GRB);
        }
    }
}

// Felix casts Grind on the shaft of ice poking up through the floor of the
// dead-end room up the main hall's stairs: it crumbles away in bursts of ice
// chips, and the scene cuts to the small room east of the main hall below,
// where the floor shakes and a crack runs through the ice wall, ready for
// Burst, before Felix is brought back.
static void scMarsLighthouseEntranceGrindIce(void)
{
    Sint32 x;
    Sint32 count;

    fdScriptPlaySound(SE_CRUMBLE);
    x = 32;
    for (count = 0; count < 7; count++)
    {
        fdMapGridCopyMetatilesLayered(x, 125, 3, 3, 39, 85);
        scMarsLighthouseEntranceScatterIceChips(ACTOR_ICE_SHAFT);
        slSynch(10);
        x += 3;
    }
    fdActorTableSnapshot();
    scFieldScriptSetExitRequest(
        MARS_LIGHTHOUSE_ICE_SHAFT_TO_MARS_LIGHTHOUSE_ENTRANCE_EAST_B);
}

// Felix examines the shaft of ice in the dead-end room up the main hall's
// stairs: "Felix checked the ice." and "A shaft of ice is poking up through the
// floor."
static void scMarsLighthouseEntranceCheckIce(void)
{
    // "Felix checked the ice."
    mnFieldMessageShow((Sint32)MsgMarsLighthouseEntranceCheckedIce,
                       FIELD_MESSAGE_ZOOM);
    // "A shaft of ice is poking up through the floor."
    mnFieldMessageShow((Sint32)MsgMarsLighthouseEntranceCheckedIce + 1,
                       FIELD_MESSAGE_ZOOM);
    FieldStateWork->fieldMenu = 1;
}

// Felix casts Teleport on the north circle, beside the Teleport Lapis chest:
// the screen turns grey, sparks swirl round him and he appears on the south
// circle in the room behind the burst ice wall. The first time, the game moves
// him and the camera there itself; after that it takes the exit between the two
// circles.
static void scMarsLighthouseEntranceTeleportFromNorthCircle(void)
{
    if (!fdScriptGetFlag(FLAG_TELEPORTED_ONCE))
    {
        scTeleportStartShimmer();
        fdScriptStart();
        scFieldScriptEndLastingPsynergy(0);
        fdTeleportPlaySparks();
        fdActorGet(MainRoutineStateWork.leaderActorId)->update = NULL;
        scFieldActorSetSpriteColor(
            fdActorGet(MainRoutineStateWork.leaderActorId),
            SPRITE_COLOR_NORMAL);
        fdActorSetPosFX(
            MainRoutineStateWork.leaderActorId, toFIXED(688), toFIXED(360));
        fdCameraMoveTo(688, CAMERA_KEEP, 360, 1);
        fdCameraWaitForArrival();
        fdTeleportPlayWhirl();
        scFieldScriptWait(40);
        scTeleportStopShimmer();
        fdPsynergyFadeFromCastColor();
        slSynch(10);
        fdScriptEnd();
        fdScriptSetFlag(FLAG_TELEPORTED_ONCE);
    }
    else
    {
        scTeleportStartShimmer();
        fdTeleportPlaySparks();
        MainRoutineStateWork.teleportState = TELEPORT_ARRIVING;
        scFieldScriptSetExitRequest(ENTRANCE_NORTH_CIRCLE);
        scFieldScriptWait(40);
        scTeleportStopShimmer();
    }
}

// Felix casts Teleport on the south circle, in the room behind the burst ice
// wall: in a swirl of sparks he appears on the north circle, on the ledge
// beside the Teleport Lapis chest.
static void scMarsLighthouseEntranceTeleportFromSouthCircle(void)
{
    scTeleportStartShimmer();
    fdTeleportPlaySparks();
    MainRoutineStateWork.teleportState = TELEPORT_ARRIVING;
    scFieldScriptSetExitRequest(ENTRANCE_SOUTH_CIRCLE);
    scFieldScriptWait(40);
    scTeleportStopShimmer();
}

// Felix casts Burst on the cracked ice wall in the small room east of the main
// hall (metatiles (51,
// 41) to (53, 41)): it blows apart in fiery blasts, chips of ice flying, and
//     the arched doorway
// behind it is clear. Written out as DEFINE_BURST_ICE_SHEET's work, for a wall
// ten metatiles wide.
static void scMarsLighthouseEntranceBurstIceSheet(Sint32 stage, Sint32 tick)
{
    if (stage == BURST_STAGE_DYING_DOWN)
    {
        fdScriptPlaySound(SE_FLASH);
        fdPaletteFadeApplyTarget(PALETTE_TINT_NONE, PALETTES_ALL);
        fdPaletteFadeInterpolate(60);
        fdMapGridCopyMetatilesLayered(47, 94, 10, 6, 47, 100);
        fdMapGridCopyMetatileAttributes(110, 40, 12, 4, 46, 40);
        fdActorSetPos(ACTOR_ICE_SHEET, 0, 0);
        fdScriptSetFlag(FLAG_ENTRANCE_SHEET_BURST);
    }
    if (tick > 96 && tick < 272 && tick % 30 == 0)
        scMarsLighthouseEntranceScatterIceChips(ACTOR_ICE_SHEET);
    if (tick == 276)
    {
        fdPaletteFadeApplyTarget(RGB(31, 31, 31), PALETTES_ALL);
        fdPaletteFadeInterpolate(20);
    }
}

// Felix casts Blaze at the urn torch at the west end of the main hall: a
// fireball sets off east along the hall toward the big sheet of ice.
static void scMarsLighthouseEntranceBlazeTorch(void)
{
    scMarsLighthouseEntranceShootFireballAtIceSheet();
}

// As the fireball from the main hall's west torch rolls east, the camera
// follows it along the hall to the sheet of ice it cracks and holds there.
static void scMarsLighthouseEntranceWatchFireballCrackIce(void)
{
    FieldStateWork->psynergy = 0;
    fdScriptClearFlag(FLAG_MENU_OPEN);
    fdScriptClearFlag(FLAG_FIELD_HANDLING_REQUESTS);
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    fdCameraSetSpeed(1);
    fdCameraMoveToFX(toFIXED(168), 0, toFIXED(664), 1);
    fdCameraWaitForArrival();
    slSynch(10);
    fdCameraSetSpeed(4);
    fdCameraMoveToFX(toFIXED(472), 0, toFIXED(664), 1);
    fdCameraWaitForArrival();
    scFieldScriptWait(90);
    fdScriptEnd();
}

// Draws the main hall's big sheet of ice cracked, on both floors.
static void scMarsLighthouseEntranceDrawCrackedSheet(void)
{
    fdMapGridCopyMetatileAttributes(14, 55, 14, 3, 14, 41);
    fdMapGridCopyMetatilesLayered(64, 64, 14, 3, 78, 41);
    fdMapGridCopyMetatilesLayered(64, 64, 14, 3, 14, 104);
    fdMapGridCopyMetatileAttributes(64, 64, 14, 3, 78, 41);
    fdMapGridCopyMetatileAttributes(64, 64, 14, 3, 14, 105);
}

// The fireball from the main hall's west torch reaches the big sheet of ice and
// cracks it, with a crack of ice.
static void scMarsLighthouseEntranceCrackIceSheet(void)
{
    ACTOR *actor = fdActorGet(ACTOR_SECOND_ICE_SHEET);

    if (!fdScriptGetFlag(FLAG_ENTRANCE_SECOND_SHEET_BURST))
    {
        fdScriptPlaySound(SE_ICE_CRACK);
        fdScriptSetFlag(FLAG_ENTRANCE_SECOND_SHEET_SHOWN);
        actor->x.fixed = toFIXED(actor->homeX);
        actor->z.fixed = toFIXED(actor->homeZ);
        fdScriptSetFlag(FLAG_ENTRANCE_SECOND_SHEET_CRACKED);
        scMarsLighthouseEntranceDrawCrackedSheet();
    }
}

// Defines what Burst does to a sheet of ice, each tick of the cast: as the
// great blast dies down the sheet is gone and the colours come back; eight
// columns from x are drawn broken at row z, rows high, from the metatiles at
// row brokenZ, and take the ground of the metatiles at column groundSourceX,
// groundRows high from row groundZ; the sheet's actor goes and its flag is set.
// Chips of ice scatter from it every half second, and the screen fades to white
// at the end.
#define DEFINE_BURST_ICE_SHEET(name,                                           \
                               x,                                              \
                               brokenZ,                                        \
                               rows,                                           \
                               z,                                              \
                               groundSourceX,                                  \
                               groundZ,                                        \
                               groundRows,                                     \
                               sheet,                                          \
                               flag)                                           \
    static void name(Sint32 stage, Sint32 tick)                                \
    {                                                                          \
        if (stage == BURST_STAGE_DYING_DOWN)                                   \
        {                                                                      \
            fdScriptPlaySound(SE_FLASH);                                       \
            fdPaletteFadeApplyTarget(PALETTE_TINT_NONE, PALETTES_ALL);         \
            fdPaletteFadeInterpolate(60);                                      \
            fdMapGridCopyMetatilesLayered(x, brokenZ, 8, rows, x, z);          \
            fdMapGridCopyMetatileAttributes(                                   \
                groundSourceX, groundZ, 8, groundRows, x, groundZ);            \
            fdActorSetPos(sheet, 0, 0);                                        \
            fdScriptSetFlag(flag);                                             \
        }                                                                      \
        if (tick > 96 && tick < 272 && tick % 30 == 0)                         \
            scMarsLighthouseEntranceScatterIceChips(sheet);                    \
        if (tick == 276)                                                       \
        {                                                                      \
            fdPaletteFadeApplyTarget(RGB(31, 31, 31), PALETTES_ALL);           \
            fdPaletteFadeInterpolate(20);                                      \
        }                                                                      \
    }

// Felix casts Burst on the big sheet of ice in the east of the main hall
// (metatiles (29, 43) and (30, 43)), once the west torch's fireball has cracked
// it: it blows apart in fiery blasts and the way past it is clear.
DEFINE_BURST_ICE_SHEET(MarsLighthouseEntranceBurstSecondIceSheet,
                       28,
                       92,
                       8,
                       100,
                       92,
                       38,
                       8,
                       ACTOR_SECOND_ICE_SHEET,
                       FLAG_ENTRANCE_SECOND_SHEET_BURST)

// Each time Felix pushes or Moves the white dragon statue along the flame
// chamber, west of the room behind the burst ice wall, the game checks where it
// stands. Once it is under the last dragon head at the chamber's east end
// (metatile (20, 7)), it settles a pixel south into the head's flames, blocks
// them, and stays there from then on.
static void scMarsLighthouseEntrancePushStatueIntoFlames(Sint32 unused,
                                                         Sint32 id)
{
    if (id == ACTOR_PUSHED_STATUE)
    {
        ACTOR *actor = fdActorGet(ACTOR_PUSHED_STATUE);

        if (FIELD_METATILE(actor->x.fixed) == ENTRANCE_STATUE_BLOCKING_COLUMN)
        {
            scFieldScriptWait(5);
            actor->z.fixed               += toFIXED(1);
            // It can no longer be pushed.
            *(Uint8 *)&actor->sceneCount  = 1;
            fdScriptSetFlag(FLAG_ENTRANCE_STATUE_BLOCKS_FLAMES);
        }
    }
}

// Felix examines the Teleport Lapis chest, on the ledge above the north circle;
// besides the chest opening as usual, Retreat stops working, and casting it
// answers "Retreat... It doesn't work here." Retreat works again once the party
// enters another scene: every ordinary arrival clears the flag (gmArrive), but
// walking on within this scene does not.
static void scMarsLighthouseEntranceBlockRetreatAtChest(void)
{
    slGameFlagSet(FLAG_RETREAT_BLOCKED);
}

// Felix casts Teleport on the circle in the room of the Orihalcon chest: in a
// swirl of sparks he appears on the hidden circle among the stone posts.
static void scMarsLighthouseEntranceTeleportFromBalm(void)
{
    scTeleportStartShimmer();
    fdTeleportPlaySparks();
    MainRoutineStateWork.teleportState = TELEPORT_ARRIVING;
    scFieldScriptSetExitRequest(
        MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_HIDDEN_CIRCLE_NORTH_B);
    scFieldScriptWait(40);
    scTeleportStopShimmer();
}

// Felix Moves the west one of the two white dragon statues beside the doorway
// onto Balm's black ice: pushed west, it slides along the ice to the wall (x
// 152), where it will stop Felix's own slides; pushed east from there, it
// slides back to its place by the doorway (x 200).
static void scMarsLighthouseEntranceSlideStatueOnIce(Sint32 unused, Sint32 id)
{
    ACTOR *actor = fdActorGet(id);

    if (FIELD_METATILE(actor->x.fixed) == ICE_STATUE_PUSHED_WEST_COLUMN)
    {
        actor->speedLimit   = toFIXED(1) / 4;
        actor->acceleration = toFIXED(1) / 8;
        scFieldActorSetMoveTargetFX(
            actor, toFIXED(152), actor->y.fixed, toFIXED(792));
    }
    if (FIELD_METATILE(actor->x.fixed) == ICE_STATUE_PUSHED_EAST_COLUMN)
    {
        actor->speedLimit   = toFIXED(1) / 4;
        actor->acceleration = toFIXED(1) / 8;
        scFieldActorSetMoveTargetFX(
            actor, toFIXED(200), actor->y.fixed, toFIXED(792));
    }
}

// Felix casts Blaze at the urn torch at the west end of the room beyond the
// first black ice: the camera moves to the torch as it sends a fireball east
// toward the sheet of ice over the lower passage.
static void scMarsLighthouseEntranceBlazeHiddenCircleWestTorch(void)
{
    fdCameraSetSpeed(1);
    fdCameraMoveTo(88, CAMERA_KEEP, 696, 1);
    scMarsLighthouseEntranceShootFireballAtHiddenCircleIceSheet();
}

// The camera holds for two seconds on the sheet of ice the west torch's
// fireball cracks.
static void scMarsLighthouseEntranceWatchFireballCrackHiddenCircleIce(void)
{
    FieldStateWork->psynergy = 0;
    fdScriptClearFlag(FLAG_MENU_OPEN);
    fdScriptClearFlag(FLAG_FIELD_HANDLING_REQUESTS);
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    fdCameraWaitForArrival();
    scFieldScriptWait(120);
    fdScriptEnd();
}

// The west torch's fireball reaches the sheet of ice before the hidden circle's
// rooms, which cracks with a crack of ice, unless Burst has broken it already.
static void scMarsLighthouseEntranceCrackHiddenCircleIceSheet(void)
{
    ACTOR *actor = fdActorGet(ACTOR_HIDDEN_CIRCLE_ICE_SHEET);

    if (!fdScriptGetFlag(FLAG_HIDDEN_CIRCLE_SHEET_BURST))
    {
        fdScriptPlaySound(SE_ICE_CRACK);
        fdScriptSetFlag(FLAG_HIDDEN_CIRCLE_SHEET_SHOWN);
        actor->x.fixed = toFIXED(actor->homeX);
        actor->z.fixed = toFIXED(actor->homeZ);
        fdScriptSetFlag(FLAG_HIDDEN_CIRCLE_SHEET_CRACKED);
    }
}

// Felix casts Blaze at the urn torch under the great carved dragon face in the
// right-hand room of ice cones: the torch sends a fireball rolling south
// through the ice.
static void scMarsLighthouseEntranceBlazeHiddenCircleEastTorch(void)
{
    scMarsLighthouseEntranceShootFireballThroughIce();
}

// The camera follows the east torch's fireball south as it melts the ice in its
// path, and holds on the cleared way.
static void scMarsLighthouseEntranceWatchFireballMeltIce(void)
{
    FieldStateWork->psynergy = 0;
    fdScriptClearFlag(FLAG_MENU_OPEN);
    fdScriptClearFlag(FLAG_FIELD_HANDLING_REQUESTS);
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    fdCameraSetSpeed(1);
    fdCameraMoveToFX(toFIXED(872), -1, toFIXED(168), 1);
    fdCameraWaitForArrival();
    scFieldScriptWait(40);
    fdCameraMoveTo(872, CAMERA_KEEP, 264, 1);
    fdCameraWaitForArrival();
    scFieldScriptWait(120);
    fdScriptEnd();
}

// Felix casts Teleport on the hidden circle among the stone posts: in a swirl
// of sparks he appears on the circle in the room of the Orihalcon chest.
static void scMarsLighthouseEntranceTeleportFromHiddenCircle(void)
{
    scTeleportStartShimmer();
    fdTeleportPlaySparks();
    MainRoutineStateWork.teleportState = TELEPORT_ARRIVING;
    scFieldScriptSetExitRequest(
        MARS_LIGHTHOUSE_HIDDEN_CIRCLE_MARS_LIGHTHOUSE_BALM_NORTH_B);
    scFieldScriptWait(40);
    scTeleportStopShimmer();
}

// While Felix's Reveal lasts, the teleport circle hidden in the floor among the
// room's six stone posts shows (metatiles (53, 48) to (56, 50)).
static void scMarsLighthouseEntranceRevealTeleportCircle(void)
{
    fdMapGridCopyMetatiles(53, 30, 4, 3, 53, 48);
    fdMapGridCopyMetatilesLayered(117, 30, 4, 3, 117, 48);
}

// As Reveal fades, the hidden teleport circle among the stone posts is covered
// again.
static void scMarsLighthouseEntranceHideTeleportCircle(void)
{
    fdMapGridCopyMetatiles(53, 40, 4, 3, 53, 48);
    fdMapGridCopyMetatilesLayered(117, 45, 4, 3, 117, 48);
}

// Felix casts Burst on the sheet of ice the west torch's fireball cracked
// (metatiles (14, 42) and (15, 42)): it blows apart in fiery blasts and the
// lower passage is open.
DEFINE_BURST_ICE_SHEET(MarsLighthouseEntranceBurstHiddenCircleIceSheet,
                       12,
                       95,
                       6,
                       101,
                       76,
                       40,
                       5,
                       ACTOR_HIDDEN_CIRCLE_ICE_SHEET,
                       FLAG_HIDDEN_CIRCLE_SHEET_BURST)

// The east torch's fireball melts the ice in its path and opens the way south
// to the doorway.
static void scMarsLighthouseEntranceMeltIceInPath(void)
{
    fdMapGridCopyMetatileAttributes(35, 11, 3, 6, 53, 11);
    fdMapGridCopyMetatilesLayered(35, 75, 3, 6, 117, 11);
    fdMapGridCopyMetatilesLayered(35, 75, 3, 6, 53, 75);
    fdScriptSetFlag(FLAG_HIDDEN_CIRCLE_ICE_MELTED);
}

// The fireball in the dragon face rooms' long hall has passed: the metatiles of
// its row are cleared.
static void scMarsLighthouseEntranceClearFireballRow(void)
{
    fdMapGridCopyMetatileAttributes(25, 9, 11, 3, 26, 9);
}

// Felix casts Teleport on the north circle of the dragon face's rooms
// (metatiles (12, 25) to (15, 27)): in a swirl of sparks he appears on the
// south circle in the room below, by the dragon head on its west wall.
static void scMarsLighthouseEntranceTeleportFromDragonFaceNorth(void)
{
    scTeleportStartShimmer();
    fdTeleportPlaySparks();
    MainRoutineStateWork.teleportState = TELEPORT_ARRIVING;
    scFieldScriptSetExitRequest(DRAGON_FACE_NORTH_CIRCLE);
    scFieldScriptWait(40);
    scTeleportStopShimmer();
}

// Felix casts Teleport on the south circle of the dragon face's rooms
// (metatiles (11, 44) to (14, 46)), by the dragon head on its west wall: in a
// swirl of sparks he appears on the north circle.
static void scMarsLighthouseEntranceTeleportFromDragonFaceSouth(void)
{
    scTeleportStartShimmer();
    fdTeleportPlaySparks();
    MainRoutineStateWork.teleportState = TELEPORT_ARRIVING;
    scFieldScriptSetExitRequest(DRAGON_FACE_SOUTH_CIRCLE);
    scFieldScriptWait(40);
    scTeleportStopShimmer();
}

// Felix Moves the white dragon statue on the ledge at the west of the south
// circle's room: pushed one metatile east (metatile (5, 43)), it stands under
// the small dragon head on the wall and blocks the flames it breathes at the
// urn torch, and stays there from then on.
static void
scMarsLighthouseEntrancePushStatueIntoDragonFaceFlames(Sint32 unused, Sint32 id)
{
    if (id == ACTOR_PUSHED_STATUE)
    {
        ACTOR *actor = fdActorGet(ACTOR_PUSHED_STATUE);

        if (FIELD_METATILE(actor->x.fixed)
            == DRAGON_FACE_STATUE_BLOCKING_COLUMN)
        {
            scFieldScriptWait(5);
            actor->z.fixed += toFIXED(1);
            fdScriptSetFlag(FLAG_DRAGON_FACE_STATUE_BLOCKS_FLAMES);
        }
    }
}

// Each tick of a fall through the floor: the mask sprite is drawn over Felix's
// metatile, so that he sinks out of sight through the hole.
static void scMarsLighthouseEntranceDrawHoleMask(void)
{
    MAP_STATE *map     = RamHeapSlots->mapGrid;
    Sint32     x       = fdMapStateView(map)[0] & FIELD_PIXEL_MASK;
    Sint32     cameraZ = fdMapStateView(map)[1] & FIELD_PIXEL_MASK;
    Sint32     originY = map->origin[1];
    Sint32     tile =
        VramCacheEntries[MarsLighthouseEntranceHoleMaskVram].offset >> 5;
    ACTOR  *leader = fdActorGet(MainRoutineStateWork.leaderActorId);
    Sint32  y, z, depth, screenX, screenY;
    Uint32 *word;

    x = FIELD_METATILE_ORIGIN(FIELD_METATILE(leader->x.fixed)) - x;
    y = fdMapGetTerrainHeight(0, leader->x.fixed, leader->z.fixed) - originY;
    z = FIELD_METATILE_ORIGIN(FIELD_METATILE(leader->z.fixed)) - cameraZ
      - originY;
    screenY = z - y;
    screenX = FIXEDtoINT(x);
    screenY = FIXEDtoINT(screenY) + 16;
    depth   = FIXEDtoINT(y + z) + SCENE_SPRITE_DEPTH;
    if ((Uint32)(screenX + 15) > 334 || screenY < -15 || screenY > 239)
        return;
    screenX &= OBJ_X_MASK;
    screenY &= OBJ_Y_MASK;
    word     = MarsLighthouseEntranceHoleMaskSprite;
    *word++  = 0;
    *word++ =
        screenY | OBJ_X(screenX) | OBJ_SIZE_16X32 | OBJ_MODE(OBJ_MODE_WINDOW);
    *word = tile | OBJ_PRIORITY(1);
    slOAMAddSpriteAtDepthClamped(MarsLighthouseEntranceHoleMaskSprite, depth);
}

// Hides Felix's sprite below the floor as he drops through it: a sprite of
// colour 1 in a VRAM block of its own, drawn each tick in the OBJ window over
// his metatile (scMarsLighthouseEntranceDrawHoleMask).
static void scMarsLighthouseEntranceStartHoleMask(void)
{
    Uint32 *buf  = slHeapAllocate(HOLE_MASK_BYTES);
    Uint32 *word = buf;
    Sint32  count;

    for (count = 0; count < HOLE_MASK_BYTES / 4; count++)
    {
        *word++ = PIXELS_4BPP(1);
    }
    MarsLighthouseEntranceHoleMaskVram = slVRAMCacheFindFreeEntry();
    mnVRAMLoad(MarsLighthouseEntranceHoleMaskVram, HOLE_MASK_BYTES, buf);
    slHeapRelease(buf);
    slSetTickEvent(scMarsLighthouseEntranceDrawHoleMask, EVENT_PASS_TICK);
}

// Shows every layer and the sprites outside the windows, and every layer inside
// the sprite window.
#define SET_SPRITE_WINDOW_LAYERS()                                             \
    do                                                                         \
    {                                                                          \
        Uint16 winout = WINOUT_WIN01_BG0 | WINOUT_WIN01_BG1 | WINOUT_WIN01_BG2 \
                      | WINOUT_WIN01_BG3 | WINOUT_WIN01_OBJ                    \
                      | WINOUT_WINOBJ_BG0 | WINOUT_WINOBJ_BG1                  \
                      | WINOUT_WINOBJ_BG2 | WINOUT_WINOBJ_BG3;                 \
        REG_WINOUT = winout;                                                   \
    } while (0)

// Felix walks onto one of the purple holes on the upper floor of the dragon
// face's rooms (metatiles (15, 43) to (16, 46) east of the south circle, and
// (54, 8) to (55, 11) in the long hall): startled, he raises his arms and sinks
// out of sight, the screen closes in on him, and he drops into a room of the
// dragons' hall below, landing in a puff of dust. The metatile's behaviour is
// the exit he takes.
static void scMarsLighthouseEntranceFallIntoHole(Sint32 exitId)
{
    ACTOR        *actor;
    MAP_STATE    *map;
    MAP_METATILE *metatiles;
    MAP_METATILE *buf;
    Sint32        x, z;
    Sint32        i;

    actor = fdActorGet(MainRoutineStateWork.leaderActorId);
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    fdActorSetSpriteFlags(fdActorGet(MainRoutineStateWork.leaderActorId), 0);
    actor->update = NULL;
    {
        Sint32 emote = EMOTE_IN_FRONT | EMOTE_EXCLAMATION;

        scFieldActorShowEmote(MainRoutineStateWork.leaderActorId, emote, 0);
    }
    fdActorSelectAnimation(actor, ANIM_LEADER_WALK_BACKWARDS);
    fdActorSetAnimationSpeed(actor, ANIM_STEP_NORMAL * 3);
    slSynch(30);
    actor->facing      = FACING_SOUTH;
    actor->motionFlags = 0;
    buf                = (MAP_METATILE *)MapGridMetatileBuffer;
    x                  = FIELD_METATILE(actor->x.fixed);
    z                  = FIELD_METATILE(actor->z.fixed);
    map                = RamHeapSlots->mapGrid;
    if (map != NULL)
        metatiles = map->layers[actor->layer & 3].metatiles;
    else
        metatiles = buf;
    // Unless the metatile south of him is a hole too, his sinking sprite would
    // hang over the floor in front of the hole: the mask hides it.
    metatiles += x + (z << 7) + MAPGRID_SIZE;
    if (!(metatiles->attributeB & MAP_METATILE_FLOOR_HOLE))
    {
        SET_SPRITE_WINDOW_LAYERS();
        REG_DISPCNT |= DISPCNT_OBJWIN_ON;
        scMarsLighthouseEntranceStartHoleMask();
    }
    fdActorSetAnimation(MainRoutineStateWork.leaderActorId,
                        ANIM_LEADER_ARMS_RAISED);
    scFieldScriptWait(16);
    for (i = 0; i < SINK_TICKS; i++)
    {
        if (i == 5)
            fdScriptPlaySound(SE_DUST_PUFF);
        actor->scaleX  -= toFIXED(1) / 64;
        actor->scaleY  -= toFIXED(3) / 256;
        actor->y.fixed -= toFIXED(6) / 10;
        slSynch(1);
    }
    fdActorGet(MainRoutineStateWork.leaderActorId)->spriteStorageKind = 0;
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_LEADER);
    fdScriptFinishScreenTransition();
    fdScriptWaitTransitionTicks();
    scFieldScriptSetExitRequest(exitId);
}

static Sint32 MarsLighthouseEntranceDragonFaceCrawlsWest[];
static CUE    MarsLighthouseEntranceEmptyCues[];
static CUE    MarsLighthouseOutsideCues[];
static CUE    MarsLighthouseIceShaftCues[];
static CUE    MarsLighthouseEntranceCues[];
static CUE    MarsLighthouseBalmCues[];
static CUE    MarsLighthouseHiddenCircleCues[];
static CUE    MarsLighthouseDragonFaceCues[];
static CUE    MarsLighthouseCrackedIceCues[];

// Felix steps onto metatile (52, 8) in the dragon face rooms' long hall, at the
// head of the slide down the ice: with a click the dragon face wakes, and the
// game can no longer be saved. Great fireballs roll east along the ice towards
// him, shattering the ice blocks in their way and bursting into flames at the
// hall's east end, and the face crawls along the hall's north wall, coming east
// almost to Felix, then turning and crawling back west out of sight, still
// spitting fire. Felix has to cross the ice ahead of it. While he stays at the
// head of the slide nothing else happens to him.
static void   scMarsLighthouseEntranceWakeDragonFace(void)
{
    fdScriptPlaySound(SE_BUTTON_PRESS);
    fdScriptSetFlag(FLAG_NO_PLACE_TO_SAVE);
    fdActorSetScript(ACTOR_DRAGON_FACE,
                     MarsLighthouseEntranceDragonFaceCrawlsWest);
    scFlameThrowerSet(0, FLAME_FORWARD | 3);
    fdScriptSetFlag(FLAG_DRAGON_FACE_AWAKE);
}

// Stepping onto the black ice in the dragon face rooms' long hall, Felix slides
// on across it; if a fireball has hit him he rides along with it.
static void scMarsLighthouseEntranceSlideFromEdge(void)
{
    scLeaderSlideOnIceFromEdge();
    scMarsLighthouseEntranceRideFireballIfHit();
}

// Felix drops through a cracked tile of the cracked ice room: startled, he
// raises his arms and sinks out of sight, and lands in the room below. The
// metatile he fell through is kept, so the landing room can place him under it;
// `metatile` is the one south of it, which tells whether his sinking sprite
// needs the hole's mask.
static void
scMarsLighthouseEntranceFallThroughCrack(const MAP_METATILE *metatile)
{
    ACTOR *leader = fdActorGet(MainRoutineStateWork.leaderActorId);
    FIXED  z      = leader->z.fixed;
    Sint32 i      = FIELD_METATILE(leader->x.fixed);

    slGameFlagSetByte(FLAG_BYTE_FALL_COLUMN, i);
    slGameFlagSetByte(FLAG_BYTE_FALL_ROW, FIELD_METATILE(z));
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    fdActorSetSpriteFlags(fdActorGet(MainRoutineStateWork.leaderActorId), 0);
    leader->update = NULL;
    scFieldActorShowEmote(MainRoutineStateWork.leaderActorId,
                          EMOTE_IN_FRONT | EMOTE_EXCLAMATION,
                          0);
    fdActorSelectAnimation(leader, ANIM_LEADER_WALK_BACKWARDS);
    fdActorSetAnimationSpeed(leader, ANIM_STEP_NORMAL * 3);
    slSynch(30);
    leader->facing      = FACING_SOUTH;
    leader->motionFlags = 0;
    if ((metatile->attributeB & MAP_METATILE_FLOOR_HOLE) == 0)
    {
        {
            Uint16 winout =
                WINOUT_WIN01_BG0 | WINOUT_WIN01_BG1 | WINOUT_WIN01_BG2
                | WINOUT_WIN01_BG3 | WINOUT_WIN01_OBJ | WINOUT_WINOBJ_BG0
                | WINOUT_WINOBJ_BG1 | WINOUT_WINOBJ_BG2 | WINOUT_WINOBJ_BG3;

            REG_WINOUT = winout;
        }
        REG_DISPCNT |= DISPCNT_OBJWIN_ON;
        scMarsLighthouseEntranceStartHoleMask();
    }
    fdActorSetAnimation(MainRoutineStateWork.leaderActorId,
                        ANIM_LEADER_ARMS_RAISED);
    scFieldScriptWait(16);
    for (i = 0; i < SINK_TICKS; i++)
    {
        if (i == 5)
            fdScriptPlaySound(SE_DUST_PUFF);
        leader->scaleX  -= toFIXED(1) / 64;
        leader->scaleY  -= toFIXED(3) / 256;
        leader->y.fixed -= toFIXED(6) / 10;
        slSynch(1);
    }
    fdActorGet(MainRoutineStateWork.leaderActorId)->spriteStorageKind = 0;
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_LEADER);
    fdScriptFinishScreenTransition();
    fdScriptWaitTransitionTicks();
    scFieldScriptSetExitRequest(
        MARS_LIGHTHOUSE_CRACKED_ICE_TO_MARS_LIGHTHOUSE_STAR_ROOM_NORTHWEST_B);
}

// Felix walks onto one of the pillar tops of the cracked ice room's jumping
// puzzle (metatiles (13, 28), (7, 30), (11, 34), (8, 36) and (14, 37)): he hops
// on across the gap the way he is walking where there is somewhere to land, and
// otherwise slides on as on ice.
static void scMarsLighthouseEntranceJumpOrSlide(void)
{
    fdTryJumpForward();
    fdLeaderSlideOnIceAhead();
}

// Felix steps on one of the pale cracked tiles among the pillar tops of the
// cracked ice room (on its upper floor, metatiles (8, 29) to (14, 38)): those
// that give way drop him through to the room below, as
// scMarsLighthouseEntranceFallThroughCrack shows; the others hold.
static void scMarsLighthouseEntranceCheckCrackedFloor(void)
{
    MAP_STATE          *map   = RamHeapSlots->mapGrid;
    MAIN_ROUTINE_STATE *party = &MainRoutineStateWork;
    ACTOR              *actor;
    Sint32              x;
    Sint32              z;
    MAP_METATILE       *metatile;

    actor    = fdActorGet(party->leaderActorId);
    x        = FIELD_METATILE(actor->x.fixed);
    z        = FIELD_METATILE(actor->z.fixed);
    metatile = (MAP_METATILE *)MapGridMetatileBuffer;
    if (map != NULL)
        metatile = map->layers[actor->layer & 3].metatiles;
    metatile += x + (z << 7);
    if (metatile->attributeB & MAP_METATILE_FLOOR_HOLE)
        scMarsLighthouseEntranceFallThroughCrack(metatile + MAPGRID_SIZE);
}

const CUE *scGetCues(void)
{
    if (MainRoutineStateWork.next == SCENE_MARS_LIGHTHOUSE_OUTSIDE)
        return MarsLighthouseOutsideCues;
    if (MainRoutineStateWork.next == SCENE_MARS_LIGHTHOUSE_ICE_SHAFT)
        return MarsLighthouseIceShaftCues;
    if (MainRoutineStateWork.next == SCENE_MARS_LIGHTHOUSE_ENTRANCE)
        return MarsLighthouseEntranceCues;
    if (MainRoutineStateWork.next == SCENE_MARS_LIGHTHOUSE_BALM)
        return MarsLighthouseBalmCues;
    if (MainRoutineStateWork.next == SCENE_MARS_LIGHTHOUSE_HIDDEN_CIRCLE)
        return MarsLighthouseHiddenCircleCues;
    if (MainRoutineStateWork.next == SCENE_MARS_LIGHTHOUSE_DRAGON_FACE)
        return MarsLighthouseDragonFaceCues;
    if (MainRoutineStateWork.next == SCENE_MARS_LIGHTHOUSE_CRACKED_ICE)
        return MarsLighthouseCrackedIceCues;
    return MarsLighthouseEntranceEmptyCues;
}

#include "shared/actor_freeze.c"

#undef SET_SPRITE_WINDOW_LAYERS

static Sint16 MarsLighthouseEntranceDragonFireOn;

// The dragon face at the west end of the long hall breathes fire for a second
// and stops for four, in turn.
static void   scMarsLighthouseEntrancePulseDragonFire(void)
{
    if (MarsLighthouseEntranceDragonFireTimer < 60)
    {
        if (MarsLighthouseEntranceDragonFireOn == 0)
        {
            scFlameThrowerSet(0, FLAME_FORWARD | 3);
            MarsLighthouseEntranceDragonFireOn = 1;
        }
    }
    else
    {
        if (MarsLighthouseEntranceDragonFireOn == 1)
        {
            scFlameThrowerSet(0, FLAME_THROWER_DRY | 3);
            MarsLighthouseEntranceDragonFireOn = 0;
        }
    }
    if (++MarsLighthouseEntranceDragonFireTimer > 300)
        MarsLighthouseEntranceDragonFireTimer = 0;
}

// Each tick the waking dragon face flickers: tinted red for two ticks in eight.
static void scMarsLighthouseEntranceFlickerDragonFace(ACTOR *actor)
{
    switch (TickCount & 7)
    {
        case 0: fdActorSetSpriteColorMode(actor, SPRITE_COLOR_NORMAL); break;
        case 6: fdActorSetSpriteColorMode(actor, SPRITE_COLOR_RED_TINT); break;
    }
}

// An ice cone the dragon face's fireball reaches spins and flies off east,
// shrinking.
static void scMarsLighthouseEntranceFlingIceCone(ACTOR *actor)
{
    SPR *sprite       = actor->sprite;

    sprite->rotation += TRIG_TURN / 32;
    if (++actor->timer == 8)
        actor->velocityY = toFIXED(4);
    if (actor->timer > 9)
    {
        actor->x.fixed += toFIXED(4);
        actor->scaleX  -= toFIXED(1) / 32;
        actor->scaleY  -= toFIXED(1) / 32;
    }
    if (actor->timer == 32)
    {
        actor->x.fixed = 0;
        actor->z.fixed = 0;
        actor->update  = NULL;
    }
}

// An ice cone waits until the dragon face's fireball comes within 32 pixels
// across, then is flung away.
static void scMarsLighthouseEntranceWaitForDragonFace(ACTOR *actor)
{
    if (ABS(actor->x.fixed - actor->watchedActor->actor.x.fixed) > toFIXED(32))
        return;
    actor->timer  = 0;
    actor->update = (OBJECT_UPDATE)scMarsLighthouseEntranceFlingIceCone;
}

// Each tick in the dragon face's rooms: once the dragon face's fireball has hit
// Felix on the ice, he sits blinking on it, red, as it carries him east across
// the ice to the hole at its end, where "!" shows over him and he falls through
// to the room below; his own slide on the ice is held stopped meanwhile, so
// that only the fireball moves him.
static void scMarsLighthouseEntranceStopSlideWhileRiding(void)
{
    if (scFlameThrowersHasHitLeader())
        scLeaderSetSlideStopped(1);
}

static void   scFlameThrowersStart(Uint16 *targets,
                                   Uint16 *stops,
                                   Sint32  onStopped,
                                   Sint32  hitCue);
static void   scFlameThrowerSetPuffsOffScreen(Sint32 index, Sint16 value);
static void   scPaletteSetColorsFade(Uint16 *slots,
                                     Uint16 *colours,
                                     Uint16 *cycleColors,
                                     Uint16 *cycleSlots);
static void   scMarsLighthouseEntranceShootDragonFaceUpperFireball(void);
static Sint32 MarsLighthouseEntranceDragonFaceAtWestEnd[];
static Uint16 MarsLighthouseIceShaftIceCones[];
static Uint16 MarsLighthouseEntranceFlameThrowers[];
static Uint16 MarsLighthouseEntranceFlameStops[];
static Uint16 MarsLighthouseEntranceIceCones[];
static Uint16 MarsLighthouseBalmFlameThrowers[];
static Uint16 MarsLighthouseBalmFlameStops[];
static Uint16 MarsLighthouseBalmIceCones[];
static Uint16 MarsLighthouseDragonFaceUpperFlameThrowers[];
static Uint16 MarsLighthouseDragonFaceUpperFlameStops[];
static Uint16 MarsLighthouseDragonFaceLowerFlameThrowers[];
static Uint16 MarsLighthouseDragonFaceLowerFlameStops[];
static Uint16 MarsLighthouseDragonFaceIceCones[];
extern Uint16 TeleportCirclePaletteSlots[];
extern Uint16 TeleportCircleColors[];
extern Uint16 TeleportCircleShimmerColors[];
extern Uint16 TeleportCircleShimmerSlots[];

Sint32        scInit(void)
{
    Sint32 scene    = MainRoutineStateWork.next;
    Sint32 entrance = MainRoutineStateWork.entrance;
    ACTOR *actor;
    Sint32 i;

    WhirlwindRiding = 0;
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
    fdScriptSetFlag(FLAG_IN_MARS_LIGHTHOUSE);
    scFlameThrowersCreate();
    if (scene == SCENE_MARS_LIGHTHOUSE_OUTSIDE)
    {
        fdWeatherStartRain(1);
    }
    else if (scene == SCENE_MARS_LIGHTHOUSE_ICE_SHAFT)
    {
        fdEffectStartBlankOverlay(0);
#if !FUGUE_NEW_POSITION
        scFieldActorSetSpritePriority(ACTOR_FUGUE, 3);
#endif
        scActorFreeze(ACTOR_ICE_SHAFT);
        if (fdScriptGetFlag(FLAG_MARS_LIGHTHOUSE_THAWED))
        {
            fdMapGridCopyMetatilesLayered(35, 41, 24, 10, 3, 53);
            fdMapGridCopyMetatilesLayered(35, 105, 24, 10, 3, 117);
        }
        scMarsLighthouseEntrancePlaceIceCones(MarsLighthouseIceShaftIceCones);
        if (fdScriptGetFlag(FLAG_ICE_SHAFT_GROUND))
            fdMapGridCopyMetatilesLayered(50, 125, 3, 3, 39, 85);
    }
    else if (scene == SCENE_MARS_LIGHTHOUSE_ENTRANCE)
    {
        fdEffectStartBlankOverlay(0);
        scFlameThrowersStart(MarsLighthouseEntranceFlameThrowers,
                             MarsLighthouseEntranceFlameStops,
                             0,
                             STEP_CUE_FLAME_HIT);
        scMarsLighthouseEntrancePlaceIceCones(MarsLighthouseEntranceIceCones);
        if (fdScriptGetFlag(FLAG_ENTRANCE_SHEET_BURST))
        {
            fdMapGridCopyMetatilesLayered(47, 94, 10, 6, 47, 100);
            fdMapGridCopyMetatileAttributes(110, 40, 12, 4, 46, 40);
            fdActorSetPos(ACTOR_ICE_SHEET, 0, 0);
        }
        else if (fdScriptGetFlag(FLAG_ICE_SHAFT_GROUND))
        {
            fdScriptSetFlag(FLAG_ENTRANCE_SHEET_CRACKED);
            fdActorGet(ACTOR_ICE_SHEET)->priorityFlags |=
                ACTOR_PRIORITY_UNDERFOOT;
        }
        else
        {
            fdActorSetPos(ACTOR_ICE_SHEET, 0, 0);
        }
        fdActorGet(ACTOR_SECOND_ICE_SHEET)->priorityFlags |=
            ACTOR_PRIORITY_UNDERFOOT;
        scFieldActorSetSpritePriority(ACTOR_SECOND_ICE_SHEET, 2);
        if (fdScriptGetFlag(FLAG_ENTRANCE_SECOND_SHEET_BURST))
        {
            fdMapGridCopyMetatilesLayered(28, 92, 8, 8, 28, 100);
            fdMapGridCopyMetatileAttributes(92, 38, 8, 8, 28, 38);
            scMarsLighthouseEntranceDrawCrackedSheet();
            fdActorSetPos(ACTOR_SECOND_ICE_SHEET, 0, 0);
        }
        else if (fdScriptGetFlag(FLAG_ENTRANCE_SECOND_SHEET_CRACKED))
        {
            scMarsLighthouseEntranceDrawCrackedSheet();
            fdScriptSetFlag(FLAG_ENTRANCE_SECOND_SHEET_SHOWN);
        }
        else
        {
            fdActorSetPos(ACTOR_SECOND_ICE_SHEET, 0, 0);
        }
        if (fdScriptGetFlag(FLAG_ENTRANCE_STATUE_BLOCKS_FLAMES))
        {
            fdActorSetPos(ACTOR_PUSHED_STATUE, 328, 120);
            // It can no longer be pushed.
            fdActorGet(ACTOR_PUSHED_STATUE)->sceneCount = 1;
        }
        if (fdScriptGetFlag(FLAG_MARS_LIGHTHOUSE_THAWED))
            fdActorSetPos(ACTOR_UNLIT_TORCH, 0, 0);
        else
            fdActorSetPos(ACTOR_LIT_TORCH, 0, 0);
        if (entrance == MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_ICE_SHAFT_EAST)
        {
            fdScriptStart();
            scFieldScriptEndLastingPsynergy(0);
            fdCameraMoveTo(CAMERA_KEEP, CAMERA_KEEP, CAMERA_KEEP, 0);
            fdMapGridSetShake(0, 2, 1);
            fdActorSetPos(MainRoutineStateWork.leaderActorId, 0, 0);
            fdActorSetPos(ACTOR_ICE_SHEET, 0, 0);
            fdActorGet(ACTOR_ICE_SHEET)->priorityFlags |=
                ACTOR_PRIORITY_UNDERFOOT;
            fdScriptStartScreenTransition();
            fdScriptWaitTransitionTicks();
            actor = fdActorGet(ACTOR_ICE_SHEET);
            fdActorSetPos(ACTOR_ICE_SHEET, actor->homeX, actor->homeZ);
            fdScriptPlaySound(SE_ICE_CRACK);
            for (i = 0; i < 3; i++)
            {
                scMarsLighthouseEntranceScatterIceChips(ACTOR_ICE_SHEET);
                slSynch(1);
            }
            fdScriptSetFlag(FLAG_ICE_SHAFT_GROUND);
            fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
            scFieldScriptWait(120);
            scFieldScriptSetExitRequest(
                MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_ICE_SHAFT_EAST);
            fdScriptSetFlag(FLAG_KEEP_PARTY_POSITION);
        }
    }
    else if (scene == SCENE_MARS_LIGHTHOUSE_BALM)
    {
        fdEffectStartBlankOverlay(0);
        if (entrance == BALM_EAST_HALL_NORTH_ENTRANCE
            || entrance
                   == MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_HIDDEN_CIRCLE_SOUTH)
        {
            scFlameThrowersStart(
                MarsLighthouseBalmFlameThrowers,
                MarsLighthouseBalmFlameStops,
                (Sint32)scMarsLighthouseEntranceShootBalmFireball,
                STEP_CUE_FLAME_HIT);
            scFlameThrowerSetPuffsOffScreen(0, 1);
        }
        scMarsLighthouseEntrancePlaceIceCones(MarsLighthouseBalmIceCones);
    }
    else if (scene == SCENE_MARS_LIGHTHOUSE_HIDDEN_CIRCLE)
    {
        fdEffectStartBlankOverlay(0);
        fdActorGet(ACTOR_HIDDEN_CIRCLE_ICE_SHEET)->priorityFlags |=
            ACTOR_PRIORITY_UNDERFOOT;
        if (fdScriptGetFlag(FLAG_HIDDEN_CIRCLE_SHEET_BURST))
        {
            fdMapGridCopyMetatilesLayered(12, 95, 8, 6, 12, 101);
            fdMapGridCopyMetatileAttributes(76, 40, 8, 5, 12, 40);
            fdActorSetPos(ACTOR_HIDDEN_CIRCLE_ICE_SHEET, 0, 0);
        }
        else if (fdScriptGetFlag(FLAG_HIDDEN_CIRCLE_SHEET_CRACKED))
        {
            fdScriptSetFlag(FLAG_HIDDEN_CIRCLE_SHEET_SHOWN);
        }
        else
        {
            fdActorSetPos(ACTOR_HIDDEN_CIRCLE_ICE_SHEET, 0, 0);
        }
        if (fdScriptGetFlag(FLAG_HIDDEN_CIRCLE_ICE_MELTED))
            scMarsLighthouseEntranceMeltIceInPath();
    }
    else if (scene == SCENE_MARS_LIGHTHOUSE_DRAGON_FACE)
    {
        fdEffectStartBlankOverlay(0);
        if (entrance == DRAGON_FACE_SOUTHWEST_FROM_SOUTHEAST
            || entrance == DRAGON_FACE_SOUTHWEST_FROM_MIDDLE_EAST
            || entrance
                   == MARS_LIGHTHOUSE_DRAGON_FACE_MARS_LIGHTHOUSE_STAR_ROOM_SOUTHEAST
            || entrance == DRAGON_FACE_SOUTH_CIRCLE)
        {
            scFlameThrowersStart(
                MarsLighthouseDragonFaceUpperFlameThrowers,
                MarsLighthouseDragonFaceUpperFlameStops,
                (Sint32)scMarsLighthouseEntranceShootDragonFaceUpperFireball,
                STEP_CUE_FLAME_HIT);
            scFlameThrowerSetPuffsOffScreen(0, 1);
        }
        if (entrance == MARS_LIGHTHOUSE_DRAGON_FACE_MARS_LIGHTHOUSE_BALM
            || entrance
                   == MARS_LIGHTHOUSE_DRAGON_FACE_MARS_LIGHTHOUSE_STAR_ROOM_NORTHWEST
            || entrance == DRAGON_FACE_NORTH_FROM_MIDDLE_WEST)
        {
            ACTOR *target;

            scFlameThrowersStart(
                MarsLighthouseDragonFaceLowerFlameThrowers,
                MarsLighthouseDragonFaceLowerFlameStops,
                (Sint32)scMarsLighthouseEntranceShootDragonFaceLowerFireball,
                STEP_CUE_FLAME_HIT);
            scFlameThrowerSetPuffsOffScreen(0, 1);
            if (entrance == DRAGON_FACE_NORTH_FROM_MIDDLE_WEST)
            {
                fdActorSetScript(ACTOR_DRAGON_FACE,
                                 MarsLighthouseEntranceDragonFaceAtWestEnd);
                scFlameThrowerSet(0, FLAME_FORWARD | 3);
                slSetTickEvent(scMarsLighthouseEntrancePulseDragonFire,
                               EVENT_PASS_TICK);
                fdScriptSetFlag(FLAG_NO_PLACE_TO_SAVE);
            }
            slSetTickEvent(scMarsLighthouseEntranceStopSlideWhileRiding,
                           EVENT_PASS_TICK);
            fdActorGet(ACTOR_DRAGON_FACE)->update =
                (OBJECT_UPDATE)scMarsLighthouseEntranceFlickerDragonFace;
            scFlameThrowersSetMode(1);
            scMarsLighthouseEntrancePlaceIceCones(
                MarsLighthouseDragonFaceIceCones);
            target = fdActorGet(ACTOR_DRAGON_FACE_FIREBALL);
            fdActorGet(ACTOR_DRAGON_FACE_ICE_CONE_A)->update =
                (OBJECT_UPDATE)scMarsLighthouseEntranceWaitForDragonFace;
            fdActorGet(ACTOR_DRAGON_FACE_ICE_CONE_B)->update =
                (OBJECT_UPDATE)scMarsLighthouseEntranceWaitForDragonFace;
            fdActorGet(ACTOR_DRAGON_FACE_ICE_CONE_C)->update =
                (OBJECT_UPDATE)scMarsLighthouseEntranceWaitForDragonFace;
            fdActorGet(ACTOR_DRAGON_FACE_ICE_CONE_D)->update =
                (OBJECT_UPDATE)scMarsLighthouseEntranceWaitForDragonFace;
            fdActorGet(ACTOR_DRAGON_FACE_ICE_CONE_E)->update =
                (OBJECT_UPDATE)scMarsLighthouseEntranceWaitForDragonFace;
            fdActorGet(ACTOR_DRAGON_FACE_ICE_CONE_F)->update =
                (OBJECT_UPDATE)scMarsLighthouseEntranceWaitForDragonFace;
            fdActorGet(ACTOR_DRAGON_FACE_ICE_CONE_A)->watchedActor =
                (FIELD_OBJECT *)target;
            fdActorGet(ACTOR_DRAGON_FACE_ICE_CONE_B)->watchedActor =
                (FIELD_OBJECT *)target;
            fdActorGet(ACTOR_DRAGON_FACE_ICE_CONE_C)->watchedActor =
                (FIELD_OBJECT *)target;
            fdActorGet(ACTOR_DRAGON_FACE_ICE_CONE_D)->watchedActor =
                (FIELD_OBJECT *)target;
            fdActorGet(ACTOR_DRAGON_FACE_ICE_CONE_E)->watchedActor =
                (FIELD_OBJECT *)target;
            fdActorGet(ACTOR_DRAGON_FACE_ICE_CONE_F)->watchedActor =
                (FIELD_OBJECT *)target;
        }
        fdActorGet(ACTOR_UPPER_FLAME_THROWER)->priorityFlags |=
            ACTOR_PRIORITY_UNDERFOOT;
        if (fdScriptGetFlag(FLAG_DRAGON_FACE_STATUE_BLOCKS_FLAMES))
            fdActorSetPos(ACTOR_PUSHED_STATUE, 88, 696);
    }
    else if (scene == SCENE_MARS_LIGHTHOUSE_CRACKED_ICE)
    {
        fdEffectStartBlankOverlay(0);
    }
    if (scene == SCENE_MARS_LIGHTHOUSE_DRAGON_FACE
        && entrance == DRAGON_FACE_SOUTH_CIRCLE)
        fdScriptClearFlag(FLAG_FIELD_HANDLING_REQUESTS);
    scPaletteSetColorsFade(TeleportCirclePaletteSlots,
                           TeleportCircleColors,
                           TeleportCircleShimmerColors,
                           TeleportCircleShimmerSlots);
    return 0;
}

static Sint32 MarsLighthouseDragonFaceUpperFireballPath[];
static Sint32 MarsLighthouseDragonFaceLowerFireballPath[];
static Sint32 MarsLighthouseBalmFireballPath[];
static Sint32 MarsLighthouseEntranceFireballToHiddenCircleIceSheet[];
static Sint32 MarsLighthouseEntranceFireballThroughIce[];
static Sint32 MarsLighthouseEntranceFireballToIceSheet[];

Sint32        scPrepareMap(void)
{
    if (fdScriptGetFlag(FLAG_MARS_LIGHTHOUSE_THAWED))
        fdMapCopyPalette(MainRoutineStateWork.mapId
                             + MARS_LIGHTHOUSE_THAWED_MAPS,
                         (void *)BG_PLTT);
    return 0;
}

// The flames of the dragon face rooms' dragon head reach the urn torch below
// it, and its fireball sets off east.
static void scMarsLighthouseEntranceShootDragonFaceUpperFireball(void)
{
    scActorAttach(ACTOR_UPPER_TORCH,
                  ACTOR_DRAGON_FACE_SPARKLE,
                  ACTOR_DRAGON_FACE_FIREBALL,
                  FACING_EAST,
                  MarsLighthouseDragonFaceUpperFireballPath);
}

// The flames reach the urn torch at the west end of the long hall, and its
// fireball sets off east along the hall.
static void scMarsLighthouseEntranceShootDragonFaceLowerFireball(void)
{
    scActorAttach(ACTOR_LOWER_TORCH,
                  ACTOR_DRAGON_FACE_SPARKLE,
                  ACTOR_DRAGON_FACE_FIREBALL,
                  FACING_EAST,
                  MarsLighthouseDragonFaceLowerFireballPath);
}

// The dragon head's flames reach the urn torch at the head of the corridor of
// ice cones in Balm's rooms, and its fireball sets off south down it.
static void scMarsLighthouseEntranceShootBalmFireball(void)
{
    scActorAttach(ACTOR_BALM_TORCH,
                  ACTOR_BALM_SPARKLE,
                  ACTOR_BALM_FIREBALL,
                  FACING_SOUTH,
                  MarsLighthouseBalmFireballPath);
}

// The west urn torch's fireball sets off east for the sheet of ice.
static void scMarsLighthouseEntranceShootFireballAtHiddenCircleIceSheet(void)
{
    scActorAttach(ACTOR_WEST_TORCH,
                  ACTOR_HIDDEN_CIRCLE_SPARKLE,
                  ACTOR_HIDDEN_CIRCLE_FIREBALL,
                  FACING_EAST,
                  MarsLighthouseEntranceFireballToHiddenCircleIceSheet);
}

// The urn torch under the dragon face sends its fireball south through the ice.
static void scMarsLighthouseEntranceShootFireballThroughIce(void)
{
    scActorAttach(ACTOR_EAST_TORCH,
                  ACTOR_HIDDEN_CIRCLE_SPARKLE,
                  ACTOR_HIDDEN_CIRCLE_FIREBALL,
                  FACING_SOUTH,
                  MarsLighthouseEntranceFireballThroughIce);
}

// The main hall's west torch sends its fireball east for the big sheet of ice.
static void scMarsLighthouseEntranceShootFireballAtIceSheet(void)
{
    scActorAttach(ACTOR_ENTRANCE_TORCH_A,
                  ACTOR_ENTRANCE_SPARKLE,
                  ACTOR_ENTRANCE_FIREBALL,
                  FACING_EAST,
                  MarsLighthouseEntranceFireballToIceSheet);
}

static void scFlameThrowerUpdateSpark(ACTOR *actor);

#include "shared/actor_is_touching.c"
#include "shared/actor_is_beside.c"
#include "shared/flame_update_forward.c"

extern Sint32 ScriptedPartScript[];

#include "shared/actor_reset_scripted_for.c"
#include "shared/flame_thrower_send_forward.c"

#include "shared/flame_update_sideways.c"
#include "shared/actor_setup_scripted_part.c"
#include "shared/flame_thrower_send_backward.c"

#include "shared/flame_thrower_send_east.c"

#include "shared/flame_thrower_send_west.c"

#include "shared/actor_is_above.c"
#include "shared/flame_thrower_update_spark.c"
#include "shared/actor_setup_scripted_for.c"
#include "shared/flame_thrower_send_spark.c"

#include "shared/flame_throwers_puff.c"

#include "shared/flame_throwers_create.c"

// Releases the kept flame.
static UNUSED void scFlameThrowersRelease(void)
{
    FLAME_HIT_STATE *state = FLAME_THROWERS_STATE;

    fdActorRelease(state->sharedFlame);
    state->sharedFlame = NULL;
}

// Sets whether the flame throwers keep puffing while Psynergy is used.
static void scFlameThrowersSetMode(Sint16 value)
{
    FLAME_THROWERS_STATE->runsDuringPsynergy = value;
}

static void scFlameThrowersPuff(void);

#include "shared/beam_start.c"
#include "shared/flame_thrower_is_active.c"

#include "shared/flame_thrower_set_active.c"

// The flame throwers' counter, which scFlameThrowersAdvanceCounter steps.
static UNUSED Sint32 scFlameThrowersGetCounter(void)
{
    return FLAME_THROWERS_STATE->count;
}

#include "shared/flame_throwers_advance_counter.c"
#include "shared/flame_thrower_set.c"
#include "shared/flame_thrower_set_puffs_off_screen.c"

// Flame thrower `index`'s flags: which flame it sends and how far.
UNUSED static Sint32 scFlameThrowerGetFlags(Sint32 index)
{
    FLAME_HIT_STATE *state = FLAME_THROWERS_STATE;

    return (state->entries + index)->flags;
}

#include "shared/flame_throwers_set_stop.c"
#include "shared/party_take_fall_damage.c"
#include "shared/field_effect_advance_spin.c"
#include "shared/actor_blink.c"
#include "shared/leader_knock_back.c"

// Hit by the flames, Felix is knocked back.
UNUSED static void scMarsLighthouseEntranceKnockBackIfHit(void)
{
    if (FLAME_THROWERS_STATE->active)
        fdLeaderKnockBack();
}

// A rolling fireball hits Felix in Balm's corridor of ice cones or the dragon
// face's rooms: the party takes damage, and he sits blinking on the fireball
// and is carried along with it until it stops (FLAME_HIT_STATE.car), kept to a
// metatile's centre over rounded ground.
static Sint32 scMarsLighthouseEntranceRideFireball(void)
{
    FIELD_STATE     *state = RamHeapSlots->fieldState;
    FLAME_HIT_STATE *ride;
    ACTOR           *leader;
    // LEFTOVER(frame): an unused local the ROM's frame reserves and never
    // touches.
    UNUSED Sint32    frame[3];

    if (state->transitionActive == 0)
    {
        fdScreenTransitionStart(state->transition, state->transitionFrame);
        state->transitionActive = 1;
    }
    fdScriptClearFlag(FLAG_MENU_OPEN);
    state->psynergy  = 0;
    state->fieldMenu = 0;
    state->pauseMenu = 0;
    state->aButton   = 0;
    state->encounter = 0;
#if FIX_FUNCTION_SIGNATURES
    gmPartyTakeFallDamage();
#else
    // UB: the fall damage takes no arguments and returns nothing; it is passed
    // the arguments it gives fdPartyAddHp.
    ((Sint32 (*)())gmPartyTakeFallDamage)(-FALL_DAMAGE, 0);
#endif
    fdCameraSetSpeed(7);
    leader = fdActorGet(MainRoutineStateWork.leaderActorId);
    ride   = FLAME_THROWERS_STATE;
    fdScriptSetFlag(FLAG_MENU_OPEN);
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    fdScriptClearFlag(FLAG_MENU_OPEN);
    leader->update = (OBJECT_UPDATE)fdActorBlink;
    leader->facing = FACING_SOUTH;
    fdActorSelectAnimation(leader, ANIM_LEADER_SIT);
    while (ride->car->timer == 0)
    {
        if (fdMapGridGetTerrainKindOrBumpAt(0, leader->x.fixed, leader->z.fixed)
            != TERRAIN_ROUNDED_SQUARE)
        {
            leader->x.fixed += ride->car->stepX;
            leader->z.fixed += ride->car->stepZ;
        }
        else
        {
            if (ride->car->stepX != 0)
                leader->x.fixed =
                    (leader->x.fixed & FIELD_METATILE_MASK) + toFIXED(8);
            if (ride->car->stepZ != 0)
                leader->z.fixed =
                    (leader->z.fixed & FIELD_METATILE_MASK) + toFIXED(8);
        }
        ride->active = 0;
        slSynch(1);
    }
    scFieldScriptWait(30);
    leader->update = NULL;
    fdActorSetSpriteColorMode(leader, SPRITE_COLOR_NORMAL);
    ride->active = 0;
    // UB: no value is returned; the cue that runs it and
    // scMarsLighthouseEntranceRideFireballIfHit read none.
#if FIX_FUNCTION_SIGNATURES
    return 0;
#endif
}

// Stepping onto the south circle of the dragon face's rooms while a fireball
// has hit him, Felix is carried along with it
// (scMarsLighthouseEntranceRideFireball); otherwise nothing happens. The slide
// from the ice's edge asks the same, ignoring the answer.
static Bool scMarsLighthouseEntranceRideFireballIfHit(void)
{
    if (FLAME_THROWERS_STATE->active)
    {
        scMarsLighthouseEntranceRideFireball();
        return TRUE;
    }
    return FALSE;
}

// Whether a flame or fireball has hit Felix.
Sint32 scFlameThrowersHasHitLeader(void)
{
    return FLAME_THROWERS_STATE->active;
}

extern Uint32 CrumbsScript[];

#include "shared/actor_scatter_crumbs.c"

extern Uint32 IceChipsScript[];

#include "shared/ice_chips_spawn.c"
#include "shared/actor_hold_during_script.c"

#include "shared/actor_roll_and_crumble.c"

// Sends a sparkle from a torch along its path, at whose end it sets a fireball
// rolling toward `facing` (scActorPark). Its callers take it as returning a
// word; it returns none.
Sint32 scActorAttach(Sint32      torchId,
                     Sint32      sparkleId,
                     Sint32      fireballId,
                     Sint32      facing,
                     const void *path)
{
    ACTOR *src   = fdActorGet(torchId);
    ACTOR *actor = fdActorGet(sparkleId);

    scFieldActorSetPosAndResetMotion(
        actor, src->x.fixed, src->y.fixed, src->z.fixed);
    fdActorStartScript(actor, path);
    fdActorSetSpriteFlags(actor, 0);
    actor->motionFlags = 0;
    fdActorSelectAnimation(actor, 1);
    actor->watchedActor    = (FIELD_OBJECT *)src;
    actor->timer           = 0;
    actor->launchFacing    = facing;
    actor->launchedActorId = fireballId;
    actor->update          = (OBJECT_UPDATE)scActorHoldDuringScript;
    // UB: no value is returned, though the callers take one.
#if FIX_FUNCTION_SIGNATURES
    return 0;
#endif
}

#include "shared/actor_launch_ahead.c"
#include "shared/actor_pop_up_slow.c"
#include "shared/actor_pop_up.c"
#include "shared/actor_park.c"

extern Sint16 SlideOnIceSteerAngles[];

#include "shared/actor_steer_by_pad.c"
#include "shared/leader_stop_if_pending.c"

extern Sint16 SlideOnIceAnglesByKey[];

#include "shared/leader_slide_on_ice.c"

static void fdActorSteerByPad(ACTOR *actor);

#include "shared/slide_on_ice_from_edge.c"

// Stops the leader's slide on the ice where it is (nonzero), or lets it run.
static void scLeaderSetSlideStopped(Sint32 value)
{
    SlideOnIceStopped = value;
}

#include "shared/leader_slide_on_ice_ahead.c"
#include "shared/field_effect_set_sprite_priority.c"
#include "../field/field_effect_move.c"

#undef DEFINE_BURST_ICE_SHEET
extern const Sint32 *FieldEffectDurationScripts[];

// Puts a short-lived effect sprite, dust unless `options` names another, at a
// point, moving off at the velocity given and drawn at the leader's priority:
// this overlay's own copy of field_effect_spawn.c.
void                 scFieldEffectSpawn(Sint32                x,
                                        Sint32                y,
                                        Sint32                z,
                                        Sint32                velocityX,
                                        Sint32                velocityY,
                                        Sint32                velocityZ,
                                        Uint32                flags,
                                        const EFFECT_OPTIONS *options)
{
    ACTOR        *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    FIELD_EFFECT *effect;
    SPR          *sprite;
    const Sint32 *script;

    if ((flags & EFFECT_USE_TYPE) != 0 && options != 0)
        effect = (FIELD_EFFECT *)slImportActorCreate(options->type, x, y, z);
    else
        effect =
            (FIELD_EFFECT *)slImportActorCreate(SPRITE_DUST_CLOUD, x, y, z);
    if (effect == 0)
        return;

    sprite = effect->sprite;
    fdActorSelectAnimation(effect, (flags + 1) & EFFECT_SCRIPT_MASK);
    fdActorStartScript(effect,
                       FieldEffectDurationScripts[flags & EFFECT_SCRIPT_MASK]);
    effect->motionFlags = 0;
    fdActorSetSpriteFlags(effect, 0);
    effect->update     = fdEffectUpdateMotionScaleAndSpin;
    effect->velocity.x = velocityX;
    effect->velocity.y = velocityY;
    effect->velocity.z = velocityZ;
    scEffectSetSpritePriority(effect, leader->sprite->image.priority);
    effect->scaleRateX = 0;
    effect->scaleRateY = 0;
    effect->spin       = 0;

    if ((flags & EFFECT_OPTION_MASK) == 0 || options == 0)
        return;
    if ((flags & EFFECT_USE_PALETTE) != 0)
        scFieldActorSetSpriteColor(effect, options->palette);
    if ((flags & EFFECT_USE_PRIORITY) != 0)
    {
        effect->priorityFlags &= ~ACTOR_PRIORITY_AUTOMATIC;
        scEffectSetSpritePriority(effect, options->priority);
    }
    if ((flags & EFFECT_USE_START_SCALE) != 0)
    {
        effect->scaleX = options->startScaleX;
        effect->scaleY = options->startScaleY;
    }
    if ((flags & EFFECT_SCALE_TO_TARGET) != 0)
    {
        FIXED  target;
        Sint32 ticks;

        script = FieldEffectDurationScripts[flags & EFFECT_SCRIPT_MASK];
        target = options->targetScaleX;
        ticks  = script[3];
        if ((flags & EFFECT_USE_START_SCALE) != 0)
        {
            effect->scaleRateX = (target - effect->scaleX) / ticks;
            effect->scaleRateY =
                (options->targetScaleY - effect->scaleY) / script[3];
        }
        else
        {
            effect->scaleRateX = (target - toFIXED(1)) / ticks;
            effect->scaleRateY =
                (options->targetScaleY - toFIXED(1)) / script[3];
        }
    }
    if ((flags & EFFECT_USE_SCRIPT) != 0)
    {
        fdActorSelectAnimation(effect, 1);
        fdActorStartScript(effect, options->script);
    }
    if ((flags & EFFECT_USE_ROTATION) != 0)
        sprite->rotation = options->rotation;
    if ((flags & EFFECT_USE_SPIN) != 0)
        effect->spin = options->spin;
    if ((flags & EFFECT_USE_UPDATE) != 0)
        effect->update = options->update;
}

#define METATILE_PUSH_SLOT_ENTRY slOAMAddSpriteAtDepthClamped
#include "shared/cracked_tile_mask.c"
#include "shared/cracked_tile_find.c"
#include "shared/leader_center_in_metatile.c"
#include "shared/cracked_tile_crack.c"

// A cracked tile gives way under Felix, who drops through it.
void scCrackedTileFall(METATILE_TARGET *table, METATILE_TARGET_ENTRY *entry)
{
    ACTOR *actor = fdActorGet(MainRoutineStateWork.leaderActorId);
    Sint32 x;
    Sint32 z;
    Sint32 mask;

    mask  = MAPGRID_SIZE / 2;
    x     = FIELD_METATILE(actor->x.fixed);
    x    |= (Sint16)(table->x & mask);
    z     = FIELD_METATILE(actor->z.fixed);
    z    |= (Sint16)(table->z & mask);
    scLeaderCenterInMetatile();
    fdScriptPlaySound(SE_SPLASH);
    fdMapGridCopyMetatiles(table->x, table->z + 2, 1, 1, x, z);
    scFieldScriptWait(12);
    actor->facing      = FACING_SOUTH;
    actor->motionFlags = 0;
    fdActorSetSpriteFlags(fdActorGet(MainRoutineStateWork.leaderActorId), 0);
    {
        Uint32 winout = WINOUT_WIN01_BG0 | WINOUT_WIN01_BG1 | WINOUT_WIN01_BG2
                      | WINOUT_WIN01_BG3 | WINOUT_WIN01_OBJ | WINOUT_WINOBJ_BG0
                      | WINOUT_WINOBJ_BG1 | WINOUT_WINOBJ_BG2
                      | WINOUT_WINOBJ_BG3;

        REG_WINOUT = winout;
    }
    REG_DISPCNT  |= DISPCNT_OBJWIN_ON;
    table->shown  = 1;
    fdActorSetAnimation(MainRoutineStateWork.leaderActorId,
                        ANIM_LEADER_ARMS_RAISED);
    scFieldScriptWait(16);
    for (x = 0; x < SINK_TICKS; x++)
    {
        if (x == 5)
            fdScriptPlaySound(SE_DUST_PUFF);
        actor->scaleX  -= toFIXED(1) / 64;
        actor->scaleY  -= toFIXED(3) / 256;
        actor->y.fixed -= toFIXED(6) / 10;
        slSynch(1);
    }
    fdActorGet(MainRoutineStateWork.leaderActorId)->spriteStorageKind = 0;
    table->shown                                                      = 0;
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_LEADER);
    fdScriptFinishScreenTransition();
    fdScriptWaitTransitionTicks();
}

#include "../field/field_effect_advance_motion.c"

#undef METATILE_PUSH_SLOT_ENTRY
void fdTeleportPlayWhirl(void);

#include "shared/cracked_tile_drop_in.c"

#include "shared/cracked_tile_step.c"
#include "shared/cracked_tile_place_landing.c"
#include "shared/teleport_shimmer.c"

// clang-format off
// The flame chamber's two moving dragon heads, each sliding along the north wall and pausing at
// each end.
Sint32 MarsLighthouseEntranceWestFlameThrowerRoute[] = {
    SC_SET(SW_STEERING, 0),
    SC_SPEED(0.5),
    SC_ACCELERATION(0.03125),
    SC_MOVE(200, 0, 112),
    SC_SYNC,
    SC_WAIT(20),
    SC_MOVE(104, 0, 112),
    SC_SYNC,
    SC_WAIT(20),
    SC_LOOP(SC_FOREVER, SC_TOP),
};

Sint32 MarsLighthouseEntranceEastFlameThrowerRoute[] = {
    SC_SET(SW_STEERING, 0),
    SC_SPEED(0.5),
    SC_ACCELERATION(0.03125),
    SC_MOVE(232, 0, 112),
    SC_SYNC,
    SC_WAIT(20),
    SC_MOVE(296, 0, 112),
    SC_SYNC,
    SC_WAIT(20),
    SC_LOOP(SC_FOREVER, SC_TOP),
};

// The dragon head in Balm's rooms, raised on its wall, sliding back and forth above the urn torch.
Sint32 MarsLighthouseBalmFlameThrowerRoute[] = {
    SC_SET(SW_STEERING, 0),
    SC_SET(SW_MOTION, ACTOR_FALLS),
    SC_SET(SW_Y, toFIXED(48)),
    SC_SET(SW_GROUND, toFIXED(48)),
    SC_SPEED(0.5),
    SC_ACCELERATION(0.03125),
    SC_MOVE(904, 0, 528),
    SC_SYNC,
    SC_WAIT(20),
    SC_MOVE(840, 0, 528),
    SC_SYNC,
    SC_WAIT(20),
    SC_LOOP(SC_FOREVER, SC_TOP),
};

// The dragon face rooms' dragon heads: the one on the south circle's room's wall slides back and
// forth over the urn torch; the long hall's dragon face stays raised on its wall until it wakes.
Sint32 MarsLighthouseDragonFaceWestFlameThrowerRoute[] = {
    SC_SET(SW_STEERING, 0),
    SC_SET(SW_MOTION, ACTOR_FALLS),
    SC_SET(SW_Y, toFIXED(48)),
    SC_SET(SW_GROUND, toFIXED(48)),
    SC_SPEED(0.5),
    SC_ACCELERATION(0.03125),
    SC_WAIT(10),
    SC_MOVE(88, 0, 688),
    SC_SYNC,
    SC_WAIT(30),
    SC_LABEL(1),
    SC_MOVE(152, 0, 688),
    SC_SYNC,
    SC_WAIT(20),
    SC_MOVE(88, 0, 688),
    SC_SYNC,
    SC_LOOP(SC_FOREVER, SC_TO(1)),
};

Sint32 MarsLighthouseDragonFaceEastFlameThrowerRoute[] = {
    SC_SET(SW_STEERING, 0),
    SC_SET(SW_MOTION, 0),
    SC_SET(SW_Y, toFIXED(32)),
    SC_SET(SW_GROUND, toFIXED(32)),
    SC_SPEED(0.5),
    SC_ACCELERATION(0.03125),
    SC_END,
};

// The woken dragon face crawls west along the long hall's north wall, rising and dropping as it
// goes, and stops breathing fire at the west end.
static Sint32 MarsLighthouseEntranceDragonFaceCrawlsWest[] = {
    SC_SET(SW_STEERING, 0),
    SC_SET(SW_MOTION, 0),
    SC_SET(SW_Y, toFIXED(32)),
    SC_SET(SW_GROUND, toFIXED(32)),
    SC_SPEED(0.5),
    SC_ACCELERATION(0.03125),
    SC_MOVE(808, 32, 128),
    SC_SYNC,
    SC_WAIT(20),
    SC_MOVE(808, 48, 128),
    SC_SYNC,
    SC_WAIT(20),
    SC_MOVE(728, 48, 128),
    SC_SYNC,
    SC_WAIT(20),
    SC_MOVE(728, 32, 128),
    SC_SYNC,
    SC_WAIT(20),
    SC_MOVE(712, 32, 128),
    SC_SYNC,
    SC_WAIT(20),
    SC_MOVE(712, 48, 128),
    SC_SYNC,
    SC_WAIT(20),
    SC_MOVE(616, 48, 128),
    SC_SYNC,
    SC_WAIT(20),
    SC_MOVE(616, 32, 128),
    SC_SYNC,
    SC_WAIT(20),
    SC_MOVE(552, 32, 128),
    SC_SYNC,
    SC_WAIT(20),
    SC_MOVE(552, 48, 128),
    SC_SYNC,
    SC_WAIT(20),
    SC_MOVE(536, 48, 128),
    SC_SYNC,
    SC_WAIT(20),
    SC_MOVE(536, 32, 128),
    SC_SYNC,
    SC_WAIT(20),
    SC_MOVE(520, 32, 128),
    SC_SYNC,
    SC_WAIT(20),
    SC_MOVE(520, 48, 128),
    SC_SYNC,
    SC_WAIT(20),
    SC_MOVE(296, 48, 128),
    SC_SYNC,
    SC_WAIT(20),
    SC_MOVE(296, 32, 128),
    SC_SYNC,
    SC_WAIT(20),
    SC_MOVE(264, 32, 128),
    SC_SYNC,
    SC_WAIT(20),
    SC_MOVE(264, 48, 128),
    SC_SYNC,
    SC_WAIT(20),
    SC_MOVE(136, 48, 128),
    SC_SYNC,
    SC_WAIT(20),
    SC_MOVE(136, 32, 128),
    SC_SYNC,
    SC_WAIT(20),
    SC_MOVE(120, 32, 128),
    SC_SYNC,
    SC_WAIT(20),
    SC_MOVE(120, 48, 128),
    SC_SYNC,
    SC_WAIT(20),
    SC_MOVE(56, 48, 128),
    SC_SYNC,
    SC_WAIT(60),
    SC_CALL(scMarsLighthouseEntranceDryDragonFace),
    SC_END,
};

// The dragon face already at the long hall's west end, as Felix comes back.
static Sint32 MarsLighthouseEntranceDragonFaceAtWestEnd[] = {
    SC_SET(SW_STEERING, 0),
    SC_SET(SW_MOTION, 0),
    SC_SET(SW_X, toFIXED(56)),
    SC_SET(SW_Z, toFIXED(128)),
    SC_SET(SW_Y, toFIXED(48)),
    SC_SET(SW_GROUND, toFIXED(48)),
    SC_SPEED(0.5),
    SC_ACCELERATION(0.03125),
    SC_MOVE(56, 48, 128),
    SC_SYNC,
    SC_WAIT(20),
    SC_END,
};

#include "shared/debris_script.c"

// Each room's ice cones (scMarsLighthouseEntrancePlaceIceCones), and its flame throwers for
// scFlameThrowersStart, each with its flame's kind and reach, with the actors their flames stop at,
// 1 where reaching one calls the function scFlameThrowersStart is given.
static Uint16 MarsLighthouseIceShaftIceCones[] = {
    ACTOR_ICE_SHAFT_ICE_CONE_A, ICE_CONE_STANDING, FLAG_SCENE_TEMP(0x00),
    ACTOR_ICE_SHAFT_ICE_CONE_B, ICE_CONE_STANDING, FLAG_SCENE_TEMP(0x01),
    ACTOR_LIST_END,
};
static Uint16 MarsLighthouseEntranceFlameThrowers[] = {
    ACTOR_ENTRANCE_FLAME_THROWER_A, FLAME_FORWARD | 3,
    ACTOR_ENTRANCE_FLAME_THROWER_B, FLAME_FORWARD | 3,
    ACTOR_ENTRANCE_FLAME_THROWER_C, FLAME_FORWARD | 3,
    ACTOR_ENTRANCE_FLAME_THROWER_D, FLAME_FORWARD | 3,
    0,
};
static Uint16 MarsLighthouseEntranceFlameStops[] = {
    ACTOR_PUSHED_STATUE, 0, 0,
};
static Uint16 MarsLighthouseEntranceIceCones[] = {
    ACTOR_ENTRANCE_ICE_CONE_A, ICE_CONE_STANDING, FLAG_SCENE_TEMP(0x02),
    ACTOR_ENTRANCE_ICE_CONE_B, ICE_CONE_STANDING, FLAG_SCENE_TEMP(0x03),
    ACTOR_LIST_END,
};
static Uint16 MarsLighthouseBalmFlameThrowers[] = {
    ACTOR_BALM_FLAME_THROWER, FLAME_FORWARD | 3, 0,
};
static Uint16 MarsLighthouseBalmFlameStops[] = {
    ACTOR_BALM_TORCH, 1, 0,
};
static Uint16 MarsLighthouseBalmIceCones[] = {
    ACTOR_BALM_ICE_CONE_A, ICE_CONE_STANDING, FLAG_SCENE_TEMP(0x04),
    ACTOR_BALM_ICE_CONE_B, ICE_CONE_STANDING, FLAG_SCENE_TEMP(0x05),
    ACTOR_BALM_ICE_CONE_C, ICE_CONE_STANDING, FLAG_SCENE_TEMP(0x06),
    ACTOR_BALM_ICE_CONE_D, ICE_CONE_STANDING, FLAG_SCENE_TEMP(0x07),
    ACTOR_BALM_ICE_CONE_E, ICE_CONE_STANDING, FLAG_SCENE_TEMP(0x08),
    ACTOR_LIST_END,
};
static Uint16 MarsLighthouseDragonFaceUpperFlameThrowers[] = {
    ACTOR_UPPER_FLAME_THROWER, FLAME_FORWARD | 3, 0,
};
static Uint16 MarsLighthouseDragonFaceUpperFlameStops[] = {
    ACTOR_PUSHED_STATUE, 0, ACTOR_UPPER_TORCH, 1, 0,
};
static Uint16 MarsLighthouseDragonFaceLowerFlameThrowers[] = {
    ACTOR_DRAGON_FACE, FLAME_THROWER_DRY | 3, 0,
};
static Uint16 MarsLighthouseDragonFaceLowerFlameStops[] = {
    ACTOR_LOWER_TORCH, 1, 0,
};
static Uint16 MarsLighthouseDragonFaceIceCones[] = {
    ACTOR_DRAGON_FACE_ICE_CONE_A, ICE_CONE_STANDING, FLAG_SCENE_TEMP(0x10),
    ACTOR_DRAGON_FACE_ICE_CONE_B, ICE_CONE_STANDING, FLAG_SCENE_TEMP(0x11),
    ACTOR_DRAGON_FACE_ICE_CONE_C, ICE_CONE_STANDING, FLAG_SCENE_TEMP(0x12),
    ACTOR_DRAGON_FACE_ICE_CONE_D, ICE_CONE_STANDING, FLAG_SCENE_TEMP(0x13),
    ACTOR_DRAGON_FACE_ICE_CONE_E, ICE_CONE_STANDING, FLAG_SCENE_TEMP(0x14),
    ACTOR_DRAGON_FACE_ICE_CONE_F, ICE_CONE_STANDING, FLAG_SCENE_TEMP(0x15),
    ACTOR_LIST_END,
};

// The sparkles' ways from each urn torch to where its fireball sets off; at the end of some, the
// function the fireball's arrival calls.
static Sint32 MarsLighthouseDragonFaceUpperFireballPath[] = {
    SC_CALL(scActorPopUpSlow),
    SC_MOVE(112, 32, 728),
    SC_SYNC,
    SC_MOVE(112, 22, 728),
    SC_SYNC,
    SC_MOVE(128, 22, 728),
    SC_SYNC,
    SC_CALL(scActorPark),
    SC_END,
};

static Sint32 MarsLighthouseDragonFaceLowerFireballPath[] = {
    SC_CALL(scActorPopUpSlow),
    SC_MOVE(80, 32, 168),
    SC_SYNC,
    SC_MOVE(80, 22, 168),
    SC_SYNC,
    SC_MOVE(96, 22, 168),
    SC_SYNC,
    SC_SET(SW_WATCHED_ACTOR, (Sint32)scMarsLighthouseEntranceClearFireballRow),
    SC_CALL(scActorPark),
    SC_END,
};

static Sint32 MarsLighthouseBalmFireballPath[] = {
    SC_CALL(scActorPopUpSlow),
    SC_MOVE(872, 32, 576),
    SC_SYNC,
    SC_MOVE(872, 30, 576),
    SC_SYNC,
    SC_MOVE(872, 30, 584),
    SC_SYNC,
    SC_CALL(scActorPark),
    SC_END,
};

static Sint32 MarsLighthouseEntranceFireballToHiddenCircleIceSheet[] = {
    SC_CALL(scActorPopUp),
    SC_MOVE(96, 32, 680),
    SC_SYNC,
    SC_MOVE(96, 22, 680),
    SC_SYNC,
    SC_MOVE(112, 22, 680),
    SC_SYNC,
    SC_SET(SW_WATCHED_ACTOR, (Sint32)scMarsLighthouseEntranceCrackHiddenCircleIceSheet),
    SC_CALL(scActorPark),
    SC_END,
};

static Sint32 MarsLighthouseEntranceFireballThroughIce[] = {
    SC_CALL(scActorPopUp),
    SC_MOVE(856, 32, 136),
    SC_SYNC,
    SC_MOVE(872, 32, 136),
    SC_SYNC,
    SC_MOVE(872, 22, 136),
    SC_SYNC,
    SC_MOVE(872, 22, 152),
    SC_SYNC,
    SC_SET(SW_WATCHED_ACTOR, (Sint32)scMarsLighthouseEntranceMeltIceInPath),
    SC_CALL(scActorPark),
    SC_END,
};

static Sint32 MarsLighthouseEntranceFireballToIceSheet[] = {
    SC_CALL(scActorPopUp),
    SC_MOVE(112, 32, 680),
    SC_SYNC,
    SC_MOVE(112, 22, 680),
    SC_SYNC,
    SC_MOVE(128, 22, 680),
    SC_SYNC,
    SC_SET(SW_WATCHED_ACTOR, (Sint32)scMarsLighthouseEntranceCrackIceSheet),
    SC_CALL(scActorPark),
    SC_END,
};

#include "shared/mars_lighthouse_part_scripts.c"

#include "shared/slide_on_ice_angles.c"

#include "shared/field_effect_duration_scripts.c"

#define TELEPORT_CIRCLE_FIRST_ENTRY 137
#include "shared/teleport_circle_palette.c"

Sint32 MarsLighthouseEntranceTorchScript[] = {
    SC_CALL(scMarsLighthouseEntranceSetUpTorch),
    SC_END,
};

SCENE_ENTRANCE SceneEntrances[] = {
    {0, CONDITION_ALWAYS, 192, 0, 192, FACING_WEST, 0, -1, -1, -1, -1, 0},
    {SCENE_TABLE_END},
};

Uint32 SceneExits[] = {
    SCENE_EXITS(MarsLighthouseOutside),
    SCENE_EXIT(MARS_LIGHTHOUSE_OUTSIDE_WORLD_MAP,
               WorldMap,
               WORLD_MAP_MARS_LIGHTHOUSE_OUTSIDE),
    SCENE_EXIT(MARS_LIGHTHOUSE_OUTSIDE_MARS_LIGHTHOUSE_ENTRANCE,
               MarsLighthouseEntrance,
               MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_OUTSIDE),
    SCENE_EXITS(MarsLighthouseIceShaft),
    SCENE_EXIT(MARS_LIGHTHOUSE_ICE_SHAFT_MARS_LIGHTHOUSE_ENTRANCE_WEST,
               MarsLighthouseEntrance,
               MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_ICE_SHAFT_WEST),
    SCENE_EXIT(MARS_LIGHTHOUSE_ICE_SHAFT_MARS_LIGHTHOUSE_HALL,
               MarsLighthouseHall,
               MARS_LIGHTHOUSE_HALL_MARS_LIGHTHOUSE_ICE_SHAFT),
    SCENE_EXIT(ICE_SHAFT_EAST_TO_NORTHWEST, MarsLighthouseIceShaft, ICE_SHAFT_NORTHWEST_FROM_EAST),
    SCENE_EXIT(ICE_SHAFT_NORTHWEST_TO_EAST, MarsLighthouseIceShaft, MARS_LIGHTHOUSE_ICE_SHAFT_FROM_MARS_LIGHTHOUSE_ENTRANCE_EAST_A),
    SCENE_EXIT(MARS_LIGHTHOUSE_ICE_SHAFT_MARS_LIGHTHOUSE_BALM_WEST,
               MarsLighthouseBalm,
               MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_ICE_SHAFT_WEST),
    SCENE_EXIT(MARS_LIGHTHOUSE_ICE_SHAFT_MARS_LIGHTHOUSE_BALM_EAST,
               MarsLighthouseBalm,
               MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_ICE_SHAFT_EAST),
    SCENE_EXIT(ICE_SHAFT_WEST_TO_NORTHWEST, MarsLighthouseIceShaft, ICE_SHAFT_NORTHWEST_FROM_WEST),
    SCENE_EXIT(ICE_SHAFT_NORTHWEST_TO_WEST, MarsLighthouseIceShaft, ICE_SHAFT_WEST_FROM_NORTHWEST),
    SCENE_EXIT(ICE_SHAFT_EAST_TO_NORTHEAST, MarsLighthouseIceShaft, ICE_SHAFT_NORTHEAST_FROM_EAST),
    SCENE_EXIT(ICE_SHAFT_NORTHEAST_TO_EAST, MarsLighthouseIceShaft, ICE_SHAFT_EAST_FROM_NORTHEAST),
    SCENE_EXIT(MARS_LIGHTHOUSE_ICE_SHAFT_TO_MARS_LIGHTHOUSE_ENTRANCE_EAST_B,
               MarsLighthouseEntrance,
               MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_ICE_SHAFT_EAST),
    SCENE_EXITS(MarsLighthouseEntrance),
    SCENE_EXIT(MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_ICE_SHAFT_WEST,
               MarsLighthouseIceShaft,
               MARS_LIGHTHOUSE_ICE_SHAFT_MARS_LIGHTHOUSE_ENTRANCE_WEST),
    SCENE_EXIT(MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_OUTSIDE,
               MarsLighthouseOutside,
               MARS_LIGHTHOUSE_OUTSIDE_MARS_LIGHTHOUSE_ENTRANCE),
    SCENE_EXIT(MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_BALM_NORTH,
               MarsLighthouseBalm,
               MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_ENTRANCE_NORTH),
    SCENE_EXIT(MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_BALM_NORTHEAST,
               MarsLighthouseBalm,
               MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_ENTRANCE_NORTHEAST),
    SCENE_EXIT(MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_HIDDEN_CIRCLE,
               MarsLighthouseHiddenCircle,
               MARS_LIGHTHOUSE_HIDDEN_CIRCLE_MARS_LIGHTHOUSE_ENTRANCE),
    SCENE_EXIT(ENTRANCE_SOUTHWEST_TO_SOUTHEAST_WEST, MarsLighthouseEntrance, ENTRANCE_SOUTHEAST_FROM_SOUTHWEST_WEST),
    SCENE_EXIT(ENTRANCE_SOUTHEAST_TO_SOUTHWEST_WEST, MarsLighthouseEntrance, ENTRANCE_SOUTHWEST_FROM_SOUTHEAST_WEST),
    SCENE_EXIT(ENTRANCE_SOUTHWEST_TO_SOUTHEAST_EAST, MarsLighthouseEntrance, ENTRANCE_SOUTHEAST_FROM_SOUTHWEST_EAST),
    SCENE_EXIT(ENTRANCE_SOUTHEAST_TO_SOUTHWEST_EAST, MarsLighthouseEntrance, ENTRANCE_SOUTHWEST_FROM_SOUTHEAST_EAST),
    SCENE_EXIT(ENTRANCE_SOUTHEAST_TO_NORTH, MarsLighthouseEntrance, ENTRANCE_NORTH_FROM_SOUTHEAST),
    SCENE_EXIT(ENTRANCE_NORTH_TO_SOUTHEAST, MarsLighthouseEntrance, ENTRANCE_SOUTHEAST_FROM_NORTH),
    SCENE_EXIT(ENTRANCE_NORTH_TO_FLAME_CHAMBER_WEST, MarsLighthouseEntrance, ENTRANCE_FLAME_CHAMBER_FROM_NORTH_WEST),
    SCENE_EXIT(ENTRANCE_FLAME_CHAMBER_TO_NORTH_WEST, MarsLighthouseEntrance, ENTRANCE_NORTH_FROM_FLAME_CHAMBER_WEST),
    SCENE_EXIT(ENTRANCE_NORTH_TO_FLAME_CHAMBER_EAST, MarsLighthouseEntrance, ENTRANCE_FLAME_CHAMBER_FROM_NORTH_EAST),
    SCENE_EXIT(ENTRANCE_FLAME_CHAMBER_TO_NORTH_EAST, MarsLighthouseEntrance, ENTRANCE_NORTH_FROM_FLAME_CHAMBER_EAST),
    SCENE_EXIT(MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_BALM_SOUTH,
               MarsLighthouseBalm,
               MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_ENTRANCE_SOUTH),
    SCENE_EXIT(ENTRANCE_SOUTH_CIRCLE, MarsLighthouseEntrance, ENTRANCE_NORTH_CIRCLE),
    SCENE_EXIT(ENTRANCE_NORTH_CIRCLE, MarsLighthouseEntrance, ENTRANCE_SOUTH_CIRCLE),
    SCENE_EXIT(MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_ICE_SHAFT_EAST,
               MarsLighthouseIceShaft,
               MARS_LIGHTHOUSE_ICE_SHAFT_FROM_MARS_LIGHTHOUSE_ENTRANCE_EAST_A),
    SCENE_EXITS(MarsLighthouseBalm),
    SCENE_EXIT(MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_HIDDEN_CIRCLE_SOUTH,
               MarsLighthouseHiddenCircle,
               MARS_LIGHTHOUSE_HIDDEN_CIRCLE_MARS_LIGHTHOUSE_BALM_SOUTH),
    SCENE_EXIT(MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_HIDDEN_CIRCLE_NORTH_A,
               MarsLighthouseHiddenCircle,
               MARS_LIGHTHOUSE_HIDDEN_CIRCLE_MARS_LIGHTHOUSE_BALM_NORTH_A),
    SCENE_EXIT(MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_ENTRANCE_NORTH,
               MarsLighthouseEntrance,
               MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_BALM_NORTH),
    SCENE_EXIT(MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_ENTRANCE_NORTHEAST,
               MarsLighthouseEntrance,
               MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_BALM_NORTHEAST),
    SCENE_EXIT(MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_ICE_SHAFT_WEST,
               MarsLighthouseIceShaft,
               MARS_LIGHTHOUSE_ICE_SHAFT_MARS_LIGHTHOUSE_BALM_WEST),
    SCENE_EXIT(MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_ICE_SHAFT_EAST,
               MarsLighthouseIceShaft,
               MARS_LIGHTHOUSE_ICE_SHAFT_MARS_LIGHTHOUSE_BALM_EAST),
    SCENE_EXIT(MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_DRAGON_FACE,
               MarsLighthouseDragonFace,
               MARS_LIGHTHOUSE_DRAGON_FACE_MARS_LIGHTHOUSE_BALM),
    SCENE_EXIT(BALM_SOUTHWEST_TO_CORRIDOR, MarsLighthouseBalm, BALM_CORRIDOR_FROM_SOUTHWEST),
    SCENE_EXIT(BALM_CORRIDOR_TO_SOUTHWEST, MarsLighthouseBalm, BALM_SOUTHWEST_FROM_CORRIDOR),
    SCENE_EXIT(BALM_EAST_HALL_TO_CORRIDOR, MarsLighthouseBalm, BALM_CORRIDOR_FROM_EAST_HALL),
    SCENE_EXIT(BALM_CORRIDOR_TO_EAST_HALL, MarsLighthouseBalm, BALM_EAST_HALL_NORTH_ENTRANCE),
    SCENE_EXIT(MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_HIDDEN_CIRCLE_NORTH_B,
               MarsLighthouseHiddenCircle,
               MARS_LIGHTHOUSE_HIDDEN_CIRCLE_MARS_LIGHTHOUSE_BALM_NORTH_B),
    SCENE_EXIT(MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_ENTRANCE_SOUTH,
               MarsLighthouseEntrance,
               MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_BALM_SOUTH),
    SCENE_EXITS(MarsLighthouseHiddenCircle),
    SCENE_EXIT(MARS_LIGHTHOUSE_HIDDEN_CIRCLE_MARS_LIGHTHOUSE_BALM_SOUTH,
               MarsLighthouseBalm,
               MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_HIDDEN_CIRCLE_SOUTH),
    SCENE_EXIT(MARS_LIGHTHOUSE_HIDDEN_CIRCLE_MARS_LIGHTHOUSE_BALM_NORTH_A,
               MarsLighthouseBalm,
               MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_HIDDEN_CIRCLE_NORTH_A),
    SCENE_EXIT(HIDDEN_CIRCLE_SOUTH_TO_NORTHEAST, MarsLighthouseHiddenCircle, HIDDEN_CIRCLE_NORTHEAST_FROM_SOUTH),
    SCENE_EXIT(HIDDEN_CIRCLE_NORTHEAST_TO_SOUTH, MarsLighthouseHiddenCircle, HIDDEN_CIRCLE_SOUTH_FROM_NORTHEAST),
    SCENE_EXIT(MARS_LIGHTHOUSE_HIDDEN_CIRCLE_MARS_LIGHTHOUSE_ENTRANCE,
               MarsLighthouseEntrance,
               MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_HIDDEN_CIRCLE),
    SCENE_EXIT(HIDDEN_CIRCLE_NORTHEAST_TO_MIDDLE, MarsLighthouseHiddenCircle, HIDDEN_CIRCLE_MIDDLE_FROM_NORTHEAST),
    SCENE_EXIT(HIDDEN_CIRCLE_MIDDLE_TO_NORTHEAST, MarsLighthouseHiddenCircle, HIDDEN_CIRCLE_NORTHEAST_FROM_MIDDLE),
    SCENE_EXIT(HIDDEN_CIRCLE_NORTHWEST_TO_MIDDLE_EAST, MarsLighthouseHiddenCircle, HIDDEN_CIRCLE_MIDDLE_FROM_NORTHWEST_EAST),
    SCENE_EXIT(HIDDEN_CIRCLE_MIDDLE_TO_NORTHWEST_EAST, MarsLighthouseHiddenCircle, HIDDEN_CIRCLE_NORTHWEST_FROM_MIDDLE_EAST),
    SCENE_EXIT(HIDDEN_CIRCLE_NORTHWEST_TO_MIDDLE_WEST, MarsLighthouseHiddenCircle, HIDDEN_CIRCLE_MIDDLE_FROM_NORTHWEST_WEST),
    SCENE_EXIT(HIDDEN_CIRCLE_MIDDLE_TO_NORTHWEST_WEST, MarsLighthouseHiddenCircle, HIDDEN_CIRCLE_NORTHWEST_FROM_MIDDLE_WEST),
    SCENE_EXIT(HIDDEN_CIRCLE_MIDDLE_TO_SOUTHEAST, MarsLighthouseHiddenCircle, HIDDEN_CIRCLE_SOUTHEAST_FROM_MIDDLE),
    SCENE_EXIT(HIDDEN_CIRCLE_SOUTHEAST_TO_MIDDLE, MarsLighthouseHiddenCircle, HIDDEN_CIRCLE_MIDDLE_FROM_SOUTHEAST),
    SCENE_EXIT(MARS_LIGHTHOUSE_HIDDEN_CIRCLE_MARS_LIGHTHOUSE_BALM_NORTH_B,
               MarsLighthouseBalm,
               MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_HIDDEN_CIRCLE_NORTH_B),
    SCENE_EXITS(MarsLighthouseDragonFace),
    SCENE_EXIT(MARS_LIGHTHOUSE_DRAGON_FACE_MARS_LIGHTHOUSE_CRACKED_ICE,
               MarsLighthouseCrackedIce,
               MARS_LIGHTHOUSE_CRACKED_ICE_MARS_LIGHTHOUSE_DRAGON_FACE),
    SCENE_EXIT(DRAGON_FACE_SOUTHWEST_TO_SOUTHEAST, MarsLighthouseDragonFace, DRAGON_FACE_SOUTHEAST_FROM_SOUTHWEST),
    SCENE_EXIT(DRAGON_FACE_SOUTHEAST_TO_SOUTHWEST, MarsLighthouseDragonFace, DRAGON_FACE_SOUTHWEST_FROM_SOUTHEAST),
    SCENE_EXIT(DRAGON_FACE_SOUTHWEST_TO_MIDDLE_EAST, MarsLighthouseDragonFace, DRAGON_FACE_MIDDLE_EAST_FROM_SOUTHWEST),
    SCENE_EXIT(DRAGON_FACE_MIDDLE_EAST_TO_SOUTHWEST, MarsLighthouseDragonFace, DRAGON_FACE_SOUTHWEST_FROM_MIDDLE_EAST),
    SCENE_EXIT(MARS_LIGHTHOUSE_DRAGON_FACE_MARS_LIGHTHOUSE_STAR_ROOM_SOUTHEAST,
               MarsLighthouseStarRoom,
               MARS_LIGHTHOUSE_STAR_ROOM_MARS_LIGHTHOUSE_DRAGON_FACE_SOUTHEAST),
    SCENE_EXIT(MARS_LIGHTHOUSE_DRAGON_FACE_MARS_LIGHTHOUSE_BALM,
               MarsLighthouseBalm,
               MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_DRAGON_FACE),
    SCENE_EXIT(MARS_LIGHTHOUSE_DRAGON_FACE_MARS_LIGHTHOUSE_STAR_ROOM_NORTHWEST,
               MarsLighthouseStarRoom,
               MARS_LIGHTHOUSE_STAR_ROOM_MARS_LIGHTHOUSE_DRAGON_FACE_NORTHWEST),
    SCENE_EXIT(MARS_LIGHTHOUSE_DRAGON_FACE_TO_MARS_LIGHTHOUSE_STAR_ROOM_EAST,
               MarsLighthouseStarRoom,
               MARS_LIGHTHOUSE_STAR_ROOM_FROM_MARS_LIGHTHOUSE_DRAGON_FACE_EAST),
    SCENE_EXIT(DRAGON_FACE_MIDDLE_WEST_TO_NORTH, MarsLighthouseDragonFace, DRAGON_FACE_NORTH_FROM_MIDDLE_WEST),
    SCENE_EXIT(DRAGON_FACE_NORTH_TO_MIDDLE_WEST, MarsLighthouseDragonFace, DRAGON_FACE_MIDDLE_WEST_FROM_NORTH),
    SCENE_EXIT(DRAGON_FACE_NORTH_CIRCLE, MarsLighthouseDragonFace, DRAGON_FACE_SOUTH_CIRCLE),
    SCENE_EXIT(DRAGON_FACE_SOUTH_CIRCLE, MarsLighthouseDragonFace, DRAGON_FACE_NORTH_CIRCLE),
    SCENE_EXIT(DRAGON_FACE_MIDDLE_EAST_TO_MIDDLE_WEST, MarsLighthouseDragonFace, DRAGON_FACE_MIDDLE_WEST_FROM_MIDDLE_EAST),
    SCENE_EXIT(DRAGON_FACE_MIDDLE_WEST_TO_MIDDLE_EAST, MarsLighthouseDragonFace, DRAGON_FACE_MIDDLE_EAST_FROM_MIDDLE_WEST),
    SCENE_EXIT(MARS_LIGHTHOUSE_DRAGON_FACE_TO_MARS_LIGHTHOUSE_STAR_ROOM_WEST,
               MarsLighthouseStarRoom,
               MARS_LIGHTHOUSE_STAR_ROOM_FROM_MARS_LIGHTHOUSE_DRAGON_FACE_WEST),
    SCENE_EXITS(MarsLighthouseCrackedIce),
    SCENE_EXIT(MARS_LIGHTHOUSE_CRACKED_ICE_MARS_LIGHTHOUSE_DRAGON_FACE,
               MarsLighthouseDragonFace,
               MARS_LIGHTHOUSE_DRAGON_FACE_MARS_LIGHTHOUSE_CRACKED_ICE),
    SCENE_EXIT(CRACKED_ICE_SOUTHWEST_TO_NORTH, MarsLighthouseCrackedIce, CRACKED_ICE_NORTH_FROM_SOUTHWEST),
    SCENE_EXIT(CRACKED_ICE_NORTH_TO_SOUTHWEST, MarsLighthouseCrackedIce, CRACKED_ICE_SOUTHWEST_FROM_NORTH),
    SCENE_EXIT(CRACKED_ICE_NORTH_TO_NORTHWEST, MarsLighthouseCrackedIce, CRACKED_ICE_NORTHWEST_FROM_NORTH),
    SCENE_EXIT(MARS_LIGHTHOUSE_CRACKED_ICE_MARS_LIGHTHOUSE_STAR_ROOM_SOUTHEAST,
               MarsLighthouseStarRoom,
               MARS_LIGHTHOUSE_STAR_ROOM_MARS_LIGHTHOUSE_CRACKED_ICE_SOUTHEAST),
    SCENE_EXIT(CRACKED_ICE_NORTHWEST_TO_NORTH, MarsLighthouseCrackedIce, CRACKED_ICE_NORTH_FROM_NORTHWEST),
    SCENE_EXIT(MARS_LIGHTHOUSE_CRACKED_ICE_MARS_LIGHTHOUSE_STAR_ROOM_NORTHWEST_A,
               MarsLighthouseStarRoom,
               MARS_LIGHTHOUSE_STAR_ROOM_MARS_LIGHTHOUSE_CRACKED_ICE_NORTHWEST_A),
    SCENE_EXIT(MARS_LIGHTHOUSE_CRACKED_ICE_TO_MARS_LIGHTHOUSE_STAR_ROOM_NORTHWEST_B,
               MarsLighthouseStarRoom,
               MARS_LIGHTHOUSE_STAR_ROOM_FROM_MARS_LIGHTHOUSE_CRACKED_ICE_NORTHWEST_B),
    SCENE_EXITS(MarsLighthouseStarRoom),
    SCENE_EXIT(STAR_ROOM_HALL_TO_CORRIDOR, MarsLighthouseStarRoom, STAR_ROOM_CORRIDOR_FROM_HALL),
    SCENE_EXIT(STAR_ROOM_CORRIDOR_TO_HALL, MarsLighthouseStarRoom, STAR_ROOM_HALL_FROM_CORRIDOR),
    SCENE_EXIT(STAR_ROOM_CORRIDOR_TO_SMALL_ROOM, MarsLighthouseStarRoom, STAR_ROOM_SMALL_ROOM_FROM_CORRIDOR),
    SCENE_EXIT(STAR_ROOM_SMALL_ROOM_TO_CORRIDOR, MarsLighthouseStarRoom, STAR_ROOM_CORRIDOR_FROM_SMALL_ROOM),
    SCENE_EXIT(MARS_LIGHTHOUSE_STAR_ROOM_MARS_LIGHTHOUSE_CRACKED_ICE_SOUTHEAST,
               MarsLighthouseCrackedIce,
               MARS_LIGHTHOUSE_CRACKED_ICE_MARS_LIGHTHOUSE_STAR_ROOM_SOUTHEAST),
    SCENE_EXIT(MARS_LIGHTHOUSE_STAR_ROOM_MARS_LIGHTHOUSE_DRAGON_FACE_SOUTHEAST,
               MarsLighthouseDragonFace,
               MARS_LIGHTHOUSE_DRAGON_FACE_MARS_LIGHTHOUSE_STAR_ROOM_SOUTHEAST),
    SCENE_EXIT(MARS_LIGHTHOUSE_STAR_ROOM_MARS_LIGHTHOUSE_CRACKED_ICE_NORTHWEST_A,
               MarsLighthouseCrackedIce,
               MARS_LIGHTHOUSE_CRACKED_ICE_MARS_LIGHTHOUSE_STAR_ROOM_NORTHWEST_A),
    SCENE_EXIT(MARS_LIGHTHOUSE_STAR_ROOM_MARS_LIGHTHOUSE_DRAGON_FACE_NORTHWEST,
               MarsLighthouseDragonFace,
               MARS_LIGHTHOUSE_DRAGON_FACE_MARS_LIGHTHOUSE_STAR_ROOM_NORTHWEST),
    SCENE_EXITS_END,
};

Sint32 MarsLighthouseEntranceIceConeScript[] = {
    SC_ANIMATION(ICE_CONE_STANDING),
    SC_END,
};

static ACTOR_PLACE MarsLighthouseEntranceEmptyPlacements[] = {
    {SCENE_TABLE_END},
};

static ACTOR_PLACE MarsLighthouseOutsidePlacements[] = {
    ACTOR_PLACEMENT(SPRITE_DRAGON_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        232, 0, 280, FACING_EAST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_DRAGON_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        296, 0, 280, FACING_WEST, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};
// clang-format on

static ACTOR_PLACE MarsLighthouseIceShaftPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_STAKE,
                    CONDITION_ALWAYS,
                    MarsLighthouseEntranceIceConeScript,
                    0,
                    0,
                    0,
                    FACING_SOUTH,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_STAKE,
                    CONDITION_ALWAYS,
                    MarsLighthouseEntranceIceConeScript,
                    136,
                    0,
                    424,
                    FACING_SOUTH,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_MARKER,
                    FLAG_AREA_TEMP(0x20),
                    MOVEMENT_TYPE_STAND,
                    648,
                    0,
                    376,
                    FACING_SOUTH,
                    TALK_FACING_KEEP,
                    0),
#if !FUGUE_NEW_POSITION
    ACTOR_PLACEMENT(SPRITE_MARS_DJINNI,
                    FLAG_DJINNI(DJINNI_FUGUE),
                    MOVEMENT_TYPE_STAND,
                    664,
                    0,
                    424,
                    FACING_SOUTH,
                    TALK_FACING_PARTY,
                    0),
#else
    ACTOR_PLACEMENT(SPRITE_MARS_DJINNI,
                    FLAG_DJINNI(DJINNI_FUGUE),
                    MOVEMENT_TYPE_STAND,
                    728,
                    0,
                    408,
                    FACING_NORTHWEST,
                    TALK_FACING_PARTY,
                    0),
#endif
    {SCENE_TABLE_END},
};

// clang-format off
static ACTOR_PLACE MarsLighthouseEntrancePlacements[] = {
    ACTOR_PLACEMENT(SPRITE_DRAGON_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        56, 0, 120, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_DRAGON_HEAD, CONDITION_ALWAYS,
        MarsLighthouseEntranceWestFlameThrowerRoute,
        104, 0, 112, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_DRAGON_HEAD, CONDITION_ALWAYS,
        MarsLighthouseEntranceEastFlameThrowerRoute,
        280, 0, 112, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_DRAGON_HEAD, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        328, 0, 112, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_DRAGON_HEAD, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        72, 0, 112, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_MARS_TORCH, CONDITION_ALWAYS, (Sint32)MarsLighthouseEntranceTorchScript,
        88, 0, 680, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_MARS_TORCH, CONDITION_ALWAYS, (Sint32)MarsLighthouseEntranceTorchScript,
        552, 0, 680, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_MARS_TORCH_LIT, CONDITION_ALWAYS,
        (Sint32)MarsLighthouseEntranceTorchScript,
        88, 0, 728, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MarsLighthouseEntranceIceConeScript,
        0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MarsLighthouseEntranceIceConeScript,
        552, 0, 776, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_ICE_CRACK, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
        840, 0, 672, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_MARS_TORCH, CONDITION_ALWAYS, (Sint32)MarsLighthouseEntranceTorchScript,
        88, 0, 728, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_ICE_CRACK, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
        480, 0, 704, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_SPARKLE, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
        0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_FIREBALL, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
        0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};
// clang-format on

// clang-format off
static ACTOR_PLACE MarsLighthouseBalmPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_DRAGON_HEAD, CONDITION_ALWAYS, MarsLighthouseBalmFlameThrowerRoute,
        840, 0, 528, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_MARS_TORCH, CONDITION_ALWAYS, (Sint32)MarsLighthouseEntranceTorchScript,
        872, 0, 568, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_DRAGON_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        200, 0, 792, FACING_EAST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_DRAGON_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        264, 0, 792, FACING_WEST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MarsLighthouseEntranceIceConeScript,
        840, 0, 680, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MarsLighthouseEntranceIceConeScript,
        904, 0, 744, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MarsLighthouseEntranceIceConeScript,
        840, 0, 808, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MarsLighthouseEntranceIceConeScript,
        936, 0, 824, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MarsLighthouseEntranceIceConeScript,
        904, 0, 872, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_MERCURY_DJINNI, FLAG_DJINNI(DJINNI_BALM), MOVEMENT_TYPE_STAND,
        88, 0, 904, FACING_SOUTH, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_SPARKLE, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
        0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_SPARKLE, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
        0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_FIREBALL, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
        0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_FIREBALL, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
        0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};
// clang-format on

// clang-format off
static ACTOR_PLACE MarsLighthouseHiddenCirclePlacements[] = {
    ACTOR_PLACEMENT(SPRITE_MARS_TORCH_LIT, CONDITION_ALWAYS,
        (Sint32)MarsLighthouseEntranceTorchScript,
        72, 0, 632, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_MARS_TORCH, CONDITION_ALWAYS, (Sint32)MarsLighthouseEntranceTorchScript,
        72, 0, 680, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_MARS_TORCH_LIT, CONDITION_ALWAYS,
        (Sint32)MarsLighthouseEntranceTorchScript,
        904, 0, 120, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_MARS_TORCH, CONDITION_ALWAYS, (Sint32)MarsLighthouseEntranceTorchScript,
        856, 0, 120, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_ICE_CRACK, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
        240, 0, 688, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_SPARKLE, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
        0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_FIREBALL, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
        0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};
// clang-format on

// clang-format off
static ACTOR_PLACE MarsLighthouseDragonFacePlacements[] = {
    ACTOR_PLACEMENT(SPRITE_DRAGON_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        72, 0, 696, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_DRAGON_HEAD, CONDITION_ALWAYS,
        MarsLighthouseDragonFaceWestFlameThrowerRoute,
        120, 0, 688, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_MARS_TORCH, CONDITION_ALWAYS, (Sint32)MarsLighthouseEntranceTorchScript,
        88, 0, 728, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_DRAGON_HEAD, CONDITION_ALWAYS,
        MarsLighthouseDragonFaceEastFlameThrowerRoute,
        792, 0, 128, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_MARS_TORCH, CONDITION_ALWAYS, (Sint32)MarsLighthouseEntranceTorchScript,
        56, 0, 168, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MarsLighthouseEntranceIceConeScript,
        200, 0, 168, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MarsLighthouseEntranceIceConeScript,
        328, 0, 184, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MarsLighthouseEntranceIceConeScript,
        360, 0, 152, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MarsLighthouseEntranceIceConeScript,
        424, 0, 152, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MarsLighthouseEntranceIceConeScript,
        664, 0, 152, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MarsLighthouseEntranceIceConeScript,
        760, 0, 152, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_SPARKLE, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
        0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_FIREBALL, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
        0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};
// clang-format on

// clang-format off
static ACTOR_PLACE MarsLighthouseCrackedIcePlacements[] = {
    ACTOR_PLACEMENT(SPRITE_DRAGON_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        88, 0, 152, FACING_EAST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_DRAGON_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        152, 0, 152, FACING_WEST, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

static CUE MarsLighthouseEntranceEmptyCues[] = {
    {CUE_TABLE_END},
};

static CUE MarsLighthouseOutsideCues[] = {
    {CUE_EXIT, MARS_LIGHTHOUSE_OUTSIDE_WORLD_MAP, CONDITION_ALWAYS, MARS_LIGHTHOUSE_OUTSIDE_WORLD_MAP},
    {CUE_EXIT, MARS_LIGHTHOUSE_OUTSIDE_MARS_LIGHTHOUSE_ENTRANCE, CONDITION_ALWAYS, MARS_LIGHTHOUSE_OUTSIDE_MARS_LIGHTHOUSE_ENTRANCE},
    {CUE_TABLE_END},
};
// clang-format on

static CUE MarsLighthouseIceShaftCues[] = {
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     MARS_LIGHTHOUSE_ICE_SHAFT_MARS_LIGHTHOUSE_ENTRANCE_WEST, CONDITION_ALWAYS,
     MARS_LIGHTHOUSE_ICE_SHAFT_MARS_LIGHTHOUSE_ENTRANCE_WEST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     MARS_LIGHTHOUSE_ICE_SHAFT_MARS_LIGHTHOUSE_HALL, CONDITION_ALWAYS,
     MARS_LIGHTHOUSE_ICE_SHAFT_MARS_LIGHTHOUSE_HALL},
    {CUE_EXIT | EXIT_STYLE_HIDDEN_LAYER,
     ICE_SHAFT_EAST_TO_NORTHWEST, CONDITION_ALWAYS,
     ICE_SHAFT_EAST_TO_NORTHWEST},
    {CUE_EXIT,
     ICE_SHAFT_NORTHWEST_TO_EAST, CONDITION_ALWAYS,
     ICE_SHAFT_NORTHWEST_TO_EAST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     MARS_LIGHTHOUSE_ICE_SHAFT_MARS_LIGHTHOUSE_BALM_WEST, CONDITION_ALWAYS,
     MARS_LIGHTHOUSE_ICE_SHAFT_MARS_LIGHTHOUSE_BALM_WEST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     MARS_LIGHTHOUSE_ICE_SHAFT_MARS_LIGHTHOUSE_BALM_EAST, CONDITION_ALWAYS,
     MARS_LIGHTHOUSE_ICE_SHAFT_MARS_LIGHTHOUSE_BALM_EAST},
    {CUE_EXIT | EXIT_STYLE_HIDDEN_LAYER,
     ICE_SHAFT_WEST_TO_NORTHWEST, CONDITION_ALWAYS,
     ICE_SHAFT_WEST_TO_NORTHWEST},
    {CUE_EXIT,
     ICE_SHAFT_NORTHWEST_TO_WEST, CONDITION_ALWAYS,
     ICE_SHAFT_NORTHWEST_TO_WEST},
    {CUE_EXIT | EXIT_STYLE_HIDDEN_LAYER,
     ICE_SHAFT_EAST_TO_NORTHEAST, CONDITION_ALWAYS,
     ICE_SHAFT_EAST_TO_NORTHEAST},
    {CUE_EXIT,
     ICE_SHAFT_NORTHEAST_TO_EAST, CONDITION_ALWAYS,
     ICE_SHAFT_NORTHEAST_TO_EAST},
    // Unused: no metatile of the map carries exits 11 to 16, and SceneExits has
    // no row for them.
    {CUE_EXIT, 11, CONDITION_ALWAYS, 11},
    {CUE_EXIT, 12, CONDITION_ALWAYS, 12},
    {CUE_EXIT, 13, CONDITION_ALWAYS, 13},
    {CUE_EXIT, 14, CONDITION_ALWAYS, 14},
    {CUE_EXIT, 15, CONDITION_ALWAYS, 15},
    {CUE_EXIT, 16, CONDITION_ALWAYS, 16},
    {TALK_CUE_FACING(FACING_WEST),
     ACTOR_FUGUE, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseEntranceFightFugue)},
    {TALK_CUE_FACING(FACING_NORTH),
     ACTOR_FUGUE, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseEntranceFightFugue)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     ACTOR_ICE_SHAFT_ICE_CONE_A, FLAG_SCENE_TEMP(0x00),
     SCRIPT_REF(scMarsLighthouseEntranceStartPoundIceCone)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     ACTOR_ICE_SHAFT_ICE_CONE_B, FLAG_SCENE_TEMP(0x01),
     SCRIPT_REF(scMarsLighthouseEntranceStartPoundIceCone)},
    {PSYNERGY_ON_ACTOR(ABILITY_GRIND),
     ACTOR_ICE_SHAFT, FLAG_ICE_SHAFT_GROUND,
     SCRIPT_REF(scMarsLighthouseEntranceGrindIce)},
    {CUE_TALK,
     ACTOR_ICE_SHAFT, FLAG_ICE_SHAFT_GROUND,
     SCRIPT_REF(scMarsLighthouseEntranceCheckIce)},
    {CUE_TABLE_END},
};

static CUE MarsLighthouseEntranceCues[] = {
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_ICE_SHAFT_WEST, CONDITION_ALWAYS,
     MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_ICE_SHAFT_WEST},
    {CUE_EXIT,
     MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_OUTSIDE, CONDITION_ALWAYS,
     MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_OUTSIDE},
    {CUE_EXIT | EXIT_STYLE_HIDDEN_LAYER,
     MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_BALM_NORTH, CONDITION_ALWAYS,
     MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_BALM_NORTH},
    {CUE_EXIT | EXIT_STYLE_HIDDEN_LAYER,
     MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_BALM_NORTHEAST, CONDITION_ALWAYS,
     MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_BALM_NORTHEAST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_HIDDEN_CIRCLE, CONDITION_ALWAYS,
     MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_HIDDEN_CIRCLE},
    {CUE_EXIT | EXIT_STYLE_HIDDEN_LAYER,
     ENTRANCE_SOUTHWEST_TO_SOUTHEAST_WEST, CONDITION_ALWAYS,
     ENTRANCE_SOUTHWEST_TO_SOUTHEAST_WEST},
    {CUE_EXIT,
     ENTRANCE_SOUTHEAST_TO_SOUTHWEST_WEST, CONDITION_ALWAYS,
     ENTRANCE_SOUTHEAST_TO_SOUTHWEST_WEST},
    {CUE_EXIT,
     ENTRANCE_SOUTHWEST_TO_SOUTHEAST_EAST, CONDITION_ALWAYS,
     ENTRANCE_SOUTHWEST_TO_SOUTHEAST_EAST},
    {CUE_EXIT,
     ENTRANCE_SOUTHEAST_TO_SOUTHWEST_EAST, CONDITION_ALWAYS,
     ENTRANCE_SOUTHEAST_TO_SOUTHWEST_EAST},
    {CUE_EXIT,
     ENTRANCE_SOUTHEAST_TO_NORTH, CONDITION_ALWAYS,
     ENTRANCE_SOUTHEAST_TO_NORTH},
    {CUE_EXIT,
     ENTRANCE_NORTH_TO_SOUTHEAST, CONDITION_ALWAYS,
     ENTRANCE_NORTH_TO_SOUTHEAST},
    {CUE_EXIT | EXIT_STYLE_HIDDEN_LAYER,
     ENTRANCE_NORTH_TO_FLAME_CHAMBER_WEST, CONDITION_ALWAYS,
     ENTRANCE_NORTH_TO_FLAME_CHAMBER_WEST},
    {CUE_EXIT,
     ENTRANCE_FLAME_CHAMBER_TO_NORTH_WEST, CONDITION_ALWAYS,
     ENTRANCE_FLAME_CHAMBER_TO_NORTH_WEST},
    {CUE_EXIT | EXIT_STYLE_HIDDEN_LAYER,
     ENTRANCE_NORTH_TO_FLAME_CHAMBER_EAST, CONDITION_ALWAYS,
     ENTRANCE_NORTH_TO_FLAME_CHAMBER_EAST},
    {CUE_EXIT,
     ENTRANCE_FLAME_CHAMBER_TO_NORTH_EAST, CONDITION_ALWAYS,
     ENTRANCE_FLAME_CHAMBER_TO_NORTH_EAST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_BALM_SOUTH, CONDITION_ALWAYS,
     MARS_LIGHTHOUSE_ENTRANCE_MARS_LIGHTHOUSE_BALM_SOUTH},
    {CUE_STEP,
     STEP_CUE_FLAME_HIT, CONDITION_ALWAYS,
     SCRIPT_REF(fdLeaderKnockBack)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     ACTOR_ENTRANCE_ICE_CONE_A, FLAG_SCENE_TEMP(0x02),
     SCRIPT_REF(scMarsLighthouseEntranceStartPoundIceCone)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     ACTOR_ENTRANCE_ICE_CONE_B, FLAG_SCENE_TEMP(0x03),
     SCRIPT_REF(scMarsLighthouseEntranceStartPoundIceCone)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_TELEPORT, PSYNERGY_PHASE_AFTER_CAST),
     ENTRANCE_SOUTH_CIRCLE, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseEntranceTeleportFromSouthCircle)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_TELEPORT, PSYNERGY_PHASE_AFTER_CAST),
     ENTRANCE_NORTH_CIRCLE, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseEntranceTeleportFromNorthCircle)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_PUSHED_STATUE, FLAG_ENTRANCE_STATUE_BLOCKS_FLAMES,
     SCRIPT_REF(scMarsLighthouseEntrancePushStatueIntoFlames)},
    {CUE_PUSHED,
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseEntrancePushStatueIntoFlames)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_CRACKED_ICE_WALL, IF_FLAG_SET(FLAG_ENTRANCE_SHEET_CRACKED),
     SCRIPT_REF(scMarsLighthouseEntranceBurstIceSheet)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_BIG_ICE_SHEET, IF_FLAG_SET(FLAG_ENTRANCE_SECOND_SHEET_SHOWN),
     SCRIPT_REF(MarsLighthouseEntranceBurstSecondIceSheet)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_BLAZE, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_LIT_TORCH, CONDITION_ALWAYS,
     0},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_BLAZE, PSYNERGY_PHASE_HITS),
     ACTOR_ENTRANCE_TORCH_A, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseEntranceBlazeTorch)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_BLAZE, PSYNERGY_PHASE_AFTER_END),
     ACTOR_ENTRANCE_TORCH_A, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseEntranceWatchFireballCrackIce)},
    {CUE_TALK,
     ACTOR_TELEPORT_LAPIS_CHEST, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseEntranceBlockRetreatAtChest)},
    {CUE_TABLE_END},
};

static CUE MarsLighthouseBalmCues[] = {
    {CUE_EXIT,
     MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_HIDDEN_CIRCLE_SOUTH, CONDITION_ALWAYS,
     MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_HIDDEN_CIRCLE_SOUTH},
    {CUE_EXIT,
     MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_HIDDEN_CIRCLE_NORTH_A, CONDITION_ALWAYS,
     MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_HIDDEN_CIRCLE_NORTH_A},
    {CUE_EXIT,
     MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_ENTRANCE_NORTH, CONDITION_ALWAYS,
     MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_ENTRANCE_NORTH},
    {CUE_EXIT,
     MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_ENTRANCE_NORTHEAST, CONDITION_ALWAYS,
     MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_ENTRANCE_NORTHEAST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_ICE_SHAFT_WEST, CONDITION_ALWAYS,
     MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_ICE_SHAFT_WEST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_ICE_SHAFT_EAST, CONDITION_ALWAYS,
     MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_ICE_SHAFT_EAST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_DRAGON_FACE, CONDITION_ALWAYS,
     MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_DRAGON_FACE},
    {CUE_EXIT | EXIT_STYLE_HIDDEN_LAYER,
     BALM_SOUTHWEST_TO_CORRIDOR, CONDITION_ALWAYS,
     BALM_SOUTHWEST_TO_CORRIDOR},
    {CUE_EXIT,
     BALM_CORRIDOR_TO_SOUTHWEST, CONDITION_ALWAYS,
     BALM_CORRIDOR_TO_SOUTHWEST},
    {CUE_EXIT | EXIT_STYLE_HIDDEN_LAYER,
     BALM_EAST_HALL_TO_CORRIDOR, CONDITION_ALWAYS,
     BALM_EAST_HALL_TO_CORRIDOR},
    {CUE_EXIT,
     BALM_CORRIDOR_TO_EAST_HALL, CONDITION_ALWAYS,
     BALM_CORRIDOR_TO_EAST_HALL},
    // Unused: no metatile of the map carries exit 12, 13 or 15, and SceneExits
    // has no row for them.
    {CUE_EXIT, 12, CONDITION_ALWAYS, 12},
    {CUE_EXIT, 13, CONDITION_ALWAYS, 13},
    {CUE_EXIT, 15, CONDITION_ALWAYS, 15},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_ENTRANCE_SOUTH, CONDITION_ALWAYS,
     MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_ENTRANCE_SOUTH},
    {CUE_STEP,
     METATILE_BEHAVIOR_BLACK_ICE, CONDITION_ALWAYS,
     SCRIPT_REF(fdLeaderSlideOnIce)},
    {CUE_STEP,
     STEP_CUE_FIREBALL_HIT, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseEntranceRideFireball)},
    {CUE_TALK,
     ACTOR_BALM, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseEntranceFightBalm)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_ACTS),
     ACTOR_BALM_WEST_STATUE, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseEntranceSlideStatueOnIce)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_BALM_EAST_STATUE, CONDITION_ALWAYS,
     0},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     ACTOR_BALM_ICE_CONE_A, FLAG_SCENE_TEMP(0x04),
     SCRIPT_REF(scMarsLighthouseEntranceStartPoundIceCone)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     ACTOR_BALM_ICE_CONE_B, FLAG_SCENE_TEMP(0x05),
     SCRIPT_REF(scMarsLighthouseEntranceStartPoundIceCone)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     ACTOR_BALM_ICE_CONE_C, FLAG_SCENE_TEMP(0x06),
     SCRIPT_REF(scMarsLighthouseEntranceStartPoundIceCone)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     ACTOR_BALM_ICE_CONE_D, FLAG_SCENE_TEMP(0x07),
     SCRIPT_REF(scMarsLighthouseEntranceStartPoundIceCone)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     ACTOR_BALM_ICE_CONE_E, FLAG_SCENE_TEMP(0x08),
     SCRIPT_REF(scMarsLighthouseEntranceStartPoundIceCone)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_TELEPORT, PSYNERGY_PHASE_AFTER_CAST),
     MARS_LIGHTHOUSE_BALM_MARS_LIGHTHOUSE_HIDDEN_CIRCLE_NORTH_B, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseEntranceTeleportFromBalm)},
    {CUE_TABLE_END},
};

static CUE MarsLighthouseHiddenCircleCues[] = {
    {CUE_EXIT | EXIT_STYLE_HIDDEN_LAYER,
     MARS_LIGHTHOUSE_HIDDEN_CIRCLE_MARS_LIGHTHOUSE_BALM_SOUTH, CONDITION_ALWAYS,
     MARS_LIGHTHOUSE_HIDDEN_CIRCLE_MARS_LIGHTHOUSE_BALM_SOUTH},
    {CUE_EXIT | EXIT_STYLE_HIDDEN_LAYER,
     MARS_LIGHTHOUSE_HIDDEN_CIRCLE_MARS_LIGHTHOUSE_BALM_NORTH_A, CONDITION_ALWAYS,
     MARS_LIGHTHOUSE_HIDDEN_CIRCLE_MARS_LIGHTHOUSE_BALM_NORTH_A},
    {CUE_EXIT | EXIT_STYLE_HIDDEN_LAYER,
     HIDDEN_CIRCLE_SOUTH_TO_NORTHEAST, CONDITION_ALWAYS,
     HIDDEN_CIRCLE_SOUTH_TO_NORTHEAST},
    {CUE_EXIT,
     HIDDEN_CIRCLE_NORTHEAST_TO_SOUTH, CONDITION_ALWAYS,
     HIDDEN_CIRCLE_NORTHEAST_TO_SOUTH},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     MARS_LIGHTHOUSE_HIDDEN_CIRCLE_MARS_LIGHTHOUSE_ENTRANCE, CONDITION_ALWAYS,
     MARS_LIGHTHOUSE_HIDDEN_CIRCLE_MARS_LIGHTHOUSE_ENTRANCE},
    {CUE_EXIT,
     HIDDEN_CIRCLE_NORTHEAST_TO_MIDDLE, CONDITION_ALWAYS,
     HIDDEN_CIRCLE_NORTHEAST_TO_MIDDLE},
    {CUE_EXIT | EXIT_STYLE_HIDDEN_LAYER,
     HIDDEN_CIRCLE_MIDDLE_TO_NORTHEAST, CONDITION_ALWAYS,
     HIDDEN_CIRCLE_MIDDLE_TO_NORTHEAST},
    {CUE_EXIT,
     HIDDEN_CIRCLE_NORTHWEST_TO_MIDDLE_EAST, CONDITION_ALWAYS,
     HIDDEN_CIRCLE_NORTHWEST_TO_MIDDLE_EAST},
    {CUE_EXIT | EXIT_STYLE_HIDDEN_LAYER,
     HIDDEN_CIRCLE_MIDDLE_TO_NORTHWEST_EAST, CONDITION_ALWAYS,
     HIDDEN_CIRCLE_MIDDLE_TO_NORTHWEST_EAST},
    {CUE_EXIT,
     HIDDEN_CIRCLE_NORTHWEST_TO_MIDDLE_WEST, CONDITION_ALWAYS,
     HIDDEN_CIRCLE_NORTHWEST_TO_MIDDLE_WEST},
    {CUE_EXIT | EXIT_STYLE_HIDDEN_LAYER,
     HIDDEN_CIRCLE_MIDDLE_TO_NORTHWEST_WEST, CONDITION_ALWAYS,
     HIDDEN_CIRCLE_MIDDLE_TO_NORTHWEST_WEST},
    {CUE_EXIT,
     HIDDEN_CIRCLE_MIDDLE_TO_SOUTHEAST, CONDITION_ALWAYS,
     HIDDEN_CIRCLE_MIDDLE_TO_SOUTHEAST},
    {CUE_EXIT,
     HIDDEN_CIRCLE_SOUTHEAST_TO_MIDDLE, CONDITION_ALWAYS,
     HIDDEN_CIRCLE_SOUTHEAST_TO_MIDDLE},
    {CUE_STEP,
     METATILE_BEHAVIOR_BLACK_ICE, CONDITION_ALWAYS,
     SCRIPT_REF(fdLeaderSlideOnIce)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_BLAZE, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_WEST_LIT_TORCH, CONDITION_ALWAYS,
     0},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_BLAZE, PSYNERGY_PHASE_HITS),
     ACTOR_WEST_TORCH, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseEntranceBlazeHiddenCircleWestTorch)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_BLAZE, PSYNERGY_PHASE_AFTER_END),
     ACTOR_WEST_TORCH, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseEntranceWatchFireballCrackHiddenCircleIce)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_BLAZE, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_EAST_LIT_TORCH, CONDITION_ALWAYS,
     0},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_BLAZE, PSYNERGY_PHASE_HITS),
     ACTOR_EAST_TORCH, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseEntranceBlazeHiddenCircleEastTorch)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_BLAZE, PSYNERGY_PHASE_AFTER_END),
     ACTOR_EAST_TORCH, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseEntranceWatchFireballMeltIce)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_CRACKED_ICE_WALL, IF_FLAG_SET(FLAG_HIDDEN_CIRCLE_SHEET_SHOWN),
     SCRIPT_REF(MarsLighthouseEntranceBurstHiddenCircleIceSheet)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_TELEPORT, PSYNERGY_PHASE_AFTER_CAST),
     MARS_LIGHTHOUSE_HIDDEN_CIRCLE_MARS_LIGHTHOUSE_BALM_NORTH_B, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseEntranceTeleportFromHiddenCircle)},
    {PSYNERGY_ANYWHERE(ABILITY_REVEAL, PSYNERGY_PHASE_ACTS),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseEntranceRevealTeleportCircle)},
    {PSYNERGY_ANYWHERE(ABILITY_REVEAL, PSYNERGY_PHASE_FADES),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseEntranceHideTeleportCircle)},
    {CUE_TABLE_END},
};

static CUE MarsLighthouseDragonFaceCues[] = {
    {CUE_EXIT,
     MARS_LIGHTHOUSE_DRAGON_FACE_MARS_LIGHTHOUSE_CRACKED_ICE, CONDITION_ALWAYS,
     MARS_LIGHTHOUSE_DRAGON_FACE_MARS_LIGHTHOUSE_CRACKED_ICE},
    {CUE_EXIT,
     DRAGON_FACE_SOUTHWEST_TO_SOUTHEAST, CONDITION_ALWAYS,
     DRAGON_FACE_SOUTHWEST_TO_SOUTHEAST},
    {CUE_EXIT | EXIT_STYLE_HIDDEN_LAYER,
     DRAGON_FACE_SOUTHEAST_TO_SOUTHWEST, CONDITION_ALWAYS,
     DRAGON_FACE_SOUTHEAST_TO_SOUTHWEST},
    {CUE_EXIT,
     DRAGON_FACE_SOUTHWEST_TO_MIDDLE_EAST, CONDITION_ALWAYS,
     DRAGON_FACE_SOUTHWEST_TO_MIDDLE_EAST},
    {CUE_EXIT | EXIT_STYLE_HIDDEN_LAYER,
     DRAGON_FACE_MIDDLE_EAST_TO_SOUTHWEST, CONDITION_ALWAYS,
     DRAGON_FACE_MIDDLE_EAST_TO_SOUTHWEST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     MARS_LIGHTHOUSE_DRAGON_FACE_MARS_LIGHTHOUSE_STAR_ROOM_SOUTHEAST, CONDITION_ALWAYS,
     MARS_LIGHTHOUSE_DRAGON_FACE_MARS_LIGHTHOUSE_STAR_ROOM_SOUTHEAST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     MARS_LIGHTHOUSE_DRAGON_FACE_MARS_LIGHTHOUSE_BALM, CONDITION_ALWAYS,
     MARS_LIGHTHOUSE_DRAGON_FACE_MARS_LIGHTHOUSE_BALM},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     MARS_LIGHTHOUSE_DRAGON_FACE_MARS_LIGHTHOUSE_STAR_ROOM_NORTHWEST, CONDITION_ALWAYS,
     MARS_LIGHTHOUSE_DRAGON_FACE_MARS_LIGHTHOUSE_STAR_ROOM_NORTHWEST},
    {CUE_EXIT,
     DRAGON_FACE_MIDDLE_WEST_TO_NORTH, CONDITION_ALWAYS,
     DRAGON_FACE_MIDDLE_WEST_TO_NORTH},
    {CUE_EXIT | EXIT_STYLE_HIDDEN_LAYER,
     DRAGON_FACE_NORTH_TO_MIDDLE_WEST, CONDITION_ALWAYS,
     DRAGON_FACE_NORTH_TO_MIDDLE_WEST},
    {CUE_EXIT,
     DRAGON_FACE_MIDDLE_EAST_TO_MIDDLE_WEST, CONDITION_ALWAYS,
     DRAGON_FACE_MIDDLE_EAST_TO_MIDDLE_WEST},
    {CUE_EXIT | EXIT_STYLE_HIDDEN_LAYER,
     DRAGON_FACE_MIDDLE_WEST_TO_MIDDLE_EAST, CONDITION_ALWAYS,
     DRAGON_FACE_MIDDLE_WEST_TO_MIDDLE_EAST},
    {CUE_STEP,
     MARS_LIGHTHOUSE_DRAGON_FACE_TO_MARS_LIGHTHOUSE_STAR_ROOM_EAST, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseEntranceFallIntoHole)},
    {CUE_STEP,
     MARS_LIGHTHOUSE_DRAGON_FACE_TO_MARS_LIGHTHOUSE_STAR_ROOM_WEST, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseEntranceFallIntoHole)},
    {CUE_STEP,
     METATILE_BEHAVIOR_WAKE_DRAGON_FACE, FLAG_DRAGON_FACE_AWAKE,
     SCRIPT_REF(scMarsLighthouseEntranceWakeDragonFace)},
    {CUE_STEP,
     METATILE_BEHAVIOR_BLACK_ICE, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseEntranceSlideFromEdge)},
    {CUE_STEP,
     STEP_CUE_FIREBALL_HIT, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseEntranceRideFireball)},
    {CUE_STEP,
     DRAGON_FACE_SOUTH_CIRCLE, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseEntranceRideFireballIfHit)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     ACTOR_DRAGON_FACE_ICE_CONE_A, FLAG_SCENE_TEMP(0x10),
     SCRIPT_REF(scMarsLighthouseEntranceStartPoundIceCone)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     ACTOR_DRAGON_FACE_ICE_CONE_B, FLAG_SCENE_TEMP(0x11),
     SCRIPT_REF(scMarsLighthouseEntranceStartPoundIceCone)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     ACTOR_DRAGON_FACE_ICE_CONE_C, FLAG_SCENE_TEMP(0x12),
     SCRIPT_REF(scMarsLighthouseEntranceStartPoundIceCone)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     ACTOR_DRAGON_FACE_ICE_CONE_D, FLAG_SCENE_TEMP(0x13),
     SCRIPT_REF(scMarsLighthouseEntranceStartPoundIceCone)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     ACTOR_DRAGON_FACE_ICE_CONE_E, FLAG_SCENE_TEMP(0x14),
     SCRIPT_REF(scMarsLighthouseEntranceStartPoundIceCone)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     ACTOR_DRAGON_FACE_ICE_CONE_F, FLAG_SCENE_TEMP(0x15),
     SCRIPT_REF(scMarsLighthouseEntranceStartPoundIceCone)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_TELEPORT, PSYNERGY_PHASE_AFTER_CAST),
     DRAGON_FACE_NORTH_CIRCLE, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseEntranceTeleportFromDragonFaceNorth)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_TELEPORT, PSYNERGY_PHASE_AFTER_CAST),
     DRAGON_FACE_SOUTH_CIRCLE, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseEntranceTeleportFromDragonFaceSouth)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_PUSHED_STATUE, FLAG_DRAGON_FACE_STATUE_BLOCKS_FLAMES,
     SCRIPT_REF(scMarsLighthouseEntrancePushStatueIntoDragonFaceFlames)},
    {CUE_TABLE_END},
};

static CUE MarsLighthouseCrackedIceCues[] = {
    {CUE_EXIT | EXIT_STYLE_HIDDEN_LAYER,
     MARS_LIGHTHOUSE_CRACKED_ICE_MARS_LIGHTHOUSE_DRAGON_FACE, CONDITION_ALWAYS,
     MARS_LIGHTHOUSE_CRACKED_ICE_MARS_LIGHTHOUSE_DRAGON_FACE},
    {CUE_EXIT,
     CRACKED_ICE_SOUTHWEST_TO_NORTH, CONDITION_ALWAYS,
     CRACKED_ICE_SOUTHWEST_TO_NORTH},
    {CUE_EXIT | EXIT_STYLE_HIDDEN_LAYER,
     CRACKED_ICE_NORTH_TO_SOUTHWEST, CONDITION_ALWAYS,
     CRACKED_ICE_NORTH_TO_SOUTHWEST},
    {CUE_EXIT | EXIT_STYLE_HIDDEN_LAYER,
     CRACKED_ICE_NORTH_TO_NORTHWEST, CONDITION_ALWAYS,
     CRACKED_ICE_NORTH_TO_NORTHWEST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     MARS_LIGHTHOUSE_CRACKED_ICE_MARS_LIGHTHOUSE_STAR_ROOM_SOUTHEAST, CONDITION_ALWAYS,
     MARS_LIGHTHOUSE_CRACKED_ICE_MARS_LIGHTHOUSE_STAR_ROOM_SOUTHEAST},
    {CUE_EXIT,
     CRACKED_ICE_NORTHWEST_TO_NORTH, CONDITION_ALWAYS,
     CRACKED_ICE_NORTHWEST_TO_NORTH},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     MARS_LIGHTHOUSE_CRACKED_ICE_MARS_LIGHTHOUSE_STAR_ROOM_NORTHWEST_A, CONDITION_ALWAYS,
     MARS_LIGHTHOUSE_CRACKED_ICE_MARS_LIGHTHOUSE_STAR_ROOM_NORTHWEST_A},
    // Unused: no metatile of the map carries exits 8 to 16, and SceneExits has
    // a row only for exit 11, which the fall through a cracked tile takes.
    {CUE_EXIT, 8, CONDITION_ALWAYS, 8},
    {CUE_EXIT, 9, CONDITION_ALWAYS, 9},
    {CUE_EXIT, 10, CONDITION_ALWAYS, 10},
    {CUE_EXIT,
     MARS_LIGHTHOUSE_CRACKED_ICE_TO_MARS_LIGHTHOUSE_STAR_ROOM_NORTHWEST_B, CONDITION_ALWAYS,
     MARS_LIGHTHOUSE_CRACKED_ICE_TO_MARS_LIGHTHOUSE_STAR_ROOM_NORTHWEST_B},
    {CUE_EXIT, 12, CONDITION_ALWAYS, 12},
    {CUE_EXIT, 13, CONDITION_ALWAYS, 13},
    {CUE_EXIT, 14, CONDITION_ALWAYS, 14},
    {CUE_EXIT, 15, CONDITION_ALWAYS, 15},
    {CUE_EXIT, 16, CONDITION_ALWAYS, 16},
    {CUE_STEP,
     METATILE_BEHAVIOR_BLACK_ICE, CONDITION_ALWAYS,
     SCRIPT_REF(fdLeaderSlideOnIce)},
    {CUE_STEP,
     METATILE_BEHAVIOR_CRACKED_ICE_TILE, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseEntranceCheckCrackedFloor)},
    {STEP_CUE_WALKING,
     METATILE_BEHAVIOR_PILLAR_TOP, CONDITION_ALWAYS,
     SCRIPT_REF(scMarsLighthouseEntranceJumpOrSlide)},
    {CUE_TABLE_END},
};

// 1 while the dragon face at the west end of the long hall breathes fire.
static Sint16 MarsLighthouseEntranceDragonFireOn = 0;

const Sint32 *FieldEffectDurationScripts[]       = {
    FieldEffectShortScript,
    FieldEffectMediumScript,
    FieldEffectLongScript,
};
