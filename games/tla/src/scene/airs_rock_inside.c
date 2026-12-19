// Inside Air's Rock, reached through the doorway the lightning opens at its
// top, with a golden door low on its cliff also leading into the great hall
// (airs_rock.c): the hall and the rooms around it, their doorways marked by
// coloured dots.
//
// Felix moves pillars with Move or by pushing them, so that they fill gaps or
// block the vents whose puffs of steam blow him off his path; Pound sinks one
// of a pair of stakes and raises the other; Whirlwind on a Wind Stone sends a
// gust that carries pillars, blows golden barriers away and turns bridges, and
// on a twister rock wakes the statues, whose little whirlwinds carry the party.
// The party crosses tightropes and stepping stones that vanish behind them. At
// the heart of the rock, in the room of the Reveal tablet, Sheba reads the
// tablet and learns Reveal (scAirsRockInsideReadRevealTablet), and a Psynergy
// Stone in another room restores the party's PP
// (scAirsRockInsideCheckPsynergyStone).

#include "field/field_engine.h"
#include "field/script_inline.h"
#include "macros.h"
#include "field/actor_script.h"
#include "scene/airs_rock.h"

static Sint32 scMapMetatileGetAttributes(Uint32 layer, Sint32 x, Sint32 y);
#include "graphics/palette_buffers.h"
#include "window/window.h"

// Set once Move has left the hall's movable statue on half metatile (103, 41).
#define FLAG_AIRS_ROCK_HALL_MOVABLE_STATUE_PLACED      0xa8e
// Set once Move has left the entrance room's western pillar on (13, 49).
#define FLAG_AIRS_ROCK_ENTRANCE_WEST_PILLAR_PLACED     0x898
// Set once Move has left its eastern pillar on (41, 49).
#define FLAG_AIRS_ROCK_ENTRANCE_EAST_PILLAR_PLACED     0x897
// Set once Move has left the statues room's first pillar on (33, 79).
#define FLAG_AIRS_ROCK_STATUES_FIRST_PILLAR_PLACED     0x89b
// Its second, on (77, 71).
#define FLAG_AIRS_ROCK_STATUES_SECOND_PILLAR_PLACED    0x89c
// Its third, on (59, 65).
#define FLAG_AIRS_ROCK_STATUES_THIRD_PILLAR_PLACED     0x89d
// Set once Move has left the tightropes room's pillar on (81, 37).
#define FLAG_AIRS_ROCK_TIGHTROPES_PILLAR_PLACED        0x89e
// Set once a gust has dropped the turning bridge room's pillar below its bridge
// (scAirsRockInsideBlowGust). The set-up sets it on every entry, so the room
// always shows the pillar dropped and its Move cue never runs.
#define FLAG_AIRS_ROCK_TURNING_BRIDGE_PILLAR_MOVED     0x89f
// Set once Move has left the paired stakes room's pillar on (43, 87).
#define FLAG_AIRS_ROCK_PAIRED_STAKES_PILLAR_PLACED     0x8d0
// Set once Move has left the face vents room's first pillar on (35, 59).
#define FLAG_AIRS_ROCK_FACE_VENTS_FIRST_PILLAR_PLACED  0x8d1
// Its second, on (45, 105).
#define FLAG_AIRS_ROCK_FACE_VENTS_SECOND_PILLAR_PLACED 0x8d2
// Its third, on (23, 77).
#define FLAG_AIRS_ROCK_FACE_VENTS_THIRD_PILLAR_PLACED  0xa8f
// Set once Move has left the Wind Stone room's pillar on (45, 33).
#define FLAG_AIRS_ROCK_WIND_STONE_PILLAR_PLACED        0x8d3

// Story flags: the statues of the hall and the entrance room woken by
// Whirlwind, and the Reveal tablet read.
#define FLAG_AIRS_ROCK_HALL_STATUE_WOKEN               0x89a
#define FLAG_AIRS_ROCK_ENTRANCE_STATUE_WOKEN           0x899
#define FLAG_REVEAL_TABLET_READ                        0x8d4

// The paired stakes room's stakes, each set while it is down; B and C go down
// as the party comes in.
#define FLAG_STAKE_A_DOWN                              FLAG_SCENE_TEMP(0x00)
#define FLAG_STAKE_B_DOWN                              FLAG_SCENE_TEMP(0x01)
#define FLAG_STAKE_C_DOWN                              FLAG_SCENE_TEMP(0x02)
#define FLAG_STAKE_D_DOWN                              FLAG_SCENE_TEMP(0x03)

// The face vents room's vents kept still by where Move leaves a pillar
// (scAirsRockInsideFinishPushingPillar): the vent beside each puffs in its turn
// (scAirsRockInsidePuffVents).
#define FLAG_SOUTHEAST_VENT_STILL                      FLAG_SCENE_TEMP(0x00)
#define FLAG_MIDDLE_WEST_VENT_STILL                    FLAG_SCENE_TEMP(0x01)
#define FLAG_NORTHEAST_VENT_STILL                      FLAG_SCENE_TEMP(0x02)

// The Reveal tablet room: set once a stepping stone has vanished, and one flag
// for each stone from the southernmost, set once it has.
#define FLAG_STONE_VANISHED                            FLAG_SCENE_TEMP(0x00)
#define FLAG_FIRST_STONE_VANISHED                      FLAG_SCENE_TEMP(0x02)

// What the gusts leave for the rest of the visit: the metatiles a gust clears
// on its path in the tightropes room (the set-up sets it on every entry, so the
// room always shows them cleared), a turning bridge turned from its first lie,
// the turning bridge room's pillar left on its bridge, and a golden barrier
// blown away in the paired stakes and Wind Stone rooms.
#define FLAG_TIGHTROPES_GUST_PATH_CLEARED              FLAG_AREA_TEMP(0x00)
#define FLAG_TIGHTROPES_BRIDGE_TURNED                  FLAG_AREA_TEMP(0x01)
#define FLAG_TURNING_BRIDGE_TURNED                     FLAG_AREA_TEMP(0x02)
#define FLAG_TURNING_BRIDGE_PILLAR_ON_BRIDGE           FLAG_AREA_TEMP(0x03)
#define FLAG_PAIRED_STAKES_NORTH_BARRIER_BLOWN_AWAY    FLAG_AREA_TEMP(0x04)
#define FLAG_PAIRED_STAKES_SOUTH_BARRIER_BLOWN_AWAY    FLAG_AREA_TEMP(0x05)
#define FLAG_WIND_STONE_BARRIER_BLOWN_AWAY             FLAG_AREA_TEMP(0x06)

// The turning bridge room's pillar column, in half metatiles, that stands it on
// the turning bridge.
#define TURNING_BRIDGE_PILLAR_ON_BRIDGE_X              65

// The hall's entrance from the Reveal tablet's room, and where the party lands
// after dropping from the entrance room (scAirsRockInsideLandInHall); the
// entrance room's entrance on the lift from the hall
// (scAirsRockInsideRiseOnLift).
enum
{
    ENTRANCE_HALL_FROM_REVEAL_TABLET = 16,
    ENTRANCE_HALL_LANDING            = 11,
    ENTRANCE_ROOM_ON_THE_LIFT        = 3
};

// The hall's entrances by the part of it they open on: up to the first of these
// the great hall itself, then its northeast room, and past the second its east
// room. ENTRANCE_HALL_FROM_REVEAL_TABLET, past both, takes the great hall's
// set-up and the east room's.
enum
{
    HALL_LAST_GREAT_HALL_ENTRANCE     = 11,
    HALL_LAST_NORTHEAST_ROOM_ENTRANCE = 13
};

// The collision codes this scene reads by name. On the overhead layer a
// whirlwind ends where it reaches the whirlwind's end code; on the ground the
// same code marks a raised stake's top. In the hall the tower's door is one
// code, and the entrance room is left by jumping off its ledge. The Reveal
// tablet room's stepping stones run north from the south end's code to the
// north end's on the overhead layer, the five between them vanishing, and its
// tablet, as the Psynergy Stone room's stone, is examined on its metatile.
typedef enum AIRS_ROCK_INSIDE_METATILE_BEHAVIOR
{
    METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_STONES_SOUTH_END      = 1,
    METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_FIRST_VANISHING_STONE = 2,
    METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_STONES_NORTH_END      = 7,
    METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_ENTRANCE_LEDGE        = 20,
    METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_TOWER_DOOR            = 30,
    METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_REVEAL_TABLET         = 30,
    METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_PSYNERGY_STONE        = 30,
    // The stepping stones Felix is drawn standing on: two kinds, a stack of two
    // and the same one row nearer, and the Reveal tablet room's stones that
    // light gold under him (scAirsRockInsideStampMetatileUnderLeader and the
    // rest).
    METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_STEPPING_STONE        = 80,
    METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_OTHER_STEPPING_STONE,
    METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_STACKED_STONES,
    METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_STACKED_STONES_NEARER,
    METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_LIGHTING_STONE = 90,
    METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_WHIRLWIND_END  = 212,
    METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_STAKE_TOP      = 212
} AIRS_ROCK_INSIDE_METATILE_BEHAVIOR;

// The face vents room's six vents, by the metatile in front of each on the
// ground layer: south of the room the west and east one, in its middle the west
// and east one, in its north the west and east one. A vent's puff reaching the
// leader there blows him down to the place below it
// (scAirsRockInsideRideFaceVent).
typedef enum AIRS_ROCK_INSIDE_FACE_VENTS_VENT
{
    METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_SOUTHWEST_VENT = 50,
    METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_SOUTHEAST_VENT,
    METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_MIDDLE_WEST_VENT,
    METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_MIDDLE_EAST_VENT,
    METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_NORTHWEST_VENT,
    METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_NORTHEAST_VENT
} AIRS_ROCK_INSIDE_FACE_VENTS_VENT;

// Where a gust stops on the overhead layer (scAirsRockInsideBlowGust), its code
// less METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_GUST_STOP: up to
// GUST_STOP_LAST_BARRIER it blows on, clearing what blocks its path, as the
// golden barriers of the paired stakes and Wind Stone rooms. A turning bridge
// reads GUST_STOP_BRIDGE_NORTH_SOUTH while it runs north and south and
// GUST_STOP_BRIDGE_EAST_WEST while it lies east and west, and the gust turns it
// the other way.
typedef enum AIRS_ROCK_INSIDE_GUST_STOP
{
    GUST_STOP_PAIRED_STAKES_NORTH_BARRIER = 0,
    GUST_STOP_LAST_BARRIER                = 4,
    GUST_STOP_BRIDGE_NORTH_SOUTH          = 5,
    GUST_STOP_BRIDGE_EAST_WEST            = 6
} AIRS_ROCK_INSIDE_GUST_STOP;

// the first stop's code
#define METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_GUST_STOP 30

// The cues this scene raises (FIELD_STATE.raisedCue) besides a statue's
// whirlwind carrying the leader (RAISED_RIDE_WHIRLWIND), each room reading them
// its own way: a vent's puff reaching him, and in the Reveal tablet room, a
// metatile he has left, as CUE_LEFT_METATILE plus its collision code.
typedef enum AIRS_ROCK_INSIDE_RAISED_CUE
{
    CUE_PUFF_REACHES_LEADER = 201,
    CUE_LEFT_METATILE       = 200,
    CUE_FIRST_VANISHING_STONE =
        CUE_LEFT_METATILE
        + METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_FIRST_VANISHING_STONE
} AIRS_ROCK_INSIDE_RAISED_CUE;

// The actors of each inner room, numbering its placement table. The statues
// (SPRITE_WIND_STATUE) breathe whirlwinds once Whirlwind on their room's
// twister rock wakes them; Whirlwind on a Wind Stone (SPRITE_WIND_STONE) sends
// a gust; stone pillars (SPRITE_STONE_PILLAR) are Moved.
typedef enum AIRS_ROCK_INSIDE_HALL_ACTOR_ID
{
    ACTOR_HALL_WEST_STATUE = ACTOR_FIRST_PLACED,
    ACTOR_HALL_EAST_STATUE,
    ACTOR_HALL_TWISTER_STATUE, // The statue the hall's own twister rock wakes.
    ACTOR_HALL_TWISTER_ROCK,
    ACTOR_HALL_MOVABLE_STATUE, // The statue in the hall's east room, which Move
                               // pushes onto its mark.
    ACTOR_HALL_FIRST_WHIRLWIND // The three whirlwinds the movable statue
                               // breathes in turn.
} AIRS_ROCK_INSIDE_HALL_ACTOR_ID;

// The entrance room (AirsRockInsideEntrancePlacements).
typedef enum AIRS_ROCK_INSIDE_ENTRANCE_ACTOR_ID
{
    ACTOR_ENTRANCE_STATUE = ACTOR_FIRST_PLACED,
    ACTOR_ENTRANCE_EAST_PILLAR,
    ACTOR_ENTRANCE_TWISTER_ROCK,
    ACTOR_ENTRANCE_WEST_PILLAR
} AIRS_ROCK_INSIDE_ENTRANCE_ACTOR_ID;

// The statues' room (AirsRockInsideStatuesPlacements).
typedef enum AIRS_ROCK_INSIDE_STATUES_ACTOR_ID
{
    ACTOR_STATUES_FIRST_PILLAR = ACTOR_FIRST_PLACED,
    ACTOR_STATUES_STATUE_A,
    ACTOR_STATUES_STATUE_B,
    ACTOR_STATUES_SECOND_PILLAR,
    ACTOR_STATUES_THIRD_PILLAR,
    ACTOR_STATUES_STATUE_C
} AIRS_ROCK_INSIDE_STATUES_ACTOR_ID;

// The tightropes' room (AirsRockInsideTightropesPlacements).
typedef enum AIRS_ROCK_INSIDE_TIGHTROPES_ACTOR_ID
{
    ACTOR_TIGHTROPES_NORTH_WIND_STONE = ACTOR_FIRST_PLACED,
    ACTOR_TIGHTROPES_PILLAR,
    ACTOR_TIGHTROPES_SOUTH_WIND_STONE,
    // The posts of its five tightropes, two to a rope.
    ACTOR_TIGHTROPES_POST_A,
    ACTOR_TIGHTROPES_POST_B,
    ACTOR_TIGHTROPES_POST_C,
    ACTOR_TIGHTROPES_POST_D,
    ACTOR_TIGHTROPES_POST_E,
    ACTOR_TIGHTROPES_POST_F,
    ACTOR_TIGHTROPES_POST_G,
    ACTOR_TIGHTROPES_POST_H,
    ACTOR_TIGHTROPES_POST_I,
    ACTOR_TIGHTROPES_POST_J
} AIRS_ROCK_INSIDE_TIGHTROPES_ACTOR_ID;

// The Reveal tablet (SPRITE_SLATE), which rises as Sheba reads it.
#define ACTOR_REVEAL_TABLET ACTOR_FIRST_PLACED

// The turning bridge's room (AirsRockInsideTurningBridgePlacements).
typedef enum AIRS_ROCK_INSIDE_TURNING_BRIDGE_ACTOR_ID
{
    // The stone pillar scAirsRockInsideMoveTurningBridgePillar moves.
    ACTOR_TURNING_BRIDGE_PILLAR = ACTOR_FIRST_PLACED,
    ACTOR_TURNING_BRIDGE_SOUTH_WIND_STONE,
    ACTOR_TURNING_BRIDGE_NORTH_WIND_STONE,
    ACTOR_TURNING_BRIDGE_POST_A,
    ACTOR_TURNING_BRIDGE_POST_B,
    ACTOR_TURNING_BRIDGE_POST_C,
    ACTOR_TURNING_BRIDGE_POST_D,
    ACTOR_TURNING_BRIDGE_POST_E,
    ACTOR_TURNING_BRIDGE_POST_F
} AIRS_ROCK_INSIDE_TURNING_BRIDGE_ACTOR_ID;

// The paired stakes' room (AirsRockInsidePairedStakesPlacements).
typedef enum AIRS_ROCK_INSIDE_PAIRED_STAKES_ACTOR_ID
{
    ACTOR_PAIRED_STAKES_PILLAR = ACTOR_FIRST_PLACED,
    // The three pillars pushed among the stakes.
    ACTOR_PAIRED_STAKES_PILLAR_A,
    ACTOR_PAIRED_STAKES_PILLAR_B,
    ACTOR_PAIRED_STAKES_PILLAR_C,
    // The four stakes (SPRITE_STAKE), in two pairs: as one sinks, the other
    // rises.
    ACTOR_PAIRED_STAKES_STAKE_A,
    ACTOR_PAIRED_STAKES_STAKE_B,
    ACTOR_PAIRED_STAKES_STAKE_C,
    ACTOR_PAIRED_STAKES_STAKE_D,
    ACTOR_PAIRED_STAKES_NORTH_WIND_STONE,
    ACTOR_PAIRED_STAKES_SOUTH_WIND_STONE
} AIRS_ROCK_INSIDE_PAIRED_STAKES_ACTOR_ID;

// The room of the face vents (AirsRockInsideFaceVentsPlacements).
typedef enum AIRS_ROCK_INSIDE_FACE_VENTS_ACTOR_ID
{
    ACTOR_FACE_VENTS_FIRST_PILLAR = ACTOR_FIRST_PLACED,
    ACTOR_FACE_VENTS_SECOND_PILLAR,
    ACTOR_FACE_VENTS_WIND_STONE,
    ACTOR_FACE_VENTS_STATUE,
    ACTOR_FACE_VENTS_THIRD_PILLAR,
    ACTOR_FACE_VENTS_PILLAR_A,
    ACTOR_FACE_VENTS_PILLAR_B
} AIRS_ROCK_INSIDE_FACE_VENTS_ACTOR_ID;

// The Wind Stone's room (AirsRockInsideWindStonePlacements).
typedef enum AIRS_ROCK_INSIDE_WIND_STONE_ACTOR_ID
{
    ACTOR_WIND_STONE = ACTOR_FIRST_PLACED,
    ACTOR_WIND_STONE_PILLAR,
    ACTOR_WIND_STONE_STATUE
} AIRS_ROCK_INSIDE_WIND_STONE_ACTOR_ID;

// The metatile stampers keep their last metatile and the block they copy.
static Sint32                      AirsRockInsideStampedMetatile;
Sint32 AirsRockInsideStampedWidth  BSS_DATA;
Sint32 AirsRockInsideStampedHeight BSS_DATA;
Sint32 AirsRockInsideStampedX      BSS_DATA;
Sint32 AirsRockInsideStampedZ      BSS_DATA;

#include "scene/exits/airs_rock.h"
#include "scene/orbit.h"
#include "scene/scene_puzzles.h"
#include "scene/scene_effects.h"
#include "field/call.h"
#include "game/game.h"
#include "edition.h"

struct ACTOR;

static ACTOR_PLACE AirsRockInsidePlacements[];
static ACTOR_PLACE AirsRockInsideHallPlacements[];
static ACTOR_PLACE AirsRockInsideEntrancePlacements[];
static ACTOR_PLACE AirsRockInsideStatuesPlacements[];
static ACTOR_PLACE AirsRockInsideRevealTabletPlacements[];

static void        scAirsRockInsideRestoreMetatileBehindLeader(void);

static void        scAirsRockInsideBurstDust(Sint32 x, Sint32 z);
static void        scAirsRockInsideScatterSparks(Sint32 x, Sint32 z);

static Sint16      AirsRockInsideHallPillars[];
static Sint16      AirsRockInsideEntrancePillars[];
static Sint16      AirsRockInsideStatuesPillars[];
static Sint16      AirsRockInsideTightropesPillars[];
static Sint16      AirsRockInsidePairedStakesPillars[];
static Sint16      AirsRockInsideFaceVentsPillars[];
static Sint16      AirsRockInsideWindStonePillars[];

static void        scAirsRockInsideStampMetatileUnderLeader(void);
static void        scAirsRockInsideReadRevealTablet(void);

static CUE         AirsRockInsideHallCues[];
static CUE         AirsRockInsideEntranceCues[];
static CUE         AirsRockInsideStatuesCues[];
static CUE         AirsRockInsideTightropesCues[];
static CUE         AirsRockInsideRevealTabletCues[];
static CUE         AirsRockInsideTurningBridgeCues[];
static CUE         AirsRockInsidePairedStakesCues[];
static CUE         AirsRockInsideFaceVentsCues[];
static CUE         AirsRockInsideWindStoneCues[];
static CUE         AirsRockInsidePsynergyStoneCues[];

static void        scAirsRockInsideStartRestoringMetatiles(void);
static void        scAirsRockInsideSetLedgeMetatilesByLevel(void);
static void        scAirsRockInsideSpawnMotes(void);

static void        scAirsRockInsideRiseOnLift(void);

static void        scAirsRockInsidePlaceStakes(Uint16 *list);
static void        scAirsRockInsideTakeOverWhirlwind(void);
static void        scAirsRockInsideRideWhirlwind(void);
static void        scAirsRockInsideBlowGust(void);

static void        scAirsRockInsideStampOtherMetatileUnderLeader(void);
static void        scAirsRockInsideStampTallMetatileUnderLeader(void);
static void        scAirsRockInsideStampTallMetatileUnderLeaderNearer(void);
static void        scAirsRockInsideWakeHallStatue(void);
static void        scAirsRockInsideOpenTabletRoomDoor(void);
static void        scAirsRockInsideStartPushingPillar(void);
static void        scAirsRockInsideFinishPushingPillar(void);
static void        scAirsRockInsideWakeEntranceStatue(void);
static void        scAirsRockInsideJumpDownLedge(void);
static void        scAirsRockInsideRideStatuesVent(void);
static void        scAirsRockInsideStepOffVanishingStone(void);
static void        scAirsRockInsideStampWideMetatileUnderLeader(void);
static void        scAirsRockInsideHideRevealedDoors(void);
static void        scAirsRockInsideRevealDoors(void);
static void        scAirsRockInsideWalkToRevealTablet(void);
static void        scAirsRockInsideReadTabletFacingWest(void);
static void        scAirsRockInsideReadTabletFacingEast(void);
static void        scAirsRockInsideMoveTurningBridgePillar(void);
static void   scAirsRockInsidePoundPairedStakesStake(Sint32 mode, Sint32 step);
static void   scAirsRockInsideStepOntoStake(void);
static void   scAirsRockInsideRideFaceVent(void);
static void   scAirsRockInsideCheckPsynergyStone(void);
static void   scAirsRockInsideIgnoreStep(void);

extern Uint32 FieldEffectMediumScript[];
static Uint32 AirsRockInsideWindStoneScript[];

void          fdActorPlaySoundInView(ACTOR *actor, Sint32 sound);

static void   scAirsRockInsideSetStakeMetatiles(ACTOR *actor);

// Unused: places the pillars of a list as shared/pillar_place.c does, reading
// its halfwords as signed.
UNUSED static void scPillarPlace(Sint16 *list)
{
    Sint16 *entry;

    if ((Uint16)list[0] == ACTOR_LIST_END)
        return;
    for (entry = list; (Uint16)entry[0] != ACTOR_LIST_END; entry += 3)
    {
        Sint32 id              = (Uint16)entry[0];
        ACTOR *actor           = fdActorGetById(id);
        Sint32 kind            = entry[1];
        Sint32 flag            = entry[2];

        actor->collisionFlags &= ~ACTOR_SOLID;
        fdActorSetSpriteFlags(actor, 0);
        fdActorSetMetatileOpen(id, (Uint16)kind, (Uint16)flag, actor->layer);
    }
}

#include "shared/pound_sink_target.c"
#include "shared/actor_set_metatile_open.c"
#include "shared/actor_set_sprite_priority.c"
#include "shared/actor_create_silhouette.c"
#include "shared/scene_create_imported_actor.c"
#include "../field/field_effect_move.c"

#define EFFECT_SET_MODE   fdActorSelectAnimation
#define EFFECT_SET_SCRIPT fdActorStartScript
#define EFFECT_SPRITE_PRIORITY
#include "shared/field_effect_spawn.c"

static ACTOR_PLACE AirsRockInsideTightropesPlacements[];
static ACTOR_PLACE AirsRockInsideTurningBridgePlacements[];
static ACTOR_PLACE AirsRockInsidePairedStakesPlacements[];
static ACTOR_PLACE AirsRockInsideFaceVentsPlacements[];
static ACTOR_PLACE AirsRockInsideWindStonePlacements[];

// A mote of light moves on to a random spot, x 176 to 431 pixels and y and z up
// to 31 and 127 pixels past the leader's, to drift there for its lifetime in
// ticks, swelling slowly or quickly by it.
static void        scAirsRockInsideScatterMote(ACTOR *actor)
{
    ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);

    if (slRandom() & 0xff)
    {
        actor->x.fixed = toFIXED(slRandom() & 0xff) + toFIXED(176);
        actor->y.fixed = leader->y.fixed + toFIXED(slRandom() & 31);
        actor->z.fixed = leader->z.fixed + toFIXED(slRandom() & 127);
    }
    actor->moteTicksLeft = actor->moteLifetime;
    if (actor->moteLifetime == PARTICLE_SLOW_LIFETIME)
        fdActorSelectAnimation(actor, ANIM_PARTICLE_SLOW_SWELL);
    else
        fdActorSelectAnimation(actor, ANIM_PARTICLE_QUICK_SWELL);
}

// A mote's update: after its start delay it sways as it drifts upward, a sway
// every 64 pixels of depth and every 128 of height, scattering again when its
// time is up; it and the map's animations stop while a menu, Psynergy or an
// item is in use.
static void scAirsRockInsideDriftMote(ACTOR *actor)
{
    FIELD_STATE *state = RamHeapSlots->fieldState;

    if (state->psynergy != 0 || state->fieldMenu != 0 || state->pauseMenu != 0
        || state->item != 0)
    {
        fdActorSetAnimationSpeed(actor, 0);
        fdTilesetAnimationSuspendAll();
        return;
    }
    fdActorSetAnimationSpeed(actor, ANIM_STEP_NORMAL);
    fdTilesetAnimationResumeAll();
    if (actor->sceneByte != 0)
    {
        if ((TickCount & 7) == 0)
            actor->sceneByte--;
        return;
    }
    if (actor->moteTicksLeft == 0)
        scAirsRockInsideScatterMote(actor);
    actor->moteTicksLeft--;
    actor->x.fixed += slCos((FIXEDtoINT_FOUR_TIMES(actor->z.fixed)
                             + FIXEDtoINT_TWICE(actor->y.fixed))
                            << 8)
                    / 2;
    actor->y.fixed += actor->speedLimit;
}

// Nothing visible happens of its own as Felix starts casting Whirlwind on a
// twister rock or a Wind Stone inside the rock; the game clears what is pending
// so that the cast can go on to the rock's or stone's own whirlwind
// (scAirsRockInsideTakeOverWhirlwind).
static void scAirsRockInsideStartWhirlwind(void)
{
    fdScriptEndLastingPsynergy(0);
}

// Nothing visible happens of its own as Felix casts Whirlwind on a twister rock
// or a Wind Stone inside the rock; the game tells Whirlwind to leave out its
// usual little whirlwind, so that what follows is the rock's or the stone's own
// (scAirsRockInsideBlowGust, scAirsRockInsideWakeHallStatue and
// scAirsRockInsideWakeEntranceStatue).
static void scAirsRockInsideTakeOverWhirlwind(void)
{
    ((FIELD_EFFECT_STATE *)RamHeapSlots->fieldEffectState)->sceneVariant = 1;
}

#include "shared/map_metatile_set.c"

#include "shared/actor_wait_until_landed.c"
#include "shared/map_metatile_get.c"

// Sets a stake's metatiles by its flag, set once it has sunk: a sunk stake's
// metatile is open ground and its height drops 32 pixels unless it stands on
// its ground, drawn under the leader; a raised one is a wall on the overhead
// layer with its top (METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_STAKE_TOP) on the
// ground layer, 32 pixels higher.
static void scAirsRockInsideSetStakeMetatiles(ACTOR *actor)
{
    Sint32 x        = FIELD_METATILE(actor->x.fixed);
    Sint32 z        = FIELD_METATILE(actor->z.fixed);
    Sint32 ground   = scMapMetatileGetAttributes(MAPGRID_LAYER_GROUND, x, z);
    Sint32 metatile = scMapMetatileGetAttributes(MAPGRID_LAYER_OVERHEAD, x, z);
    Sint32 height   = METATILE_HEIGHT_STEPS(
        fdMapGetTerrainHeight(actor->layer, actor->x.fixed, actor->z.fixed));
    Sint32 set   = slGameFlagGet(actor->flag);
    Uint8 *flags = &actor->priorityFlags;
    Sint32 px    = FIELD_METATILE_ORIGIN(x);
    Sint32 pz    = FIELD_METATILE_ORIGIN(z);

    if (set)
    {
        metatile &= ~METATILE_CODE_BITS;
        ground    = 0;
        if (METATILE_HEIGHT_STEPS(actor->groundHeight) != height)
            height -= 4;
        actor->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;
        scSetActorSpritePriority(actor, 3);
    }
    else
    {
        metatile |= METATILE_ATTRIBUTES(METATILE_BEHAVIOR_WALL, 0);
        ground   |= METATILE_ATTRIBUTES(
            METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_STAKE_TOP, MAP_METATILE_JUMP);
        *flags &= ~ACTOR_PRIORITY_UNDERFOOT;
        height += 4;
        scSetActorSpritePriority(actor, 1);
    }
    scMapMetatileSetAttributes(MAPGRID_LAYER_GROUND, x, z, ground);
    scMapMetatileSetAttributes(MAPGRID_LAYER_OVERHEAD, x, z, metatile);
    fdMapGridSetMetatileHeight(px, pz, actor->layer, height);
}

// A stake's picture in OBJ VRAM (stake.png): 32 by 64 pixels of 256-colour
// tiles, four to each 8-pixel row, the stake itself within the first three of
// them. A partner rising is drawn from its target's picture: the top
// STAKE_TOP_ROWS rows at once, then a row a step.
enum
{
    STAKE_ROW_TILES   = 4,
    STAKE_DRAWN_TILES = 3,
    STAKE_TOP_ROWS    = 3
};

// The bytes of one 8-pixel row of a stake's picture.
#define STAKE_ROW_BYTES (STAKE_ROW_TILES * TILE_SIZE_8BPP)

// One step of Pound on a stake: the target sinks and its partner, the other of
// its pair, rises. On step 0 the partner's picture is cleared and the top of
// the target's drawn over it, 28 pixels up; on steps 1 to 5 a row more of it is
// drawn as it comes down; through step 7 the target flattens. Once the fist has
// landed (POUND_STAGE_LANDED) both settle, the target's flag is set and the
// partner's cleared, they take their next poses and their metatiles are set
// again (scAirsRockInsideSetStakeMetatiles).
static void scAirsRockInsidePoundStake(Sint32 mode, Sint32 step)
{
    Sint16 *pair =
        &((FIELD_EFFECT_STATE *)RamHeapSlots->fieldEffectState)->targetId;
    Sint32            even   = *pair - ((*(Uint16 *)pair & 1) << 1);
    ACTOR            *first  = fdActorGetById(*pair);
    ACTOR            *second = fdActorGetById(even + 1);
    SPR              *firstSprite, *secondSprite;
    VRAM_CACHE_ENTRY *entry;

    if (step == 0)
    {
        firstSprite          = first->sprite;
        secondSprite         = second->sprite;
        second->motionFlags  = 0;
        second->y.fixed     -= toFIXED(28);
        slSynch(1);
        entry                = &VramCacheEntries[secondSprite->slot];
        second->watchedActor = (void *)(entry->offset + OBJ_VRAM0);
        entry                = &VramCacheEntries[firstSprite->slot];
        first->watchedActor  = (void *)(entry->offset + OBJ_VRAM0);
        DMA_FILL32(step, second->watchedActor, entry->size);
        slDMAXCopy(first->watchedActor,
                   second->watchedActor,
                   DMA_COPY_WORDS(STAKE_TOP_ROWS * STAKE_ROW_BYTES / 4),
                   REG_DMA3);
        first->watchedActor  = (void *)((Uint8 *)first->watchedActor
                                       + STAKE_TOP_ROWS * STAKE_ROW_BYTES);
        second->watchedActor = (void *)((Uint8 *)second->watchedActor
                                        + STAKE_TOP_ROWS * STAKE_ROW_BYTES);
    }
    else if (step <= 5)
    {
        second->y.fixed += toFIXED(26) / 5;
        slDMAXCopy(first->watchedActor,
                   second->watchedActor,
                   DMA_COPY_WORDS(STAKE_DRAWN_TILES * TILE_SIZE_8BPP / 4),
                   REG_DMA3);
        first->watchedActor =
            (void *)((Uint8 *)first->watchedActor + STAKE_ROW_BYTES);
        second->watchedActor =
            (void *)((Uint8 *)second->watchedActor + STAKE_ROW_BYTES);
    }
    if (step <= 7)
        first->scaleY += -(toFIXED(31) / 256);
    if (mode == POUND_STAGE_LANDED)
    {
        first->scaleY   = toFIXED(1);
        second->y.fixed = second->groundHeight;
        slGameFlagSet(first->flag);
        slGameFlagClear(second->flag);
        fdActorSelectAnimation(first, first->sprite->lastNo + 1);
        fdActorSelectAnimation(second, second->sprite->lastNo - 1);
        scAirsRockInsideSetStakeMetatiles(first);
        scAirsRockInsideSetStakeMetatiles(second);
    }
}

// Places the stakes of a list ended by ACTOR_LIST_END, each entry three
// halfwords: the stake, the first of its poses and the flag that says whether
// it has sunk, which picks between them. The stake stands still, no longer
// solid, and keeps its flag in ACTOR.flag (scAirsRockInsideSetStakeMetatiles).
static void scAirsRockInsidePlaceStakes(Uint16 *list)
{
    ACTOR  *actor;
    Sint32  flag, base;
    Sint16  pose;
    Uint16 *entry;

    if (*list == ACTOR_LIST_END)
        return;
    for (entry = list; *entry != ACTOR_LIST_END; entry += 3)
    {
        actor = fdActorGetById(*entry);
        pose  = ((Sint16 *)entry)[1];
        flag  = ((Sint16 *)entry)[2];
        fdActorSetSpriteFlags(actor, 0);
        {
            Sint32 choice  = slGameFlagGet((Uint16)flag);

            base           = (Uint16)pose;
            base          += base << 1;
            base          += choice;
        }
        fdActorSelectAnimation(actor, base);
        actor->motionFlags     = 0;
        actor->collisionFlags &= ~ACTOR_SOLID;
        actor->flag            = flag;
        scAirsRockInsideSetStakeMetatiles(actor);
    }
}

// The leader rides a statue's whirlwind along its path until it fades.
static void scAirsRockInsideRideWhirlwind(void)
{
    ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    ACTOR *ride   = &leader->watchedActor->actor;
    ACTOR *statue, *dust;
    Sint32 rise;
    FIXED  dx, dz;
    Sint32 moved, ticks, height;
    Uint16 facing;
    Sint32 angle;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    leader->motionFlags = ACTOR_FLOATS;
    fdActorSetSpriteFlags(leader, 0);
    slGameFlagSet(FLAG_RIDING_WHIRLWIND);
    slSoundPlay(SE_KIRIN);
    rise = 0;
    while (ride->sceneByte != 0)
    {
        leader->x.fixed = ride->x.fixed;
        leader->y.fixed = ride->y.fixed + rise;
        leader->z.fixed = ride->z.fixed;
        if (rise < toFIXED(12))
            rise += toFIXED(1) / 10;
        leader->facing         = (Uint8)TickCount * FACING_STEP;
        leader->priorityFlags ^= ACTOR_PRIORITY_UNDERFOOT << (TickCount & 1);
        slSynch(1);
    }
    slSoundPlay(SE_STOP_ACTION_SE);
    // The hall's whirlwind at x 312 lifts him into the entrance room.
    if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_HALL
        && FIELD_HALF_METATILE(leader->x.fixed) == 39)
    {
        fdScriptSetExitRequest(
            AIRS_ROCK_INSIDE_HALL_AIRS_ROCK_INSIDE_ENTRANCE_SOUTH_B);
        fdScriptEnd();
        return;
    }
    facing = ride->facing;
    switch (facing)
    {
        case FACING_NORTH:
            statue                = &ride->watchedActor->actor;
            dx                    = 0;
            dz                    = 0;
            leader->priorityFlags = ACTOR_PRIORITY_OVERHEAD;
            leader->x.fixed       = FIELD_HALF_METATILE_ORIGIN(
                (FIELD_HALF_METATILE(leader->x.fixed) & ~1) + 1);
            leader->y.fixed = FIELD_HALF_METATILE_ORIGIN(
                (FIELD_HALF_METATILE(ride->y.fixed) & ~1) + 3);
            leader->z.fixed = FIELD_HALF_METATILE_ORIGIN(
                (FIELD_HALF_METATILE(leader->z.fixed) & ~1) + 1);
            for (ticks = 0; ticks != 60; ticks++)
            {
                moved = 0;
                if (PerWork.data & KEY_UP)
                {
                    dx             = 0;
                    dz             = -toFIXED(16);
                    leader->facing = FACING_NORTH;
                    moved          = 1;
                }
                if (PerWork.data & KEY_RIGHT)
                {
                    dx             = toFIXED(16);
                    dz             = 0;
                    leader->facing = FACING_EAST;
                    moved          = 1;
                }
                if (PerWork.data & KEY_LEFT)
                {
                    dx             = -toFIXED(16);
                    leader->facing = FACING_WEST;
                    dz             = 0;
                    moved          = 1;
                }
                if (moved
                    && METATILE_CODE(scMapMetatileGetAttributes(
                           MAPGRID_LAYER_OVERHEAD,
                           FIELD_METATILE(ride->x.fixed + dx),
                           FIELD_METATILE(ride->z.fixed - ride->y.fixed + dz)))
                           != METATILE_BEHAVIOR_WALL)
                    goto found;
                slSynch(1);
            }
            dx             = 0;
            dz             = -toFIXED(16);
            leader->facing = FACING_NORTH;
            if ((Uint16)METATILE_CODE(scMapMetatileGetAttributes(
                    MAPGRID_LAYER_OVERHEAD,
                    FIELD_METATILE(ride->x.fixed),
                    FIELD_METATILE(ride->z.fixed - ride->y.fixed + dz)))
                == METATILE_BEHAVIOR_WALL)
            {
                dx             = toFIXED(16);
                dz             = 0;
                leader->facing = FACING_EAST;
                if ((Uint16)METATILE_CODE(scMapMetatileGetAttributes(
                        MAPGRID_LAYER_OVERHEAD,
                        FIELD_METATILE(ride->x.fixed + dx),
                        FIELD_METATILE(ride->z.fixed - ride->y.fixed)))
                    == METATILE_BEHAVIOR_WALL)
                {
                    dx             = -toFIXED(16);
                    leader->facing = FACING_WEST;
                }
            }
        found:
            // The statue's sceneCount holds the layer of the ledge he lands on.
            height = fdMapGetTerrainHeight(
                statue->sceneCount, ride->x.fixed + dx, ride->z.fixed + dz);
            leader->y.fixed      = height;
            leader->groundHeight = height;
            fdActorSelectAnimation(leader, ANIM_LEADER_SPRING);
            slSynch(6);
            slSoundPlay(SE_JUMP);
            fdActorSelectAnimation(leader, ANIM_LEADER_LEAP);
            leader->speedLimit    = toFIXED(2);
            leader->acceleration  = toFIXED(1) / 2;
            leader->velocityY     = toFIXED(4);
            leader->motionFlags   = ACTOR_FALLS;
            leader->priorityFlags = ACTOR_PRIORITY_AUTOMATIC;
            leader->layer         = statue->sceneCount;
            fdActorSetMoveTarget(leader,
                                 leader->x.fixed + dx,
                                 leader->y.fixed,
                                 leader->z.fixed + dz);
            scActorWaitUntilLanded(leader);
            fdActorWaitForMove(leader);
            fdActorSetSpriteFlags(leader, 1);
            leader->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
            break;
        default:
            angle           = ride->facing;
            leader->x.fixed = FIELD_HALF_METATILE_ORIGIN(
                (FIELD_HALF_METATILE(ride->x.fixed) & ~1)
                + (angle = FACING_EIGHTH_INDEX(angle)) - 1);
            leader->z.fixed = FIELD_HALF_METATILE_ORIGIN(
                (FIELD_HALF_METATILE(ride->z.fixed) & ~1) - (angle & 2) + 1);
            fdActorSetSpriteFlags(leader, 1);
            leader->velocityY = toFIXED(6);
            leader->priorityFlags =
                ACTOR_PRIORITY_IGNORES_RISES | ACTOR_PRIORITY_AUTOMATIC;
            leader->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
            fdCameraMoveToFX(-1, -1, -1, 0);
            dust               = fdCameraGetActor();
            dust->speedLimit   = toFIXED(8);
            dust->acceleration = toFIXED(1);
            dust->motionFlags  = 0;
            fdActorSetMoveTarget(
                dust,
                leader->x.fixed,
                fdMapGetTerrainHeight(0, leader->x.fixed, leader->z.fixed),
                leader->z.fixed);
            scActorWaitUntilLanded(leader);
            fdActorWaitForMove(dust);
            break;
    }
    fdActorGetById(MainRoutineStateWork.leaderActorId)->priorityFlags |=
        ACTOR_PRIORITY_AUTOMATIC;
    fdCameraFollowActor(MainRoutineStateWork.leaderActorId, 1);
    fdCameraWaitForArrival();
    slGameFlagClear(FLAG_RIDING_WHIRLWIND);
    slSynch(10);
    fdScriptEnd();
}

#include "shared/position_flat_distance.c"
#include "shared/position_distance_above.c"

static Uint32 AirsRockInsideWhirlwindFadesScript[];
static Uint32 AirsRockInsideWhirlwindRisesScript[];

// How near a whirlwind comes to catch the leader above him while others move
// him, in his metatile's row, in pixels; on his level it is WHIRLWIND_REACH.
enum
{
    WHIRLWIND_REACH_ABOVE = 16
};

// A statue's whirlwind: it moves 1.5 pixels a tick the way it faces, upward
// when it faces north, and where the overhead layer reads
// METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_WHIRLWIND_END it fades (facing north) or
// rises. The first time it comes within reach of the leader it carries him
// along (RAISED_RIDE_WHIRLWIND). It stops while the leader moves as sand, a
// menu or Psynergy is up, or an item is in use.
static void scAirsRockInsideMoveWhirlwind(ACTOR *shot)
{
    ACTOR       *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    FIELD_STATE *state  = RamHeapSlots->fieldState;
    Sint32       near;
    Sint32      *leaderPos;
    Sint32      *shotPos;
    FIXED        speed = toFIXED(3) / 2;

    if (state->psynergy != 0 || state->fieldMenu != 0 || state->pauseMenu != 0
        || state->item != 0
        || MainRoutineStateWork.movementMode == LEADER_MOVEMENT_SAND)
    {
        fdActorSetAnimationSpeed(shot, 0);
        return;
    }
    fdActorSetAnimationSpeed(shot, ANIM_STEP_NORMAL);
    if (METATILE_CODE(scMapMetatileGetAttributes(
            MAPGRID_LAYER_OVERHEAD,
            FIELD_METATILE(shot->x.fixed),
            FIELD_METATILE(shot->z.fixed - shot->y.fixed)))
        == METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_WHIRLWIND_END)
    {
        shot->sceneByte = 0;
        shot->update    = 0;
        Call2((void (*)())fdActorPlaySoundInView, (Sint32)shot, SE_SAND_EMERGE);
        if (shot->facing == FACING_NORTH)
            fdActorStartScript(shot, AirsRockInsideWhirlwindFadesScript);
        else
            fdActorStartScript(shot, AirsRockInsideWhirlwindRisesScript);
        return;
    }
    if (shot->sceneCount == 0)
    {
        near      = 0;
        leaderPos = &leader->x.fixed;
        shotPos   = &shot->x.fixed;
        if (MainRoutineStateWork.movementMode == LEADER_MOVEMENT_KEYS)
        {
            if (scPosDistanceAbove(leaderPos, shotPos) <= WHIRLWIND_REACH_ABOVE
                && FIELD_METATILE(leader->z.fixed)
                       == FIELD_METATILE(shot->z.fixed))
                near = 1;
        }
        else
        {
            if (scPosFlatDistance(leaderPos, shotPos) <= WHIRLWIND_REACH
                && FIELD_METATILE(leader->y.fixed)
                       == FIELD_METATILE(shot->y.fixed))
                near = 1;
        }
        if (near && !fdScriptGetFlag(FLAG_FIELD_HANDLING_REQUESTS))
        {
            leader->facing                     = shot->facing;
            leader->watchedActor               = (FIELD_OBJECT *)shot;
            leader->priorityFlags             &= ~ACTOR_PRIORITY_AUTOMATIC;
            leader->sprite->image.priority     = shot->sprite->image.priority;
            state->raisedCue                   = RAISED_RIDE_WHIRLWIND;
            MainRoutineStateWork.movementMode  = LEADER_MOVEMENT_WALK;
            shot->sceneCount                   = 1;
            shot->sceneByte                    = 1;
        }
    }
    if (shot->facing == FACING_NORTH)
    {
        shot->x.fixed += slMulFX(slCos(shot->facing), speed);
        shot->y.fixed -= slMulFX(slSin(shot->facing), speed);
    }
    else
    {
        shot->x.fixed += slMulFX(slCos(shot->facing), speed);
        shot->z.fixed += slMulFX(slSin(shot->facing), speed);
    }
}

// A woken statue's update: while no menu, Psynergy or item is in use it counts
// ticks in its timer, and every WHIRLWIND_BREATH_TICKS breathes a new whirlwind
// 8 pixels ahead of it, with a puff of dust below and a flare unless the leader
// is riding one.
static void scAirsRockInsideStatueBreathesWhirlwind(ACTOR *actor)
{
    FIELD_STATE   *state = RamHeapSlots->fieldState;
    ACTOR         *shot;
    VECTOR3        pos;
    EFFECT_OPTIONS options;

    if (state->psynergy != 0 || state->fieldMenu != 0 || state->pauseMenu != 0
        || state->item != 0)
        return;
    if (actor->timer == WHIRLWIND_BREATH_TICKS)
    {
        if (!slGameFlagGet(FLAG_RIDING_WHIRLWIND))
            fdActorPlaySoundInView(actor, SE_FLAME_FLARE);
        if (actor->facing == FACING_NORTH)
        {
            pos.x = actor->x.fixed;
            pos.z = actor->z.fixed;
        }
        else
        {
            pos.x =
                actor->x.fixed + slMathMulFX(toFIXED(8), slCos(actor->facing));
            pos.z =
                actor->z.fixed + slMathMulFX(toFIXED(8), slSin(actor->facing));
        }
        shot = (ACTOR *)slImportActorCreate(
            SPRITE_WHIRLWIND, pos.x, actor->y.fixed, pos.z);
        fdActorSelectAnimation(shot, 2);
        fdActorSetSpriteFlags(shot, 0);
        shot->sprite->image.priority = 1;
        shot->motionFlags            = 0;
        shot->sceneCount             = 0;
        shot->sceneByte              = 0;
        shot->facing                 = actor->facing;
        shot->update                 = scAirsRockInsideMoveWhirlwind;
        shot->watchedActor           = (FIELD_OBJECT *)actor;
        actor->timer                 = 0;
        options.priority             = 1;
        options.palette              = 7;
        scFieldEffectSpawn(pos.x,
                           actor->y.fixed,
                           pos.z - toFIXED(6),
                           0,
                           0,
                           0,
                           EFFECT_USE_PRIORITY | EFFECT_USE_PALETTE,
                           &options);
    }
    actor->timer++;
}

// Wakes a statue unless the party keeps its place: it breathes its first
// whirlwind once its timer reaches WHIRLWIND_BREATH_TICKS, and its whirlwinds
// set the leader down on the ledge of layer `landingLayer`.
static void
scAirsRockInsideWakeStatue(ACTOR *actor, Sint16 timer, Uint8 landingLayer)
{
    if (!slGameFlagGet(FLAG_KEEP_PARTY_POSITION))
    {
        actor->steeringFlags = 0;
        actor->timer         = timer;
        actor->sceneCount    = landingLayer;
        actor->update        = scAirsRockInsideStatueBreathesWhirlwind;
    }
}

static Uint32 AirsRockInsidePooledWhirlwindFadesScript[];

// A whirlwind of the hall's movable statue, one of three it uses in turn: as
// scAirsRockInsideMoveWhirlwind, but it also holds still until the room's
// opening transition has begun (FIELD_STATE.transitionActive).
static void   scAirsRockInsideMovePooledWhirlwind(ACTOR *shot)
{
    ACTOR       *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    FIELD_STATE *state  = RamHeapSlots->fieldState;
    Sint32       near;
    FIXED        speed = toFIXED(3) / 2;

    if (state->psynergy != 0 || state->fieldMenu != 0 || state->pauseMenu != 0
        || state->item != 0 || state->transitionActive == 0)
    {
        fdActorSetAnimationSpeed(shot, 0);
        return;
    }
    fdActorSetAnimationSpeed(shot, ANIM_STEP_NORMAL);
    if (METATILE_CODE(scMapMetatileGetAttributes(
            MAPGRID_LAYER_OVERHEAD,
            FIELD_METATILE(shot->x.fixed),
            FIELD_METATILE(shot->z.fixed - shot->y.fixed)))
        == METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_WHIRLWIND_END)
    {
        Call2((void (*)())fdActorPlaySoundInView, (Sint32)shot, SE_SAND_EMERGE);
        shot->sceneByte = 0;
        shot->update    = 0;
        fdActorStartScript(shot, AirsRockInsidePooledWhirlwindFadesScript);
        return;
    }
    if (shot->sceneCount == 0)
    {
        near = 0;
        if (MainRoutineStateWork.movementMode == LEADER_MOVEMENT_KEYS)
        {
            if (scPosDistanceAbove(&leader->x.fixed, &shot->x.fixed)
                    <= WHIRLWIND_REACH_ABOVE
                && FIELD_METATILE(leader->z.fixed)
                       == FIELD_METATILE(shot->z.fixed))
                near = 1;
        }
        else
        {
            if (scPosFlatDistance(&leader->x.fixed, &shot->x.fixed)
                    <= WHIRLWIND_REACH
                && FIELD_METATILE(leader->y.fixed)
                       == FIELD_METATILE(shot->y.fixed))
                near = 1;
        }
        if (near && !fdScriptGetFlag(FLAG_FIELD_HANDLING_REQUESTS))
        {
            leader->facing                     = shot->facing;
            leader->watchedActor               = (FIELD_OBJECT *)shot;
            leader->priorityFlags             &= ~ACTOR_PRIORITY_AUTOMATIC;
            leader->sprite->image.priority     = shot->sprite->image.priority;
            state->raisedCue                   = RAISED_RIDE_WHIRLWIND;
            MainRoutineStateWork.movementMode  = LEADER_MOVEMENT_WALK;
            shot->sceneCount                   = 1;
            shot->sceneByte                    = 1;
        }
    }
    if (shot->facing == FACING_NORTH)
    {
        shot->x.fixed += slMulFX(slCos(shot->facing), speed);
        shot->y.fixed -= slMulFX(slSin(shot->facing), speed);
    }
    else
    {
        shot->x.fixed += slMulFX(slCos(shot->facing), speed);
        shot->z.fixed += slMulFX(slSin(shot->facing), speed);
    }
}

// The movable statue's update: as scAirsRockInsideStatueBreathesWhirlwind, but
// breathing the first of its three whirlwinds that is not on its way.
static void scAirsRockInsideStatueBreathesPooledWhirlwind(ACTOR *actor)
{
    FIELD_STATE   *state = RamHeapSlots->fieldState;
    ACTOR         *shot;
    VECTOR3        pos;
    EFFECT_OPTIONS options;
    Sint32         i;

    if (state->psynergy != 0 || state->fieldMenu != 0 || state->pauseMenu != 0
        || state->item != 0)
        return;
    // DEAD: the three whirlwinds looked up, results unused; the ROM keeps the
    // three calls.
    for (i = 0; i != 3;)
        fdActorGetById(ACTOR_HALL_FIRST_WHIRLWIND + i++);
    if (actor->timer == WHIRLWIND_BREATH_TICKS)
    {
        shot = 0;
        if (!slGameFlagGet(FLAG_RIDING_WHIRLWIND))
            fdActorPlaySoundInView(actor, SE_FLAME_FLARE);
        if (actor->facing == FACING_NORTH)
        {
            pos.x = actor->x.fixed;
            pos.z = actor->z.fixed;
        }
        else
        {
            pos.x =
                actor->x.fixed + slMathMulFX(toFIXED(8), slCos(actor->facing));
            pos.z =
                actor->z.fixed + slMathMulFX(toFIXED(8), slSin(actor->facing));
        }
        for (i = 0; i != 3; i++)
        {
            shot = fdActorGetById(ACTOR_HALL_FIRST_WHIRLWIND + i);
            if (shot->update == 0)
                break;
        }
        shot->x.fixed = pos.x;
        shot->y.fixed = actor->y.fixed;
        shot->z.fixed = pos.z;
        fdActorSelectAnimation(shot, 2);
        fdActorSetSpriteFlags(shot, 0);
        shot->sprite->image.priority  = 1;
        shot->priorityFlags          |= ACTOR_PRIORITY_IGNORES_RISES;
        shot->motionFlags             = 0;
        shot->sceneCount              = 0;
        shot->sceneByte               = 0;
        shot->facing                  = actor->facing;
        shot->watchedActor            = (FIELD_OBJECT *)actor;
        shot->update                  = scAirsRockInsideMovePooledWhirlwind;
        actor->timer                  = 0;
        options.priority              = 1;
        options.palette               = 7;
        scFieldEffectSpawn(pos.x,
                           actor->y.fixed,
                           pos.z - toFIXED(6),
                           0,
                           0,
                           0,
                           EFFECT_USE_PRIORITY | EFFECT_USE_PALETTE,
                           &options);
    }
    actor->timer++;
}

// Wakes the hall's movable statue as scAirsRockInsideWakeStatue does.
static void scAirsRockInsideWakeMovableStatue(ACTOR *actor,
                                              Sint16 timer,
                                              Uint8  landingLayer)
{
    if (!slGameFlagGet(FLAG_KEEP_PARTY_POSITION))
    {
        actor->steeringFlags = 0;
        actor->timer         = timer;
        actor->sceneCount    = landingLayer;
        actor->update        = scAirsRockInsideStatueBreathesPooledWhirlwind;
        fdActorSetSpriteFlags(actor, 0);
    }
}

// A vent's puff of steam: it drifts and grows until its time runs out; reaching
// the leader it bounces back and carries him (CUE_PUFF_REACHES_LEADER), and it
// bounces off the room's pillars.
static void scAirsRockInsideUpdateVentPuff(ACTOR *actor)
{
    FIELD_STATE *state  = RamHeapSlots->fieldState;
    ACTOR       *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    ACTOR       *other;
    Sint32      *pos;
    Uint8        i;

    if (((PALETTE_FADE *)RamHeapSlots->paletteFade)->duration != 0)
        return;
    if (state->transitionActive == 0)
        return;
    if (state->psynergy != 0 || state->fieldMenu != 0 || state->pauseMenu != 0
        || state->item != 0)
    {
        fdActorSetAnimationSpeed(actor, 0);
        return;
    }
    fdActorSetAnimationSpeed(actor, ANIM_STEP_NORMAL);
    if (actor->timer == 0)
    {
        if (actor->x.fixed == 0)
        {
            fdActorRelease(actor);
        }
        else
        {
            actor->z.fixed = 0;
            actor->x.fixed = 0;
        }
        return;
    }
    if (scPosFlatDistance(&leader->x.fixed, pos = &actor->x.fixed) <= 8
        && leader->y.part[0].integer == actor->y.part[0].integer)
    {
        state->raisedCue  = CUE_PUFF_REACHES_LEADER;
        actor->sceneWord  = 0;
        actor->speedLimit = -actor->speedLimit >> 1;
        actor->z.fixed    = leader->z.fixed - toFIXED(8);
    }
    if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_STATUES)
    {
        other = fdActorGetById(ACTOR_STATUES_FIRST_PILLAR);
        if (scPosFlatDistance(&other->x.fixed, pos) <= 8)
        {
            actor->speedLimit = -actor->speedLimit >> 1;
            actor->sceneWord  = 0;
            actor->z.fixed    = other->z.fixed - toFIXED(8);
        }
    }
    else if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_FACE_VENTS)
    {
        for (i = 0; i != 3; i++)
        {
            ACTOR *pillar = fdActorGetById(i + ACTOR_FACE_VENTS_THIRD_PILLAR);

            if (scPosFlatDistance(&pillar->x.fixed, pos) <= 8)
            {
                actor->speedLimit = -actor->speedLimit >> 1;
                actor->sceneWord  = 0;
                actor->z.fixed    = pillar->z.fixed - toFIXED(8);
            }
        }
    }
    actor->timer--;
    actor->z.fixed    += actor->speedLimit;
    actor->x.fixed    += actor->acceleration;
    actor->speedLimit -= actor->sceneWord;
    actor->scaleX     += toFIXED(1) / 20;
    actor->scaleY     += toFIXED(1) / 20;
}

// A puff of steam blown from a vent.
static void scAirsRockInsidePuffVent(Sint32 x, Sint32 y, Sint32 z)
{
    ACTOR *actor = slImportActorCreate(SPRITE_DUST_CLOUD, x, y, z);

    fdActorSelectAnimation(actor, 1);
    fdActorSetSpriteFlags(actor, 0);
    fdActorSetSpriteColor(actor, SPRITE_COLOR_GREY);
    fdActorSetBlendMode(actor, 1);
    actor->timer         = 27;
    actor->motionFlags   = 0;
    actor->steeringFlags = 0;
    actor->scaleX        = toFIXED(1) / 2;
    actor->speedLimit    = toFIXED(4);
    actor->acceleration  = ((slRandom() & 0x7fff) << 1) - (toFIXED(1) / 2 - 1);
    actor->sceneWord     = toFIXED(7) / 32;
    actor->update        = scAirsRockInsideUpdateVentPuff;
}

// An event: on two ticks in eight, while no menu, Psynergy or item is in use, a
// vent puffs steam (scAirsRockInsidePuffVent). In the statues room the west
// vent puffs, or on odd ticks the east one until its pillar is placed; in the
// face vents room a vent near the leader puffs, the scene's flags passing over
// a vent a pillar has blocked.
static void scAirsRockInsidePuffVents(void)
{
    FIELD_STATE *state = RamHeapSlots->fieldState;
    Uint32       frame;
    Sint32       scene;

    if (state->psynergy != 0 || state->fieldMenu != 0 || state->pauseMenu != 0
        || state->item != 0)
        return;
    frame = TickCount;
    if ((frame & 6) != 0)
        return;
    scene = MainRoutineStateWork.next;
    if (scene == SCENE_AIRS_ROCK_INSIDE_STATUES)
    {
        FIXED x;

        if ((frame & 1)
            && !slGameFlagGet(FLAG_AIRS_ROCK_STATUES_FIRST_PILLAR_PLACED))
            x = toFIXED(376);
        else
            x = toFIXED(280);
        scAirsRockInsidePuffVent(x, 0, toFIXED(616));
    }
    else if (scene == SCENE_AIRS_ROCK_INSIDE_FACE_VENTS)
    {
        if (frame & 1)
        {
            if (FIELD_HALF_METATILE(
                    fdActorGetById(MainRoutineStateWork.leaderActorId)->z.fixed)
                > 41)
            {
                if (FIELD_HALF_METATILE(
                        fdActorGetById(MainRoutineStateWork.leaderActorId)
                            ->x.fixed)
                    <= 44)
                puffSouthwestVent:
                    scAirsRockInsidePuffVent(toFIXED(168), 0, toFIXED(603));
                else if (!slGameFlagGet(FLAG_MIDDLE_WEST_VENT_STILL))
                    scAirsRockInsidePuffVent(toFIXED(504), 0, toFIXED(456));
                else
                    goto puffMiddleEastVent;
            }
            else
            {
            puffNorthwestVent:
                scAirsRockInsidePuffVent(
                    toFIXED(616), -toFIXED(32), toFIXED(136));
            }
        }
        else
        {
            if (FIELD_HALF_METATILE(
                    fdActorGetById(MainRoutineStateWork.leaderActorId)->z.fixed)
                > 41)
            {
                if (FIELD_HALF_METATILE(
                        fdActorGetById(MainRoutineStateWork.leaderActorId)
                            ->x.fixed)
                    > 49)
                puffMiddleEastVent:
                    scAirsRockInsidePuffVent(toFIXED(552), 0, toFIXED(456));
                else if (slGameFlagGet(FLAG_SOUTHEAST_VENT_STILL))
                    goto puffSouthwestVent;
                else
                    scAirsRockInsidePuffVent(toFIXED(264), 0, toFIXED(600));
            }
            else if (slGameFlagGet(FLAG_NORTHEAST_VENT_STILL))
            {
                goto puffNorthwestVent;
            }
            else
            {
                scAirsRockInsidePuffVent(
                    toFIXED(648), -toFIXED(32), toFIXED(136));
            }
        }
    }
}

// An actor a gust carries: it rides 8 pixels above the gust, its draw order
// flickering.
static void scAirsRockInsideFollowGust(ACTOR *actor)
{
    ACTOR *target         = &actor->watchedActor->actor;

    actor->priorityFlags ^= ACTOR_PRIORITY_UNDERFOOT << (TickCount & 1);
    SET_ACTOR_POSITION(
        actor, target->x.fixed, target->y.fixed + toFIXED(8), target->z.fixed);
}

static void scAirsRockInsideSpiralGust(ACTOR *actor);

// The actor the gust is cast at: the field effect's target.
#define TARGET(effect)    ((effect)->target)

// The half metatile where a gust drops what it carries: x in the high half and
// z in the low.
#define GUST_DROP(x, z)   (((x) / 8 << 16) | (z) / 8)
#define GUST_DROP_X(drop) ((drop) >> 16)

// The gust picks up an actor it passes over, to drop it at `at` (GUST_DROP).
#define PICK_UP(actor, at)                                                     \
    do                                                                         \
    {                                                                          \
        (actor)->watchedActor   = (FIELD_OBJECT *)gust;                        \
        (actor)->update         = scAirsRockInsideFollowGust;                  \
        (actor)->motionFlags    = 0;                                           \
        (actor)->priorityFlags &= ~ACTOR_PRIORITY_AUTOMATIC;                   \
        fdActorSetSpriteFlags(actor, 0);                                       \
        (actor)->sprite->image.priority = gust->sprite->image.priority;        \
        gust->watchedActor              = (FIELD_OBJECT *)(actor);             \
        carried                         = (at);                                \
    } while (0)

// One shake of the walls, with the grinding of a gate.
#define SHAKE()                                                                \
    (slSoundPlay(SE_GATE_MOVE),                                                \
     fdMapGridSetShake(5, 5, 1),                                               \
     fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9))

// Whirlwind on a Wind Stone: a gust rises from it and blows away from the
// leader until a wall or something on the overhead layer stops it, carrying the
// room's pillar or statue it passes (GUST_DROP). A golden barrier in its way is
// blown away, and the turning bridge it reaches turns with a shake, unless the
// turning bridge room's pillar stands on it.
static void scAirsRockInsideBlowGust(void)
{
    ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    FIELD_EFFECT_STATE *effect = RamHeapSlots->fieldEffectState;
    ACTOR              *gust, *spark, *actor;
    VECTOR3             velocity;
    EFFECT_OPTIONS      glints, dust;
    CELL                direction, metatile;
    Sint32              i, steps = 0, carried;
    Sint32              x, z;
    Sint32              hit = 0;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    slSoundPlay(SE_RUSH);
    gust = slImportActorCreate(
        SPRITE_WHIRLWIND, leader->x.fixed, leader->y.fixed, leader->z.fixed);
    fdActorSelectAnimation(gust, 2);
    fdActorSetSpriteFlags(gust, 0);
    gust->scaleX                 = toFIXED(17) / 10;
    gust->scaleY                 = toFIXED(1) / 5;
    gust->motionFlags            = 0;
    gust->sprite->image.priority = TARGET(effect)->sprite->image.priority;
    fdActorSetMoveTarget(gust,
                         TARGET(effect)->x.fixed,
                         TARGET(effect)->y.fixed,
                         TARGET(effect)->z.fixed - toFIXED(1));
    gust->groundHeight = fdMapGetTerrainHeight(0, gust->x.fixed, gust->z.fixed);
    while (gust->scaleY < toFIXED(13) / 10)
    {
        gust->scaleY += toFIXED(1) / 10;
        scFieldScriptWait(1);
    }
    fdActorWaitForMove(gust);
    gust->z.fixed = TARGET(effect)->z.fixed - toFIXED(1);
    while (gust->scaleY < toFIXED(18) / 10)
    {
        if ((TickCount & 3) == 0)
        {
            spark                 = slImportActorCreate(SPRITE_PARTICLE,
                                        TARGET(effect)->x.fixed,
                                        TARGET(effect)->y.fixed,
                                        TARGET(effect)->z.fixed);
            spark->priorityFlags |= ACTOR_PRIORITY_AUTOMATIC;
            spark->motionFlags    = 0;
            spark->groundHeight =
                fdMapGetTerrainHeight(0, spark->x.fixed, spark->z.fixed);
            spark->bounce     = spark->x.fixed;
            spark->gravity    = toFIXED(4) / 5;
            spark->sceneWord  = spark->z.fixed;
            spark->speedLimit = slRandom() & 0xffff;
            fdActorSelectAnimation(spark, 7);
            fdActorStartScript(spark, FieldEffectMediumScript);
            fdActorSetSpriteFlags(spark, 0);
            fdActorSetSpriteColor(spark, SPRITE_COLOR_RBG);
            spark->update = scAirsRockInsideSpiralGust;
        }
        if (TickCount & 1)
        {
            gust->scaleX += toFIXED(1) / 100;
            gust->scaleY += toFIXED(1) / 100;
            fdActorSetSpriteColor(TARGET(effect), SPRITE_COLOR_HIDDEN);
        }
        else
        {
            fdActorSetSpriteColor(TARGET(effect), SPRITE_COLOR_GBR);
        }
        scFieldScriptWait(1);
    }
    fdActorSetSpriteColor(TARGET(effect), SPRITE_COLOR_NORMAL);
    slSoundPlay(SE_WHOOSH);
    metatile.x = FIELD_METATILE(TARGET(effect)->x.fixed);
    metatile.z = FIELD_METATILE(TARGET(effect)->z.fixed);
    if (FIELD_METATILE(leader->x.fixed) < metatile.x)
    {
        direction.x = 1;
        direction.z = 0;
    }
    else if (FIELD_METATILE(leader->x.fixed) > metatile.x)
    {
        direction.x = -1;
        direction.z = 0;
    }
    else if (FIELD_METATILE(leader->z.fixed) < metatile.z)
    {
        direction.x = 0;
        direction.z = 1;
    }
    else
    {
        direction.x = 0;
        direction.z = -1;
    }
    do
    {
        hit = scMapMetatileGetAttributes(
            MAPGRID_LAYER_OVERHEAD, metatile.x, metatile.z);
        hit >>= 8;
        if (fdMapGetTerrainHeight(2,
                                  FIELD_METATILE_ORIGIN(metatile.x),
                                  FIELD_METATILE_ORIGIN(metatile.z))
            != gust->groundHeight)
            hit = 0;
        metatile.x += direction.x;
        metatile.z += direction.z;
        steps      += 2;
    } while (hit == 0);
    scMapMetatileGetAttributes(MAPGRID_LAYER_OVERHEAD, metatile.x, metatile.z);
    steps -= 2;
    x      = FIXEDtoINT(TARGET(effect)->x.fixed) + ((steps * direction.x) << 3);
    z      = FIXEDtoINT(TARGET(effect)->z.fixed) + ((steps * direction.z) << 3);
    gust->sprite->image.priority = 1;
    // metatile takes the gust's target in pixels: the ROM stores both words in
    // metatile's slots before the move, though nothing reads them.
    metatile.x                   = x;
    metatile.z                   = z;
    gust->speedLimit             = toFIXED(4);
    gust->acceleration           = toFIXED(4);
    fdActorSetMoveTarget(
        gust, INTtoFIXED(metatile.x), gust->y.fixed, INTtoFIXED(metatile.z));
    fdCameraSetSpeedAndAcceleration(5, 5);
    fdCameraMoveToFX(toFIXED(x), -1, toFIXED(z), 1);
    carried = 0;
    while (fdActorHasArrived(gust) == 0)
    {
        if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_TURNING_BRIDGE)
        {
            actor = fdActorGetById(ACTOR_TURNING_BRIDGE_PILLAR);
            if (FIELD_HALF_METATILE(gust->x.fixed)
                    == FIELD_HALF_METATILE(actor->x.fixed)
                && carried == 0)
                PICK_UP(actor, GUST_DROP(312, 296));
        }
        else if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_FACE_VENTS)
        {
            actor = fdActorGetById(ACTOR_FACE_VENTS_SECOND_PILLAR);
            if (FIELD_METATILE(gust->x.fixed) == FIELD_METATILE(actor->x.fixed)
                && FIELD_METATILE(gust->z.fixed)
                       == FIELD_METATILE(actor->z.fixed)
                && carried == 0)
                PICK_UP(actor, GUST_DROP(328, 840));
        }
        else if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_WIND_STONE)
        {
            actor = fdActorGetById(ACTOR_WIND_STONE_STATUE);
            if (FIELD_METATILE(gust->x.fixed) == FIELD_METATILE(actor->x.fixed)
                && FIELD_METATILE(gust->z.fixed)
                       == FIELD_METATILE(actor->z.fixed)
                && carried == 0)
                PICK_UP(actor, GUST_DROP(120, 408));
        }
        if ((TickCount & 1) == 0)
        {
            glints.priority = 1;
            glints.type     = SPRITE_GLINT;
            glints.palette  = 2;
            velocity.x = slCos((TickCount & 0x1ff) * (TRIG_TURN / 16)) << 1;
            velocity.y = gust->y.fixed + toFIXED(slRandom() & 31);
            velocity.z = slSin((TickCount & 0x1ff) * (TRIG_TURN / 16));
            scFieldEffectSpawn(gust->x.fixed,
                               velocity.y,
                               gust->z.fixed,
                               velocity.x,
                               0,
                               velocity.z,
                               EFFECT_USE_TYPE | EFFECT_USE_PRIORITY
                                   | EFFECT_USE_PALETTE,
                               &glints);
        }
        scFieldScriptWait(1);
    }
    if (carried != 0)
    {
        actor              = &gust->watchedActor->actor;
        actor->x.fixed     = FIELD_HALF_METATILE_ORIGIN(GUST_DROP_X(carried));
        // The x half shifts out, leaving the z one.
        actor->z.fixed     = FIELD_HALF_METATILE_ORIGIN(carried);
        actor->velocityY   = toFIXED(8);
        actor->update      = 0;
        actor->motionFlags = ACTOR_FALLS;
        actor->priorityFlags |= ACTOR_PRIORITY_AUTOMATIC;
        actor->priorityFlags &=
            ~(ACTOR_PRIORITY_UNDERFOOT | ACTOR_PRIORITY_OVERHEAD);
        fdActorSetSpriteFlags(actor, 1);
        scSetActorSpritePriority(actor, 2);
        if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_TURNING_BRIDGE)
        {
            actor->groundHeight = -toFIXED(32);
            fdMapGridCopyMetatileAttributes(19, 16, 1, 1, 19, 18);
            slGameFlagSet(FLAG_AIRS_ROCK_TURNING_BRIDGE_PILLAR_MOVED);
        }
        else if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_FACE_VENTS)
        {
            fdMapGridCopyMetatileAttributes(19, 38, 1, 1, 20, 38);
            scActorWaitUntilLanded(actor);
            slSynch(1);
            scActorWaitUntilLanded(actor);
            actor->motionFlags  = 0;
            actor->groundHeight = 0;
            actor->y.fixed      = 0;
            fdMapGridSetMetatileHeight(toFIXED(320), toFIXED(832), 0, 4);
        }
        else if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_WIND_STONE)
        {
            scActorWaitUntilLanded(actor);
            slSynch(1);
            scActorWaitUntilLanded(actor);
            fdActorSetSpriteFlags(actor, 0);
            actor->motionFlags  = 0;
            actor->groundHeight = 0;
            actor->y.fixed      = 0;
            fdMapGridSetMetatileHeight(toFIXED(120), toFIXED(408), 0, 4);
            if (slGameFlagGet(FLAG_AIRS_ROCK_ENTRANCE_STATUE_WOKEN))
                scAirsRockInsideWakeStatue(actor, 60, 0);
        }
    }
    if (hit == METATILE_BEHAVIOR_WALL)
    {
        slSoundPlay(SE_WHOOSH);
    }
    else
    {
        metatile.x         = FIXEDtoINT(gust->x.fixed) + direction.x * 48;
        metatile.z         = FIXEDtoINT(gust->z.fixed) + direction.z * 48;
        gust->speedLimit   = toFIXED(1) / 2;
        gust->acceleration = toFIXED(1) / 2;
        scFieldActorSetMoveTargetFX(gust,
                                    INTtoFIXED(metatile.x),
                                    gust->y.fixed,
                                    INTtoFIXED(metatile.z));
        hit -= METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_GUST_STOP;
        i    = 0;
        while (fdActorHasArrived(gust) == 0)
        {
            if (hit > GUST_STOP_LAST_BARRIER)
                goto shrink;
            if (i == 0)
            {
                slSoundPlay(SE_GUST);
                i = 1;
            }
            if ((TickCount & 1) == 0)
            {
                dust.priority    = 1;
                dust.startScaleX = dust.startScaleY =
                    (slRandom() & 0xffff) + toFIXED(1);
                velocity.x = slCos((TickCount & 0x1ff) * (TRIG_TURN / 16)) << 1;
                velocity.y = toFIXED(1);
                velocity.z = slSin((TickCount & 0x1ff) * (TRIG_TURN / 16));
                scFieldEffectSpawn(gust->x.fixed,
                                   gust->y.fixed,
                                   gust->z.fixed,
                                   velocity.x,
                                   velocity.y,
                                   velocity.z,
                                   EFFECT_USE_START_SCALE | EFFECT_USE_PRIORITY,
                                   &dust);
            }
            if ((TickCount & 3) == 0)
            {
                if (MainRoutineStateWork.next
                    == SCENE_AIRS_ROCK_INSIDE_TIGHTROPES)
                {
                    slGameFlagSet(FLAG_TIGHTROPES_GUST_PATH_CLEARED);
                    metatile.x = FIELD_METATILE(gust->x.fixed) + 64;
                    metatile.z = FIELD_METATILE(gust->z.fixed);
                    fdMapGridCopyMetatileTilesIndicesRect(
                        90, 25, metatile.x + 1, metatile.z, 1, 3);
                    fdMapGridCopyMetatileTilesIndicesRect(21, 88, 24, 89, 1, 2);
                    fdMapCopyMetatileAttributeRect(23, 92, 2, 1, 23, 89);
                    fdMapCopyMetatileAttributeRect(18, 33, 2, 1, 23, 25);
                }
                else if (MainRoutineStateWork.next
                         == SCENE_AIRS_ROCK_INSIDE_PAIRED_STAKES)
                {
                    metatile.x = FIELD_METATILE(gust->x.fixed);
                    metatile.z =
                        FIELD_METATILE(gust->z.fixed - gust->y.fixed) + 64;
                    if (hit == GUST_STOP_PAIRED_STAKES_NORTH_BARRIER)
                    {
                        slGameFlagSet(
                            FLAG_PAIRED_STAKES_NORTH_BARRIER_BLOWN_AWAY);
                        fdMapGridCopyMetatileTilesIndicesRect(
                            39, 82, metatile.x, metatile.z, 1, 1);
                        fdMapCopyMetatileAttributeRect(39, 82, 1, 1, 38, 82);
                        fdMapGridCopyMetatileAttributes(38, 19, 1, 1, 38, 18);
                    }
                    else
                    {
                        slGameFlagSet(
                            FLAG_PAIRED_STAKES_SOUTH_BARRIER_BLOWN_AWAY);
                        fdMapGridCopyMetatilesTo(
                            39, 82, metatile.x, metatile.z, 1, 1);
                        fdMapGridCopyMetatileAttributes(38, 98, 1, 1, 38, 99);
                        fdMapGridCopyMetatileAttributes(38, 35, 1, 1, 38, 37);
                    }
                }
                else if (MainRoutineStateWork.next
                         == SCENE_AIRS_ROCK_INSIDE_WIND_STONE)
                {
                    slGameFlagSet(FLAG_WIND_STONE_BARRIER_BLOWN_AWAY);
                    metatile.x = FIELD_METATILE(gust->x.fixed);
                    fdMapGridCopyMetatilesTo(15, 80, metatile.x, 77, 1, 3);
                    fdMapGridCopyMetatileAttributes(15, 80, 1, 1, 15, 79);
                    fdMapGridCopyMetatileAttributes(17, 15, 2, 1, 15, 15);
                }
                fdMapGridCenterOnFollowedPoint();
            }
            scFieldScriptWait(1);
        }
        slSoundPlay(SE_STOP_EXIT_SE);
    }
shrink:
    gust->acceleration = 0;
    gust->speedLimit   = 0;
    gust->targetZ      = 0;
    gust->targetY      = 0;
    gust->targetX      = 0;
    for (i = 0; i != 8; i++)
    {
        gust->scaleX  -= toFIXED(3) / 20;
        gust->scaleY  -= toFIXED(1) / 4;
        gust->y.fixed += toFIXED(7) / 2;
        scFieldScriptWait(1);
    }
    fdActorRelease(gust);
    if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_TIGHTROPES)
    {
        if (hit == GUST_STOP_BRIDGE_NORTH_SOUTH)
        {
            SHAKE();
            fdMapGridCopyMetatilesTo(79, 64, 29, 85, 5, 7);
            scFieldScriptWait(30);
            SHAKE();
            fdMapGridCopyMetatilesTo(69, 64, 29, 85, 5, 7);
            fdMapGridCopyMetatileAttributes(46, 20, 5, 5, 29, 21);
            fdMapGridCopyMetatileAttributes(32, 89, 1, 1, 31, 89);
            fdMapGridCopyMetatileAttributes(50, 86, 1, 1, 33, 87);
            slGameFlagSet(FLAG_TIGHTROPES_BRIDGE_TURNED);
        }
        else if (hit == GUST_STOP_BRIDGE_EAST_WEST)
        {
            SHAKE();
            fdMapGridCopyMetatilesTo(74, 64, 29, 85, 5, 7);
            scFieldScriptWait(30);
            SHAKE();
            fdMapGridCopyMetatilesTo(64, 64, 29, 85, 5, 7);
            fdMapGridCopyMetatileAttributes(52, 20, 5, 5, 29, 21);
            fdMapGridCopyMetatileAttributes(33, 88, 1, 1, 33, 87);
            fdMapGridCopyMetatileAttributes(48, 88, 1, 1, 31, 89);
            slGameFlagClear(FLAG_TIGHTROPES_BRIDGE_TURNED);
        }
    }
    else if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_TURNING_BRIDGE)
    {
        if (hit == GUST_STOP_BRIDGE_NORTH_SOUTH)
        {
            SHAKE();
            fdMapGridCopyMetatilesTo(79, 64, 32, 79, 5, 7);
            if (FIELD_HALF_METATILE(
                    fdActorGetById(ACTOR_TURNING_BRIDGE_PILLAR)->x.fixed)
                == TURNING_BRIDGE_PILLAR_ON_BRIDGE_X)
            {
                velocity.x =
                    fdActorGetById(ACTOR_TURNING_BRIDGE_PILLAR)->x.fixed
                    - toFIXED(8);
                velocity.y =
                    fdActorGetById(ACTOR_TURNING_BRIDGE_PILLAR)->y.fixed;
                velocity.z =
                    fdActorGetById(ACTOR_TURNING_BRIDGE_PILLAR)->z.fixed
                    + toFIXED(8);
                fdActorSetSpritePriority(ACTOR_TURNING_BRIDGE_PILLAR, 2);
                for (i = 0; i != 8; i++)
                {
                    dust.priority = 1;
                    scFieldEffectSpawn(velocity.x + toFIXED(slRandom() & 15),
                                       velocity.y + toFIXED(slRandom() & 31),
                                       velocity.z,
                                       0,
                                       0,
                                       -(toFIXED(1) / 2),
                                       EFFECT_USE_PRIORITY,
                                       &dust);
                }
                slSynch(30);
                SHAKE();
                fdMapGridCopyMetatilesTo(64, 64, 32, 79, 5, 7);
                fdActorGetById(ACTOR_TURNING_BRIDGE_PILLAR)->priorityFlags |=
                    ACTOR_PRIORITY_AUTOMATIC;
            }
            else
            {
                scFieldScriptWait(30);
                SHAKE();
                fdMapGridCopyMetatilesTo(69, 64, 32, 79, 5, 7);
                fdMapGridCopyMetatileAttributes(49, 15, 5, 5, 32, 15);
                fdMapGridCopyMetatileAttributes(33, 82, 1, 1, 34, 82);
                fdMapGridCopyMetatileAttributes(52, 81, 1, 1, 36, 81);
                slGameFlagClear(FLAG_TURNING_BRIDGE_TURNED);
            }
        }
        else if (hit == GUST_STOP_BRIDGE_EAST_WEST)
        {
            SHAKE();
            if (FIELD_HALF_METATILE(
                    fdActorGetById(ACTOR_TURNING_BRIDGE_PILLAR)->x.fixed)
                == TURNING_BRIDGE_PILLAR_ON_BRIDGE_X)
            {
                velocity.x =
                    fdActorGetById(ACTOR_TURNING_BRIDGE_PILLAR)->x.fixed
                    - toFIXED(8);
                velocity.y =
                    fdActorGetById(ACTOR_TURNING_BRIDGE_PILLAR)->y.fixed;
                velocity.z =
                    fdActorGetById(ACTOR_TURNING_BRIDGE_PILLAR)->z.fixed;
                for (i = 0; i != 8; i++)
                {
                    dust.priority = 1;
                    scFieldEffectSpawn(velocity.x + toFIXED(slRandom() & 15),
                                       velocity.y,
                                       velocity.z - toFIXED(slRandom() & 31),
                                       0,
                                       0,
                                       -(toFIXED(1) / 2),
                                       EFFECT_USE_PRIORITY,
                                       &dust);
                }
                slSynch(20);
            }
            else
            {
                fdMapGridCopyMetatilesTo(79, 64, 32, 79, 5, 7);
                slSoundPlay(SE_GATE_MOVE);
                scFieldScriptWait(30);
                SHAKE();
                fdMapGridCopyMetatilesTo(64, 64, 32, 79, 5, 7);
                fdMapGridCopyMetatileAttributes(49, 21, 5, 5, 32, 15);
                fdMapGridCopyMetatileAttributes(35, 81, 1, 1, 36, 81);
                fdMapGridCopyMetatileAttributes(50, 82, 1, 1, 34, 82);
                slGameFlagSet(FLAG_TURNING_BRIDGE_TURNED);
            }
        }
    }
    scFieldScriptWait(30);
    fdCameraMoveToActorById(MainRoutineStateWork.leaderActorId, 1);
    fdCameraWaitForArrival();
    fdScriptEnd();
}

static SCENE_ENTRANCE AirsRockInsideEntrances[];
static SCENE_ENTRANCE AirsRockInsideHallEntrances[];

const SCENE_ENTRANCE *scGetEntrances(void)
{
    if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_HALL)
        return AirsRockInsideHallEntrances;
    return AirsRockInsideEntrances;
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
    if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_HALL)
        return AirsRockInsideHallPlacements;
    if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_ENTRANCE)
        return AirsRockInsideEntrancePlacements;
    if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_STATUES)
        return AirsRockInsideStatuesPlacements;
    if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_TIGHTROPES)
        return AirsRockInsideTightropesPlacements;
    if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_REVEAL_TABLET)
        return AirsRockInsideRevealTabletPlacements;
    if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_TURNING_BRIDGE)
        return AirsRockInsideTurningBridgePlacements;
    if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_PAIRED_STAKES)
        return AirsRockInsidePairedStakesPlacements;
    if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_FACE_VENTS)
        return AirsRockInsideFaceVentsPlacements;
    if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_WIND_STONE)
        return AirsRockInsideWindStonePlacements;
    return AirsRockInsidePlacements;
}

// Nothing visible of its own: once Felix stands still on a new metatile, the
// stepping stone he last stood on is drawn as before; in the Reveal tablet
// room, leaving a metatile with a collision code raises CUE_LEFT_METATILE plus
// the code, which for a vanishing stone is its cue (CUE_FIRST_VANISHING_STONE
// on).
static void scAirsRockInsideRestoreMetatileBehindLeader(void)
{
    ACTOR       *actor = fdActorGetById(fdPartyGetLeaderActor());
    Sint32       x     = FIELD_METATILE(actor->x.fixed);
    Sint32       z     = FIELD_METATILE(actor->z.fixed);
    Sint32       key   = METATILE_KEY(x, z);
    Sint32       last;
    Sint32       value;
    FIELD_STATE *state;

    if (actor->velocityX != 0 || actor->velocityZ != 0)
        return;
    last = AirsRockInsideStampedMetatile;
    if (last == -1 || key == last)
        return;
    x                             = METATILE_KEY_X(last);
    z                             = METATILE_KEY_Z(last);
    AirsRockInsideStampedMetatile = -1;
    fdMapGridCopyMetatilesLayered(73,
                                  72,
                                  AirsRockInsideStampedWidth,
                                  AirsRockInsideStampedHeight,
                                  AirsRockInsideStampedX,
                                  AirsRockInsideStampedZ);
    if (MainRoutineStateWork.next != SCENE_AIRS_ROCK_INSIDE_REVEAL_TABLET)
        return;
    state = RamHeapSlots->fieldState;
    value =
        METATILE_CODE(scMapMetatileGetAttributes(MAPGRID_LAYER_OVERHEAD, x, z));
    if (value != 0)
    {
        state->raisedCue = CUE_LEFT_METATILE + value;
    }
}

// Starts scAirsRockInsideRestoreMetatileBehindLeader with no metatile stamped
// yet.
static void scAirsRockInsideStartRestoringMetatiles(void)
{
    Sint32 value                  = -1;

    AirsRockInsideStampedMetatile = value;
    slSetEvent(scAirsRockInsideRestoreMetatileBehindLeader, EVENT_PASS_TICK);
}

// As Felix steps onto one of the yellow stepping stones marked with a diamond,
// in the great hall and the rooms around it, the stone is drawn again under his
// feet, in front of what lies behind it, so that he is seen standing on it;
// nothing else changes. The stone goes back to its own picture once he has left
// it (scAirsRockInsideRestoreMetatileBehindLeader).
//
// The metatiles under him are saved at (73, 72) and the stone's picture kept at
// (70, 72) is copied in their place.
static void scAirsRockInsideStampMetatileUnderLeader(void)
{
    ACTOR *actor    = fdActorGetById(fdPartyGetLeaderActor());
    Sint32 x        = FIELD_METATILE(actor->x.fixed);
    Sint32 y        = FIELD_METATILE(actor->y.fixed);
    Sint32 z        = FIELD_METATILE(actor->z.fixed);
    Sint32 metatile = METATILE_KEY(x, z);
    Sint32 scene;

    if (metatile == AirsRockInsideStampedMetatile)
        return;
    AirsRockInsideStampedMetatile = metatile;
    AirsRockInsideStampedWidth    = 1;
    AirsRockInsideStampedHeight   = 2;
    scene                         = MainRoutineStateWork.next;
    if (scene == SCENE_AIRS_ROCK_INSIDE_HALL
        || scene == SCENE_AIRS_ROCK_INSIDE_ENTRANCE
        || scene == SCENE_AIRS_ROCK_INSIDE_STATUES)
    {
        AirsRockInsideStampedX = x;
        AirsRockInsideStampedZ = z - y + 64;
    }
    else if (scene == SCENE_AIRS_ROCK_INSIDE_REVEAL_TABLET
             || scene == SCENE_AIRS_ROCK_INSIDE_TURNING_BRIDGE
             || scene == SCENE_AIRS_ROCK_INSIDE_PAIRED_STAKES
             || scene == SCENE_AIRS_ROCK_INSIDE_WIND_STONE)
    {
        AirsRockInsideStampedX = x + 64;
        AirsRockInsideStampedZ = z - y;
    }
    fdMapGridCopyMetatilesLayered(AirsRockInsideStampedX,
                                  AirsRockInsideStampedZ,
                                  AirsRockInsideStampedWidth,
                                  AirsRockInsideStampedHeight,
                                  73,
                                  72);
    fdMapGridCopyMetatilesLayered(70,
                                  72,
                                  AirsRockInsideStampedWidth,
                                  AirsRockInsideStampedHeight,
                                  AirsRockInsideStampedX,
                                  AirsRockInsideStampedZ);
}

// The same for the stepping stones of a second kind, in the hall, the entrance
// room, the Reveal tablet's room and the turning bridge room: the stone is
// drawn again under Felix's feet from the picture kept at (71, 72).
static void scAirsRockInsideStampOtherMetatileUnderLeader(void)
{
    ACTOR *actor    = fdActorGetById(fdPartyGetLeaderActor());
    Sint32 x        = FIELD_METATILE(actor->x.fixed);
    Sint32 y        = FIELD_METATILE(actor->y.fixed);
    Sint32 z        = FIELD_METATILE(actor->z.fixed);
    Sint32 metatile = METATILE_KEY(x, z);
    Sint32 scene;

    if (metatile == AirsRockInsideStampedMetatile)
        return;
    AirsRockInsideStampedMetatile = metatile;
    AirsRockInsideStampedWidth    = 1;
    AirsRockInsideStampedHeight   = 2;
    scene                         = MainRoutineStateWork.next;
    if (scene == SCENE_AIRS_ROCK_INSIDE_HALL
        || scene == SCENE_AIRS_ROCK_INSIDE_ENTRANCE)
    {
        AirsRockInsideStampedX = x;
        AirsRockInsideStampedZ = z - y + 64;
    }
    else if (scene == SCENE_AIRS_ROCK_INSIDE_REVEAL_TABLET
             || scene == SCENE_AIRS_ROCK_INSIDE_TURNING_BRIDGE)
    {
        AirsRockInsideStampedX = x + 64;
        AirsRockInsideStampedZ = z - y;
    }
    fdMapGridCopyMetatilesLayered(AirsRockInsideStampedX,
                                  AirsRockInsideStampedZ,
                                  AirsRockInsideStampedWidth,
                                  AirsRockInsideStampedHeight,
                                  73,
                                  72);
    fdMapGridCopyMetatilesLayered(71,
                                  72,
                                  AirsRockInsideStampedWidth,
                                  AirsRockInsideStampedHeight,
                                  AirsRockInsideStampedX,
                                  AirsRockInsideStampedZ);
}

// As Felix steps onto a stepping stone stacked on another, three metatiles of
// the picture under him are saved at (73, 72) and the stack's picture kept at
// (72, 72) is drawn in their place.
#define DEFINE_AIRS_ROCK_INSIDE_TRACK_LEADER_METATILE(name, n1)                \
    static void name(void)                                                     \
    {                                                                          \
        ACTOR *actor = fdActorGetById(fdPartyGetLeaderActor());                \
        Sint32 x     = FIELD_METATILE(actor->x.fixed);                         \
        Sint32 y     = FIELD_METATILE(actor->y.fixed);                         \
        Sint32 z     = FIELD_METATILE(actor->z.fixed);                         \
        Sint32 key   = METATILE_KEY(x, z);                                     \
        if (key != AirsRockInsideStampedMetatile)                              \
        {                                                                      \
            AirsRockInsideStampedMetatile = key;                               \
            AirsRockInsideStampedWidth    = 1;                                 \
            AirsRockInsideStampedHeight   = 3;                                 \
            AirsRockInsideStampedX        = x;                                 \
            AirsRockInsideStampedZ        = z - y + n1;                        \
            fdMapGridCopyMetatilesLayered(                                     \
                x, AirsRockInsideStampedZ, 1, 3, 73, 72);                      \
            fdMapGridCopyMetatilesLayered(72,                                  \
                                          72,                                  \
                                          AirsRockInsideStampedWidth,          \
                                          AirsRockInsideStampedHeight,         \
                                          AirsRockInsideStampedX,              \
                                          AirsRockInsideStampedZ);             \
        }                                                                      \
    }

// As Felix steps onto one of the stacked stepping stones in the great hall, the
// stack is drawn again under his feet, in front of the wall behind it, so that
// he is seen standing on top of it; nothing else changes.
DEFINE_AIRS_ROCK_INSIDE_TRACK_LEADER_METATILE(
    scAirsRockInsideStampTallMetatileUnderLeader, 64)

// The same for the stacked stepping stones one row nearer the screen.
DEFINE_AIRS_ROCK_INSIDE_TRACK_LEADER_METATILE(
    scAirsRockInsideStampTallMetatileUnderLeaderNearer, 63)

// A burst of eight puffs of dust around x, z, and the walls shake.
static void scAirsRockInsideBurstDust(Sint32 x, Sint32 z)
{
    EFFECT_OPTIONS options;
    VECTOR3        spawn;
    Sint32         i;

    options.priority     = 1;
    options.startScaleX  = toFIXED(2);
    options.startScaleY  = toFIXED(2);
    options.targetScaleX = toFIXED(1) / 2;
    options.targetScaleY = toFIXED(1) / 2;
    for (i = 0; i != 8; i++)
    {
        spawn.x = x + toFIXED(slRandom() & 63) - toFIXED(32);
        spawn.y = (slRandom() & 15) << 12;
        spawn.z = z + toFIXED(slRandom() & 7) - toFIXED(16);
        scFieldEffectSpawn(spawn.x,
                           0,
                           spawn.z,
                           0,
                           spawn.y,
                           0,
                           EFFECT_SCALE_TO_TARGET | EFFECT_USE_START_SCALE
                               | EFFECT_USE_PRIORITY | 1,
                           &options);
    }
    fdMapGridSetShake(5, 7, 1);
    fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
}

// The sparks scAirsRockInsideScatterSparks raises, 5 ticks apart.
enum
{
    SCATTERED_SPARKS = 12
};

// Sparks rise one after another around x, z.
static void scAirsRockInsideScatterSparks(Sint32 x, Sint32 z)
{
    EFFECT_OPTIONS options;
    VECTOR3        pos;
    Sint32         i;

    options.type        = SPRITE_PARTICLE;
    options.priority    = 1;
    options.startScaleX = toFIXED(4) / 5;
    options.startScaleY = toFIXED(3);
    for (i = 0; i != SCATTERED_SPARKS; i++)
    {
        pos.x = x + toFIXED(slRandom() & 31) - toFIXED(16);
        pos.y = toFIXED(4);
        pos.z = z;
        scFieldEffectSpawn(pos.x,
                           0,
                           pos.z,
                           0,
                           pos.y,
                           0,
                           EFFECT_USE_TYPE | EFFECT_USE_START_SCALE
                               | EFFECT_USE_PRIORITY,
                           &options);
        scFieldScriptWait(5);
    }
}

// A gust's spark: circles the centre kept in bounce and sceneWord, a lap every
// 32 ticks, its radius growing as it rises above the ground.
static void scAirsRockInsideSpiralGust(ACTOR *actor)
{
    FIXED radius = ((actor->y.fixed - actor->groundHeight) >> 1) + toFIXED(16);

    actor->x.fixed =
        actor->bounce
        + slMulFX(slCos((actor->speedLimit & 0xff) * (TRIG_TURN / 32)), radius);
    actor->z.fixed =
        actor->sceneWord
        + slMulFX(slSin((actor->speedLimit & 0xff) * (TRIG_TURN / 32)), radius)
              / 3;
    actor->y.fixed += actor->gravity;
    actor->speedLimit++;
}

// A spark: circles the centre kept in bounce and sceneWord on an ellipse twice
// as wide as deep, the radius growing with its height; it rises by its gravity
// each tick and turns blue (SPRITE_COLOR_BLUE_TINT) and back every two ticks.
static void scAirsRockInsideSpiralSpark(ACTOR *actor)
{
    FIXED  y = actor->y.fixed;
    Sint32 phase;
    FIXED  radius;

    phase  = actor->speedLimit;
    radius = toFIXED(12) + (y >> 2);
    actor->x.fixed =
        actor->bounce
        + slMulFX(slCos((phase & 0xff) * (TRIG_TURN / 32)), radius) * 2;
    actor->z.fixed =
        actor->sceneWord
        + slMulFX(slSin((actor->speedLimit & 0xff) * (TRIG_TURN / 32)), radius);
    actor->y.fixed += actor->gravity;
    actor->speedLimit++;
    fdActorSetSpriteColor(actor,
                          ((TickCount & 2) >> 1) * SPRITE_COLOR_BLUE_TINT);
}

// A Whirlwind target's update while the gust gathers: it flickers to the colour
// mode in sceneCount (a SPR_COL_MODE), at the rate sceneByte sets.
static void scAirsRockInsideFlickerTarget(ACTOR *actor)
{
    Sint32 bit = ((TickCount & 3) >> actor->sceneByte) & 1;

    fdActorSetSpriteColor(actor, (Uint8)(bit * actor->sceneCount));
}

// Felix casts Whirlwind on the twister rock in the great hall: it glows, a ball
// of purple light flies north up the hall to the great stone face, whose eyes
// light red as its mouth opens with a rumble and rocks fall, and from then on
// its statues breathe whirlwinds the party can ride. The rock turns grey,
// spent.
static void scAirsRockInsideWakeHallStatue(void)
{
    Uint16 *buffer = slHeapAllocate(LIGHTNING_TILES * TILE_SIZE_4BPP);
    Uint16 *metatile;
    ACTOR  *spark;
    Uint32  i;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    REG_DISPCNT &= ~DISPCNT_BG0_ON;
    IO_WRITE16(BGCNT_SCREEN_BASE(LIGHTNING_SCREEN_BLOCK), &REG_BG0CNT);
    slDecompressTaggedLZ(slResourceGetTableEntry(RESOURCE_LIGHTNING_TILES),
                         buffer);
    slDMAXCopy(buffer,
               (void *)BG_CHAR_BLOCK(0),
               DMA_COPY_WORDS(LIGHTNING_TILES * TILE_SIZE_4BPP / 4),
               REG_DMA3);
    slHeapRelease(buffer);
    DMA_FILL16(
        0, (void *)BG_SCREEN_BLOCK(LIGHTNING_SCREEN_BLOCK), BG_SCREEN_SIZE);
    buffer = slHeapAllocate(LIGHTNING_MAP_ROWS * LIGHTNING_MAP_COLUMNS
                            * sizeof(Uint16));
    slDecompressTaggedLZ(slResourceGetTableEntry(RESOURCE_LIGHTNING_MAP),
                         buffer);
    metatile = buffer;
    // The map's tile numbers less 512.
    for (i = 0; i != LIGHTNING_MAP_ROWS * LIGHTNING_MAP_COLUMNS; i++)
    {
        *metatile &= 0xfcff;
        metatile++;
    }
    metatile = buffer;
    for (i = 0; i != LIGHTNING_MAP_ROWS; i++)
    {
        slDMAXCopy(metatile,
                   (void *)(BG_SCREEN_BLOCK(LIGHTNING_SCREEN_BLOCK)
                            + i * MAP_ROW_BYTES),
                   DMA_COPY_WORDS(LIGHTNING_MAP_COLUMNS * sizeof(Uint16) / 4),
                   REG_DMA3);
        metatile += LIGHTNING_MAP_COLUMNS;
    }
    slHeapRelease(buffer);
    slSoundPlay(SE_GLITTER);
    fdActorGetById(ACTOR_HALL_TWISTER_ROCK)->sceneCount =
        SPRITE_COLOR_BLUE_TINT;
    fdActorGetById(ACTOR_HALL_TWISTER_ROCK)->sceneByte = 1;
    fdActorGetById(ACTOR_HALL_TWISTER_ROCK)->update =
        scAirsRockInsideFlickerTarget;
    for (i = 0; i != 45; i++)
    {
        if ((TickCount & 3) == 0)
        {
            spark = slImportActorCreate(
                SPRITE_PARTICLE,
                fdActorGetById(ACTOR_HALL_TWISTER_ROCK)->x.fixed,
                fdActorGetById(ACTOR_HALL_TWISTER_ROCK)->y.fixed,
                fdActorGetById(ACTOR_HALL_TWISTER_ROCK)->z.fixed);
            spark->sprite->image.priority =
                fdActorGetById(ACTOR_HALL_TWISTER_ROCK)->sprite->image.priority;
            spark->priorityFlags |= ACTOR_PRIORITY_AUTOMATIC;
            spark->motionFlags    = 0;
            spark->bounce         = spark->x.fixed;
            spark->gravity        = toFIXED(3) / 2;
            spark->sceneWord      = spark->z.fixed;
            spark->speedLimit     = slRandom() & 0xffff;
            fdActorSelectAnimation(spark, 7);
            fdActorStartScript(spark, FieldEffectMediumScript);
            fdActorSetSpriteFlags(spark, 0);
            fdActorSetSpriteColor(spark, SPRITE_COLOR_RBG);
            spark->update = scAirsRockInsideSpiralSpark;
        }
        scFieldScriptWait(1);
    }
    fdPaletteFadeApplySource(PALETTE_TINT_NONE, PALETTES_ALL);
    fdPaletteFadeApplyTarget(PALETTE_TINT_WARM, PALETTES_ALL);
    fdPaletteFadeStartInterpolation(60);
    fdCameraFollowActor(MainRoutineStateWork.leaderActorId, 1);
    fdCameraWaitForArrival();
    fdCameraSetSpeedFX(toFIXED(1), toFIXED(1) / 8);
    fdCameraMoveToFX(toFIXED(312), -1, toFIXED(680), 1);
    fdCameraWaitForArrival();
    fdActorGetById(ACTOR_HALL_TWISTER_ROCK)->update = 0;
    fdActorSetSpriteColor(fdActorGetById(ACTOR_HALL_TWISTER_ROCK),
                          SPRITE_COLOR_GREY);
    REG_BLDALPHA      = BLEND_ALPHA(16, 16);
    REG_BLDCNT        = BLDCNT_TGT1_BG0 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL;
    BgScrollWork[0].x = -104;
    BgScrollWork[0].y = 42;
    slSynch(30);
    slSoundPlay(SE_ITEM_BREAK);
    fdPaletteFadeApplySource(PALETTE_TINT_WARM, PALETTES_ALL);
    fdPaletteFadeApplyTarget(RGB_WHITE, PALETTES_ALL);
    fdPaletteFadeStartInterpolation(1);
    slSynch(1);
    fdPaletteFadeSetSource(RGB_WHITE, PALETTES_ALL);
    fdPaletteFadeSetTarget(PALETTE_TINT_WARM, PALETTES_ALL);
    fdPaletteFadeStartInterpolation(8);
    REG_DISPCNT |= DISPCNT_BG0_ON;
    fdMapGridCopyMetatileTilesIndicesRect(64, 78, 18, 105, 3, 3);
    fdMapGridSetShake(5, 7, 1);
    fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
    for (i = 0; i != BLEND_WEIGHT_MAX * 2; i++)
    {
        REG_BLDALPHA =
            BLEND_ALPHA(BLEND_WEIGHT_MAX - (i >> 1), BLEND_WEIGHT_MAX);
        slSynch(1);
    }
    fdPaletteFadeSetSource(PALETTE_TINT_WARM, PALETTES_ALL);
    fdPaletteFadeSetTarget(PALETTE_TINT_NONE, PALETTES_ALL);
    fdPaletteFadeStartInterpolation(60);
    slSynch(30);
    slSoundPlay(SE_BOSS_ROAR);
    scAirsRockInsideBurstDust(toFIXED(312), toFIXED(720));
    fdMapGridCopyMetatilesTo(64, 78, 18, 105, 3, 5);
    fdCameraSetSpeedParams(toFIXED(3) / 2, toFIXED(3) / 16);
    fdCameraMoveToActorById(ACTOR_HALL_TWISTER_STATUE, 1);
    fdCameraWaitForArrival();
    slSoundPlay(SE_ENEMY_CRY);
    fdActorSetSpriteColorById(ACTOR_HALL_TWISTER_STATUE, SPRITE_COLOR_BLINK);
    scAirsRockInsideScatterSparks(
        fdActorGetById(ACTOR_HALL_TWISTER_STATUE)->x.fixed,
        fdActorGetById(ACTOR_HALL_TWISTER_STATUE)->z.fixed);
    fdActorConfigureSpriteColor(ACTOR_HALL_TWISTER_STATUE, SPRITE_COLOR_NORMAL);
    fdActorSetSpriteColor(fdActorGetById(ACTOR_HALL_TWISTER_STATUE),
                          SPRITE_COLOR_WHITE);
    slSynch(3);
    fdActorSetSpriteColor(fdActorGetById(ACTOR_HALL_WEST_STATUE),
                          SPRITE_COLOR_NORMAL);
    fdActorSetSpriteColor(fdActorGetById(ACTOR_HALL_EAST_STATUE),
                          SPRITE_COLOR_NORMAL);
    fdActorSetSpriteColor(fdActorGetById(ACTOR_HALL_TWISTER_STATUE),
                          SPRITE_COLOR_NORMAL);
    slSynch(40);
    scAirsRockInsideWakeStatue(fdActorGetById(ACTOR_HALL_TWISTER_STATUE), 8, 0);
    slWindowLoadGraphics();
    slPrintClear();
    mnWindowColorApply(MainRoutineStateWork.windowHue,
                       MainRoutineStateWork.windowBrightness);
    REG_BLDALPHA       = BLEND_ALPHA(8, 16);
    REG_BLDCNT         = BLDCNT_TGT1_OBJ | BLDCNT_TGT2_ALL;
    REG_DISPCNT       |= DISPCNT_BG0_ON;
    BgScrollWork[0].x  = 0;
    BgScrollWork[0].y  = 0;
    slGameFlagSet(FLAG_AIRS_ROCK_HALL_STATUE_WOKEN);
    fdScriptEnd();
}

// Walking north into the door at the top of the hall's tower: it opens with a
// thump, and the leader walks through into the Reveal tablet's room.
static void scAirsRockInsideOpenTabletRoomDoor(void)
{
    ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    Sint32 width;
    Sint32 height;

    if (METATILE_CODE(
            scMapMetatileGetAttributes(MAPGRID_LAYER_MIDDLE,
                                       FIELD_METATILE(leader->x.fixed),
                                       FIELD_METATILE(leader->z.fixed) - 1))
        != METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_TOWER_DOOR)
        return;
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    slSoundPlay(SE_THUMP);
    width  = 1;
    height = 2;
    fdMapGridCopyMetatileTilesIndicesRect(65, 76, 19, 92, width, height);
    scFieldScriptWait(8);
    fdMapGridCopyMetatileTilesIndicesRect(66, 76, 19, 92, width, height);
    scFieldScriptWait(8);
    fdMapGridCopyMetatileTilesIndicesRect(67, 76, 19, 92, width, height);
    scFieldScriptWait(8);
    fdMapGridCopyMetatileTilesIndicesRect(62, 76, 19, 92, width, height);
    scFieldScriptWait(15);
    fdActorGetById(MainRoutineStateWork.leaderActorId)->motionFlags = 0;
    fdActorGetById(MainRoutineStateWork.leaderActorId)->speedLimit =
        fdActorGetById(MainRoutineStateWork.leaderActorId)->acceleration =
            toFIXED(1) / 2;
    slSoundPlay(SE_MAP_EXIT);
    fdActorWalkToById(MainRoutineStateWork.leaderActorId, 312, 792);
    scFieldScriptWait(5);
    fdScriptSetExitRequest(
        AIRS_ROCK_INSIDE_HALL_AIRS_ROCK_INSIDE_REVEAL_TABLET);
    fdScriptEnd();
}

// Nothing visible happens of its own as Felix starts to push a pillar or a
// statue inside the rock, or casts Move on one; the game takes it off the
// metatiles it was blocking so that it can slide. In the paired stakes room it
// also smooths two metatiles' ground, and in the Wind Stone room the statue
// being moved stops breathing whirlwinds.
static void scAirsRockInsideStartPushingPillar(void)
{
    Sint16 scene = MainRoutineStateWork.next;

    if (scene == SCENE_AIRS_ROCK_INSIDE_HALL)
    {
        fdActorLiftTargetBlock(AirsRockInsideHallPillars);
    }
    else if (scene == SCENE_AIRS_ROCK_INSIDE_ENTRANCE)
    {
        fdActorLiftTargetBlock(AirsRockInsideEntrancePillars);
    }
    else if (scene == SCENE_AIRS_ROCK_INSIDE_STATUES)
    {
        fdActorLiftTargetBlock(AirsRockInsideStatuesPillars);
    }
    else if (scene == SCENE_AIRS_ROCK_INSIDE_TIGHTROPES)
    {
        fdActorLiftTargetBlock(AirsRockInsideTightropesPillars);
    }
    else if (scene == SCENE_AIRS_ROCK_INSIDE_PAIRED_STAKES)
    {
        scFieldMapGridSetMetatileHeight(toFIXED(608), toFIXED(336), 2, 0);
        fdMapGridSetMetatileHeight(toFIXED(624), toFIXED(336), 2, 0);
        fdActorLiftTargetBlock(AirsRockInsidePairedStakesPillars);
    }
    else if (scene == SCENE_AIRS_ROCK_INSIDE_FACE_VENTS)
    {
        fdActorLiftTargetBlock(AirsRockInsideFaceVentsPillars);
    }
    else if (scene == SCENE_AIRS_ROCK_INSIDE_WIND_STONE)
    {
        fdActorGetById(ACTOR_WIND_STONE_STATUE)->timer = 0;
        fdActorLiftTargetBlock(AirsRockInsideWindStonePillars);
    }
}

// Once Felix has pushed or moved a pillar or a statue inside the rock: one left
// over lower ground drops onto it with a thump, and one left in the place it
// belongs stays there on later visits, as a shortcut or a step.
//
// In the paired stakes' room and the face vents room the metatiles along the
// pillar's rows are marked or cleared again, which in the face vents room
// decides which vents it keeps still.
static void scAirsRockInsideFinishPushingPillar(void)
{
    ACTOR *pushed = ((FIELD_STATE *)RamHeapSlots->fieldState)->movedBlock;
    Sint32 x, z;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdActorPlaceMovedBlock();
    if (fdMapGetTerrainHeight(2, pushed->x.fixed, pushed->z.fixed)
        != pushed->y.fixed)
    {
        pushed->layer       = 2;
        pushed->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
        scActorWaitUntilLanded(pushed);
        slSoundPlay(SE_THUMP);
        scActorWaitUntilLanded(pushed);
        pushed->motionFlags = 0;
        pushed->layer       = 0;
    }
    x = FIELD_HALF_METATILE(pushed->x.fixed);
    z = FIELD_HALF_METATILE(pushed->z.fixed);
    if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_HALL)
    {
        if (x == 103 && z == 41)
            slGameFlagSet(FLAG_AIRS_ROCK_HALL_MOVABLE_STATUE_PLACED);
    }
    else if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_ENTRANCE)
    {
        if (x == 13 && z == 49)
            slGameFlagSet(FLAG_AIRS_ROCK_ENTRANCE_WEST_PILLAR_PLACED);
        else if (x == 41 && z == 49)
            slGameFlagSet(FLAG_AIRS_ROCK_ENTRANCE_EAST_PILLAR_PLACED);
    }
    else if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_STATUES)
    {
        if (x == 33 && z == 79)
            slGameFlagSet(FLAG_AIRS_ROCK_STATUES_FIRST_PILLAR_PLACED);
        else if (x == 77 && z == 71)
            slGameFlagSet(FLAG_AIRS_ROCK_STATUES_SECOND_PILLAR_PLACED);
        else if (x == 59 && z == 65)
            slGameFlagSet(FLAG_AIRS_ROCK_STATUES_THIRD_PILLAR_PLACED);
    }
    else if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_TIGHTROPES)
    {
        if (x == 81 && z == 37)
            slGameFlagSet(FLAG_AIRS_ROCK_TIGHTROPES_PILLAR_PLACED);
    }
    else if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_PAIRED_STAKES)
    {
        scFieldMapGridSetMetatileHeight(toFIXED(608), toFIXED(336), 2, -4);
        scFieldMapGridSetMetatileHeight(toFIXED(624), toFIXED(336), 2, -4);
        if (x == 43 && z == 87)
            slGameFlagSet(FLAG_AIRS_ROCK_PAIRED_STAKES_PILLAR_PLACED);
        if ((FIELD_HALF_METATILE(
                 fdActorGetById(ACTOR_PAIRED_STAKES_PILLAR_A)->x.fixed)
                 == 73
             && FIELD_HALF_METATILE(
                    fdActorGetById(ACTOR_PAIRED_STAKES_PILLAR_A)->z.fixed)
                    == 43)
            || (FIELD_HALF_METATILE(
                    fdActorGetById(ACTOR_PAIRED_STAKES_PILLAR_B)->x.fixed)
                    == 73
                && FIELD_HALF_METATILE(
                       fdActorGetById(ACTOR_PAIRED_STAKES_PILLAR_B)->z.fixed)
                       == 43))
            fdActorGetById(ACTOR_PAIRED_STAKES_STAKE_B)->sceneByte = 1;
        else
            fdActorGetById(ACTOR_PAIRED_STAKES_STAKE_B)->sceneByte = 0;
        if (pushed->x.fixed
                == fdActorGetById(ACTOR_PAIRED_STAKES_PILLAR_C)->x.fixed
            && pushed->z.fixed
                   == fdActorGetById(ACTOR_PAIRED_STAKES_PILLAR_C)->z.fixed)
        {
            if (x == 83 && z == 43)
                fdActorGetById(ACTOR_PAIRED_STAKES_STAKE_C)->sceneByte = 1;
            else
                fdActorGetById(ACTOR_PAIRED_STAKES_STAKE_C)->sceneByte = 0;
        }
    }
    else if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_FACE_VENTS)
    {
        if (x == 35 && z == 59)
            slGameFlagSet(FLAG_AIRS_ROCK_FACE_VENTS_FIRST_PILLAR_PLACED);
        if (x == 45 && z == 105)
            slGameFlagSet(FLAG_AIRS_ROCK_FACE_VENTS_SECOND_PILLAR_PLACED);
        if (x == 23 && z == 77)
        {
            slGameFlagSet(FLAG_SOUTHEAST_VENT_STILL);
            slGameFlagSet(FLAG_AIRS_ROCK_FACE_VENTS_THIRD_PILLAR_PLACED);
        }
        if (z == 59 && (x == 67 || x == 71 || x == 73))
            slGameFlagSet(FLAG_MIDDLE_WEST_VENT_STILL);
        if (z == 19 && (x == 75 || x == 79))
            slGameFlagSet(FLAG_NORTHEAST_VENT_STILL);
        if (x == 69 && z == 59)
            slGameFlagClear(FLAG_MIDDLE_WEST_VENT_STILL);
        if (x == 77 && z == 19)
            slGameFlagClear(FLAG_NORTHEAST_VENT_STILL);
        scMapMetatileSetAttributes(
            MAPGRID_LAYER_OVERHEAD,
            FIELD_METATILE(
                fdActorGetById(ACTOR_FACE_VENTS_FIRST_PILLAR)->x.fixed),
            FIELD_METATILE(
                fdActorGetById(ACTOR_FACE_VENTS_FIRST_PILLAR)->z.fixed),
            0);
        scMapMetatileSetAttributes(
            MAPGRID_LAYER_OVERHEAD,
            FIELD_METATILE(
                fdActorGetById(ACTOR_FACE_VENTS_SECOND_PILLAR)->x.fixed),
            FIELD_METATILE(
                fdActorGetById(ACTOR_FACE_VENTS_SECOND_PILLAR)->z.fixed),
            0);
    }
    else if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_WIND_STONE)
    {
        if (x == 45 && z == 33)
            slGameFlagSet(FLAG_AIRS_ROCK_WIND_STONE_PILLAR_PLACED);
        scMapMetatileSetAttributes(
            MAPGRID_LAYER_OVERHEAD,
            FIELD_METATILE(fdActorGetById(ACTOR_WIND_STONE_STATUE)->x.fixed),
            FIELD_METATILE(fdActorGetById(ACTOR_WIND_STONE_STATUE)->z.fixed),
            0);
    }
    fdScriptEnd();
}

// Felix casts Whirlwind on the twister rock in the entrance room: it glows, a
// ball of purple light flies north to the room's great stone face, whose eyes
// light red and whose mouth opens with a roar (the metatiles from (12, 77)
// down), and the statue below it wakes and starts breathing whirlwinds. The
// rock turns grey, spent.
static void scAirsRockInsideWakeEntranceStatue(void)
{
    Uint16 *buf = slHeapAllocate(LIGHTNING_TILES * TILE_SIZE_4BPP);
    Uint16 *metatile;
    ACTOR  *spark;
    Uint32  i;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    REG_DISPCNT &= ~DISPCNT_BG0_ON;
    IO_WRITE16(BGCNT_SCREEN_BASE(LIGHTNING_SCREEN_BLOCK), &REG_BG0CNT);
    slDecompressTaggedLZ(slResourceGetTableEntry(RESOURCE_LIGHTNING_TILES),
                         buf);
    slDMAXCopy(buf,
               (void *)BG_CHAR_BLOCK(0),
               DMA_COPY_WORDS(LIGHTNING_TILES * TILE_SIZE_4BPP / 4),
               REG_DMA3);
    slHeapRelease(buf);
    DMA_FILL16(
        0, (void *)BG_SCREEN_BLOCK(LIGHTNING_SCREEN_BLOCK), BG_SCREEN_SIZE);
    buf = slHeapAllocate(LIGHTNING_MAP_ROWS * LIGHTNING_MAP_COLUMNS
                         * sizeof(Uint16));
    slDecompressTaggedLZ(slResourceGetTableEntry(RESOURCE_LIGHTNING_MAP), buf);
    metatile = buf;
    // The map's tile numbers less 512.
    for (i = 0; i != LIGHTNING_MAP_ROWS * LIGHTNING_MAP_COLUMNS; i++)
    {
        *metatile &= 0xfcff;
        metatile++;
    }
    metatile = buf;
    for (i = 0; i != LIGHTNING_MAP_ROWS; i++)
    {
        slDMAXCopy(metatile,
                   (void *)(BG_SCREEN_BLOCK(LIGHTNING_SCREEN_BLOCK)
                            + i * MAP_ROW_BYTES),
                   DMA_COPY_WORDS(LIGHTNING_MAP_COLUMNS * sizeof(Uint16) / 4),
                   REG_DMA3);
        metatile += LIGHTNING_MAP_COLUMNS;
    }
    slHeapRelease(buf);
    slSoundPlay(SE_GLITTER);
    fdActorGetById(ACTOR_ENTRANCE_TWISTER_ROCK)->sceneCount =
        SPRITE_COLOR_BLUE_TINT;
    fdActorGetById(ACTOR_ENTRANCE_TWISTER_ROCK)->sceneByte = 1;
    fdActorGetById(ACTOR_ENTRANCE_TWISTER_ROCK)->update =
        scAirsRockInsideFlickerTarget;
    for (i = 0; i != 45; i++)
    {
        if ((TickCount & 3) == 0)
        {
            spark = slImportActorCreate(
                SPRITE_PARTICLE,
                fdActorGetById(ACTOR_ENTRANCE_TWISTER_ROCK)->x.fixed,
                fdActorGetById(ACTOR_ENTRANCE_TWISTER_ROCK)->y.fixed,
                fdActorGetById(ACTOR_ENTRANCE_TWISTER_ROCK)->z.fixed);
            spark->sprite->image.priority =
                fdActorGetById(ACTOR_ENTRANCE_TWISTER_ROCK)
                    ->sprite->image.priority;
            spark->priorityFlags |= ACTOR_PRIORITY_AUTOMATIC;
            spark->motionFlags    = 0;
            spark->bounce         = spark->x.fixed;
            spark->gravity        = toFIXED(3) / 2;
            spark->sceneWord      = spark->z.fixed;
            spark->speedLimit     = slRandom() & 0xffff;
            fdActorSelectAnimation(spark, 7);
            fdActorStartScript(spark, FieldEffectMediumScript);
            fdActorSetSpriteFlags(spark, 0);
            fdActorSetSpriteColor(spark, SPRITE_COLOR_RBG);
            spark->update = scAirsRockInsideSpiralSpark;
        }
        scFieldScriptWait(1);
    }
    fdPaletteFadeApplySource(PALETTE_TINT_NONE, PALETTES_ALL);
    fdPaletteFadeApplyTarget(PALETTE_TINT_WARM, PALETTES_ALL);
    fdPaletteFadeStartInterpolation(60);
    fdCameraFollowActor(MainRoutineStateWork.leaderActorId, 1);
    fdCameraWaitForArrival();
    fdCameraSetSpeedFX(toFIXED(1), toFIXED(1) / 8);
    fdCameraMoveToFX(toFIXED(216), -1, toFIXED(224), 1);
    fdCameraWaitForArrival();
    fdActorGetById(ACTOR_ENTRANCE_TWISTER_ROCK)->update = 0;
    fdActorSetSpriteColor(fdActorGetById(ACTOR_ENTRANCE_TWISTER_ROCK),
                          SPRITE_COLOR_GREY);
    REG_BLDALPHA      = BLEND_ALPHA(16, 16);
    REG_BLDCNT        = BLDCNT_TGT1_BG0 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL;
    BgScrollWork[0].x = -104;
    BgScrollWork[0].y = 42;
    slSynch(30);
    slSoundPlay(SE_ITEM_BREAK);
    fdPaletteFadeApplySource(PALETTE_TINT_WARM, PALETTES_ALL);
    fdPaletteFadeApplyTarget(RGB_WHITE, PALETTES_ALL);
    fdPaletteFadeStartInterpolation(1);
    slSynch(1);
    fdPaletteFadeSetSource(RGB_WHITE, PALETTES_ALL);
    fdPaletteFadeSetTarget(PALETTE_TINT_WARM, PALETTES_ALL);
    fdPaletteFadeStartInterpolation(8);
    REG_DISPCNT |= DISPCNT_BG0_ON;
    fdMapGridCopyMetatileTilesIndicesRect(68, 84, 12, 77, 3, 3);
    fdMapGridSetShake(5, 7, 1);
    fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
    for (i = 0; i != BLEND_WEIGHT_MAX * 2; i++)
    {
        REG_BLDALPHA =
            BLEND_ALPHA(BLEND_WEIGHT_MAX - (i >> 1), BLEND_WEIGHT_MAX);
        slSynch(1);
    }
    fdPaletteFadeSetSource(PALETTE_TINT_WARM, PALETTES_ALL);
    fdPaletteFadeSetTarget(PALETTE_TINT_NONE, PALETTES_ALL);
    fdPaletteFadeStartInterpolation(60);
    slSynch(30);
    slSoundPlay(SE_BOSS_ROAR);
    scAirsRockInsideBurstDust(toFIXED(216), toFIXED(301));
    fdMapGridCopyMetatilesTo(68, 84, 12, 77, 3, 6);
    fdCameraSetSpeedParams(toFIXED(3) / 2, toFIXED(3) / 16);
    fdCameraMoveToActorById(ACTOR_ENTRANCE_STATUE, 1);
    fdCameraWaitForArrival();
    slSoundPlay(SE_ENEMY_CRY);
    fdActorSetSpriteColorById(ACTOR_ENTRANCE_STATUE, SPRITE_COLOR_BLINK);
    scAirsRockInsideScatterSparks(
        fdActorGetById(ACTOR_ENTRANCE_STATUE)->x.fixed,
        fdActorGetById(ACTOR_ENTRANCE_STATUE)->z.fixed + toFIXED(32));
    fdActorConfigureSpriteColor(ACTOR_ENTRANCE_STATUE, SPRITE_COLOR_NORMAL);
    fdActorSetSpriteColor(fdActorGetById(ACTOR_ENTRANCE_STATUE),
                          SPRITE_COLOR_WHITE);
    slSynch(3);
    fdActorSetSpriteColor(fdActorGetById(ACTOR_ENTRANCE_STATUE),
                          SPRITE_COLOR_NORMAL);
    slSynch(40);
    scAirsRockInsideWakeStatue(fdActorGetById(ACTOR_ENTRANCE_STATUE), 8, 0);
    slWindowLoadGraphics();
    slPrintClear();
    mnWindowColorApply(MainRoutineStateWork.windowHue,
                       MainRoutineStateWork.windowBrightness);
    REG_BLDALPHA       = BLEND_ALPHA(8, 16);
    REG_BLDCNT         = BLDCNT_TGT1_OBJ | BLDCNT_TGT2_ALL;
    REG_DISPCNT       |= DISPCNT_BG0_ON;
    BgScrollWork[0].x  = 0;
    BgScrollWork[0].y  = 0;
    slGameFlagSet(FLAG_AIRS_ROCK_ENTRANCE_STATUE_WOKEN);
    fdScriptEnd();
}

// Walking south off the entrance room's ledge: the leader jumps down, to land
// in the hall below (scAirsRockInsideLandInHall).
static void scAirsRockInsideJumpDownLedge(void)
{
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    scPlaceTranslucentBlackActorFX(
        toFIXED(216), -toFIXED(32), toFIXED(544), SPRITE_CRATE);
    fdActorJumpDownLedge(
        MainRoutineStateWork.leaderActorId, ANIM_LEADER_SPRING, 0);
    fdScriptSetExitRequest(
        AIRS_ROCK_INSIDE_ENTRANCE_AIRS_ROCK_INSIDE_HALL_SOUTH);
    fdScriptEnd();
}

// A puff of steam from one of the vents in the statues room catches Felix north
// of the vents and, with a chime, blows him back south to metatile (23, 41) in
// front of them, without turning him round. South of them the puff does
// nothing.
static void scAirsRockInsideRideStatuesVent(void)
{

    if (fdActorGetById(MainRoutineStateWork.leaderActorId)->z.part[0].integer
        > 653)
        return;
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    slSoundPlay(SE_SOL_SANCTUM_LIGHT_UP);
    fdActorGetById(MainRoutineStateWork.leaderActorId)->steeringFlags &=
        ~ACTOR_FACES_MOTION;
    fdActorSetSpeedParams(
        MainRoutineStateWork.leaderActorId, toFIXED(4), toFIXED(2));
    fdActorMoveToAndWaitById(MainRoutineStateWork.leaderActorId, 376, 668);
    fdActorGetById(MainRoutineStateWork.leaderActorId)->steeringFlags |=
        ACTOR_FACES_MOTION;
    fdScriptEnd();
}

// A stepping stone the leader has crossed fades with a drip and is gone.
static void scAirsRockInsideVanishStone(Sint32 x, Sint32 y)
{
    ACTOR *marker;
    SPR   *sprite;
    Sint32 i, metatileX, metatileY;

    marker =
        slImportActorCreate(SPRITE_STACKED_CRATES, toFIXED(x), 0, toFIXED(y));
    REG_BLDALPHA = BLEND_ALPHA(BLEND_WEIGHT_MAX, 0);
    REG_BLDCNT   = BLDCNT_TGT1_BG2 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL;
    scSetActorSpritePriority(marker, 0);
    fdActorSetSpriteFlags(marker, 0);
    sprite                   = marker->sprite;
    sprite->image.objectMode = OBJ_MODE_WINDOW;
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    REG_WINOUT = WINOUT_WIN01_BG0 | WINOUT_WIN01_BG1 | WINOUT_WIN01_BG2
               | WINOUT_WIN01_BG3 | WINOUT_WIN01_OBJ | WINOUT_WINOBJ_ALL;
    REG_DISPCNT |= DISPCNT_OBJWIN_ON;
    slSoundPlay(SE_DRIP);
    for (i = 0; i != BLEND_WEIGHT_MAX / 2; i++)
    {
        REG_BLDALPHA = BLEND_ALPHA(BLEND_WEIGHT_MAX, i * 2);
        slSynch(1);
    }
    for (i = 0; i != BLEND_WEIGHT_MAX; i++)
    {
        REG_BLDALPHA = BLEND_ALPHA(BLEND_WEIGHT_MAX - i, BLEND_WEIGHT_MAX);
        slSynch(1);
    }
    metatileX = x >> 4;
    metatileY = (y >> 4) - 1;
    fdMapGridCopyMetatilesTo(65, 1, metatileX + 64, metatileY, 1, 2);
    scMapMetatileSetAttributes(MAPGRID_LAYER_GROUND,
                               metatileX,
                               metatileY,
                               METATILE_ATTRIBUTES(METATILE_BEHAVIOR_WALL, 0));
    fdActorRelease(marker);
    fdScriptEnd();
    REG_BLDCNT   = 0;
    REG_DISPCNT &= ~DISPCNT_OBJWIN_ON;
}

// Felix steps off one of the stepping stones that cross the Reveal tablet's
// room, and it fades away behind him with a drip, leaving a gap, for good.
// Stepping from a stone back onto the floor at either end of the row, the stone
// goes only once another already has.
//
// The floor at the ends is read as
// METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_STONES_SOUTH_END and _NORTH_END on the
// overhead layer; FLAG_STONE_VANISHED says a stone has gone, and each stone has
// its own flag.
static void scAirsRockInsideStepOffVanishingStone(void)
{
    FIELD_STATE *state = RamHeapSlots->fieldState;
    ACTOR       *leader;
    Sint32       metatile, row = 54;

    leader    = fdActorGetById(MainRoutineStateWork.leaderActorId);
    metatile  = scMapMetatileGetAttributes(MAPGRID_LAYER_OVERHEAD,
                                          FIELD_METATILE(leader->x.fixed),
                                          FIELD_METATILE(leader->z.fixed));
    // The stone's row in half metatiles: the first's is 50, each next four
    // north.
    row      -= (state->raisedCue - CUE_FIRST_VANISHING_STONE + 1) << 2;
    metatile  = METATILE_CODE(metatile);
    if (metatile != METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_STONES_SOUTH_END
        && metatile != METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_STONES_NORTH_END)
    {
        scAirsRockInsideStampMetatileUnderLeader();
        scAirsRockInsideVanishStone(264, row * 8 + 10);
        if (!fdScriptGetFlag(FLAG_STONE_VANISHED))
            slGameFlagSet(FLAG_STONE_VANISHED);
        slGameFlagSet(state->raisedCue - CUE_FIRST_VANISHING_STONE
                      + FLAG_FIRST_STONE_VANISHED);
    }
    else if (slGameFlagGet(FLAG_STONE_VANISHED))
    {
        scAirsRockInsideVanishStone(264, row * 8 + 10);
    }
}

// As Felix steps onto one of the stepping stones on row 19 of the Reveal
// tablet's room, beside its two hidden doorways, it lights up gold under his
// feet, and goes back to yellow once he has left it.
//
// Two metatiles of the overhead layer under him are saved at (73, 72) and the
// lit stone's picture kept at (70, 74) is drawn in their place.
static void scAirsRockInsideStampWideMetatileUnderLeader(void)
{
    ACTOR *actor = fdActorGetById(fdPartyGetLeaderActor());
    Sint32 x     = FIELD_METATILE(actor->x.fixed);
    Sint32 y     = FIELD_METATILE(actor->y.fixed);
    Sint32 z     = FIELD_METATILE(actor->z.fixed);
    Sint32 key   = METATILE_KEY(x, z);

    if (key != AirsRockInsideStampedMetatile)
    {
        AirsRockInsideStampedMetatile = key;
        AirsRockInsideStampedWidth    = 1;
        AirsRockInsideStampedHeight   = 2;
        AirsRockInsideStampedX        = x + 64;
        AirsRockInsideStampedZ        = z - y;
        fdMapGridCopyMetatilesLayered(
            AirsRockInsideStampedX, AirsRockInsideStampedZ, 1, 2, 73, 72);
        fdMapGridCopyMetatilesLayered(70,
                                      74,
                                      AirsRockInsideStampedWidth,
                                      AirsRockInsideStampedHeight,
                                      AirsRockInsideStampedX,
                                      AirsRockInsideStampedZ);
    }
}

extern Uint32 OrbitSparkScript[];

// Defines a function that sets the Reveal tablet room's two hidden doorways, at
// metatiles (8, 19) and (24, 19), from the spare metatiles of row 17: their
// ground from column groundColumn, their pictures from column pictureColumn.
#define DEFINE_AIRS_ROCK_INSIDE_SET_DOORS(name, groundColumn, pictureColumn)   \
    static void name(void)                                                     \
    {                                                                          \
        fdMapCopyMetatileAttributeRect(groundColumn, 17, 1, 1, 8, 19);         \
        fdMapCopyMetatileAttributeRect(groundColumn, 17, 1, 1, 24, 19);        \
        fdMapGridCopyMetatilesTo(pictureColumn, 17, 72, 19, 1, 2);             \
        fdMapGridCopyMetatileTilesIndicesRect(                                 \
            pictureColumn, 17, 88, 19, 1, 2);                                  \
    }

// Nothing visible of its own: as Reveal fades, the Reveal tablet room's two
// hidden doorways, at metatiles (8, 19) and (24, 19), are walls again.
DEFINE_AIRS_ROCK_INSIDE_SET_DOORS(scAirsRockInsideHideRevealedDoors, 26, 90)

// Felix casts Reveal in the Reveal tablet's room, and two hidden doorways show
// in its walls, at metatiles (8, 19) and (24, 19), for as long as it lasts.
DEFINE_AIRS_ROCK_INSIDE_SET_DOORS(scAirsRockInsideRevealDoors, 25, 89)

#include "shared/orbit_spark_spawn.c"

// An orbiter's update: circles 8 pixels above its anchor, closing in 4 pixels a
// step and leaving sparks, until its countdown ends; 1 once it is 2 pixels out.
static Bool scAirsRockInsideOrbitAnchor(ORBITER *orbiter)
{
    ACTOR *anchor   = orbiter->anchor;

    orbiter->angle += (Sint16)orbiter->speed >> 1;
    orbiter->x      = anchor->x.fixed;
    orbiter->y      = anchor->y.fixed + toFIXED(8);
    orbiter->z      = anchor->z.fixed;
    scFieldVectorAddPolarOffsetFX(
        orbiter->orbitRadius, orbiter->angle, &orbiter->x);
    if (--orbiter->countdown == 0)
        return FALSE;
    if (orbiter->orbitRadius == toFIXED(2))
        return TRUE;
    scOrbitSparkSpawn(orbiter);
    orbiter->orbitRadius -= toFIXED(4);
    orbiter->angle       += (Sint16)orbiter->speed >> 1;
    orbiter->x            = anchor->x.fixed;
    orbiter->y            = anchor->y.fixed + toFIXED(8);
    orbiter->z            = anchor->z.fixed;
    slVectorAddPolarOffset(orbiter->orbitRadius, orbiter->angle, &orbiter->x);
    scOrbitSparkSpawn(orbiter);
    orbiter->orbitRadius -= toFIXED(4);
    return TRUE;
}

#include "shared/orbit_update.c"
#include "shared/actor_aim_at_watched.c"
#include "shared/actor_step_to_watched.c"
#include "shared/actor_emit_sparkles.c"

extern Uint32 LessonTabletRiseScript[];
static Uint32 AirsRockInsideRisingSparkScript[];
static Sint32 AirsRockInsideOrbitingSparkScript[];
extern Uint32 LessonAdeptRiseScript[];
extern Sint32 LessonSeekingSparkScript[];
extern Sint32 LessonTabletSettleScript[];
extern Sint32 LessonAdeptSettleScript[];

// The sparks that rise from the tablet as it lifts.
enum
{
    TABLET_SPARKS = 16
};

// The sparks that spiral in on Sheba, one set out every ORBITING_SPARK_TICKS.
enum
{
    ORBITING_SPARKS      = 16,
    ORBITING_SPARK_TICKS = 8
};

// The sparks that then close in on her start every 2 pixels up her, each
// circling out as far as the sine of its height in 64ths of a turn
// (scOrbitUpdate's phase), short of SEEKING_SPARK_PHASES, half a turn, where
// the sine is 0 again.
enum
{
    SEEKING_SPARK_PHASES = 32
};

// The tablet rises in a rumble, sparks circle Sheba and she learns Reveal.
static void scAirsRockInsideShebaLearnsReveal(Sint32 tabletId, Sint32 shebaId)
{
    ACTOR        *tablet = fdActorGetById(tabletId);
    ACTOR        *sheba  = fdActorGetById(shebaId);
    Sint32        i;
    // LEFTOVER(frame): an unused local the ROM's frame reserves and never
    // * touches.
    UNUSED Sint32 unused[3];

    slSoundPlay(SOUND_FADE_OUT_BGM);
    scFieldScriptWait(30);
    fdCameraSetSpeedParams(toFIXED(1) / 2, toFIXED(1) / 16);
    fdCameraMoveWithinMapBounds(toFIXED(tablet->x.part[0].integer),
                                toFIXED(tablet->y.part[0].integer),
                                toFIXED(tablet->z.part[0].integer),
                                1);
    slSoundPlay(SE_RUMBLE);
    fdMapGridSetShake(2, 2, 1);
    fdPaletteFadeSetSource(PALETTE_TINT_NONE, PALETTES_ALL);
    fdPaletteFadeSetTarget(PALETTE_TINT_WARM, PALETTES_BG);
    fdPaletteFadeStartInterpolation(60);
    tablet->motionFlags  = 0;
    tablet->acceleration = toFIXED(1) / 5;
    tablet->speedLimit   = toFIXED(1) / 5;
    fdActorSetMovementTypeById(tabletId, LessonTabletRiseScript);
    slSoundPlay(SE_TABLET_RISE);
    scFieldScriptWait(45);
    fdActorConfigureSpriteColor(tabletId, SPRITE_COLOR_BLINK);
    REG_BLDALPHA = BLEND_ALPHA(8, 16);
    REG_BLDCNT   = BLDCNT_TGT1_OBJ | BLDCNT_TGT2_ALL;
    for (i = 0; i != TABLET_SPARKS; i++)
    {
        ACTOR *spark = slImportActorCreate(
            SPRITE_PARTICLE, tablet->x.fixed, tablet->y.fixed, tablet->z.fixed);
        slSoundPlay(SE_GLITTER);
        spark->x.fixed      += toFIXED((slRandom() & 31) - 16);
        spark->y.fixed      += toFIXED((slRandom() & 15) - 8);
        spark->speedLimit    = toFIXED(8);
        spark->acceleration  = toFIXED(1) / 5;
        spark->motionFlags   = 0;
        fdActorSetSpriteColor(spark, SPRITE_COLOR_RBG);
        scSetActorSpritePriority(spark, 1);
        fdActorSelectAnimation(spark, 7);
        fdActorSetSpriteFlags(spark, 0);
        fdActorSetBlendMode(spark, 1);
        fdActorStartScript(spark, AirsRockInsideRisingSparkScript);
        REG_BLDALPHA = BLEND_ALPHA(4, 16);
        slSynch(2);
        REG_BLDALPHA = BLEND_ALPHA(10, 16);
        slSynch(2);
        REG_BLDALPHA = BLEND_ALPHA(16, 16);
        slSynch(2);
        REG_BLDALPHA = BLEND_ALPHA(10, 16);
        slSynch(2);
    }
    REG_BLDALPHA = BLEND_ALPHA(8, 16);
    slSynch(30);
    for (i = 0; i != ORBITING_SPARKS; i++)
    {
        ACTOR *spark = scFieldActorCreate(
            SPRITE_PARTICLE, sheba->x.fixed, sheba->y.fixed, sheba->z.fixed);
        slSoundPlay(SE_SPARKS);
        spark->circleAngle  = (slRandom() & 0x7fff) + DEGtoANG(180);
        spark->circleTurn   = ((i & 1) * 2 - 1) << ((slRandom() & 3) + 9);
        spark->motionFlags  = 0;
        spark->sceneWord    = toFIXED(122);
        spark->watchedActor = (FIELD_OBJECT *)sheba;
        // All spirals end together, 15 ticks after the loop's last wait.
        spark->sceneCount   = (ORBITING_SPARKS - i) * ORBITING_SPARK_TICKS + 15;
        fdActorSetSpriteColor(spark, SPRITE_COLOR_RBG);
        scSetActorSpritePriority(spark, 1);
        fdActorSelectAnimation(spark, 7);
        fdActorSetSpriteFlags(spark, 0);
        fdActorSetBlendMode(spark, 1);
        scFieldVectorAddPolarOffsetFX(
            spark->sceneWord, spark->circleAngle, &spark->x.fixed);
        fdActorStartScript(spark, AirsRockInsideOrbitingSparkScript);
        if (i == 3)
        {
            fdActorSetSpriteColorById(shebaId, SPRITE_COLOR_BLINK);
            sheba->motionFlags  = 0;
            sheba->acceleration = toFIXED(1) / 5;
            sheba->speedLimit   = toFIXED(1) / 5;
            fdActorSetMovementTypeById(shebaId, LessonAdeptRiseScript);
        }
        slSynch(ORBITING_SPARK_TICKS);
    }
    slSoundPlay(SE_SHIMMER);
    slSynch(16);
    for (i = 2; i != SEEKING_SPARK_PHASES; i += 2)
    {
        ACTOR *spark =
            scFieldActorCreate(SPRITE_PARTICLE,
                               sheba->x.fixed,
                               sheba->y.fixed + toFIXED(i) - toFIXED(8),
                               sheba->z.fixed);
        spark->circleAngle   = slRandom();
        spark->circleTurn    = TRIG_TURN / 32;
        spark->sceneCount    = i;
        spark->sceneByte     = 1;
        spark->bounce        = spark->x.fixed;
        spark->sceneWord     = 0;
        spark->gravity       = spark->z.fixed;
        spark->watchedActor  = (FIELD_OBJECT *)sheba;
        spark->motionFlags   = 0;
        spark->priorityFlags = ACTOR_PRIORITY_AUTOMATIC;
        fdActorSetSpriteColor(spark, SPRITE_COLOR_RBG);
        fdActorSelectAnimation(spark, 7);
        fdActorSetSpriteFlags(spark, 0);
        fdActorSetBlendMode(spark, 1);
        fdActorStartScript(spark, LessonSeekingSparkScript);
    }
    slSoundPlay(SE_SHIMMER);
    slSynch(50);
    fdPaletteFadeSetTarget(RGB_WHITE, PALETTES_ALL);
    fdPaletteFadeStartInterpolation(8);
    slSynch(16);
    fdMapGridSetShake(0, 0, 0);
    fdActorConfigureSpriteColor(tabletId, SPRITE_COLOR_NORMAL);
    fdActorConfigureSpriteColor(shebaId, SPRITE_COLOR_NORMAL);
    slSoundPlay(SE_FLASH);
    fdPaletteFadeSetTarget(PALETTE_TINT_NONE, PALETTES_ALL);
    fdPaletteFadeStartInterpolation(80);
    fdActorSetMovementTypeById(tabletId, LessonTabletSettleScript);
    fdActorSetMovementTypeById(shebaId, LessonAdeptSettleScript);
    sheba->update = scActorEmitSparkles;
    slSynch(120);
    sheba->update = 0;
    slSoundPlay(SOUND_FADE_OUT_ACTION_SE);
    gmPlayMusic();
    slSynch(1);
}

#include "text/msg_ids.h"

// Checking the tablet shows its message; the first time
// (FLAG_REVEAL_TABLET_READ) Sheba learns Reveal, as Magma Rock's tablet does
// for Blaze.
static void scAirsRockInsideReadRevealTablet(void)
{
    ACTOR *actor;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    // "Felix checked the tablet. It has strange characters written on it."
    // "Wielder of Wind's might... Lay your hands upon this stone." "We bestow
    // upon thee the power to see the truth unclouded..."
    mnFieldMessageShow(MsgCheckedTheTablet, FIELD_MESSAGE_ZOOM);
    if (fdScriptGetFlag(FLAG_REVEAL_TABLET_READ) != 0)
    {
        fdScriptEnd();
    }
    else
    {
        fdScriptSetMessageId((Sint32)MsgCheckedTheTablet);
        FieldStateWork->msg++;
        fdActorSetSpeedFX(MainRoutineStateWork.leaderActorId,
                          toFIXED(7) / 10,
                          toFIXED(7) / 20);
        fdActorSetSpeedFX(ACTOR_SHEBA, toFIXED(7) / 10, toFIXED(7) / 20);
        fdActorPlaceOnActor(ACTOR_SHEBA, MainRoutineStateWork.leaderActorId);
        scFieldScriptWait(1);
        fdActorWalkTo(MainRoutineStateWork.leaderActorId, 256, 136);
        fdActorWalkToById(ACTOR_SHEBA, 272, 136);
        fdActorWaitForMoveById(MainRoutineStateWork.leaderActorId);
        fdActorWaitForMoveById(ACTOR_SHEBA);
        fdActorFaceDirectionById(
            MainRoutineStateWork.leaderActorId, FACING_EAST, 0);
        fdActorFaceDirectionById(ACTOR_SHEBA, FACING_WEST, 0);
        scFieldScriptWait(10);
        // "Do you think I ought to touch it?"
        fdScriptShowMessageAndWait(ACTOR_SHEBA, 0);
        fdActorSetAnimationById(MainRoutineStateWork.leaderActorId, ANIM_NOD);
        scFieldScriptWait(30);
        fdActorWalkToAndWaitById(MainRoutineStateWork.leaderActorId, 256, 152);
        fdActorFaceDirection(
            MainRoutineStateWork.leaderActorId, FACING_NORTH, 0);
        scFieldScriptWait(20);
        fdActorFaceDirectionById(ACTOR_SHEBA, FACING_SOUTH, 0);
        scFieldScriptWait(20);
        fdActorSetAnimationById(ACTOR_SHEBA, ANIM_NOD);
        scFieldScriptWait(30);
        fdActorFaceDirection(ACTOR_SHEBA, FACING_NORTH, 0);
        scFieldScriptWait(20);
        fdActorWalkToAndWait(ACTOR_SHEBA, 264, 137);
        fdActorFaceDirectionById(ACTOR_SHEBA, FACING_NORTH, 0);
        scFieldScriptWait(20);
        // "Sheba touched the tablet."
        mnFieldMessageShow(MsgCheckedTheTablet + 2, FIELD_MESSAGE_ZOOM);
        fdMapGridSetShake(5, 7, 1);
        fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
        fdMapGridWaitForShakeToSettle();
        scAirsRockInsideShebaLearnsReveal(ACTOR_REVEAL_TABLET, ACTOR_SHEBA);
        fdPartyLearnAbility(SHEBA, ABILITY_REVEAL);
        slGameFlagSet(FLAG_REVEAL_TABLET_READ);
        fdActorTurnToFaceEachOther(
            MainRoutineStateWork.leaderActorId, ACTOR_SHEBA, 0);
        scFieldScriptWait(10);
        fdActorSetAnimationById(ACTOR_SHEBA, ANIM_NOD);
        fdActorSetAnimationById(MainRoutineStateWork.leaderActorId, ANIM_NOD);
        scFieldScriptWait(20);
        fdActorSetSpeedFX(ACTOR_SHEBA, toFIXED(6) / 5, toFIXED(3) / 5);
        fdActorSetAnimationById(ACTOR_SHEBA, ANIM_WALK);
        actor = fdActorGetById(MainRoutineStateWork.leaderActorId);
        if (actor != 0)
            fdActorSetDestinationById(ACTOR_SHEBA,
                                      actor->x.part[0].integer,
                                      actor->z.part[0].integer);
        fdActorWaitForMoveById(ACTOR_SHEBA);
        fdActorSetHorizontalPosWithTerrain(ACTOR_SHEBA, 0, 0);
        fdActorSetMovementType(fdActorGetById(ACTOR_REVEAL_TABLET),
                               MOVEMENT_TYPE_TAKE_LEADER_LAYER);
        fdScriptEnd();
    }
}

// Felix examines the Reveal tablet from the south: read already, it says so;
// otherwise he walks round to its front and Sheba reads it.
static void scAirsRockInsideWalkToRevealTablet(void)
{
    if (slGameFlagGet(FLAG_REVEAL_TABLET_READ))
    {
        fdScriptStart();
        fdScriptEndLastingPsynergy(0);
        mnFieldMessageShow(MsgCheckedTheTablet, FIELD_MESSAGE_ZOOM);
        fdScriptEnd();
    }
    else
    {
        fdActorWalkToAndWaitById(MainRoutineStateWork.leaderActorId, 248, 107);
        fdActorWalkToAndWaitById(MainRoutineStateWork.leaderActorId, 248, 136);
        fdActorWalkToAndWaitById(MainRoutineStateWork.leaderActorId, 264, 136);
        fdActorFaceDirectionById(
            MainRoutineStateWork.leaderActorId, FACING_NORTH, 0);
        scFieldScriptWait(10);
        scAirsRockInsideReadRevealTablet();
    }
}

// Defines a function for examining the Reveal tablet from one side: once it has
// been read the game only says so; before, Felix walks from sideX round to its
// front, faces it, and Sheba reads it.
#define DEFINE_AIRS_ROCK_INSIDE_READ_TABLET(name, sideX)                       \
    static void name(void)                                                     \
    {                                                                          \
        if (slGameFlagGet(FLAG_REVEAL_TABLET_READ))                            \
        {                                                                      \
            fdScriptStart();                                                   \
            fdScriptEndLastingPsynergy(0);                                     \
            mnFieldMessageShow(MsgCheckedTheTablet, FIELD_MESSAGE_ZOOM);       \
            fdScriptEnd();                                                     \
        }                                                                      \
        else                                                                   \
        {                                                                      \
            fdActorWalkToAndWaitById(                                          \
                MainRoutineStateWork.leaderActorId, sideX, 136);               \
            fdActorWalkToAndWaitById(                                          \
                MainRoutineStateWork.leaderActorId, 264, 136);                 \
            fdActorFaceDirectionById(                                          \
                MainRoutineStateWork.leaderActorId, FACING_NORTH, 0);          \
            scFieldScriptWait(10);                                             \
            scAirsRockInsideReadRevealTablet();                                \
        }                                                                      \
    }

// Felix examines the Reveal tablet from its east side, facing west: he walks
// round to its front and Sheba reads it, as from the south
// (scAirsRockInsideWalkToRevealTablet).
DEFINE_AIRS_ROCK_INSIDE_READ_TABLET(scAirsRockInsideReadTabletFacingWest, 280)

// Felix examines the Reveal tablet from its west side, facing east: the same.
DEFINE_AIRS_ROCK_INSIDE_READ_TABLET(scAirsRockInsideReadTabletFacingEast, 248)

// Nothing happens as Felix walks west into the ledge of the Reveal tablet's
// room.
static void scAirsRockInsideIgnoreStep(void)
{
}

// Felix casts Move on the pillar in the turning bridge room; nothing more than
// the move shows, but the game remembers whether it now stands on the turning
// bridge, which then cannot turn under a gust.
static void scAirsRockInsideMoveTurningBridgePillar(void)
{
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    if (FIELD_HALF_METATILE(
            fdActorGetById(ACTOR_TURNING_BRIDGE_PILLAR)->x.fixed)
        == TURNING_BRIDGE_PILLAR_ON_BRIDGE_X)
        slGameFlagSet(FLAG_TURNING_BRIDGE_PILLAR_ON_BRIDGE);
    else
        slGameFlagClear(FLAG_TURNING_BRIDGE_PILLAR_ON_BRIDGE);
    fdScriptEnd();
}

// Felix casts Pound on one of the four stakes in the paired stakes room: it
// sinks into the floor and the other stake of its pair rises
// (scAirsRockInsidePoundStake).
static void scAirsRockInsidePoundPairedStakesStake(Sint32 mode, Sint32 step)
{
    scAirsRockInsidePoundStake(mode, step);
}

static Uint16 AirsRockInsidePairedStakesStakes[];
static void   scAirsRockInsideSetStakeMetatiles(ACTOR *actor);

// Stepping onto a raised stake's top: unless a pillar stands on its pair, the
// stake sinks under the leader and its partner rises (as
// scAirsRockInsidePoundStake draws it).
static void   scAirsRockInsideStepOntoStake(void)
{
    ACTOR            *first = 0, *second = 0, *leader;
    SPR              *firstSprite, *secondSprite;
    VRAM_CACHE_ENTRY *entry;
    Uint16           *pair;
    Uint32            id, i;
    Sint32            busy;

    leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    pair   = AirsRockInsidePairedStakesStakes;
    if (*pair != ACTOR_LIST_END)
    {
        do
        {
            id    = *pair;
            first = fdActorGetById(id);
            if (FIELD_METATILE(first->x.fixed)
                    == FIELD_METATILE(leader->x.fixed)
                && FIELD_METATILE(first->z.fixed)
                       == FIELD_METATILE(leader->z.fixed))
            {
                second = fdActorGetById(id - ((id & 1) << 1) + 1);
                break;
            }
            pair += 3;
        } while (*pair != ACTOR_LIST_END);
    }
    busy = first->sceneByte | second->sceneByte;
    if (busy != 0)
        return;
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    firstSprite          = first->sprite;
    secondSprite         = second->sprite;
    second->motionFlags  = busy;
    second->y.fixed     -= toFIXED(28);
    slSynch(1);
    entry                = &VramCacheEntries[secondSprite->slot];
    second->watchedActor = (void *)(entry->offset + OBJ_VRAM0);
    entry                = &VramCacheEntries[firstSprite->slot];
    first->watchedActor  = (void *)(entry->offset + OBJ_VRAM0);
    DMA_FILL32(busy, second->watchedActor, entry->size);
    slDMAXCopy(first->watchedActor,
               second->watchedActor,
               DMA_COPY_WORDS(STAKE_TOP_ROWS * STAKE_ROW_BYTES / 4),
               REG_DMA3);
    first->watchedActor  = (void *)((Uint8 *)first->watchedActor
                                   + STAKE_TOP_ROWS * STAKE_ROW_BYTES);
    second->watchedActor = (void *)((Uint8 *)second->watchedActor
                                    + STAKE_TOP_ROWS * STAKE_ROW_BYTES);
    leader->motionFlags  = busy;
    for (i = 0; i != 8; i++)
    {
        if (i <= 4)
        {
            second->y.fixed += toFIXED(26) / 5;
            slDMAXCopy(first->watchedActor,
                       second->watchedActor,
                       DMA_COPY_WORDS(STAKE_DRAWN_TILES * TILE_SIZE_8BPP / 4),
                       REG_DMA3);
            first->watchedActor =
                (void *)((Uint8 *)first->watchedActor + STAKE_ROW_BYTES);
            second->watchedActor =
                (void *)((Uint8 *)second->watchedActor + STAKE_ROW_BYTES);
        }
        leader->y.fixed      += -(toFIXED(7) / 2);
        leader->groundHeight  = leader->y.fixed;
        first->scaleY        += -(toFIXED(31) / 256);
        slSynch(1);
    }
    leader->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    first->scaleY       = toFIXED(1);
    second->y.fixed     = second->groundHeight;
    slGameFlagSet(first->flag);
    slGameFlagClear(second->flag);
    fdActorSelectAnimation(first, first->sprite->lastNo + 1);
    fdActorSelectAnimation(second, second->sprite->lastNo - 1);
    scAirsRockInsideSetStakeMetatiles(first);
    scAirsRockInsideSetStakeMetatiles(second);
    scFieldScriptWait(10);
    fdScriptEnd();
}

// A vent's puff has reached the leader in the face vents room: standing in
// front of a vent, he is blown down to the place below it with a chime.
static void scAirsRockInsideRideFaceVent(void)
{
    Sint16 *vent;
    Sint32  x, z;

    x    = 0;
    z    = 0;
    vent = &FieldStateWork->stepCue;
    if (*vent == 0)
        return;
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    slSoundPlay(SE_SOL_SANCTUM_LIGHT_UP);
    fdActorGetById(MainRoutineStateWork.leaderActorId)->steeringFlags &=
        ~ACTOR_FACES_MOTION;
    fdActorSetSpeedParams(
        MainRoutineStateWork.leaderActorId, toFIXED(4), toFIXED(2));
    switch (*vent)
    {
        case METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_SOUTHWEST_VENT:
            // DEAD: the leader looked up twice, both results unused; the ROM
            // keeps both calls.
            fdActorGetById(MainRoutineStateWork.leaderActorId);
            fdActorGetById(MainRoutineStateWork.leaderActorId);
            x = 148;
            z = 632;
            break;
        case METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_SOUTHEAST_VENT:
            x = 264;
            z = 652;
            break;
        case METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_MIDDLE_WEST_VENT:
            x = 504;
            z = 508;
            break;
        case METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_MIDDLE_EAST_VENT:
            x = 552;
            z = 508;
            break;
        case METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_NORTHWEST_VENT:
            x = 616;
            z = 188;
            break;
        case METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_NORTHEAST_VENT:
            x = 648;
            z = 188;
            break;
    }
    fdActorMoveToAndWaitById(MainRoutineStateWork.leaderActorId, x, z);
    fdActorGetById(MainRoutineStateWork.leaderActorId)->steeringFlags |=
        ACTOR_FACES_MOTION;
    fdScriptEnd();
}

// Checking the Psynergy Stone restores the party's PP.
static void scAirsRockInsideCheckPsynergyStone(void)
{
    Sint32 msg;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    msg = MsgCheckedThePsynergy;
    // "Felix checked the Psynergy Stone."
    mnFieldMessageShow(msg, FIELD_MESSAGE_ZOOM);
    slSoundPlay(SE_RECOVERY);
    fdPartyAddPp(PARTY_PP_REPLENISH, 0);
    scFieldScriptWait(10);
    slGameFlagClear(FLAG_NOTHING_HAPPENS);
    // "Everyone's PP was replenished!"
    mnFieldMessageShow(msg + 1, FIELD_MESSAGE_ZOOM);
    fdScriptEnd();
}

// The cue table for the current room.
const CUE *scGetCues(void)
{
    Sint16 scene = MainRoutineStateWork.next;

    if (scene == SCENE_AIRS_ROCK_INSIDE_HALL)
        return AirsRockInsideHallCues;
    if (scene == SCENE_AIRS_ROCK_INSIDE_ENTRANCE)
        return AirsRockInsideEntranceCues;
    if (scene == SCENE_AIRS_ROCK_INSIDE_STATUES)
        return AirsRockInsideStatuesCues;
    if (scene == SCENE_AIRS_ROCK_INSIDE_TIGHTROPES)
        return AirsRockInsideTightropesCues;
    if (scene == SCENE_AIRS_ROCK_INSIDE_REVEAL_TABLET)
        return AirsRockInsideRevealTabletCues;
    if (scene == SCENE_AIRS_ROCK_INSIDE_TURNING_BRIDGE)
        return AirsRockInsideTurningBridgeCues;
    if (scene == SCENE_AIRS_ROCK_INSIDE_PAIRED_STAKES)
        return AirsRockInsidePairedStakesCues;
    if (scene == SCENE_AIRS_ROCK_INSIDE_FACE_VENTS)
        return AirsRockInsideFaceVentsCues;
    if (scene == SCENE_AIRS_ROCK_INSIDE_WIND_STONE)
        return AirsRockInsideWindStoneCues;
    if (scene == SCENE_AIRS_ROCK_INSIDE_PSYNERGY_STONE)
        return AirsRockInsidePsynergyStoneCues;
    return AirsRockInsideEntranceCues;
}

// The leader rises 80 pixels on a lift into the room.
static void scAirsRockInsideRiseOnLift(void)
{
    ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    ACTOR *prepared, *lift;
#if LIFT_RESTORES_LEADER_PRIORITY
    Uint8 priorityFlags;
#endif
    Sint32 height;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
#if LIFT_RESTORES_LEADER_PRIORITY
    priorityFlags = leader->priorityFlags;
#endif
    prepared = scPlaceTranslucentBlackActorFX(
        toFIXED(216), -toFIXED(32), toFIXED(544), SPRITE_CRATE);
    leader->motionFlags = 0;
    fdActorSetSpriteFlags(leader, 0);
    leader->speedLimit   = toFIXED(3) / 2;
    leader->acceleration = toFIXED(3) / 2;
    lift                 = slImportActorCreate(SPRITE_WHIRLWIND,
                               leader->x.fixed,
                               leader->y.fixed - toFIXED(8),
                               leader->z.fixed);
    fdActorSelectAnimation(lift, 2);
    fdActorSetSpriteFlags(lift, 0);
    lift->motionFlags  = 0;
    lift->speedLimit   = toFIXED(7) / 5;
    lift->acceleration = toFIXED(7) / 5;
    fdActorSetMoveTarget(leader,
                         leader->x.fixed,
                         leader->y.fixed + toFIXED(80),
                         leader->z.fixed);
    fdActorSetMoveTarget(
        lift, lift->x.fixed, lift->y.fixed + toFIXED(72), lift->z.fixed);
    slSoundPlay(SE_KIRIN);
    fdScriptStartScreenTransition();
    while (!fdActorHasArrived(leader))
    {
        leader->facing         = (Uint8)TickCount * FACING_STEP;
        leader->priorityFlags ^= ACTOR_PRIORITY_UNDERFOOT << (TickCount & 1);
        slSynch(1);
    }
    slSoundPlay(SE_STOP_ACTION_SE);
    scFieldScriptWait(10);
    fdActorFaceDirectionById(
        MainRoutineStateWork.leaderActorId, FACING_NORTH, 0);
    height =
        fdMapGetTerrainHeight(0, lift->x.fixed, lift->z.fixed - toFIXED(16));
    leader->y.fixed      = height;
    leader->groundHeight = height;
    fdActorSelectAnimation(leader, ANIM_LEADER_SPRING);
    slSynch(6);
    slSoundPlay(SE_JUMP);
    fdActorSelectAnimation(leader, ANIM_LEADER_LEAP);
    leader->speedLimit    = toFIXED(2);
    leader->acceleration  = toFIXED(1) / 2;
    leader->velocityY     = toFIXED(4);
    leader->motionFlags   = ACTOR_FALLS;
    leader->priorityFlags = ACTOR_PRIORITY_AUTOMATIC;
    fdActorSetMoveTarget(leader,
                         leader->x.fixed,
                         leader->y.fixed,
                         leader->z.fixed - toFIXED(16));
    scActorWaitUntilLanded(leader);
    fdActorWaitForMove(leader);
    fdActorSetAnimationById(MainRoutineStateWork.leaderActorId, ANIM_STAND);
    fdActorSelectAnimation(lift, 5);
    slSynch(12);
    fdActorRelease(lift);
    leader->motionFlags  = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    leader->groundHeight = leader->y.fixed;
    fdActorSetSpriteFlags(leader, 1);
#if LIFT_RESTORES_LEADER_PRIORITY
    leader->priorityFlags = priorityFlags;
#endif
    fdActorRelease(prepared);
    slSynch(1);
    fdScriptWaitTransitionTicks();
    fdScriptEnd();
}

// Eight motes of light drift about the hall, each starting a little after the
// last; the odd ones swell slowly, the even ones quickly.
static void scAirsRockInsideSpawnMotes(void)
{
    ACTOR *actor;
    Sint32 i;
    SPR   *sprite;

    for (i = 0; i != 8; i++)
    {
        actor                  = slImportActorCreate(SPRITE_PARTICLE, 0, 0, 0);
        sprite                 = actor->sprite;
        sprite->image.priority = 1;
        actor->sceneByte       = i << 4;
        actor->motionFlags     = 0;
        actor->priorityFlags   = 0;
        actor->acceleration    = actor->speedLimit =
            i * (toFIXED(1) / 16) + (toFIXED(1) / 2);
        actor->update = scAirsRockInsideDriftMote;
        fdActorSetSpriteFlags(actor, 0);
        fdActorSetSpriteColor(actor, SPRITE_COLOR_RBG);
        if (i & 1)
        {
            actor->moteLifetime  = PARTICLE_SLOW_LIFETIME;
            actor->moteTicksLeft = 0;
        }
        else
        {
            actor->moteLifetime  = PARTICLE_QUICK_LIFETIME;
            actor->moteTicksLeft = 0;
        }
        fdActorSetBlendMode(actor, 1);
    }
}

static Sint32 AirsRockInsideLeaderLevel;

// An event in the great hall: as the leader climbs, two blocks of metatiles at
// the hall's west and east sides take the collision codes kept for the level he
// is at, the three levels 96 pixels apart.
static void   scAirsRockInsideSetLedgeMetatilesByLevel(void)
{
    ACTOR *actor = fdActorGetById(fdPartyGetLeaderActor());
    Sint32 level;

    actor->priorityFlags |= ACTOR_PRIORITY_IGNORES_RISES;
    if (actor->y.fixed + toFIXED(32) >= toFIXED(312))
        level = 2;
    else if (actor->y.fixed + toFIXED(32) >= toFIXED(216))
        level = 1;
    else
        level = 0;
    if (AirsRockInsideLeaderLevel == level)
        return;
    switch (level)
    {
        case 2:
        {
            Sint32 x = 7, z = 39;
            fdMapCopyMetatileAttributeRect(64, 64, 6, 4, x, z);
        }
            fdMapCopyMetatileAttributeRect(70, 64, 6, 4, 26, 39);
            break;
        case 1:
        {
            Sint32 x = 7, z = 39;
            fdMapCopyMetatileAttributeRect(64, 68, 6, 4, x, z);
        }
            fdMapCopyMetatileAttributeRect(70, 68, 6, 4, 26, 39);
            break;
        case 0:
        {
            Sint32 x = 7, z = 39;
            fdMapCopyMetatileAttributeRect(64, 72, 6, 4, x, z);
        }
            fdMapCopyMetatileAttributeRect(70, 68, 6, 4, 26, 39);
            break;
    }
    AirsRockInsideLeaderLevel = level;
}

#include "../field/field_effect_advance_motion.c"

#undef DEFINE_AIRS_ROCK_INSIDE_SET_DOORS
#undef DEFINE_AIRS_ROCK_INSIDE_READ_TABLET
#undef DEFINE_AIRS_ROCK_INSIDE_TRACK_LEADER_METATILE
#undef EFFECT_SET_MODE
#undef EFFECT_SET_SCRIPT
#undef EFFECT_SPRITE_PRIORITY
#undef TARGET
#undef PICK_UP
#undef SHAKE

// Dropping from the entrance room: the leader falls 130 pixels into the hall
// and lands in a ring of dust.
static void scAirsRockInsideLandInHall(void)
{
    ACTOR         *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    EFFECT_OPTIONS options;
    Uint32         i;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdCameraMoveToFX(-1, -1, -1, 0);
    fdMapGridCenterOnFollowedPoint();
    slSynch(1);
    leader->y.fixed            = toFIXED(130);
    leader->gravity            = toFIXED(1) / 2;
    leader->bounce             = 0;
    leader->motionFlags        = 0;
    FieldStateWork->transition = SCENE_TRANSITION(TRANSITION_BACKDROP_FADE, 0);
    fdScriptStartScreenTransition();
    fdScriptWaitTransitionTicks();
    slSoundPlay(SE_DUST_PUFF);
    leader->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    scFieldScriptWait(24);
    options.palette     = SPRITE_COLOR_WHITE;
    options.update      = fdEffectAdvanceMotion;
    options.startScaleX = toFIXED(4) / 5;
    options.startScaleY = toFIXED(4) / 5;
    // A puff each sixteenth of a turn, the last over the first.
    for (i = 0; i <= TRIG_TURN / FACING_STEP; i++)
    {
        Sint32 angle;
        FIXED  velocity[3];

        angle        = i * FACING_STEP;
        velocity[0]  = slCos(angle);
        velocity[1]  = 0;
        velocity[2]  = slSin(angle);
        velocity[0] += velocity[0] >> 1;
        velocity[0] += slRandomBelow(toFIXED(3) / 4);
        velocity[0] += -(toFIXED(3) / 8);
        velocity[2] += slRandomBelow(toFIXED(3) / 8) + -(toFIXED(3) / 16);
        scFieldEffectSpawn(leader->x.fixed,
                           leader->y.fixed,
                           leader->z.fixed,
                           velocity[0],
                           velocity[1],
                           velocity[2],
                           EFFECT_USE_UPDATE | EFFECT_USE_START_SCALE
                               | EFFECT_USE_PALETTE | EFFECT_SCRIPT_MEDIUM,
                           &options);
    }
    slSoundPlay(SE_THUMP);
    fdEffectSetAttached(MainRoutineStateWork.leaderActorId,
                        ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ATTACH);
    fdActorSetAnimationById(MainRoutineStateWork.leaderActorId,
                            ANIM_LEADER_LEAN_BACK);
    fdMapGridSetShake(5, 5, 1);
    fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
    fdMapGridWaitForShakeToSettle();
    fdEffectSetAttached(MainRoutineStateWork.leaderActorId,
                        ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_REMOVE);
    leader->gravity = toFIXED(1);
    leader->bounce  = toFIXED(1) / 4;
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
    fdScriptEnd();
}

static void scAirsRockInsidePuffVents(void);

Sint32      scInit(void)
{
    ACTOR *actor;
    Sint32 i, z;

    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
    fdActorGetById(MainRoutineStateWork.leaderActorId)->priorityFlags |=
        ACTOR_PRIORITY_IGNORES_RISES;
    slGameFlagSet(FLAG_TIGHTROPES_GUST_PATH_CLEARED);
    slGameFlagSet(FLAG_AIRS_ROCK_TURNING_BRIDGE_PILLAR_MOVED);
    if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_HALL)
    {
        scAirsRockInsideStartRestoringMetatiles();
        // The Japanese edition settles the leader here whatever
        // FLAG_KEEP_PARTY_POSITION says.
        if (MainRoutineStateWork.entrance == ENTRANCE_HALL_FROM_REVEAL_TABLET
            && (!AIRS_ROCK_REVEAL_ENTRANCE_KEEPS_POSITION
                || !slGameFlagGet(FLAG_KEEP_PARTY_POSITION)))
        {
            fdActorGetById(MainRoutineStateWork.leaderActorId)->layer = 1;
            slSynch(8);
            fdMapGridCenterOnFollowedPoint();
            slSynch(1);
        }
        if (MainRoutineStateWork.entrance <= HALL_LAST_GREAT_HALL_ENTRANCE
            || MainRoutineStateWork.entrance
                   == ENTRANCE_HALL_FROM_REVEAL_TABLET)
        {
            slSetEvent(scAirsRockInsideSetLedgeMetatilesByLevel,
                       EVENT_PASS_TICK);
            REG_BLDALPHA = BLEND_ALPHA(8, 16);
            REG_BLDCNT   = BLDCNT_TGT1_OBJ | BLDCNT_TGT2_ALL;
            scAirsRockInsideSpawnMotes();
        }
        if (MainRoutineStateWork.entrance > HALL_LAST_NORTHEAST_ROOM_ENTRANCE)
        {
            if (slGameFlagGet(FLAG_AIRS_ROCK_HALL_MOVABLE_STATUE_PLACED))
                fdActorSetPosFX(
                    ACTOR_HALL_MOVABLE_STATUE, toFIXED(824), toFIXED(328));
            fdActorPlaceBlocks(AirsRockInsideHallPillars);
        }
        fdActorGetById(ACTOR_HALL_TWISTER_STATUE)->motionFlags = 0;
        fdActorGetById(ACTOR_HALL_TWISTER_STATUE)->y.fixed     = 0;
        fdActorGetById(ACTOR_HALL_TWISTER_STATUE)->priorityFlags =
            ACTOR_PRIORITY_UNDERFOOT;
        fdActorSetSpritePriority(ACTOR_HALL_TWISTER_STATUE, 3);
        if (!slGameFlagGet(FLAG_AIRS_ROCK_HALL_STATUE_WOKEN))
        {
            fdActorSetSpriteColor(fdActorGetById(ACTOR_HALL_TWISTER_STATUE),
                                  SPRITE_COLOR_GREY);
        }
        else
        {
            scAirsRockInsideWakeStatue(
                fdActorGetById(ACTOR_HALL_TWISTER_STATUE), 8, 0);
            fdActorSetSpriteColor(fdActorGetById(ACTOR_HALL_TWISTER_ROCK),
                                  SPRITE_COLOR_GREY);
            fdMapGridCopyMetatilesTo(64, 78, 18, 105, 3, 5);
        }
        if (!slGameFlagGet(FLAG_AIRS_ROCK_ENTRANCE_STATUE_WOKEN))
        {
            fdActorSetSpriteColor(fdActorGetById(ACTOR_HALL_WEST_STATUE),
                                  SPRITE_COLOR_GREY);
            fdActorSetSpriteColor(fdActorGetById(ACTOR_HALL_EAST_STATUE),
                                  SPRITE_COLOR_GREY);
            fdActorSetSpriteColor(fdActorGetById(ACTOR_HALL_MOVABLE_STATUE),
                                  SPRITE_COLOR_GREY);
        }
        else
        {
            scAirsRockInsideWakeStatue(
                fdActorGetById(ACTOR_HALL_WEST_STATUE), 180, 0);
            scAirsRockInsideWakeStatue(
                fdActorGetById(ACTOR_HALL_EAST_STATUE), 60, 0);
            scAirsRockInsideWakeMovableStatue(
                fdActorGetById(ACTOR_HALL_MOVABLE_STATUE), 60, 0);
        }
        fdActorSetSpriteFlags(fdActorGetById(ACTOR_HALL_WEST_STATUE), 0);
        fdActorSetSpriteFlags(fdActorGetById(ACTOR_HALL_EAST_STATUE), 0);
        fdActorSetSpriteFlags(fdActorGetById(ACTOR_HALL_MOVABLE_STATUE), 0);
        if (MainRoutineStateWork.entrance == ENTRANCE_HALL_LANDING
            && !slGameFlagGet(FLAG_KEEP_PARTY_POSITION))
            scAirsRockInsideLandInHall();
    }
    else if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_ENTRANCE)
    {
        REG_BLDALPHA = BLEND_ALPHA(8, 16);
        REG_BLDCNT   = BLDCNT_TGT1_OBJ | BLDCNT_TGT2_ALL;
        scAirsRockInsideStartRestoringMetatiles();
        if (slGameFlagGet(FLAG_AIRS_ROCK_ENTRANCE_EAST_PILLAR_PLACED))
            fdActorSetPosFX(
                ACTOR_ENTRANCE_EAST_PILLAR, toFIXED(328), toFIXED(392));
        if (slGameFlagGet(FLAG_AIRS_ROCK_ENTRANCE_WEST_PILLAR_PLACED))
            fdActorSetPosFX(
                ACTOR_ENTRANCE_WEST_PILLAR, toFIXED(104), toFIXED(392));
        fdActorPlaceBlocks(AirsRockInsideEntrancePillars);
        if (!slGameFlagGet(FLAG_AIRS_ROCK_ENTRANCE_STATUE_WOKEN))
        {
            fdActorSetSpriteColor(fdActorGetById(ACTOR_ENTRANCE_STATUE),
                                  SPRITE_COLOR_GREY);
        }
        else
        {
            scAirsRockInsideWakeStatue(
                fdActorGetById(ACTOR_ENTRANCE_STATUE), 60, 0);
            fdActorSetSpriteColor(fdActorGetById(ACTOR_ENTRANCE_TWISTER_ROCK),
                                  SPRITE_COLOR_GREY);
            fdMapGridCopyMetatilesTo(68, 84, 12, 77, 3, 6);
        }
        fdActorSetSpriteFlags(fdActorGetById(ACTOR_ENTRANCE_STATUE), 0);
        if (MainRoutineStateWork.entrance == ENTRANCE_ROOM_ON_THE_LIFT
            && !slGameFlagGet(FLAG_KEEP_PARTY_POSITION))
            scAirsRockInsideRiseOnLift();
    }
    else if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_STATUES)
    {
        scAirsRockInsideStartRestoringMetatiles();
        fdQueueMusic(SE_AMBIENT_STREAM);
        REG_BLDALPHA = BLEND_ALPHA(8, 12);
        REG_BLDCNT   = BLDCNT_TGT1_OBJ | BLDCNT_TGT2_ALL;
        slSetEvent(scAirsRockInsidePuffVents, EVENT_PASS_TICK);
        if (slGameFlagGet(FLAG_AIRS_ROCK_STATUES_FIRST_PILLAR_PLACED))
            fdActorSetPosFX(
                ACTOR_STATUES_FIRST_PILLAR, toFIXED(264), toFIXED(632));
        if (slGameFlagGet(FLAG_AIRS_ROCK_STATUES_SECOND_PILLAR_PLACED))
            fdActorSetPosFX(
                ACTOR_STATUES_SECOND_PILLAR, toFIXED(616), toFIXED(568));
        if (slGameFlagGet(FLAG_AIRS_ROCK_STATUES_THIRD_PILLAR_PLACED))
            fdActorSetPosFX(
                ACTOR_STATUES_THIRD_PILLAR, toFIXED(472), toFIXED(520));
        fdActorPlaceBlocks(AirsRockInsideStatuesPillars);
        if (!slGameFlagGet(FLAG_AIRS_ROCK_ENTRANCE_STATUE_WOKEN))
        {
            fdActorSetSpriteColor(fdActorGetById(ACTOR_STATUES_STATUE_A),
                                  SPRITE_COLOR_GREY);
            fdActorSetSpriteColor(fdActorGetById(ACTOR_STATUES_STATUE_B),
                                  SPRITE_COLOR_GREY);
            fdActorSetSpriteColor(fdActorGetById(ACTOR_STATUES_STATUE_C),
                                  SPRITE_COLOR_GREY);
        }
        else
        {
            scAirsRockInsideWakeStatue(
                fdActorGetById(ACTOR_STATUES_STATUE_A), 60, 0);
            scAirsRockInsideWakeStatue(
                fdActorGetById(ACTOR_STATUES_STATUE_B), 180, 0);
            scAirsRockInsideWakeStatue(
                fdActorGetById(ACTOR_STATUES_STATUE_C), 200, 0);
        }
        fdActorGetById(ACTOR_STATUES_STATUE_A)->steeringFlags = 0;
        fdActorGetById(ACTOR_STATUES_STATUE_B)->steeringFlags = 0;
        fdActorGetById(ACTOR_STATUES_STATUE_C)->steeringFlags = 0;
        fdActorSetSpriteFlags(fdActorGetById(ACTOR_STATUES_STATUE_A), 0);
        fdActorSetSpriteFlags(fdActorGetById(ACTOR_STATUES_STATUE_B), 0);
        fdActorSetSpriteFlags(fdActorGetById(ACTOR_STATUES_STATUE_C), 0);
    }
    else if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_TIGHTROPES)
    {
        fdTightropeInit();
        fdTightropePlace(0, ACTOR_TIGHTROPES_POST_A, ACTOR_TIGHTROPES_POST_B);
        fdTightropePlace(1, ACTOR_TIGHTROPES_POST_C, ACTOR_TIGHTROPES_POST_D);
        fdTightropePlace(2, ACTOR_TIGHTROPES_POST_E, ACTOR_TIGHTROPES_POST_F);
        fdTightropePlace(3, ACTOR_TIGHTROPES_POST_G, ACTOR_TIGHTROPES_POST_H);
        fdTightropePlace(4, ACTOR_TIGHTROPES_POST_I, ACTOR_TIGHTROPES_POST_J);
        fdActorGetById(ACTOR_TIGHTROPES_POST_H)->sceneCount = 1;
        if (slGameFlagGet(FLAG_TIGHTROPES_BRIDGE_TURNED))
        {
            fdMapGridCopyMetatilesTo(69, 64, 29, 85, 5, 7);
            fdMapGridCopyMetatileAttributes(46, 20, 5, 5, 29, 21);
            fdMapGridCopyMetatileAttributes(32, 89, 1, 1, 31, 89);
            fdMapGridCopyMetatileAttributes(50, 86, 1, 1, 33, 87);
        }
        else
        {
            fdMapGridCopyMetatilesTo(64, 64, 29, 85, 5, 7);
            fdMapGridCopyMetatileAttributes(52, 20, 5, 5, 29, 21);
            fdMapGridCopyMetatileAttributes(33, 88, 1, 1, 33, 87);
            fdMapGridCopyMetatileAttributes(48, 88, 1, 1, 31, 89);
        }
        if (slGameFlagGet(FLAG_TIGHTROPES_GUST_PATH_CLEARED))
        {
            fdMapGridCopyMetatilesTo(90, 25, 86, 25, 4, 3);
            fdMapGridCopyMetatilesTo(21, 88, 24, 89, 1, 2);
            fdMapGridCopyMetatileAttributes(23, 92, 2, 1, 23, 89);
            fdMapGridCopyMetatileAttributes(18, 33, 2, 1, 23, 25);
        }
        if (slGameFlagGet(FLAG_AIRS_ROCK_TIGHTROPES_PILLAR_PLACED))
            fdActorSetPosFX(
                ACTOR_TIGHTROPES_PILLAR, toFIXED(648), toFIXED(296));
        fdActorPlaceBlocks(AirsRockInsideTightropesPillars);
    }
    else if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_REVEAL_TABLET)
    {
        slGameFlagSet(FLAG_RETREAT_BLOCKED);
        scAirsRockInsideStartRestoringMetatiles();
        for (i = 0; i != 6; i++)
        {
            if (slGameFlagGet(FLAG_FIRST_STONE_VANISHED + i))
            {
                z = 24 - (i << 1);
                fdMapGridCopyMetatilesTo(65, 1, 80, z, 1, 2);
                scFieldMapMetatileSetAttributes(
                    MAPGRID_LAYER_GROUND,
                    16,
                    z,
                    METATILE_ATTRIBUTES(METATILE_BEHAVIOR_WALL, 0));
            }
        }
        fdActorGetById(ACTOR_REVEAL_TABLET)->motionFlags = 0;
        actor = fdActorGetById(ACTOR_REVEAL_TABLET);
        fdActorGetById(ACTOR_REVEAL_TABLET)->groundHeight = toFIXED(16);
        actor->y.fixed                                    = toFIXED(16);
        fdActorSetMovementType(fdActorGetById(ACTOR_REVEAL_TABLET),
                               MOVEMENT_TYPE_TAKE_LEADER_LAYER);
    }
    else if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_TURNING_BRIDGE)
    {
        scAirsRockInsideStartRestoringMetatiles();
        fdTightropeInit();
        fdTightropePlace(
            0, ACTOR_TURNING_BRIDGE_POST_A, ACTOR_TURNING_BRIDGE_POST_B);
        fdTightropePlace(
            1, ACTOR_TURNING_BRIDGE_POST_C, ACTOR_TURNING_BRIDGE_POST_D);
        fdTightropePlace(
            2, ACTOR_TURNING_BRIDGE_POST_E, ACTOR_TURNING_BRIDGE_POST_F);
        if (!slGameFlagGet(FLAG_TURNING_BRIDGE_TURNED))
        {
            fdMapGridCopyMetatilesTo(69, 64, 32, 79, 5, 7);
            fdMapGridCopyMetatileAttributes(49, 15, 5, 5, 32, 15);
            fdMapGridCopyMetatileAttributes(33, 82, 1, 1, 34, 82);
            fdMapGridCopyMetatileAttributes(52, 81, 1, 1, 36, 81);
        }
        else
        {
            fdMapGridCopyMetatilesTo(64, 64, 32, 79, 5, 7);
            fdMapGridCopyMetatileAttributes(49, 21, 5, 5, 32, 15);
            fdMapGridCopyMetatileAttributes(35, 81, 1, 1, 36, 81);
            fdMapGridCopyMetatileAttributes(50, 82, 1, 1, 34, 82);
        }
        if (slGameFlagGet(FLAG_TURNING_BRIDGE_PILLAR_ON_BRIDGE))
            fdActorSetPosFX(
                ACTOR_TURNING_BRIDGE_PILLAR, toFIXED(520), toFIXED(296));
        if (slGameFlagGet(FLAG_AIRS_ROCK_TURNING_BRIDGE_PILLAR_MOVED))
        {
            fdActorSetPosFX(
                ACTOR_TURNING_BRIDGE_PILLAR, toFIXED(312), toFIXED(296));
            fdActorSetSpritePriority(ACTOR_TURNING_BRIDGE_PILLAR, 2);
            fdActorGetById(ACTOR_TURNING_BRIDGE_PILLAR)->motionFlags =
                ACTOR_FALLS;
            fdActorGetById(ACTOR_TURNING_BRIDGE_PILLAR)->groundHeight =
                -toFIXED(32);
            fdMapGridCopyMetatileAttributes(19, 16, 1, 1, 19, 18);
        }
    }
    else if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_PAIRED_STAKES)
    {
        scAirsRockInsideStartRestoringMetatiles();
        fdActorGetById(ACTOR_PAIRED_STAKES_STAKE_A)->sceneCount = 1;
        fdActorGetById(ACTOR_PAIRED_STAKES_STAKE_B)->sceneCount = 1;
        fdActorGetById(ACTOR_PAIRED_STAKES_STAKE_C)->sceneCount = 1;
        fdActorGetById(ACTOR_PAIRED_STAKES_STAKE_D)->sceneCount = 1;
        if (!slGameFlagGet(FLAG_KEEP_PARTY_POSITION))
        {
            slGameFlagSet(FLAG_STAKE_B_DOWN);
            slGameFlagSet(FLAG_STAKE_C_DOWN);
        }
        scAirsRockInsidePlaceStakes(AirsRockInsidePairedStakesStakes);
        if (slGameFlagGet(FLAG_AIRS_ROCK_PAIRED_STAKES_PILLAR_PLACED))
            fdActorSetPosFX(
                ACTOR_PAIRED_STAKES_PILLAR, toFIXED(344), toFIXED(696));
        fdActorPlaceBlocks(AirsRockInsidePairedStakesPillars);
        if (slGameFlagGet(FLAG_PAIRED_STAKES_NORTH_BARRIER_BLOWN_AWAY))
        {
            fdMapGridCopyMetatilesTo(39, 82, 38, 82, 1, 3);
            fdMapGridCopyMetatileAttributes(39, 82, 1, 1, 38, 82);
            fdMapGridCopyMetatileAttributes(38, 19, 1, 1, 38, 18);
        }
        if (slGameFlagGet(FLAG_PAIRED_STAKES_SOUTH_BARRIER_BLOWN_AWAY))
        {
            fdMapGridCopyMetatilesTo(39, 82, 38, 99, 1, 3);
            fdMapGridCopyMetatileAttributes(38, 98, 1, 1, 38, 99);
            fdMapGridCopyMetatileAttributes(38, 35, 1, 1, 38, 37);
        }
    }
    else if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_FACE_VENTS)
    {
        fdQueueMusic(SE_AMBIENT_STREAM);
        REG_BLDALPHA = BLEND_ALPHA(8, 12);
        REG_BLDCNT   = BLDCNT_TGT1_OBJ | BLDCNT_TGT2_ALL;
        slSetEvent(scAirsRockInsidePuffVents, EVENT_PASS_TICK);
        if (slGameFlagGet(FLAG_AIRS_ROCK_FACE_VENTS_FIRST_PILLAR_PLACED))
            fdActorSetPosFX(
                ACTOR_FACE_VENTS_FIRST_PILLAR, toFIXED(280), toFIXED(472));
        if (slGameFlagGet(FLAG_AIRS_ROCK_FACE_VENTS_SECOND_PILLAR_PLACED))
            fdActorSetPosFX(
                ACTOR_FACE_VENTS_SECOND_PILLAR, toFIXED(360), toFIXED(840));
        if (slGameFlagGet(FLAG_AIRS_ROCK_FACE_VENTS_THIRD_PILLAR_PLACED))
        {
            fdActorSetPosFX(
                ACTOR_FACE_VENTS_THIRD_PILLAR, toFIXED(184), toFIXED(616));
            slGameFlagSet(FLAG_SOUTHEAST_VENT_STILL);
        }
        fdActorSetSpritePriority(ACTOR_FACE_VENTS_SECOND_PILLAR, 2);
        fdActorPlaceBlocks(AirsRockInsideFaceVentsPillars);
        scMapMetatileSetAttributes(
            MAPGRID_LAYER_OVERHEAD,
            FIELD_METATILE(
                fdActorGetById(ACTOR_FACE_VENTS_FIRST_PILLAR)->x.fixed),
            FIELD_METATILE(
                fdActorGetById(ACTOR_FACE_VENTS_FIRST_PILLAR)->z.fixed),
            0);
        scMapMetatileSetAttributes(
            MAPGRID_LAYER_OVERHEAD,
            FIELD_METATILE(
                fdActorGetById(ACTOR_FACE_VENTS_SECOND_PILLAR)->x.fixed),
            FIELD_METATILE(
                fdActorGetById(ACTOR_FACE_VENTS_SECOND_PILLAR)->z.fixed),
            0);
        if (!slGameFlagGet(FLAG_AIRS_ROCK_ENTRANCE_STATUE_WOKEN))
            fdActorSetSpriteColor(fdActorGetById(ACTOR_FACE_VENTS_STATUE),
                                  SPRITE_COLOR_GREY);
        else
            scAirsRockInsideWakeStatue(
                fdActorGetById(ACTOR_FACE_VENTS_STATUE), 8, 0);
        fdActorSetSpriteFlags(fdActorGetById(ACTOR_FACE_VENTS_STATUE), 0);
    }
    else if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_WIND_STONE)
    {
        scAirsRockInsideStartRestoringMetatiles();
        if (slGameFlagGet(FLAG_AIRS_ROCK_WIND_STONE_PILLAR_PLACED))
            fdActorSetPosFX(
                ACTOR_WIND_STONE_PILLAR, toFIXED(360), toFIXED(264));
        fdActorPlaceBlocks(AirsRockInsideWindStonePillars);
        scMapMetatileSetAttributes(
            MAPGRID_LAYER_OVERHEAD,
            FIELD_METATILE(fdActorGetById(ACTOR_WIND_STONE_STATUE)->x.fixed),
            FIELD_METATILE(fdActorGetById(ACTOR_WIND_STONE_STATUE)->z.fixed),
            0);
        fdActorGetById(ACTOR_WIND_STONE_STATUE)->steeringFlags = 0;
        if (!slGameFlagGet(FLAG_AIRS_ROCK_ENTRANCE_STATUE_WOKEN))
            fdActorSetSpriteColor(fdActorGetById(ACTOR_WIND_STONE_STATUE),
                                  SPRITE_COLOR_GREY);
        else
            scAirsRockInsideWakeStatue(
                fdActorGetById(ACTOR_WIND_STONE_STATUE), 60, 0);
        fdActorSetSpriteFlags(fdActorGetById(ACTOR_WIND_STONE_STATUE), 0);
        if (slGameFlagGet(FLAG_WIND_STONE_BARRIER_BLOWN_AWAY))
        {
            fdMapGridCopyMetatilesTo(15, 80, 15, 77, 2, 3);
            fdMapGridCopyMetatileAttributes(15, 80, 1, 1, 15, 79);
            fdMapGridCopyMetatileAttributes(17, 15, 2, 1, 15, 15);
        }
    }
    return 0;
}

Sint32 scPrepareMap(void)
{
    if (MainRoutineStateWork.next == SCENE_AIRS_ROCK_INSIDE_HALL)
        scAirsRockInsideSetLedgeMetatilesByLevel();
    return 0;
}

static void   scAirsRockInsideStartWhirlwind(void);

extern Uint32 FieldEffectShortScript[];
extern Uint32 FieldEffectLongScript[];

// clang-format off

// The blocks Move pushes in each room (fdActorPlaceBlocks), ended by -1: the hall's statue.
static Sint16 AirsRockInsideHallPillars[] = {
    ACTOR_HALL_MOVABLE_STATUE, -1,
};

// The entrance room's two pillars.
static Sint16 AirsRockInsideEntrancePillars[] = {
    ACTOR_ENTRANCE_EAST_PILLAR, ACTOR_ENTRANCE_WEST_PILLAR, -1,
};

// The statues room's three pillars and its statue.
static Sint16 AirsRockInsideStatuesPillars[] = {
    ACTOR_STATUES_FIRST_PILLAR,
    ACTOR_STATUES_SECOND_PILLAR,
    ACTOR_STATUES_THIRD_PILLAR,
    ACTOR_STATUES_STATUE_B,
    -1,
};

// The tightropes room's pillar.
static Sint16 AirsRockInsideTightropesPillars[] = {
    ACTOR_TIGHTROPES_PILLAR, -1,
};

// The paired stakes room's four pillars.
static Sint16 AirsRockInsidePairedStakesPillars[] = {
    ACTOR_PAIRED_STAKES_PILLAR,   ACTOR_PAIRED_STAKES_PILLAR_A,
    ACTOR_PAIRED_STAKES_PILLAR_B, ACTOR_PAIRED_STAKES_PILLAR_C,
    -1,
};

// The face vents room's five pillars.
static Sint16 AirsRockInsideFaceVentsPillars[] = {
    ACTOR_FACE_VENTS_THIRD_PILLAR, ACTOR_FACE_VENTS_FIRST_PILLAR,
    ACTOR_FACE_VENTS_SECOND_PILLAR, ACTOR_FACE_VENTS_PILLAR_A,
    ACTOR_FACE_VENTS_PILLAR_B, -1,
};

// The Wind Stone room's pillar and statue.
static Sint16 AirsRockInsideWindStonePillars[] = {
    ACTOR_WIND_STONE_PILLAR, ACTOR_WIND_STONE_STATUE, -1,
};

Uint32 OrbitSparkScript[] = {
    SC_WAIT(6),
    SC_RELEASE,
    SC_END,
};

static Uint32 AirsRockInsideRisingSparkScript[] = {
    SC_MOVE_BY(0, 160, 0),
    SC_SYNC,
    SC_RELEASE,
    SC_END,
};

static Sint32 AirsRockInsideOrbitingSparkScript[] = {
    SC_CALL(scAirsRockInsideOrbitAnchor),
    SC_RELEASE,
    SC_END,
};

#include "shared/lesson_seeking_spark_script.c"

#include "shared/lesson_scripts.c"

const Sint32 *FieldEffectDurationScripts[] = {
    FieldEffectShortScript,
    FieldEffectMediumScript,
    FieldEffectLongScript,
};

static Uint32 AirsRockInsideWhirlwindRisesScript[] = {
    SC_ANIMATION(5),
    SC_WAIT(12),
    SC_RELEASE,
    SC_END,
};

static Uint32 AirsRockInsideWhirlwindFadesScript[] = {
    SC_WAIT(60),
    SC_ANIMATION(5),
    SC_WAIT(12),
    SC_RELEASE,
    SC_END,
};

static Uint32 AirsRockInsidePooledWhirlwindFadesScript[] = {
    SC_ANIMATION(5),
    SC_WAIT(12),
    SC_POSITION(0, 0, 0),
    SC_WAIT(1),
    SC_END,
};

static Uint32 AirsRockInsideWindStoneScript[] = {
    SC_SET(SW_SCALE_Y, toFIXED(3) / 2),
    SC_SET(SW_STEERING, 0),
    SC_ANIMATION(2),
    SC_END,
};

// The paired stakes room's four stakes, as scAirsRockInsidePlaceStakes reads them: each stake, its
// first pose and the flag set while it is sunk.
static Uint16 AirsRockInsidePairedStakesStakes[] = {
    ACTOR_PAIRED_STAKES_STAKE_A, 1, FLAG_STAKE_A_DOWN,
    ACTOR_PAIRED_STAKES_STAKE_B, 1, FLAG_STAKE_B_DOWN,
    ACTOR_PAIRED_STAKES_STAKE_C, 1, FLAG_STAKE_C_DOWN,
    ACTOR_PAIRED_STAKES_STAKE_D, 1, FLAG_STAKE_D_DOWN,
    ACTOR_LIST_END, 0,
};

static SCENE_ENTRANCE AirsRockInsideEntrances[] = {
    {0, CONDITION_ALWAYS, 320, 0, 320, FACING_SOUTH, 0, -1, -1, -1, -1, 0},
    {SCENE_TABLE_END},
};

static SCENE_ENTRANCE AirsRockInsideHallEntrances[] = {
    {1, CONDITION_ALWAYS, 232, 0, 120, FACING_SOUTH, 0, 64, 16, 560, 1008, 0},
    {2, CONDITION_ALWAYS, 152, 0, 136, FACING_SOUTH, 0, 64, 16, 560, 1008, 0},
    {3, CONDITION_ALWAYS, 152, 0, 232, FACING_SOUTH, 0, 64, 16, 560, 1008, 0},
    {4, CONDITION_ALWAYS, 152, 320, 648, FACING_SOUTH, 0, 64, 16, 560, 1008, 0},
    {5, CONDITION_ALWAYS, 152, 128, 648, FACING_SOUTH, 0, 64, 16, 560, 1008, 0},
    {6, CONDITION_ALWAYS, 232, 0, 632, FACING_SOUTH, 0, 64, 16, 560, 1008, 0},
    {7, CONDITION_ALWAYS, 312, 0, 616, FACING_SOUTH, 0, 64, 16, 560, 1008, 0},
    {8, CONDITION_ALWAYS, 472, 0, 136, FACING_SOUTH, 0, 64, 16, 560, 1008, 0},
    {9, CONDITION_ALWAYS, 472, 0, 232, FACING_SOUTH, 0, 64, 16, 560, 1008, 0},
    {10, CONDITION_ALWAYS, 408, 0, 952, FACING_NORTH, 0, 64, 16, 560, 1008, 0},
    {11, CONDITION_ALWAYS, 312, 0, 840, FACING_SOUTH, 0, 64, 16, 560, 1008, 0},
    {12, CONDITION_ALWAYS, 808, 0, 136, FACING_NORTH, 0, 608, 16, 864, 224, 0},
    {13, CONDITION_ALWAYS, 680, 0, 168, FACING_SOUTH, 0, 608, 16, 864, 224, 0},
    {14, CONDITION_ALWAYS, 872, 0, 344, FACING_SOUTH, 0, 592, 256, 976, 1008, 0},
    {15, CONDITION_ALWAYS, 904, 0, 904, FACING_SOUTH, 0, 592, 256, 976, 1008, 0},
    {16, CONDITION_ALWAYS, 312, 0, 808, FACING_SOUTH, 0, 64, 16, 560, 1008, 0},
    {SCENE_TABLE_END},
};

Uint32 SceneExits[] = {
    SCENE_EXITS(AirsRockInsideHall),
    SCENE_EXIT_UNLESS(1, AirsRockInsideEntrance, 2, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(2, AirsRockInsideStatues, 1, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(3, AirsRockInsideTightropes, 4, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(4, AirsRockInsideTurningBridge, 2, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(5, AirsRockInsideHall, 12, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(6, AirsRockInsidePsynergyStone, 1, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(7, AirsRockInsidePsynergyStone, 2, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(8, AirsRockInsidePairedStakes, 1, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(9, AirsRockInsideFaceVents, 1, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(10, AirsRockCliff, 4, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(11, AirsRockInsideHall, 14, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(12, AirsRockInsideHall, 5, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(13, AirsRockInsideHall, 13, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(14, AirsRockInsideWindStone, 2, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(15, AirsRockInsideRevealTablet, 1, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(16, AirsRockInsideEntrance, 3, EXIT_FLAG_NONE),
    SCENE_EXITS(AirsRockInsideEntrance),
    SCENE_EXIT_UNLESS(1, AirsRockSummit, 14, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(2, AirsRockInsideHall, 1, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(3, AirsRockInsideHall, 11, EXIT_FLAG_NONE),
    SCENE_EXITS(AirsRockInsideStatues),
    SCENE_EXIT_UNLESS(1, AirsRockInsideHall, 2, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(2, AirsRockInsideTightropes, 1, EXIT_FLAG_NONE),
    SCENE_EXITS(AirsRockInsideTightropes),
    SCENE_EXIT_UNLESS(1, AirsRockInsideStatues, 2, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(2, AirsRockInsideTurningBridge, 1, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(3, AirsRockInsideWindStone, 1, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(4, AirsRockInsideHall, 3, EXIT_FLAG_NONE),
    SCENE_EXITS(AirsRockInsideRevealTablet),
    SCENE_EXIT_UNLESS(1, AirsRockInsideHall, 16, EXIT_FLAG_NONE),
    SCENE_EXITS(AirsRockInsideTurningBridge),
    SCENE_EXIT_UNLESS(1, AirsRockInsideTightropes, 2, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(2, AirsRockInsideHall, 4, EXIT_FLAG_NONE),
    SCENE_EXITS(AirsRockInsidePairedStakes),
    SCENE_EXIT_UNLESS(1, AirsRockInsideHall, 8, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(2, AirsRockInsideFaceVents, 2, EXIT_FLAG_NONE),
    SCENE_EXITS(AirsRockInsideFaceVents),
    SCENE_EXIT_UNLESS(1, AirsRockInsideHall, 9, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(2, AirsRockInsidePairedStakes, 2, EXIT_FLAG_NONE),
    SCENE_EXITS(AirsRockInsideWindStone),
    SCENE_EXIT_UNLESS(1, AirsRockInsideTightropes, 3, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(2, AirsRockInsideHall, 15, EXIT_FLAG_NONE),
    SCENE_EXITS(AirsRockInsidePsynergyStone),
    SCENE_EXIT_UNLESS(1, AirsRockInsideHall, 6, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(2, AirsRockInsideHall, 7, EXIT_FLAG_NONE),
    SCENE_EXITS_END,
};

static ACTOR_PLACE AirsRockInsidePlacements[] = {
    {SCENE_TABLE_END},
};

static ACTOR_PLACE AirsRockInsideHallPlacements[] = {
    {SPRITE_WIND_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     1, 0, 0, FACING_EAST, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_WIND_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     2, 0, 0, FACING_WEST, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_WIND_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
     3, 0, 0, FACING_NORTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    ACTOR_PLACEMENT(SPRITE_TWISTER_ROCK, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
                    312, 0, 808, FACING_SOUTH, TALK_FACING_KEEP, 0),
    {SPRITE_WIND_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
     5, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    ACTOR_PLACEMENT(SPRITE_WHIRLWIND, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
                    8, 0, 8, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WHIRLWIND, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
                    8, 0, 8, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WHIRLWIND, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
                    8, 0, 8, FACING_SOUTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

static ACTOR_PLACE AirsRockInsideEntrancePlacements[] = {
    {SPRITE_WIND_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     1, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     2, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_TWISTER_ROCK, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     3, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     4, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SCENE_TABLE_END},
};

static ACTOR_PLACE AirsRockInsideStatuesPlacements[] = {
    {SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     1, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_WIND_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     2, 0, 0, FACING_EAST, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_WIND_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     3, 0, 0, FACING_WEST, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     4, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     5, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_WIND_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     6, 0, 0, FACING_WEST, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SCENE_TABLE_END},
};

static ACTOR_PLACE AirsRockInsideTightropesPlacements[] = {
    {SPRITE_WIND_STONE, CONDITION_ALWAYS, (Sint32)AirsRockInsideWindStoneScript,
     1, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     2, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_WIND_STONE, CONDITION_ALWAYS, (Sint32)AirsRockInsideWindStoneScript,
     3, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     4, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     5, 0, 0, FACING_SOUTH, TALK_FACING_KEEP,
     ACTOR_PLACEMENT_AT_SCENE_POINT | ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE},
    {SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     6, 0, 0, FACING_SOUTH, TALK_FACING_KEEP,
     ACTOR_PLACEMENT_AT_SCENE_POINT | ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE},
    {SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     7, 0, 0, FACING_SOUTH, TALK_FACING_KEEP,
     ACTOR_PLACEMENT_AT_SCENE_POINT | ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE},
    {SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     8, 0, 0, FACING_SOUTH, TALK_FACING_KEEP,
     ACTOR_PLACEMENT_AT_SCENE_POINT | ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE},
    {SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     9, 0, 0, FACING_SOUTH, TALK_FACING_KEEP,
     ACTOR_PLACEMENT_AT_SCENE_POINT | ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE},
    {SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     10, 0, 0, FACING_SOUTH, TALK_FACING_KEEP,
     ACTOR_PLACEMENT_AT_SCENE_POINT | ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE},
    {SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     11, 0, 0, FACING_SOUTH, TALK_FACING_KEEP,
     ACTOR_PLACEMENT_AT_SCENE_POINT | ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE},
    {SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     12, 0, 0, FACING_SOUTH, TALK_FACING_KEEP,
     ACTOR_PLACEMENT_AT_SCENE_POINT | ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE},
    {SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     13, 0, 0, FACING_SOUTH, TALK_FACING_KEEP,
     ACTOR_PLACEMENT_AT_SCENE_POINT | ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE},
    {SCENE_TABLE_END},
};

static ACTOR_PLACE AirsRockInsideRevealTabletPlacements[] = {
    {SPRITE_SLATE, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
     1, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    ACTOR_PLACEMENT(SPRITE_SHEBA, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    8, 0, 8, FACING_WEST, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

static ACTOR_PLACE AirsRockInsideTurningBridgePlacements[] = {
    {SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     1, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_WIND_STONE, CONDITION_ALWAYS, (Sint32)AirsRockInsideWindStoneScript,
     2, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_WIND_STONE, CONDITION_ALWAYS, (Sint32)AirsRockInsideWindStoneScript,
     3, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     4, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     5, 0, 0, FACING_SOUTH, TALK_FACING_KEEP,
     ACTOR_PLACEMENT_AT_SCENE_POINT | ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE},
    {SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     6, 0, 0, FACING_SOUTH, TALK_FACING_KEEP,
     ACTOR_PLACEMENT_AT_SCENE_POINT | ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE},
    {SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     7, 0, 0, FACING_SOUTH, TALK_FACING_KEEP,
     ACTOR_PLACEMENT_AT_SCENE_POINT | ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE},
    {SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     8, 0, 0, FACING_SOUTH, TALK_FACING_KEEP,
     ACTOR_PLACEMENT_AT_SCENE_POINT | ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE},
    {SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     9, 0, 0, FACING_SOUTH, TALK_FACING_KEEP,
     ACTOR_PLACEMENT_AT_SCENE_POINT | ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE},
    {SCENE_TABLE_END},
};

static ACTOR_PLACE AirsRockInsidePairedStakesPlacements[] = {
    {SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     1, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     2, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     3, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     4, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     5, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     6, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     7, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     8, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_WIND_STONE, CONDITION_ALWAYS, (Sint32)AirsRockInsideWindStoneScript,
     9, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_WIND_STONE, CONDITION_ALWAYS, (Sint32)AirsRockInsideWindStoneScript,
     10, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SCENE_TABLE_END},
};

static ACTOR_PLACE AirsRockInsideFaceVentsPlacements[] = {
    {SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     1, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     2, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_WIND_STONE, CONDITION_ALWAYS, (Sint32)AirsRockInsideWindStoneScript,
     3, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_WIND_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     4, 0, 0, FACING_WEST, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     5, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     6, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     7, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SCENE_TABLE_END},
};

static ACTOR_PLACE AirsRockInsideWindStonePlacements[] = {
    {SPRITE_WIND_STONE, CONDITION_ALWAYS, (Sint32)AirsRockInsideWindStoneScript,
     1, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     2, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_WIND_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     3, 0, 0, FACING_EAST, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SCENE_TABLE_END},
};

static Sint32 AirsRockInsideStampedMetatile = -1;

static CUE AirsRockInsideHallCues[] = {
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP, 1, CONDITION_ALWAYS, 1},
    {CUE_EXIT, 2, CONDITION_ALWAYS, 2},
    {CUE_EXIT, 3, CONDITION_ALWAYS, 3},
    {CUE_EXIT, 4, CONDITION_ALWAYS, 4},
    {CUE_EXIT, 5, CONDITION_ALWAYS, 5},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN, 6, CONDITION_ALWAYS, 6},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN, 7, CONDITION_ALWAYS, 7},
    {CUE_EXIT, 8, CONDITION_ALWAYS, 8},
    {CUE_EXIT, 9, CONDITION_ALWAYS, 9},
    {CUE_EXIT, 10, CONDITION_ALWAYS, 10},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP, 11, CONDITION_ALWAYS, 11},
    {CUE_EXIT, 12, CONDITION_ALWAYS, 12},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN, 13, CONDITION_ALWAYS, 13},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP, 14, CONDITION_ALWAYS, 14},
    {STEP_CUE_WALKING_INTO(FACING_NORTH), METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_TOWER_DOOR,
     CONDITION_ALWAYS, SCRIPT_REF(scAirsRockInsideOpenTabletRoomDoor)},
    {CUE_STEP, METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_TOWER_DOOR, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideStampOtherMetatileUnderLeader)},
    {CUE_STEP, METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_STEPPING_STONE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideStampMetatileUnderLeader)},
    {CUE_STEP, METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_OTHER_STEPPING_STONE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideStampOtherMetatileUnderLeader)},
    {CUE_STEP, METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_STACKED_STONES, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideStampTallMetatileUnderLeader)},
    {CUE_STEP, METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_STACKED_STONES_NEARER, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideStampTallMetatileUnderLeaderNearer)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_WHIRLWIND, PSYNERGY_PHASE_FIRST), ACTOR_HALL_TWISTER_ROCK,
     FLAG_AIRS_ROCK_HALL_STATUE_WOKEN, SCRIPT_REF(scAirsRockInsideStartWhirlwind)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_WHIRLWIND, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_HALL_TWISTER_ROCK, FLAG_AIRS_ROCK_HALL_STATUE_WOKEN,
     SCRIPT_REF(scAirsRockInsideTakeOverWhirlwind)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND), ACTOR_HALL_TWISTER_ROCK,
     FLAG_AIRS_ROCK_HALL_STATUE_WOKEN, SCRIPT_REF(scAirsRockInsideWakeHallStatue)},
    {CUE_PUSH, 0, CONDITION_ALWAYS, SCRIPT_REF(scAirsRockInsideStartPushingPillar)},
    {CUE_PUSHED, 0, CONDITION_ALWAYS, SCRIPT_REF(scAirsRockInsideFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST), ACTOR_HALL_MOVABLE_STATUE,
     CONDITION_ALWAYS, SCRIPT_REF(scAirsRockInsideStartPushingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_HALL_MOVABLE_STATUE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideFinishPushingPillar)},
    {CUE_RAISED, RAISED_RIDE_WHIRLWIND, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideRideWhirlwind)},
    {CUE_TABLE_END},
};

static CUE AirsRockInsideEntranceCues[] = {
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP, 1, CONDITION_ALWAYS, 1},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN, 2, CONDITION_ALWAYS, 2},
    {STEP_CUE_WALKING_INTO(FACING_SOUTH), METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_ENTRANCE_LEDGE,
     CONDITION_ALWAYS, SCRIPT_REF(scAirsRockInsideJumpDownLedge)},
    {CUE_STEP, METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_STEPPING_STONE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideStampMetatileUnderLeader)},
    {CUE_STEP, METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_OTHER_STEPPING_STONE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideStampOtherMetatileUnderLeader)},
    {CUE_PUSH, 0, CONDITION_ALWAYS, SCRIPT_REF(scAirsRockInsideStartPushingPillar)},
    {CUE_PUSHED, 0, CONDITION_ALWAYS, SCRIPT_REF(scAirsRockInsideFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST), ACTOR_ENTRANCE_EAST_PILLAR,
     FLAG_AIRS_ROCK_ENTRANCE_EAST_PILLAR_PLACED, SCRIPT_REF(scAirsRockInsideStartPushingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_ENTRANCE_EAST_PILLAR,
     FLAG_AIRS_ROCK_ENTRANCE_EAST_PILLAR_PLACED, SCRIPT_REF(scAirsRockInsideFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST), ACTOR_ENTRANCE_WEST_PILLAR,
     FLAG_AIRS_ROCK_ENTRANCE_WEST_PILLAR_PLACED, SCRIPT_REF(scAirsRockInsideStartPushingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_ENTRANCE_WEST_PILLAR,
     FLAG_AIRS_ROCK_ENTRANCE_WEST_PILLAR_PLACED, SCRIPT_REF(scAirsRockInsideFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_WHIRLWIND, PSYNERGY_PHASE_FIRST), ACTOR_ENTRANCE_TWISTER_ROCK,
     FLAG_AIRS_ROCK_ENTRANCE_STATUE_WOKEN, SCRIPT_REF(scAirsRockInsideStartWhirlwind)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_WHIRLWIND, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_ENTRANCE_TWISTER_ROCK, FLAG_AIRS_ROCK_ENTRANCE_STATUE_WOKEN,
     SCRIPT_REF(scAirsRockInsideTakeOverWhirlwind)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND), ACTOR_ENTRANCE_TWISTER_ROCK,
     FLAG_AIRS_ROCK_ENTRANCE_STATUE_WOKEN, SCRIPT_REF(scAirsRockInsideWakeEntranceStatue)},
    {CUE_RAISED, RAISED_RIDE_WHIRLWIND, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideRideWhirlwind)},
    {CUE_TABLE_END},
};

static CUE AirsRockInsideStatuesCues[] = {
    {CUE_EXIT, 1, CONDITION_ALWAYS, 1},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN, 2, CONDITION_ALWAYS, 2},
    {CUE_STEP, METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_STEPPING_STONE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideStampMetatileUnderLeader)},
    {CUE_PUSH, 0, CONDITION_ALWAYS, SCRIPT_REF(scAirsRockInsideStartPushingPillar)},
    {CUE_PUSHED, 0, CONDITION_ALWAYS, SCRIPT_REF(scAirsRockInsideFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST), ACTOR_STATUES_FIRST_PILLAR,
     FLAG_AIRS_ROCK_STATUES_FIRST_PILLAR_PLACED, SCRIPT_REF(scAirsRockInsideStartPushingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_STATUES_FIRST_PILLAR,
     FLAG_AIRS_ROCK_STATUES_FIRST_PILLAR_PLACED, SCRIPT_REF(scAirsRockInsideFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST), ACTOR_STATUES_SECOND_PILLAR,
     FLAG_AIRS_ROCK_STATUES_SECOND_PILLAR_PLACED, SCRIPT_REF(scAirsRockInsideStartPushingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_STATUES_SECOND_PILLAR,
     FLAG_AIRS_ROCK_STATUES_SECOND_PILLAR_PLACED, SCRIPT_REF(scAirsRockInsideFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST), ACTOR_STATUES_THIRD_PILLAR,
     FLAG_AIRS_ROCK_STATUES_THIRD_PILLAR_PLACED, SCRIPT_REF(scAirsRockInsideStartPushingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_STATUES_THIRD_PILLAR,
     FLAG_AIRS_ROCK_STATUES_THIRD_PILLAR_PLACED, SCRIPT_REF(scAirsRockInsideFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST), ACTOR_STATUES_STATUE_B,
     CONDITION_ALWAYS, SCRIPT_REF(scAirsRockInsideStartPushingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_STATUES_STATUE_B, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideFinishPushingPillar)},
    {CUE_RAISED, RAISED_RIDE_WHIRLWIND, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideRideWhirlwind)},
    {CUE_RAISED, CUE_PUFF_REACHES_LEADER, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideRideStatuesVent)},
    {CUE_TABLE_END},
};

static CUE AirsRockInsideTightropesCues[] = {
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP, 1, CONDITION_ALWAYS, 1},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN, 2, CONDITION_ALWAYS, 2},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN, 3, CONDITION_ALWAYS, 3},
    {CUE_EXIT, 4, CONDITION_ALWAYS, 4},
    {CUE_PUSH, 0, CONDITION_ALWAYS, SCRIPT_REF(scAirsRockInsideStartPushingPillar)},
    {CUE_PUSHED, 0, CONDITION_ALWAYS, SCRIPT_REF(scAirsRockInsideFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST), ACTOR_TIGHTROPES_PILLAR,
     FLAG_AIRS_ROCK_TIGHTROPES_PILLAR_PLACED, SCRIPT_REF(scAirsRockInsideStartPushingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_TIGHTROPES_PILLAR,
     FLAG_AIRS_ROCK_TIGHTROPES_PILLAR_PLACED, SCRIPT_REF(scAirsRockInsideFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_WHIRLWIND, PSYNERGY_PHASE_FIRST),
     ACTOR_TIGHTROPES_NORTH_WIND_STONE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideStartWhirlwind)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_WHIRLWIND, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_TIGHTROPES_NORTH_WIND_STONE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideTakeOverWhirlwind)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND), ACTOR_TIGHTROPES_NORTH_WIND_STONE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideBlowGust)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_WHIRLWIND, PSYNERGY_PHASE_FIRST),
     ACTOR_TIGHTROPES_SOUTH_WIND_STONE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideStartWhirlwind)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_WHIRLWIND, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_TIGHTROPES_SOUTH_WIND_STONE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideTakeOverWhirlwind)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND), ACTOR_TIGHTROPES_SOUTH_WIND_STONE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideBlowGust)},
    {CUE_TABLE_END},
};

static CUE AirsRockInsideRevealTabletCues[] = {
    {CUE_EXIT, 1, CONDITION_ALWAYS, 1},
    {CUE_STEP, METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_STEPPING_STONE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideStampMetatileUnderLeader)},
    {CUE_STEP, METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_OTHER_STEPPING_STONE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideStampOtherMetatileUnderLeader)},
    {CUE_STEP, METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_LIGHTING_STONE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideStampWideMetatileUnderLeader)},
    {STEP_CUE_WALKING_INTO(FACING_WEST), 12, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideIgnoreStep)},
    {EXAMINE_CUE_FACING(FACING_NORTH), METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_REVEAL_TABLET,
     CONDITION_ALWAYS, SCRIPT_REF(scAirsRockInsideReadRevealTablet)},
    {EXAMINE_CUE_FACING(FACING_SOUTH), METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_REVEAL_TABLET,
     CONDITION_ALWAYS, SCRIPT_REF(scAirsRockInsideWalkToRevealTablet)},
    {EXAMINE_CUE_FACING(FACING_WEST), METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_REVEAL_TABLET,
     CONDITION_ALWAYS, SCRIPT_REF(scAirsRockInsideReadTabletFacingWest)},
    {EXAMINE_CUE_FACING(FACING_EAST), METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_REVEAL_TABLET,
     CONDITION_ALWAYS, SCRIPT_REF(scAirsRockInsideReadTabletFacingEast)},
    {PSYNERGY_ANYWHERE(ABILITY_REVEAL, PSYNERGY_PHASE_ACTS), 0, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideRevealDoors)},
    {PSYNERGY_ANYWHERE(ABILITY_REVEAL, PSYNERGY_PHASE_FADES), 0, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideHideRevealedDoors)},
    {CUE_RAISED, CUE_FIRST_VANISHING_STONE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideStepOffVanishingStone)},
    {CUE_RAISED, CUE_FIRST_VANISHING_STONE + 1, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideStepOffVanishingStone)},
    {CUE_RAISED, CUE_FIRST_VANISHING_STONE + 2, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideStepOffVanishingStone)},
    {CUE_RAISED, CUE_FIRST_VANISHING_STONE + 3, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideStepOffVanishingStone)},
    {CUE_RAISED, CUE_FIRST_VANISHING_STONE + 4, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideStepOffVanishingStone)},
    {CUE_TABLE_END},
};

static CUE AirsRockInsideTurningBridgeCues[] = {
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP, 1, CONDITION_ALWAYS, 1},
    {CUE_EXIT, 2, CONDITION_ALWAYS, 2},
    {CUE_STEP, METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_STEPPING_STONE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideStampMetatileUnderLeader)},
    {CUE_STEP, METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_OTHER_STEPPING_STONE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideStampOtherMetatileUnderLeader)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_TURNING_BRIDGE_PILLAR,
     FLAG_AIRS_ROCK_TURNING_BRIDGE_PILLAR_MOVED,
     SCRIPT_REF(scAirsRockInsideMoveTurningBridgePillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_WHIRLWIND, PSYNERGY_PHASE_FIRST),
     ACTOR_TURNING_BRIDGE_SOUTH_WIND_STONE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideStartWhirlwind)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_WHIRLWIND, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_TURNING_BRIDGE_SOUTH_WIND_STONE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideTakeOverWhirlwind)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND), ACTOR_TURNING_BRIDGE_SOUTH_WIND_STONE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideBlowGust)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_WHIRLWIND, PSYNERGY_PHASE_FIRST),
     ACTOR_TURNING_BRIDGE_NORTH_WIND_STONE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideStartWhirlwind)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_WHIRLWIND, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_TURNING_BRIDGE_NORTH_WIND_STONE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideTakeOverWhirlwind)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND), ACTOR_TURNING_BRIDGE_NORTH_WIND_STONE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideBlowGust)},
    {CUE_TABLE_END},
};

static CUE AirsRockInsidePairedStakesCues[] = {
    {CUE_EXIT, 1, CONDITION_ALWAYS, 1},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN, 2, CONDITION_ALWAYS, 2},
    {CUE_STEP, METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_STEPPING_STONE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideStampMetatileUnderLeader)},
    {CUE_STEP, METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_STAKE_TOP, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideStepOntoStake)},
    {CUE_PUSH, 0, CONDITION_ALWAYS, SCRIPT_REF(scAirsRockInsideStartPushingPillar)},
    {CUE_PUSHED, 0, CONDITION_ALWAYS, SCRIPT_REF(scAirsRockInsideFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST), ACTOR_PAIRED_STAKES_PILLAR,
     FLAG_AIRS_ROCK_PAIRED_STAKES_PILLAR_PLACED, SCRIPT_REF(scAirsRockInsideStartPushingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_PAIRED_STAKES_PILLAR,
     FLAG_AIRS_ROCK_PAIRED_STAKES_PILLAR_PLACED, SCRIPT_REF(scAirsRockInsideFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_PAIRED_STAKES_PILLAR_A, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideStartPushingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_PAIRED_STAKES_PILLAR_A, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_PAIRED_STAKES_PILLAR_B, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideStartPushingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_PAIRED_STAKES_PILLAR_B, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_PAIRED_STAKES_PILLAR_C, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideStartPushingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_PAIRED_STAKES_PILLAR_C, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS), ACTOR_PAIRED_STAKES_STAKE_A,
     FLAG_STAKE_A_DOWN, SCRIPT_REF(scAirsRockInsidePoundPairedStakesStake)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS), ACTOR_PAIRED_STAKES_STAKE_B,
     FLAG_STAKE_B_DOWN, SCRIPT_REF(scAirsRockInsidePoundPairedStakesStake)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS), ACTOR_PAIRED_STAKES_STAKE_C,
     FLAG_STAKE_C_DOWN, SCRIPT_REF(scAirsRockInsidePoundPairedStakesStake)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS), ACTOR_PAIRED_STAKES_STAKE_D,
     FLAG_STAKE_D_DOWN, SCRIPT_REF(scAirsRockInsidePoundPairedStakesStake)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_WHIRLWIND, PSYNERGY_PHASE_FIRST),
     ACTOR_PAIRED_STAKES_NORTH_WIND_STONE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideStartWhirlwind)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_WHIRLWIND, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_PAIRED_STAKES_NORTH_WIND_STONE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideTakeOverWhirlwind)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND), ACTOR_PAIRED_STAKES_NORTH_WIND_STONE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideBlowGust)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_WHIRLWIND, PSYNERGY_PHASE_FIRST),
     ACTOR_PAIRED_STAKES_SOUTH_WIND_STONE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideStartWhirlwind)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_WHIRLWIND, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_PAIRED_STAKES_SOUTH_WIND_STONE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideTakeOverWhirlwind)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND), ACTOR_PAIRED_STAKES_SOUTH_WIND_STONE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideBlowGust)},
    {CUE_TABLE_END},
};

static CUE AirsRockInsideFaceVentsCues[] = {
    {CUE_EXIT, 1, CONDITION_ALWAYS, 1},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP, 2, CONDITION_ALWAYS, 2},
    {CUE_RAISED, CUE_PUFF_REACHES_LEADER, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideRideFaceVent)},
    {CUE_RAISED, RAISED_RIDE_WHIRLWIND, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideRideWhirlwind)},
    {CUE_PUSH, 0, CONDITION_ALWAYS, SCRIPT_REF(scAirsRockInsideStartPushingPillar)},
    {CUE_PUSHED, 0, CONDITION_ALWAYS, SCRIPT_REF(scAirsRockInsideFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_FACE_VENTS_THIRD_PILLAR, FLAG_AIRS_ROCK_FACE_VENTS_THIRD_PILLAR_PLACED,
     SCRIPT_REF(scAirsRockInsideStartPushingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_FACE_VENTS_THIRD_PILLAR,
     FLAG_AIRS_ROCK_FACE_VENTS_THIRD_PILLAR_PLACED,
     SCRIPT_REF(scAirsRockInsideFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_FACE_VENTS_FIRST_PILLAR, FLAG_AIRS_ROCK_FACE_VENTS_FIRST_PILLAR_PLACED,
     SCRIPT_REF(scAirsRockInsideStartPushingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_FACE_VENTS_FIRST_PILLAR,
     FLAG_AIRS_ROCK_FACE_VENTS_FIRST_PILLAR_PLACED,
     SCRIPT_REF(scAirsRockInsideFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_FACE_VENTS_SECOND_PILLAR, FLAG_AIRS_ROCK_FACE_VENTS_SECOND_PILLAR_PLACED,
     SCRIPT_REF(scAirsRockInsideStartPushingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_FACE_VENTS_SECOND_PILLAR,
     FLAG_AIRS_ROCK_FACE_VENTS_SECOND_PILLAR_PLACED,
     SCRIPT_REF(scAirsRockInsideFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST), ACTOR_FACE_VENTS_PILLAR_A,
     CONDITION_ALWAYS, SCRIPT_REF(scAirsRockInsideStartPushingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_FACE_VENTS_PILLAR_A, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST), ACTOR_FACE_VENTS_PILLAR_B,
     CONDITION_ALWAYS, SCRIPT_REF(scAirsRockInsideStartPushingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_FACE_VENTS_PILLAR_B, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_WHIRLWIND, PSYNERGY_PHASE_FIRST), ACTOR_FACE_VENTS_WIND_STONE,
     CONDITION_ALWAYS, SCRIPT_REF(scAirsRockInsideStartWhirlwind)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_WHIRLWIND, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_FACE_VENTS_WIND_STONE, CONDITION_ALWAYS, SCRIPT_REF(scAirsRockInsideTakeOverWhirlwind)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND), ACTOR_FACE_VENTS_WIND_STONE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideBlowGust)},
    {CUE_TABLE_END},
};

static CUE AirsRockInsideWindStoneCues[] = {
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP, 1, CONDITION_ALWAYS, 1},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN, 2, CONDITION_ALWAYS, 2},
    {CUE_STEP, METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_STEPPING_STONE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideStampMetatileUnderLeader)},
    {CUE_RAISED, RAISED_RIDE_WHIRLWIND, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideRideWhirlwind)},
    {CUE_PUSH, 0, CONDITION_ALWAYS, SCRIPT_REF(scAirsRockInsideStartPushingPillar)},
    {CUE_PUSHED, 0, CONDITION_ALWAYS, SCRIPT_REF(scAirsRockInsideFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST), ACTOR_WIND_STONE_PILLAR,
     FLAG_AIRS_ROCK_WIND_STONE_PILLAR_PLACED, SCRIPT_REF(scAirsRockInsideStartPushingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_WIND_STONE_PILLAR,
     FLAG_AIRS_ROCK_WIND_STONE_PILLAR_PLACED, SCRIPT_REF(scAirsRockInsideFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_WHIRLWIND, PSYNERGY_PHASE_FIRST), ACTOR_WIND_STONE,
     CONDITION_ALWAYS, SCRIPT_REF(scAirsRockInsideStartWhirlwind)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_WHIRLWIND, PSYNERGY_PHASE_BEFORE_CAST), ACTOR_WIND_STONE,
     CONDITION_ALWAYS, SCRIPT_REF(scAirsRockInsideTakeOverWhirlwind)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND), ACTOR_WIND_STONE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideBlowGust)},
    {CUE_TABLE_END},
};

static CUE AirsRockInsidePsynergyStoneCues[] = {
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP, 1, CONDITION_ALWAYS, 1},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP, 2, CONDITION_ALWAYS, 2},
    {CUE_EXAMINE, METATILE_BEHAVIOR_AIRS_ROCK_INSIDE_PSYNERGY_STONE, CONDITION_ALWAYS,
     SCRIPT_REF(scAirsRockInsideCheckPsynergyStone)},
    {CUE_TABLE_END},
};

// The great hall's level the leader stood at when its ledge metatiles were last set; -1 before.
static Sint32 AirsRockInsideLeaderLevel = -1;
#undef fdActorSetHorizontalPosWithTerrain
