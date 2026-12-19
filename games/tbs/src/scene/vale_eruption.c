// Vale (SceneIdValeEruption) while Mt. Aleph erupts is the ground before the
// sanctum's door, where the villagers wait for Isaac and Garet.
//
// It stands on the village's own layout (SceneIdVale's).
//
// The scene falls between Sol Sanctum's eruption (sol_sanctum_eruption.c),
// where Jenna and Kraden are carried off, and the party's journey. The path
// down the mountain leads here, by VALE_ERUPTION_FROM_SOL_ENTRANCE
// (sol_sanctum_entrance.c's SOL_ENTRANCE_VALE after the eruption).
//
// Gathered before the sanctum are the Great Healer, Garet's grandfather the
// mayor, Isaac's mother Dora, Garet's sister and brother, and the guard who saw
// the two hanging around on his watch.
//
// The scene has no cues. scInit plays the whole script on arrival by
// VALE_ERUPTION_FROM_SOL_ENTRANCE (scValeEruptionReturnFromMtAleph).
//
// - The ground shakes, and the villagers wonder where the two are.
// - Isaac and Garet come down the path and are called over.
// - Dora's question about Jenna and Kraden is answered the same way whatever
//   Isaac replies.
// - The Great Healer then opens the sanctum's door (fdMapGridAnimateMetatiles)
//   and leads everyone in.
// - The scene's one exit takes the party into the Vale Sanctum
//   (SANCTUM_FROM_VALE_ERUPTION), where the Great Healer passes on the Wise
//   One's quest (scSanctumAskToAcceptQuest, sanctum.c).
//
// The tremors are fdMapGridSetShake calls. Each comes with a flash
// (fdWeatherLastLightning) and SE_CRASH, over a burst of red flashes on the
// dimmed colours (fdWeatherStartLightningFlash).
//
// The scene sets FLAG_VALE_RETURNED_FROM_MT_ALEPH but never reads it. Sol
// Sanctum's entrance scene does (sol_sanctum_entrance.c).

#include "flags.h"
#include "sounds.h"
#include "field/actor_script.h"
#include "field/script.h"
#include "graphics/palette_buffers.h"
#include "scene/exits/sanctum.h"
#include "scene/exits/sol_sanctum.h"
#include "text/msg_ids.h"

static Sint32         ValeEruptionLeaderWalksDown[];
static Sint32         ValeEruptionGaretWalksDown[];
static Sint32         ValeEruptionEnterSanctum[];
static SCENE_ENTRANCE ValeEruptionEntrances[];
static Uint32         ValeEruptionExits[];
static ACTOR_PLACE    ValeEruptionActorPlacements[];
static CUE            ValeEruptionCues[];
static Uint16         ValeEruptionSanctumDoorOpens[];

// The placed actors, numbered in the order of ValeEruptionActorPlacements.
// Garet's row places the party's Garet and takes no number.
typedef enum VALE_ERUPTION_ACTOR_ID
{
    ACTOR_GREAT_HEALER       = ACTOR_FIRST_PLACED,     // The Great Healer is a
                                                       // man with a white
                                                       // beard, in a tall hat
                                                       // and a long purple and
                                                       // blue robe. He has the
                                                       // sprite of sanctum.c's
                                                       // healer, and leads the
                                                       // villagers into the
                                                       // sanctum. "Come into
                                                       // the sanctum, both of
                                                       // you."
    ACTOR_GARETS_GRANDFATHER = ACTOR_FIRST_PLACED + 1, // Garet's grandfather is
                                                       // an old man with white
                                                       // hair and a cane. He is
                                                       // the mayor, whom the
                                                       // Great Healer calls
                                                       // Mayor in sanctum.c.
                                                       // "Oooh, my grandson!
                                                       // Will Garet be safe in
                                                       // this eruption?!?"
    ACTOR_DORA               = ACTOR_FIRST_PLACED + 2, // Isaac's mother, who is
                                                       // Dora in sanctum.c.
                                                       // "Isaac and Garet went
                                                       // to Mr. Kraden's
                                                       // house."
    ACTOR_GARETS_SISTER      = ACTOR_FIRST_PLACED + 3, // Garet's sister is a
                                                       // young woman with an
                                                       // orange ponytail, whom
                                                       // Garet calls Sis at the
                                                       // farewell
                                                       // (vale_plaza.c). She
                                                       // calls the mayor
                                                       // Grandpa, and
                                                       // ACTOR_GARETS_BROTHER
                                                       // calls her Sis.
                                                       // "Grandpa, we don't
                                                       // even know if he's up
                                                       // there!"
    ACTOR_GARETS_BROTHER     = ACTOR_FIRST_PLACED + 4, // Garet's brother is the
                                                       // small boy with orange
                                                       // hair of vale.c's
                                                       // ACTOR_GARETS_BROTHER.
                                                       // He says someone saw
                                                       // Garet climb, and is
                                                       // first to cry "Garet!"
    ACTOR_GUARD = ACTOR_FIRST_PLACED + 5, // The guard is the man with long
                                          // brown hair and a beard, in a long
                                          // robe, who guards Mt. Aleph in
                                          // vale.c
                                          // (ACTOR_MAN_GUARDING_MT_ALEPH).
                                          // "They were hanging around here
                                          // while I was on guard duty."
    // The first of the six villagers gathered behind them. They are a burly
    // grey-haired man, a bald muscular man, a woman in a green dress, a little
    // girl with pigtails, a young man with brown hair and a strongman.
    ACTOR_FIRST_VILLAGER = ACTOR_FIRST_PLACED + 6
} VALE_ERUPTION_ACTOR_ID;

static void           scValeEruptionReturnFromMtAleph(void);

// Returns where the party appears. VALE_ERUPTION_FROM_SOL_ENTRANCE is the path
// down from the mountain, Mt. Aleph.
const SCENE_ENTRANCE *scGetEntrances(void)
{
    return ValeEruptionEntrances;
}

const SCENE_REGION *scGetExitRegions(void)
{
    return NULL;
}

// Returns the one exit, VALE_ERUPTION_TO_SANCTUM into the Vale Sanctum
// (SANCTUM_FROM_VALE_ERUPTION), which scValeEruptionReturnFromMtAleph takes.
const Uint32 *scGetExits(void)
{
    return ValeEruptionExits;
}

// Returns Garet and the villagers gathered before the sanctum.
const ACTOR_PLACE *scGetActorPlacements(void)
{
    return ValeEruptionActorPlacements;
}

// The scene has no cues of its own, since everything happens on arrival.
const CUE *scGetCues(void)
{
    return ValeEruptionCues;
}

// Arriving in Vale during the eruption plays the return from the mountain, when
// the party comes by VALE_ERUPTION_FROM_SOL_ENTRANCE.
Sint32 scInit(void)
{
    if (MainRoutineStateWork.entrance == VALE_ERUPTION_FROM_SOL_ENTRANCE)
    {
        scValeEruptionReturnFromMtAleph();
    }
    return 0;
}

// In Vale during the eruption, the volcano shakes the ground before the sanctum
// while the villagers wonder where Isaac and Garet are.
static void scValeEruptionReturnFromMtAleph(void)
{
    FIELD_STATE  *state;
    const Sint32 *actionScript;

    fdScriptStart();
    fdActorSetAnimation(ACTOR_FIRST_VILLAGER, ANIM_STILL);
    fdActorSetAnimation(ACTOR_FIRST_VILLAGER + 1, ANIM_STILL);
    fdActorSetAnimation(ACTOR_FIRST_VILLAGER + 2, ANIM_STILL);
    fdActorSetAnimation(ACTOR_FIRST_VILLAGER + 3, ANIM_STILL);
    fdActorSetAnimation(ACTOR_FIRST_VILLAGER + 4, ANIM_STILL);
    fdActorSetAnimation(ACTOR_FIRST_VILLAGER + 5, ANIM_STILL);
    fdActorWalkToAndWait(ACTOR_GARETS_SISTER, 265, 487);
    fdActorFaceDirection(ACTOR_GARETS_SISTER, FACING_NORTHWEST, 0);
    fdActorWalkToAndWait(ACTOR_GARETS_BROTHER, 256, 500);
    fdActorFaceDirection(ACTOR_GARETS_BROTHER, FACING_NORTHWEST, 0);
    // A lightning flash, then the screen opens on the villagers below.
    fdWeatherStartLightningFlash(PALETTE_TINT_DIM, PALETTE_TINT_RED);
    fdWeatherLastLightning();
    slSynch(60);
    fdCameraMoveTo(256, CAMERA_KEEP, 612, 0);
    fdCameraWaitForArrival();
    fdMapGridCenterOnFollowedPoint();
    state                  = FieldStateWork;
    state->transition      = 0;
    state->transitionFrame = 32;
    fdScriptStartScreenTransition();

    // The camera pans up to the villagers as the ground shakes.
    fdCameraSetSpeed(0.8);
    fdCameraMoveTo(256, CAMERA_KEEP, 500, 1);
    fdScriptWait(20);
    fdMapGridSetShake(1, 2, 1);
    fdWeatherLastLightning();
    slSoundPlay(SE_CRASH);
    fdScriptWait(30);
    fdWeatherLastLightning();
    slSoundPlay(SE_CRASH);
    fdCameraWaitForArrival();
    fdMapGridSetShake(2, 3, 1);
    fdWeatherLastLightning();
    slSoundPlay(SE_CRASH);
    fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
    fdMapGridWaitForShakeToSettle();
    fdScriptWait(60);

    // The villagers worry about Isaac and Garet, last seen going to Kraden's
    // house.
    fdScriptSetMessageId(MsgValeMtAlephWasInactive);
    fdActorShowEmote(ACTOR_GREAT_HEALER, EMOTE_IN_FRONT | EMOTE_WINCE, 0);
    fdScriptWait(60);
    // "I thought Mt. Aleph was inactive..."
    fdScriptShowMessage(ACTOR_GREAT_HEALER, 0);
    fdActorFaceDirection(ACTOR_GARETS_GRANDFATHER, FACING_SOUTH_SOUTHWEST, 0);
    fdScriptWait(30);
    // The mayor: "Oooh, my grandson!"
    fdScriptShowMessage(ACTOR_GARETS_GRANDFATHER, 0);
    fdScriptWait(30);
    // Garet's sister doubts he is up there; her brother says someone saw him
    // climb.
    fdActorSetAnimationAndWait(ACTOR_GARETS_SISTER, ANIM_SHAKE_HEAD);
    // "Grandpa, we don't even know if he's up there!"
    fdScriptShowMessage(ACTOR_GARETS_SISTER, 0);
    fdActorFaceDirection(ACTOR_GARETS_GRANDFATHER, FACING_SOUTH_SOUTHEAST, 0);
    fdActorFaceActor(ACTOR_GARETS_BROTHER, ACTOR_GARETS_SISTER, 0);
    fdScriptWait(30);
    fdActorSetAnimationAndWait(ACTOR_GARETS_BROTHER, ANIM_SHAKE_HEAD);
    // "But, Sis, someone saw him and his friends climbing Mt. Aleph."
    fdScriptShowMessage(ACTOR_GARETS_BROTHER, 0);
    // The guard saw them hanging around; Dora says they went to Kraden's house,
    // and the mayor and Dora wonder what Alchemy has to do with the eruption.
    fdActorRunRepeatedMotion(ACTOR_GUARD, 1);
    // "They were hanging around here while I was on guard duty."
    fdScriptShowMessage(ACTOR_GUARD, 0);
    fdActorFaceActor(ACTOR_DORA, ACTOR_GUARD, 0);
    fdScriptWait(30);
    fdActorRunRepeatedMotion(ACTOR_DORA, 1);
    // "Isaac and Garet went to Mr. Kraden's house."
    fdScriptShowMessage(ACTOR_DORA, 0);
    fdActorFaceActor(ACTOR_GARETS_GRANDFATHER, ACTOR_DORA, 0);
    fdScriptWait(30);
    fdActorRunRepeatedMotion(ACTOR_GARETS_GRANDFATHER, 1);
    // "Didn't they say they were studying Alchemy?"
    fdScriptShowMessage(ACTOR_GARETS_GRANDFATHER, 0);
    fdActorFaceActor(ACTOR_DORA, ACTOR_GARETS_GRANDFATHER, 0);
    fdScriptWait(30);
    fdActorSetAnimationAndWait(ACTOR_DORA, ANIM_SHAKE_HEAD);
    // "Yes, they did...but... what does that have to do with the..."
    fdScriptShowMessage(ACTOR_DORA, 0);
    fdScriptWait(60);
    fdMapGridSetShake(2, 3, 1);
    fdWeatherLastLightning();
    slSoundPlay(SE_CRASH);
    fdScriptWait(60);
    fdActorTurnToFaceEachOther(ACTOR_GREAT_HEALER, ACTOR_GARETS_GRANDFATHER, 0);
    fdActorTurnToFaceEachOther(ACTOR_DORA, ACTOR_GARETS_SISTER, 0);
    fdActorTurnToFaceEachOther(ACTOR_GARETS_BROTHER, ACTOR_GUARD, 0);
    fdActorStartRepeatedMotion(ACTOR_GREAT_HEALER, 2);
    fdActorStartRepeatedMotion(ACTOR_GARETS_GRANDFATHER, 2);
    fdActorStartRepeatedMotion(ACTOR_DORA, 2);
    fdActorStartRepeatedMotion(ACTOR_GARETS_SISTER, 2);
    fdActorStartRepeatedMotion(ACTOR_GARETS_BROTHER, 2);
    fdActorStartRepeatedMotion(ACTOR_GUARD, 2);
    fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
    fdMapGridWaitForShakeToSettle();

    // Isaac and Garet come down the path, and Garet sees the villagers: "Uh-oh.
    // It's Grandpa and the others."
    fdActorSetSpeed(ACTOR_PARTY_LEADER, 0.5);
    fdActorSetSpeed(ACTOR_GARET, 0.5);
    fdActorSetPos(ACTOR_PARTY_LEADER, 120, 258);
    fdCameraSetSpeed(1.5);
    fdCameraMoveTo(112, CAMERA_KEEP, 320, 1);
    fdScriptWait(40);
    fdActorSetAnimation(ACTOR_PARTY_LEADER, ANIM_WALK);
    fdActorSetAnimation(ACTOR_GARET, ANIM_WALK);
    fdActorSetDestination(ACTOR_PARTY_LEADER, 120, 320);
    fdActorMoveToAndWait(ACTOR_GARET, 104, 320);
    fdActorSetAnimation(ACTOR_PARTY_LEADER, ANIM_STAND);
    fdActorSetAnimation(ACTOR_GARET, ANIM_STAND);
    fdCameraWaitForArrival();
    fdScriptWait(30);
    fdActorFaceDirection(ACTOR_GARET, FACING_SOUTH_SOUTHEAST, 0);
    fdActorShowEmote(ACTOR_GARET, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 0);
    fdScriptWait(50);
    fdActorSetSpeed(ACTOR_GARET, 1.5);
    fdActorSetAnimation(ACTOR_GARET, ANIM_WALK);
    fdActorMoveToAndWait(ACTOR_GARET, 105, 342);
    fdActorSetAnimation(ACTOR_GARET, ANIM_STAND);
    fdActorRunRepeatedMotion(ACTOR_GARET, 2);
    // "Uh-oh. It's Grandpa and the others."
    fdScriptShowMessage(ACTOR_GARET, 0);
    fdScriptWait(10);
    fdActorStartRepeatedMotion(ACTOR_PARTY_LEADER, 1);
    fdActorTurnToFaceEachOther(ACTOR_PARTY_LEADER, ACTOR_GARET, 0);
    fdScriptWait(20);

    // "What should we do, Isaac? Should we go back up?" Either way, the two
    // stay.
    fdScriptOpenMessage(ACTOR_GARET, 0);
    if (fdScriptAskYesNoWithActorAnimation(ACTOR_PARTY_LEADER, 0) == 0)
    {
        fdScriptWait(60);
        fdActorSetAnimation(ACTOR_PARTY_LEADER, ANIM_NOD);
        fdActorSetAnimation(ACTOR_GARET, ANIM_NOD);
        fdScriptWait(50);
        fdActorFaceDirection(ACTOR_PARTY_LEADER, FACING_NORTH, 0);
        fdActorSetAnimation(ACTOR_GARET, ANIM_WALK);
        fdActorSetSpeed(ACTOR_GARET, 1);
        fdActorMoveToAndWait(ACTOR_GARET, 103, 320);
        fdActorSetAnimation(ACTOR_GARET, ANIM_STAND);
    }
    else
    {
        fdScriptWait(60);
        fdActorSetAnimation(ACTOR_PARTY_LEADER, ANIM_NOD);
        fdActorSetAnimation(ACTOR_GARET, ANIM_NOD);
        fdScriptWait(50);
        fdActorFaceDirection(ACTOR_GARET, FACING_SOUTH_SOUTHEAST, 0);
        fdActorSetAnimation(ACTOR_PARTY_LEADER, ANIM_WALK);
        fdActorMoveToAndWait(ACTOR_PARTY_LEADER, 120, 340);
        fdActorSetAnimation(ACTOR_PARTY_LEADER, ANIM_STAND);
    }

    // Garet's brother spots them first, and the villagers turn to the path.
    // "Garet!"
    fdScriptShowMessage(ACTOR_GARETS_BROTHER, 0);
    fdActorSetAttachedEffect(ACTOR_GARET,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    fdActorRunRepeatedMotion(ACTOR_GARET, 2);
    fdScriptWait(40);
    fdActorFaceDirection(ACTOR_GARETS_GRANDFATHER, FACING_NORTHWEST, 0);
    fdActorFaceDirection(ACTOR_GARETS_SISTER, FACING_NORTHWEST, 0);
    fdActorFaceDirection(ACTOR_DORA, FACING_NORTHWEST, 0);
    fdActorFaceDirection(ACTOR_GARETS_BROTHER, FACING_NORTHWEST, 0);
    fdActorFaceDirection(ACTOR_GUARD, FACING_NORTHWEST, 0);
    // The camera flies to Dora and the Great Healer.
    fdCameraSetSpeed(3);
    fdCameraMoveToActorById(ACTOR_DORA, 1);
    fdCameraWaitForArrival();
    fdScriptWait(50);
    fdActorRunRepeatedMotion(ACTOR_DORA, 2);
    // "Isaac!"
    fdScriptShowMessage(ACTOR_DORA, 0);
    fdScriptWait(30);
    fdActorRunRepeatedMotion(ACTOR_GREAT_HEALER, 1);
    // "You're safe!"
    fdScriptShowMessage(ACTOR_GREAT_HEALER, 0);
    fdScriptWait(40);
    fdActorRunRepeatedMotion(ACTOR_GARETS_GRANDFATHER, 1);
    // "Come over here, both of you!"
    fdScriptShowMessage(ACTOR_GARETS_GRANDFATHER, 0);
    fdScriptWait(40);
    fdActorFaceDirection(ACTOR_PARTY_LEADER, FACING_SOUTH_SOUTHEAST, 0);
    fdActorFaceDirection(ACTOR_GARET, FACING_SOUTH_SOUTHEAST, 0);
    fdCameraMoveTo(112, CAMERA_KEEP, 320, 1);
    fdCameraWaitForArrival();
    fdActorStartRepeatedMotion(ACTOR_PARTY_LEADER, 2);
    fdActorStartRepeatedMotion(ACTOR_GARET, 2);
    fdActorWaitForScriptEndById(ACTOR_GARET);
    fdScriptWait(50);
    fdActorSetAnimation(ACTOR_PARTY_LEADER, ANIM_NOD);
    fdActorSetAnimation(ACTOR_GARET, ANIM_NOD);
    fdActorWaitForScriptEndById(ACTOR_GARET);
    fdScriptWait(60);

    // The two walk down to the villagers.
    fdCameraSetSpeed(1);
    fdCameraMoveTo(214, CAMERA_KEEP, 472, 1);
    fdActorSetSpeed(ACTOR_PARTY_LEADER, 1);
    fdActorSetSpeed(ACTOR_GARET, 1);
    fdActorSetScript(ACTOR_PARTY_LEADER, ValeEruptionLeaderWalksDown);
    fdScriptWait(30);
    fdActorSetScript(ACTOR_GARET, ValeEruptionGaretWalksDown);
    fdActorWaitForScriptEndById(ACTOR_GARET);
    fdActorFaceDirection(ACTOR_PARTY_LEADER, FACING_EAST, 0);
    fdActorFaceDirection(ACTOR_GARET, FACING_EAST, 0);
    fdCameraWaitForArrival();
    fdActorFaceDirection(ACTOR_GARETS_GRANDFATHER, FACING_WEST, 0);
    fdActorSetSpeed(ACTOR_GREAT_HEALER, 0.8);
    fdActorSetAnimation(ACTOR_GREAT_HEALER, ANIM_WALK);
    fdActorMoveToAndWait(ACTOR_GREAT_HEALER, 265, 455);
    fdActorMoveToAndWait(ACTOR_GREAT_HEALER, 246, 455);
    fdActorSetAnimation(ACTOR_GREAT_HEALER, ANIM_STAND);
    fdScriptWait(30);

    fdActorRunRepeatedMotion(ACTOR_GARETS_GRANDFATHER, 1);
    // "Where have you been?"
    fdScriptShowMessage(ACTOR_GARETS_GRANDFATHER, 0);
    fdActorShowEmote(ACTOR_PARTY_LEADER, EMOTE_IN_FRONT | EMOTE_WINCE, 0);
    fdScriptWait(50);
    fdActorShowEmote(ACTOR_GARET, EMOTE_IN_FRONT | EMOTE_WINCE, 0);
    fdScriptWait(50);
    fdActorRunRepeatedMotion(ACTOR_GREAT_HEALER, 1);
    // "What happened?"
    fdScriptShowMessage(ACTOR_GREAT_HEALER, 0);
    fdScriptWait(40);
    // The two look at each other and shake their heads.
    fdActorTurnToFaceEachOther(ACTOR_PARTY_LEADER, ACTOR_GARET, 0);
    fdScriptWait(50);
    fdActorFaceDirection(ACTOR_PARTY_LEADER, FACING_EAST, 0);
    fdActorFaceDirection(ACTOR_GARET, FACING_EAST, 0);
    fdScriptWait(20);
    fdActorSetAnimation(ACTOR_PARTY_LEADER, ANIM_SHAKE_HEAD);
    fdActorSetAnimationAndWait(ACTOR_GARET, ANIM_SHAKE_HEAD);
    fdScriptWait(40);
    // Dora notices who is missing.
    fdActorShowEmote(ACTOR_DORA, EMOTE_IN_FRONT | EMOTE_WINCE, 0);
    fdScriptWait(50);
    fdActorFaceDirection(ACTOR_GARET, FACING_SOUTH_SOUTHEAST, 0);
    fdScriptWait(10);

    // "Weren't Jenna and Kraden with you?" Yes: "They were taken away? By
    // whom?"; no: "What do you mean, they were taken away?"
    fdScriptOpenMessage(ACTOR_DORA, 0);
    if (fdScriptAskYesNoWithActorAnimation(ACTOR_PARTY_LEADER, 0) == 0)
    {
        // The mayor answers either reply; the other reply is skipped.
        fdScriptWait(40);
        fdActorTurnToFaceEachOther(
            ACTOR_GREAT_HEALER, ACTOR_GARETS_GRANDFATHER, 0);
        fdScriptWait(50);
        fdActorFaceDirection(ACTOR_GREAT_HEALER, FACING_WEST, 0);
        fdActorFaceDirection(ACTOR_GARETS_GRANDFATHER, FACING_WEST, 0);
        fdScriptWait(40);
        fdActorRunRepeatedMotion(ACTOR_GARETS_GRANDFATHER, 1);
        // "They were taken away? By whom?"
        fdScriptShowMessage(ACTOR_GARETS_GRANDFATHER, 0);
        fdScriptSkipMessages(1);
    }
    else
    {
        fdScriptWait(40);
        fdActorTurnToFaceEachOther(
            ACTOR_GREAT_HEALER, ACTOR_GARETS_GRANDFATHER, 0);
        fdScriptWait(50);
        fdActorFaceDirection(ACTOR_GREAT_HEALER, FACING_WEST, 0);
        fdActorFaceDirection(ACTOR_GARETS_GRANDFATHER, FACING_WEST, 0);
        fdScriptWait(40);
        fdActorRunRepeatedMotion(ACTOR_GARETS_GRANDFATHER, 1);
        fdScriptSkipMessages(1);
        // "What do you mean, they were taken away?"
        fdScriptShowMessage(ACTOR_GARETS_GRANDFATHER, 0);
    }
    fdScriptWait(30);
    // Garet starts to tell, and both shake their heads again.
    fdActorFaceDirection(ACTOR_GARET, FACING_EAST, 0);
    fdScriptWait(30);
    fdActorStartRepeatedMotion(ACTOR_PARTY_LEADER, 2);
    fdActorRunRepeatedMotion(ACTOR_GARET, 2);
    fdScriptWait(40);
    fdActorSetAnimation(ACTOR_PARTY_LEADER, ANIM_SHAKE_HEAD);
    fdActorSetAnimationAndWait(ACTOR_GARET, ANIM_SHAKE_HEAD);
    fdScriptWait(60);

    // The Great Healer sends the two into the sanctum to tell what happened.
    fdActorRunRepeatedMotion(ACTOR_GREAT_HEALER, 1);
    // "This is all very complicated."
    fdScriptShowMessage(ACTOR_GREAT_HEALER, 0);
    fdActorFaceActor(ACTOR_GREAT_HEALER, ACTOR_GARETS_GRANDFATHER, 0);
    fdScriptWait(30);
    fdActorRunRepeatedMotion(ACTOR_GREAT_HEALER, 1);
    fdScriptWait(30);
    fdActorSetAnimationAndWait(ACTOR_GREAT_HEALER, ANIM_NOD);
    fdScriptWait(30);
    // "We'll need you to tell us exactly what happened on the mountain."
    fdScriptShowMessage(ACTOR_GREAT_HEALER, 0);
    fdScriptWait(20);
    // The mayor agrees with a nod; the Great Healer sends them inside.
    fdActorRunRepeatedMotion(ACTOR_GARETS_GRANDFATHER, 1);
    fdActorFaceDirection(ACTOR_GARETS_GRANDFATHER, FACING_NORTH_NORTHWEST, 0);
    fdScriptWait(30);
    fdActorSetAnimationAndWait(ACTOR_GARETS_GRANDFATHER, ANIM_NOD);
    fdScriptWait(50);
    fdActorFaceDirection(ACTOR_GREAT_HEALER, FACING_WEST, 0);
    fdScriptWait(20);
    fdActorRunRepeatedMotion(ACTOR_GREAT_HEALER, 1);
    // "Come into the sanctum, both of you."
    fdScriptShowMessage(ACTOR_GREAT_HEALER, 0);
    fdScriptWait(40);
    fdActorTurnToFaceEachOther(ACTOR_GREAT_HEALER, ACTOR_GARETS_GRANDFATHER, 0);
    fdScriptWait(40);
    fdActorSetAnimation(ACTOR_GREAT_HEALER, ANIM_NOD);
    fdActorSetAnimationAndWait(ACTOR_GARETS_GRANDFATHER, ANIM_NOD);
    fdScriptWait(30);

    // The sanctum's door opens and everyone files inside.
    fdActorWalkToAndWait(ACTOR_GREAT_HEALER, 255, 445);
    fdScriptWait(40);
    fdMapGridAnimateMetatiles(ValeEruptionSanctumDoorOpens, 45, 11);
    slSoundPlay(SE_THUMP);
    fdScriptWait(30);
    fdActorWalkTo(ACTOR_GREAT_HEALER, 255, 390);
    fdScriptWait(20);
    fdActorSetSpeed(ACTOR_GARETS_GRANDFATHER, 0.8);
    fdActorSetSpeed(ACTOR_DORA, 0.8);
    fdActorWalkTo(ACTOR_GARETS_GRANDFATHER, 255, 390);
    fdActorWalkToAndWait(ACTOR_DORA, 255, 460);
    fdActorFaceDirection(ACTOR_DORA, FACING_WEST, 0);
    fdScriptWait(40);
    fdActorSetAnimationAndWait(ACTOR_DORA, ANIM_NOD);
    fdScriptWait(30);
    fdActorStartRepeatedMotion(ACTOR_PARTY_LEADER, 1);
    fdActorRunRepeatedMotion(ACTOR_GARET, 1);
    fdScriptWait(40);
    fdActorWalkTo(ACTOR_DORA, 255, 390);
    actionScript = ValeEruptionEnterSanctum;
    fdActorSetScript(ACTOR_PARTY_LEADER, actionScript);
    fdScriptWait(40);
    fdActorSetScript(ACTOR_GARET, actionScript);
    fdActorWaitForScriptEndById(ACTOR_GARET);
    fdActorShowEmote(ACTOR_GARETS_SISTER, EMOTE_IN_FRONT | EMOTE_WINCE, 0);
    fdActorShowEmote(ACTOR_GARETS_BROTHER, EMOTE_IN_FRONT | EMOTE_WINCE, 0);
    fdScriptWait(40);
    fdMapGridSetShake(2, 3, 1);
    fdWeatherLastLightning();
    slSoundPlay(SE_CRASH);
    fdScriptWait(30);
    state                  = FieldStateWork;
    state->transition      = 0;
    state->transitionFrame = 64;
    fdScriptFinishScreenTransition();
    fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
    fdMapGridWaitForShakeToSettle();
    gmFlagClear(FLAG_SHOW_AREA_NAME);
    gmFlagSet(FLAG_VALE_RETURNED_FROM_MT_ALEPH);
    slImportScriptSetExitRequest(VALE_ERUPTION_TO_SANCTUM);
    fdScriptEnd();
}

// Isaac walks down from the path to the villagers before the sanctum.
static Sint32 ValeEruptionLeaderWalksDown[] = {
    SC_ANIMATION(ANIM_WALK),
    SC_MOVE(128, 0, 378),
    SC_SYNC,
    SC_MOVE(203, 0, 378),
    SC_SYNC,
    SC_MOVE(212, 0, 472),
    SC_SYNC,
    SC_MOVE(214, 0, 472),
    SC_SYNC,
    SC_ANIMATION(ANIM_STAND),
    SC_END,
};

// Garet follows him, stopping a little above.
static Sint32 ValeEruptionGaretWalksDown[] = {
    SC_ANIMATION(ANIM_WALK),
    SC_MOVE(128, 0, 378),
    SC_SYNC,
    SC_MOVE(203, 0, 378),
    SC_SYNC,
    SC_MOVE(214, 0, 455),
    SC_SYNC,
    SC_ANIMATION(ANIM_STAND),
    SC_END,
};

// Isaac, then Garet, walk through the sanctum's door.
static Sint32 ValeEruptionEnterSanctum[] = {
    SC_ANIMATION(ANIM_WALK),
    SC_MOVE(255, 0, 452),
    SC_SYNC,
    SC_MOVE(255, 0, 390),
    SC_SYNC,
    SC_ANIMATION(ANIM_STAND),
    SC_END,
};

static SCENE_ENTRANCE ValeEruptionEntrances[] = {
    {ENTRANCE_DEFAULT,
     CONDITION_ALWAYS, 110,
     0, 270,
     FACING_SOUTH, 0,
     -1,
     -1,
     -1,
     -1,
     0},
    {VALE_ERUPTION_FROM_SOL_ENTRANCE,
     CONDITION_ALWAYS, 103,
     0, 284,
     FACING_SOUTH, 0,
     -1,
     -1,
     -1,
     -1,
     0},
    {SCENE_TABLE_END},
};

static Uint32 ValeEruptionExits[] = {
    SCENE_EXITS(ValeEruption),
    SCENE_EXIT(VALE_ERUPTION_TO_SANCTUM, Sanctum, SANCTUM_FROM_VALE_ERUPTION),
    SCENE_EXITS_END,
};

// clang-format off
static ACTOR_PLACE ValeEruptionActorPlacements[] = {
    ACTOR_PLACEMENT(ACTOR_GARET, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        104, 0, 258, FACING_SOUTH, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_MAN_IN_TALL_HAT, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        265, 0, 468, FACING_NORTHWEST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_OLD_MAN_WITH_WHITE_HAIR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        246, 0, 468, FACING_NORTHWEST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_DORA, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        246, 0, 487, FACING_NORTHWEST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_WOMAN_WITH_ORANGE_PONYTAIL, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        265, 0, 477, FACING_NORTHWEST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_BOY_WITH_ORANGE_HAIR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        256, 0, 490, FACING_NORTHWEST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_BEARDED_MAN_IN_LONG_ROBE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        265, 0, 523, FACING_NORTHWEST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_BURLY_MAN_WITH_GREY_HAIR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        245, 0, 532, FACING_NORTHWEST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_BALD_MUSCULAR_MAN, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        256, 0, 543, FACING_NORTHWEST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_WOMAN_IN_GREEN_DRESS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        283, 0, 536, FACING_NORTHWEST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_GIRL_WITH_PIGTAILS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        235, 0, 552, FACING_NORTHWEST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_YOUNG_MAN_WITH_BROWN_HAIR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        265, 0, 561, FACING_NORTHWEST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_STRONGMAN, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        247, 0, 573, FACING_NORTHWEST, TALK_FACING_PARTY, 0),
    { SCENE_TABLE_END },
};
// clang-format on

static CUE ValeEruptionCues[] = {
    {CUE_TABLE_END},
};

// The sanctum's door, two metatiles wide, opening in two steps.
static Uint16 ValeEruptionSanctumDoorOpens[] = {
    MAP_EDIT_STEP_ROW(0, 98, 2, 2, 2),
    MAP_EDIT_STEP_ROW(2, 98, 2, 2, 2),
    MAP_EDIT_STEPS_END,
};
