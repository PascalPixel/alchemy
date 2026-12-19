// The Kandorean Temple of Master Poi, south-west of Daila, in nine rooms that
// share this overlay (SceneIdKandoreanTempleLifts to
// SceneIdKandoreanTemplePoi).
//
// Its gate is shut for the meditation (scKandoreanTempleStartGate): Kraden
// spots a suspicious wall, and Whirlwind on the weeds in the courtyard's north
// west corner opens a hidden way in through a cave of shallow water
// (scKandoreanTempleFindTheHiddenPassage). Inside, Poi tests three students
// (scKandoreanTempleTestTheStudents), and the party follows the one who can
// levitate, through the door below Poi's statue, into the caverns of his
// trials: the Mimic's chest, the student who gave up, a sheet of water whose
// current pushes Felix south (scKandoreanTemplePushAlongTheCurrent), two vents
// whose round covers rise on gushing columns unless the pillar holds them down
// (KandoreanTempleRunWestVent, KandoreanTempleRunEastVent), the lifts those
// columns push up into the room above, and its shaft the pillar there can
// block; then a pot boiling over a hot floor, and three Chestbeaters
// (scKandoreanTempleFightChestbeaters), after which a ladder comes down to
// Poi's hall. Poi gives the party the Lash Pebble
// (scKandoreanTempleReceiveLash), and Lash ties the rope across to Fog, the
// Mercury Djinni (scKandoreanTempleFightFog). Once Poi has met the party, the
// temple's door in the courtyard opens as Felix walks up to it
// (scKandoreanTempleOpenTheTempleDoor).

#include "field/field.h"
#include "field/field_effect.h"
#include "field/sprite.h"
#include "item_ids.h"
#include "macros.h"
#include "field/actor_script.h"
#include "edition.h"
#include "field/script_inline.h"
#include "field/field_engine.h"
#include "flags.h"
#include "graphics/glyph.h"
#include "scene/exits/kandorean_temple.h"
#include "scene/exits/world_map.h"
#include "field/map_grid.h"
#include "field/call.h"
#include "text/msg_ids.h"

static void scKandoreanTempleArriveOnEastVent(void);
static void scKandoreanTempleArriveOnWestVent(void);
static void scKandoreanTempleCreateLashPebble(void);
static void scKandoreanTempleFindTheRopeOnTheFloor(void);
static void scKandoreanTempleLandFromAbove(void);
static void scKandoreanTempleLowerTheLadder(void);
static void scKandoreanTempleMeetPoi(void);
static void scKandoreanTemplePassTheTest(void);
static void scKandoreanTempleStartChestbeaterRoom(void);
static void scKandoreanTempleStartCurrentRoom(void);
static void scKandoreanTempleStartFogRoom(void);
static void scKandoreanTempleStartLiftRoom(void);
static void scKandoreanTempleStartMimicRoom(void);
static void scKandoreanTempleStartPoisRoom(void);
static void scKandoreanTempleStartStreamRoom(void);
static void scKandoreanTempleStartVentRoom(void);

// The lift room's actors (SceneIdKandoreanTempleLifts), numbering the rows of
// KandoreanTempleLiftRoomPlacements.
typedef enum KANDOREAN_TEMPLE_LIFT_ROOM_ACTOR_ID
{
    // The posts of the two tightropes, a pair to each rope.
    ACTOR_WEST_ROPE_WEST_POST = ACTOR_FIRST_PLACED,
    ACTOR_WEST_ROPE_EAST_POST,
    ACTOR_EAST_ROPE_WEST_POST,
    ACTOR_EAST_ROPE_EAST_POST,
    // The pillar Move pushes along (KandoreanTempleLiftRoomPillarActors).
    ACTOR_LIFT_ROOM_PILLAR,
    ACTOR_WEST_LIFT,
    ACTOR_EAST_LIFT,
    ACTOR_WEST_LIFT_COLUMN, // The columns that grow under the lifts as they
                            // rise.
    ACTOR_EAST_LIFT_COLUMN
} KANDOREAN_TEMPLE_LIFT_ROOM_ACTOR_ID;

// The Chestbeaters' room's actors (SceneIdKandoreanTempleChestbeaters),
// numbering the rows of KandoreanTempleChestbeaterRoomPlacements.
typedef enum KANDOREAN_TEMPLE_CHESTBEATER_ROOM_ACTOR_ID
{
    ACTOR_BOILING_POT =
        ACTOR_FIRST_PLACED,     // The pot of boiling water Move chucks aside
                                // (KandoreanTemplePillarOrPotActors).
    ACTOR_EMBERS_UNDER_THE_POT, // The red embers the pot boils over: an actor
                                // in the pot's sprite at the pot's place, in
                                // its animation 2, the sprite sheet's last
                                // picture alone. It is drawn underfoot with no
                                // shadow, hidden under the pot, and stays
                                // glowing on the floor where the pot stood when
                                // the pot is chucked aside.
    // The sign by the hot floor, which tells of Master Poi's trial.
    ACTOR_POIS_SIGN,
    ACTOR_MIDDLE_CHESTBEATER,
    ACTOR_WEST_CHESTBEATER,
    ACTOR_EAST_CHESTBEATER
} KANDOREAN_TEMPLE_CHESTBEATER_ROOM_ACTOR_ID;

// The vent room's actors (SceneIdKandoreanTempleVents), numbering the rows of
// KandoreanTempleVentRoomPlacements.
typedef enum KANDOREAN_TEMPLE_VENT_ROOM_ACTOR_ID
{
    ACTOR_VENT_ROOM_PILLAR = ACTOR_FIRST_PLACED, // The pillar Move sets on
                                                 // either vent's cover to hold
                                                 // it down.
    ACTOR_WEST_VENT_COVER,                       // The round stone covers of
                                                 // the two vents, which their
                                                 // columns of water lift.
    ACTOR_EAST_VENT_COVER,
    ACTOR_WEST_COLUMN_TOP,                       // The gushing tops of the
                                                 // columns of water that grow
                                                 // under the covers as they
                                                 // rise.
    ACTOR_EAST_COLUMN_TOP,
    // The pieces of the west column below its top, from the highest down. A
    // cover rises on all four while the pillar holds the other vent down;
    // otherwise on the upper two.
    ACTOR_WEST_COLUMN_UPPER_PIECE,
    ACTOR_WEST_COLUMN_MIDDLE_PIECE,
    ACTOR_WEST_COLUMN_LOWER_PIECE,
    ACTOR_WEST_COLUMN_FOOT,
    ACTOR_EAST_COLUMN_UPPER_PIECE,
    ACTOR_EAST_COLUMN_MIDDLE_PIECE,
    ACTOR_EAST_COLUMN_LOWER_PIECE,
    ACTOR_EAST_COLUMN_FOOT
} KANDOREAN_TEMPLE_VENT_ROOM_ACTOR_ID;

// Where the vent room's covers rest, in pixels, and the metatiles under them,
// walled off while their vents blow; and the metatile of the map's top row
// copied over each to carry a leader riding the cover up to the lift above.
#define WEST_COVER_X              216
#define WEST_COVER_Z              216
#define WEST_COVER_METATILE_X     13
#define WEST_COVER_METATILE_Z     13
#define WEST_COVER_CARRY_METATILE 22
#define EAST_COVER_X              376
#define EAST_COVER_Z              248
#define EAST_COVER_METATILE_X     23
#define EAST_COVER_METATILE_Z     15
#define EAST_COVER_CARRY_METATILE 23

// Where the lift room's lifts stand, in pixels, their columns 4 pixels north of
// them, and the metatiles under them, free while they stand level with the
// floor; and the metatile of the map's top row copied over each to take a
// leader riding it down.
#define WEST_LIFT_X               440
#define WEST_LIFT_Z               204
#define WEST_LIFT_METATILE_X      27
#define WEST_LIFT_METATILE_Z      12
#define WEST_LIFT_CARRY_METATILE  21
#define EAST_LIFT_X               600
#define EAST_LIFT_Z               236
#define EAST_LIFT_METATILE_X      37
#define EAST_LIFT_METATILE_Z      14
#define EAST_LIFT_CARRY_METATILE  22

// Fog's room's actors (SceneIdKandoreanTempleFog), numbering the rows of
// KandoreanTempleFogRoomPlacements.
typedef enum KANDOREAN_TEMPLE_FOG_ROOM_ACTOR_ID
{
    ACTOR_FOG_ROPE_FLOOR_POST = ACTOR_FIRST_PLACED, // The posts of the rope
                                                    // Lash ties across to Fog's
                                                    // ledge: the one on the
                                                    // floor below, the rope
                                                    // coiled at its foot, and
                                                    // the one up on the ledge
                                                    // beside Fog.
    ACTOR_FOG_ROPE_LEDGE_POST,
    ACTOR_STUDENT_WHO_GAVE_UP,                      // The student who has given
                                                    // up on the test: "It seems
                                                    // I may not have been ready
                                                    // after all..." He sits on
                                                    // the floor, squashing and
                                                    // stretching now and then,
                                                    // until the party has met
                                                    // Poi.
    ACTOR_FOG                                       // Fog, the Mercury Djinni.
} KANDOREAN_TEMPLE_FOG_ROOM_ACTOR_ID;

// The temple gate's actors (SceneIdKandoreanTempleGate), numbering the rows of
// KandoreanTempleGatePlacements.
typedef enum KANDOREAN_TEMPLE_GATE_ACTOR_ID
{
    ACTOR_WEEDS_OVER_THE_CAVE = ACTOR_FIRST_PLACED, // The weeds over the mouth
                                                    // of the cave, which
                                                    // Whirlwind scatters.
    ACTOR_STUDENT_ASKING_ABOUT_POI,                 // "Have you come to see
                                                    // Master Poi?"
    ACTOR_STUDENT_ON_GUARD_DUTY,                    // "Once the period of
                                                    // meditation has begun,
                                                    // none may enter the temple
                                                    // grounds."
    // The three students meditating in the courtyard.
    ACTOR_STUDENT_WARY_OF_OUTSIDERS,
    ACTOR_STUDENT_ON_THE_FAILED_TEST,
    ACTOR_STUDENT_WHO_WOULD_BE_A_MONK,
    ACTOR_GATE_KRADEN
} KANDOREAN_TEMPLE_GATE_ACTOR_ID;

// Poi's room's actors (SceneIdKandoreanTemplePoi), numbering the rows of
// KandoreanTemplePoisRoomPlacements.
typedef enum KANDOREAN_TEMPLE_POIS_ROOM_ACTOR_ID
{
    // The posts of the room's two ropes: Lash ties the loose end of each.
    ACTOR_SOUTH_ROPE_WEST_POST = ACTOR_FIRST_PLACED,
    ACTOR_SOUTH_ROPE_EAST_POST,
    ACTOR_NORTH_ROPE_EAST_POST,
    ACTOR_NORTH_ROPE_WEST_POST,
    ACTOR_POI,
    // The three students Poi tests, in turn; only the third can levitate well
    // enough to go on to the final test.
    ACTOR_FIRST_TESTED_STUDENT,
    ACTOR_SECOND_TESTED_STUDENT,
    ACTOR_THIRD_TESTED_STUDENT,
    ACTOR_POIS_ROOM_KRADEN
} KANDOREAN_TEMPLE_POIS_ROOM_ACTOR_ID;

// Poi's room's story exits, each leading back into the room by the entrance of
// its number: finding the rope still lying on the floor
// (scKandoreanTempleFindTheRopeOnTheFloor), and coming in through the cave to
// meet Poi (scKandoreanTempleMeetPoi).
enum
{
    KANDOREAN_TEMPLE_POI_ROPE_ON_THE_FLOOR = 13,
    KANDOREAN_TEMPLE_POI_THROUGH_THE_CAVE  = 14
};

// The ways between the three parts of Poi's hall, each exit leading in by the
// entrance on its far side: the test hall in the south, where Poi tests his
// students before the door below his statue; the upper hall north of it, with
// Poi's table and the north rope, reached by two openings in the test hall's
// north wall; and the passage down the west side, from the ladder up out of the
// Chestbeaters' room to the upper hall's west doorway.
enum
{
    KANDOREAN_TEMPLE_POI_TEST_HALL_TO_UPPER_HALL_WEST = 2,
    KANDOREAN_TEMPLE_POI_TEST_HALL_TO_UPPER_HALL_EAST,
    KANDOREAN_TEMPLE_POI_UPPER_HALL_TO_TEST_HALL_WEST,
    KANDOREAN_TEMPLE_POI_UPPER_HALL_TO_TEST_HALL_EAST,
    KANDOREAN_TEMPLE_POI_UPPER_HALL_TO_WEST_PASSAGE,
    KANDOREAN_TEMPLE_POI_WEST_PASSAGE_TO_UPPER_HALL
};

// The entrances, one for each exit above.
enum
{
    KANDOREAN_TEMPLE_POI_TEST_HALL_FROM_UPPER_HALL_WEST = 2,
    KANDOREAN_TEMPLE_POI_TEST_HALL_FROM_UPPER_HALL_EAST,
    KANDOREAN_TEMPLE_POI_UPPER_HALL_FROM_TEST_HALL_WEST,
    KANDOREAN_TEMPLE_POI_UPPER_HALL_FROM_TEST_HALL_EAST,
    KANDOREAN_TEMPLE_POI_UPPER_HALL_FROM_WEST_PASSAGE,
    KANDOREAN_TEMPLE_POI_WEST_PASSAGE_FROM_UPPER_HALL
};

// The rooms' own metatile behaviors, named by room.
typedef enum KANDOREAN_TEMPLE_METATILE_BEHAVIOR
{
    METATILE_BEHAVIOR_SHAFT     = 10, // The lift room's shaft, metatiles (43,
                                      // 10) to (43, 13).
    METATILE_BEHAVIOR_WEST_LIFT = 12, // The west and east lifts while risen,
                                      // metatiles (27, 12) and (37, 14).
    METATILE_BEHAVIOR_EAST_LIFT,
    // The Chestbeaters' room: the metatiles west, south and east of the hot
    // floor under the pot, (19, 29), (20, 30) and (21, 29), and the floor
    // before the Chestbeaters, (19, 12) to (21, 12).
    METATILE_BEHAVIOR_WEST_OF_HOT_FLOOR = 10,
    METATILE_BEHAVIOR_SOUTH_OF_HOT_FLOOR,
    METATILE_BEHAVIOR_EAST_OF_HOT_FLOOR,
    METATILE_BEHAVIOR_BEFORE_CHESTBEATERS = 6,
    METATILE_BEHAVIOR_WEST_VENT_COVER     = 20, // The vent room's covers while
                                                // risen, which carry Felix up.
    METATILE_BEHAVIOR_EAST_VENT_COVER,
    METATILE_BEHAVIOR_CURRENT     = 10,         // The room of the current: the
                                                // sheet of water the current
                                                // runs through.
    METATILE_BEHAVIOR_BEHIND_POST = 10,         // Fog's room: behind and beside
                                                // the rope's posts.
    METATILE_BEHAVIOR_BESIDE_POST,
    // The courtyard: the metatiles just inside and just before the temple's
    // door, kept at (2, 0) and (2, 2) in the rock of the top left corner and
    // laid at (17, 24) and (17, 26) once Poi has been met; the well, metatiles
    // (25, 17) to (26, 18); the west wall Kraden suspects, (5, 15) and (6, 15);
    // the temple's door, (17, 25) and (18, 25); and the five clumps of weeds
    // Cyclone scatters. The front of the well, (25, 19) and (26, 19), is what
    // the party examines.
    METATILE_BEHAVIOR_INSIDE_TEMPLE_DOOR = 4,
    METATILE_BEHAVIOR_BEFORE_TEMPLE_DOOR,
    METATILE_BEHAVIOR_COURTYARD_WELL,
    METATILE_BEHAVIOR_WELL_FRONT       = 200,
    METATILE_BEHAVIOR_SUSPICIOUS_WALL  = 20,
    METATILE_BEHAVIOR_TEMPLE_DOOR      = 10,
    METATILE_BEHAVIOR_FIRST_WEED_CLUMP = 30,
    METATILE_BEHAVIOR_SECOND_WEED_CLUMP,
    METATILE_BEHAVIOR_THIRD_WEED_CLUMP,
    METATILE_BEHAVIOR_FOURTH_WEED_CLUMP,
    METATILE_BEHAVIOR_FIFTH_WEED_CLUMP,
    // Poi's hall: round the opening down to the Chestbeaters' room, metatiles
    // (9, 5), (11, 5) and (10, 6); before the door below Poi's statue, (24, 40)
    // and (25, 40); and Poi's table with the Lash Pebble, (25, 21).
    METATILE_BEHAVIOR_BY_THE_LADDER = 8,
    METATILE_BEHAVIOR_CAVE_DOOR,
    METATILE_BEHAVIOR_POIS_TABLE = 16
} KANDOREAN_TEMPLE_METATILE_BEHAVIOR;

// The Chestbeaters' room's entrance after their battle, which no exit leads to:
// the party is back before the north wall, and the ladder comes down.
enum
{
    ENTRANCE_AFTER_CHESTBEATER_BATTLE = 3
};

// The temple's scene and area flags, by the rooms that read them.
enum
{
    FLAG_ON_WEST_LIFT           = FLAG_SCENE_TEMP(0x08), // The leader stands on
                                                         // the lift room's west
                                                         // or east lift, or on
                                                         // the vent room's west
                                                         // or east cover.
    FLAG_ON_EAST_LIFT           = FLAG_SCENE_TEMP(0x09),
    FLAG_PILLAR_LIFTED_OFF_VENT = FLAG_SCENE_TEMP(0x0a), // Move has lifted the
                                                         // vent room's pillar
                                                         // off a vent's cover.
    FLAG_PILLAR_MOVING          = FLAG_SCENE_TEMP(0x0b), // Move is carrying the
                                                         // vent room's pillar.
    FLAG_WEST_VENT_BLOWING      = FLAG_SCENE_TEMP(0x0c), // The vent room's west
                                                         // or east vent blows,
                                                         // its column of water
                                                         // rising out of its
                                                         // hole under its
                                                         // cover.
    FLAG_EAST_VENT_BLOWING      = FLAG_SCENE_TEMP(0x0d),
    FLAG_VENT_SOUND_PLAYING     = FLAG_SCENE_TEMP(0x0e), // The vents' rush of
                                                         // steam is playing
                                                         // (SE_WAVE).
    FLAG_FOG_ROPE_TIED          = FLAG_SCENE_TEMP(0x0f), // Lash has tied the
                                                         // rope across to Fog,
                                                         // or the south rope of
                                                         // Poi's room.
    FLAG_SOUTH_ROPE_TIED        = FLAG_SCENE_TEMP(0x0f),
    FLAG_NORTH_ROPE_TIED        = FLAG_SCENE_TEMP(0x10), // The north rope of
                                                         // Poi's room is tied
                                                         // across.
    FLAG_PILLAR_BLOCKS_SHAFT    = FLAG_SCENE_TEMP(0x11), // The lift room's
                                                         // pillar blocks the
                                                         // shaft, so stepping
                                                         // over it no longer
                                                         // sinks Felix into it.
    FLAG_CAVE_DOOR_OPEN         = FLAG_SCENE_TEMP(0x12), // The door to the cave
                                                         // below Poi's statue,
                                                         // or the temple's door
                                                         // in the courtyard, is
                                                         // open.
    FLAG_TEMPLE_DOOR_OPEN       = FLAG_SCENE_TEMP(0x12),
    FLAG_KRADEN_SAW_THE_WALL    = FLAG_SCENE_TEMP(0x30), // Kraden has pointed
                                                         // out the suspicious
                                                         // wall by the gate on
                                                         // this visit.
    FLAG_PILLAR_ON_WEST_VENT    = FLAG_AREA_TEMP(0x00),  // Where the vent
                                                         // room's pillar
                                                         // stands, which also
                                                         // decides which of the
                                                         // lift room's lifts
                                                         // runs.
    FLAG_PILLAR_ON_EAST_VENT    = FLAG_AREA_TEMP(0x01),
    FLAG_POT_PUSHED_WEST        = FLAG_AREA_TEMP(0x02),  // Where Move has
                                                         // chucked the
                                                         // Chestbeaters' room's
                                                         // pot of boiling
                                                         // water.
    FLAG_POT_PUSHED_EAST        = FLAG_AREA_TEMP(0x03),
    // The pot is out of the way, and the floor no longer burns.
    FLAG_POT_MOVED              = FLAG_AREA_TEMP(0x04)
};

// How far a wader has gone since its last ring on the water
// (scKandoreanTempleLeaveSplashRings).
Sint32 KandoreanTempleSplashRingCounter BSS_DATA;
// Whether each vent of the vent room blows its steam
// (KandoreanTempleBlowWestVent).
Sint32 KandoreanTempleWestVentBlowing   BSS_DATA;
Sint32 KandoreanTempleEastVentBlowing   BSS_DATA;
// The west and east vents' timers, in ticks through their cycle (VENT_TICK),
// which in the lift room time the lifts at their columns' tops (LIFT_TICK); and
// the angles of the covers' or lifts' float as they bob on their columns.
Sint32 KandoreanTempleWestTimer         BSS_DATA;
Sint32 KandoreanTempleEastTimer         BSS_DATA;
Uint16 KandoreanTempleWestFloatPhase    BSS_DATA;
Uint16 KandoreanTempleEastFloatPhase    BSS_DATA;
// The Lash Pebble lying on Poi's table, until he gives it to the party.
ACTOR *KandoreanTempleLashPebble        BSS_DATA;
static Sint32                           KandoreanTempleSteamScript[];
static Uint32                           KandoreanTempleSplashRingScript[];
static Uint32                           KandoreanTempleSplashScript[];

static void                             scKandoreanTempleStartGate(void);
static Sint32                           KandoreanTempleMeditateScript[];
static Sint32                           KandoreanTempleSquashAndStretchScript[];

static Uint32                           KandoreanTempleLookAroundScript[];
static Sint16                           KandoreanTempleLiftRoomPillarActors[];
static Sint16                           KandoreanTemplePillarOrPotActors[];

// The map state as the two water rooms write it: MAP_STATE.groundEffects as its
// two fields, the footprints and the kind of wading, which they set to 1.
typedef struct MAP_STATE_GROUND_EFFECTS
{
    Sint32 *origin;
    Sint32  shakeX, shakeY, shakeDecay;
    Uint8  *script;
    Uint16  flags;
    Uint8   wideTiles;
    Uint8   footprints : 2;
    Uint8   wading     : 2;
} MAP_STATE_GROUND_EFFECTS;

static SCENE_REGION KandoreanTempleStreamRoomRegions[];
static ACTOR_PLACE  KandoreanTempleGatePlacements[];
static ACTOR_PLACE  KandoreanTemplePoisRoomPlacements[];
static CUE          KandoreanTempleMimicRoomCues[];
static SCENE_REGION KandoreanTempleChestbeaterRoomRegions[];
static ACTOR_PLACE  KandoreanTemplePlacements[];
static ACTOR_PLACE  KandoreanTempleLiftRoomPlacements[];
static ACTOR_PLACE  KandoreanTempleChestbeaterRoomPlacements[];
static ACTOR_PLACE  KandoreanTempleVentRoomPlacements[];
static ACTOR_PLACE  KandoreanTempleFogRoomPlacements[];
static CUE          KandoreanTempleCues[];
static CUE          KandoreanTempleLiftRoomCues[];
static CUE          KandoreanTempleChestbeaterRoomCues[];
static CUE          KandoreanTempleVentRoomCues[];
static CUE          KandoreanTempleStreamRoomCues[];
static CUE          KandoreanTempleCurrentRoomCues[];
static CUE          KandoreanTempleFogRoomCues[];
static CUE          KandoreanTempleGateCues[];
static CUE          KandoreanTemplePoisRoomCues[];
static void         scKandoreanTempleArriveOnEastLift(void);

static void         scKandoreanTempleTestTheStudents(void);
static Uint32       KandoreanTempleLeaderStepsAsideScript[];
static Uint32       KandoreanTempleKradenStepsAsideScript[];
static Uint32       KandoreanTemplePoiWalksToTheRopeScript[];

static void         scKandoreanTempleFindTheHiddenPassage(void);
static void         scKandoreanTempleFightChestbeaters(void);

extern Uint32       FieldEffectShortScript[];
extern Uint32       FieldEffectMediumScript[];

static Sint32       KandoreanTempleHighFlameScript[];
static Sint32       KandoreanTempleLowFlameScript[];
static Sint32       KandoreanTempleFlameScript[];

static void         scKandoreanTempleArriveOnWestLift(void);
static void scKandoreanTempleLeaveSplashRings(ACTOR *actor, Sint32 step);
static void scKandoreanTempleSpawnSplashRing(ACTOR *actor);
static void scKandoreanTemplePushSouth(ACTOR *actor, FIXED dz);

// The Kandorean Temple's story, from the hidden passage Kraden suspects to the
// ladder that unrolls once the Chestbeaters are beaten.
#define FLAG_HIDDEN_PASSAGE_FOUND   0x842
#define FLAG_ASKED_ABOUT_POI        0x845
#define FLAG_TOLD_OF_THE_MEDITATION 0x846
#define FLAG_STUDENTS_TESTED        0x848
#define FLAG_MET_POI                0x849
#define FLAG_LASH_RECEIVED          0x84a
#define FLAG_LADDER_LOWERED         0x92d

// Talking to Fog starts its battle.
static void scKandoreanTempleFightFog(void)
{
    fdRequestDjinnBattle(ACTOR_FOG, DJINNI_FOG);
}

// Unused: a cloud of steam's script call, from the steam script's unreached
// tail; counts down its life and reports whether any is left.
static Uint32 scKandoreanTempleCountDownSteam(ACTOR *actor)
{
    if (--actor->userValue)
        return 1;
    return 0;
}

// A meditating student's update: now and then, every four to eight seconds, an
// ellipsis over his head.
static Sint32 scKandoreanTempleMeditate(ACTOR *actor)
{
    if (actor->emoteTicks != 0)
    {
        actor->emoteTicks--;
    }
    else
    {
        fdActorShowEmoteById(
            actor->emoteActorId, EMOTE_IN_FRONT | EMOTE_ELLIPSIS, 0);
        actor->emoteTicks = (slRandomBelow(240)) + 240;
    }
    return 1;
}

// An actor script call, each tick: every 60 to 149 ticks the actor squashes and
// stretches back to its own shape over six ticks.
static Sint32 scKandoreanTempleSquashAndStretch(ACTOR *actor)
{
    switch (actor->timer)
    {
        case 6:
            actor->scaleX -= toFIXED(1) / 4;
            actor->scaleY += toFIXED(1) / 8;
            break;
        case 4:
            actor->scaleX += toFIXED(1) / 8;
            actor->scaleY -= toFIXED(1) / 16;
            break;
        case 2:
            actor->scaleX += toFIXED(1) / 16;
            actor->scaleY -= toFIXED(1) / 32;
            break;
        case 0:
            actor->scaleX = toFIXED(1);
            actor->scaleY = toFIXED(1);
            actor->timer  = slRandom() % 90 + 60;
            break;
    }
    actor->timer--;
    return 1;
}

// Sets up a torch's flame in Poi's room: still in the air, at four fifths of
// its size, with no shadow, never a talk or Psynergy target.
static Sint32 scKandoreanTemplePlaceFlame(ACTOR *actor)
{
    actor->motionFlags     = 0;
    actor->scaleX          = toFIXED(4) / 5;
    actor->scaleY          = toFIXED(4) / 5;
    actor->collisionFlags |= ACTOR_NOT_TARGETED;
    fdActorSetSpriteFlags(actor, 0);
    return 0;
}

const SCENE_ENTRANCE *scGetEntrances(void)
{
    return SceneEntrances;
}

// The regions of the rooms whose exits are rectangles: the Chestbeaters' room
// and the stream room.
const SCENE_REGION *scGetExitRegions(void)
{
    Sint32 scene = MainRoutineStateWork.next;

    if (scene == SCENE_KANDOREAN_TEMPLE_CHESTBEATERS)
        return KandoreanTempleChestbeaterRoomRegions;
    if (scene == SCENE_KANDOREAN_TEMPLE_STREAM)
        return KandoreanTempleStreamRoomRegions;
    return 0;
}

const Uint32 *scGetExits(void)
{
    return SceneExits;
}

// The current room's actors. Once the party has met Poi, the gate's three
// students, no longer meditating, turn to the party when spoken to; in Poi's
// room the first and third tested students turn too, and the second stands
// elsewhere.
const ACTOR_PLACE *scGetActorPlacements(void)
{
    Sint32 scene = MainRoutineStateWork.next;

    if (scene == SCENE_KANDOREAN_TEMPLE_LIFTS)
        return KandoreanTempleLiftRoomPlacements;
    if (scene == SCENE_KANDOREAN_TEMPLE_CHESTBEATERS)
        return KandoreanTempleChestbeaterRoomPlacements;
    if (scene == SCENE_KANDOREAN_TEMPLE_VENTS)
        return KandoreanTempleVentRoomPlacements;
    if (scene == SCENE_KANDOREAN_TEMPLE_FOG)
        return KandoreanTempleFogRoomPlacements;
    if (scene == SCENE_KANDOREAN_TEMPLE_GATE)
    {
        if (slGameFlagGet(FLAG_MET_POI))
        {
            KandoreanTempleGatePlacements[ACTOR_STUDENT_WARY_OF_OUTSIDERS
                                          - ACTOR_FIRST_PLACED]
                .talkFacing = TALK_FACING_PARTY;
            KandoreanTempleGatePlacements[ACTOR_STUDENT_ON_THE_FAILED_TEST
                                          - ACTOR_FIRST_PLACED]
                .talkFacing = TALK_FACING_PARTY;
            KandoreanTempleGatePlacements[ACTOR_STUDENT_WHO_WOULD_BE_A_MONK
                                          - ACTOR_FIRST_PLACED]
                .talkFacing = TALK_FACING_PARTY;
        }
        return KandoreanTempleGatePlacements;
    }
    if (scene == SCENE_KANDOREAN_TEMPLE_POI)
    {
        if (slGameFlagGet(FLAG_MET_POI))
        {
            KandoreanTemplePoisRoomPlacements[ACTOR_FIRST_TESTED_STUDENT
                                              - ACTOR_FIRST_PLACED]
                .talkFacing = TALK_FACING_PARTY_THEN_WATCH;
            KandoreanTemplePoisRoomPlacements[ACTOR_SECOND_TESTED_STUDENT
                                              - ACTOR_FIRST_PLACED]
                .x = toFIXED(368);
            KandoreanTemplePoisRoomPlacements[ACTOR_SECOND_TESTED_STUDENT
                                              - ACTOR_FIRST_PLACED]
                .z = toFIXED(694);
            KandoreanTemplePoisRoomPlacements[ACTOR_THIRD_TESTED_STUDENT
                                              - ACTOR_FIRST_PLACED]
                .talkFacing = TALK_FACING_PARTY_AND_BACK;
        }
        return KandoreanTemplePoisRoomPlacements;
    }
    return KandoreanTemplePlacements;
}

// Felix walks past the courtyard's west wall, metatiles (5, 15) and (6, 15),
// before the hidden passage is found: Kraden walks up beside him and says the
// wall looks rather suspicious, and the two nod.
static void scKandoreanTempleKradenSuspectsTheWall(void)
{
    ACTOR *actor;

    if (slGameFlagGet(FLAG_HIDDEN_PASSAGE_FOUND) == 0)
    {
        slGameFlagSet(FLAG_KRADEN_SAW_THE_WALL);
        fdScriptStart();
        fdScriptEndLastingPsynergy(0);
        fdActorWalkToAndWaitById(ACTOR_FELIX, 104, 252);
        fdActorFaceDirection(ACTOR_FELIX, FACING_NORTHWEST, 0);
        scFieldActorLaunchFromLeader(ACTOR_GATE_KRADEN, -16, -16, FACING_NORTH);
        fdActorWaitForMoveById(ACTOR_GATE_KRADEN);
        fdScriptWait(20);
        fdScriptSetMessageId((Sint32)MsgKandoreanTempleSuspiciousWall);
        // "This wall looks rather suspicious, wouldn't you say, Felix?"
        fdScriptShowMessageAndWait(ACTOR_GATE_KRADEN, 0);
        fdActorFaceDirectionAndRefreshById(ACTOR_GATE_KRADEN, FACING_SOUTHEAST);
        fdScriptWait(30);
        fdActorSetAnimationById(ACTOR_GATE_KRADEN, ANIM_NOD);
        fdActorSetAnimationAndWait(ACTOR_FELIX, ANIM_NOD);
        fdScriptWait(20);
        fdActorSetSpeed(ACTOR_GATE_KRADEN, 1.2);
        fdActorSetAnimationById(ACTOR_GATE_KRADEN, ANIM_WALK);
        actor = fdActorGetById(ACTOR_FELIX);
        if (actor)
            fdActorSetDestinationById(ACTOR_GATE_KRADEN,
                                      actor->x.part[0].integer,
                                      actor->z.part[0].integer);
        fdActorWaitForMoveById(ACTOR_GATE_KRADEN);
        fdActorSetPos(ACTOR_GATE_KRADEN, 0, 0);
        fdScriptEnd();
    }
}

// The current room's cues.
const CUE *scGetCues(void)
{
    Sint32 scene = MainRoutineStateWork.next;

    if (scene == SCENE_KANDOREAN_TEMPLE_LIFTS)
        return KandoreanTempleLiftRoomCues;
    if (scene == SCENE_KANDOREAN_TEMPLE_MIMIC)
        return KandoreanTempleMimicRoomCues;
    if (scene == SCENE_KANDOREAN_TEMPLE_CHESTBEATERS)
        return KandoreanTempleChestbeaterRoomCues;
    if (scene == SCENE_KANDOREAN_TEMPLE_VENTS)
        return KandoreanTempleVentRoomCues;
    if (scene == SCENE_KANDOREAN_TEMPLE_STREAM)
        return KandoreanTempleStreamRoomCues;
    if (scene == SCENE_KANDOREAN_TEMPLE_CURRENT)
        return KandoreanTempleCurrentRoomCues;
    if (scene == SCENE_KANDOREAN_TEMPLE_FOG)
        return KandoreanTempleFogRoomCues;
    if (scene == SCENE_KANDOREAN_TEMPLE_GATE)
        return KandoreanTempleGateCues;
    if (scene == SCENE_KANDOREAN_TEMPLE_POI)
        return KandoreanTemplePoisRoomCues;
    return KandoreanTempleCues;
}

// Each call of scKandoreanTempleLeaveSplashRings on a moving wader counts two
// toward the next ring on the water, or four when half its speeds across and
// down together pass SPLASH_RING_FAST_SPEED (a 16.16 speed, just under three
// quarters of a pixel a tick); past SPLASH_RING_STRIDE a ring spreads at its
// feet.
#define SPLASH_RING_FAST_SPEED 48000
#define SPLASH_RING_STRIDE     40

// Unused: takes the leader's shadow away and counts one step of its wading
// (scKandoreanTempleLeaveSplashRings).
UNUSED static void scKandoreanTempleStartSplashRings(void)
{
    ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);

    fdActorSetSpriteFlags(fdActorGetById(MainRoutineStateWork.leaderActorId),
                          0);
    scKandoreanTempleLeaveSplashRings(leader, 0);
}

// Counts one step of an actor through the water, more when it moves fast, and
// spreads a ring on the water at its feet once enough are counted.
static void scKandoreanTempleLeaveSplashRings(ACTOR *actor, Sint32 step)
{
    Sint32  speed   = (actor->velocityX + actor->velocityZ) >> 1;
    Sint32 *counter = &KandoreanTempleSplashRingCounter;

    if (speed < 0)
        speed = -speed;
    if ((Uint32)speed > SPLASH_RING_FAST_SPEED)
        *counter += 4;
    else if (speed != 0)
        *counter += 2;
    KandoreanTempleSplashRingCounter += step;
    if (KandoreanTempleSplashRingCounter > SPLASH_RING_STRIDE)
    {
        scKandoreanTempleSpawnSplashRing(actor);
        KandoreanTempleSplashRingCounter = 0;
    }
}

// Spreads a translucent ring on the water at an actor's feet, which goes after
// 24 ticks.
static void scKandoreanTempleSpawnSplashRing(ACTOR *actor)
{
    ACTOR *ring = scFieldActorCreate(
        SPRITE_SPLASH_RING, actor->x.fixed, actor->y.fixed, actor->z.fixed);
    SPR *sprite;

    if (ring)
    {
        sprite = ring->sprite;
        fdActorStartScript(ring, KandoreanTempleSplashRingScript);
        ring->motionFlags   = 0;
        ring->layer         = 1;
        ring->priorityFlags = ACTOR_PRIORITY_UNDERFOOT;
        if (sprite)
        {
            fdSpriteStartAnimation(sprite, 2);
            sprite->image.objectMode = OBJ_MODE_SEMI_TRANSPARENT;
            sprite->flags            = 0;
            sprite->image.priority   = 3;
        }
    }
}

// Felix wades into the sheet of water that pours south from the waterfall in
// the room of the current, any of its metatiles: the current pushes him south,
// splashing at his feet, unless he runs against it.
static void scKandoreanTemplePushAlongTheCurrent(void)
{
    ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    ACTOR *splash;

    if ((TickCount & 7) == 0)
    {
        splash = scFieldActorCreate(SPRITE_WADING_SPLASH,
                                    leader->x.fixed,
                                    leader->y.fixed + toFIXED(6),
                                    leader->z.fixed);
        if (splash)
        {
            fdActorSetSpriteFlags(splash, 0);
            fdActorSelectAnimation(splash, 1);
            fdActorStartScript(splash, KandoreanTempleSplashScript);
        }
    }
    scKandoreanTemplePushSouth(leader, toFIXED(0.85));
}

// Moves an actor and the camera south by dz, unless the map stops it eight
// pixels ahead or ahead to either side.
static void scKandoreanTemplePushSouth(ACTOR *actor, FIXED dz)
{
    ACTOR *focus = FieldStateWork->camera;
    FIXED  pos[3];

    pos[0] = actor->x.fixed;
    pos[1] = actor->y.fixed;
    pos[2] = actor->z.fixed + dz;
    fdMapGridCheckCollision(actor, pos);
    pos[0] = actor->x.fixed;
    pos[1] = actor->y.fixed;
    pos[2] = actor->z.fixed + toFIXED(8);
    if (fdMapGridCheckCollision(actor, pos) > 0)
        return;
    pos[0] = actor->x.fixed + toFIXED(5.7);
    pos[1] = actor->y.fixed;
    pos[2] = actor->z.fixed + toFIXED(5.7);
    if (fdMapGridCheckCollision(actor, pos) > 0)
        return;
    pos[0] = actor->x.fixed - toFIXED(5.7);
    pos[1] = actor->y.fixed;
    pos[2] = actor->z.fixed + toFIXED(5.7);
    if (fdMapGridCheckCollision(actor, pos) > 0)
        return;
    focus->z.fixed += dz;
    actor->z.fixed += dz;
}

// Whether actor a is within twelve pixels across and eight deep of actor b.
static Bool scKandoreanTempleIsOverActor(ACTOR *a, ACTOR *b)
{
    FIXED left  = b->x.fixed - toFIXED(12);
    FIXED right = b->x.fixed + toFIXED(12);

    if (a->x.fixed > left && a->x.fixed < right
        && a->z.fixed > b->z.fixed - toFIXED(8)
        && a->z.fixed < b->z.fixed + toFIXED(8))
        return TRUE;
    return FALSE;
}

// A cloud of the vents' steam: drifts and slows, grows and turns, and rises
// instead of drifting on where the leader or the pillar stands over it. A cloud
// keeps its drift across in its bounce and south in its sceneWord, how fast it
// grows across and up in its speedLimit and acceleration, and its spin in its
// timer.
static void scKandoreanTempleUpdateVentSteam(ACTOR *actor)
{
    ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    ACTOR *pillar = fdActorGetById(ACTOR_VENT_ROOM_PILLAR);
    FIXED  vx     = actor->bounce;
    FIXED  vz;
    SPR   *sprite;
    Sint32 rate;
    Sint32 scale;

    actor->x.fixed   += vx;
    actor->y.fixed   += actor->gravity;
    vz                = actor->sceneWord;
    actor->z.fixed   += vz;
    actor->bounce     = vx - vx / FIELD_EFFECT_DRAG_X;
    actor->sceneWord  = vz - vz / FIELD_EFFECT_DRAG_Z;
    rate              = actor->speedLimit;
    scale             = actor->scaleX;
    sprite            = actor->sprite;
    actor->scaleX     = scale + rate;
    actor->scaleY    += actor->acceleration;
    sprite->rotation += actor->spin;
    if (leader->y.fixed == 0)
    {
        if (scKandoreanTempleIsOverActor(actor, leader))
        {
            actor->z.fixed   -= actor->sceneWord;
            actor->gravity   += actor->sceneWord >> 2;
            actor->sceneWord  = 0;
        }
        if (leader->y.fixed == 0 && scKandoreanTempleIsOverActor(actor, pillar))
        {
            actor->z.fixed   -= actor->sceneWord;
            actor->gravity   += actor->sceneWord >> 2;
            actor->sceneWord  = 0;
        }
    }
}

// Sets up a cloud of steam on the given sprite priority: translucent, no
// shadow, its script.
static void scKandoreanTempleInitSteam(ACTOR *actor, Sint32 priority)
{
    SPR *sprite;

    actor->motionFlags     = 0;
    actor->collisionFlags  = 0;
    actor->priorityFlags   = ACTOR_PRIORITY_UNDERFOOT;
    sprite                 = actor->sprite;
    sprite->image.priority = priority;
    fdActorSetSpriteFlags(actor, 0);
    fdActorSelectAnimation(actor, 2);
    fdActorStartScript(actor, KandoreanTempleSteamScript);
    fdActorSetSpriteColor(actor, SPRITE_COLOR_BLUE_TINT);
    actor->spin         = 0;
    actor->speedLimit   = 0;
    actor->acceleration = 0;
}

// Blows a cloud of steam from a vent at position, drifting south at the given
// strength.
static void scKandoreanTempleBlowSteam(Sint32 *position, Sint32 strength)
{
    ACTOR *actor = scFieldActorCreate(
        SPRITE_DUST_CLOUD, position[0], position[1], position[2] - toFIXED(2));

    if (actor)
    {
        Sint32 timer;

        actor->bounce =
            slCos((slRandomBelow(TRIG_TURN * 3 / 16)) + TRIG_TURN * 3 / 16);
        actor->gravity   = (Uint16)slRandom();
        actor->sceneWord = (Uint16)(slRandom() * 2) + strength;
        timer            = (Uint16)slRandom() - 32768;
        actor->spin      = timer;
        scKandoreanTempleInitSteam(actor, 3);
        actor->update = (OBJECT_UPDATE)scKandoreanTempleUpdateVentSteam;
        fdActorSetBlendMode(actor, 1);
    }
}

// A cloud of the lift room's stream of steam: as the vents' clouds, held down
// by the leader or the lift room's pillar.
static void scKandoreanTempleUpdateStreamSteam(ACTOR *actor)
{
    ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    ACTOR *pillar = fdActorGetById(ACTOR_LIFT_ROOM_PILLAR);
    FIXED  vx     = actor->bounce;
    FIXED  vz;
    SPR   *sprite;
    Sint32 rate;
    Sint32 scale;

    actor->x.fixed   += vx;
    actor->y.fixed   += actor->gravity;
    vz                = actor->sceneWord;
    actor->z.fixed   += vz;
    actor->bounce     = vx - vx / FIELD_EFFECT_DRAG_X;
    actor->sceneWord  = vz - vz / FIELD_EFFECT_DRAG_Z;
    rate              = actor->speedLimit;
    scale             = actor->scaleX;
    sprite            = actor->sprite;
    actor->scaleX     = scale + rate;
    actor->scaleY    += actor->acceleration;
    sprite->rotation += actor->spin;
    if (scKandoreanTempleIsOverActor(actor, leader))
    {
        actor->sprite->image.priority  = 3;
        actor->z.fixed                -= actor->sceneWord;
        actor->gravity                += actor->sceneWord >> 2;
        actor->sceneWord               = 0;
    }
    if (scKandoreanTempleIsOverActor(actor, pillar))
    {
        actor->sprite->image.priority  = 3;
        actor->z.fixed                -= actor->sceneWord;
        actor->gravity                += actor->sceneWord >> 3;
        actor->sceneWord               = 0;
    }
}

// Blows a cloud of steam from the lift room's stream.
static void scKandoreanTempleBlowStreamSteam(void)
{
    ACTOR *actor = scFieldActorCreate(
        SPRITE_DUST_CLOUD, toFIXED(696), toFIXED(28), toFIXED(156));

    if (actor)
    {
        Sint32 timer;

        actor->bounce =
            slCos((slRandomBelow(TRIG_TURN * 3 / 16)) + TRIG_TURN * 3 / 16);
        actor->gravity   = (Uint16)slRandom();
        actor->sceneWord = (Uint16)(slRandom() * 2) + toFIXED(11) / 2;
        timer            = (Uint16)slRandom() - 32768;
        actor->spin      = timer;
        scKandoreanTempleInitSteam(actor, 1);
        actor->update = (OBJECT_UPDATE)scKandoreanTempleUpdateStreamSteam;
        fdActorSetBlendMode(actor, 1);
    }
}

// Unused: gives the leader its shadow back.
UNUSED static void scKandoreanTempleRestoreLeaderShadow(void)
{
    fdActorSetSpriteFlags(fdActorGetById(MainRoutineStateWork.leaderActorId),
                          SPRITE_FLAG_SHADOW);
}

// Sets a lift or a vent's cover at rest: flat on the floor in its lowered
// animation, drawn underfoot behind the scenery, and disabled.
static void scKandoreanTemplePrepareLift(Sint32 id)
{
    ACTOR *actor          = fdActorGetById(id);

    actor->sceneCount     = 1;
    actor->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;
    fdActorSetAnimationById(id, 1);
    fdActorSetSpritePriority(id, 3);
    fdActorDisableById(id);
}

// Sets a lift's column or a piece of one at rest, disabled.
static void scKandoreanTemplePrepareColumn(Sint32 id)
{
    fdActorGetById(id)->sceneCount = 1;
    fdActorSetSpritePriority(id, 2);
    fdActorDisableById(id);
}

// Poi casts Lash on the north rope's east post.
static void scKandoreanTempleCastLash(void)
{
    fdPsynergyLoadResources(ABILITY_LASH, 1);
    fdPsynergySetupActorPair(ACTOR_POI, ACTOR_NORTH_ROPE_EAST_POST);
    fdPsynergyStartCast();
    fdPsynergyRunHandler(1);
    fdBattleEffectStopMainActor();
    fdPsynergyEnd();
}

// Defines a vent's tick event: while blowing is set, a cloud of steam of the
// given strength puffs from (x, z), 16.16 pixels, every period ticks.
#define DEFINE_KANDOREAN_TEMPLE_VENT(name, blowing, period, x, z, strength)    \
    static void name(void)                                                     \
    {                                                                          \
        Sint32 pos[3];                                                         \
        if (blowing != 0 && TickCount % period == 0)                           \
        {                                                                      \
            SET_VECTOR(pos, x, 0, z);                                          \
            scKandoreanTempleBlowSteam(pos, strength);                         \
        }                                                                      \
    }

// The west vent's event: while it blows, a cloud of steam every ninth tick.
DEFINE_KANDOREAN_TEMPLE_VENT(KandoreanTempleBlowWestVent,
                             KandoreanTempleWestVentBlowing,
                             9,
                             toFIXED(296),
                             toFIXED(176),
                             toFIXED(2))

// The east vent's event: while it blows, a stronger cloud every fifth tick.
DEFINE_KANDOREAN_TEMPLE_VENT(KandoreanTempleBlowEastVent,
                             KandoreanTempleEastVentBlowing,
                             5,
                             toFIXED(344),
                             toFIXED(160),
                             toFIXED(4))

// The lift room's event: a cloud of steam from the stream every fifth tick.
static void scKandoreanTempleBlowStream(void)
{
    if (TickCount % 5 == 0)
        scKandoreanTempleBlowStreamSteam();
}

// Lowers a piece of the west column flat under its cover.
static void scKandoreanTempleLowerWestColumn(Sint32 id)
{
    fdActorGetById(id)->scaleY = toFIXED(1) / 32;
    scFieldActorSetPosAndResetMotion(
        fdActorGetById(id), toFIXED(WEST_COVER_X), 0, toFIXED(WEST_COVER_Z));
}

// Lowers a piece of the east column flat under its cover.
static void scKandoreanTempleLowerEastColumn(Sint32 id)
{
    fdActorGetById(id)->scaleY = toFIXED(1) / 32;
    scFieldActorSetPosAndResetMotion(
        fdActorGetById(id), toFIXED(EAST_COVER_X), 0, toFIXED(EAST_COVER_Z));
}

// Grows a column piece by scale and raises it by dy.
static void scKandoreanTempleGrowColumn(Sint32 id, FIXED dy, Sint32 scale)
{
    ACTOR *actor    = fdActorGetById(id);

    actor->scaleY  += scale;
    actor->y.fixed += dy;
    actor->z.fixed -= dy;
}

// Shrinks a column piece by scale and lowers it by dy.
static void scKandoreanTempleShrinkColumn(Sint32 id, FIXED dy, Sint32 scale)
{
    ACTOR *actor    = fdActorGetById(id);

    actor->scaleY  -= scale;
    actor->y.fixed -= dy;
    actor->z.fixed += dy;
}

// Whether the west vent stays shut: while Move carries the pillar off a cover,
// or while the pillar weighs the west cover down.
static Bool scKandoreanTempleIsWestVentBlocked(void)
{
    if (slGameFlagGet(FLAG_PILLAR_LIFTED_OFF_VENT)
        || slGameFlagGet(FLAG_PILLAR_ON_WEST_VENT))
        return TRUE;
    return FALSE;
}

// Whether the east vent stays shut: while Move carries the pillar off a cover,
// or while the pillar weighs the east cover down.
static Bool scKandoreanTempleIsEastVentBlocked(void)
{
    if (slGameFlagGet(FLAG_PILLAR_LIFTED_OFF_VENT)
        || slGameFlagGet(FLAG_PILLAR_ON_EAST_VENT))
        return TRUE;
    return FALSE;
}

// A vent starts blowing: its column and cover ready to rise, carrying the
// leader if it stands there. `lowerColumn` lays a piece of the column flat
// under the cover; the two lower pieces are laid out only when the pillar
// weighs the other vent down (`pillarOnOther`).
#define DEFINE_KANDOREAN_TEMPLE_START_VENT(name,                               \
                                           coverId,                            \
                                           coverX,                             \
                                           coverZ,                             \
                                           top,                                \
                                           upper,                              \
                                           middle,                             \
                                           lower,                              \
                                           foot,                               \
                                           onLift,                             \
                                           lowerColumn,                        \
                                           pillarOnOther,                      \
                                           blowingVar,                         \
                                           blowingFlag)                        \
    static void name(void)                                                     \
    {                                                                          \
        fdActorSetAnimationById(top, 2);                                       \
        fdActorSetAnimationById(upper, 3);                                     \
        fdActorSetAnimationById(middle, 3);                                    \
        fdActorSetAnimationById(lower, 3);                                     \
        fdActorSetAnimationById(foot, 3);                                      \
        fdActorSetAnimationById(coverId, 0);                                   \
        fdActorSetSpritePriority(coverId, 2);                                  \
        fdActorGetById(coverId)->priorityFlags &= ~ACTOR_PRIORITY_UNDERFOOT;   \
        scFieldActorSetPosAndResetMotion(fdActorGetById(coverId),              \
                                         toFIXED(coverX),                      \
                                         toFIXED(8),                           \
                                         toFIXED(coverZ));                     \
        if (slGameFlagGet(onLift))                                             \
        {                                                                      \
            fdActorSetAnimationById(coverId, 4);                               \
            scFieldActorSetPosAndResetMotion(                                  \
                fdActorGetById(MainRoutineStateWork.leaderActorId),            \
                toFIXED(coverX),                                               \
                toFIXED(12),                                                   \
                toFIXED(coverZ));                                              \
            fdActorSetSpriteFlags(                                             \
                fdActorGetById(MainRoutineStateWork.leaderActorId), 0);        \
        }                                                                      \
        fdActorGetById(top)->scaleY = toFIXED(1);                              \
        scFieldActorSetPosAndResetMotion(                                      \
            fdActorGetById(top), toFIXED(coverX), 0, toFIXED(coverZ));         \
        lowerColumn(upper);                                                    \
        lowerColumn(middle);                                                   \
        if (slGameFlagGet(pillarOnOther))                                      \
        {                                                                      \
            lowerColumn(lower);                                                \
            lowerColumn(foot);                                                 \
        }                                                                      \
        blowingVar = 1;                                                        \
        fdScriptSetFlag(blowingFlag);                                          \
    }

DEFINE_KANDOREAN_TEMPLE_START_VENT(KandoreanTempleStartWestVent,
                                   ACTOR_WEST_VENT_COVER,
                                   WEST_COVER_X,
                                   WEST_COVER_Z,
                                   ACTOR_WEST_COLUMN_TOP,
                                   ACTOR_WEST_COLUMN_UPPER_PIECE,
                                   ACTOR_WEST_COLUMN_MIDDLE_PIECE,
                                   ACTOR_WEST_COLUMN_LOWER_PIECE,
                                   ACTOR_WEST_COLUMN_FOOT,
                                   FLAG_ON_WEST_LIFT,
                                   scKandoreanTempleLowerWestColumn,
                                   FLAG_PILLAR_ON_EAST_VENT,
                                   KandoreanTempleWestVentBlowing,
                                   FLAG_WEST_VENT_BLOWING)

DEFINE_KANDOREAN_TEMPLE_START_VENT(KandoreanTempleStartEastVent,
                                   ACTOR_EAST_VENT_COVER,
                                   EAST_COVER_X,
                                   EAST_COVER_Z,
                                   ACTOR_EAST_COLUMN_TOP,
                                   ACTOR_EAST_COLUMN_UPPER_PIECE,
                                   ACTOR_EAST_COLUMN_MIDDLE_PIECE,
                                   ACTOR_EAST_COLUMN_LOWER_PIECE,
                                   ACTOR_EAST_COLUMN_FOOT,
                                   FLAG_ON_EAST_LIFT,
                                   scKandoreanTempleLowerEastColumn,
                                   FLAG_PILLAR_ON_WEST_VENT,
                                   KandoreanTempleEastVentBlowing,
                                   FLAG_EAST_VENT_BLOWING)

// A vent's cycle, in ticks of its timer. Shut, it counts only while nothing
// holds it shut; at VENT_BLOW it blows, walls off its cover's metatile and
// lifts the cover on its column until VENT_RISE_END, higher when the pillar
// holds the other vent down. The cover floats on the column until
// VENT_FLOAT_END and on until its float comes round, then sinks from VENT_SINK;
// once the column is flat the timer jumps to VENT_SHUT, which lowers everything
// and frees the metatile, and the vent rests a random while before its timer
// starts again. A leader riding the risen cover at VENT_CARRY_LEADER is carried
// up to the room above.
typedef enum VENT_TICK
{
    VENT_BLOW         = 300,
    VENT_RISE_END     = 316,
    VENT_CARRY_LEADER = 400,
    VENT_FLOAT_END    = 600,
    VENT_SINK         = 1000,
    VENT_SHUT         = 3000
} VENT_TICK;

// A vent's event, its timer through its cycle. Its cover stands on metatile
// (`metatileX`, `metatileZ`), walled off while it blows, with the same metatile
// of the map's second layer 50 columns east; `carryMetatile`, in the map's top
// row, is the metatile copied there to carry a riding leader up to the lift
// above. `pillarOnOther` is the flag of the pillar weighing the other vent
// down, which sends this one higher.
#define DEFINE_KANDOREAN_TEMPLE_RUN_VENT(name,                                 \
                                         timerVar,                             \
                                         phaseVar,                             \
                                         blowingVar,                           \
                                         blowingFlag,                          \
                                         isBlocked,                            \
                                         start,                                \
                                         metatileX,                            \
                                         metatileZ,                            \
                                         carryMetatile,                        \
                                         coverId,                              \
                                         coverX,                               \
                                         coverZ,                               \
                                         top,                                  \
                                         upper,                                \
                                         middle,                               \
                                         lower,                                \
                                         foot,                                 \
                                         onLift,                               \
                                         pillarOnOther)                        \
    static void name(void)                                                     \
    {                                                                          \
        Sint32 *timer = &timerVar;                                             \
        ACTOR  *cover;                                                         \
        ACTOR  *leader;                                                        \
        Uint16 *phase;                                                         \
        Sint32  limit;                                                         \
        Sint32  raised;                                                        \
        Sint32  last;                                                          \
        Sint32  t;                                                             \
        t = *timer;                                                            \
        if (t < VENT_BLOW)                                                     \
        {                                                                      \
            if (isBlocked() != 0)                                              \
                return;                                                        \
        }                                                                      \
        else if (t == VENT_BLOW)                                               \
        {                                                                      \
            fdMapGridCopyMetatileAttributes(                                   \
                15, 15, 1, 1, metatileX, metatileZ);                           \
            fdMapGridCopyMetatileAttributes(                                   \
                65, 15, 1, 1, (metatileX) + 50, metatileZ);                    \
            start();                                                           \
        }                                                                      \
        else                                                                   \
        {                                                                      \
            last = VENT_SHUT - 1;                                              \
            if (t <= last)                                                     \
            {                                                                  \
                cover  = fdActorGetById(coverId);                              \
                raised = slGameFlagGet(pillarOnOther);                         \
                t      = *timer;                                               \
                if (raised)                                                    \
                {                                                              \
                    if (t <= VENT_RISE_END)                                    \
                    {                                                          \
                        cover->y.fixed += toFIXED(9) / 2;                      \
                        limit           = toFIXED(1) / 16;                     \
                        scKandoreanTempleGrowColumn(top, toFIXED(2), limit);   \
                        scKandoreanTempleGrowColumn(                           \
                            upper, toFIXED(3) / 2, limit);                     \
                        scKandoreanTempleGrowColumn(                           \
                            middle, toFIXED(1), limit);                        \
                        scKandoreanTempleGrowColumn(                           \
                            lower, toFIXED(1) / 2, limit);                     \
                        scKandoreanTempleGrowColumn(foot, 0, limit);           \
                    }                                                          \
                    else if (t < VENT_FLOAT_END)                               \
                    {                                                          \
                        if (slGameFlagGet(onLift)                              \
                            && *timer == VENT_CARRY_LEADER)                    \
                        {                                                      \
                            fdMapGridCopyMetatileAttributes(                   \
                                carryMetatile, 0, 1, 1, metatileX, metatileZ); \
                            slCloseEvent(name);                                \
                        }                                                      \
                        phase           = &phaseVar;                           \
                        cover->y.fixed += slSin(*phase) >> 1;                  \
                        *phase         += TRIG_TURN / 16;                      \
                    }                                                          \
                    else if (t < VENT_SINK)                                    \
                    {                                                          \
                        phase = &phaseVar;                                     \
                        if (*phase == 0)                                       \
                        {                                                      \
                            blowingVar = 0;                                    \
                            *timer     = VENT_SINK - 1;                        \
                            slGameFlagClear(blowingFlag);                      \
                        }                                                      \
                        cover->y.fixed += slSin(*phase) >> 1;                  \
                        *phase         += TRIG_TURN / 16;                      \
                    }                                                          \
                    else                                                       \
                    {                                                          \
                        cover->y.fixed += -toFIXED(27) / 4;                    \
                        limit           = toFIXED(3) / 32;                     \
                        scKandoreanTempleShrinkColumn(top, toFIXED(3), limit); \
                        scKandoreanTempleShrinkColumn(                         \
                            upper, toFIXED(9) / 4, limit);                     \
                        scKandoreanTempleShrinkColumn(                         \
                            middle, toFIXED(3) / 2, limit);                    \
                        scKandoreanTempleShrinkColumn(                         \
                            lower, toFIXED(3) / 4, limit);                     \
                        scKandoreanTempleShrinkColumn(foot, 0, limit);         \
                        if (fdActorGetById(foot)->scaleY <= limit)             \
                            *timer = last;                                     \
                    }                                                          \
                }                                                              \
                else                                                           \
                {                                                              \
                    if (t <= VENT_RISE_END)                                    \
                    {                                                          \
                        cover->y.fixed += toFIXED(2.475);                      \
                        limit           = toFIXED(1) / 16;                     \
                        scKandoreanTempleGrowColumn(top, toFIXED(1), limit);   \
                        scKandoreanTempleGrowColumn(                           \
                            upper, toFIXED(1) / 2, limit);                     \
                        scKandoreanTempleGrowColumn(middle, 0, limit);         \
                    }                                                          \
                    else if (t < VENT_FLOAT_END)                               \
                    {                                                          \
                        phase           = &phaseVar;                           \
                        cover->y.fixed += slSin(*phase) >> 1;                  \
                        *phase         += TRIG_TURN / 16;                      \
                    }                                                          \
                    else if (t < VENT_SINK)                                    \
                    {                                                          \
                        phase = &phaseVar;                                     \
                        if (*phase == 0)                                       \
                        {                                                      \
                            blowingVar = 0;                                    \
                            *timer     = VENT_SINK - 1;                        \
                            slGameFlagClear(blowingFlag);                      \
                        }                                                      \
                        cover->y.fixed += slSin(*phase) >> 1;                  \
                        *phase         += TRIG_TURN / 16;                      \
                    }                                                          \
                    else                                                       \
                    {                                                          \
                        cover->y.fixed += -toFIXED(3.7125);                    \
                        limit           = toFIXED(3) / 32;                     \
                        scKandoreanTempleShrinkColumn(                         \
                            top, toFIXED(3) / 2, limit);                       \
                        scKandoreanTempleShrinkColumn(                         \
                            upper, toFIXED(3) / 4, limit);                     \
                        scKandoreanTempleShrinkColumn(middle, 0, limit);       \
                        if (fdActorGetById(middle)->scaleY <= limit)           \
                            *timer = last;                                     \
                    }                                                          \
                }                                                              \
                if (slGameFlagGet(onLift))                                     \
                {                                                              \
                    leader =                                                   \
                        fdActorGetById(MainRoutineStateWork.leaderActorId);    \
                    leader->y.fixed   = cover->y.fixed + toFIXED(4);           \
                    leader->targetY   = ACTOR_NO_TARGET;                       \
                    leader->velocityY = 0;                                     \
                }                                                              \
            }                                                                  \
            else if (t == VENT_SHUT)                                           \
            {                                                                  \
                fdMapGridCopyMetatileAttributes(                               \
                    8, 0, 1, 1, metatileX, metatileZ);                         \
                fdMapGridCopyMetatileAttributes(                               \
                    58, 0, 1, 1, (metatileX) + 50, metatileZ);                 \
                fdActorSetPos(top, 0, 0);                                      \
                fdActorSetPos(upper, 0, 0);                                    \
                fdActorSetPos(middle, 0, 0);                                   \
                fdActorSetPos(lower, 0, 0);                                    \
                fdActorSetPos(foot, 0, 0);                                     \
                fdActorSetAnimationById(coverId, 1);                           \
                scFieldActorSetPosAndResetMotion(fdActorGetById(coverId),      \
                                                 toFIXED(coverX),              \
                                                 0,                            \
                                                 toFIXED(coverZ));             \
                fdActorGetById(coverId)->priorityFlags |=                      \
                    ACTOR_PRIORITY_UNDERFOOT;                                  \
                fdActorSetSpritePriority(coverId, 3);                          \
                if (slGameFlagGet(onLift))                                     \
                {                                                              \
                    leader =                                                   \
                        fdActorGetById(MainRoutineStateWork.leaderActorId);    \
                    fdActorSetPosAndResetMotion(                               \
                        leader, leader->x.fixed, 0, leader->z.fixed);          \
                    fdActorSetSpriteFlags(                                     \
                        fdActorGetById(MainRoutineStateWork.leaderActorId),    \
                        SPRITE_FLAG_SHADOW);                                   \
                }                                                              \
            }                                                                  \
            else                                                               \
            {                                                                  \
                if (isBlocked() != 0)                                          \
                    return;                                                    \
                *timer += slRandomBelow(128);                                  \
                if ((Uint32)*timer > (slRandomBelow(10000)) + 10000)           \
                    *timer = 0;                                                \
            }                                                                  \
        }                                                                      \
        timerVar++;                                                            \
    }

// The west vent's event.
DEFINE_KANDOREAN_TEMPLE_RUN_VENT(KandoreanTempleRunWestVent,
                                 KandoreanTempleWestTimer,
                                 KandoreanTempleWestFloatPhase,
                                 KandoreanTempleWestVentBlowing,
                                 FLAG_WEST_VENT_BLOWING,
                                 scKandoreanTempleIsWestVentBlocked,
                                 KandoreanTempleStartWestVent,
                                 WEST_COVER_METATILE_X,
                                 WEST_COVER_METATILE_Z,
                                 WEST_COVER_CARRY_METATILE,
                                 ACTOR_WEST_VENT_COVER,
                                 WEST_COVER_X,
                                 WEST_COVER_Z,
                                 ACTOR_WEST_COLUMN_TOP,
                                 ACTOR_WEST_COLUMN_UPPER_PIECE,
                                 ACTOR_WEST_COLUMN_MIDDLE_PIECE,
                                 ACTOR_WEST_COLUMN_LOWER_PIECE,
                                 ACTOR_WEST_COLUMN_FOOT,
                                 FLAG_ON_WEST_LIFT,
                                 FLAG_PILLAR_ON_EAST_VENT)

// The east vent's event.
DEFINE_KANDOREAN_TEMPLE_RUN_VENT(KandoreanTempleRunEastVent,
                                 KandoreanTempleEastTimer,
                                 KandoreanTempleEastFloatPhase,
                                 KandoreanTempleEastVentBlowing,
                                 FLAG_EAST_VENT_BLOWING,
                                 scKandoreanTempleIsEastVentBlocked,
                                 KandoreanTempleStartEastVent,
                                 EAST_COVER_METATILE_X,
                                 EAST_COVER_METATILE_Z,
                                 EAST_COVER_CARRY_METATILE,
                                 ACTOR_EAST_VENT_COVER,
                                 EAST_COVER_X,
                                 EAST_COVER_Z,
                                 ACTOR_EAST_COLUMN_TOP,
                                 ACTOR_EAST_COLUMN_UPPER_PIECE,
                                 ACTOR_EAST_COLUMN_MIDDLE_PIECE,
                                 ACTOR_EAST_COLUMN_LOWER_PIECE,
                                 ACTOR_EAST_COLUMN_FOOT,
                                 FLAG_ON_EAST_LIFT,
                                 FLAG_PILLAR_ON_WEST_VENT)

// A lift's cycle, in ticks of its timer: at LIFT_RISE it starts up its column
// from LIFT_SUNK_HEIGHT below the floor until it stands level with it, frees
// its metatile, and its timer jumps to LIFT_RISEN. It floats on the column,
// walls its metatile off again at LIFT_WALL_OFF, and once its float comes round
// after LIFT_FLOAT_END it takes a leader standing on it down to the vent room,
// or with no one on it sinks from LIFT_SINK.
typedef enum LIFT_TICK
{
    LIFT_RISE      = 300,
    LIFT_RISEN     = 2000,
    LIFT_WALL_OFF  = 2280,
    LIFT_FLOAT_END = 2300,
    LIFT_SINK      = 2800
} LIFT_TICK;

// How far below the lift room's floor a lift starts and ends, in pixels.
#define LIFT_SUNK_HEIGHT (-20)

// A lift of the lift room, the top of a vent's column, its timer through its
// cycle. It rises at (`x`, `z`), its column 4 pixels north of it, and frees
// metatile (`metatileX`, `metatileZ`) while it stands level with the floor;
// `carryMetatile`, in the map's top row, is the metatile copied there to take a
// riding leader down.
#define DEFINE_KANDOREAN_TEMPLE_RUN_LIFT(name,                                 \
                                         liftId,                               \
                                         columnId,                             \
                                         timerVar,                             \
                                         phaseVar,                             \
                                         x,                                    \
                                         z,                                    \
                                         metatileX,                            \
                                         metatileZ,                            \
                                         carryMetatile,                        \
                                         onLift)                               \
    static void name(void)                                                     \
    {                                                                          \
        ACTOR  *lift  = fdActorGetById(liftId);                                \
        ACTOR  *base  = fdActorGetById(columnId);                              \
        Sint32 *timer = &timerVar;                                             \
        if (*timer == LIFT_RISE)                                               \
        {                                                                      \
            fdQueueMusic(SE_WAVE);                                             \
            scFieldActorSetPosAndResetMotion(fdActorGetById(liftId),           \
                                             toFIXED(x),                       \
                                             toFIXED(LIFT_SUNK_HEIGHT),        \
                                             toFIXED(z));                      \
            fdActorSetPosAndResetMotion(fdActorGetById(columnId),              \
                                        toFIXED(x),                            \
                                        toFIXED(LIFT_SUNK_HEIGHT),             \
                                        toFIXED((z) - 4));                     \
            fdActorSetSpritePriority(liftId, 3);                               \
            fdActorSetSpritePriority(columnId, 3);                             \
            base->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;                   \
            base->scaleY         = toFIXED(1) / 64;                            \
            fdActorSetAnimationById(liftId, 0);                                \
            fdActorSetAnimationById(columnId, 2);                              \
        }                                                                      \
        else if (*timer > LIFT_RISE && *timer < LIFT_RISEN)                    \
        {                                                                      \
            lift->y.fixed += toFIXED(4);                                       \
            scKandoreanTempleGrowColumn(columnId, toFIXED(0.3), toFIXED(0.3)); \
            if (lift->y.fixed > -toFIXED(5))                                   \
                fdActorSetSpritePriority(liftId, 2);                           \
            if (lift->y.fixed >= 0)                                            \
            {                                                                  \
                fdMapGridCopyMetatileAttributes(                               \
                    0, 0, 1, 1, metatileX, metatileZ);                         \
                *timer = LIFT_RISEN;                                           \
            }                                                                  \
        }                                                                      \
        else if (*timer < LIFT_SINK)                                           \
        {                                                                      \
            Uint16 *phase  = &phaseVar;                                        \
            lift->y.fixed += slSin(*phase) >> 1;                               \
            *phase        += TRIG_TURN / 16;                                   \
            if (*timer == LIFT_WALL_OFF)                                       \
                fdMapGridCopyMetatileAttributes(                               \
                    metatileX, (metatileZ) - 2, 1, 1, metatileX, metatileZ);   \
            if (*timer > LIFT_FLOAT_END && *phase == 0)                        \
            {                                                                  \
                if (slGameFlagGet(onLift))                                     \
                {                                                              \
                    fdMapGridCopyMetatileAttributes(                           \
                        carryMetatile, 0, 1, 1, metatileX, metatileZ);         \
                    slCloseEvent(name);                                        \
                }                                                              \
                else                                                           \
                {                                                              \
                    *timer = LIFT_SINK;                                        \
                }                                                              \
            }                                                                  \
        }                                                                      \
        else                                                                   \
        {                                                                      \
            lift->y.fixed += toFIXED(-4);                                      \
            scKandoreanTempleShrinkColumn(                                     \
                columnId, toFIXED(0.3), toFIXED(0.3));                         \
            if (lift->y.fixed < -toFIXED(5))                                   \
                fdActorSetSpritePriority(liftId, 3);                           \
            if (lift->y.fixed <= toFIXED(LIFT_SUNK_HEIGHT))                    \
            {                                                                  \
                fdQueueMusic(SE_AMBIENT_STREAM);                               \
                fdActorSetPos(liftId, 0, 0);                                   \
                fdActorSetPos(columnId, 0, 0);                                 \
                timerVar = 0;                                                  \
            }                                                                  \
        }                                                                      \
        timerVar++;                                                            \
    }

// The lift room's west lift, the top of the west vent's column.
DEFINE_KANDOREAN_TEMPLE_RUN_LIFT(KandoreanTempleRunWestLift,
                                 ACTOR_WEST_LIFT,
                                 ACTOR_WEST_LIFT_COLUMN,
                                 KandoreanTempleWestTimer,
                                 KandoreanTempleWestFloatPhase,
                                 WEST_LIFT_X,
                                 WEST_LIFT_Z,
                                 WEST_LIFT_METATILE_X,
                                 WEST_LIFT_METATILE_Z,
                                 WEST_LIFT_CARRY_METATILE,
                                 FLAG_ON_WEST_LIFT)

// The lift room's east lift, the top of the east vent's column.
DEFINE_KANDOREAN_TEMPLE_RUN_LIFT(KandoreanTempleRunEastLift,
                                 ACTOR_EAST_LIFT,
                                 ACTOR_EAST_LIFT_COLUMN,
                                 KandoreanTempleEastTimer,
                                 KandoreanTempleEastFloatPhase,
                                 EAST_LIFT_X,
                                 EAST_LIFT_Z,
                                 EAST_LIFT_METATILE_X,
                                 EAST_LIFT_METATILE_Z,
                                 EAST_LIFT_CARRY_METATILE,
                                 FLAG_ON_EAST_LIFT)

// The vent room's event: notes whether the leader stands on a cover (where it
// cannot save), lets a blowing vent's steam push it south, and starts or stops
// the vents' sound.
static void scKandoreanTempleWatchVents(void)
{
    ACTOR *leader;
    Sint32 metatileX, metatileZ, onMetatile;

    leader     = fdActorGetById(MainRoutineStateWork.leaderActorId);
    metatileX  = FIELD_METATILE(leader->x.fixed);
    metatileZ  = FIELD_METATILE(leader->z.fixed);
    onMetatile = 0;
    if (metatileX == WEST_COVER_METATILE_X
        && metatileZ == WEST_COVER_METATILE_Z)
    {
        fdScriptSetFlag(FLAG_ON_WEST_LIFT);
        onMetatile = 1;
    }
    else
    {
        fdScriptClearFlag(FLAG_ON_WEST_LIFT);
    }
    if (metatileX == EAST_COVER_METATILE_X
        && metatileZ == EAST_COVER_METATILE_Z)
    {
        fdScriptSetFlag(FLAG_ON_EAST_LIFT);
        onMetatile = 1;
    }
    else
    {
        fdScriptClearFlag(FLAG_ON_EAST_LIFT);
    }
    if (onMetatile)
        fdScriptSetFlag(FLAG_NO_PLACE_TO_SAVE);
    else
        fdScriptClearFlag(FLAG_NO_PLACE_TO_SAVE);
    if (KandoreanTempleWestVentBlowing != 0 && leader->y.fixed == 0
        && leader->x.fixed > toFIXED(284) && leader->x.fixed < toFIXED(308)
        && leader->z.fixed < toFIXED(200)
        && !fdScriptGetFlag(FLAG_PILLAR_MOVING))
        scKandoreanTemplePushSouth(leader, toFIXED(2.4));
    if (KandoreanTempleEastVentBlowing != 0 && leader->y.fixed == 0
        && leader->x.fixed > toFIXED(330) && leader->x.fixed <= toFIXED(358) - 1
        && leader->z.fixed < toFIXED(216)
        && !fdScriptGetFlag(FLAG_PILLAR_MOVING))
        scKandoreanTemplePushSouth(leader, toFIXED(3.6));
    if (fdScriptGetFlag(FLAG_VENT_SOUND_PLAYING))
    {
        if (!fdScriptGetFlag(FLAG_WEST_VENT_BLOWING)
            && !fdScriptGetFlag(FLAG_EAST_VENT_BLOWING))
        {
            fdQueueMusic(-1);
            fdScriptClearFlag(FLAG_VENT_SOUND_PLAYING);
        }
    }
    else if (fdScriptGetFlag(FLAG_WEST_VENT_BLOWING)
             || fdScriptGetFlag(FLAG_EAST_VENT_BLOWING))
    {
        fdQueueMusic(SE_WAVE);
        fdScriptSetFlag(FLAG_VENT_SOUND_PLAYING);
    }
}

// The lift room's event: a leader stepping onto a lift rides it, and cannot
// save while it does. It looks only while the leader is on the floor around the
// lifts, 400 to 640 pixels across and 180 to 280 down.
static void scKandoreanTempleWatchLifts(void)
{
    ACTOR *leader    = fdActorGetById(MainRoutineStateWork.leaderActorId);
    FIXED  x         = leader->x.fixed;
    Sint32 metatileX = FIELD_METATILE(x);
    FIXED  z         = leader->z.fixed;
    Sint32 metatileZ = FIELD_METATILE(z);
    Sint32 riding    = 0;

    if (leader->y.fixed > toFIXED(16))
        return;
    if ((Uint32)(x - toFIXED(400)) > toFIXED(240))
        return;
    if ((Uint32)(z - toFIXED(180)) > toFIXED(100))
        return;
    if (metatileX == WEST_LIFT_METATILE_X && metatileZ == WEST_LIFT_METATILE_Z)
    {
        ACTOR *lift = fdActorGetById(ACTOR_WEST_LIFT);
        fdActorSetSpriteFlags(
            fdActorGetById(MainRoutineStateWork.leaderActorId), 0);
        fdActorSetAnimationById(ACTOR_WEST_LIFT, 4);
        leader->motionFlags = 0;
        leader->y.fixed     = lift->y.fixed;
        slGameFlagSet(FLAG_ON_WEST_LIFT);
        riding = 1;
    }
    if (metatileX == EAST_LIFT_METATILE_X && metatileZ == EAST_LIFT_METATILE_Z)
    {
        ACTOR *lift = fdActorGetById(ACTOR_EAST_LIFT);
        fdActorSetSpriteFlags(
            fdActorGetById(MainRoutineStateWork.leaderActorId), 0);
        fdActorSetAnimationById(ACTOR_EAST_LIFT, 4);
        leader->motionFlags = 0;
        leader->y.fixed     = lift->y.fixed;
        slGameFlagSet(FLAG_ON_EAST_LIFT);
        riding = 1;
    }
    if (riding)
    {
        slGameFlagSet(FLAG_NO_PLACE_TO_SAVE);
        return;
    }
    fdActorSetAnimationById(ACTOR_WEST_LIFT, 0);
    fdActorSetAnimationById(ACTOR_EAST_LIFT, 0);
    fdActorSetSpriteFlags(fdActorGetById(MainRoutineStateWork.leaderActorId),
                          SPRITE_FLAG_SHADOW);
    leader->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    slGameFlagClear(FLAG_ON_WEST_LIFT);
    slGameFlagClear(FLAG_ON_EAST_LIFT);
    slGameFlagClear(FLAG_NO_PLACE_TO_SAVE);
}

// Poi's room's event: draws the three tested students at the leader's sprite
// priority, in front of or behind the room's scenery as the leader is.
static void scKandoreanTempleMatchStudentsToLeader(void)
{
    ACTOR *leader   = fdActorGetById(MainRoutineStateWork.leaderActorId);
    Sint32 priority = leader->sprite->image.priority;

    fdActorSetSpritePriority(ACTOR_FIRST_TESTED_STUDENT, priority);
    fdActorSetSpritePriority(ACTOR_SECOND_TESTED_STUDENT, priority);
    fdActorSetSpritePriority(ACTOR_THIRD_TESTED_STUDENT, priority);
}

// The vent room's event: a leader standing over a metatile the map marks low
// drops to the ground.
static void scKandoreanTempleDropOffLowMetatiles(void)
{
    ACTOR        *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    MAP_STATE    *map    = RamHeapSlots->mapGrid;
    MAP_METATILE *metatile =
        &map->layers[1].metatiles[fdActorGetMetatileIndex(leader)];

    if (metatile->collisionCode != 0)
    {
        leader->y.fixed      = 0;
        leader->groundHeight = 0;
    }
}

// Reads the sign by the hot floor.
static void scKandoreanTempleReadPoisSign(void)
{
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    // "Extinguish your desire, and the fire will cool. Empty your mind, and..."
    mnFieldMessageShow((Sint32)MsgKandoreanTempleExtinguishYourDesire, 1);
    fdScriptEnd();
}

// Felix checks the temple's door in the middle of the courtyard, metatiles (17,
// 25) and (18, 25), before it is open: "The door is tightly locked."
static void scKandoreanTempleTryTheLockedDoor(void)
{
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    // "The door is tightly locked."
    mnFieldMessageShow((Sint32)MsgKandoreanTempleDoorLocked, 1);
    fdScriptEnd();
}

// The student by the gate asks whether the party has come to see Master Poi.
static void scKandoreanTempleAskAboutPoi(void)
{
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdActorStop(ACTOR_STUDENT_ASKING_ABOUT_POI);
    slSynch(1);
    fdActorFaceActorById(
        ACTOR_STUDENT_ASKING_ABOUT_POI, MainRoutineStateWork.leaderActorId, 0);
    fdScriptSetMessageId((Sint32)MsgKandoreanTempleComeToSeePoi);
    // "Have you come to see Master Poi?"
    fdScriptAskYesNoAndShowResponse(ACTOR_STUDENT_ASKING_ABOUT_POI, 0);
    fdActorGetById(ACTOR_STUDENT_ASKING_ABOUT_POI)->facing =
        FACING_SOUTH_SOUTHEAST;
    slSynch(1);
    fdActorSetMovementTypeById(ACTOR_STUDENT_ASKING_ABOUT_POI,
                               KandoreanTempleLookAroundScript);
    slSynch(1);
    fdScriptEnd();
    slGameFlagSet(FLAG_ASKED_ABOUT_POI);
}

// The student on guard tells the party that none may enter during the
// meditation.
static void scKandoreanTempleTellOfTheMeditation(void)
{
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdActorFaceActorById(
        ACTOR_STUDENT_ON_GUARD_DUTY, MainRoutineStateWork.leaderActorId, 0);
    fdScriptSetMessageId((Sint32)MsgKandoreanTempleMeditationBegun);
    // "Once the period of meditation has begun, none may enter the temple..."
    fdScriptShowMessageAndWait(ACTOR_STUDENT_ON_GUARD_DUTY, 0);
    fdActorGetById(ACTOR_STUDENT_ON_GUARD_DUTY)->facing =
        FACING_SOUTH_SOUTHWEST;
    slSynch(1);
    fdScriptEnd();
    slGameFlagSet(FLAG_TOLD_OF_THE_MEDITATION);
}

// The first tested student asks whether the party passed the test.
static void scKandoreanTempleAskWhoPassedTheTest(void)
{
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdScriptSetMessageId((Sint32)MsgKandoreanTemplePassedTheTest);
    // "You were the ones who passed the test?"
    fdScriptAskYesNoAndShowResponse(ACTOR_FIRST_TESTED_STUDENT, 0);
    fdScriptEnd();
}

// Mind Read on the student by the gate startles him into asking about Poi.
static void scKandoreanTempleReadTheGateStudent(void)
{
    fdActorShowEmoteById(
        ACTOR_STUDENT_ASKING_ABOUT_POI, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 0);
    scKandoreanTempleAskAboutPoi();
}

// Mind Read on the student on guard startles him into telling of the
// meditation.
static void scKandoreanTempleReadTheGuard(void)
{
    fdActorShowEmoteById(
        ACTOR_STUDENT_ON_GUARD_DUTY, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 0);
    scKandoreanTempleTellOfTheMeditation();
}

// Felix pushes towards the opening in the floor of Poi's hall, metatile (10,
// 5), from beside or below it: he climbs down the ladder into the Chestbeaters'
// room.
static void scKandoreanTempleClimbDownTheLadder(void)
{
    ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    Sint32 x      = FIELD_METATILE(leader->x.fixed);
    Sint32 z      = FIELD_METATILE(leader->z.fixed);

    if (z == 5)
    {
        if (x == 9 && (PerWork.data & KEY_RIGHT) == 0)
            return;
        if (x == 11 && (PerWork.data & KEY_LEFT) == 0)
            return;
    }
    else if (x == 10 && z == 6 && (PerWork.data & KEY_UP) == 0)
    {
        return;
    }
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    leader->motionFlags = 0;
    fdActorSetSpeed(MainRoutineStateWork.leaderActorId, 1);
    fdActorWalkToAndWaitById(MainRoutineStateWork.leaderActorId, 168, 80);
    fdActorFaceDirectionAndRefreshById(MainRoutineStateWork.leaderActorId,
                                       FACING_NORTH);
    fdActorSetSpriteFlags(fdActorGetById(MainRoutineStateWork.leaderActorId),
                          0);
    fdActorSetAnimationById(MainRoutineStateWork.leaderActorId,
                            ANIM_LEADER_CLIMB_DOWN_FROM_TOP);
    scFieldActorSetMoveTarget(leader, 168, -12, 80);
    fdActorWaitForMove(leader);
    fdActorSetAnimationById(MainRoutineStateWork.leaderActorId,
                            ANIM_LEADER_CLIMB);
    slSoundPlay(SE_MAP_EXIT);
    fdScriptFinishScreenTransition();
    fdScriptWaitTransitionTicks();
    slImportScriptSetExitRequest(
        KANDOREAN_TEMPLE_POI_KANDOREAN_TEMPLE_CHESTBEATERS);
}

// Opens the door to the cave below Poi's statue.
static void scKandoreanTempleOpenTheCaveDoor(void)
{
    fdMapGridCopyMetatileTilesIndicesRect(39, 39, 24, 38, 2, 2);
    slSynch(10);
    fdMapGridCopyMetatileTilesIndicesRect(39, 41, 24, 38, 2, 2);
    slSynch(20);
    slGameFlagSet(FLAG_CAVE_DOOR_OPEN);
}

// Felix walks north into the door below Poi's statue, metatiles (24, 40) and
// (25, 40): it opens with a thump if it is shut, and he goes through into the
// caverns of the trials.
static void scKandoreanTempleEnterTheCave(void)
{
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdActorSetSpeed(MainRoutineStateWork.leaderActorId, 1);
    fdActorWalkToAndWait(MainRoutineStateWork.leaderActorId, 400, 648);
    fdActorFaceDirectionAndRefreshById(MainRoutineStateWork.leaderActorId,
                                       FACING_NORTH);
    if (slGameFlagGet(FLAG_CAVE_DOOR_OPEN) == 0)
    {
        slSoundPlay(SE_THUMP);
        scKandoreanTempleOpenTheCaveDoor();
    }
    fdActorSetAnimationById(MainRoutineStateWork.leaderActorId, ANIM_WALK);
    fdActorSetSpeed(MainRoutineStateWork.leaderActorId, 0.5);
    fdActorSetSpritePriority(MainRoutineStateWork.leaderActorId, 3);
    fdActorWalkToById(MainRoutineStateWork.leaderActorId, 400, 640);
    slSoundPlay(SE_MAP_EXIT);
    fdScriptFinishScreenTransition();
    fdScriptWaitTransitionTicks();
    slImportScriptSetExitRequest(KANDOREAN_TEMPLE_POI_KANDOREAN_TEMPLE_MIMIC);
}

// Felix walks south into the stone well in the courtyard's east side, metatiles
// (25, 17) to (26, 18): he climbs down into it, to the passageway at its bottom
// that examining the well tells of, and comes out in the east end of the cave
// of shallow water.
static void scKandoreanTempleClimbDownTheWell(void)
{
    ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    Uint32 frame;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdActorWalkToAndWaitById(MainRoutineStateWork.leaderActorId, 416, 288);
    fdActorFaceDirectionById(
        MainRoutineStateWork.leaderActorId, FACING_SOUTH, 10);
    fdActorFaceDirectionById(
        MainRoutineStateWork.leaderActorId, FACING_NORTH, 0);
    leader->motionFlags = 0;
    fdActorSetSpritePriority(MainRoutineStateWork.leaderActorId, 1);
    fdActorSetSpriteFlags(fdActorGetById(MainRoutineStateWork.leaderActorId),
                          0);
    for (frame = 0; frame < 8; frame++)
    {
        leader->z.fixed += toFIXED(1);
        slSynch(1);
    }
    fdActorSetAnimationById(MainRoutineStateWork.leaderActorId,
                            ANIM_LEADER_CLIMB_DOWN_FROM_TOP);
    for (frame = 0; frame < 8; frame++)
    {
        leader->y.fixed -= toFIXED(1);
        slSynch(1);
    }
    fdScriptFinishScreenTransition();
    fdScriptWaitTransitionTicks();
    slImportScriptSetExitRequest(
        KANDOREAN_TEMPLE_GATE_KANDOREAN_TEMPLE_STREAM_EAST);
}

// Move takes hold of the pillar in the lift room, or Felix pushes it.
static void scKandoreanTempleStartMovingBlock(void)
{
    fdActorLiftTargetBlock(KandoreanTempleLiftRoomPillarActors);
}

// The pillar in the lift room comes to rest; pushed east as far as column 43,
// over the shaft at metatiles (43, 10) to (43, 13), it blocks the shaft, and
// Felix can walk across without sinking into it. Once it has left column 39,
// where it first stands at metatile (39, 10), that metatile takes back the
// attributes kept for it at (39, 0).
static void scKandoreanTempleFinishMovingBlock(void)
{
    Sint32 x = FIELD_METATILE(fdActorGetById(ACTOR_LIFT_ROOM_PILLAR)->x.fixed);

    fdActorPlaceMovedBlock();
    if (x == 43)
        slGameFlagSet(FLAG_PILLAR_BLOCKS_SHAFT);
    else
        slGameFlagClear(FLAG_PILLAR_BLOCKS_SHAFT);
    if (x != 39)
        fdMapGridCopyMetatileAttributes(39, 0, 1, 1, 39, 10);
}

// Move takes hold of the pillar in the vent room, or Felix pushes it; lifted
// from anywhere but the floor between the vents, columns 15 to 21, it was on a
// vent's cover, and that vent is free to blow again.
static void scKandoreanTempleStartMovingPillar(void)
{
    if ((Uint32)(FIELD_METATILE(fdActorGetById(ACTOR_VENT_ROOM_PILLAR)->x.fixed)
                 - 15)
        > 6)
        slGameFlagSet(FLAG_PILLAR_LIFTED_OFF_VENT);
    slGameFlagSet(FLAG_PILLAR_MOVING);
    fdActorLiftTargetBlock(KandoreanTemplePillarOrPotActors);
}

// The pillar in the vent room comes to rest. On the west vent's round cover,
// metatile (13, 13), or the east one's, metatile (23, 15), it weighs that vent
// down, and the other vent's column rises higher, up to the lift room.
static void scKandoreanTempleFinishMovingPillar(void)
{
    ACTOR *actor = fdActorGetById(ACTOR_VENT_ROOM_PILLAR);
    Sint32 x     = FIELD_METATILE(actor->x.fixed);
    Sint32 z     = FIELD_METATILE(actor->z.fixed);

    fdActorPlaceMovedBlock();
    if (x == WEST_COVER_METATILE_X && z == WEST_COVER_METATILE_Z)
        slGameFlagSet(FLAG_PILLAR_ON_WEST_VENT);
    else
        slGameFlagClear(FLAG_PILLAR_ON_WEST_VENT);
    if (x == EAST_COVER_METATILE_X && z == EAST_COVER_METATILE_Z)
        slGameFlagSet(FLAG_PILLAR_ON_EAST_VENT);
    else
        slGameFlagClear(FLAG_PILLAR_ON_EAST_VENT);
    slGameFlagClear(FLAG_PILLAR_LIFTED_OFF_VENT);
    slGameFlagClear(FLAG_PILLAR_MOVING);
}

// Move takes hold of the pot boiling over the hot floor in the Chestbeaters'
// room.
static void scKandoreanTempleStartMovingPot(void)
{
    slGameFlagClear(FLAG_POT_PUSHED_WEST);
    slGameFlagClear(FLAG_POT_PUSHED_EAST);
    fdActorLiftTargetBlock(KandoreanTemplePillarOrPotActors);
}

// The pot of boiling water, chucked one metatile west or east by Move, lands
// out of the way, and the floor round where it stood, metatiles (19, 28) to
// (21, 30), stops burning.
static void scKandoreanTempleFinishMovingPot(void)
{
    Sint32 x = FIELD_METATILE(fdActorGetById(ACTOR_BOILING_POT)->x.fixed);

    fdActorPlaceMovedBlock();
    if (x == 19)
    {
        slGameFlagSet(FLAG_POT_PUSHED_WEST);
        slGameFlagSet(FLAG_POT_MOVED);
        fdMapCopyMetatileAttributeRect(0, 0, 3, 3, x, 28);
    }
    else if (x == 21)
    {
        slGameFlagSet(FLAG_POT_PUSHED_EAST);
        slGameFlagSet(FLAG_POT_MOVED);
        fdMapGridCopyMetatileAttributes(0, 4, 3, 3, 19, 28);
    }
}

// Felix walks onto the hot floor under the pot of boiling water, from the west,
// south or east of it: he jumps back with a start, his sprite flushed red.
static void scKandoreanTempleTouchTheHotFloor(void)
{
    ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdActorShowEmoteById(MainRoutineStateWork.leaderActorId,
                         EMOTE_IN_FRONT | EMOTE_EXCLAMATION,
                         20);
    slSoundPlay(SE_WATER);
    fdActorSetSpriteColor(fdActorGetById(MainRoutineStateWork.leaderActorId),
                          SPRITE_COLOR_RED_TINT);
    leader->velocityY = toFIXED(6);
    slSynch(20);
    while (leader->velocityY != 0)
        slSynch(1);
    fdActorSetSpriteColor(fdActorGetById(MainRoutineStateWork.leaderActorId),
                          SPRITE_COLOR_NORMAL);
    fdScriptEnd();
}

// Once Felix has met Poi, the temple's wooden door in the middle of the
// courtyard swings open with a thump as he walks up to it, from the courtyard
// (metatile (17, 26)) or from inside (metatile (17, 24)). Its metatiles, (17,
// 25) and (18, 25), stop answering "The door is tightly locked." and let him
// through.
static void scKandoreanTempleOpenTheTempleDoor(void)
{
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    slSoundPlay(SE_THUMP);
    fdMapGridCopyMetatileTilesIndicesRect(77, 33, 77, 24, 2, 2);
    fdMapGridCopyMetatileAttributes(32, 30, 2, 1, 17, 25);
    slSynch(10);
    slGameFlagSet(FLAG_TEMPLE_DOOR_OPEN);
    fdScriptEnd();
}

// Whirlwind has scattered the weeds: the passage behind them opens and Kraden
// follows the leader in.
static void scKandoreanTempleFindTheHiddenPassage(void)
{
    ACTOR *actor;

    fdMapGridCopyMetatileAttributes(0, 0, 1, 1, 5, 13);
    slGameFlagSet(FLAG_HIDDEN_PASSAGE_FOUND);
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdActorWalkToAndWaitById(ACTOR_FELIX, 89, 237);
    fdActorFaceDirection(ACTOR_FELIX, FACING_SOUTHEAST, 0);
    fdActorLaunchFromLeader(ACTOR_GATE_KRADEN, 16, 16, FACING_NORTHWEST);
    fdActorWaitForMoveById(ACTOR_GATE_KRADEN);
    fdScriptWait(20);
    fdScriptSetMessageId((Sint32)MsgKandoreanTempleWatchfulEye);
    // "Fantastic work, Felix! Keep a watchful eye for any strange-looking..."
    fdScriptShowMessageAndWait(ACTOR_GATE_KRADEN, 0);
    fdScriptWait(30);
    fdActorSetAnimationById(ACTOR_GATE_KRADEN, ANIM_NOD);
    fdActorSetAnimationAndWait(ACTOR_FELIX, ANIM_NOD);
    fdScriptWait(20);
    fdActorSetSpeed(ACTOR_GATE_KRADEN, 1.2);
    fdActorSetAnimationById(ACTOR_GATE_KRADEN, ANIM_WALK);
    actor = fdActorGetById(ACTOR_FELIX);
    if (actor)
        fdActorSetDestinationById(ACTOR_GATE_KRADEN,
                                  actor->x.part[0].integer,
                                  actor->z.part[0].integer);
    fdActorWaitForMoveById(ACTOR_GATE_KRADEN);
    fdActorSetPos(ACTOR_GATE_KRADEN, 0, 0);
    fdScriptEnd();
}

// Examining the Lash Pebble on Poi's table: Poi gives the party Lash, tells how
// to use it and crosses the north rope back to the upper hall.
static void scKandoreanTempleReceiveLash(void)
{
    Uint16 facing = fdActorGetById(MainRoutineStateWork.leaderActorId)->facing;
    ACTOR *actor;
    SPR   *sprite;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdCameraGetActor()->motionFlags = 0;
    fdActorFaceDirectionById(ACTOR_POI, FACING_EAST, 0);
    fdScriptSetMessageId((Sint32)MsgKandoreanTempleSecretOfLash);
    // "This is the power and the secret of our temple!"
    fdScriptShowMessage(SPEAKER_WINDOW_BELOW | ACTOR_POI, 0);
    fdActorFaceActor(MainRoutineStateWork.leaderActorId, ACTOR_POI, 0);
    fdActorSetAnimation(ACTOR_POI, ANIM_NOD);
    // "If you are worthy, you will use it with ease!"
    fdScriptShowMessage(SPEAKER_WINDOW_BELOW | ACTOR_POI, 0);
    fdActorSetAnimation(ACTOR_POI, ANIM_NOD);
    // "When you see a rope, use Lash on it..."
    fdScriptShowMessage(SPEAKER_WINDOW_BELOW | ACTOR_POI, 0);
    fdActorSetAnimation(ACTOR_POI, ANIM_SHAKE_HEAD);
    // "Perhaps you will find this useful on your travels."
    fdScriptShowMessage(SPEAKER_WINDOW_BELOW | ACTOR_POI, 0);
    fdActorSetAnimationAndWait(MainRoutineStateWork.leaderActorId, ANIM_NOD);
    fdActorSetAnimationAndWait(ACTOR_POI, ANIM_NOD);
    // "Take this power with you, and do good."
    fdScriptShowMessage(SPEAKER_WINDOW_BELOW | ACTOR_POI, 0);
    fdActorFaceDirectionById(MainRoutineStateWork.leaderActorId, facing, 10);
    if (KandoreanTempleLashPebble != 0)
        fdItemDisplayShowPicture(KandoreanTempleLashPebble,
                                 ITEM_DISPLAY_SPARKLES | ITEM_DISPLAY_RAISED);
    gmPartyGiveItem(ITEM_LASH_PEBBLE, 0);
    if (KandoreanTempleLashPebble != 0)
        fdActorRelease(KandoreanTempleLashPebble);
    fdActorSetAnimation(ACTOR_POI, ANIM_SHAKE_HEAD);
    // "I hope that someday, my students will be worthy of this honor, too."
    fdScriptShowMessage(SPEAKER_WINDOW_BELOW | ACTOR_POI, 0);
    // Poi hops onto the north rope, slides back across it tilted, hops off its
    // east end and walks back into the upper hall.
    fdCameraSetSpeed(0.4);
    fdCameraMoveTo(424, 0, 400, 1);
    actor  = fdActorGetById(ACTOR_POI);
    sprite = actor->sprite;
    fdActorSetSpeed(ACTOR_POI, 0.8);
    fdActorWalkToAndWait(ACTOR_POI, 424, 376);
    fdActorSetSpritePriority(ACTOR_POI, 1);
    fdActorSetSpeed(ACTOR_POI, 1.6);
    fdActorJump(ACTOR_POI, 4, 0);
    fdActorMoveToAndWait(ACTOR_POI, 444, 376);
    fdActorSetAnimation(ACTOR_POI, 7);
    actor->scaleX       = -toFIXED(1);
    sprite->rotation    = TRIG_TURN * 7 / 8;
    actor->motionFlags  = 0;
    actor->y.fixed     += toFIXED(4);
    fdActorSetSpriteFlags(fdActorGetById(ACTOR_POI), 0);
    fdActorSetSpeed(ACTOR_POI, 0.4);
    scFieldActorSetMoveTarget(actor, 492, 8, 376);
    fdActorWaitForMoveById(ACTOR_POI);
    actor->motionFlags  = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    actor->groundHeight = 0;
    actor->scaleX       = toFIXED(1);
    sprite->rotation    = 0;
    fdActorSetAnimation(ACTOR_POI, ANIM_STAND);
    fdActorSetSpriteFlags(fdActorGetById(ACTOR_POI), SPRITE_FLAG_SHADOW);
    fdActorSetSpeed(ACTOR_POI, 1.6);
    fdActorJump(ACTOR_POI, 4, 0);
    fdActorMoveToAndWait(ACTOR_POI, 504, 376);
    fdActorSetSpeed(ACTOR_POI, 0.8);
    fdActorWalkToAndWait(ACTOR_POI, 496, 394);
    fdActorWalkToAndWait(ACTOR_POI, 432, 394);
    fdActorWatchAndSetScript(ACTOR_POI, MainRoutineStateWork.leaderActorId);
    fdActorSetSpritePriority(ACTOR_POI, 2);
    fdScriptSetFlag(FLAG_LASH_RECEIVED);
    fdScriptEnd();
}

// Felix steps behind a post of the rope across to Fog: he is drawn behind the
// post while he is there.
static void scKandoreanTempleStepBehindThePost(void)
{
    fdActorGetById(MainRoutineStateWork.leaderActorId)->priorityFlags |=
        ACTOR_PRIORITY_IGNORES_RISES;
    fdActorSetSpritePriority(MainRoutineStateWork.leaderActorId, 1);
}

// Felix steps out from behind the rope's post: he is drawn in front of it
// again.
static void scKandoreanTempleStepOutFromThePost(void)
{
    fdActorGetById(MainRoutineStateWork.leaderActorId)->priorityFlags &=
        ~ACTOR_PRIORITY_IGNORES_RISES;
    fdActorGetById(MainRoutineStateWork.leaderActorId)->priorityFlags |=
        ACTOR_PRIORITY_AUTOMATIC;
}

// Felix walks up to the Chestbeaters at the north end of their room, metatiles
// (19, 12) to (21, 12): the three leap down at him with a cry and their battle
// starts.
static void scKandoreanTempleFightChestbeaters(void)
{
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdCameraMoveTo(328, CAMERA_KEEP, 174, 1);
    fdCameraWaitForArrival();
    fdScriptWait(20);
    fdActorSetSpeed(MainRoutineStateWork.leaderActorId, 1.6);
    fdActorWalkToAndWaitById(MainRoutineStateWork.leaderActorId, 328, 174);
    fdActorRunRepeatedMotion(ACTOR_MIDDLE_CHESTBEATER, 2);
    slSoundPlay(SE_ENEMY_CRY);
    fdActorSetAnimationById(ACTOR_MIDDLE_CHESTBEATER, 2);
    fdActorGetById(ACTOR_MIDDLE_CHESTBEATER)->velocityY = toFIXED(4);
    fdScriptWait(10);
    slSoundPlay(SE_ENEMY_CRY);
    fdActorSetAnimationById(ACTOR_WEST_CHESTBEATER, 2);
    fdActorSetAnimationById(ACTOR_EAST_CHESTBEATER, 2);
    fdActorGetById(ACTOR_WEST_CHESTBEATER)->velocityY = toFIXED(6);
    fdActorGetById(ACTOR_EAST_CHESTBEATER)->velocityY = toFIXED(6);
    fdActorSetDestinationById(ACTOR_WEST_CHESTBEATER, 300, 164);
    fdActorMoveToAndWaitById(ACTOR_EAST_CHESTBEATER, 356, 164);
    fdScriptWait(40);
    SET_BATTLE_TYPE(BATTLE_TYPE_NO_ESCAPE);
    fdScriptSetAfterBattleDestination(SCENE_KANDOREAN_TEMPLE_CHESTBEATERS,
                                      ENTRANCE_AFTER_CHESTBEATER_BATTLE);
    fdRequestBattleFromEncounterTable(ENCOUNTER_ZONE_SCRIPTED_EARLY_STORY, 4);
    fdScriptEnd();
}

// Felix casts Cyclone over one of the five clumps of weeds in the courtyard
// before the temple: leaves whirl up and the clump is gone. The first covers
// metatiles (13, 14) to (14, 15); the others one metatile each, (15, 16), (14,
// 18), (20, 18) and (27, 15).
static void scKandoreanTempleCycloneFirstClump(void)
{
    scFieldTileCopiesCopyTouchedMetatiles(76, 0, 2, 2, 73, 14, 1);
}

static void scKandoreanTempleCycloneSecondClump(void)
{
    scFieldTileCopiesCopyTouchedMetatiles(76, 0, 1, 1, 75, 16, 1);
}

static void scKandoreanTempleCycloneThirdClump(void)
{
    scFieldTileCopiesCopyTouchedMetatiles(76, 0, 1, 1, 74, 18, 1);
}

static void scKandoreanTempleCycloneFourthClump(void)
{
    scFieldTileCopiesCopyTouchedMetatiles(76, 0, 1, 1, 80, 18, 1);
}

static void scKandoreanTempleCycloneFifthClump(void)
{
    scFieldTileCopiesCopyTouchedMetatiles(76, 0, 1, 1, 87, 15, 1);
}

// Sets up the room being entered.
Sint32 scInit(void)
{
    Sint32 scene;

    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
    scene = MainRoutineStateWork.next;
    if (scene == SCENE_KANDOREAN_TEMPLE_LIFTS)
        scKandoreanTempleStartLiftRoom();
    else if (scene == SCENE_KANDOREAN_TEMPLE_MIMIC)
        scKandoreanTempleStartMimicRoom();
    else if (scene == SCENE_KANDOREAN_TEMPLE_CHESTBEATERS)
        scKandoreanTempleStartChestbeaterRoom();
    else if (scene == SCENE_KANDOREAN_TEMPLE_VENTS)
        scKandoreanTempleStartVentRoom();
    else if (scene == SCENE_KANDOREAN_TEMPLE_STREAM)
        scKandoreanTempleStartStreamRoom();
    else if (scene == SCENE_KANDOREAN_TEMPLE_CURRENT)
        scKandoreanTempleStartCurrentRoom();
    else if (scene == SCENE_KANDOREAN_TEMPLE_FOG)
        scKandoreanTempleStartFogRoom();
    else if (scene == SCENE_KANDOREAN_TEMPLE_GATE)
        scKandoreanTempleStartGate();
    else if (scene == SCENE_KANDOREAN_TEMPLE_POI)
        scKandoreanTempleStartPoisRoom();
    return 0;
}

Sint32 scPrepareMap(void)
{
    return 0;
}

// Sets up the lift room: its tightropes, the pillar, the stream of steam and
// the lifts, and the lift the leader arrives on.
static void scKandoreanTempleStartLiftRoom(void)
{
    fdTightropeInit();
    fdTightropePlace(0, ACTOR_WEST_ROPE_WEST_POST, ACTOR_WEST_ROPE_EAST_POST);
    fdTightropePlace(1, ACTOR_EAST_ROPE_WEST_POST, ACTOR_EAST_ROPE_EAST_POST);
    fdActorSetAnimationById(ACTOR_WEST_ROPE_WEST_POST, 4);
    fdActorSetAnimationById(ACTOR_WEST_ROPE_EAST_POST, 4);
    fdActorSetAnimationById(ACTOR_EAST_ROPE_WEST_POST, 4);
    fdActorSetAnimationById(ACTOR_EAST_ROPE_EAST_POST, 4);
    fdActorPlaceBlocks(KandoreanTempleLiftRoomPillarActors);
    REG_BLDALPHA = BLEND_ALPHA(8, 12);
    REG_BLDCNT   = BLDCNT_TGT1_OBJ | BLDCNT_TGT2_ALL;
    fdQueueMusic(SE_AMBIENT_STREAM);
    slSetEvent(scKandoreanTempleBlowStream, EVENT_PASS_TICK);
    fdActorSetPos(ACTOR_WEST_LIFT, 0, 0);
    fdActorSetPos(ACTOR_EAST_LIFT, 0, 0);
    fdActorSetPos(ACTOR_WEST_LIFT_COLUMN, 0, 0);
    fdActorSetPos(ACTOR_EAST_LIFT_COLUMN, 0, 0);
    scKandoreanTemplePrepareLift(ACTOR_WEST_LIFT);
    scKandoreanTemplePrepareLift(ACTOR_EAST_LIFT);
    scKandoreanTemplePrepareColumn(ACTOR_WEST_LIFT_COLUMN);
    scKandoreanTemplePrepareColumn(ACTOR_EAST_LIFT_COLUMN);
    KandoreanTempleWestTimer      = 0;
    KandoreanTempleEastTimer      = 0;
    KandoreanTempleWestFloatPhase = 0;
    KandoreanTempleEastFloatPhase = 0;
    if (slGameFlagGet(FLAG_KEEP_PARTY_POSITION) == 0)
    {
        if (MainRoutineStateWork.entrance
            == KANDOREAN_TEMPLE_LIFTS_FROM_KANDOREAN_TEMPLE_VENTS_WEST_LIFT)
            scKandoreanTempleArriveOnWestLift();
        else if (
            MainRoutineStateWork.entrance
            == KANDOREAN_TEMPLE_LIFTS_FROM_KANDOREAN_TEMPLE_VENTS_EAST_LIFT)
            scKandoreanTempleArriveOnEastLift();
    }
    if (slGameFlagGet(FLAG_PILLAR_ON_EAST_VENT))
        slSetEvent(KandoreanTempleRunWestLift, EVENT_PASS_TICK);
    else if (slGameFlagGet(FLAG_PILLAR_ON_WEST_VENT))
        slSetEvent(KandoreanTempleRunEastLift, EVENT_PASS_TICK);
    slSetEvent(scKandoreanTempleWatchLifts, EVENT_PASS_TICK);
    fdEffectStartBlankOverlay(0);
}

// Sets up the Mimic's room. Outside the Japanese edition, coming into it from
// Poi's hall does not show the area's name again.
static void scKandoreanTempleStartMimicRoom(void)
{
    fdEffectStartBlankOverlay(0);
#if KANDOREAN_TEMPLE_NAME_NOT_REPEATED
    if (MainRoutineStateWork.entrance
        == KANDOREAN_TEMPLE_MIMIC_KANDOREAN_TEMPLE_POI)
        slGameFlagClear(FLAG_SHOW_AREA_NAME);
#endif
}

// Sets up the Chestbeaters' room: the pot where Move left it, the sign, and the
// Chestbeaters gone once the ladder is lowered.
static void scKandoreanTempleStartChestbeaterRoom(void)
{
    ACTOR *actor = fdActorGetById(ACTOR_EMBERS_UNDER_THE_POT);

    fdActorDisableById(ACTOR_EMBERS_UNDER_THE_POT);
    actor->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;
    fdActorSetAnimationById(ACTOR_EMBERS_UNDER_THE_POT, 2);
    actor              = fdActorGetById(ACTOR_BOILING_POT);
    actor->motionFlags = 0;
    if (slGameFlagGet(FLAG_POT_PUSHED_WEST))
    {
        scFieldActorSetPosAndResetMotion(fdActorGetById(ACTOR_BOILING_POT),
                                         toFIXED(312),
                                         toFIXED(32),
                                         toFIXED(472));
        fdMapGridCopyMetatileAttributes(0, 0, 3, 3, 19, 28);
    }
    else if (slGameFlagGet(FLAG_POT_PUSHED_EAST))
    {
        scFieldActorSetPosAndResetMotion(fdActorGetById(ACTOR_BOILING_POT),
                                         toFIXED(344),
                                         toFIXED(32),
                                         toFIXED(472));
        fdMapGridCopyMetatileAttributes(0, 4, 3, 3, 19, 28);
    }
    fdActorPlaceBlocks(KandoreanTemplePillarOrPotActors);
    actor                 = fdActorGetById(ACTOR_POIS_SIGN);
    actor->scaleX         = toFIXED(7) / 10;
    actor->scaleY         = toFIXED(7) / 10;
    actor->collisionFlags = 0;
    fdEffectStartBlankOverlay(0);
    if (fdScriptGetFlag(FLAG_LADDER_LOWERED))
    {
        {
            Sint32 width  = 1;
            Sint32 height = 4;

            fdMapGridCopyMetatileTilesIndicesRect(41, 0, 20, 0, width, height);
        }
        fdActorSetPos(ACTOR_MIDDLE_CHESTBEATER, 0, 0);
        fdActorSetPos(ACTOR_WEST_CHESTBEATER, 0, 0);
        fdActorSetPos(ACTOR_EAST_CHESTBEATER, 0, 0);
    }
    if (slGameFlagGet(FLAG_KEEP_PARTY_POSITION) == 0)
    {
        if (MainRoutineStateWork.entrance
            == KANDOREAN_TEMPLE_CHESTBEATERS_KANDOREAN_TEMPLE_POI)
        {
            fdActorGetById(MainRoutineStateWork.leaderActorId)->y.fixed =
                toFIXED(64);
        }
        else if (MainRoutineStateWork.entrance
                     == ENTRANCE_AFTER_CHESTBEATER_BATTLE
                 && fdScriptGetFlag(FLAG_LADDER_LOWERED) == 0)
        {
            fdActorSetPos(ACTOR_MIDDLE_CHESTBEATER, 0, 0);
            fdActorSetPos(ACTOR_WEST_CHESTBEATER, 0, 0);
            fdActorSetPos(ACTOR_EAST_CHESTBEATER, 0, 0);
            scKandoreanTempleLowerTheLadder();
        }
    }
#if KANDOREAN_TEMPLE_NAME_NOT_REPEATED
    if (MainRoutineStateWork.entrance
        == KANDOREAN_TEMPLE_CHESTBEATERS_KANDOREAN_TEMPLE_POI)
        slGameFlagClear(FLAG_SHOW_AREA_NAME);
#endif
}

// Sets up the vent room: the covers and columns at rest, the pillar where Move
// left it, the vents' steam and the events that run them, and the ride down or
// the fall the leader arrives by.
static void scKandoreanTempleStartVentRoom(void)
{
    if (slGameFlagGet(FLAG_KEEP_PARTY_POSITION))
    {
        scFieldActorSetPosAndResetMotion(fdActorGetById(ACTOR_WEST_VENT_COVER),
                                         toFIXED(WEST_COVER_X),
                                         0,
                                         toFIXED(WEST_COVER_Z));
        fdActorSetPos(ACTOR_WEST_COLUMN_TOP, 0, 0);
        fdActorSetPos(ACTOR_WEST_COLUMN_UPPER_PIECE, 0, 0);
        fdActorSetPos(ACTOR_WEST_COLUMN_MIDDLE_PIECE, 0, 0);
        fdActorSetPos(ACTOR_WEST_COLUMN_LOWER_PIECE, 0, 0);
        fdActorSetPos(ACTOR_WEST_COLUMN_FOOT, 0, 0);
        fdActorSetPosAndResetMotion(fdActorGetById(ACTOR_EAST_VENT_COVER),
                                    toFIXED(EAST_COVER_X),
                                    0,
                                    toFIXED(EAST_COVER_Z));
        fdActorSetPos(ACTOR_EAST_COLUMN_TOP, 0, 0);
        fdActorSetPos(ACTOR_EAST_COLUMN_UPPER_PIECE, 0, 0);
        fdActorSetPos(ACTOR_EAST_COLUMN_MIDDLE_PIECE, 0, 0);
        fdActorSetPos(ACTOR_EAST_COLUMN_LOWER_PIECE, 0, 0);
        fdActorSetPos(ACTOR_EAST_COLUMN_FOOT, 0, 0);
        slGameFlagClear(FLAG_VENT_SOUND_PLAYING);
        slGameFlagClear(FLAG_WEST_VENT_BLOWING);
        slGameFlagClear(FLAG_EAST_VENT_BLOWING);
    }
    if (slGameFlagGet(FLAG_PILLAR_ON_WEST_VENT))
        fdActorSetPos(ACTOR_VENT_ROOM_PILLAR, WEST_COVER_X, WEST_COVER_Z);
    else if (slGameFlagGet(FLAG_PILLAR_ON_EAST_VENT))
        fdActorSetPos(ACTOR_VENT_ROOM_PILLAR, EAST_COVER_X, EAST_COVER_Z);
    REG_BLDALPHA                   = BLEND_ALPHA(8, 12);
    REG_BLDCNT                     = BLDCNT_TGT1_OBJ | BLDCNT_TGT2_ALL;
    KandoreanTempleWestVentBlowing = 0;
    KandoreanTempleEastVentBlowing = 0;
    slSetTickEvent(KandoreanTempleBlowWestVent, EVENT_PASS_TICK);
    slSetTickEvent(KandoreanTempleBlowEastVent, EVENT_PASS_TICK);
    slSetEvent(scKandoreanTempleDropOffLowMetatiles, EVENT_PASS_TICK);
    scKandoreanTemplePrepareLift(ACTOR_WEST_VENT_COVER);
    scKandoreanTemplePrepareLift(ACTOR_EAST_VENT_COVER);
    scKandoreanTemplePrepareColumn(ACTOR_WEST_COLUMN_TOP);
    scKandoreanTemplePrepareColumn(ACTOR_WEST_COLUMN_UPPER_PIECE);
    scKandoreanTemplePrepareColumn(ACTOR_WEST_COLUMN_MIDDLE_PIECE);
    scKandoreanTemplePrepareColumn(ACTOR_WEST_COLUMN_LOWER_PIECE);
    scKandoreanTemplePrepareColumn(ACTOR_WEST_COLUMN_FOOT);
    scKandoreanTemplePrepareColumn(ACTOR_EAST_COLUMN_TOP);
    scKandoreanTemplePrepareColumn(ACTOR_EAST_COLUMN_UPPER_PIECE);
    scKandoreanTemplePrepareColumn(ACTOR_EAST_COLUMN_MIDDLE_PIECE);
    scKandoreanTemplePrepareColumn(ACTOR_EAST_COLUMN_LOWER_PIECE);
    scKandoreanTemplePrepareColumn(ACTOR_EAST_COLUMN_FOOT);
    fdActorPlaceBlocks(KandoreanTemplePillarOrPotActors);
    if (!slGameFlagGet(FLAG_KEEP_PARTY_POSITION))
    {
        if (MainRoutineStateWork.entrance
            == KANDOREAN_TEMPLE_VENTS_KANDOREAN_TEMPLE_LIFTS_WEST_LIFT)
            scKandoreanTempleArriveOnWestVent();
        else if (MainRoutineStateWork.entrance
                 == KANDOREAN_TEMPLE_VENTS_KANDOREAN_TEMPLE_LIFTS_EAST_LIFT)
            scKandoreanTempleArriveOnEastVent();
    }
    KandoreanTempleWestTimer      = 0;
    // The east vent starts at rest, out of step with the west.
    KandoreanTempleEastTimer      = VENT_SHUT + 1000;
    KandoreanTempleWestFloatPhase = 0;
    KandoreanTempleEastFloatPhase = 0;
    slSetTickEvent(KandoreanTempleRunWestVent, EVENT_PASS_TICK);
    slSetEvent(KandoreanTempleRunEastVent, EVENT_PASS_TICK);
    if (!slGameFlagGet(FLAG_KEEP_PARTY_POSITION)
        && MainRoutineStateWork.entrance
               == KANDOREAN_TEMPLE_VENTS_FROM_KANDOREAN_TEMPLE_LIFTS_SHAFT)
        scKandoreanTempleLandFromAbove();
    slSetTickEvent(scKandoreanTempleWatchVents, EVENT_PASS_TICK);
    fdActorSetSpritePriority(MainRoutineStateWork.leaderActorId, 2);
    fdEffectStartBlankOverlay(0);
}

#include "../field/field_effect_advance_motion.c"

#undef DEFINE_KANDOREAN_TEMPLE_VENT

// The Kandorean Temple's scripts, from the vents' rides to Poi's test, and its
// tables.

// Felix drops into the vent room from the lift room's shaft above and lands in
// a puff of dust that shakes the screen.
static void scKandoreanTempleLandFromAbove(void)
{
    ACTOR         *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    EFFECT_OPTIONS options;
    Uint32         particleIndex;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdCameraMoveTo(CAMERA_KEEP, CAMERA_KEEP, CAMERA_KEEP, 0);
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
    fdScriptWait(24);
    options.palette     = SPRITE_COLOR_WHITE;
    options.update      = fdEffectAdvanceMotion;
    options.startScaleX = toFIXED(4) / 5;
    options.startScaleY = toFIXED(4) / 5;
    for (particleIndex = 0; particleIndex <= DUST_RING_PUFFS; particleIndex++)
    {
        FIXED velocity[3];

        velocity[0]  = slCos(particleIndex * (TRIG_TURN / DUST_RING_PUFFS));
        velocity[1]  = 0;
        velocity[2]  = slSin(particleIndex * (TRIG_TURN / DUST_RING_PUFFS));
        velocity[0] += velocity[0] >> 1;
        velocity[0] += slRandomBelow(toFIXED(3) / 4);
        velocity[0] += -toFIXED(3) / 8;
        velocity[2] += slRandomBelow(toFIXED(3) / 8) + -toFIXED(3) / 16;
        scFieldEffectSpawn(leader->x.fixed,
                           leader->y.fixed,
                           leader->z.fixed,
                           velocity[0],
                           velocity[1],
                           velocity[2],
                           EFFECT_USE_UPDATE | EFFECT_USE_START_SCALE
                               | EFFECT_USE_PALETTE | 1,
                           &options);
    }
    slSoundPlay(SE_THUMP);
    fdEffectSetAttached(MainRoutineStateWork.leaderActorId,
                        ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ATTACH);
    fdActorSetAnimationById(MainRoutineStateWork.leaderActorId,
                            ANIM_LEADER_SIT);
    fdMapGridSetShake(5, 5, 1);
    fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
    fdMapGridWaitForShakeToSettle();
    fdEffectSetAttached(MainRoutineStateWork.leaderActorId,
                        ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_REMOVE);
    leader->gravity = toFIXED(1);
    leader->bounce  = toFIXED(1) / 4;
    fdScriptWait(10);
    fdActorSetAnimationById(MainRoutineStateWork.leaderActorId, ANIM_STAND);
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
    fdScriptEnd();
}

// One step of a steam column sinking back under its cover: the leader, the
// cover and the camera go down, and each of the column's five pieces shrinks,
// the top fastest.
#define SINK_COVER(top, upper, middle, lower, foot)                            \
    do                                                                         \
    {                                                                          \
        leader->y.fixed += -toFIXED(27) / 4;                                   \
        cover->y.fixed  += -toFIXED(27) / 4;                                   \
        camera->y.fixed += -toFIXED(27) / 10;                                  \
        limit            = toFIXED(3) / 32;                                    \
        scKandoreanTempleShrinkColumn(top, toFIXED(3), limit);                 \
        scKandoreanTempleShrinkColumn(upper, toFIXED(9) / 4, limit);           \
        scKandoreanTempleShrinkColumn(middle, toFIXED(3) / 2, limit);          \
        scKandoreanTempleShrinkColumn(lower, toFIXED(3) / 4, limit);           \
        scKandoreanTempleShrinkColumn(foot, 0, limit);                         \
        slSynch(1);                                                            \
    } while (fdActorGetById(foot)->scaleY > limit)

// Coming down a lift from the room above: the party arrives atop that vent's
// cover, raised high on its column, and sinks with it to the ground. It now
// rides this side's lift and the pillar weighs the other vent down: `westSide`
// is slGameFlagSet on the west lift's arrival and slGameFlagClear on the
// east's, `eastSide` the other way round.
#define DEFINE_KANDOREAN_TEMPLE_ARRIVE_ON_VENT(name,                           \
                                               coverId,                        \
                                               coverX,                         \
                                               coverZ,                         \
                                               top,                            \
                                               upper,                          \
                                               middle,                         \
                                               lower,                          \
                                               foot,                           \
                                               westSide,                       \
                                               eastSide,                       \
                                               start,                          \
                                               blowingVar,                     \
                                               blowingFlag)                    \
    static void name(void)                                                     \
    {                                                                          \
        ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);    \
        ACTOR *cover  = fdActorGetById(coverId);                               \
        ACTOR *camera = fdCameraGetActor();                                    \
        Uint16 i;                                                              \
        Sint32 limit;                                                          \
        fdScriptStart();                                                       \
        fdScriptEndLastingPsynergy(0);                                         \
        fdCameraMoveTo(CAMERA_KEEP, CAMERA_KEEP, CAMERA_KEEP, 0);              \
        fdCameraGetActor()->motionFlags = 0;                                   \
        leader->motionFlags             = 0;                                   \
        slSynch(1);                                                            \
        westSide(FLAG_ON_WEST_LIFT);                                           \
        eastSide(FLAG_ON_EAST_LIFT);                                           \
        westSide(FLAG_PILLAR_ON_EAST_VENT);                                    \
        eastSide(FLAG_PILLAR_ON_WEST_VENT);                                    \
        slSoundPlay(SE_WAVE);                                                  \
        start();                                                               \
        i = 0;                                                                 \
        do                                                                     \
        {                                                                      \
            leader->y.fixed += toFIXED(9) / 2;                                 \
            cover->y.fixed  += toFIXED(9) / 2;                                 \
            camera->y.fixed += toFIXED(9) / 5;                                 \
            limit            = toFIXED(1) / 16;                                \
            scKandoreanTempleGrowColumn(top, toFIXED(2), limit);               \
            scKandoreanTempleGrowColumn(upper, toFIXED(3) / 2, limit);         \
            scKandoreanTempleGrowColumn(middle, toFIXED(1), limit);            \
            scKandoreanTempleGrowColumn(lower, toFIXED(1) / 2, limit);         \
            scKandoreanTempleGrowColumn(foot, 0, limit);                       \
            i++;                                                               \
        } while (i < VENT_RISE_END - VENT_BLOW);                               \
        fdMapGridCenterOnFollowedPoint();                                      \
        slSynch(1);                                                            \
        FieldStateWork->transition =                                           \
            SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_LEADER);     \
        fdScriptStartScreenTransition();                                       \
        fdScriptWaitTransitionTicks();                                         \
        fdScriptWait(10);                                                      \
        SINK_COVER(top, upper, middle, lower, foot);                           \
        blowingVar = 0;                                                        \
        slGameFlagClear(blowingFlag);                                          \
        slSoundPlay(SOUND_FADE_OUT_ACTION_SE);                                 \
        fdActorSetPos(top, 0, 0);                                              \
        fdActorSetPos(upper, 0, 0);                                            \
        fdActorSetPos(middle, 0, 0);                                           \
        fdActorSetPos(lower, 0, 0);                                            \
        fdActorSetPos(foot, 0, 0);                                             \
        fdActorSetAnimationById(coverId, 1);                                   \
        scFieldActorSetPosAndResetMotion(                                      \
            fdActorGetById(coverId), toFIXED(coverX), 0, toFIXED(coverZ));     \
        cover->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;                      \
        fdActorSetSpritePriority(coverId, 3);                                  \
        fdActorSetPosAndResetMotion(                                           \
            leader, leader->x.fixed, 0, leader->z.fixed);                      \
        fdActorSetSpriteFlags(                                                 \
            fdActorGetById(MainRoutineStateWork.leaderActorId),                \
            SPRITE_FLAG_SHADOW);                                               \
        slSynch(1);                                                            \
        FieldStateWork->transition = SCENE_TRANSITION(                         \
            TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);             \
        fdScriptEnd();                                                         \
    }

DEFINE_KANDOREAN_TEMPLE_ARRIVE_ON_VENT(scKandoreanTempleArriveOnWestVent,
                                       ACTOR_WEST_VENT_COVER,
                                       WEST_COVER_X,
                                       WEST_COVER_Z,
                                       ACTOR_WEST_COLUMN_TOP,
                                       ACTOR_WEST_COLUMN_UPPER_PIECE,
                                       ACTOR_WEST_COLUMN_MIDDLE_PIECE,
                                       ACTOR_WEST_COLUMN_LOWER_PIECE,
                                       ACTOR_WEST_COLUMN_FOOT,
                                       slGameFlagSet,
                                       slGameFlagClear,
                                       KandoreanTempleStartWestVent,
                                       KandoreanTempleWestVentBlowing,
                                       FLAG_WEST_VENT_BLOWING)

DEFINE_KANDOREAN_TEMPLE_ARRIVE_ON_VENT(scKandoreanTempleArriveOnEastVent,
                                       ACTOR_EAST_VENT_COVER,
                                       EAST_COVER_X,
                                       EAST_COVER_Z,
                                       ACTOR_EAST_COLUMN_TOP,
                                       ACTOR_EAST_COLUMN_UPPER_PIECE,
                                       ACTOR_EAST_COLUMN_MIDDLE_PIECE,
                                       ACTOR_EAST_COLUMN_LOWER_PIECE,
                                       ACTOR_EAST_COLUMN_FOOT,
                                       slGameFlagClear,
                                       slGameFlagSet,
                                       KandoreanTempleStartEastVent,
                                       KandoreanTempleEastVentBlowing,
                                       FLAG_EAST_VENT_BLOWING)

// Felix rises out of the vent room on a vent's column, the screen closing in on
// him.
static void scKandoreanTempleLeaveBySteam(void)
{
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdActorGetById(MainRoutineStateWork.leaderActorId)->motionFlags = 0;
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_LEADER);
    fdScriptFinishScreenTransition();
    fdScriptWaitTransitionTicks();
}

// Felix rides the west vent's round cover as its column lifts it, up through
// the ceiling to the west lift in the room above.
static void scKandoreanTempleLeaveByWestVent(void)
{
    scKandoreanTempleLeaveBySteam();
    slImportScriptSetExitRequest(
        KANDOREAN_TEMPLE_VENTS_KANDOREAN_TEMPLE_LIFTS_WEST_LIFT);
}

// Felix rides the east vent's round cover as its column lifts it, up through
// the ceiling to the east lift in the room above.
static void scKandoreanTempleLeaveByEastVent(void)
{
    scKandoreanTempleLeaveBySteam();
    slImportScriptSetExitRequest(
        KANDOREAN_TEMPLE_VENTS_KANDOREAN_TEMPLE_LIFTS_EAST_LIFT);
}

// Felix steps onto the lift room's shaft, metatiles (43, 10) to (43, 13), while
// the pillar does not block it: he slips back, throws up his arms and sinks out
// of sight, dropping into the vent room below.
static void scKandoreanTempleSinkIntoTheSteam(void)
{
    ACTOR *actor = fdActorGetById(MainRoutineStateWork.leaderActorId);
    Uint32 frame;
    MAIN_ROUTINE_STATE *party;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    actor->motionFlags = 0;
    fdActorSetSpritePriority(MainRoutineStateWork.leaderActorId, 1);
    fdActorSetSpriteFlags(fdActorGetById(MainRoutineStateWork.leaderActorId),
                          0);
    actor->facing = FACING_EAST;
    fdActorSetAnimationById(MainRoutineStateWork.leaderActorId,
                            ANIM_LEADER_SWING);
    for (frame = 0; frame <= 7; frame++)
    {
        fdActorSetPosAndResetMotion(
            actor, actor->x.fixed, actor->y.fixed, actor->z.fixed + toFIXED(3));
        slSynch(1);
    }
    fdScriptWait(20);
    party         = &MainRoutineStateWork;
    actor->facing = FACING_SOUTH;
    fdEffectSetAttached(party->leaderActorId,
                        ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    fdActorSetAnimationById(party->leaderActorId, ANIM_LEADER_WALK_BACKWARDS);
    fdScriptWait(30);
    fdActorSetAnimationById(party->leaderActorId, ANIM_LEADER_ARMS_RAISED);
    fdScriptWait(10);
    fdActorSetSpritePriority(party->leaderActorId, 3);
    for (frame = 0; frame <= 39; frame++)
    {
        actor->scaleX  += -toFIXED(1) / 64;
        actor->scaleY  += -toFIXED(1) / 64;
        actor->y.fixed += -toFIXED(2);
        slSynch(1);
        if (frame == 10)
            slSoundPlay(SE_DUST_PUFF);
        if (frame == 20)
        {
            FieldStateWork->transition =
                SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_LEADER);
            fdScriptFinishScreenTransition();
        }
    }
    slImportScriptSetExitRequest(
        KANDOREAN_TEMPLE_LIFTS_TO_KANDOREAN_TEMPLE_VENTS_SHAFT);
}

// Felix rises into view on a lift while its column grows under it: he and the
// column start at (`x`, `z`), the lift under him at (`x`, `liftZ`), and once it
// stands level with the floor its metatile (`metatileX`, `metatileZ`) is freed
// and its `timer` goes on from LIFT_RISEN.
#define DEFINE_KANDOREAN_TEMPLE_RISE(                                          \
    name, liftId, columnId, x, z, liftZ, metatileX, metatileZ, timer)          \
    static void name(void)                                                     \
    {                                                                          \
        ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);    \
        ACTOR *lift   = fdActorGetById(liftId);                                \
        ACTOR *column = fdActorGetById(columnId);                              \
        fdScriptStart();                                                       \
        fdScriptEndLastingPsynergy(0);                                         \
        fdQueueMusic(SE_WAVE);                                                 \
        fdCameraMoveTo(CAMERA_KEEP, CAMERA_KEEP, CAMERA_KEEP, 0);              \
        slSynch(1);                                                            \
        leader->motionFlags = 0;                                               \
        scFieldActorSetPosAndResetMotion(                                      \
            fdActorGetById(MainRoutineStateWork.leaderActorId),                \
            toFIXED(x),                                                        \
            toFIXED(LIFT_SUNK_HEIGHT),                                         \
            toFIXED(z));                                                       \
        fdActorSetSpriteFlags(                                                 \
            fdActorGetById(MainRoutineStateWork.leaderActorId), 0);            \
        scFieldActorSetPosAndResetMotion(fdActorGetById(liftId),               \
                                         toFIXED(x),                           \
                                         toFIXED(LIFT_SUNK_HEIGHT),            \
                                         toFIXED(liftZ));                      \
        scFieldActorSetPosAndResetMotion(fdActorGetById(columnId),             \
                                         toFIXED(x),                           \
                                         toFIXED(LIFT_SUNK_HEIGHT),            \
                                         toFIXED(z));                          \
        fdActorSetSpritePriority(liftId, 2);                                   \
        fdActorSetSpritePriority(columnId, 3);                                 \
        column->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;                     \
        column->scaleY         = toFIXED(1) / 64;                              \
        fdActorSetAnimationById(liftId, 4);                                    \
        fdActorSetAnimationById(columnId, 2);                                  \
        FieldStateWork->transition =                                           \
            SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_LEADER);     \
        fdScriptStartScreenTransition();                                       \
        fdScriptWaitTransitionTicks();                                         \
        do                                                                     \
        {                                                                      \
            lift->y.fixed   += toFIXED(4);                                     \
            leader->y.fixed += toFIXED(4);                                     \
            scKandoreanTempleGrowColumn(columnId, toFIXED(0.3), toFIXED(0.3)); \
            slSynch(1);                                                        \
        } while (lift->y.fixed < 0);                                           \
        fdMapGridCopyMetatileAttributes(0, 0, 1, 1, metatileX, metatileZ);     \
        timer                      = LIFT_RISEN;                               \
        FieldStateWork->transition = SCENE_TRANSITION(                         \
            TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);             \
        fdScriptEnd();                                                         \
    }

// Arriving on the west lift, metatile (27, 12), from the vent room below: Felix
// rises into the room on it as its column grows beneath, and the lift's cycle
// goes on from LIFT_RISEN.
DEFINE_KANDOREAN_TEMPLE_RISE(scKandoreanTempleArriveOnWestLift,
                             ACTOR_WEST_LIFT,
                             ACTOR_WEST_LIFT_COLUMN,
                             WEST_LIFT_X,
                             WEST_LIFT_Z - 4,
                             WEST_LIFT_Z,
                             WEST_LIFT_METATILE_X,
                             WEST_LIFT_METATILE_Z,
                             KandoreanTempleWestTimer)

// Arriving on the east lift, metatile (37, 14), from the vent room below: Felix
// rises into the room on it as its column grows beneath.
DEFINE_KANDOREAN_TEMPLE_RISE(scKandoreanTempleArriveOnEastLift,
                             ACTOR_EAST_LIFT,
                             ACTOR_EAST_LIFT_COLUMN,
                             EAST_LIFT_X,
                             EAST_LIFT_Z - 4,
                             EAST_LIFT_Z,
                             EAST_LIFT_METATILE_X,
                             EAST_LIFT_METATILE_Z,
                             KandoreanTempleEastTimer)

// Felix steps onto the west lift in the lift room, metatile (27, 12), while it
// stands risen: it sinks out of sight with him, down its column to the west
// vent in the room below.
static void scKandoreanTempleRideWestLiftDown(void)
{
    ACTOR *actor = fdActorGetById(ACTOR_WEST_LIFT);

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    do
    {
        actor->y.fixed -= toFIXED(4);
        scKandoreanTempleShrinkColumn(
            ACTOR_WEST_LIFT_COLUMN, toFIXED(0.3), toFIXED(0.3));
        slSynch(1);
    } while (actor->y.fixed > toFIXED(LIFT_SUNK_HEIGHT));
    fdActorSetPos(ACTOR_WEST_LIFT_COLUMN, 0, 0);
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_LEADER);
    fdScriptFinishScreenTransition();
    fdScriptWaitTransitionTicks();
    slImportScriptSetExitRequest(
        KANDOREAN_TEMPLE_LIFTS_TO_KANDOREAN_TEMPLE_VENTS_WEST_LIFT);
}

// Felix steps onto the east lift in the lift room, metatile (37, 14), while it
// stands risen: it sinks out of sight with him, down its column to the east
// vent in the room below.
static void scKandoreanTempleRideEastLiftDown(void)
{
    ACTOR *actor = fdActorGetById(ACTOR_EAST_LIFT);

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    do
    {
        actor->y.fixed -= toFIXED(4);
        scKandoreanTempleShrinkColumn(
            ACTOR_EAST_LIFT_COLUMN, toFIXED(0.3), toFIXED(0.3));
        slSynch(1);
    } while (actor->y.fixed > toFIXED(LIFT_SUNK_HEIGHT));
    fdActorSetPos(ACTOR_EAST_LIFT_COLUMN, 0, 0);
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_LEADER);
    fdScriptFinishScreenTransition();
    fdScriptWaitTransitionTicks();
    slImportScriptSetExitRequest(
        KANDOREAN_TEMPLE_LIFTS_TO_KANDOREAN_TEMPLE_VENTS_EAST_LIFT);
}

// Sets up the cave of shallow water behind the weeds by the gate, where the
// party wades.
static void scKandoreanTempleStartStreamRoom(void)
{
    MAP_STATE_GROUND_EFFECTS *map =
        (MAP_STATE_GROUND_EFFECTS *)RamHeapSlots->mapGrid;

    KandoreanTempleSplashRingCounter = 0;
    map->wading                      = 1;
    fdEffectStartBlankOverlay(0);
#if KANDOREAN_TEMPLE_NAME_NOT_REPEATED
    if (MainRoutineStateWork.entrance
            == KANDOREAN_TEMPLE_STREAM_KANDOREAN_TEMPLE_GATE_WEST
        || MainRoutineStateWork.entrance
               == KANDOREAN_TEMPLE_STREAM_KANDOREAN_TEMPLE_GATE_EAST)
        slGameFlagClear(FLAG_SHOW_AREA_NAME);
#endif
}

// Sets up the room of the current, with the rush of its water.
static void scKandoreanTempleStartCurrentRoom(void)
{
    MAP_STATE_GROUND_EFFECTS *map =
        (MAP_STATE_GROUND_EFFECTS *)RamHeapSlots->mapGrid;

    KandoreanTempleSplashRingCounter = 0;
    fdQueueMusic(SE_AMBIENT_WATER);
    map->wading = 1;
    fdEffectStartBlankOverlay(0);
}

// Sets up Fog's room: the rope to Fog and, until the party has met Poi, the
// student who gave up, sitting on the floor.
static void scKandoreanTempleStartFogRoom(void)
{
    fdRopeInit();
    fdRopePlace(0,
                FLAG_FOG_ROPE_TIED,
                ACTOR_FOG_ROPE_FLOOR_POST,
                ACTOR_FOG_ROPE_LEDGE_POST);
    if (slGameFlagGet(FLAG_MET_POI))
    {
        fdActorSetPos(ACTOR_STUDENT_WHO_GAVE_UP, 0, 0);
    }
    else
    {
        fdActorSetSpriteFlags(fdActorGetById(ACTOR_STUDENT_WHO_GAVE_UP), 0);
        fdActorSetAnimationById(ACTOR_STUDENT_WHO_GAVE_UP, 6);
        fdActorSetMovementTypeById(ACTOR_STUDENT_WHO_GAVE_UP,
                                   KandoreanTempleSquashAndStretchScript);
    }
    fdEffectStartBlankOverlay(0);
}

// A student sits meditating, his first ellipsis after delay ticks and up to 400
// more.
static void scKandoreanTempleStartMeditating(Sint32 id, Sint32 delay)
{
    ACTOR *actor = fdActorGetById(id);

    fdActorSetAnimationById(id, 5);
    actor->emoteTicks   = delay + (slRandomBelow(400));
    actor->emoteActorId = id;
    fdActorSetMovementTypeById(id, KandoreanTempleMeditateScript);
}

// Sets up the temple gate: the weeds over the hidden passage gone once
// Whirlwind has scattered them, the students meditating or, once Poi has been
// met, standing by with the metatiles that open the temple's door laid before
// it, the door open if it was opened this visit, and Kraden.
static void scKandoreanTempleStartGate(void)
{
    FieldStateWork->transition = SCENE_TRANSITION(TRANSITION_BACKDROP_FADE, 0);
    if (slGameFlagGet(FLAG_HIDDEN_PASSAGE_FOUND))
    {
        fdActorSetPos(ACTOR_WEEDS_OVER_THE_CAVE, 0, 0);
        fdMapGridCopyMetatileAttributes(0, 0, 1, 1, 5, 13);
    }
    else
    {
        fdActorDisableById(ACTOR_WEEDS_OVER_THE_CAVE);
    }
    if (slGameFlagGet(FLAG_MET_POI))
    {
        fdMapGridCopyMetatileAttributes(2, 0, 2, 3, 17, 24);
        fdActorSetPos(ACTOR_STUDENT_ASKING_ABOUT_POI, 0, 0);
        fdActorSetPos(ACTOR_STUDENT_ON_GUARD_DUTY, 0, 0);
        fdActorSetPosAndFacing(ACTOR_STUDENT_WARY_OF_OUTSIDERS,
                               toFIXED(374),
                               toFIXED(282),
                               FACING_EAST);
        fdActorSetPosAndFacing(ACTOR_STUDENT_ON_THE_FAILED_TEST,
                               toFIXED(272),
                               toFIXED(296),
                               FACING_NORTH_NORTHEAST);
        fdActorSetPosAndFacing(ACTOR_STUDENT_WHO_WOULD_BE_A_MONK,
                               toFIXED(216),
                               toFIXED(264),
                               FACING_SOUTH_SOUTHEAST);
    }
    else
    {
        scKandoreanTempleStartMeditating(ACTOR_STUDENT_WARY_OF_OUTSIDERS, 0);
        scKandoreanTempleStartMeditating(ACTOR_STUDENT_ON_THE_FAILED_TEST, 240);
        scKandoreanTempleStartMeditating(ACTOR_STUDENT_WHO_WOULD_BE_A_MONK,
                                         480);
    }
    if (slGameFlagGet(FLAG_TEMPLE_DOOR_OPEN))
    {
        fdMapGridCopyMetatileTilesIndicesRect(77, 33, 77, 24, 2, 2);
        fdMapGridCopyMetatileAttributes(32, 30, 2, 1, 17, 25);
    }
#if KANDOREAN_TEMPLE_NAME_NOT_REPEATED
    if (MainRoutineStateWork.entrance
            == KANDOREAN_TEMPLE_GATE_KANDOREAN_TEMPLE_STREAM_WEST
        || MainRoutineStateWork.entrance
               == KANDOREAN_TEMPLE_GATE_KANDOREAN_TEMPLE_STREAM_EAST)
        slGameFlagClear(FLAG_SHOW_AREA_NAME);
#endif
}

// Before the party has Lash, Poi waits by the north rope, which he has tied
// across (FLAG_NORTH_ROPE_TIED) the first time on each visit.
static void scKandoreanTemplePoiWaitsByTheNorthRope(void)
{
    if (fdScriptGetFlag(FLAG_NORTH_ROPE_TIED) == 0)
    {
        fdScriptSetFlag(FLAG_NORTH_ROPE_TIED);
        Call4(fdRopePlace,
              1,
              FLAG_NORTH_ROPE_TIED,
              ACTOR_NORTH_ROPE_EAST_POST,
              ACTOR_NORTH_ROPE_WEST_POST);
    }
    fdActorSetPosAndFacing(
        ACTOR_POI, toFIXED(392), toFIXED(360), FACING_SOUTH_SOUTHEAST);
}

// Sets up Poi's hall: its ropes, the tested students, Poi and the cave door, by
// the entrance the party takes.
static void scKandoreanTempleStartPoisRoom(void)
{
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_LEADER);
    fdRopeInit();
    Call4(fdRopePlace,
          0,
          FLAG_SOUTH_ROPE_TIED,
          ACTOR_SOUTH_ROPE_WEST_POST,
          ACTOR_SOUTH_ROPE_EAST_POST);
    fdRopePlace(1,
                FLAG_NORTH_ROPE_TIED,
                ACTOR_NORTH_ROPE_EAST_POST,
                ACTOR_NORTH_ROPE_WEST_POST);
    if (fdScriptGetFlag(FLAG_MET_POI) == 0)
    {
        fdActorSetAnimationById(ACTOR_FIRST_TESTED_STUDENT, 5);
        fdActorSetAnimationById(ACTOR_THIRD_TESTED_STUDENT, 5);
    }
    fdActorSetAnimationById(ACTOR_SECOND_TESTED_STUDENT, 5);
    slSetEvent(scKandoreanTempleMatchStudentsToLeader, EVENT_PASS_TICK);
    if ((MainRoutineStateWork.entrance
             >= KANDOREAN_TEMPLE_POI_UPPER_HALL_FROM_TEST_HALL_WEST
         && MainRoutineStateWork.entrance
                <= KANDOREAN_TEMPLE_POI_UPPER_HALL_FROM_WEST_PASSAGE)
        || MainRoutineStateWork.entrance
               == KANDOREAN_TEMPLE_POI_THROUGH_THE_CAVE)
    {
        if (slGameFlagGet(FLAG_LASH_RECEIVED))
        {
            fdActorSetPosAndFacing(
                ACTOR_POI, toFIXED(432), toFIXED(394), FACING_SOUTH_SOUTHWEST);
        }
        else
        {
            scKandoreanTempleCreateLashPebble();
            if (slGameFlagGet(FLAG_MET_POI))
                scKandoreanTemplePoiWaitsByTheNorthRope();
        }
    }
    if ((MainRoutineStateWork.entrance
             >= KANDOREAN_TEMPLE_POI_KANDOREAN_TEMPLE_GATE
         && MainRoutineStateWork.entrance
                <= KANDOREAN_TEMPLE_POI_TEST_HALL_FROM_UPPER_HALL_EAST)
        || MainRoutineStateWork.entrance
               == KANDOREAN_TEMPLE_POI_KANDOREAN_TEMPLE_MIMIC)
    {
        if (slGameFlagGet(FLAG_CAVE_DOOR_OPEN))
            scKandoreanTempleOpenTheCaveDoor();
        if (slGameFlagGet(FLAG_MET_POI))
        {
            fdActorSetPos(ACTOR_POI, 0, 0);
            fdActorSetPosAndFacing(ACTOR_THIRD_TESTED_STUDENT,
                                   toFIXED(408),
                                   toFIXED(664),
                                   FACING_NORTH_NORTHWEST);
        }
        else if (slGameFlagGet(FLAG_STUDENTS_TESTED))
        {
            fdActorSetPos(ACTOR_POI, 0, 0);
            fdActorSetPos(ACTOR_THIRD_TESTED_STUDENT, 0, 0);
        }
        else
        {
            scKandoreanTempleTestTheStudents();
        }
    }
    else if (MainRoutineStateWork.entrance
             == KANDOREAN_TEMPLE_POI_UPPER_HALL_FROM_WEST_PASSAGE)
    {
        if (slGameFlagGet(FLAG_MET_POI) == 0)
            scKandoreanTemplePassTheTest();
    }
    else if (MainRoutineStateWork.entrance
             == KANDOREAN_TEMPLE_POI_ROPE_ON_THE_FLOOR)
    {
        scKandoreanTempleFindTheRopeOnTheFloor();
    }
    else if (MainRoutineStateWork.entrance
             == KANDOREAN_TEMPLE_POI_THROUGH_THE_CAVE)
    {
        if (slGameFlagGet(FLAG_MET_POI) == 0)
            scKandoreanTempleMeetPoi();
    }
#if KANDOREAN_TEMPLE_NAME_NOT_REPEATED
    if (MainRoutineStateWork.entrance
            == KANDOREAN_TEMPLE_POI_KANDOREAN_TEMPLE_CHESTBEATERS
        || MainRoutineStateWork.entrance
               == KANDOREAN_TEMPLE_POI_KANDOREAN_TEMPLE_MIMIC)
        slGameFlagClear(FLAG_SHOW_AREA_NAME);
#endif
}

// Turns a sprite by step (of TRIG_TURN to the turn) each tick for the given
// ticks.
static void scKandoreanTempleTurnSprite(SPR *sprite, Uint32 ticks, Sint32 step)
{
    Uint32 count = ticks;
    Uint32 i;

    for (i = 0; i < count; i++)
    {
        sprite->rotation += step;
        fdScriptWait(1);
    }
}

// Moves an actor sideways by step each tick for the given ticks.
static void scKandoreanTempleDrift(ACTOR *actor, Uint32 ticks, FIXED step)
{
    Uint32 count = ticks;
    Uint32 i;

    for (i = 0; i < count; i++)
    {
        actor->x.fixed += step;
        fdScriptWait(1);
    }
}

// Poi tests his three students in turn: the first two fall, and the third
// levitates and passes.
static void scKandoreanTempleTestTheStudents(void)
{
    ACTOR *actor;
    SPR   *sprite;
    Uint32 frame;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdCameraMoveTo(CAMERA_KEEP, CAMERA_KEEP, CAMERA_KEEP, 0);
    fdCameraGetActor()->motionFlags = 0;
    slSynch(1);
    fdActorSetPos(MainRoutineStateWork.leaderActorId, 400, 796);
    slSynch(1);
    fdScriptStartScreenTransition();
    fdActorWalkToAndWaitById(MainRoutineStateWork.leaderActorId, 400, 752);
    fdCameraSetSpeed(4.8);
    fdCameraMoveTo(436, 72, 664, 1);
    fdCameraWaitForArrival();
    fdActorJump(ACTOR_POI, 4, 0);
    fdScriptSetMessageId((Sint32)MsgKandoreanTempleFocusYourMind);
    // "You there! Focus your mind!"
    fdScriptShowMessageAndWait(ACTOR_POI, 0);
    fdCameraMoveTo(456, 0, 688, 1);
    fdCameraWaitForArrival();
    fdActorRunRepeatedMotion(ACTOR_FIRST_TESTED_STUDENT, 2);
    slSoundPlay(SE_PSYNERGY_SPARKLE);
    fdActorConfigureSpriteColor(ACTOR_FIRST_TESTED_STUDENT, SPRITE_COLOR_BLINK);
    fdScriptWait(20);
    fdActorConfigureSpriteColor(ACTOR_FIRST_TESTED_STUDENT, 0);
    fdScriptWait(20);
    actor              = fdActorGetById(ACTOR_FIRST_TESTED_STUDENT);
    sprite             = actor->sprite;
    actor->motionFlags = 0;
    for (frame = 0; frame <= 63; frame++)
    {
        actor->y.fixed += toFIXED(0.05);
        fdScriptWait(1);
    }
    scKandoreanTempleTurnSprite(sprite, 32, TRIG_TURN / 2048);
    fdScriptWait(20);
    fdActorSetAttachedEffect(ACTOR_FIRST_TESTED_STUDENT,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    scKandoreanTempleTurnSprite(sprite, 32, -TRIG_TURN / 1024);
    scKandoreanTempleTurnSprite(sprite, 32, TRIG_TURN / 1024);
    scKandoreanTempleTurnSprite(sprite, 64, TRIG_TURN / 2048);
    fdEffectSetAttached(ACTOR_FIRST_TESTED_STUDENT,
                        ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    fdScriptWait(60);
    actor->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    fdScriptWait(5);
    slSoundPlay(SE_DOOR_CLOSE);
    actor->velocityY = toFIXED(3);
    sprite->rotation = 0;
    fdScriptWait(60);
    // "Did you see that, Master?"
    fdScriptShowMessageAndWait(ACTOR_FIRST_TESTED_STUDENT, 0);
    fdCameraMoveTo(436, 72, 664, 1);
    fdCameraWaitForArrival();
    fdActorSetSpeed(ACTOR_POI, 0.8);
    fdActorWalkToAndWait(ACTOR_POI, 476, 664);
    fdActorFaceDirection(ACTOR_POI, FACING_SOUTH_SOUTHEAST, 0);
    fdActorSetAnimationById(ACTOR_POI, ANIM_SHAKE_HEAD);
    // "No, no, no! You lack discipline!"
    fdScriptShowMessageAndWait(SPEAKER_PORTRAIT_LEFT | ACTOR_POI, 0);
    fdActorWalkToAndWait(ACTOR_POI, 474, 664);
    fdActorWalkToAndWait(ACTOR_POI, 472, 648);
    fdActorSetPos(ACTOR_POI, 0, 0);
    fdCameraSetSpeed(1.2);
    fdCameraMoveTo(364, 72, 664, 1);
    fdCameraWaitForArrival();
    fdActorSetPos(ACTOR_POI, 328, 648);
    slSynch(1);
    fdActorWalkToAndWait(ACTOR_POI, 326, 664);
    fdActorWalkToAndWait(ACTOR_POI, 320, 664);
    fdActorFaceDirection(ACTOR_POI, FACING_SOUTH_SOUTHWEST, 0);
    // "Now, you!"
    fdScriptShowMessageAndWait(SPEAKER_PORTRAIT_RIGHT | ACTOR_POI, 0);
    fdCameraSetSpeed(4.8);
    fdCameraMoveTo(342, 0, 688, 1);
    fdCameraWaitForArrival();
    fdActorRunRepeatedMotion(ACTOR_SECOND_TESTED_STUDENT, 2);
    slSoundPlay(SE_PSYNERGY_SPARKLE);
    fdActorConfigureSpriteColor(ACTOR_SECOND_TESTED_STUDENT,
                                SPRITE_COLOR_BLINK);
    fdScriptWait(20);
    fdActorConfigureSpriteColor(ACTOR_SECOND_TESTED_STUDENT, 0);
    fdScriptWait(20);
    fdActorSetAttachedEffect(ACTOR_SECOND_TESTED_STUDENT,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ATTACH);
    actor              = fdActorGetById(ACTOR_SECOND_TESTED_STUDENT);
    actor->motionFlags = 0;
    for (frame = 0; frame <= 63; frame++)
    {
        actor->y.fixed += toFIXED(3) / 20;
        fdScriptWait(1);
    }
    scKandoreanTempleDrift(actor, 64, toFIXED(1) / 16);
    scKandoreanTempleDrift(actor, 128, -toFIXED(1) / 16);
    scKandoreanTempleDrift(actor, 128, toFIXED(1) / 16);
    scKandoreanTempleDrift(actor, 64, -toFIXED(1) / 16);
    fdScriptWait(20);
    fdActorSetAttachedEffect(ACTOR_SECOND_TESTED_STUDENT,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_REMOVE);
    actor->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    fdScriptWait(5);
    slSoundPlay(SE_DOOR_CLOSE);
    actor->velocityY = toFIXED(3);
    fdScriptWait(60);
    // "How was that, Master?"
    fdScriptShowMessageAndWait(ACTOR_SECOND_TESTED_STUDENT, 0);
    fdCameraMoveTo(364, 72, 664, 1);
    fdCameraWaitForArrival();
    // "Improving...slowly! Continue your meditation!"
    fdScriptShowMessageAndWait(SPEAKER_PORTRAIT_RIGHT | ACTOR_POI, 0);
    fdActorFaceDirection(ACTOR_POI, FACING_SOUTH_SOUTHEAST, 10);
    // "Your turn!"
    fdScriptShowMessageAndWait(ACTOR_POI, 0);
    fdCameraMoveTo(400, 0, 688, 1);
    fdCameraWaitForArrival();
    fdActorRunRepeatedMotion(ACTOR_THIRD_TESTED_STUDENT, 2);
    slSoundPlay(SE_PSYNERGY_SPARKLE);
    fdActorConfigureSpriteColor(ACTOR_THIRD_TESTED_STUDENT, SPRITE_COLOR_BLINK);
    fdScriptWait(20);
    fdActorConfigureSpriteColor(ACTOR_THIRD_TESTED_STUDENT, 0);
    fdScriptWait(20);
    actor              = fdActorGetById(ACTOR_THIRD_TESTED_STUDENT);
    sprite             = actor->sprite;
    actor->motionFlags = 0;
    for (frame = 0; frame <= 63; frame++)
    {
        actor->y.fixed += toFIXED(1) / 5;
        fdScriptWait(1);
    }
    scKandoreanTempleTurnSprite(sprite, 32, TRIG_TURN / 1024);
    sprite->rotation = 0;
    fdActorRunRepeatedMotion(ACTOR_THIRD_TESTED_STUDENT, 1);
    fdScriptWait(60);
    scKandoreanTempleTurnSprite(sprite, 32, -TRIG_TURN / 1024);
    sprite->rotation = 0;
    fdActorRunRepeatedMotion(ACTOR_THIRD_TESTED_STUDENT, 1);
    fdScriptWait(60);
    for (frame = 0; frame <= 63; frame++)
    {
        actor->y.fixed += -toFIXED(1) / 5;
        fdScriptWait(1);
    }
    fdScriptWait(20);
    fdActorShowEmoteById(
        ACTOR_THIRD_TESTED_STUDENT, EMOTE_IN_FRONT | EMOTE_SMILE, 0);
    // "Master, have I done it?"
    fdScriptShowMessageThenWait(ACTOR_THIRD_TESTED_STUDENT, 0, 20);
    // "Not bad... You might stand a chance to succeed..."
    fdScriptShowMessageAndWait(SPEAKER_PORTRAIT_LEFT | ACTOR_POI, 0);
    fdActorShowEmoteById(
        ACTOR_THIRD_TESTED_STUDENT, EMOTE_IN_FRONT | EMOTE_ANGER_VEIN, 20);
    fdActorSetAnimationById(ACTOR_THIRD_TESTED_STUDENT, ANIM_STAND);
    fdActorJump(ACTOR_THIRD_TESTED_STUDENT, 4, 0);
    fdActorFaceDirection(
        ACTOR_THIRD_TESTED_STUDENT, FACING_NORTH_NORTHWEST, 20);
    // "I can do it, Master! Please, just let me try!"
    fdScriptShowMessageAndWait(
        SPEAKER_WINDOW_ABOVE | ACTOR_THIRD_TESTED_STUDENT, 0);
    fdCameraMoveTo(364, 72, 664, 1);
    fdCameraWaitForArrival();
    fdActorShowEmoteById(ACTOR_POI, EMOTE_IN_FRONT | EMOTE_WINCE, 20);
    // "Your skills lack polish... It may be dangerous. Do you still wish to
    // enter?"
    fdScriptShowMessage(SPEAKER_WINDOW_BELOW | ACTOR_POI, 0);
    // "Yes, I do! I do!"
    fdScriptShowMessageAndWait(ACTOR_THIRD_TESTED_STUDENT, 0);
    fdActorFaceDirection(ACTOR_POI, FACING_NORTH_NORTHWEST, 40);
    fdActorSetAnimationById(ACTOR_POI, ANIM_SHAKE_HEAD);
    // "If you fail, you may lose more than just your pride..."
    fdScriptShowMessage(SPEAKER_WINDOW_BELOW | ACTOR_POI, 0);
    // "I do not fear death, Master!"
    fdScriptShowMessageAndWait(ACTOR_THIRD_TESTED_STUDENT, 0);
    fdActorShowEmoteById(ACTOR_POI, EMOTE_IN_FRONT | EMOTE_ELLIPSIS, 80);
    // "Ho ho! Is that so?"
    fdScriptShowMessage(SPEAKER_WINDOW_BELOW | ACTOR_POI, 0);
    fdActorFaceDirection(ACTOR_POI, FACING_SOUTH_SOUTHEAST, 20);
    fdActorSetAnimationById(ACTOR_POI, ANIM_NOD);
    // "Very well, then! It is time for your trial, my son!"
    fdScriptShowMessageAndWait(SPEAKER_WINDOW_BELOW | ACTOR_POI, 0);
    fdActorWalkToAndWait(ACTOR_POI, 326, 664);
    fdActorWalkToAndWaitById(ACTOR_POI, 328, 648);
    fdActorSetSpriteFlags(fdActorGetById(ACTOR_POI), 0);
    fdActorSetSpriteColor(fdActorGetById(ACTOR_POI), SPRITE_COLOR_HIDDEN);
    fdActorSetPos(ACTOR_POI, 440, 600);
    fdCameraMoveTo(400, 0, 688, 1);
    fdActorSetSpeed(ACTOR_THIRD_TESTED_STUDENT, 0.8);
    fdActorWalkToAndWait(ACTOR_THIRD_TESTED_STUDENT, 400, 644);
    fdScriptWait(20);
    slSoundPlay(SE_THUMP);
    scKandoreanTempleOpenTheCaveDoor();
    // "Enter the cave, and ascend!"
    fdScriptShowMessageAndWait(ACTOR_POI, 0);
    slCloseEvent(scKandoreanTempleMatchStudentsToLeader);
    fdActorSetAnimationAndWait(ACTOR_THIRD_TESTED_STUDENT, ANIM_NOD);
    fdActorSetSpritePriority(ACTOR_THIRD_TESTED_STUDENT, 3);
    fdActorWalkToAndWait(ACTOR_THIRD_TESTED_STUDENT, 400, 640);
    fdActorSetPos(ACTOR_THIRD_TESTED_STUDENT, 0, 0);
    fdActorSetPos(ACTOR_POI, 0, 0);
    fdCameraMoveTo(400, 0, 752, 1);
    fdCameraWaitForArrival();
    slSetEvent(scKandoreanTempleMatchStudentsToLeader, EVENT_PASS_TICK);
    fdScriptEnd();
    slGameFlagSet(FLAG_STUDENTS_TESTED);
}

// Felix comes out of the west passage into the upper hall of Poi's hall, the
// way up from the Chestbeaters' room, and Poi praises him for passing the test
// before he sees the party are not his students and asks how they came so far.
// He then goes down into the test hall to look at the rope.
static void scKandoreanTemplePassTheTest(void)
{
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdCameraMoveTo(CAMERA_KEEP, CAMERA_KEEP, CAMERA_KEEP, 0);
    slSynch(1);
    fdActorSetPos(MainRoutineStateWork.leaderActorId, 328, 360);
    fdActorSetPosAndFacing(
        ACTOR_POI, toFIXED(472), toFIXED(408), FACING_SOUTH_SOUTHWEST);
    fdActorGetById(ACTOR_POIS_ROOM_KRADEN)->facing = FACING_NORTH;
    slSynch(1);
    fdScriptStartScreenTransition();
    fdActorSetSpeed(MainRoutineStateWork.leaderActorId, 0.8);
    fdActorWalkToAndWait(MainRoutineStateWork.leaderActorId, 328, 392);
    fdCameraSetSpeed(0.8);
    fdCameraMoveTo(408, CAMERA_KEEP, 400, 1);
    fdActorWalkToAndWait(MainRoutineStateWork.leaderActorId, 376, 408);
    fdScriptWait(20);
    fdActorRunRepeatedMotion(ACTOR_POI, 1);
    fdScriptSetMessageId((Sint32)MsgKandoreanTempleTestPassed);
    // "You have passed a very difficult test. You have pleased your teacher!"
    fdScriptShowMessageAndWait(ACTOR_POI, 0);
    fdActorFaceDirection(ACTOR_POI, FACING_WEST, 20);
    fdActorShowEmoteById(ACTOR_POI, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 0);
    fdActorSetSpeed(ACTOR_POI, 1.6);
    fdActorWalkToAndWait(ACTOR_POI, 456, 408);
    // "Wait... You're not one of my students! Who are you!?"
    fdScriptShowMessageAndWait(ACTOR_POI, 0);
    fdActorPlaceOnActor(ACTOR_POIS_ROOM_KRADEN,
                        MainRoutineStateWork.leaderActorId);
    slSynch(1);
    fdActorSetSpeed(ACTOR_POIS_ROOM_KRADEN, 0.8);
    fdActorWalkToAndWait(ACTOR_POIS_ROOM_KRADEN, 376, 392);
    fdActorFaceDirectionById(
        MainRoutineStateWork.leaderActorId, FACING_NORTH, 0);
    fdActorFaceDirection(ACTOR_POIS_ROOM_KRADEN, FACING_SOUTH_SOUTHEAST, 40);
    fdActorFaceDirectionById(
        MainRoutineStateWork.leaderActorId, FACING_EAST, 0);
    fdActorFaceDirectionById(ACTOR_POIS_ROOM_KRADEN, FACING_EAST, 20);
    fdActorSetAttachedEffect(ACTOR_POI,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    // "How did you... come this far?"
    fdScriptShowMessageAndWait(ACTOR_POI, 0);
    fdActorShowEmoteById(
        ACTOR_POIS_ROOM_KRADEN, EMOTE_IN_FRONT | EMOTE_SWEAT_DROP, 0);
    fdActorFaceDirection(ACTOR_POIS_ROOM_KRADEN, FACING_SOUTH_SOUTHEAST, 0);
    fdActorFaceDirectionById(
        MainRoutineStateWork.leaderActorId, FACING_NORTH, 20);
    // "Ah, yes... How indeed?"
    fdScriptShowMessageAndWait(ACTOR_POIS_ROOM_KRADEN, 0);
    fdActorSetAnimationAndWait(MainRoutineStateWork.leaderActorId, ANIM_NOD);
    fdActorFaceDirectionById(
        MainRoutineStateWork.leaderActorId, FACING_EAST, 0);
    fdActorFaceDirectionById(ACTOR_POIS_ROOM_KRADEN, FACING_EAST, 0);
    fdActorWalkToAndWait(ACTOR_POI, 468, 428);
    fdActorWalkToAndWait(ACTOR_POI, 472, 454);
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_NOISE);
    fdScriptFinishScreenTransition();
    fdScriptWaitTransitionTicks();
    slImportScriptSetExitRequest(KANDOREAN_TEMPLE_POI_ROPE_ON_THE_FLOOR);
}

// Poi goes down into the test hall and looks about by the south rope's posts:
// "The rope is still on the floor." Nobody has climbed up that way, so he goes
// back up to the party sure that they came through the cave.
static void scKandoreanTempleFindTheRopeOnTheFloor(void)
{
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdActorSetPos(MainRoutineStateWork.leaderActorId, 0, 0);
    fdActorSetPos(ACTOR_POI, 0, 0);
    fdActorSetPos(ACTOR_THIRD_TESTED_STUDENT, 0, 0);
    fdCameraMoveTo(CAMERA_KEEP, CAMERA_KEEP, CAMERA_KEEP, 0);
    fdCameraGetActor()->motionFlags = 0;
    slSynch(1);
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_NOISE);
    fdScriptStartScreenTransition();
    fdScriptWaitTransitionTicks();
    fdActorSetPos(ACTOR_POI, 472, 648);
    slSynch(1);
    fdActorWalkToAndWait(ACTOR_POI, 472, 664);
    fdActorFaceDirection(ACTOR_POI, FACING_SOUTH_SOUTHEAST, 20);
    fdActorFaceDirection(ACTOR_POI, FACING_SOUTH_SOUTHWEST, 20);
    fdActorFaceDirection(ACTOR_POI, FACING_SOUTH_SOUTHEAST, 0);
    fdCameraSetSpeed(4.8);
    fdCameraMoveTo(456, 40, 664, 1);
    fdCameraWaitForArrival();
    fdScriptWait(40);
    fdScriptSetMessageId((Sint32)MsgKandoreanTempleRopeOnTheFloor);
    // "The rope is still on the floor."
    fdScriptShowMessageAndWait(SPEAKER_WINDOW_BELOW | ACTOR_POI, 0);
    fdActorWalkToAndWait(ACTOR_POI, 472, 648);
    fdScriptFinishScreenTransition();
    fdScriptWaitTransitionTicks();
    slImportScriptSetExitRequest(KANDOREAN_TEMPLE_POI_THROUGH_THE_CAVE);
}

// Poi steps up beside the north rope's east post, turns west to the party and
// answers Kraden.
static void scKandoreanTemplePoiWalksUp(void)
{
    fdActorSetSpeed(ACTOR_POI, 1.6);
    fdActorWalkToAndWait(ACTOR_POI, 496, 392);
    fdActorFaceDirection(ACTOR_POI, FACING_WEST, 0);
    fdScriptShowMessageAndWait(SPEAKER_WINDOW_ABOVE | ACTOR_POI, 0);
}

// Poi comes back up into the upper hall to the party: they must have come
// through the cave, so he must give them the secret of Lash. He shows them Lash
// on the north rope, then crosses it ahead of them to the raised floor by his
// table, and waits there for them to follow.
static void scKandoreanTempleMeetPoi(void)
{
    ACTOR        *actor;
    SPR          *sprite;
    UNUSED Uint8 *flags;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdCameraMoveTo(CAMERA_KEEP, CAMERA_KEEP, CAMERA_KEEP, 0);
    fdCameraGetActor()->motionFlags = 0;
    slSynch(1);
    fdActorSetPosAndFacing(
        ACTOR_POIS_ROOM_KRADEN, toFIXED(376), toFIXED(392), FACING_EAST);
    fdActorSetHorizontalPosAndAngleWithTerrain(
        MainRoutineStateWork.leaderActorId,
        toFIXED(376),
        toFIXED(408),
        FACING_EAST);
    fdActorSetPosAndFacing(
        ACTOR_POI, toFIXED(472), toFIXED(454), FACING_NORTH_NORTHWEST);
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_NOISE);
    fdScriptStartScreenTransition();
    fdActorSetSpeed(ACTOR_POI, 1.2);
    fdActorWalkToAndWait(ACTOR_POI, 464, 428);
    fdActorWalkToAndWait(ACTOR_POI, 432, 408);
    fdActorFaceDirection(ACTOR_POI, FACING_WEST, 0);
    fdEffectSetAttached(ACTOR_POI,
                        ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    fdScriptSetMessageId((Sint32)MsgKandoreanTempleThroughTheCave);
    // "You must have come through the cave..."
    fdScriptShowMessageAndWait(ACTOR_POI, 0);
    fdActorShowEmoteById(ACTOR_POI, EMOTE_IN_FRONT | EMOTE_ELLIPSIS, 40);
    // "That means..."
    fdScriptShowMessageAndWait(ACTOR_POI, 0);
    fdActorFaceDirectionById(ACTOR_POI, FACING_EAST, 40);
    // "I must give you... the secret of Lash!"
    fdScriptShowMessageAndWait(ACTOR_POI, 0);
    // "Master Poi... You seem perturbed."
    fdScriptShowMessageAndWait(ACTOR_POIS_ROOM_KRADEN, 0);
    fdActorRunRepeatedMotion(ACTOR_POI, 2);
    fdActorFaceDirection(ACTOR_POI, FACING_WEST, 20);
    fdActorSetAnimationById(ACTOR_POI, ANIM_SHAKE_HEAD);
    // "Oh, no... Not at all..."
    fdScriptShowMessageAndWait(ACTOR_POI, 0);
    fdActorFaceDirection(ACTOR_POIS_ROOM_KRADEN, FACING_SOUTH_SOUTHEAST, 10);
    fdActorFaceDirectionById(
        MainRoutineStateWork.leaderActorId, FACING_NORTH, 0);
    // "Felix, am I imagining it, or does he seem perturbed?" Yes: "I am not
    // perturbed. Merely...surprised." No: "No one from outside the temple has
    // ever passed..."
    fdScriptOpenMessage(ACTOR_POIS_ROOM_KRADEN, 0);
    if (fdScriptAskYesNoWithActorAnimation(MainRoutineStateWork.leaderActorId,
                                           0)
        == 0)
    {
        fdActorSetAnimationById(ACTOR_POI, ANIM_SHAKE_HEAD);
        // "I am not perturbed. Merely...surprised."
        fdScriptShowMessageAndWait(ACTOR_POI, 0);
        FieldStateWork->msg++;
    }
    else
    {
        FieldStateWork->msg++;
        fdActorSetAnimationById(ACTOR_POI, ANIM_NOD);
        // "No one from outside the temple has ever passed the test. It's
        // amazing..."
        fdScriptShowMessageAndWait(ACTOR_POI, 0);
    }
    fdActorFaceDirectionById(
        MainRoutineStateWork.leaderActorId, FACING_EAST, 0);
    fdActorFaceDirectionById(ACTOR_POIS_ROOM_KRADEN, FACING_EAST, 0);
    fdActorShowEmote(
        ACTOR_POIS_ROOM_KRADEN, EMOTE_IN_FRONT | EMOTE_QUESTION, 20);
    // "What is this "Lash" you mentioned a moment ago?"
    fdScriptShowMessageAndWait(ACTOR_POIS_ROOM_KRADEN, 0);
    fdActorSetAttachedEffect(ACTOR_POI,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    // "Lash is a sacred power, passed down for years to the followers of..."
    fdScriptShowMessageAndWait(ACTOR_POI, 0);
    fdActorSetAnimationById(ACTOR_POIS_ROOM_KRADEN, ANIM_NOD);
    // "A sacred power? And it's called Lash, you say?"
    fdScriptShowMessageThenWait(ACTOR_POIS_ROOM_KRADEN, 0, 40);
    fdActorFaceDirection(ACTOR_POI, FACING_SOUTH_SOUTHWEST, 40);
    // "And now, I must pass it on to you. It is our way."
    fdScriptShowMessageAndWait(ACTOR_POI, 0);
    fdActorFaceDirection(ACTOR_POIS_ROOM_KRADEN, FACING_SOUTH_SOUTHEAST, 0);
    fdActorFaceDirectionById(
        MainRoutineStateWork.leaderActorId, FACING_NORTH, 40);
    fdActorFaceDirection(ACTOR_POI, FACING_WEST, 20);
    fdActorSetAnimationById(ACTOR_POI, ANIM_NOD);
    // "It is a gift given to all those who pass the test, as it has been..."
    fdScriptShowMessageAndWait(ACTOR_POI, 0);
    fdActorFaceDirectionById(ACTOR_POIS_ROOM_KRADEN, FACING_EAST, 0);
    fdActorFaceDirectionById(
        MainRoutineStateWork.leaderActorId, FACING_EAST, 0);
    fdActorShowEmoteById(
        ACTOR_POIS_ROOM_KRADEN, EMOTE_IN_FRONT | EMOTE_QUESTION, 0);
    // "What type of power is this Lash?"
    fdScriptShowMessageAndWait(ACTOR_POIS_ROOM_KRADEN, 0);
    fdActorSetAnimationById(ACTOR_POI, ANIM_NOD);
    // "Allow me to show you."
    fdScriptShowMessageAndWait(ACTOR_POI, 0);
    fdCameraSetSpeed(0.8);
    fdCameraMoveTo(424, 16, 384, 1);
    fdActorSetSpeed(MainRoutineStateWork.leaderActorId, 0.8);
    fdActorSetSpeed(ACTOR_POIS_ROOM_KRADEN, 0.8);
    fdActorSetSpeed(ACTOR_POI, 0.8);
    fdActorSetMovementTypeById(MainRoutineStateWork.leaderActorId,
                               KandoreanTempleLeaderStepsAsideScript);
    fdActorSetMovementTypeById(ACTOR_POIS_ROOM_KRADEN,
                               KandoreanTempleKradenStepsAsideScript);
    fdActorSetMovementTypeAndWaitById(ACTOR_POI,
                                      KandoreanTemplePoiWalksToTheRopeScript);
    fdScriptWait(40);
    scKandoreanTempleCastLash();
    fdActorFaceDirection(ACTOR_POIS_ROOM_KRADEN, FACING_SOUTH_SOUTHEAST, 0);
    fdActorFaceDirectionById(
        MainRoutineStateWork.leaderActorId, FACING_NORTHWEST, 20);
    // "Lash looks quite a bit like Psynergy, doesn't it?"
    fdScriptOpenMessage(SPEAKER_PORTRAIT_LEFT | SPEAKER_WINDOW_ABOVE
                            | ACTOR_POIS_ROOM_KRADEN,
                        0);
    if (fdScriptAskYesNoWithActorAnimation(MainRoutineStateWork.leaderActorId,
                                           0)
        == 0)
    {
        // "Psynergy, hm? We call it spiritual strength, but it seems the same."
        scKandoreanTemplePoiWalksUp();
        FieldStateWork->msg++;
    }
    else
    {
        FieldStateWork->msg++;
        // "I do not know of your Psynergy, but our power comes from within."
        scKandoreanTemplePoiWalksUp();
    }
    fdActorFaceDirectionById(ACTOR_POIS_ROOM_KRADEN, FACING_EAST, 0);
    fdActorFaceDirectionById(
        MainRoutineStateWork.leaderActorId, FACING_EAST, 0);
    fdActorSetAnimationById(ACTOR_POI, ANIM_NOD);
    // "This technique uses the spiritual to affect the physical."
    fdScriptShowMessage(SPEAKER_WINDOW_ABOVE | ACTOR_POI, 0);
    fdActorSetAnimationById(MainRoutineStateWork.leaderActorId, ANIM_NOD);
    fdActorSetAnimationAndWait(ACTOR_POIS_ROOM_KRADEN, ANIM_NOD);
    // "One with a strong spirit can lift and move heavy objects farther."
    fdScriptShowMessage(SPEAKER_WINDOW_ABOVE | ACTOR_POI, 0);
    fdActorShowEmoteById(
        ACTOR_POIS_ROOM_KRADEN, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 40);
    // "The distance changes with your level of power? Fascinating!"
    fdScriptShowMessage(SPEAKER_PORTRAIT_LEFT | SPEAKER_WINDOW_ABOVE
                            | ACTOR_POIS_ROOM_KRADEN,
                        0);
    fdActorSetAnimationById(ACTOR_POI, ANIM_NOD);
    // "Those who cannot pass this cave's trials are not worthy of the
    // technique."
    fdScriptShowMessage(SPEAKER_WINDOW_ABOVE | ACTOR_POI, 0);
    fdActorFaceDirection(ACTOR_POIS_ROOM_KRADEN, FACING_SOUTH_SOUTHEAST, 0);
    fdActorFaceDirectionById(
        MainRoutineStateWork.leaderActorId, FACING_NORTHWEST, 0);
    // "Felix, do you think this cave was designed to test one's control of
    // Psynergy?"
    fdScriptOpenMessage(SPEAKER_PORTRAIT_LEFT | SPEAKER_WINDOW_ABOVE
                            | ACTOR_POIS_ROOM_KRADEN,
                        0);
    if (fdScriptAskYesNoWithActorAnimation(MainRoutineStateWork.leaderActorId,
                                           0)
        == 0)
    {
        fdActorSetAnimationById(ACTOR_POI, ANIM_NOD);
        // "Yes, yes! Well done, old man!"
        fdScriptShowMessageAndWait(SPEAKER_WINDOW_ABOVE | ACTOR_POI, 0);
        fdActorFaceDirectionById(ACTOR_POIS_ROOM_KRADEN, FACING_EAST, 0);
        fdActorShowEmoteById(
            ACTOR_POIS_ROOM_KRADEN, EMOTE_IN_FRONT | EMOTE_SCOWL, 20);
        // "Who are you calling an old man!? You're no spring chicken yourself!"
        fdScriptShowMessageAndWait(SPEAKER_PORTRAIT_LEFT | SPEAKER_WINDOW_ABOVE
                                       | ACTOR_POIS_ROOM_KRADEN,
                                   0);
        FieldStateWork->msg += 2;
    }
    else
    {
        FieldStateWork->msg += 2;
        fdActorSetAnimationById(ACTOR_POI, ANIM_SHAKE_HEAD);
        // "You are quite mistaken... You should listen to the old man. He
        // speaks wisely."
        fdScriptShowMessageAndWait(SPEAKER_WINDOW_ABOVE | ACTOR_POI, 0);
        fdActorFaceDirectionById(ACTOR_POIS_ROOM_KRADEN, FACING_EAST, 0);
        fdActorShowEmoteById(
            ACTOR_POIS_ROOM_KRADEN, EMOTE_IN_FRONT | EMOTE_SCOWL, 20);
        // "Who are you calling an old man? You're no schoolboy yourself!"
        fdScriptShowMessageAndWait(SPEAKER_PORTRAIT_LEFT | SPEAKER_WINDOW_ABOVE
                                       | ACTOR_POIS_ROOM_KRADEN,
                                   0);
    }
    fdActorFaceDirectionById(
        MainRoutineStateWork.leaderActorId, FACING_EAST, 0);
    fdCameraMoveTo(424, 0, 400, 1);
    fdCameraSetSpeed(0.6);
    fdActorSetSpeed(ACTOR_POI, 0.6);
    fdActorWatchAndSetScript(MainRoutineStateWork.leaderActorId, ACTOR_POI);
    fdActorWatchAndSetScript(ACTOR_POIS_ROOM_KRADEN, ACTOR_POI);
    fdActorWalkToAndWait(ACTOR_POI, 488, 416);
    fdActorWalkToAndWait(ACTOR_POI, 472, 432);
    fdActorFaceDirection(ACTOR_POI, FACING_SOUTH_SOUTHWEST, 0);
    // "I wondered if it would be right to allow an outsider to use this
    // power..."
    fdScriptShowMessage(SPEAKER_WINDOW_ABOVE | ACTOR_POI, 0);
    // "You're...not going to teach us?"
    fdScriptShowMessageThenWait(
        SPEAKER_PORTRAIT_LEFT | ACTOR_POIS_ROOM_KRADEN, 0, 80);
    fdActorShowEmoteById(ACTOR_POI, EMOTE_IN_FRONT | EMOTE_SMILE, 0);
    fdActorFaceDirection(ACTOR_POI, FACING_NORTH_NORTHWEST, 20);
    // "But I like you, so I will let you learn our secret."
    fdScriptShowMessage(SPEAKER_WINDOW_ABOVE | ACTOR_POI, 0);
    fdActorSetAnimationById(ACTOR_POI, ANIM_NOD);
    // "Please, follow me."
    fdScriptShowMessageAndWait(SPEAKER_WINDOW_ABOVE | ACTOR_POI, 0);
    fdCameraMoveTo(424, 16, 384, 1);
    fdActorSetSpeed(ACTOR_POI, 1.2);
    fdActorWalkToAndWait(ACTOR_POI, 488, 416);
    fdActorWalkToAndWait(ACTOR_POI, 504, 376);
    fdActorFaceDirectionById(ACTOR_POI, FACING_WEST, 20);
    actor  = fdActorGetById(ACTOR_POI);
    sprite = actor->sprite;
    fdActorSetSpritePriority(ACTOR_POI, 1);
    fdActorSetSpeed(ACTOR_POI, 1.6);
    fdActorJump(ACTOR_POI, 4, 0);
    fdActorMoveToAndWait(ACTOR_POI, 492, 376);
    fdActorSetAnimationById(ACTOR_POI, 7);
    actor->scaleX       = -toFIXED(1);
    sprite->rotation    = TRIG_TURN * 7 / 8;
    actor->motionFlags  = 0;
    actor->y.fixed     += toFIXED(4);
    fdActorSetSpriteFlags(fdActorGetById(ACTOR_POI), 0);
    fdActorSetSpeed(ACTOR_POI, 0.4);
    scFieldActorSetMoveTarget(actor, 444, 40, 376);
    fdActorWaitForMoveById(ACTOR_POI);
    actor->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    fdActorSetSpriteFlags(fdActorGetById(ACTOR_POI), SPRITE_FLAG_SHADOW);
    sprite->rotation    = 0;
    actor->scaleX       = toFIXED(1);
    actor->groundHeight = toFIXED(32);
    fdActorSetAnimationById(ACTOR_POI, ANIM_STAND);
    fdActorSetSpeed(ACTOR_POI, 1.6);
    fdActorJump(ACTOR_POI, 4, 0);
    fdActorMoveToAndWait(ACTOR_POI, 424, 376);
    fdCameraMoveTo(408, 16, 400, 1);
    fdActorSetSpeed(ACTOR_POI, 0.8);
    fdActorWalkToAndWait(ACTOR_POI, 392, 360);
    fdActorFaceDirection(ACTOR_POI, FACING_SOUTH_SOUTHEAST, 0);
    fdActorSetSpritePriority(ACTOR_POI, 2);
    fdActorStop(ACTOR_POIS_ROOM_KRADEN);
    fdActorStop(MainRoutineStateWork.leaderActorId);
    slSynch(1);
    fdActorFaceDirection(ACTOR_POIS_ROOM_KRADEN, FACING_SOUTH_SOUTHEAST, 0);
    fdActorFaceDirectionById(
        MainRoutineStateWork.leaderActorId, FACING_NORTHWEST, 10);
    fdActorSetAnimationById(MainRoutineStateWork.leaderActorId, ANIM_NOD);
    fdActorSetAnimationAndWait(ACTOR_POIS_ROOM_KRADEN, ANIM_NOD);
    fdActorSetAnimationById(ACTOR_POIS_ROOM_KRADEN, ANIM_WALK);
    {
        ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);

        if (leader != NULL)
            fdActorSetDestinationById(ACTOR_POIS_ROOM_KRADEN,
                                      leader->x.part[0].integer,
                                      leader->z.part[0].integer);
    }
    fdActorWaitForMoveById(ACTOR_POIS_ROOM_KRADEN);
    fdActorSetPos(ACTOR_POIS_ROOM_KRADEN, 0, 0);
    slGameFlagSet(FLAG_MET_POI);
#if POI_MEETING_RESTORES_HALL_TRANSITION
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_LEADER);
#endif
    fdScriptEnd();
}

// Creates the Lash Pebble's actor on Poi's table, drawn from its item icon.
static void scKandoreanTempleCreateLashPebble(void)
{
    ACTOR **slot  = &KandoreanTempleLashPebble;
    Uint8   clear = 0;
    ACTOR  *actor = scFieldActorCreate(
        SPRITE_UNSEEN_MARKER, toFIXED(408), toFIXED(40), toFIXED(344));

    *slot = actor;
    if (actor)
    {
        SPR           *sprite = actor->sprite;
        ICON_TRANSFER *glyph;

        sprite->image.fullColor  = 0;
        sprite->image.palette    = 0;
        actor->motionFlags       = clear;
        actor->retainSpriteCache = ACTOR_KEEP_SPRITE_VRAM;
        sprite->flags            = clear;
        sprite->count            = clear;
        glyph =
            slHeapSlotAllocate(HEAP_SLOT_ICON_TRANSFER, sizeof(ICON_TRANSFER));
        mnIconDrawItem(ITEM_LASH_PEBBLE);
        slVRAMCacheLoad(sprite->slot, ICON_TILE_BYTES, glyph->tiles);
        slHeapSlotRelease(HEAP_SLOT_ICON_TRANSFER);
    }
}

// Back in the Chestbeaters' room after their battle, a ladder unrolls down the
// north wall, rung by rung.
static void scKandoreanTempleLowerTheLadder(void)
{
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdScriptStartScreenTransition();
    fdScriptWaitTransitionTicks();
    fdScriptWait(20);
    slSoundPlay(SE_SCUFFLE);
    fdMapGridCopyMetatileTilesIndicesRect(41, 0, 20, 0, 1, 1);
    fdScriptWait(10);
    fdMapGridCopyMetatileTilesIndicesRect(41, 1, 20, 1, 1, 1);
    fdScriptWait(10);
    fdMapGridCopyMetatileTilesIndicesRect(41, 2, 20, 2, 1, 1);
    fdScriptWait(10);
    fdMapGridCopyMetatileTilesIndicesRect(41, 3, 20, 3, 1, 1);
    fdScriptWait(10);
    slGameFlagSet(FLAG_LADDER_LOWERED);
    fdScriptEnd();
}

extern Uint32 FieldEffectLongScript[];

// clang-format off

// A cloud of steam lives 44 ticks, then is put away and released.
static Sint32 KandoreanTempleSteamScript[] = {
    SC_WAIT(44),
    SC_SET(SW_HOOK, 0),
    SC_POSITION_ORIGIN,
    SC_WAIT(1),
    SC_RELEASE,
    // Unused: SC_RELEASE has freed the cloud's actor, and nothing starts a script here, so its life
    // is never counted down.
    SC_CALL((Sint32)scKandoreanTempleCountDownSteam),
    SC_SET(SW_HOOK, 0),
    SC_POSITION_ORIGIN,
    SC_WAIT(1),
    SC_RELEASE,
};

// What Move takes hold of, each list ended by -1: the lift room's pillar; and the vent room's
// pillar, which in the Chestbeaters' room is the boiling pot, placed first in the same slot.
static Sint16 KandoreanTempleLiftRoomPillarActors[] = {
    ACTOR_LIFT_ROOM_PILLAR, -1,
};
static Sint16 KandoreanTemplePillarOrPotActors[] = {
    ACTOR_VENT_ROOM_PILLAR, -1,
};

static Uint32 KandoreanTempleSplashRingScript[] = {
    SC_WAIT(24),
    SC_RELEASE,
};

static Uint32 KandoreanTempleSplashScript[] = {
    SC_WAIT(15),
    SC_POSITION_ORIGIN,
    SC_WAIT(1),
    SC_RELEASE,
};

const Sint32 *FieldEffectDurationScripts[] = {
    FieldEffectShortScript,
    FieldEffectMediumScript,
    FieldEffectLongScript,
};

static Uint32 KandoreanTempleLookAroundScript[] = {
    SC_SET(SW_FACING, FACING_SOUTH_SOUTHWEST),
    SC_WAIT(80),
    SC_SET(SW_FACING, FACING_SOUTH_SOUTHEAST),
    SC_WAIT(80),
    SC_LOOP(SC_FOREVER, SC_TOP),
};

static Sint32 KandoreanTempleMeditateScript[] = {
    SC_CALL((Sint32)scKandoreanTempleMeditate),
};

static Sint32 KandoreanTempleSquashAndStretchScript[] = {
    SC_CALL(scKandoreanTempleSquashAndStretch),
    SC_LOOP(SC_FOREVER, SC_TOP),
};

static Uint32 KandoreanTempleLeaderStepsAsideScript[] = {
    SC_ANIMATION(2),
    SC_MOVE(456, 0, 408),
    SC_SYNC,
    SC_ANIMATION(1),
    SC_WAIT(1),
    SC_SET(SW_FACING, FACING_NORTH_NORTHEAST),
    SC_END,
};

static Uint32 KandoreanTempleKradenStepsAsideScript[] = {
    SC_ANIMATION(2),
    SC_MOVE(440, 0, 392),
    SC_SYNC,
    SC_ANIMATION(1),
    SC_WAIT(1),
    SC_SET(SW_FACING, FACING_NORTH_NORTHEAST),
    SC_WAIT(1),
    SC_END,
};

static Uint32 KandoreanTemplePoiWalksToTheRopeScript[] = {
    SC_ANIMATION(2),
    SC_MOVE(496, 0, 392),
    SC_SYNC,
    SC_MOVE(504, 0, 376),
    SC_SYNC,
    SC_ANIMATION(1),
    SC_SET(SW_FACING, FACING_WEST),
    SC_WAIT(1),
    SC_END,
};

static Sint32 KandoreanTempleHighFlameScript[] = {
    SC_CALL(scKandoreanTemplePlaceFlame),
    SC_SET(SW_Y, toFIXED(88)),
    SC_END,
};

static Sint32 KandoreanTempleLowFlameScript[] = {
    SC_CALL(scKandoreanTemplePlaceFlame),
    SC_SET(SW_Y, toFIXED(44)),
    SC_END,
};

static Sint32 KandoreanTempleFlameScript[] = {
    SC_CALL(scKandoreanTemplePlaceFlame),
    SC_END,
};

#include "shared/scene_entrances_default.c"

static SCENE_REGION KandoreanTempleChestbeaterRoomRegions[] = {
    {320, 74, 96, 336, 90, 112, CONDITION_ALWAYS,
     KANDOREAN_TEMPLE_CHESTBEATERS_KANDOREAN_TEMPLE_POI},
    {SCENE_TABLE_END},
};

static SCENE_REGION KandoreanTempleStreamRoomRegions[] = {
    {512, 42, 272, 528, 58, 288, CONDITION_ALWAYS,
     KANDOREAN_TEMPLE_STREAM_KANDOREAN_TEMPLE_GATE_EAST},
    {SCENE_TABLE_END},
};

Uint32 SceneExits[] = {
    SCENE_EXITS(KandoreanTempleLifts),
    SCENE_EXIT(KANDOREAN_TEMPLE_LIFTS_KANDOREAN_TEMPLE_FOG_WEST,
               KandoreanTempleFog,
               KANDOREAN_TEMPLE_FOG_KANDOREAN_TEMPLE_LIFTS_WEST),
    SCENE_EXIT(KANDOREAN_TEMPLE_LIFTS_KANDOREAN_TEMPLE_FOG_EAST,
               KandoreanTempleFog,
               KANDOREAN_TEMPLE_FOG_KANDOREAN_TEMPLE_LIFTS_EAST),
    SCENE_EXIT(KANDOREAN_TEMPLE_LIFTS_KANDOREAN_TEMPLE_CURRENT,
               KandoreanTempleCurrent,
               KANDOREAN_TEMPLE_CURRENT_KANDOREAN_TEMPLE_LIFTS),
    SCENE_EXIT(KANDOREAN_TEMPLE_LIFTS_KANDOREAN_TEMPLE_VENTS_NORTH,
               KandoreanTempleVents,
               KANDOREAN_TEMPLE_VENTS_KANDOREAN_TEMPLE_LIFTS_NORTH),
    SCENE_EXIT(KANDOREAN_TEMPLE_LIFTS_TO_KANDOREAN_TEMPLE_VENTS_SHAFT,
               KandoreanTempleVents,
               KANDOREAN_TEMPLE_VENTS_FROM_KANDOREAN_TEMPLE_LIFTS_SHAFT),
    SCENE_EXIT(KANDOREAN_TEMPLE_LIFTS_TO_KANDOREAN_TEMPLE_VENTS_WEST_LIFT,
               KandoreanTempleVents,
               KANDOREAN_TEMPLE_VENTS_KANDOREAN_TEMPLE_LIFTS_WEST_LIFT),
    SCENE_EXIT(KANDOREAN_TEMPLE_LIFTS_TO_KANDOREAN_TEMPLE_VENTS_EAST_LIFT,
               KandoreanTempleVents,
               KANDOREAN_TEMPLE_VENTS_KANDOREAN_TEMPLE_LIFTS_EAST_LIFT),
    SCENE_EXITS(KandoreanTempleMimic),
    SCENE_EXIT(KANDOREAN_TEMPLE_MIMIC_KANDOREAN_TEMPLE_POI,
               KandoreanTemplePoi,
               KANDOREAN_TEMPLE_POI_KANDOREAN_TEMPLE_MIMIC),
    SCENE_EXIT(KANDOREAN_TEMPLE_MIMIC_KANDOREAN_TEMPLE_FOG_SOUTH,
               KandoreanTempleFog,
               KANDOREAN_TEMPLE_FOG_KANDOREAN_TEMPLE_MIMIC_SOUTH),
    SCENE_EXIT(KANDOREAN_TEMPLE_MIMIC_KANDOREAN_TEMPLE_CHESTBEATERS,
               KandoreanTempleChestbeaters,
               KANDOREAN_TEMPLE_CHESTBEATERS_KANDOREAN_TEMPLE_MIMIC),
    SCENE_EXIT(KANDOREAN_TEMPLE_MIMIC_KANDOREAN_TEMPLE_FOG_NORTH,
               KandoreanTempleFog,
               KANDOREAN_TEMPLE_FOG_KANDOREAN_TEMPLE_MIMIC_NORTH),
    SCENE_EXITS(KandoreanTempleChestbeaters),
    SCENE_EXIT(KANDOREAN_TEMPLE_CHESTBEATERS_KANDOREAN_TEMPLE_MIMIC,
               KandoreanTempleMimic,
               KANDOREAN_TEMPLE_MIMIC_KANDOREAN_TEMPLE_CHESTBEATERS),
    SCENE_EXIT(KANDOREAN_TEMPLE_CHESTBEATERS_KANDOREAN_TEMPLE_POI,
               KandoreanTemplePoi,
               KANDOREAN_TEMPLE_POI_KANDOREAN_TEMPLE_CHESTBEATERS),
    SCENE_EXITS(KandoreanTempleVents),
    SCENE_EXIT(KANDOREAN_TEMPLE_VENTS_KANDOREAN_TEMPLE_CURRENT,
               KandoreanTempleCurrent,
               KANDOREAN_TEMPLE_CURRENT_KANDOREAN_TEMPLE_VENTS),
    SCENE_EXIT(KANDOREAN_TEMPLE_VENTS_KANDOREAN_TEMPLE_LIFTS_NORTH,
               KandoreanTempleLifts,
               KANDOREAN_TEMPLE_LIFTS_KANDOREAN_TEMPLE_VENTS_NORTH),
    SCENE_EXIT(KANDOREAN_TEMPLE_VENTS_KANDOREAN_TEMPLE_LIFTS_WEST_LIFT,
               KandoreanTempleLifts,
               KANDOREAN_TEMPLE_LIFTS_FROM_KANDOREAN_TEMPLE_VENTS_WEST_LIFT),
    SCENE_EXIT(KANDOREAN_TEMPLE_VENTS_KANDOREAN_TEMPLE_LIFTS_EAST_LIFT,
               KandoreanTempleLifts,
               KANDOREAN_TEMPLE_LIFTS_FROM_KANDOREAN_TEMPLE_VENTS_EAST_LIFT),
    SCENE_EXITS(KandoreanTempleStream),
    SCENE_EXIT(KANDOREAN_TEMPLE_STREAM_KANDOREAN_TEMPLE_GATE_WEST,
               KandoreanTempleGate,
               KANDOREAN_TEMPLE_GATE_KANDOREAN_TEMPLE_STREAM_WEST),
    SCENE_EXIT(KANDOREAN_TEMPLE_STREAM_KANDOREAN_TEMPLE_GATE_EAST,
               KandoreanTempleGate,
               KANDOREAN_TEMPLE_GATE_KANDOREAN_TEMPLE_STREAM_EAST),
    SCENE_EXITS(KandoreanTempleCurrent),
    SCENE_EXIT(KANDOREAN_TEMPLE_CURRENT_KANDOREAN_TEMPLE_LIFTS,
               KandoreanTempleLifts,
               KANDOREAN_TEMPLE_LIFTS_KANDOREAN_TEMPLE_CURRENT),
    SCENE_EXIT(KANDOREAN_TEMPLE_CURRENT_KANDOREAN_TEMPLE_VENTS,
               KandoreanTempleVents,
               KANDOREAN_TEMPLE_VENTS_KANDOREAN_TEMPLE_CURRENT),
    SCENE_EXITS(KandoreanTempleFog),
    SCENE_EXIT(KANDOREAN_TEMPLE_FOG_KANDOREAN_TEMPLE_LIFTS_WEST,
               KandoreanTempleLifts,
               KANDOREAN_TEMPLE_LIFTS_KANDOREAN_TEMPLE_FOG_WEST),
    SCENE_EXIT(KANDOREAN_TEMPLE_FOG_KANDOREAN_TEMPLE_MIMIC_NORTH,
               KandoreanTempleMimic,
               KANDOREAN_TEMPLE_MIMIC_KANDOREAN_TEMPLE_FOG_NORTH),
    SCENE_EXIT(KANDOREAN_TEMPLE_FOG_KANDOREAN_TEMPLE_LIFTS_EAST,
               KandoreanTempleLifts,
               KANDOREAN_TEMPLE_LIFTS_KANDOREAN_TEMPLE_FOG_EAST),
    SCENE_EXIT(KANDOREAN_TEMPLE_FOG_KANDOREAN_TEMPLE_MIMIC_SOUTH,
               KandoreanTempleMimic,
               KANDOREAN_TEMPLE_MIMIC_KANDOREAN_TEMPLE_FOG_SOUTH),
    SCENE_EXITS(KandoreanTempleGate),
    SCENE_EXIT(KANDOREAN_TEMPLE_GATE_WORLD_MAP, WorldMap, WORLD_MAP_KANDOREAN_TEMPLE_GATE),
    SCENE_EXIT(KANDOREAN_TEMPLE_GATE_KANDOREAN_TEMPLE_POI,
               KandoreanTemplePoi,
               KANDOREAN_TEMPLE_POI_KANDOREAN_TEMPLE_GATE),
    SCENE_EXIT(KANDOREAN_TEMPLE_GATE_KANDOREAN_TEMPLE_STREAM_WEST,
               KandoreanTempleStream,
               KANDOREAN_TEMPLE_STREAM_KANDOREAN_TEMPLE_GATE_WEST),
    SCENE_EXIT(KANDOREAN_TEMPLE_GATE_KANDOREAN_TEMPLE_STREAM_EAST,
               KandoreanTempleStream,
               KANDOREAN_TEMPLE_STREAM_KANDOREAN_TEMPLE_GATE_EAST),
    SCENE_EXITS(KandoreanTemplePoi),
    SCENE_EXIT(KANDOREAN_TEMPLE_POI_KANDOREAN_TEMPLE_GATE,
               KandoreanTempleGate,
               KANDOREAN_TEMPLE_GATE_KANDOREAN_TEMPLE_POI),
    SCENE_EXIT(KANDOREAN_TEMPLE_POI_TEST_HALL_TO_UPPER_HALL_WEST,
               KandoreanTemplePoi,
               KANDOREAN_TEMPLE_POI_UPPER_HALL_FROM_TEST_HALL_WEST),
    SCENE_EXIT(KANDOREAN_TEMPLE_POI_TEST_HALL_TO_UPPER_HALL_EAST,
               KandoreanTemplePoi,
               KANDOREAN_TEMPLE_POI_UPPER_HALL_FROM_TEST_HALL_EAST),
    SCENE_EXIT(KANDOREAN_TEMPLE_POI_UPPER_HALL_TO_TEST_HALL_WEST,
               KandoreanTemplePoi,
               KANDOREAN_TEMPLE_POI_TEST_HALL_FROM_UPPER_HALL_WEST),
    SCENE_EXIT(KANDOREAN_TEMPLE_POI_UPPER_HALL_TO_TEST_HALL_EAST,
               KandoreanTemplePoi,
               KANDOREAN_TEMPLE_POI_TEST_HALL_FROM_UPPER_HALL_EAST),
    SCENE_EXIT(KANDOREAN_TEMPLE_POI_UPPER_HALL_TO_WEST_PASSAGE,
               KandoreanTemplePoi,
               KANDOREAN_TEMPLE_POI_WEST_PASSAGE_FROM_UPPER_HALL),
    SCENE_EXIT(KANDOREAN_TEMPLE_POI_WEST_PASSAGE_TO_UPPER_HALL,
               KandoreanTemplePoi,
               KANDOREAN_TEMPLE_POI_UPPER_HALL_FROM_WEST_PASSAGE),
    SCENE_EXIT(KANDOREAN_TEMPLE_POI_KANDOREAN_TEMPLE_CHESTBEATERS,
               KandoreanTempleChestbeaters,
               KANDOREAN_TEMPLE_CHESTBEATERS_KANDOREAN_TEMPLE_POI),
    SCENE_EXIT(KANDOREAN_TEMPLE_POI_KANDOREAN_TEMPLE_MIMIC,
               KandoreanTempleMimic,
               KANDOREAN_TEMPLE_MIMIC_KANDOREAN_TEMPLE_POI),
    SCENE_EXIT(KANDOREAN_TEMPLE_POI_ROPE_ON_THE_FLOOR,
               KandoreanTemplePoi,
               KANDOREAN_TEMPLE_POI_ROPE_ON_THE_FLOOR),
    SCENE_EXIT(KANDOREAN_TEMPLE_POI_THROUGH_THE_CAVE,
               KandoreanTemplePoi,
               KANDOREAN_TEMPLE_POI_THROUGH_THE_CAVE),
    SCENE_EXITS_END,
};

static ACTOR_PLACE KandoreanTemplePlacements[] = {
    {SCENE_TABLE_END},
};

static ACTOR_PLACE KandoreanTempleLiftRoomPlacements[] = {
    {SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     1, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     2, 0, 0, FACING_SOUTH, TALK_FACING_KEEP,
     ACTOR_PLACEMENT_AT_SCENE_POINT | ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE},
    {SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     3, 0, 0, FACING_SOUTH, TALK_FACING_KEEP,
     ACTOR_PLACEMENT_AT_SCENE_POINT | ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE},
    {SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     4, 0, 0, FACING_SOUTH, TALK_FACING_KEEP,
     ACTOR_PLACEMENT_AT_SCENE_POINT | ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE},
    {SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     5, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    ACTOR_PLACEMENT(SPRITE_STEAM_VENT, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STEAM_VENT, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STEAM_VENT, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STEAM_VENT, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

static ACTOR_PLACE KandoreanTempleChestbeaterRoomPlacements[] = {
    {SPRITE_SIGNAL_FIRE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     1, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_SIGNAL_FIRE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     1, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    ACTOR_PLACEMENT(SPRITE_SIGN, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    312, 0, 504, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_CHESTBEATER, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
                    328, 0, 152, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_CHESTBEATER, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
                    296, 0, 140, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_CHESTBEATER, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
                    360, 0, 140, FACING_SOUTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

static ACTOR_PLACE KandoreanTempleVentRoomPlacements[] = {
    {SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     1, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STEAM_VENT, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     2, 0, 0, FACING_WEST, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STEAM_VENT, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     3, 0, 0, FACING_EAST, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    ACTOR_PLACEMENT(SPRITE_STEAM_VENT, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STEAM_VENT, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STEAM_VENT, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STEAM_VENT, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STEAM_VENT, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STEAM_VENT, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STEAM_VENT, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STEAM_VENT, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STEAM_VENT, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STEAM_VENT, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

static ACTOR_PLACE KandoreanTempleFogRoomPlacements[] = {
    {SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     1, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     2, 0, 0, FACING_SOUTH, TALK_FACING_KEEP,
     ACTOR_PLACEMENT_AT_SCENE_POINT | ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE},
    ACTOR_PLACEMENT(SPRITE_BALD_BOY_IN_GREEN, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    168, 0, 340, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_MERCURY_DJINNI, FLAG_DJINNI(DJINNI_FOG), MOVEMENT_TYPE_STAND,
                    632, 0, 280, FACING_SOUTH, TALK_FACING_PARTY, 0),
    {SCENE_TABLE_END},
};

static ACTOR_PLACE KandoreanTempleGatePlacements[] = {
    ACTOR_PLACEMENT(SPRITE_WEEDS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    88, 0, 224, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_BALD_BOY_IN_GREEN, CONDITION_ALWAYS,
                    (Sint32)KandoreanTempleLookAroundScript,
                    264, 0, 424, FACING_SOUTH_SOUTHEAST, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_BALD_BOY_IN_GREEN, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    312, 0, 424, FACING_SOUTH_SOUTHWEST, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_BALD_BOY_IN_GREEN, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    334, 0, 317, FACING_SOUTH_SOUTHEAST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_BALD_BOY_IN_GREEN, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    284, 0, 328, FACING_SOUTH_SOUTHEAST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_BALD_BOY_IN_GREEN, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    246, 0, 318, FACING_SOUTH_SOUTHWEST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_KRADEN, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

static ACTOR_PLACE KandoreanTemplePoisRoomPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    456, 0, 676, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    504, 0, 676, FACING_SOUTH, TALK_FACING_KEEP,
                    ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    488, 0, 376, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    440, 0, 376, FACING_SOUTH, TALK_FACING_KEEP,
                    ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_POI, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    456, 0, 664, FACING_SOUTH, TALK_FACING_PARTY_THEN_WATCH, 0),
    ACTOR_PLACEMENT(SPRITE_BALD_BOY_IN_GREEN, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    488, 0, 696, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_BALD_BOY_IN_GREEN, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    312, 0, 696, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_BALD_BOY_IN_GREEN, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    400, 0, 712, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_KRADEN, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_FIRE, CONDITION_ALWAYS, (Sint32)KandoreanTempleHighFlameScript,
                    439, 0, 672, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_FIRE, CONDITION_ALWAYS, (Sint32)KandoreanTempleHighFlameScript,
                    359, 0, 672, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_FIRE, CONDITION_ALWAYS, (Sint32)KandoreanTempleLowFlameScript,
                    412, 0, 324, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_FIRE, CONDITION_ALWAYS, (Sint32)KandoreanTempleFlameScript,
                    90, 0, 230, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_FIRE, CONDITION_ALWAYS, (Sint32)KandoreanTempleFlameScript,
                    174, 0, 72, FACING_SOUTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

static CUE KandoreanTempleCues[] = {
    {CUE_TABLE_END},
};

static CUE KandoreanTempleLiftRoomCues[] = {
    {CUE_EXIT,
     KANDOREAN_TEMPLE_LIFTS_KANDOREAN_TEMPLE_FOG_WEST, CONDITION_ALWAYS,
     KANDOREAN_TEMPLE_LIFTS_KANDOREAN_TEMPLE_FOG_WEST},
    {CUE_EXIT,
     KANDOREAN_TEMPLE_LIFTS_KANDOREAN_TEMPLE_FOG_EAST, CONDITION_ALWAYS,
     KANDOREAN_TEMPLE_LIFTS_KANDOREAN_TEMPLE_FOG_EAST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     KANDOREAN_TEMPLE_LIFTS_KANDOREAN_TEMPLE_CURRENT, CONDITION_ALWAYS,
     KANDOREAN_TEMPLE_LIFTS_KANDOREAN_TEMPLE_CURRENT},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     KANDOREAN_TEMPLE_LIFTS_KANDOREAN_TEMPLE_VENTS_NORTH, CONDITION_ALWAYS,
     KANDOREAN_TEMPLE_LIFTS_KANDOREAN_TEMPLE_VENTS_NORTH},
    {CUE_PUSH, 0, CONDITION_ALWAYS, SCRIPT_REF(scKandoreanTempleStartMovingBlock)},
    {CUE_PUSHED, 0, CONDITION_ALWAYS, SCRIPT_REF(scKandoreanTempleFinishMovingBlock)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_LIFT_ROOM_PILLAR, CONDITION_ALWAYS,
     SCRIPT_REF(scKandoreanTempleStartMovingBlock)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_LIFT_ROOM_PILLAR, CONDITION_ALWAYS,
     SCRIPT_REF(scKandoreanTempleFinishMovingBlock)},
    {CUE_STEP,
     METATILE_BEHAVIOR_SHAFT, FLAG_PILLAR_BLOCKS_SHAFT,
     SCRIPT_REF(scKandoreanTempleSinkIntoTheSteam)},
    {CUE_STEP,
     METATILE_BEHAVIOR_WEST_LIFT, CONDITION_ALWAYS,
     SCRIPT_REF(scKandoreanTempleRideWestLiftDown)},
    {CUE_STEP,
     METATILE_BEHAVIOR_EAST_LIFT, CONDITION_ALWAYS,
     SCRIPT_REF(scKandoreanTempleRideEastLiftDown)},
    {CUE_TABLE_END},
};

static CUE KandoreanTempleMimicRoomCues[] = {
    {CUE_EXIT,
     KANDOREAN_TEMPLE_MIMIC_KANDOREAN_TEMPLE_POI, CONDITION_ALWAYS,
     KANDOREAN_TEMPLE_MIMIC_KANDOREAN_TEMPLE_POI},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     KANDOREAN_TEMPLE_MIMIC_KANDOREAN_TEMPLE_FOG_SOUTH, CONDITION_ALWAYS,
     KANDOREAN_TEMPLE_MIMIC_KANDOREAN_TEMPLE_FOG_SOUTH},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     KANDOREAN_TEMPLE_MIMIC_KANDOREAN_TEMPLE_CHESTBEATERS, CONDITION_ALWAYS,
     KANDOREAN_TEMPLE_MIMIC_KANDOREAN_TEMPLE_CHESTBEATERS},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     KANDOREAN_TEMPLE_MIMIC_KANDOREAN_TEMPLE_FOG_NORTH, CONDITION_ALWAYS,
     KANDOREAN_TEMPLE_MIMIC_KANDOREAN_TEMPLE_FOG_NORTH},
    {CUE_TABLE_END},
};

static CUE KandoreanTempleChestbeaterRoomCues[] = {
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     KANDOREAN_TEMPLE_CHESTBEATERS_KANDOREAN_TEMPLE_MIMIC, CONDITION_ALWAYS,
     KANDOREAN_TEMPLE_CHESTBEATERS_KANDOREAN_TEMPLE_MIMIC},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_BOILING_POT, FLAG_POT_MOVED,
     SCRIPT_REF(scKandoreanTempleStartMovingPot)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_BOILING_POT, FLAG_POT_MOVED,
     SCRIPT_REF(scKandoreanTempleFinishMovingPot)},
    {STEP_CUE_WALKING_INTO(FACING_EAST),
     METATILE_BEHAVIOR_WEST_OF_HOT_FLOOR, FLAG_POT_MOVED,
     SCRIPT_REF(scKandoreanTempleTouchTheHotFloor)},
    {STEP_CUE_WALKING_INTO(FACING_NORTH),
     METATILE_BEHAVIOR_SOUTH_OF_HOT_FLOOR, FLAG_POT_MOVED,
     SCRIPT_REF(scKandoreanTempleTouchTheHotFloor)},
    {STEP_CUE_WALKING_INTO(FACING_WEST),
     METATILE_BEHAVIOR_EAST_OF_HOT_FLOOR, FLAG_POT_MOVED,
     SCRIPT_REF(scKandoreanTempleTouchTheHotFloor)},
    {CUE_TALK, ACTOR_POIS_SIGN, CONDITION_ALWAYS, SCRIPT_REF(scKandoreanTempleReadPoisSign)},
    {CUE_STEP,
     METATILE_BEHAVIOR_BEFORE_CHESTBEATERS, FLAG_LADDER_LOWERED,
     SCRIPT_REF(scKandoreanTempleFightChestbeaters)},
    {CUE_TABLE_END},
};

static CUE KandoreanTempleVentRoomCues[] = {
    {CUE_EXIT,
     KANDOREAN_TEMPLE_VENTS_KANDOREAN_TEMPLE_CURRENT, CONDITION_ALWAYS,
     KANDOREAN_TEMPLE_VENTS_KANDOREAN_TEMPLE_CURRENT},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     KANDOREAN_TEMPLE_VENTS_KANDOREAN_TEMPLE_LIFTS_NORTH, CONDITION_ALWAYS,
     KANDOREAN_TEMPLE_VENTS_KANDOREAN_TEMPLE_LIFTS_NORTH},
    {CUE_PUSH, 0, CONDITION_ALWAYS, SCRIPT_REF(scKandoreanTempleStartMovingPillar)},
    {CUE_PUSHED, 0, CONDITION_ALWAYS, SCRIPT_REF(scKandoreanTempleFinishMovingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_VENT_ROOM_PILLAR, CONDITION_ALWAYS,
     SCRIPT_REF(scKandoreanTempleStartMovingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_VENT_ROOM_PILLAR, CONDITION_ALWAYS,
     SCRIPT_REF(scKandoreanTempleFinishMovingPillar)},
    {CUE_STEP,
     METATILE_BEHAVIOR_WEST_VENT_COVER, CONDITION_ALWAYS,
     SCRIPT_REF(scKandoreanTempleLeaveByWestVent)},
    {CUE_STEP,
     METATILE_BEHAVIOR_EAST_VENT_COVER, CONDITION_ALWAYS,
     SCRIPT_REF(scKandoreanTempleLeaveByEastVent)},
    {CUE_TABLE_END},
};

static CUE KandoreanTempleStreamRoomCues[] = {
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     KANDOREAN_TEMPLE_STREAM_KANDOREAN_TEMPLE_GATE_WEST, CONDITION_ALWAYS,
     KANDOREAN_TEMPLE_STREAM_KANDOREAN_TEMPLE_GATE_WEST},
    {CUE_TABLE_END},
};

static CUE KandoreanTempleCurrentRoomCues[] = {
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     KANDOREAN_TEMPLE_CURRENT_KANDOREAN_TEMPLE_LIFTS, CONDITION_ALWAYS,
     KANDOREAN_TEMPLE_CURRENT_KANDOREAN_TEMPLE_LIFTS},
    {CUE_EXIT,
     KANDOREAN_TEMPLE_CURRENT_KANDOREAN_TEMPLE_VENTS, CONDITION_ALWAYS,
     KANDOREAN_TEMPLE_CURRENT_KANDOREAN_TEMPLE_VENTS},
    {CUE_STEP,
     METATILE_BEHAVIOR_CURRENT, CONDITION_ALWAYS,
     SCRIPT_REF(scKandoreanTemplePushAlongTheCurrent)},
    {CUE_TABLE_END},
};

static CUE KandoreanTempleFogRoomCues[] = {
    {CUE_EXIT,
     KANDOREAN_TEMPLE_FOG_KANDOREAN_TEMPLE_LIFTS_WEST, CONDITION_ALWAYS,
     KANDOREAN_TEMPLE_FOG_KANDOREAN_TEMPLE_LIFTS_WEST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     KANDOREAN_TEMPLE_FOG_KANDOREAN_TEMPLE_MIMIC_NORTH, CONDITION_ALWAYS,
     KANDOREAN_TEMPLE_FOG_KANDOREAN_TEMPLE_MIMIC_NORTH},
    {CUE_EXIT,
     KANDOREAN_TEMPLE_FOG_KANDOREAN_TEMPLE_LIFTS_EAST, CONDITION_ALWAYS,
     KANDOREAN_TEMPLE_FOG_KANDOREAN_TEMPLE_LIFTS_EAST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     KANDOREAN_TEMPLE_FOG_KANDOREAN_TEMPLE_MIMIC_SOUTH, CONDITION_ALWAYS,
     KANDOREAN_TEMPLE_FOG_KANDOREAN_TEMPLE_MIMIC_SOUTH},
    {PSYNERGY_ON_ACTOR(ABILITY_LASH), ACTOR_FOG_ROPE_FLOOR_POST, FLAG_FOG_ROPE_TIED, 0},
    {CUE_TALK, ACTOR_FOG, CONDITION_ALWAYS, SCRIPT_REF(scKandoreanTempleFightFog)},
    {CUE_STEP,
     METATILE_BEHAVIOR_BEHIND_POST, CONDITION_ALWAYS,
     SCRIPT_REF(scKandoreanTempleStepBehindThePost)},
    {CUE_STEP,
     METATILE_BEHAVIOR_BESIDE_POST, CONDITION_ALWAYS,
     SCRIPT_REF(scKandoreanTempleStepOutFromThePost)},
    {CUE_TALK, ACTOR_STUDENT_WHO_GAVE_UP, CONDITION_ALWAYS, MSGNO(MsgFieldItSeemsIMayNotHave)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_STUDENT_WHO_GAVE_UP, CONDITION_ALWAYS,
     MSGNO(MsgFieldIsItReallyPossibleForAnyone)},
    {CUE_TABLE_END},
};

static CUE KandoreanTempleGateCues[] = {
    {CUE_EXIT,
     KANDOREAN_TEMPLE_GATE_WORLD_MAP, CONDITION_ALWAYS,
     KANDOREAN_TEMPLE_GATE_WORLD_MAP},
    {CUE_EXIT,
     KANDOREAN_TEMPLE_GATE_KANDOREAN_TEMPLE_POI, CONDITION_ALWAYS,
     KANDOREAN_TEMPLE_GATE_KANDOREAN_TEMPLE_POI},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     KANDOREAN_TEMPLE_GATE_KANDOREAN_TEMPLE_STREAM_WEST, CONDITION_ALWAYS,
     KANDOREAN_TEMPLE_GATE_KANDOREAN_TEMPLE_STREAM_WEST},
    {STEP_CUE_WALKING_INTO(FACING_SOUTH),
     METATILE_BEHAVIOR_COURTYARD_WELL, CONDITION_ALWAYS,
     SCRIPT_REF(scKandoreanTempleClimbDownTheWell)},
    {EXAMINE_CUE(EXAMINE_WELL),
     METATILE_BEHAVIOR_WELL_FRONT, CONDITION_ALWAYS,
     FIND_MESSAGE(MSGNO(MsgKandoreanTemplePassageInTheWell))},
    {CUE_STEP,
     METATILE_BEHAVIOR_SUSPICIOUS_WALL, FLAG_KRADEN_SAW_THE_WALL,
     SCRIPT_REF(scKandoreanTempleKradenSuspectsTheWall)},
    {STEP_CUE_WALKING_INTO(FACING_SOUTH),
     METATILE_BEHAVIOR_INSIDE_TEMPLE_DOOR, FLAG_TEMPLE_DOOR_OPEN,
     SCRIPT_REF(scKandoreanTempleOpenTheTempleDoor)},
    {STEP_CUE_WALKING_INTO(FACING_NORTH),
     METATILE_BEHAVIOR_BEFORE_TEMPLE_DOOR, FLAG_TEMPLE_DOOR_OPEN,
     SCRIPT_REF(scKandoreanTempleOpenTheTempleDoor)},
    {CUE_EXAMINE,
     METATILE_BEHAVIOR_TEMPLE_DOOR, CONDITION_ALWAYS,
     SCRIPT_REF(scKandoreanTempleTryTheLockedDoor)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND),
     ACTOR_WEEDS_OVER_THE_CAVE, CONDITION_ALWAYS,
     SCRIPT_REF(scKandoreanTempleFindTheHiddenPassage)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_CYCLONE, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_FIRST_WEED_CLUMP, CONDITION_ALWAYS,
     SCRIPT_REF(scKandoreanTempleCycloneFirstClump)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_CYCLONE, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_SECOND_WEED_CLUMP, CONDITION_ALWAYS,
     SCRIPT_REF(scKandoreanTempleCycloneSecondClump)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_CYCLONE, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_THIRD_WEED_CLUMP, CONDITION_ALWAYS,
     SCRIPT_REF(scKandoreanTempleCycloneThirdClump)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_CYCLONE, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_FOURTH_WEED_CLUMP, CONDITION_ALWAYS,
     SCRIPT_REF(scKandoreanTempleCycloneFourthClump)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_CYCLONE, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_FIFTH_WEED_CLUMP, CONDITION_ALWAYS,
     SCRIPT_REF(scKandoreanTempleCycloneFifthClump)},
    {CUE_TALK,
     ACTOR_STUDENT_ASKING_ABOUT_POI, CONDITION_ALWAYS,
     SCRIPT_REF(scKandoreanTempleAskAboutPoi)},
    {CUE_TALK,
     ACTOR_STUDENT_ON_GUARD_DUTY, CONDITION_ALWAYS,
     SCRIPT_REF(scKandoreanTempleTellOfTheMeditation)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_STUDENT_ASKING_ABOUT_POI | CUE_SUBJECT_OWN_EFFECT,
     FLAG_ASKED_ABOUT_POI, SCRIPT_REF(scKandoreanTempleReadTheGateStudent)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_STUDENT_ASKING_ABOUT_POI, CONDITION_ALWAYS,
     MSGNO(MsgFieldIDoNotUnderstandMasterPoi)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_STUDENT_ON_GUARD_DUTY | CUE_SUBJECT_OWN_EFFECT,
     FLAG_TOLD_OF_THE_MEDITATION, SCRIPT_REF(scKandoreanTempleReadTheGuard)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_STUDENT_ON_GUARD_DUTY, CONDITION_ALWAYS,
     MSGNO(MsgFieldIWasHopingToHearMaster)},
    {CUE_TALK, ACTOR_STUDENT_WARY_OF_OUTSIDERS, FLAG_MET_POI, MSGNO(MsgFieldIHopeToEnterTheTemple)},
    {CUE_TALK,
     ACTOR_STUDENT_WARY_OF_OUTSIDERS, CONDITION_ALWAYS,
     MSGNO(MsgFieldHeyWhatsAnOutsiderDoingOn)},
    {CUE_TALK,
     ACTOR_STUDENT_ON_THE_FAILED_TEST, FLAG_MET_POI,
     MSGNO(MsgFieldPleaseDontBreakMyConcentrationI)},
    {CUE_TALK,
     ACTOR_STUDENT_ON_THE_FAILED_TEST, CONDITION_ALWAYS,
     MSGNO(MsgFieldLooksLikeNoneOfOurBrothers)},
    {CUE_TALK,
     ACTOR_STUDENT_WHO_WOULD_BE_A_MONK, FLAG_MET_POI,
     MSGNO(MsgFieldIAmNotJustMeditatingI)},
    {CUE_TALK,
     ACTOR_STUDENT_WHO_WOULD_BE_A_MONK, CONDITION_ALWAYS,
     MSGNO(MsgFieldSomedayImGoingToBeA)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_STUDENT_WARY_OF_OUTSIDERS, FLAG_MET_POI,
     MSGNO(MsgFieldIStillCantBelieveThatThe)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_STUDENT_WARY_OF_OUTSIDERS, CONDITION_ALWAYS,
     MSGNO(MsgFieldGahIKeptMyEyesShut)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_STUDENT_ON_THE_FAILED_TEST, FLAG_MET_POI,
     MSGNO(MsgFieldMyMindIsEmptyMyBody)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_STUDENT_ON_THE_FAILED_TEST, CONDITION_ALWAYS,
     MSGNO(MsgFieldIveBeenMeditatingAllDayBut)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_STUDENT_WHO_WOULD_BE_A_MONK, FLAG_MET_POI,
     MSGNO(MsgFieldEmptyTheMindToLightenThe)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_STUDENT_WHO_WOULD_BE_A_MONK, CONDITION_ALWAYS,
     MSGNO(MsgFieldWheneverTheMasterGoesToTown)},
    {CUE_TABLE_END},
};

static CUE KandoreanTemplePoisRoomCues[] = {
    {CUE_EXIT,
     KANDOREAN_TEMPLE_POI_KANDOREAN_TEMPLE_GATE, CONDITION_ALWAYS,
     KANDOREAN_TEMPLE_POI_KANDOREAN_TEMPLE_GATE},
    {CUE_EXIT,
     KANDOREAN_TEMPLE_POI_TEST_HALL_TO_UPPER_HALL_WEST, CONDITION_ALWAYS,
     KANDOREAN_TEMPLE_POI_TEST_HALL_TO_UPPER_HALL_WEST},
    {CUE_EXIT,
     KANDOREAN_TEMPLE_POI_TEST_HALL_TO_UPPER_HALL_EAST, CONDITION_ALWAYS,
     KANDOREAN_TEMPLE_POI_TEST_HALL_TO_UPPER_HALL_EAST},
    {CUE_EXIT,
     KANDOREAN_TEMPLE_POI_UPPER_HALL_TO_TEST_HALL_WEST, CONDITION_ALWAYS,
     KANDOREAN_TEMPLE_POI_UPPER_HALL_TO_TEST_HALL_WEST},
    {CUE_EXIT,
     KANDOREAN_TEMPLE_POI_UPPER_HALL_TO_TEST_HALL_EAST, CONDITION_ALWAYS,
     KANDOREAN_TEMPLE_POI_UPPER_HALL_TO_TEST_HALL_EAST},
    {CUE_EXIT,
     KANDOREAN_TEMPLE_POI_UPPER_HALL_TO_WEST_PASSAGE, CONDITION_ALWAYS,
     KANDOREAN_TEMPLE_POI_UPPER_HALL_TO_WEST_PASSAGE},
    {CUE_EXIT,
     KANDOREAN_TEMPLE_POI_WEST_PASSAGE_TO_UPPER_HALL, CONDITION_ALWAYS,
     KANDOREAN_TEMPLE_POI_WEST_PASSAGE_TO_UPPER_HALL},
    {STEP_CUE_WALKING,
     METATILE_BEHAVIOR_BY_THE_LADDER, CONDITION_ALWAYS,
     SCRIPT_REF(scKandoreanTempleClimbDownTheLadder)},
    {STEP_CUE_WALKING_INTO(FACING_NORTH),
     METATILE_BEHAVIOR_CAVE_DOOR, CONDITION_ALWAYS,
     SCRIPT_REF(scKandoreanTempleEnterTheCave)},
    {PSYNERGY_ON_ACTOR(ABILITY_LASH), ACTOR_SOUTH_ROPE_WEST_POST, FLAG_SOUTH_ROPE_TIED, 0},
    {PSYNERGY_ON_ACTOR(ABILITY_LASH), ACTOR_NORTH_ROPE_EAST_POST, FLAG_NORTH_ROPE_TIED, 0},
    {CUE_TALK, ACTOR_FIRST_TESTED_STUDENT, FLAG_MET_POI, MSGNO(MsgFieldHeWentInBeforeMeWhat)},
    {CUE_TALK,
     ACTOR_FIRST_TESTED_STUDENT, CONDITION_ALWAYS,
     SCRIPT_REF(scKandoreanTempleAskWhoPassedTheTest)},
    {CUE_TALK,
     ACTOR_SECOND_TESTED_STUDENT, FLAG_MET_POI,
     MSGNO(MsgFieldEmptyMindEmptyBodyByClearing)},
    {CUE_TALK,
     ACTOR_SECOND_TESTED_STUDENT, CONDITION_ALWAYS,
     MSGNO(MsgFieldIHearThatSomeonePassedThe)},
    {CUE_TALK, ACTOR_THIRD_TESTED_STUDENT, CONDITION_ALWAYS, MSGNO(MsgFieldWhenIAwokeILearnedThat)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_FIRST_TESTED_STUDENT, FLAG_MET_POI,
     MSGNO(MsgFieldTheresNoWayImRootingFor)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_FIRST_TESTED_STUDENT, CONDITION_ALWAYS,
     MSGNO(MsgFieldTheMasterSeemedSoDisappointedThat)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_SECOND_TESTED_STUDENT, FLAG_MET_POI,
     MSGNO(MsgFieldArrghIWasSoCloseI)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_SECOND_TESTED_STUDENT, CONDITION_ALWAYS,
     MSGNO(MsgFieldIKnewItItShouldHave)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_THIRD_TESTED_STUDENT, CONDITION_ALWAYS,
     MSGNO(MsgFieldBeforeIPassedOutISaw)},
    {CUE_EXAMINE,
     METATILE_BEHAVIOR_POIS_TABLE, FLAG_LASH_RECEIVED,
     SCRIPT_REF(scKandoreanTempleReceiveLash)},
    {CUE_TALK, ACTOR_POI, FLAG_LASH_RECEIVED, MSGNO(MsgFieldTakeThePowerOfLashIt)},
    {CUE_TALK, ACTOR_POI, CONDITION_ALWAYS, MSGNO(MsgFieldIfYouWishToPracticeThese)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_POI, CONDITION_ALWAYS,
     MSGNO(MsgFieldHoHoIFeelTheStrength)},
    {CUE_TABLE_END},
};
// clang-format on
