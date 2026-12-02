// The houses of Champa, the village of Briggs's people on the cliffs of the
// Eastern Sea, as SceneIdChampaRooms, with the inn and the artifact shop.
// Entered from the islets, the same scene is the tent on SoutheastAngaraIslet
// or the hut on WestIndraIslet's pier.
//
// Until Briggs sails from Alhafra in the boat he bought
// (FLAG_BRIGGS_SAILED_FROM_ALHAFRA) the village is hungry, its fish gone since
// the tidal wave; after, the people talk of the jewels he brought home.

#include "game/game.h"
#include "edition.h"
#include "field/field_engine.h"
#include "field/field_engine_script.h"
#include "field/script_inline.h"
#include "scene/scene.h"
#include "shop/shop.h"

extern ACTOR_PLACE ChampaRoomsActorPlacements[];
extern ACTOR_PLACE ChampaRoomsIsletActorPlacements[];
extern CUE         ChampaRoomsCues[];
extern CUE         ChampaRoomsCuesOnceBriggsSailed[];
extern CUE         ChampaRoomsIsletCues[];

void               scFadeInAndClearFlag(void);

// The houses' actors, numbering the rows of ChampaRoomsActorPlacements.
typedef enum CHAMPA_ROOMS_ACTOR_ID
{
    ACTOR_RAFT_FISHERMAN = ACTOR_FIRST_PLACED,
    ACTOR_RAFT_DWELLER,
    ACTOR_FISHERMANS_CHILD,
    ACTOR_FISHERMANS_YOUNGER_CHILD,
    ACTOR_WAVE_SURVIVOR,
    ACTOR_SEA_OF_TIME_SAILOR,
    ACTOR_SAILOR_NOT_LIKING_THE_CAVES,
    ACTOR_ELDER_SEEKING_A_CHIEF,
    ACTOR_ELDER,
    ACTOR_MAN_ON_THE_WARMER_OCEAN,
    ACTOR_WOMAN_ON_TIDAL_WAVE_RUMORS,
    ACTOR_ARTIFACT_MERCHANT,
    ACTOR_MAN_ON_THE_ANKOHL_RUINS,
    ACTOR_INNKEEPER,
    ACTOR_WOMAN_ON_TRADE_WITH_THE_EAST
} CHAMPA_ROOMS_ACTOR_ID;

// Whether the party is in the tent on SoutheastAngaraIslet or the hut on
// WestIndraIslet's pier, which this overlay also holds.
#define IN_ISLET_ROOMS()                                                       \
    (MainRoutineStateWork.next == SCENE_CHAMPA_ROOMS                           \
     && (MainRoutineStateWork.entrance                                         \
             == CHAMPA_ROOMS_FROM_SOUTHEAST_ANGARA_ISLET                       \
         || MainRoutineStateWork.entrance                                      \
                == CHAMPA_ROOMS_FROM_WEST_INDRA_ISLET))

// The islet rooms' one actor, in the hut on WestIndraIslet's pier.
typedef enum CHAMPA_ISLET_ACTOR_ID
{
    ACTOR_INDRA_NEIGHBOR = ACTOR_FIRST_PLACED
} CHAMPA_ISLET_ACTOR_ID;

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
    if (IN_ISLET_ROOMS())
        return ChampaRoomsIsletActorPlacements;
    return ChampaRoomsActorPlacements;
}

// Champa's shops, as mnShopRun numbers them.
enum
{
    SHOP_CHAMPA = 25
};

// Champa's inn, as mnInnCheckIn numbers the inns.
enum
{
    CHAMPA_INN = 10
};

// Talking to the artifact merchant across his counter opens his shop.
void scChampaRoomsTalkToArtifactMerchant(Sint32 actorId)
{
    mnShopRun(SHOP_CHAMPA, actorId);
}

// Talking to the innkeeper across his counter opens the inn.
void scChampaRoomsTalkToInnkeeper(Sint32 actorId)
{
    mnInnCheckIn(CHAMPA_INN, actorId);
}

const CUE *scGetCues(void)
{
    if (IN_ISLET_ROOMS())
        return ChampaRoomsIsletCues;
    if (syGameFlagGet(FLAG_BRIGGS_SAILED_FROM_ALHAFRA))
        return ChampaRoomsCuesOnceBriggsSailed;
    return ChampaRoomsCues;
}

Sint32 scInit(void)
{
    Sint32 *effect = &FieldStateWork->transition;
#if !REVISED_ENTRANCE_TRANSITIONS
    Sint32 value = SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_SHAPE);
#else
    Sint32 value =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_LEADER);
#endif

    *effect = value;
    if (IN_ISLET_ROOMS())
        scFadeInAndClearFlag();
    return 0;
}

Sint32 scPrepareMap(void)
{
    return 0;
}

#include "shared/scene_fade_in_and_clear_flag.c"
#include "text/msg_ids.h"

SCENE_ENTRANCE SceneEntrances[] = {
    {0, CONDITION_ALWAYS, 172, 0, 149, FACING_SOUTH, 0, -1, -1, -1, -1, 0},
    {CHAMPA_ROOMS_FROM_SOUTHEAST_ANGARA_ISLET,
     CONDITION_ALWAYS, 416,
     0, 664,
     FACING_NORTH, 0,
     288, 536,
     528, 696,
     0},
    {CHAMPA_ROOMS_FROM_WEST_INDRA_ISLET,
     CONDITION_ALWAYS, 608,
     0, 664,
     FACING_NORTH, 0,
     488, 528,
     728, 704,
     0},
    {SCENE_TABLE_END},
};

Uint32 SceneExits[] = {
    SCENE_EXITS(ChampaRooms),
    SCENE_EXIT_UNLESS(CHAMPA_ROOMS_TO_CHAMPA_SOUTHWEST_A,
                      Champa,
                      CHAMPA_FROM_CHAMPA_ROOMS_SOUTHWEST_A,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(CHAMPA_ROOMS_TO_CHAMPA_SOUTHWEST_B,
                      Champa,
                      CHAMPA_FROM_CHAMPA_ROOMS_SOUTHWEST_B,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(CHAMPA_ROOMS_TO_CHAMPA_NORTH,
                      Champa,
                      CHAMPA_FROM_CHAMPA_ROOMS_NORTH,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(CHAMPA_ROOMS_TO_CHAMPA_WEST,
                      Champa,
                      CHAMPA_FROM_CHAMPA_ROOMS_WEST,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(CHAMPA_ROOMS_TO_CHAMPA_NORTHEAST,
                      Champa,
                      CHAMPA_FROM_CHAMPA_ROOMS_NORTHEAST,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(CHAMPA_ROOMS_TO_CHAMPA_EAST,
                      Champa,
                      CHAMPA_FROM_CHAMPA_ROOMS_EAST,
                      EXIT_FLAG_NONE),
    SCENE_EXIT(CHAMPA_ROOMS_TO_SOUTHEAST_ANGARA_ISLET,
               SoutheastAngaraIslet,
               SOUTHEAST_ANGARA_ISLET_FROM_CHAMPA_ROOMS),
    SCENE_EXIT(CHAMPA_ROOMS_TO_WEST_INDRA_ISLET,
               WestIndraIslet,
               WEST_INDRA_ISLET_FROM_CHAMPA_ROOMS),
    SCENE_EXITS_END,
};

ACTOR_PLACE ChampaRoomsActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_SUNSHINES_CHILD,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    128,
                    0,
                    72,
                    FACING_SOUTH,
                    TALK_FACING_PARTY,
                    0),
    ACTOR_PLACEMENT(SPRITE_WOMAN_IN_PURPLE_SKIRT,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    104,
                    0,
                    88,
                    FACING_EAST,
                    TALK_FACING_PARTY,
                    0),
    ACTOR_PLACEMENT(SPRITE_BOY_WITH_BLACK_HAIR,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_WANDER,
                    144,
                    0,
                    136,
                    FACING_SOUTH_SOUTHWEST,
                    TALK_FACING_PARTY_AND_BACK,
                    0),
    ACTOR_PLACEMENT(SPRITE_GIRL_WITH_TOPKNOT,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    104,
                    0,
                    104,
                    FACING_EAST,
                    TALK_FACING_PARTY,
                    0),
    ACTOR_PLACEMENT(SPRITE_BALD_MUSCULAR_MAN,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    304,
                    0,
                    72,
                    FACING_EAST,
                    TALK_FACING_PARTY_AND_BACK,
                    0),
    ACTOR_PLACEMENT(SPRITE_BALD_MUSCULAR_MAN,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    280,
                    0,
                    112,
                    FACING_NORTH_NORTHEAST,
                    TALK_FACING_PARTY_AND_BACK,
                    0),
    ACTOR_PLACEMENT(SPRITE_BALD_MUSCULAR_MAN,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    328,
                    0,
                    88,
                    FACING_WEST,
                    TALK_FACING_PARTY,
                    0),
    ACTOR_PLACEMENT(SPRITE_OLD_MAN_IN_GREY_ROBE,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_WANDER,
                    152,
                    0,
                    360,
                    FACING_SOUTH,
                    TALK_FACING_PARTY,
                    0),
    ACTOR_PLACEMENT(SPRITE_OLD_WOMAN_WITH_HEADBAND,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    104,
                    0,
                    336,
                    FACING_WEST,
                    TALK_FACING_PARTY_AND_BACK,
                    0),
    ACTOR_PLACEMENT(SPRITE_MAN_WITH_CURLY_HAIR,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_WANDER,
                    344,
                    0,
                    360,
                    FACING_NORTH,
                    TALK_FACING_PARTY,
                    0),
    ACTOR_PLACEMENT(SPRITE_WOMAN_IN_GREEN_SKIRT,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    296,
                    0,
                    336,
                    FACING_EAST,
                    TALK_FACING_PARTY_AND_BACK,
                    0),
    ACTOR_PLACEMENT(SPRITE_ARTIFACT_MERCHANT,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    208,
                    0,
                    592,
                    FACING_SOUTH_SOUTHWEST,
                    TALK_FACING_PARTY_AND_BACK,
                    0),
    ACTOR_PLACEMENT(SPRITE_MAN_WITH_CURLY_HAIR,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    112,
                    0,
                    584,
                    FACING_WEST,
                    TALK_FACING_PARTY_AND_BACK,
                    0),
    ACTOR_PLACEMENT(SPRITE_MAN_WITH_DARK_HAIR,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    600,
                    0,
                    80,
                    FACING_SOUTH_SOUTHWEST,
                    TALK_FACING_PARTY_AND_BACK,
                    0),
    ACTOR_PLACEMENT(SPRITE_WOMAN_IN_PINK_APRON,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    472,
                    0,
                    91,
                    FACING_WEST,
                    TALK_FACING_PARTY_AND_BACK,
                    0),
    {SCENE_TABLE_END},
};

ACTOR_PLACE ChampaRoomsIsletActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_WOMAN_WITH_AUBURN_HAIR,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_WANDER_NEAR,
                    608,
                    0,
                    612,
                    FACING_SOUTH,
                    TALK_FACING_PARTY,
                    0),
    {SCENE_TABLE_END},
};

CUE ChampaRoomsCues[] = {
    {CUE_EXIT,
     CHAMPA_ROOMS_TO_CHAMPA_SOUTHWEST_A, CONDITION_ALWAYS,
     CHAMPA_ROOMS_TO_CHAMPA_SOUTHWEST_A},
    {CUE_EXIT,
     CHAMPA_ROOMS_TO_CHAMPA_SOUTHWEST_B, CONDITION_ALWAYS,
     CHAMPA_ROOMS_TO_CHAMPA_SOUTHWEST_B},
    {CUE_EXIT,
     CHAMPA_ROOMS_TO_CHAMPA_NORTH, CONDITION_ALWAYS,
     CHAMPA_ROOMS_TO_CHAMPA_NORTH},
    {CUE_EXIT,
     CHAMPA_ROOMS_TO_CHAMPA_WEST, CONDITION_ALWAYS,
     CHAMPA_ROOMS_TO_CHAMPA_WEST},
    {CUE_EXIT,
     CHAMPA_ROOMS_TO_CHAMPA_NORTHEAST, CONDITION_ALWAYS,
     CHAMPA_ROOMS_TO_CHAMPA_NORTHEAST},
    {CUE_EXIT,
     CHAMPA_ROOMS_TO_CHAMPA_EAST, CONDITION_ALWAYS,
     CHAMPA_ROOMS_TO_CHAMPA_EAST},
    {CUE_TALK, ACTOR_RAFT_FISHERMAN, CONDITION_ALWAYS, MSGNO(MsgThereSNot)},
    {CUE_TALK,
     ACTOR_RAFT_DWELLER, CONDITION_ALWAYS,
     MSGNO(MsgEveryoneInChampa)},
    {CUE_TALK,
     ACTOR_FISHERMANS_CHILD, CONDITION_ALWAYS,
     MSGNO(MsgWhenMyFather)},
    {TALK_CUE_FACING(FACING_WEST),
     ACTOR_FISHERMANS_YOUNGER_CHILD, CONDITION_ALWAYS,
     MSGNO(MsgMyDadWent)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_RAFT_FISHERMAN, CONDITION_ALWAYS,
     MSGNO(MsgTheseRaftsAre)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_RAFT_DWELLER, CONDITION_ALWAYS,
     MSGNO(MsgIfDadHadn)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_FISHERMANS_CHILD, CONDITION_ALWAYS,
     MSGNO(MsgIHopeDad)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_FISHERMANS_YOUNGER_CHILD, CONDITION_ALWAYS,
     MSGNO(MsgFatherWorriesSo)},
    {CUE_TALK, ACTOR_WAVE_SURVIVOR, CONDITION_ALWAYS, MSGNO(MsgTheTidalWave)},
    {CUE_TALK,
     ACTOR_SEA_OF_TIME_SAILOR, CONDITION_ALWAYS,
     MSGNO(MsgItLookedTo)},
    {CUE_TALK,
     ACTOR_SAILOR_NOT_LIKING_THE_CAVES, CONDITION_ALWAYS,
     MSGNO(MsgMostOfThe)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_WAVE_SURVIVOR, CONDITION_ALWAYS,
     MSGNO(MsgTheFishAre)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_SEA_OF_TIME_SAILOR, CONDITION_ALWAYS,
     MSGNO(MsgSomethingMustHave)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_SAILOR_NOT_LIKING_THE_CAVES, CONDITION_ALWAYS,
     MSGNO(MsgYouHaveTo)},
    {CUE_TALK,
     ACTOR_ELDER_SEEKING_A_CHIEF, CONDITION_ALWAYS,
     MSGNO(MsgWeVeSeen)},
    {CUE_TALK, ACTOR_ELDER, CONDITION_ALWAYS, MSGNO(MsgAGroupOf)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_ELDER_SEEKING_A_CHIEF, CONDITION_ALWAYS,
     MSGNO(MsgMoreVisitorsMeans)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_ELDER, CONDITION_ALWAYS,
     MSGNO(MsgNowThatI)},
    {CUE_TALK,
     ACTOR_MAN_ON_THE_WARMER_OCEAN, CONDITION_ALWAYS,
     MSGNO(MsgTheOceanHas)},
    {CUE_TALK,
     ACTOR_WOMAN_ON_TIDAL_WAVE_RUMORS, CONDITION_ALWAYS,
     MSGNO(MsgIVeHeardRumors)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_MAN_ON_THE_WARMER_OCEAN, CONDITION_ALWAYS,
     MSGNO(MsgWeChampaRely)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_WOMAN_ON_TIDAL_WAVE_RUMORS, CONDITION_ALWAYS,
     MSGNO(MsgAllTheSailors)},
    {TALK_CUE_FACING(FACING_NORTH),
     ACTOR_ARTIFACT_MERCHANT, CONDITION_ALWAYS,
     SCRIPT_REF(scChampaRoomsTalkToArtifactMerchant)},
    {CUE_TALK, ACTOR_ARTIFACT_MERCHANT, CONDITION_ALWAYS, MSGNO(MsgIHaveSome)},
    {CUE_TALK,
     ACTOR_MAN_ON_THE_ANKOHL_RUINS, CONDITION_ALWAYS,
     MSGNO(MsgIfYouGo)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_ARTIFACT_MERCHANT, CONDITION_ALWAYS,
     MSGNO(MsgOurProductsCost)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_MAN_ON_THE_ANKOHL_RUINS, CONDITION_ALWAYS,
     MSGNO(MsgTheStuffIn)},
    {TALK_CUE_FACING(FACING_NORTH),
     ACTOR_INNKEEPER, CONDITION_ALWAYS,
     SCRIPT_REF(scChampaRoomsTalkToInnkeeper)},
    {CUE_TALK, ACTOR_INNKEEPER, CONDITION_ALWAYS, MSGNO(MsgListenIfYou)},
    {CUE_TALK,
     ACTOR_WOMAN_ON_TRADE_WITH_THE_EAST, CONDITION_ALWAYS,
     MSGNO(MsgWeUsedTo)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_INNKEEPER, CONDITION_ALWAYS,
     MSGNO(MsgItSA)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_WOMAN_ON_TRADE_WITH_THE_EAST, CONDITION_ALWAYS,
     MSGNO(MsgWatchingOurCatches)},
    {CUE_TABLE_END},
};

CUE ChampaRoomsCuesOnceBriggsSailed[] = {
    {CUE_EXIT,
     CHAMPA_ROOMS_TO_CHAMPA_SOUTHWEST_A, CONDITION_ALWAYS,
     CHAMPA_ROOMS_TO_CHAMPA_SOUTHWEST_A},
    {CUE_EXIT,
     CHAMPA_ROOMS_TO_CHAMPA_SOUTHWEST_B, CONDITION_ALWAYS,
     CHAMPA_ROOMS_TO_CHAMPA_SOUTHWEST_B},
    {CUE_EXIT,
     CHAMPA_ROOMS_TO_CHAMPA_NORTH, CONDITION_ALWAYS,
     CHAMPA_ROOMS_TO_CHAMPA_NORTH},
    {CUE_EXIT,
     CHAMPA_ROOMS_TO_CHAMPA_WEST, CONDITION_ALWAYS,
     CHAMPA_ROOMS_TO_CHAMPA_WEST},
    {CUE_EXIT,
     CHAMPA_ROOMS_TO_CHAMPA_NORTHEAST, CONDITION_ALWAYS,
     CHAMPA_ROOMS_TO_CHAMPA_NORTHEAST},
    {CUE_EXIT,
     CHAMPA_ROOMS_TO_CHAMPA_EAST, CONDITION_ALWAYS,
     CHAMPA_ROOMS_TO_CHAMPA_EAST},
    {CUE_TALK, ACTOR_RAFT_FISHERMAN, CONDITION_ALWAYS, MSGNO(MsgWeDonT)},
    {CUE_TALK, ACTOR_RAFT_DWELLER, CONDITION_ALWAYS, MSGNO(MsgItSTrue)},
    {CUE_TALK,
     ACTOR_FISHERMANS_CHILD, CONDITION_ALWAYS,
     MSGNO(MsgFatherSActing)},
    {TALK_CUE_FACING(FACING_WEST),
     ACTOR_FISHERMANS_YOUNGER_CHILD, CONDITION_ALWAYS,
     MSGNO(MsgWhenBriggsReturned)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_RAFT_FISHERMAN, CONDITION_ALWAYS,
     MSGNO(MsgIDRather)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_RAFT_DWELLER, CONDITION_ALWAYS,
     MSGNO(MsgBriggsIsA)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_FISHERMANS_CHILD, CONDITION_ALWAYS,
     MSGNO(MsgIfFatherSits)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_FISHERMANS_YOUNGER_CHILD, CONDITION_ALWAYS,
     MSGNO(MsgQuittingTheirJobs)},
    {CUE_TALK, ACTOR_WAVE_SURVIVOR, CONDITION_ALWAYS, MSGNO(MsgIHearThat)},
    {CUE_TALK, ACTOR_SEA_OF_TIME_SAILOR, CONDITION_ALWAYS, MSGNO(MsgWhileIM)},
    {CUE_TALK,
     ACTOR_SAILOR_NOT_LIKING_THE_CAVES, CONDITION_ALWAYS,
     MSGNO(MsgBriggsReallySaved)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_WAVE_SURVIVOR, CONDITION_ALWAYS,
     MSGNO(MsgTheNerveOf)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_SEA_OF_TIME_SAILOR, CONDITION_ALWAYS,
     MSGNO(MsgIShouldJust)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_SAILOR_NOT_LIKING_THE_CAVES, CONDITION_ALWAYS,
     MSGNO(MsgIRefuseTo)},
    {CUE_TALK,
     ACTOR_ELDER_SEEKING_A_CHIEF, CONDITION_ALWAYS,
     MSGNO(MsgIVeBeenWondering)},
    {CUE_TALK, ACTOR_ELDER, CONDITION_ALWAYS, MSGNO(MsgWeVillageElders)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_ELDER_SEEKING_A_CHIEF, CONDITION_ALWAYS,
     MSGNO(MsgANewImage)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_ELDER, CONDITION_ALWAYS,
     MSGNO(MsgObservingBriggsRecently)},
    {CUE_TALK,
     ACTOR_MAN_ON_THE_WARMER_OCEAN, CONDITION_ALWAYS,
     MSGNO(MsgItSeemsThe)},
    {CUE_TALK,
     ACTOR_WOMAN_ON_TIDAL_WAVE_RUMORS, CONDITION_ALWAYS,
     MSGNO(MsgIForOne)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_MAN_ON_THE_WARMER_OCEAN, CONDITION_ALWAYS,
     MSGNO(MsgSureBriggsSaved)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_WOMAN_ON_TIDAL_WAVE_RUMORS, CONDITION_ALWAYS,
     MSGNO(MsgSupportingAnEntire)},
    {TALK_CUE_FACING(FACING_NORTH),
     ACTOR_ARTIFACT_MERCHANT, CONDITION_ALWAYS,
     SCRIPT_REF(scChampaRoomsTalkToArtifactMerchant)},
    {CUE_TALK,
     ACTOR_ARTIFACT_MERCHANT, CONDITION_ALWAYS,
     MSGNO(MsgTheJewelsBriggs)},
    {CUE_TALK,
     ACTOR_MAN_ON_THE_ANKOHL_RUINS, CONDITION_ALWAYS,
     MSGNO(MsgThanksToBriggs)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_ARTIFACT_MERCHANT, CONDITION_ALWAYS,
     MSGNO(MsgBriggsSMen)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_MAN_ON_THE_ANKOHL_RUINS, CONDITION_ALWAYS,
     MSGNO(MsgNowSThe)},
    {TALK_CUE_FACING(FACING_NORTH),
     ACTOR_INNKEEPER, CONDITION_ALWAYS,
     SCRIPT_REF(scChampaRoomsTalkToInnkeeper)},
    {CUE_TALK, ACTOR_INNKEEPER, CONDITION_ALWAYS, MSGNO(MsgWeStillHaven)},
    {CUE_TALK,
     ACTOR_WOMAN_ON_TRADE_WITH_THE_EAST, CONDITION_ALWAYS,
     MSGNO(MsgItSNice)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_INNKEEPER, CONDITION_ALWAYS,
     MSGNO(MsgMostPeopleHere)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_WOMAN_ON_TRADE_WITH_THE_EAST, CONDITION_ALWAYS,
     MSGNO(MsgTheOnlyWay)},
    {CUE_TABLE_END},
};

CUE ChampaRoomsIsletCues[] = {
    {CUE_EXIT,
     CHAMPA_ROOMS_TO_SOUTHEAST_ANGARA_ISLET, CONDITION_ALWAYS,
     CHAMPA_ROOMS_TO_SOUTHEAST_ANGARA_ISLET},
    {CUE_EXIT,
     CHAMPA_ROOMS_TO_WEST_INDRA_ISLET, CONDITION_ALWAYS,
     CHAMPA_ROOMS_TO_WEST_INDRA_ISLET},
    {CUE_TALK, ACTOR_INDRA_NEIGHBOR, CONDITION_ALWAYS, MSGNO(MsgDidYouKnow)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_INDRA_NEIGHBOR, CONDITION_ALWAYS,
     MSGNO(MsgIMSoGrateful)},
    {CUE_TABLE_END},
};
