// Elemental Star Room (SceneIdSolSanctumEruption), the chamber of
// SceneIdSolSanctumElementalStarRoom (sol_sanctum_elemental_star_room.c) as it
// collapses once the Mars Star is taken.
//
// The scene is one script, with no cues of its own. scInit plays it on arrival
// at SOL_SANCTUM_ERUPTION_FROM_SOL_SANCTUM_ELEMENTAL_STAR_ROOM, in two parts:
// - scSolSanctumEruptionPlayHostageScript: the chamber quakes, and the Wise One
//   appears and stills it. Saturos's group leaves with Jenna and Kraden, rising
//   out of the chamber one by one. Jenna leaves the party.
// - scSolSanctumEruptionPlayWiseOneRescue: the Wise One has Isaac keep the Mars
//   Star, then sends Isaac and Garet away in a white flash. It sets
//   FLAG_SOL_SANCTUM_ERUPTED, which every room of Sol Sanctum tests from then
//   on, and FLAG_SOL_SANCTUM_STAR_ROOM_COLLAPSED. Then it takes
//   SOL_SANCTUM_ERUPTION_TO_SOL_SANCTUM_LUNA_SOL_ROOMS to the Luna and Sol
//   rooms (SceneIdSolSanctumLunaSolRooms).
//
// Sixteen blue crystals are thrown out in a ring
// (scSolSanctumEruptionThrowEruptionRing). They become shards launched from a
// pool at a varying rate. Two events do that, scSolSanctumEruptionStepShards
// and scSolSanctumEruptionUpdateShardFrequency, which the first part adds and
// the second removes. Once Saturos's group starts to leave
// (FLAG_SOL_SANCTUM_ERUPTION_SATUROS_LEAVING), the shards fall silently.
//
// The breaking floor's metatiles flicker by event until the Wise One holds
// them. Ten lights rise at each of the chamber's four corners as the Wise One
// tells of the stars (scSolSanctumEruptionRaiseElementalLights). The Wise One
// glows through a cycle of palettes.
//
// Saturos's group and their hostages leave one by one from the platform where
// the party arrived (scSolSanctumEruptionRaiseAndShrinkActor). Each walks onto
// it and rises 30 pixels at full size. Then he rises on as he shrinks away,
// over a shadow that shrinks with him. The platform's actor,
// ACTOR_PLATFORM_SHADOW, draws that shadow.

#include "flags.h"
#include "item_ids.h"
#include "macros.h"
#include "battle/battle.h"
#include "debug/debug.h"
#include "field/script_inline.h"
#include "field/field_effect.h"
#include "field/field_psynergy_state.h"
#include "field/ground_mask.h"
#include "graphics/graphics.h"
#include "scene/sol_sanctum_elemental_star_lights.h"
#include "scene/script_psynergy.h"
#include "text/msg_ids.h"

// The shards the eruption throws, one for each of the crystal actors they reuse
// once the crystals are gone.
enum
{
    SHARD_COUNT = 16
};

// The lights that rise at a corner of the chamber, one after another.
enum
{
    RISING_LIGHT_COUNT = 10
};

// Unused: eight bytes before the shards' states that nothing reads.
Uint8                  SolSanctumEruptionUnusedBeforeShardState[8] BSS_DATA;
// Each shard's state (SHARD_FREE and on).
Sint32                 ShardState[SHARD_COUNT] BSS_DATA;
// The shake the last shard's launch set going, in tenths of a pixel, three less
// each tick.
Sint32 ShardShake      BSS_DATA;
// Unused: twelve bytes after the shard shake that nothing reads.
Uint8                  SolSanctumEruptionUnusedAfterShardShake[12] BSS_DATA;
// The lights rising at a corner of the chamber, one actor each.
ACTOR                 *RisingLights[RISING_LIGHT_COUNT] BSS_DATA;
// Unused: eight bytes after the lights' actors that nothing reads.
Uint8                  SolSanctumEruptionUnusedAfterRisingLights[8] BSS_DATA;
// Each light's age in ticks since it began to rise, 0 for one not yet rising or
// done.
Sint32                 RisingLightTimers[RISING_LIGHT_COUNT] BSS_DATA;
// A shard is launched on a tick with none of these bits set (SHARD_EVERY).
Sint32 ShardMask       BSS_DATA;
// How thick the shards fall, from 0 (one every 128 ticks) to 3 (one every 4).
Sint32 ShardLevel      BSS_DATA;
// Ticks until the shards next change pace.
Sint32 ShardLevelTimer BSS_DATA;

extern Sint32          EruptionRisingLightOrigins[];
extern Uint32          SolSanctumEruptionExits[];
extern ACTOR_PLACE     SolSanctumEruptionActorPlacements[];
extern CUE             SolSanctumEruptionCues[];
extern Sint32          EruptionShardScript[];

// The eruption's actors, numbered in the order of
// SolSanctumEruptionActorPlacements.
typedef enum COLLAPSE_ACTOR_ID
{
    // The shadow on the platform under each who leaves with Saturos: a blank
    // actor, whose sprite draws only its shadow, shrunk with the departing
    // actor, whose own shadow is turned off
    // (scSolSanctumEruptionRaiseAndShrinkActor).
    ACTOR_PLATFORM_SHADOW = ACTOR_FIRST_PLACED,
    ACTOR_KRADEN,
    ACTOR_SATUROS,
    ACTOR_MENARDI,
    // Felix in his mask, before the star room unmasks him.
    ACTOR_FELIX_MASKED,
    ACTOR_FELIX,
    ACTOR_ALEX
} COLLAPSE_ACTOR_ID;

// Saturos's group has started to leave, and the shards fall without their
// sound.
#define FLAG_SOL_SANCTUM_ERUPTION_SATUROS_LEAVING FLAG_SCENE_TEMP(0x46)

static void scSolSanctumEruptionRaiseAndShrinkActor(Sint32 actorId);
static void scSolSanctumEruptionThrowEruptionRing(void);
static void scSolSanctumEruptionResetShardEmission(void);
static void scSolSanctumEruptionStepShards(void);
static void scSolSanctumEruptionUpdateShardFrequency(void);
static void scSolSanctumEruptionPlayWiseOneRescue(void);
static void scSolSanctumEruptionPlaceBeforeStar(Sint32 actorId);
static void scSolSanctumEruptionDrawFirstCollapseTiles(Sint32 broken);
static void scSolSanctumEruptionDrawSecondCollapseTiles(Sint32 broken);
static void scSolSanctumEruptionFlickerFirstCollapseTiles(void);
static void scSolSanctumEruptionFlickerSecondCollapseTiles(void);
static void scSolSanctumEruptionRaiseElementalLights(Uint32 corner);
static void scSolSanctumEruptionUpdateElementalLights(void);
static void scSolSanctumEruptionFadeCameraTo(Sint32 x, Sint32 z);
static void scSolSanctumEruptionClearStatueMetatiles(void);
static void
scSolSanctumEruptionSetPaleTint(Sint32 enabled, Sint32 ticks, Sint32 waitTicks);
static void scSolSanctumEruptionFlashWiseOne(ACTOR *actor);
static void scSolSanctumEruptionRaiseGoldenRings(ACTOR *parent);
static void scSolSanctumEruptionUpdateWiseOnePalette(void);

// The four corners of the chamber where
// scSolSanctumEruptionRaiseElementalLights raises lights, in the order the Wise
// One's script visits them.
typedef enum SOL_SANCTUM_ERUPTION_CORNER
{
    CHAMBER_NORTHWEST = 0,
    CHAMBER_SOUTHWEST = 1,
    CHAMBER_NORTHEAST = 2,
    CHAMBER_SOUTHEAST = 3
} SOL_SANCTUM_ERUPTION_CORNER;

// The Wise One, and the crystals, which become the shards.
enum
{
    ACTOR_WISE_ONE      = ACTOR_ALEX + 1,
    ACTOR_FIRST_CRYSTAL = ACTOR_WISE_ONE + 1, // The sixteen crystals thrown out
                                              // in a ring.
    CRYSTAL_COUNT       = SHARD_COUNT,
    // The same actors, reused as the shards once the crystals are gone.
    ACTOR_FIRST_SHARD   = ACTOR_FIRST_CRYSTAL
};

// SPRITE_BLUE_CRYSTAL's animations (blue_crystal.tsv): the crystal glinting,
// and shattering into shards that vanish.
enum
{
    BLUE_CRYSTAL_ANIMATION_GLINT   = 2,
    BLUE_CRYSTAL_ANIMATION_SHATTER = 3
};

// SPRITE_WISE_ONE's animations (wise_one.tsv): its eye lowering and held low as
// it holds the floor with Psynergy, and lifting again into its blinking idle.
enum
{
    WISE_ONE_ANIMATION_LOWER_EYE = 2,
    WISE_ONE_ANIMATION_RAISE_EYE = 3
};

// A light stretches for ELEMENTAL_LIGHT_STRETCH_TICKS, narrowing by nine tenths
// of its width, then is lifted out of view until it is done with at
// ELEMENTAL_LIGHT_TICKS.
#define ELEMENTAL_LIGHT_STRETCH_TICKS 8
#define ELEMENTAL_LIGHT_TICKS         14
#define ELEMENTAL_LIGHT_SCALE_X_DECREASE                                       \
    (toFIXED(9) / 10 / ELEMENTAL_LIGHT_STRETCH_TICKS)

// ShardState: free, in flight, then counting ticks from its landing, when it
// bursts, until it is put away and then freed.
enum
{
    SHARD_FREE     = 0,
    SHARD_FLYING   = 1,
    SHARD_LANDED   = 2,
    SHARD_PUT_AWAY = 19,
    SHARD_DONE     = 20
};

// ShardMask for a shard every `ticks` ticks, a power of two: one is launched
// when the tick count has none of the mask's bits.
#define SHARD_EVERY(ticks)      ((ticks) - 1)
// ShardMask for no more shards. Nothing sets it: the shards stop only when
// their event is removed.
#define SHARD_EMISSION_DISABLED 999
// Marks, in the scan of RisingLightTimers, that a light is still rising.
#define LIGHT_SCAN_STILL_ACTIVE 888

const SCENE_ENTRANCE *scGetEntrances(void)
{
    return SolSanctumStarRoomEntrances;
}

const SCENE_EXIT_REGION *scGetExitRegions(void)
{
    return NULL;
}

const Uint32 *scGetExits(void)
{
    return SolSanctumEruptionExits;
}

// Returns everyone the script moves, all placed off the map until it does.
const ACTOR_PLACE *scGetActorPlacements(void)
{
    return SolSanctumEruptionActorPlacements;
}

// Returns the empty cue table, because the scene is one script.
const CUE *scGetCues(void)
{
    return SolSanctumEruptionCues;
}

// Stages Saturos, Menardi, Alex and Felix around Jenna and Kraden.
static inline void scSolSanctumEruptionPlaceHostageGroup(void)
{
    fdActorSetPos(ACTOR_JENNA, 475, 332);
    fdActorSetPos(ACTOR_KRADEN, 491, 332);
    fdActorSetPos(ACTOR_MENARDI, 459, 348);
    fdActorSetPos(ACTOR_SATUROS, 507, 348);
    fdActorSetPos(ACTOR_FELIX, 471, 306);
    fdActorSetPos(ACTOR_ALEX, 479, 362);
}

// Elemental Star Room, collapsing: Saturos's group leaves with its hostages.
static void scSolSanctumEruptionPlayHostageScript(void)
{
    ACTOR         *actor;
    WEATHER_STATE *sparkles;

    sparkles = WeatherStateWork;
    fdScriptStart();
    sparkles->stopped = 0;
    // The view opens on Isaac and Garet by the Mars statue as the first quake
    // strikes, Saturos's group still on the middle platform.
    sySoundPlay(SE_RUMBLE);
    fdMapGridSetShake(1, 1, 1);
    fdActorSetPos(ACTOR_PARTY_LEADER, 232, 156);
    fdActorSetPos(ACTOR_GARET, 218, 172);
    fdActorFaceDirection(ACTOR_PARTY_LEADER, FACING_NORTH_NORTHWEST, 0);
    fdActorFaceDirection(ACTOR_GARET, FACING_NORTH_NORTHEAST, 0);
    scSolSanctumEruptionPlaceHostageGroup();
    fdActorSetSpritePriority(ACTOR_WISE_ONE, 1);
    fdCameraMoveTo(232, CAMERA_KEEP, 156, 0);
    fdMapGridCenterOnFollowedPoint();
    FieldStateWork->transitionFrame = 8;
    fdScriptStartScreenTransition();
    fdScriptWaitTransitionTicks();
    fdPaletteFadeApplyTarget(RGB_WHITE, PALETTES_ALL);
    fdPaletteFadeStartInterpolation(4);
    fdScriptWait(4);
    fdPaletteFadeApplyTarget(PALETTE_TINT_NONE, PALETTES_ALL);
    fdPaletteFadeStartInterpolation(4);
    fdScriptWait(4);
    scSolSanctumEruptionThrowEruptionRing();
    fdPaletteFadeApplyTarget(RGB_WHITE, PALETTES_ALL);
    fdPaletteFadeStartInterpolation(4);
    fdScriptWait(16);
    sySoundPlay(SE_CLATTER);
    fdPaletteFadeApplyTarget(PALETTE_TINT_NONE, PALETTES_ALL);
    fdPaletteFadeStartInterpolation(4);
    fdScriptWait(4);
    fdPaletteFadeApplyTarget(RGB_WHITE, PALETTES_ALL);
    fdPaletteFadeStartInterpolation(4);
    fdScriptWait(4);
    sySoundPlay(SE_CLATTER);
    fdPaletteFadeApplyTarget(PALETTE_TINT_NONE, PALETTES_ALL);
    fdPaletteFadeStartInterpolation(48);
    fdScriptWait(48);
    fdActorJump(ACTOR_PARTY_LEADER, 6, 0);
    fdActorJump(ACTOR_GARET, 6, 20);
    // Saturos's group speaks off screen.
    scSolSanctumEruptionSetPaleTint(1, 20, 20);
    scSolSanctumEruptionSetPaleTint(0, 20, 40);
    fdScriptSetMessageId(MsgSolSanctumJennaWhatHappened);
    // "What's the matter? What happened?"
    fdScriptShowMessageThenWait(ACTOR_MENARDI, 0, 20);
    // "No! Not again!"
    fdScriptShowMessage(ACTOR_SATUROS, 0);
    scSolSanctumEruptionSetPaleTint(1, 20, 0);
    // "The water's gone!"
    fdScriptShowMessageThenWait(ACTOR_JENNA, 0, 20);
    scSolSanctumEruptionSetPaleTint(0, 20, 0);
    // "Without the energy of the Elemental Stars, the chamber is collapsing!"
    fdScriptShowMessageThenWait(ACTOR_ALEX, 0, 20);
    // "Is this the 'terrible retribution' the villagers spoke of? No, this must
    // be more of Alchemy's power!"
    fdScriptShowMessageThenWait(ACTOR_KRADEN, 0, 20);
    fdActorFaceEachOther(ACTOR_PARTY_LEADER, ACTOR_GARET, 0);
    fdScriptWait(40);
    fdActorStartRepeatedMotion(ACTOR_PARTY_LEADER, 2);
    fdActorRunRepeatedMotion(ACTOR_GARET, 2);
    fdScriptWait(20);
    fdActorFaceDirection(ACTOR_PARTY_LEADER, FACING_NORTH_NORTHWEST, 0);
    fdActorFaceDirection(ACTOR_GARET, FACING_NORTH_NORTHEAST, 30);
    scSolSanctumEruptionSetPaleTint(1, 20, 0);
    fdActorStartRepeatedMotion(ACTOR_PARTY_LEADER, 2);
    fdActorRunRepeatedMotion(ACTOR_GARET, 2);
    fdScriptWait(20);
    scSolSanctumEruptionSetPaleTint(0, 20, 20);
    // The Wise One, a floating rock, appears over the chamber and the quake
    // stops.
    fdActorSetSpriteFlags(fdActorGet(ACTOR_WISE_ONE), 0);
    fdActorSetPos(ACTOR_WISE_ONE, 325, 302);
    actor              = fdActorGet(ACTOR_WISE_ONE);
    actor->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FLOATS;
    sparkles->stopped  = 1;
    sySoundPlay(SOUND_FADE_OUT_ACTION_SE);
    fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
    fdMapGridWaitForShakeToSettle();
    fdScriptWait(150);
    // "Whew! It's over... But what was it?"
    fdScriptShowMessageThenWait(ACTOR_MENARDI, 0, 20);
    // "What is that?!?"
    fdScriptShowMessage(ACTOR_JENNA, 0);
    // "No!"
    fdScriptShowMessageThenWait(ACTOR_SATUROS, 0, 10);
    fdActorFaceEachOther(ACTOR_PARTY_LEADER, ACTOR_GARET, 20);
    fdActorFaceDirection(ACTOR_PARTY_LEADER, FACING_SOUTH_SOUTHEAST, 0);
    fdActorFaceDirection(ACTOR_GARET, FACING_SOUTH_SOUTHEAST, 10);
    scSolSanctumEruptionPlaceHostageGroup();
    // The camera pans to the Wise One.
    fdCameraSetSpeed(6.4);
    fdCameraMoveTo(328, CAMERA_KEEP, 299, 1);
    fdCameraWaitForMove();
    sySoundPlay(SE_MAP_TRANSITION);
    fdPaletteFadeApplyTarget(PALETTE_TINT_CUSTOM | RGB(20, 20, 20),
                             PALETTES_SPRITES);
    fdPaletteFadeStartInterpolation(20);
    sySynch(20);
    fdPaletteFadeApplyTarget(PALETTE_TINT_NONE, PALETTES_SPRITES);
    fdPaletteFadeStartInterpolation(20);
    fdScriptWait(200);
    // "That rock... It's floating... Do you know what it is, Isaac?"
    fdScriptOpenMessage(SPEAKER_PORTRAIT_LEFT | ACTOR_GARET, 0);
    if (fdScriptAskYesNoWithActorAnimation(ACTOR_PARTY_LEADER, 0) == 0)
    {
        fdScriptSetMessageId(MsgSolSanctumIKnowItsARock);
    }
    else
    {
        fdScriptSetMessageId(MsgSolSanctumSomeoneIsLiftingIt);
    }
    // Yes: "Yeah, I know it's a rock, stupid!" No: "Me neither. It looks like
    // someone is using Psynergy to lift it..."
    scFieldScriptShowMessageThenWait(
        SPEAKER_PORTRAIT_LEFT | ACTOR_GARET, 0, 80);
    fdScriptSetMessageId(MsgSolSanctumKradenCouldThatBeThe);
    // "Could that be... the Wise One?!?"
    fdScriptShowMessageThenWait(ACTOR_KRADEN, 0, 20);
    scSolSanctumEruptionSetPaleTint(1, 20, 0);
    sparkles->stopped = 0;
    sySoundPlay(SE_RUMBLE);
    fdMapGridSetShake(1, 2, 1);
    fdScriptWait(80);
    sparkles->stopped = 1;
    sySoundPlay(SOUND_FADE_OUT_ACTION_SE);
    fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
    fdMapGridWaitForShakeToSettle();
    scSolSanctumEruptionSetPaleTint(0, 20, 60);
    // "Such power... Incredible!"
    fdScriptShowMessageThenWait(ACTOR_ALEX, 0, 30);
    fdActorFaceDirection(ACTOR_WISE_ONE, FACING_NORTHWEST, 40);
    scSolSanctumEruptionSetPaleTint(1, 20, 20);
    scSolSanctumEruptionSetPaleTint(0, 20, 20);
    // "!!!"
    fdScriptShowMessageThenWait(SPEAKER_PORTRAIT_LEFT | ACTOR_GARET, 0, 30);
    fdActorFaceDirection(ACTOR_WISE_ONE, FACING_EAST_SOUTHEAST, 40);
    scSolSanctumEruptionSetPaleTint(1, 20, 20);
    scSolSanctumEruptionSetPaleTint(0, 20, 20);
    // "Wow..."
    fdScriptShowMessageThenWait(ACTOR_JENNA, 0, 30);
    // Shards start to rain from the Wise One.
    scSolSanctumEruptionResetShardEmission();
    sySetTickEvent(scSolSanctumEruptionStepShards, EVENT_PASS_TICK);
    sySetTickEvent(scSolSanctumEruptionUpdateShardFrequency, EVENT_PASS_TICK);
    fdScriptWait(240);
    // "It must be the guardian of the Elemental Stars!"
    fdScriptShowMessageThenWait(ACTOR_SATUROS, 0, 30);
    // The camera moves to his group, all facing west.
    scSolSanctumEruptionPlaceHostageGroup();
    fdActorFaceDirection(ACTOR_JENNA, FACING_WEST, 0);
    fdActorFaceDirection(ACTOR_KRADEN, FACING_WEST, 0);
    fdActorFaceDirection(ACTOR_MENARDI, FACING_WEST, 0);
    fdActorFaceDirection(ACTOR_SATUROS, FACING_WEST, 0);
    fdActorFaceDirection(ACTOR_FELIX, FACING_WEST, 0);
    fdActorFaceDirection(ACTOR_ALEX, FACING_WEST, 0);
    actor = fdActorGet(ACTOR_JENNA);
    fdCameraMoveToFX(toFIXED(actor->x.part[0].integer),
                     CAMERA_KEEP,
                     toFIXED(actor->z.part[0].integer),
                     1);
    fdCameraWaitForMove();
    fdScriptWait(40);
    fdActorRunRepeatedMotion(ACTOR_FELIX, 2);
    fdScriptWait(20);
    // "This doesn't look good... Maybe we should just escape while we can."
    fdScriptShowMessage(ACTOR_FELIX, 0);
    fdActorRunRepeatedMotion(ACTOR_MENARDI, 2);
    // "But we need the Mars Star. We can't leave it behind!"
    fdScriptShowMessageThenWait(ACTOR_MENARDI, 0, 10);
    fdActorSetAnimation(ACTOR_ALEX, ANIM_SHAKE_HEAD);
    // "I agree with Felix. We're no match for the guardian."
    fdScriptShowMessageThenWait(ACTOR_ALEX, 0, 20);
    fdActorFaceEachOther(ACTOR_SATUROS, ACTOR_MENARDI, 40);
    fdActorSetAnimation(ACTOR_SATUROS, ANIM_SHAKE_HEAD);
    // "The Mars Star will have to wait for another day."
    fdScriptShowMessageThenWait(ACTOR_SATUROS, 0, 10);
    fdActorShowEmote(ACTOR_JENNA, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 0);
    fdActorFaceDirection(ACTOR_JENNA, FACING_SOUTH_SOUTHEAST, 40);
    // "What about Isaac and Garet? You can't just leave them here!"
    fdScriptShowMessageThenWait(SPEAKER_WINDOW_ABOVE | ACTOR_JENNA, 0, 10);
    fdActorFaceDirection(ACTOR_SATUROS, FACING_NORTH_NORTHWEST, 0);
    fdActorFaceDirection(ACTOR_MENARDI, FACING_NORTH_NORTHEAST, 40);
    fdActorFaceEachOther(ACTOR_SATUROS, ACTOR_MENARDI, 40);
    fdActorShowEmote(ACTOR_SATUROS, EMOTE_IN_FRONT | EMOTE_ELLIPSIS, 40);
    fdActorFaceDirection(ACTOR_SATUROS, FACING_NORTH_NORTHWEST, 10);
    // "Forget about them. They won't make it out alive."
    fdScriptShowMessageThenWait(ACTOR_SATUROS, 0, 10);
    fdActorFaceDirection(ACTOR_SATUROS, FACING_WEST, 10);
    fdActorRunRepeatedMotion(ACTOR_MENARDI, 2);
    // "But, Saturos, there's still a chance they might survive."
    fdScriptShowMessageThenWait(ACTOR_MENARDI, 0, 10);
    fdActorSetAnimation(ACTOR_SATUROS, ANIM_NOD);
    // "Anything is possible... So what do you suggest we do?"
    fdScriptShowMessageThenWait(ACTOR_SATUROS, 0, 40);
    fdActorFaceDirection(ACTOR_ALEX, FACING_NORTH_NORTHWEST, 60);
    fdActorSetAnimationAndWait(ACTOR_ALEX, ANIM_NOD);
    // "We take this 'Jenna' with us... If they survive, they will want her
    // back. And if they want her back, they will bring us the Star."
    fdScriptShowMessageThenWait(ACTOR_ALEX, 0, 10);
    fdActorFaceDirection(ACTOR_FELIX, FACING_SOUTH_SOUTHEAST, 0);
    fdActorFaceDirection(ACTOR_JENNA, FACING_SOUTH_SOUTHEAST, 0);
    fdActorFaceDirection(ACTOR_KRADEN, FACING_SOUTH_SOUTHWEST, 0);
    fdActorFaceDirection(ACTOR_MENARDI, FACING_SOUTH_SOUTHEAST, 0);
    fdActorFaceDirection(ACTOR_SATUROS, FACING_SOUTH_SOUTHWEST, 20);
    fdActorFaceDirection(ACTOR_ALEX, FACING_NORTH_NORTHEAST, 20);
    fdActorSetAnimationAndWait(ACTOR_ALEX, ANIM_SHAKE_HEAD);
    // "Regardless, Kraden must come with us. He is connected to all of this."
    fdScriptShowMessageThenWait(ACTOR_ALEX, 0, 10);
    fdActorShowEmote(ACTOR_FELIX, EMOTE_IN_FRONT | EMOTE_ANGER_VEIN, 0);
    // Felix steps forward.
    fdActorSetSpeed(ACTOR_FELIX, 1);
    fdActorWalkToAndWait(ACTOR_FELIX, 471, 314);
    fdActorStartRepeatedMotion(ACTOR_FELIX, 3);
    // "Alex... Are you breaking our promise?"
    fdScriptShowMessageThenWait(ACTOR_FELIX, 0, 10);
    fdActorFaceDirection(ACTOR_ALEX, FACING_NORTH_NORTHWEST, 10);
    fdActorSetAnimation(ACTOR_ALEX, ANIM_SHAKE_HEAD);
    // "Conditions have changed since we made that promise."
    fdScriptShowMessageThenWait(ACTOR_ALEX, 0, 10);
    fdActorStartRepeatedMotion(ACTOR_FELIX, 3);
    // "Jenna's not any part of this. I won't let you hurt her!"
    fdScriptShowMessageThenWait(ACTOR_FELIX, 0, 10);
    fdActorRunRepeatedMotion(ACTOR_KRADEN, 2);
    // "Do what you will with me. Just let Jenna go!"
    fdScriptShowMessageThenWait(SPEAKER_WINDOW_ABOVE | ACTOR_KRADEN, 0, 10);
    fdActorFaceDirection(ACTOR_SATUROS, FACING_NORTH_NORTHWEST, 20);
    // "Your bravery speaks well of you, old man, but you cannot help Jenna
    // now."
    fdScriptShowMessageThenWait(ACTOR_SATUROS, 0, 30);
    fdActorFaceDirection(ACTOR_MENARDI, FACING_EAST, 20);
    fdActorRunRepeatedMotion(ACTOR_MENARDI, 2);
    fdScriptWait(30);
    fdActorSetAnimationAndWait(ACTOR_MENARDI, ANIM_NOD);
    fdScriptWait(30);
    fdActorFaceDirection(ACTOR_MENARDI, FACING_NORTH_NORTHEAST, 30);
    fdActorSetAnimationAndWait(ACTOR_MENARDI, ANIM_SHAKE_HEAD);
    fdScriptWait(10);
    // "If we leave Jenna, she will surely die. Is that what you want, Felix?"
    fdScriptShowMessageThenWait(ACTOR_MENARDI, 0, 10);
    fdActorFaceDirection(ACTOR_FELIX, FACING_SOUTH_SOUTHWEST, 20);
    fdActorRunRepeatedMotion(ACTOR_FELIX, 2);
    fdScriptWait(20);
    fdActorFaceEachOther(ACTOR_SATUROS, ACTOR_MENARDI, 0);
    fdScriptWait(30);
    fdActorSetAnimation(ACTOR_SATUROS, ANIM_NOD);
    fdActorSetAnimationAndWait(ACTOR_MENARDI, ANIM_NOD);
    fdActorFaceDirection(ACTOR_MENARDI, FACING_NORTH_NORTHEAST, 0);
    fdActorFaceDirection(ACTOR_SATUROS, FACING_NORTH_NORTHWEST, 0);
    fdScriptWait(40);
    fdActorRunRepeatedMotion(ACTOR_FELIX, 1);
    fdScriptWait(30);
    fdActorFaceDirection(ACTOR_FELIX, FACING_WEST, 0);
    fdScriptWait(40);
    fdActorShowEmote(ACTOR_FELIX, EMOTE_IN_FRONT | EMOTE_WINCE, 0);
    fdScriptWait(60);
    fdActorFaceDirection(ACTOR_ALEX, FACING_NORTH_NORTHWEST, 0);
    fdScriptWait(30);
    fdActorSetAnimationAndWait(ACTOR_ALEX, ANIM_SHAKE_HEAD);
    // "Perhaps we ought to continue this elsewhere, Felix."
    fdScriptShowMessageThenWait(SPEAKER_PORTRAIT_RIGHT | ACTOR_ALEX, 0, 30);
    fdActorFaceDirection(ACTOR_KRADEN, FACING_NORTH_NORTHWEST, 0);
    fdActorFaceDirection(ACTOR_JENNA, FACING_NORTH_NORTHWEST, 0);
    fdActorFaceDirection(ACTOR_FELIX, FACING_SOUTH_SOUTHEAST, 20);
    fdActorShowEmote(ACTOR_JENNA, EMOTE_IN_FRONT | EMOTE_WINCE, 40);
    // "Felix..."
    scFieldScriptShowMessageThenWait(
        SPEAKER_PORTRAIT_RIGHT | ACTOR_JENNA, 0, 40);
    fdActorShowEmote(ACTOR_FELIX, EMOTE_IN_FRONT | EMOTE_ELLIPSIS, 60);
    fdActorSetAnimationAndWait(ACTOR_FELIX, ANIM_NOD);
    fdActorShowEmote(ACTOR_SATUROS, EMOTE_IN_FRONT | EMOTE_QUESTION, 0);
    fdActorShowEmote(ACTOR_MENARDI, EMOTE_IN_FRONT | EMOTE_QUESTION, 60);
    fdActorRunRepeatedMotion(ACTOR_ALEX, 2);
    // "Please...can we go now?"
    fdScriptShowMessageThenWait(ACTOR_ALEX, 0, 60);
    fdActorSetAnimationAndWait(ACTOR_FELIX, ANIM_NOD);
    fdScriptWait(40);
    fdActorShowEmote(ACTOR_JENNA, EMOTE_IN_FRONT | EMOTE_WINCE, 0);
    fdActorShowEmote(ACTOR_KRADEN, EMOTE_IN_FRONT | EMOTE_WINCE, 40);
    fdActorFaceEachOther(ACTOR_SATUROS, ACTOR_MENARDI, 20);
    fdActorSetAnimation(ACTOR_SATUROS, ANIM_NOD);
    fdActorSetAnimationAndWait(ACTOR_MENARDI, ANIM_NOD);
    fdScriptWait(20);
    fdActorSetSpeed(ACTOR_SATUROS, 0.6);
    fdActorSetSpeed(ACTOR_MENARDI, 0.6);
    fdActorWalkTo(ACTOR_MENARDI, 475, 348);
    fdActorWalkTo(ACTOR_SATUROS, 491, 348);
    fdActorWaitForMoveById(ACTOR_MENARDI);
    fdActorWaitForMoveById(ACTOR_SATUROS);
    fdActorSetAnimation(ACTOR_MENARDI, ANIM_STAND);
    fdActorSetAnimation(ACTOR_SATUROS, ANIM_STAND);
    fdActorFaceDirection(ACTOR_MENARDI, FACING_NORTH_NORTHEAST, 0);
    fdActorFaceDirection(ACTOR_SATUROS, FACING_NORTH_NORTHWEST, 0);
    fdActorFaceDirection(ACTOR_FELIX, FACING_SOUTH_SOUTHEAST, 10);
    fdActorShowEmote(ACTOR_MENARDI, EMOTE_IN_FRONT | EMOTE_ANGER_VEIN, 0);
    fdActorRunRepeatedMotion(ACTOR_MENARDI, 2);
    // "Let's make haste!"
    fdScriptShowMessage(SPEAKER_PORTRAIT_RIGHT | ACTOR_MENARDI, 0);
    // She shoves Jenna, who stumbles away.
    fdActorSetSpeed(ACTOR_MENARDI, 1.6);
    fdActorSetSpeed(ACTOR_JENNA, 1.2);
    fdActorWalkToAndWait(ACTOR_MENARDI, 475, 338);
    actor                = fdActorGet(ACTOR_MENARDI);
    actor->steeringFlags = (Uint8)~ACTOR_FACES_MOTION & actor->steeringFlags;
    fdActorWalkToAndWait(ACTOR_MENARDI, 475, 348);
    fdActorRunRepeatedMotion(ACTOR_JENNA, 1);
    fdActorJump(ACTOR_JENNA, 4, 0);
    fdActorWalkToAndWait(ACTOR_JENNA, 459, 316);
    fdActorSetSpeed(ACTOR_JENNA, 0.5);
    fdActorShowEmote(ACTOR_FELIX, EMOTE_IN_FRONT | EMOTE_ANGER_VEIN, 0);
    fdActorStartRepeatedMotion(ACTOR_FELIX, 3);
    // "Hey, don't push my sister!"
    fdScriptShowMessageThenWait(ACTOR_FELIX, 0, 30);
    fdActorRunRepeatedMotion(ACTOR_MENARDI, 1);
    fdScriptWait(20);
    actor->steeringFlags |= ACTOR_FACES_MOTION;
    fdActorSetSpeed(ACTOR_MENARDI, 1);
    fdActorWalkToAndWait(ACTOR_MENARDI, 475, 332);
    fdActorFaceDirection(ACTOR_MENARDI, FACING_NORTH_NORTHWEST, 20);
    // "Who do you think you're talking to? You owe us your life!"
    fdScriptShowMessage(SPEAKER_PORTRAIT_RIGHT | ACTOR_MENARDI, 0);
    fdActorFaceDirection(ACTOR_SATUROS, FACING_NORTH_NORTHWEST, 0);
    fdActorStartRepeatedMotion(ACTOR_SATUROS, 2);
    // "Menardi!"
    fdScriptShowMessageThenWait(ACTOR_SATUROS, 0, 20);
    fdActorShowEmote(ACTOR_MENARDI, EMOTE_IN_FRONT | EMOTE_WINCE, 20);
    fdActorFaceDirection(ACTOR_JENNA, FACING_SOUTH_SOUTHEAST, 0);
    fdActorFaceDirection(ACTOR_MENARDI, FACING_SOUTH_SOUTHEAST, 20);
    fdActorSetAnimationAndWait(ACTOR_SATUROS, ANIM_SHAKE_HEAD);
    fdActorSetAnimationAndWait(ACTOR_MENARDI, ANIM_NOD);
    fdActorFaceDirection(ACTOR_MENARDI, FACING_NORTH_NORTHWEST, 20);
    fdActorSetAnimationAndWait(ACTOR_MENARDI, ANIM_NOD);
    fdActorSetAnimationAndWait(ACTOR_FELIX, ANIM_NOD);
    fdScriptWait(20);
    fdActorWalkTo(ACTOR_JENNA, 432, 316);
    fdActorWalkToAndWait(ACTOR_FELIX, 422, 311);
    fdActorSetAnimation(ACTOR_JENNA, ANIM_STAND);
    fdActorFaceDirection(ACTOR_JENNA, FACING_SOUTH_SOUTHEAST, 0);
    fdActorFaceDirection(ACTOR_FELIX, FACING_SOUTH_SOUTHEAST, 20);
    fdActorRunRepeatedMotion(ACTOR_SATUROS, 2);
    fdActorFaceDirection(ACTOR_SATUROS, FACING_NORTH_NORTHEAST, 20);
    // "Master Kraden, you will be joining us, of course!"
    fdScriptShowMessageThenWait(SPEAKER_PORTRAIT_LEFT | ACTOR_SATUROS, 0, 40);
    fdActorRunRepeatedMotion(ACTOR_KRADEN, 2);
    fdScriptWait(20);
    // All gather by the platform.
    fdActorFaceDirection(ACTOR_KRADEN, FACING_NORTH_NORTHWEST, 30);
    fdActorSetSpeed(ACTOR_KRADEN, 0.5);
    fdActorWalkToAndWait(ACTOR_KRADEN, 491, 296);
    fdActorFaceDirection(ACTOR_KRADEN, FACING_SOUTH_SOUTHWEST, 40);
    fdActorSetSpeed(ACTOR_SATUROS, 1);
    fdActorSetSpeed(ACTOR_MENARDI, 1);
    fdActorSetSpeed(ACTOR_FELIX, 1);
    fdActorSetSpeed(ACTOR_ALEX, 1);
    fdActorWalkToAndWait(ACTOR_SATUROS, 471, 308);
    fdActorFaceDirection(ACTOR_SATUROS, FACING_SOUTH_SOUTHWEST, 0);
    fdActorWalkToAndWait(ACTOR_MENARDI, 455, 308);
    fdActorFaceDirection(ACTOR_MENARDI, FACING_SOUTH_SOUTHEAST, 0);
    fdActorWalkToAndWait(ACTOR_ALEX, 487, 308);
    fdActorFaceDirection(ACTOR_SATUROS, FACING_NORTH, 0);
    fdActorFaceDirection(ACTOR_MENARDI, FACING_NORTH_NORTHEAST, 0);
    fdActorFaceDirection(ACTOR_ALEX, FACING_NORTH_NORTHWEST, 0);
    fdActorFaceDirection(ACTOR_JENNA, FACING_NORTH_NORTHEAST, 0);
    fdActorFaceDirection(ACTOR_FELIX, FACING_NORTH_NORTHEAST, 0);
    fdCameraSetSpeed(0.5);
    fdCameraMoveTo(472, CAMERA_KEEP, 300, 1);
    fdCameraWaitForMove();
    fdScriptWait(40);
    gmFlagSet(FLAG_SOL_SANCTUM_ERUPTION_SATUROS_LEAVING);
    // One by one they rise out of the chamber: Saturos, Kraden, Menardi, Jenna,
    // Felix and last Alex.
    fdActorSetSpeed(ACTOR_SATUROS, 0.5);
    fdActorSetSpeed(ACTOR_MENARDI, 0.5);
    fdActorSetSpeed(ACTOR_ALEX, 0.5);
    fdActorSetAnimationAndWait(ACTOR_SATUROS, ANIM_NOD);
    scSolSanctumEruptionRaiseAndShrinkActor(ACTOR_SATUROS);
    fdActorRunRepeatedMotion(ACTOR_KRADEN, 2);
    scSolSanctumEruptionRaiseAndShrinkActor(ACTOR_KRADEN);
    fdActorSetAnimationAndWait(ACTOR_MENARDI, ANIM_NOD);
    scSolSanctumEruptionRaiseAndShrinkActor(ACTOR_MENARDI);
    fdActorFaceDirection(ACTOR_JENNA, FACING_WEST_NORTHWEST, 40);
    fdActorStartRepeatedMotion(ACTOR_JENNA, 2);
    // "Isaac, Garet! Don't die!"
    fdScriptShowMessageThenWait(SPEAKER_PORTRAIT_RIGHT | ACTOR_JENNA, 0, 40);
    fdActorFaceDirection(ACTOR_FELIX, FACING_SOUTH_SOUTHEAST, 0);
    fdActorFaceDirection(ACTOR_JENNA, FACING_NORTH_NORTHWEST, 30);
    fdActorFaceDirection(ACTOR_FELIX, FACING_NORTHEAST, 0);
    scSolSanctumEruptionRaiseAndShrinkActor(ACTOR_JENNA);
    scSolSanctumEruptionRaiseAndShrinkActor(ACTOR_FELIX);
    fdActorFaceDirection(ACTOR_ALEX, FACING_WEST_SOUTHWEST, 40);
    // "The Mars Star..."
    fdScriptShowMessageThenWait(ACTOR_ALEX, 0, 30);
    fdActorSetAnimationAndWait(ACTOR_ALEX, ANIM_SHAKE_HEAD);
    fdScriptWait(20);
    // "It's a pity that we have to leave it, but perhaps we'll be seeing it
    // soon..."
    fdScriptShowMessageThenWait(ACTOR_ALEX, 0, 30);
    scSolSanctumEruptionRaiseAndShrinkActor(ACTOR_ALEX);
    scSolSanctumEruptionPlayWiseOneRescue();
    fdPartyRemoveMemberRestored(JENNA);
}

// Lifts one departing actor and shrinks it together with its shadow on the
// platform (ACTOR_PLATFORM_SHADOW).
static void scSolSanctumEruptionRaiseAndShrinkActor(Sint32 actorId)
{
    ACTOR *actor;
    ACTOR *shadow;
    Uint8  tick;

    shadow         = fdActorGet(ACTOR_PLATFORM_SHADOW);
    shadow->scaleX = toFIXED(1);
    shadow->scaleY = toFIXED(1);
    fdActorWalkToAndWait(actorId, 471, 290);
    fdActorFaceDirection(actorId, FACING_NORTH, 0);
    fdScriptWait(10);
    fdActorSetPos(ACTOR_PLATFORM_SHADOW, 471, 290);
    actor = fdActorGet(actorId);
    fdActorSetSpriteFlags(fdActorGet(actorId), 0);
    fdActorSetSpriteColorById(actorId, SPRITE_COLOR_BLINK);
    actor->motionFlags = 0;
    sySoundPlay(SE_ASCEND);
    for (tick = 0; tick != 60; tick++)
    {
        actor->y.fixed += toFIXED(1) / 2;
        fdScriptWait(1);
    }
    sySoundPlay(SE_WARP);
    for (tick = 0; tick != 90; tick++)
    {
        actor->y.fixed += toFIXED(1) / 10;
        actor->scaleX  -= toFIXED(1) / 100;
        actor->scaleY  -= toFIXED(1) / 100;
        shadow->scaleX -= toFIXED(1) / 100;
        shadow->scaleY -= toFIXED(1) / 100;
        fdScriptWait(1);
    }
    fdActorSetPos(actorId, 0, 0);
    fdActorSetPos(ACTOR_PLATFORM_SHADOW, 0, 0);
}

// Unused: an empty function nothing refers to.
UNUSED static void scSolSanctumEruptionUnusedNoOperationA(void)
{
}

// Unused: an empty function nothing refers to.
UNUSED static void scSolSanctumEruptionUnusedNoOperationB(void)
{
}

// Plays the collapse after the cut from the Elemental Star Room.
Sint32 scInit(void)
{
    if (MainRoutineStateWork.entrance
        == SOL_SANCTUM_ERUPTION_FROM_SOL_SANCTUM_ELEMENTAL_STAR_ROOM)
    {
        fdEffectInitSparkles();
        scSolSanctumEruptionPlayHostageScript();
    }
    return 0;
}

// Keeps a flying shard sprite rotated a quarter-turn from its facing.
static Sint32 scSolSanctumEruptionAlignShardToHeading(ACTOR *actor)
{
    actor->sprite->rotation = actor->facing + DEGtoANG(90);
    return 1;
}

// Sixteen blue crystals burst out of the Mars statue in a ring and fly 256
// pixels outward; their actors are then put away, to be thrown again as shards.
static void scSolSanctumEruptionThrowEruptionRing(void)
{
    ACTOR *actor;
    ACTOR *spun;
    Uint32 crystalIndex;
    Sint32 angle;
    SPR   *sprite;
    FIXED  offsetX;
    FIXED  offsetZ;

    for (crystalIndex = ACTOR_FIRST_CRYSTAL;
         crystalIndex < ACTOR_FIRST_CRYSTAL + CRYSTAL_COUNT;
         crystalIndex++)
    {
        actor = fdActorGet(crystalIndex);
        fdActorStop(crystalIndex);
        fdActorSetSpriteFlags(actor, 0);
        fdActorSelectAnimation(actor, BLUE_CRYSTAL_ANIMATION_GLINT);
        actor->sprite->image.priority = 0;
        actor->motionFlags            = 0;
        actor->speedLimit             = toFIXED(8);
        actor->acceleration           = toFIXED(3) / 4;
        actor->scaleX                 = toFIXED(9) / 5;
        actor->scaleY                 = toFIXED(9) / 5;
        actor->x.fixed                = toFIXED(232);
        actor->y.fixed                = toFIXED(20);
        actor->z.fixed                = toFIXED(132);
    }
    sySoundPlay(SE_CRASH);
    for (crystalIndex = 0; crystalIndex < CRYSTAL_COUNT; crystalIndex++)
    {
        spun             = fdActorGet(crystalIndex + ACTOR_FIRST_CRYSTAL);
        sprite           = spun->sprite;
        angle            = crystalIndex * FACING_STEP;
        sprite->rotation = angle - DEGtoANG(90);
        offsetX          = syMulFX(syCos(angle), toFIXED(256));
        offsetZ          = syMulFX(sySin(angle), toFIXED(256));
        scFieldActorSetMoveTargetFX(spun,
                                    spun->x.fixed + offsetX,
                                    spun->y.fixed,
                                    spun->z.fixed + offsetZ);
    }
    fdScriptWait(20);
    fdActorWaitForMoveById(ACTOR_FIRST_CRYSTAL);
    for (crystalIndex = ACTOR_FIRST_CRYSTAL;
         crystalIndex < ACTOR_FIRST_CRYSTAL + CRYSTAL_COUNT;
         crystalIndex++)
    {
        actor = fdActorGet(crystalIndex);
        fdActorStop(crystalIndex);
        actor->scaleX  = toFIXED(1);
        actor->scaleY  = toFIXED(1);
        actor->x.fixed = 0;
        actor->y.fixed = 0;
        actor->z.fixed = 0;
        SET_VELOCITY(actor, 0, 0, 0);
        actor->targetX = ACTOR_NO_TARGET;
        actor->targetY = ACTOR_NO_TARGET;
        actor->targetZ = ACTOR_NO_TARGET;
    }
}

// Frees all sixteen shards and starts them at one every 64 ticks, for 120
// ticks.
static void scSolSanctumEruptionResetShardEmission(void)
{
    Uint32 shardIndex;

    ShardMask       = SHARD_EVERY(64);
    ShardShake      = 0;
    ShardLevel      = 0;
    ShardLevelTimer = 120;
    for (shardIndex = 0; shardIndex < SHARD_COUNT; shardIndex++)
    {
        ShardState[shardIndex] = SHARD_FREE;
    }
}

// An event: each shard flies in from far across the room to land near the Wise
// One, shatters, and is put away; a new one is thrown in whenever the tick
// count allows (ShardMask), each launch shaking the room for a moment.
static void scSolSanctumEruptionStepShards(void)
{
    WEATHER_STATE *sparkles;
    Sint32         shakePixels;
    Uint8          shardIndex;
    ACTOR         *landedShard;
    ACTOR         *shard;
    Sint16         angle;
    FIXED          x;
    FIXED          z;

    sparkles    = WeatherStateWork;
    shakePixels = (Uint32)ShardShake / 10;
    if (shakePixels != 0)
    {
        sparkles->stopped = 0;
        fdMapGridSetShakeFX(
            toFIXED(shakePixels), toFIXED(shakePixels), toFIXED(1));
    }
    else
    {
        sparkles->stopped = 1;
        fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
    }
    if (ShardShake != 0)
        ShardShake -= 3;

    for (shardIndex = 0; shardIndex < SHARD_COUNT; shardIndex++)
    {
        if (ShardState[shardIndex] != SHARD_FREE)
        {
            landedShard = fdActorGet(shardIndex + ACTOR_FIRST_SHARD);
            if (landedShard->targetX == ACTOR_NO_TARGET
                && landedShard->targetZ == ACTOR_NO_TARGET)
            {
                ShardState[shardIndex]++;
                if (ShardState[shardIndex] == SHARD_LANDED)
                    fdActorSelectAnimation(landedShard,
                                           BLUE_CRYSTAL_ANIMATION_SHATTER);
                if (ShardState[shardIndex] == SHARD_PUT_AWAY)
                {
                    landedShard->x.fixed = 0;
                    landedShard->y.fixed = 0;
                    landedShard->z.fixed = 0;
                    SET_VELOCITY(landedShard, 0, 0, 0);
                    landedShard->targetX = ACTOR_NO_TARGET;
                    landedShard->targetY = ACTOR_NO_TARGET;
                    landedShard->targetZ = ACTOR_NO_TARGET;
                    fdActorSetSpriteColor(landedShard, SPRITE_COLOR_HIDDEN);
                }
                else if (ShardState[shardIndex] == SHARD_DONE)
                {
                    ShardState[shardIndex] = SHARD_FREE;
                }
            }
        }
    }

    if (ShardMask == SHARD_EMISSION_DISABLED)
        return;
    if (ShardMask & TickCount)
        return;
    for (shardIndex = 0; shardIndex < SHARD_COUNT; shardIndex++)
    {
        angle = syMathRemainderUnsigned(syRandomNext(), TRIG_TURN - 1);
        shard = fdActorGet(shardIndex + ACTOR_FIRST_SHARD);
        if (ShardState[shardIndex] == SHARD_FREE)
        {
            if (gmFlagGet(FLAG_SOL_SANCTUM_ERUPTION_SATUROS_LEAVING) == 0)
                sySoundPlay(SE_GLITTER);
            ShardState[shardIndex] = SHARD_FLYING;
            shard->motionFlags     = 0;
            shard->speedLimit      = toFIXED(8);
            shard->acceleration    = toFIXED(1);
            fdActorSetSpriteFlags(shard, 0);
            shard->sprite->image.priority = 1;
            fdActorSelectAnimation(shard, BLUE_CRYSTAL_ANIMATION_GLINT);
            fdActorStartScript(shard, EruptionShardScript);
            shard->x.fixed = syMulFX(syCos((Uint16)angle),
                                     toFIXED(syRandomBelow(256)) + toFIXED(256))
                           + toFIXED(325);
            shard->y.fixed = 0;
            shard->z.fixed = syMulFX(sySin((Uint16)angle),
                                     toFIXED(syRandomBelow(256)) + toFIXED(256))
                           + toFIXED(302);
            x              = syMulFX(syCos((Uint16)angle),
                                     toFIXED(syRandomNext() & 63) + toFIXED(8));
            z              = syMulFX(sySin((Uint16)angle),
                                     toFIXED(syRandomNext() & 63) + toFIXED(8));
            scFieldActorSetMoveTargetFX(
                shard, x + toFIXED(325), 0, z + toFIXED(286));
            fdActorSetSpriteColor(shard, SPRITE_COLOR_NORMAL);
            ShardShake = 30;
            return;
        }
    }
}

// An event: every so often the shards change pace, from one every 4 ticks for a
// short burst to one every 128 ticks for a long lull, the level falling by one
// each time until it is drawn again at random.
static void scSolSanctumEruptionUpdateShardFrequency(void)
{
    Uint32 emissionLevel;

    if (ShardLevelTimer != 0)
    {
        ShardLevelTimer--;
        return;
    }
    if (ShardLevel != 0)
    {
        ShardLevel--;
    }
    else
    {
        ShardLevel = syRandomBelow(4);
    }
    emissionLevel = ShardLevel;
    switch (emissionLevel)
    {
        case 3:
            ShardMask       = SHARD_EVERY(4);
            ShardLevelTimer = (syRandomBelow(20)) + 40;
            break;
        case 2:
            ShardMask       = SHARD_EVERY(16);
            ShardLevelTimer = (syRandomBelow(40)) + 80;
            break;
        case 1:
            ShardMask       = SHARD_EVERY(64);
            ShardLevelTimer = (syRandomBelow(80)) + 160;
            break;
        default:
            ShardMask       = SHARD_EVERY(128);
            ShardLevelTimer = (syRandomBelow(160)) + 320;
            break;
    }
}

// The Wise One lifts its eye again and stops glowing.
static inline void scSolSanctumEruptionStopWiseOnePalette(void)
{
    fdActorSetAnimationAndWait(ACTOR_WISE_ONE, WISE_ONE_ANIMATION_RAISE_EYE);
    syCloseEvent(scSolSanctumEruptionUpdateWiseOnePalette);
    sySynch(1);
    fdActorSetSpriteColorById(ACTOR_WISE_ONE, SPRITE_COLOR_NORMAL);
}

// Elemental Star Room, collapsing: the Wise One sends Isaac and Garet out.
static void scSolSanctumEruptionPlayWiseOneRescue(void)
{
    WEATHER_STATE *sparkles;
    ACTOR         *wiseOne;
    ACTOR         *center;
    ACTOR         *leader;
    ACTOR         *starOrigin;
    ACTOR         *garet;
    SPR           *leaderSprite;
    SPR           *garetSprite;
    ACTOR         *star;
    SPR           *starSprite;
    ICON_TRANSFER *glyph;
    Uint8          crystalIndex;
    Uint32         i;
    Sint32         flickerDelay;

    sparkles = WeatherStateWork;
    wiseOne  = fdActorGet(ACTOR_WISE_ONE);
    syCloseEvent(scSolSanctumEruptionUpdateShardFrequency);
    ShardMask = SHARD_EVERY(4);
    fdScriptWait(80);
    sySoundPlay(SOUND_FADE_OUT_BGM);
    fdPaletteFadeApplyTarget(RGB_WHITE, PALETTES_ALL);
    fdPaletteFadeStartInterpolation(40);
    fdScriptWait(40);
    syCloseEvent(scSolSanctumEruptionStepShards);
    for (crystalIndex = 0; crystalIndex < CRYSTAL_COUNT; crystalIndex++)
    {
        fdActorSetPos(ACTOR_FIRST_CRYSTAL + crystalIndex, 0, 0);
    }
    sySynch(1);
    fdActorSetPos(ACTOR_WISE_ONE, 0, 0);
    scSolSanctumEruptionPlaceBeforeStar(ACTOR_PARTY_LEADER);
    scSolSanctumEruptionPlaceBeforeStar(ACTOR_GARET);
    sparkles->stopped = 0;
    fdMapGridSetShake(1, 1, 1);
    fdScriptWait(80);
    scSolSanctumEruptionClearStatueMetatiles();
    center              = fdCameraGetActor();
    center->motionFlags = 0;
    center->x.fixed     = toFIXED(231);
    center->z.fixed     = toFIXED(144);
    center->targetX     = ACTOR_NO_TARGET;
    center->targetY     = ACTOR_NO_TARGET;
    center->targetZ     = ACTOR_NO_TARGET;
    center->y.fixed     = 0;
    center->velocityX   = 0;
    center->velocityZ   = 0;
    sySynch(4);
    fdMapGridCenterOnFollowedPoint();
    sySynch(4);
    fdActorSetSpritePriority(ACTOR_PARTY_LEADER, 3);
    fdActorSetSpritePriority(ACTOR_GARET, 3);
    fdPaletteFadeApplyTarget(PALETTE_TINT_NONE, PALETTES_ALL);
    fdPaletteFadeStartInterpolation(40);
    fdScriptWait(40);

    leader       = fdActorGet(ACTOR_PARTY_LEADER);
    garet        = fdActorGet(ACTOR_GARET);
    leaderSprite = leader->sprite;
    garetSprite  = garet->sprite;
    for (i = 0; i < 20; i++)
    {
        leaderSprite->rotation += TRIG_TURN / 256;
        garetSprite->rotation  -= TRIG_TURN / 256;
        leader->x.fixed        += toFIXED(3) / 8;
        garet->x.fixed         -= toFIXED(3) / 8;
        sySynch(1);
    }
    fdScriptWait(40);
    fdActorSetSpeed(ACTOR_PARTY_LEADER, 2);
    fdActorSetSpeed(ACTOR_GARET, 2);
    fdActorGet(ACTOR_PARTY_LEADER)->sprite->rotation = 0;
    fdActorGet(ACTOR_GARET)->sprite->rotation        = 0;
    fdActorJump(ACTOR_PARTY_LEADER, 6, 0);
    fdActorJump(ACTOR_GARET, 6, 0);
    fdActorSetDestination(ACTOR_PARTY_LEADER, 246, 150);
    fdActorMoveToAndWait(ACTOR_GARET, 220, 150);
    fdActorSetSpritePriority(ACTOR_PARTY_LEADER, 2);
    fdActorSetSpritePriority(ACTOR_GARET, 2);
    fdActorGet(ACTOR_PARTY_LEADER)->priorityFlags |= ACTOR_PRIORITY_AUTOMATIC;
    fdActorGet(ACTOR_GARET)->priorityFlags        |= ACTOR_PRIORITY_AUTOMATIC;
    fdActorStop(ACTOR_PARTY_LEADER);
    fdActorStop(ACTOR_GARET);
    fdActorFaceDirection(ACTOR_PARTY_LEADER, FACING_SOUTHEAST, 0);
    fdScriptWait(20);
    fdActorFaceDirection(ACTOR_GARET, FACING_NORTHEAST, 0);
    fdScriptWait(40);
    fdActorFaceDirection(ACTOR_PARTY_LEADER, FACING_WEST_NORTHWEST, 0);
    fdScriptWait(40);
    fdActorFaceDirection(ACTOR_GARET, FACING_SOUTH_SOUTHWEST, 0);
    fdScriptWait(80);
    fdActorFaceDirection(ACTOR_PARTY_LEADER, FACING_WEST, 0);
    fdScriptWait(10);
    fdActorFaceDirection(ACTOR_GARET, FACING_EAST_SOUTHEAST, 0);
    fdScriptWait(60);

    fdActorRunRepeatedMotion(ACTOR_GARET, 2);
    fdScriptSetMessageId(MsgSolSanctumWellTurnedBadly);
    // "Well, this turned out badly, wouldn't you say?"
    fdScriptOpenMessage(ACTOR_GARET, 0);
    if (fdScriptAskYesNoWithActorAnimation(ACTOR_PARTY_LEADER, 0) == 0)
    {
        fdActorSetAnimationAndWait(ACTOR_GARET, ANIM_NOD);
        fdScriptSetMessageId(MsgSolSanctumWellTurnedBadly + 1);
    }
    else
    {
        fdActorRunRepeatedMotion(ACTOR_GARET, 1);
        fdScriptSetMessageId(MsgSolSanctumWellTurnedBadly + 2);
    }
    // Yes: "It's a miracle we survived." No: "How can you be so calm at a time
    // like this?"
    fdScriptShowMessageThenWait(ACTOR_GARET, 0, 60);
    fdActorFaceDirection(ACTOR_GARET, FACING_SOUTH_SOUTHEAST, 0);
    fdScriptWait(40);
    fdActorJump(ACTOR_GARET, 2, 0);
    fdActorShowEmote(ACTOR_GARET, EMOTE_IN_FRONT | EMOTE_WINCE, 0);
    fdScriptWait(40);
    fdScriptSetMessageId(MsgSolSanctumFriendsGone);
    // "Jenna and Kraden are gone!"
    fdScriptShowMessageThenWait(ACTOR_GARET, 0, 10);
    fdActorJump(ACTOR_PARTY_LEADER, 2, 0);
    fdScriptWait(10);
    fdActorFaceDirection(ACTOR_PARTY_LEADER, FACING_SOUTHEAST, 0);
    fdScriptWait(60);
    fdActorShowEmote(ACTOR_PARTY_LEADER, EMOTE_IN_FRONT | EMOTE_WINCE, 0);
    fdScriptWait(80);
    fdActorFaceDirection(ACTOR_GARET, FACING_EAST_SOUTHEAST, 0);
    fdScriptWait(10);
    fdActorRunRepeatedMotion(ACTOR_GARET, 2);
    // "You don't think they'll hurt Jenna and Kraden, do you?"
    fdScriptOpenMessage(ACTOR_GARET, 0);
    if (fdScriptAskYesNoWithActorAnimation(ACTOR_PARTY_LEADER, 0) == 0)
    {
        fdScriptWait(10);
        fdActorRunRepeatedMotion(ACTOR_GARET, 2);
        fdScriptWait(10);
        fdActorFaceDirection(ACTOR_GARET, FACING_SOUTH_SOUTHEAST, 0);
        fdScriptWait(60);
        fdActorFaceDirection(ACTOR_GARET, FACING_EAST_SOUTHEAST, 0);
        fdScriptWait(10);
        fdActorSetAnimation(ACTOR_GARET, ANIM_SHAKE_HEAD);
        fdScriptSetMessageId(MsgSolSanctumThanksALot);
    }
    else
    {
        fdScriptWait(10);
        fdActorRunRepeatedMotion(ACTOR_GARET, 2);
        fdScriptWait(10);
        fdActorFaceDirection(ACTOR_GARET, FACING_SOUTH_SOUTHEAST, 0);
        fdScriptWait(60);
        fdActorFaceDirection(ACTOR_GARET, FACING_EAST_SOUTHEAST, 0);
        fdScriptWait(10);
        fdActorSetAnimation(ACTOR_GARET, ANIM_SHAKE_HEAD);
        fdScriptSetMessageId(MsgSolSanctumTheyllBeSafe);
    }
    // Yes: "Thanks a lot... But seriously, Jenna and Kraden should be fine.
    // Felix is with them..." No: "Yeah, they'll be safe. Felix is there..."
    fdScriptShowMessageThenWait(ACTOR_GARET, 0, 40);
    fdActorSetAnimation(ACTOR_PARTY_LEADER, ANIM_NOD);
    fdActorSetAnimationAndWait(ACTOR_GARET, ANIM_NOD);
    fdScriptWait(40);

    fdActorFaceDirection(ACTOR_PARTY_LEADER, FACING_WEST, 0);
    fdActorFaceDirection(ACTOR_GARET, FACING_WEST_SOUTHWEST, 0);
    fdCameraSetSpeed(2);
    fdCameraMoveTo(284, CAMERA_KEEP, 92, 1);
    fdCameraWaitForMove();
    fdScriptWait(20);
    fdActorFaceDirection(ACTOR_PARTY_LEADER, FACING_SOUTHWEST, 0);
    fdActorFaceDirection(ACTOR_GARET, FACING_SOUTH_SOUTHWEST, 0);
    fdCameraSetSpeed(1.5);
    fdCameraMoveTo(127, CAMERA_KEEP, 162, 1);
    fdCameraWaitForMove();
    fdScriptWait(40);
    fdActorFaceDirection(ACTOR_PARTY_LEADER, FACING_SOUTHEAST, 0);
    fdActorFaceDirection(ACTOR_GARET, FACING_SOUTH_SOUTHEAST, 0);
    fdCameraSetSpeed(4);
    fdCameraMoveTo(304, CAMERA_KEEP, 294, 1);
    fdCameraWaitForMove();
    fdScriptWait(20);
    fdActorFaceDirection(ACTOR_PARTY_LEADER, FACING_EAST, 0);
    fdActorFaceDirection(ACTOR_GARET, FACING_EAST_SOUTHEAST, 0);
    fdCameraSetSpeed(1);
    fdCameraMoveTo(400, CAMERA_KEEP, 215, 1);
    fdCameraWaitForMove();
    fdScriptWait(60);
    fdCameraSetSpeed(4);
    fdCameraMoveTo(273, CAMERA_KEEP, 145, 1);
    fdCameraWaitForMove();
    fdScriptWait(20);
    fdActorRunRepeatedMotion(ACTOR_GARET, 2);
    fdScriptSetMessageId(MsgSolSanctumThisIsTerrible);
    // "This really is terrible..."
    fdScriptShowMessageThenWait(ACTOR_GARET, 0, 20);
    fdActorFaceDirection(ACTOR_GARET, FACING_SOUTH_SOUTHEAST, 0);
    fdScriptWait(40);
    fdActorFaceDirection(ACTOR_GARET, FACING_NORTH_NORTHEAST, 0);
    fdScriptWait(20);
    fdActorFaceDirection(ACTOR_GARET, FACING_EAST_NORTHEAST, 0);
    fdScriptWait(60);
    fdActorFaceDirection(ACTOR_GARET, FACING_SOUTH_SOUTHEAST, 0);
    fdScriptWait(40);
    fdActorFaceDirection(ACTOR_GARET, FACING_EAST_NORTHEAST, 0);
    fdScriptWait(10);
    // "We've got a long way to go if we're gonna make it out of here."
    fdScriptShowMessageThenWait(ACTOR_GARET, 0, 10);
    fdActorSetAnimationAndWait(ACTOR_PARTY_LEADER, ANIM_NOD);
    fdScriptWait(10);

    // A violent tremor throws them aside.
    sySoundPlay(MUS_DUNGEON_THEME);
    scSolSanctumEruptionSetPaleTint(1, 4, 0);
    sparkles->stopped = 0;
    fdMapGridSetShake(5, 5, 1);
    fdScriptWait(10);
    scSolSanctumEruptionSetPaleTint(0, 40, 0);
    fdActorSetSpeed(ACTOR_PARTY_LEADER, 2);
    fdActorSetSpeed(ACTOR_GARET, 2);
    fdActorJump(ACTOR_PARTY_LEADER, 6, 0);
    fdActorJump(ACTOR_GARET, 6, 0);
    fdActorSetDestination(ACTOR_PARTY_LEADER, 243, 144);
    fdActorSetDestination(ACTOR_GARET, 202, 144);
    fdActorWaitForMoveById(ACTOR_PARTY_LEADER);
    fdScriptWait(20);
    sparkles->stopped = 1;
    fdMapGridSetShake(1, 1, 1);
    fdScriptWait(60);
    fdActorShowEmote(ACTOR_PARTY_LEADER, EMOTE_IN_FRONT | EMOTE_WINCE, 0);
    fdActorShowEmote(ACTOR_GARET, EMOTE_IN_FRONT | EMOTE_WINCE, 0);
    fdScriptWait(80);
    fdActorSetSpeed(ACTOR_PARTY_LEADER, 0.4);
    fdActorSetSpeed(ACTOR_GARET, 0.4);
    fdActorWalkTo(ACTOR_GARET, 220, 150);
    fdActorWalkToAndWait(ACTOR_PARTY_LEADER, 246, 150);
    fdActorSetAnimation(ACTOR_GARET, ANIM_STAND);
    fdActorFaceDirection(ACTOR_PARTY_LEADER, FACING_WEST, 0);
    fdActorFaceDirection(ACTOR_GARET, FACING_WEST_SOUTHWEST, 0);
    fdScriptWait(60);
    fdActorRunRepeatedMotion(ACTOR_GARET, 2);
    fdScriptWait(10);
    fdActorFaceDirection(ACTOR_GARET, FACING_SOUTH_SOUTHEAST, 0);
    fdScriptWait(40);
    // "We're in big trouble..."
    fdScriptOpenMessage(ACTOR_GARET, 0);
    if (fdScriptAskYesNoWithActorAnimation(ACTOR_PARTY_LEADER, 0) == 0)
    {
        fdActorFaceDirection(ACTOR_GARET, FACING_EAST_SOUTHEAST, 0);
        fdScriptWait(10);
        fdActorSetAnimationAndWait(ACTOR_GARET, ANIM_NOD);
    }
    else
    {
        fdActorFaceDirection(ACTOR_GARET, FACING_EAST_SOUTHEAST, 0);
        fdScriptWait(10);
        fdActorSetAnimation(ACTOR_GARET, ANIM_SHAKE_HEAD);
        fdScriptSetMessageId(MsgSolSanctumQuitActingTough);
    }
    fdScriptWait(20);
    // Yes: "Let's get out of here..." No: "Quit acting so tough! Let's get out
    // of here!"
    fdScriptShowMessage(ACTOR_GARET, 0);

    // The Wise One drifts in from the west as Garet walks off and calls Isaac.
    fdActorSetPos(ACTOR_WISE_ONE, 110, 152);
    sySynch(1);
    fdActorSetSpeed(ACTOR_WISE_ONE, 1.2);
    fdActorSetDestination(ACTOR_WISE_ONE, 171, 152);
    fdActorFaceDirection(ACTOR_WISE_ONE, FACING_EAST, 0);
    fdActorSetSpriteFlags(fdActorGet(ACTOR_WISE_ONE), SPRITE_FLAG_SHADOW);
    fdActorSetSpeed(ACTOR_GARET, 1);
    fdActorWalkTo(ACTOR_GARET, 217, 182);
    fdActorFaceDirection(ACTOR_PARTY_LEADER, FACING_WEST_SOUTHWEST, 0);
    fdScriptWait(10);
    fdCameraSetSpeed(2);
    fdCameraMoveTo(217, CAMERA_KEEP, 176, 1);
    fdCameraWaitForMove();
    fdScriptWait(20);
    fdActorSetAttachedEffect(ACTOR_PARTY_LEADER,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    fdScriptWait(20);
    fdActorJump(ACTOR_PARTY_LEADER, 2, 0);
    fdScriptWait(10);
    fdActorJump(ACTOR_PARTY_LEADER, 4, 0);
    fdScriptWait(30);
    fdActorShowEmote(ACTOR_GARET, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 0);
    fdActorSetAnimation(ACTOR_GARET, ANIM_STAND);
    fdScriptWait(40);
    fdActorFaceDirection(ACTOR_GARET, FACING_SOUTHEAST, 0);
    fdScriptWait(4);
    fdActorWalkToAndWait(ACTOR_GARET, 231, 175);
    fdActorFaceDirection(ACTOR_GARET, FACING_NORTHEAST, 0);
    fdScriptSetMessageId(MsgSolSanctumOverHere);
    // "Hey, Isaac... Isaac, I'm over here. Come on, we've gotta go."
    fdScriptShowMessage(ACTOR_GARET, 0);
    fdScriptWait(40);
    fdActorShowEmote(ACTOR_GARET, EMOTE_IN_FRONT | EMOTE_QUESTION, 0);
    fdScriptWait(40);
    fdActorFaceDirection(ACTOR_GARET, FACING_NORTHWEST, 0);
    fdScriptWait(60);
    fdActorStartRepeatedMotion(ACTOR_GARET, 1);
    fdActorSetAttachedEffect(ACTOR_GARET,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    fdScriptWait(40);

    scSolSanctumEruptionSetPaleTint(1, 20, 0);
    sparkles->stopped = 0;
    fdMapGridSetShake(1, 1, 1);
    fdScriptWait(40);
    fdActorStartRepeatedMotion(ACTOR_PARTY_LEADER, 2);
    fdActorStartRepeatedMotion(ACTOR_GARET, 2);
    sySoundPlay(SOUND_FADE_OUT_ACTION_SE);
    fdPaletteFadeApplyTarget(PALETTE_TINT_NONE, PALETTES_BG);
    fdPaletteFadeStartInterpolation(40);
    sparkles->stopped = 1;
    fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
    fdScriptWait(120);
    // "Why are you standing there?"
    fdScriptShowMessage(ACTOR_WISE_ONE, 0);
    fdScriptWait(20);
    fdActorShowEmote(ACTOR_PARTY_LEADER, EMOTE_IN_FRONT | EMOTE_WINCE, 0);
    fdActorShowEmote(ACTOR_GARET, EMOTE_IN_FRONT | EMOTE_WINCE, 0);
    fdScriptWait(100);
    // "This place has become dangerous..."
    fdScriptShowMessage(ACTOR_WISE_ONE, 0);
    fdScriptWait(20);
    scSolSanctumEruptionSetPaleTint(1, 10, 0);
    sparkles->stopped = 0;
    fdMapGridSetShake(2, 2, 1);
    fdScriptWait(20);
    fdActorSetSpeed(ACTOR_PARTY_LEADER, 2);
    fdActorSetSpeed(ACTOR_GARET, 2);
    fdActorGet(ACTOR_PARTY_LEADER)->steeringFlags &= ~ACTOR_FACES_MOTION;
    fdActorGet(ACTOR_GARET)->steeringFlags        &= ~ACTOR_FACES_MOTION;
    fdActorJump(ACTOR_PARTY_LEADER, 4, 0);
    fdActorJump(ACTOR_GARET, 4, 0);
    fdActorSetDestination(ACTOR_PARTY_LEADER, 256, 150);
    fdActorSetDestination(ACTOR_GARET, 231, 180);
    fdActorWaitForMoveById(ACTOR_GARET);
    scSolSanctumEruptionSetPaleTint(0, 40, 0);
    fdScriptWait(20);
    fdActorGet(ACTOR_PARTY_LEADER)->steeringFlags |= ACTOR_FACES_MOTION;
    fdActorGet(ACTOR_GARET)->steeringFlags        |= ACTOR_FACES_MOTION;
    fdActorStartRepeatedMotion(ACTOR_PARTY_LEADER, 2);
    fdActorRunRepeatedMotion(ACTOR_GARET, 2);
    fdScriptWait(40);
    fdActorShowEmote(ACTOR_GARET, EMOTE_IN_FRONT | EMOTE_ANGER_VEIN, 0);
    fdScriptWait(40);
    // "You're the dangerous one!"
    fdScriptShowMessage(ACTOR_GARET, 0);
    fdScriptWait(20);
    fdActorShowEmote(ACTOR_WISE_ONE, EMOTE_IN_FRONT | EMOTE_QUESTION, 0);
    fdScriptWait(60);
    fdActorFaceDirection(ACTOR_PARTY_LEADER, FACING_SOUTH_SOUTHWEST, 0);
    fdActorFaceDirection(ACTOR_GARET, FACING_NORTH_NORTHEAST, 0);
    fdScriptWait(20);
    fdActorFaceDirection(ACTOR_PARTY_LEADER, FACING_WEST, 0);
    fdActorFaceDirection(ACTOR_GARET, FACING_NORTH_NORTHWEST, 0);
    fdScriptWait(10);

    // The floor by the Wise One starts to break up; the Wise One glows and
    // holds it together with Psynergy.
    sySoundPlay(SE_TREMOR);
    sySetTickEvent(scSolSanctumEruptionFlickerFirstCollapseTiles,
                   EVENT_PASS_TICK);
    fdScriptWait(10);
    fdActorShowEmote(ACTOR_WISE_ONE, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 0);
    fdScriptWait(40);
    fdCameraSetSpeed(1);
    fdCameraMoveTo(186, CAMERA_KEEP, 166, 1);
    fdActorSetDestination(ACTOR_WISE_ONE, 130, 113);
    fdActorWaitForMoveById(ACTOR_WISE_ONE);
    fdActorFaceDirection(ACTOR_WISE_ONE, FACING_SOUTH_SOUTHEAST, 0);
    fdScriptWait(20);
    sparkles->stopped = 0;
    fdMapGridSetShake(2, 2, 1);
    fdPaletteFadeApplyTarget(PALETTE_TINT_CUSTOM | RGB(30, 12, 4), PALETTES_BG);
    fdPaletteFadeStartInterpolation(20);
    fdScriptWait(20);
    scStartScriptPsynergy();
    fdActorSetAnimationAndWait(ACTOR_WISE_ONE, WISE_ONE_ANIMATION_LOWER_EYE);
    for (i = 0; i < 40; i++)
    {
        scSolSanctumEruptionFlashWiseOne(wiseOne);
        sySynch(1);
    }
    sySetTickEvent(scSolSanctumEruptionUpdateWiseOnePalette, EVENT_PASS_TICK);
    fdPaletteFadeApplyTarget(PALETTE_TINT_NONE, PALETTES_BG);
    fdPaletteFadeStartInterpolation(60);
    fdScriptWait(30);
    sySoundPlay(SOUND_FADE_OUT_ACTION_SE);
    syCloseEvent(scSolSanctumEruptionFlickerFirstCollapseTiles);
    fdMapGridSetShake(1, 1, 1);
    flickerDelay = 16;
    while (flickerDelay--)
    {
        scSolSanctumEruptionDrawFirstCollapseTiles(0);
        sySynch(flickerDelay);
        scSolSanctumEruptionDrawFirstCollapseTiles(1);
        sySynch(flickerDelay);
    }
    scSolSanctumEruptionDrawFirstCollapseTiles(0);
    sparkles->stopped = 1;
    fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
    fdMapGridWaitForShakeToSettle();
    scSolSanctumEruptionStopWiseOnePalette();
    fdScriptWait(60);
    // "The volcano will soon erupt... I cannot hold it long."
    fdScriptShowMessage(ACTOR_WISE_ONE, 0);
    fdScriptWait(40);
    fdActorShowEmote(ACTOR_PARTY_LEADER, EMOTE_IN_FRONT | EMOTE_WINCE, 0);
    fdActorShowEmote(ACTOR_GARET, EMOTE_IN_FRONT | EMOTE_WINCE, 0);
    fdScriptWait(60);
    fdCameraSetSpeed(1);
    fdCameraMoveTo(218, CAMERA_KEEP, 181, 1);
    fdActorSetSpeed(ACTOR_WISE_ONE, 1);
    fdActorSetDestination(ACTOR_WISE_ONE, 169, 151);
    fdActorWaitForMoveById(ACTOR_WISE_ONE);
    fdScriptWait(10);
    fdActorFaceDirection(ACTOR_WISE_ONE, FACING_EAST_SOUTHEAST, 0);
    fdScriptWait(40);
    // "You must leave this place."
    fdScriptShowMessage(ACTOR_WISE_ONE, 0);
    fdScriptWait(20);
    fdActorFaceDirection(ACTOR_PARTY_LEADER, FACING_SOUTH_SOUTHWEST, 0);
    fdActorFaceDirection(ACTOR_GARET, FACING_NORTH_NORTHEAST, 0);
    fdScriptWait(40);
    fdActorFaceDirection(ACTOR_WISE_ONE, FACING_EAST_NORTHEAST, 0);
    fdScriptWait(10);
    fdActorFaceDirection(ACTOR_PARTY_LEADER, FACING_WEST_SOUTHWEST, 0);
    fdActorFaceDirection(ACTOR_GARET, FACING_NORTH_NORTHWEST, 0);
    fdCameraMoveTo(224, CAMERA_KEEP, 158, 1);
    fdCameraWaitForMove();
    // Lights rise at the chamber's first corner.
    scSolSanctumEruptionRaiseElementalLights(CHAMBER_NORTHWEST);
    fdActorRunRepeatedMotion(ACTOR_WISE_ONE, 2);
    fdScriptWait(20);
    // "The Elemental Djinn... They have returned..."
    fdScriptShowMessage(ACTOR_WISE_ONE, 0);
    fdScriptWait(40);
    // "Take out the Elemental Star..."
    fdScriptOpenMessage(ACTOR_WISE_ONE, 0);
    if (fdScriptAskYesNoWithActorAnimation(ACTOR_PARTY_LEADER, 0) == 0)
    {
        fdScriptWait(40);
    }
    else
    {
        // "Isaac cannot resist."
        mnFieldMessageShow(MsgSolSanctumCannotResist, 1);
        fdScriptWait(40);
    }

    starOrigin = fdActorGet(ACTOR_PARTY_LEADER);
    star       = scFieldActorCreate(SPRITE_BLANK,
                                    starOrigin->x.fixed,
                                    starOrigin->y.fixed + toFIXED(36),
                                    starOrigin->z.fixed);
    if (star != NULL)
    {
        glyph =
            syHeapSlotAllocate(HEAP_SLOT_ICON_TRANSFER, sizeof(ICON_TRANSFER));
        starSprite                  = star->sprite;
        starSprite->flags           = 0;
        starSprite->count           = 0;
        starSprite->image.fullColor = 0;
        starSprite->image.palette   = 0;
        starSprite->image.priority  = 1;
        mnIconDrawItem(ITEM_MARS_STAR);
        syVRAMCacheLoad(starSprite->slot, ICON_TILE_BYTES, glyph->tiles);
        syHeapSlotRelease(HEAP_SLOT_ICON_TRANSFER);
        fdActorSetAnimation(ACTOR_PARTY_LEADER, ANIM_LEADER_ARMS_RAISED);
        fdItemDisplayShowPicture(star,
                                 ITEM_DISPLAY_SPARKLES | ITEM_DISPLAY_RAISED);
        fdActorSetAnimation(ACTOR_PARTY_LEADER, ANIM_LEADER_ARMS_RAISED);
    }
    scSolSanctumEruptionSetPaleTint(1, 20, 0);
    for (i = 0; i < 24; i++)
    {
        scSolSanctumEruptionFlashWiseOne(wiseOne);
        sySynch(1);
        scSolSanctumEruptionFlashWiseOne(wiseOne);
        sySynch(1);
        star->scaleX = toFIXED(2) / 5;
        star->scaleY = toFIXED(2) / 5;
        scSolSanctumEruptionFlashWiseOne(wiseOne);
        sySynch(1);
        scSolSanctumEruptionFlashWiseOne(wiseOne);
        sySynch(1);
        star->scaleX = toFIXED(1);
        star->scaleY = toFIXED(1);
    }
    fdActorSetSpriteColorById(ACTOR_WISE_ONE, SPRITE_COLOR_NORMAL);
    scSolSanctumEruptionSetPaleTint(0, 20, 0);
    fdScriptSetMessageId(MsgSolSanctumReturnStarToBag);
    // "Return it to its bag."
    fdScriptShowMessageThenWait(ACTOR_WISE_ONE, 0, 20);
    if (star != NULL)
    {
        fdActorRelease(star);
    }
    fdActorSetAnimation(ACTOR_PARTY_LEADER, ANIM_STAND);
    fdScriptWait(20);
    fdActorFaceDirection(ACTOR_PARTY_LEADER, FACING_WEST, 0);
    fdActorFaceDirection(ACTOR_GARET, FACING_NORTHWEST, 60);
    // "The Elemental Stars are... moving away from here..."
    fdScriptShowMessage(ACTOR_WISE_ONE, 0);
    fdScriptWait(40);

    // The camera visits the other three corners as lights rise there.
    fdActorFaceDirection(ACTOR_WISE_ONE, FACING_SOUTH, 0);
    fdCameraSetSpeed(4);
    scSolSanctumEruptionFadeCameraTo(232, 464);
    scSolSanctumEruptionRaiseElementalLights(CHAMBER_SOUTHWEST);
    // "Without the power of the Elemental Stars to contain it, the magma flows
    // freely once again, and this chamber is collapsing."
    fdScriptShowMessage(ACTOR_WISE_ONE, 0);
    scSolSanctumEruptionFadeCameraTo(711, 144);
    scSolSanctumEruptionRaiseElementalLights(CHAMBER_NORTHEAST);
    // "There will be no chamber for the Elemental Stars to return to..."
    fdScriptShowMessage(ACTOR_WISE_ONE, 0);
    scSolSanctumEruptionFadeCameraTo(711, 464);
    scSolSanctumEruptionRaiseElementalLights(CHAMBER_SOUTHEAST);
    // "The world will be exposed to the threat of Alchemy."
    fdScriptShowMessage(ACTOR_WISE_ONE, 0);
    fdActorFaceDirection(ACTOR_WISE_ONE, FACING_EAST_SOUTHEAST, 0);
    fdActorSetPos(ACTOR_GARET, 582, 345);
    fdScriptWait(20);
    // "Alchemy? A threat?"
    fdScriptShowMessage(ACTOR_GARET, 0);
    fdActorSetPos(ACTOR_GARET, 231, 180);
    fdActorFaceDirection(ACTOR_GARET, FACING_NORTH_NORTHWEST, 0);
    sySynch(20);
    // Back with the party.
    scSolSanctumEruptionFadeCameraTo(219, 171);
    // "It can be a dangerous power if it is misused..."
    fdScriptShowMessage(ACTOR_WISE_ONE, 0);
    fdScriptWait(10);
    fdActorStartRepeatedMotion(ACTOR_PARTY_LEADER, 2);
    fdActorRunRepeatedMotion(ACTOR_GARET, 2);
    // "If the Elemental Stars ignite the flames of the four lighthouses, that
    // power will be released."
    fdScriptShowMessage(ACTOR_WISE_ONE, 0);
    fdScriptWait(20);
    // "As long as the four lighthouses remain unlit..."
    fdScriptShowMessage(ACTOR_WISE_ONE, 0);
    fdScriptWait(40);

    sparkles->stopped = 0;
    fdMapGridSetShake(4, 4, 1);
    fdPaletteFadeApplyTarget(PALETTE_TINT_CUSTOM | RGB(30, 12, 4), PALETTES_BG);
    fdPaletteFadeStartInterpolation(20);
    fdScriptWait(20);
    // The floor breaks up again in two places; the Wise One floats to each and
    // holds it together.
    sySoundPlay(SE_TREMOR);
    sySetTickEvent(scSolSanctumEruptionFlickerSecondCollapseTiles,
                   EVENT_PASS_TICK);
    fdScriptWait(20);
    fdCameraSetSpeed(1);
    fdCameraMoveTo(184, CAMERA_KEEP, 132, 1);
    fdActorJump(ACTOR_PARTY_LEADER, 6, 0);
    fdActorJump(ACTOR_GARET, 6, 0);
    fdActorGet(ACTOR_PARTY_LEADER)->steeringFlags &= ~ACTOR_FACES_MOTION;
    fdActorGet(ACTOR_GARET)->steeringFlags        &= ~ACTOR_FACES_MOTION;
    fdActorSetDestination(ACTOR_PARTY_LEADER, 245, 145);
    fdActorSetDestination(ACTOR_GARET, 215, 168);
    fdActorWaitForMoveById(ACTOR_GARET);
    fdScriptWait(80);
    fdActorGet(ACTOR_PARTY_LEADER)->steeringFlags |= ACTOR_FACES_MOTION;
    fdActorGet(ACTOR_GARET)->steeringFlags        |= ACTOR_FACES_MOTION;
    fdActorSetDestination(ACTOR_WISE_ONE, 184, 87);
    fdActorWaitForMoveById(ACTOR_WISE_ONE);
    fdActorFaceDirection(ACTOR_WISE_ONE, FACING_SOUTH, 0);
    fdScriptWait(20);
    fdActorSetAnimationAndWait(ACTOR_WISE_ONE, WISE_ONE_ANIMATION_LOWER_EYE);
    for (i = 0; i < 40; i++)
    {
        scSolSanctumEruptionFlashWiseOne(wiseOne);
        sySynch(1);
    }
    sySetTickEvent(scSolSanctumEruptionUpdateWiseOnePalette, EVENT_PASS_TICK);
    fdPaletteFadeApplyTarget(PALETTE_TINT_NONE, PALETTES_BG);
    fdPaletteFadeStartInterpolation(60);
    fdScriptWait(30);
    sySoundPlay(SOUND_FADE_OUT_ACTION_SE);
    syCloseEvent(scSolSanctumEruptionFlickerSecondCollapseTiles);
    fdMapGridSetShake(2, 2, 1);
    flickerDelay = 8;
    while (flickerDelay--)
    {
        scSolSanctumEruptionDrawSecondCollapseTiles(0);
        sySynch(flickerDelay);
        scSolSanctumEruptionDrawSecondCollapseTiles(1);
        sySynch(flickerDelay);
    }
    scSolSanctumEruptionDrawSecondCollapseTiles(0);
    fdMapGridSetShake(1, 1, 1);
    scSolSanctumEruptionStopWiseOnePalette();
    fdScriptWait(60);

    fdMapGridSetShake(4, 4, 1);
    fdPaletteFadeApplyTarget(PALETTE_TINT_CUSTOM | RGB(30, 12, 4), PALETTES_BG);
    fdPaletteFadeStartInterpolation(20);
    fdScriptWait(20);
    sySoundPlay(SE_TREMOR);
    sySetTickEvent(scSolSanctumEruptionFlickerFirstCollapseTiles,
                   EVENT_PASS_TICK);
    fdScriptWait(40);
    fdActorMoveToAndWait(ACTOR_WISE_ONE, 127, 110);
    fdActorFaceDirection(ACTOR_WISE_ONE, FACING_SOUTH, 0);
    fdScriptWait(20);
    fdActorSetAnimationAndWait(ACTOR_WISE_ONE, WISE_ONE_ANIMATION_LOWER_EYE);
    for (i = 0; i < 40; i++)
    {
        scSolSanctumEruptionFlashWiseOne(wiseOne);
        sySynch(1);
    }
    sySetTickEvent(scSolSanctumEruptionUpdateWiseOnePalette, EVENT_PASS_TICK);
    fdPaletteFadeApplyTarget(PALETTE_TINT_NONE, PALETTES_BG);
    fdPaletteFadeStartInterpolation(60);
    sySoundPlay(SOUND_FADE_OUT_ACTION_SE);
    fdScriptWait(30);
    syCloseEvent(scSolSanctumEruptionFlickerFirstCollapseTiles);
    fdMapGridSetShake(2, 2, 1);
    flickerDelay = 8;
    while (flickerDelay--)
    {
        scSolSanctumEruptionDrawFirstCollapseTiles(0);
        sySynch(flickerDelay);
        scSolSanctumEruptionDrawFirstCollapseTiles(1);
        sySynch(flickerDelay);
    }
    scSolSanctumEruptionDrawFirstCollapseTiles(0);
    fdMapGridSetShake(1, 1, 1);
    sySoundPlay(SE_TREMOR);
    sySoundPlay(MUS_MOUNT_ALEPH_ERUPTS);
    fdMapGridSetShake(4, 4, 1);
    fdPaletteFadeApplyTarget(PALETTE_TINT_CUSTOM | RGB(30, 12, 4), PALETTES_BG);
    fdPaletteFadeStartInterpolation(20);
    fdScriptWait(20);
    sySoundPlay(SE_TREMOR);
    sySetTickEvent(scSolSanctumEruptionFlickerSecondCollapseTiles,
                   EVENT_PASS_TICK);
    scSolSanctumEruptionStopWiseOnePalette();
    fdScriptWait(60);
    fdActorMoveToAndWait(ACTOR_WISE_ONE, 184, 87);
    fdActorFaceDirection(ACTOR_WISE_ONE, FACING_SOUTH, 0);
    fdScriptWait(10);
    scSolSanctumEruptionStopWiseOnePalette();
    sySoundPlay(SE_RUMBLE);
    fdScriptWait(100);
    fdActorShowEmote(ACTOR_PARTY_LEADER, EMOTE_IN_FRONT | EMOTE_WINCE, 0);
    fdActorShowEmote(ACTOR_GARET, EMOTE_IN_FRONT | EMOTE_WINCE, 0);
    fdScriptWait(60);
    // "The volcano... It's erupting... Flee, now!"
    fdScriptShowMessage(ACTOR_WISE_ONE, 0);
    fdActorRunRepeatedMotion(ACTOR_GARET, 3);
    // "But how..."
    fdScriptShowMessage(ACTOR_GARET, 0);
    fdScriptWait(20);
    sySoundPlay(SOUND_FADE_OUT_ACTION_SE);
    fdActorFaceDirection(ACTOR_WISE_ONE, FACING_SOUTH_SOUTHEAST, 0);
    fdScriptWait(20);
    // "Ah. I see. I will help you..."
    fdScriptShowMessage(ACTOR_WISE_ONE, 0);
    fdScriptWait(20);
    // The Wise One glows and the chamber fades to white.
    for (i = 0; i < 40; i++)
    {
        scSolSanctumEruptionFlashWiseOne(wiseOne);
        sySynch(1);
    }
    sySetTickEvent(scSolSanctumEruptionUpdateWiseOnePalette, EVENT_PASS_TICK);
    fdScriptWait(20);
    fdPaletteFadeApplyTarget(RGB_WHITE, PALETTES_SPRITES);
    fdPaletteFadeStartInterpolation(60);
    sySynch(100);
    fdPaletteFadeApplyTarget(RGB_WHITE, PALETTES_BG);
    fdPaletteFadeStartInterpolation(60);
    sySynch(60);
    syCloseEvent(scSolSanctumEruptionUpdateWiseOnePalette);
    sparkles->stopped = 1;
    fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
    fdMapGridWaitForShakeToSettle();
    scEndScriptPsynergy();
    gmFlagSet(FLAG_SOL_SANCTUM_ERUPTED);
    gmFlagSet(FLAG_SOL_SANCTUM_STAR_ROOM_COLLAPSED);
    syImportScriptSetExitRequest(
        SOL_SANCTUM_ERUPTION_TO_SOL_SANCTUM_LUNA_SOL_ROOMS);
    // No other routine sets or tests the first system flag, so this changes
    // nothing in the game.
    gmFlagSet(FLAG_SYSTEM_FIRST);
}

// Places an actor before the star, facing south, and draws it above the chamber
// floor.
static void scSolSanctumEruptionPlaceBeforeStar(Sint32 actorId)
{
    ACTOR *actor;

    actor = fdActorGet(actorId);
    fdActorSetPos(actorId, 232, 125);
    actor->facing = FACING_SOUTH;
    fdActorSetSpritePriority(actorId, 3);
}

// Draws the patch of floor that breaks up first, by the Wise One, broken or
// whole. The patch is on the overhead layer, whose metatiles start at the map's
// (56, 0): its metatiles (7, 7) to (8, 9), under where the Wise One floats.
// Broken takes the metatiles the middle layer keeps at the same place (from the
// map's (0, 40)); whole takes the overhead layer's own spare metatiles.
static void scSolSanctumEruptionDrawFirstCollapseTiles(Sint32 broken)
{
    if (broken != 0)
    {
        fdMapGridCopyMetatilesTo(8, 47, 64, 7, 1, 1);
        fdMapGridCopyMetatilesTo(7, 48, 63, 8, 2, 1);
        fdMapGridCopyMetatilesTo(7, 49, 63, 9, 2, 1);
    }
    else
    {
        fdMapGridCopyMetatilesTo(56, 0, 64, 7, 1, 1);
        fdMapGridCopyMetatilesTo(56, 0, 63, 8, 1, 1);
        fdMapGridCopyMetatilesTo(56, 0, 63, 9, 2, 1);
        fdMapGridCopyMetatilesTo(58, 25, 64, 8, 1, 1);
    }
    fdMapGridCenterOnFollowedPoint();
}

// Draws the patch of floor that breaks up second, broken or whole: the overhead
// layer's metatiles (9, 5) to (11, 7), north east of the first patch, again
// from the middle layer's metatiles at the same place or from the overhead
// layer's spare metatiles.
static void scSolSanctumEruptionDrawSecondCollapseTiles(Sint32 broken)
{
    if (broken != 0)
    {
        fdMapGridCopyMetatilesTo(9, 45, 65, 5, 2, 2);
        fdMapGridCopyMetatilesTo(11, 46, 67, 6, 1, 2);
    }
    else
    {
        fdMapGridCopyMetatilesTo(89, 2, 65, 5, 2, 2);
        fdMapGridCopyMetatilesTo(102, 32, 67, 6, 1, 2);
    }
    fdMapGridCenterOnFollowedPoint();
}

// The first patch of floor breaking up: every other tick it is drawn broken or
// whole at random.
static void scSolSanctumEruptionFlickerFirstCollapseTiles(void)
{
    if ((TickCount & 1) == 0)
    {
        if (syMathRemainderUnsigned(syRandomNext(), 100) > 50)
        {
            scSolSanctumEruptionDrawFirstCollapseTiles(1);
        }
        else
        {
            scSolSanctumEruptionDrawFirstCollapseTiles(0);
        }
    }
}

// The second patch of floor breaking up, as the first.
static void scSolSanctumEruptionFlickerSecondCollapseTiles(void)
{
    if ((TickCount & 1) == 0)
    {
        if (syMathRemainderUnsigned(syRandomNext(), 100) > 50)
        {
            scSolSanctumEruptionDrawSecondCollapseTiles(1);
        }
        else
        {
            scSolSanctumEruptionDrawSecondCollapseTiles(0);
        }
    }
}

// Tints the chamber and raises ten lights, one after another, at one of its
// four corners, then waits until the last has risen out of view.
static void scSolSanctumEruptionRaiseElementalLights(Uint32 corner)
{
    Uint32  lightIndex, clear;
    FIXED   x;
    Sint32  y;
    FIXED   z;
    Sint32 *origin;
    ACTOR  *actor;
    SPR    *sprite;

    for (lightIndex = 0; lightIndex < CRYSTAL_COUNT; lightIndex++)
        fdActorReleaseById(lightIndex + ACTOR_FIRST_CRYSTAL);
    switch (corner)
    {
        case CHAMBER_NORTHWEST:
            fdPaletteFadeApplyTarget(PALETTE_TINT_BLEND | RGB(18, 14, 14),
                                     PALETTES_BG);
            break;
        case CHAMBER_SOUTHWEST:
            fdPaletteFadeApplyTarget(PALETTE_TINT_BLEND | RGB(18, 14, 18),
                                     PALETTES_BG);
            break;
        case CHAMBER_NORTHEAST:
            fdPaletteFadeApplyTarget(PALETTE_TINT_BLEND | RGB(14, 18, 18),
                                     PALETTES_BG);
            break;
        case CHAMBER_SOUTHEAST:
            fdPaletteFadeApplyTarget(PALETTE_TINT_BLEND | RGB(18, 18, 14),
                                     PALETTES_BG);
            break;
    }
    fdPaletteFadeStartInterpolation(60);
    sySoundPlay(SE_RISING_CHIMES);
    lightIndex = 0;
    // FAKEMATCH(temporary): clear, the 0 held in a local for the timer, motion
    // and sprite flags; as 0 at each store.
    clear      = lightIndex;
    for (origin = &EruptionRisingLightOrigins[0];
         lightIndex < RISING_LIGHT_COUNT;
         lightIndex++, origin += 2)
    {
        x = origin[0];
        y = origin[1];
        z = 0;
        switch (corner)
        {
            case CHAMBER_NORTHWEST:
                x += toFIXED(232);
                z  = toFIXED(144);
                break;
            case CHAMBER_SOUTHWEST:
                x += toFIXED(232);
                z  = toFIXED(464);
                break;
            case CHAMBER_NORTHEAST:
                x += toFIXED(711);
                z  = toFIXED(144);
                break;
            case CHAMBER_SOUTHEAST:
                x += toFIXED(711);
                z  = toFIXED(464);
                break;
        }
        RisingLightTimers[lightIndex] = clear;
        actor                    = scFieldActorCreate(SPRITE_PARTICLE, x, y, z);
        RisingLights[lightIndex] = actor;
        actor->motionFlags       = clear;
        sprite                   = actor->sprite;
        sprite->flags            = clear;
        sprite->image.priority   = 1;
        fdActorSelectAnimation(actor, PARTICLE_ANIMATION_GROW_AND_FLICKER);
        sySynch(6);
    }
    if (corner == CHAMBER_NORTHWEST)
    {
        fdActorShowEmote(
            ACTOR_PARTY_LEADER, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 0);
        fdActorShowEmote(ACTOR_GARET, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 0);
    }
    sySynch(20);
    sySetTickEvent(scSolSanctumEruptionUpdateElementalLights, EVENT_PASS_TICK);
    sySoundPlay(SE_GLITTER);
    // The lights rise in turn, six ticks apart.
    RisingLightTimers[0] = 1;
    sySynch(6);
    RisingLightTimers[1] = 1;
    sySynch(6);
    RisingLightTimers[2] = 1;
    sySynch(6);
    RisingLightTimers[3] = 1;
    sySynch(6);
    RisingLightTimers[4] = 1;
    sySynch(6);
    RisingLightTimers[5] = 1;
    sySynch(6);
    RisingLightTimers[6] = 1;
    sySynch(6);
    RisingLightTimers[7] = 1;
    sySynch(6);
    RisingLightTimers[8] = 1;
    sySynch(6);
    RisingLightTimers[9] = 1;
    sySynch(6);
    for (;;)
    {
        for (lightIndex = 0; lightIndex < RISING_LIGHT_COUNT; lightIndex++)
        {
            if (RisingLightTimers[lightIndex] != 0)
            {
                lightIndex = LIGHT_SCAN_STILL_ACTIVE;
                break;
            }
        }
        if (lightIndex != LIGHT_SCAN_STILL_ACTIVE)
            break;
        sySynch(1);
    }
    sySynch(40);
    syCloseEvent(scSolSanctumEruptionUpdateElementalLights);
    fdPaletteFadeApplyTarget(PALETTE_TINT_NONE, PALETTES_BG);
    fdPaletteFadeStartInterpolation(40);
}

// Stretches each active light for ELEMENTAL_LIGHT_STRETCH_TICKS, then lifts it
// out of view.
static void scSolSanctumEruptionUpdateElementalLights(void)
{
    Uint32 lightIndex;
    Uint32 age;
    ACTOR *actor;

    for (lightIndex = 0; lightIndex < RISING_LIGHT_COUNT; lightIndex++)
    {
        age = RisingLightTimers[lightIndex];
        if (age != 0)
        {
            actor = RisingLights[lightIndex];
            if (age <= ELEMENTAL_LIGHT_STRETCH_TICKS)
            {
                actor->scaleX  -= ELEMENTAL_LIGHT_SCALE_X_DECREASE;
                actor->scaleY  += toFIXED(1) / 2;
                actor->y.fixed += toFIXED(3) / 10;
                actor->targetY += toFIXED(3) / 10;
            }
            else
            {
                actor->y.fixed += toFIXED(20);
                actor->targetY += toFIXED(20);
            }
            age                           = RisingLightTimers[lightIndex] + 1;
            RisingLightTimers[lightIndex] = age;
            if (age > ELEMENTAL_LIGHT_TICKS)
            {
                RisingLightTimers[lightIndex] = 0;
            }
        }
    }
}

// Fades out, moves the camera and its focus actor, then fades back in.
static void scSolSanctumEruptionFadeCameraTo(Sint32 x, Sint32 z)
{
    ACTOR *center;

    center  = fdCameraGetActor();
    z      *= toFIXED(1);
    x      *= toFIXED(1);
    fdCameraMoveWithinMapBounds(x, CAMERA_KEEP, z, 1);
    fdPaletteFadeApplyTarget(RGB(0, 0, 0), PALETTES_ALL);
    fdPaletteFadeStartInterpolation(20);
    sySynch(40);
    center->x.fixed   = x;
    center->z.fixed   = z;
    center->targetX   = ACTOR_NO_TARGET;
    center->targetZ   = ACTOR_NO_TARGET;
    center->velocityX = 0;
    center->velocityZ = 0;
    sySynch(5);
    fdMapGridCenterOnFollowedPoint();
    sySynch(5);
    fdPaletteFadeApplyTarget(PALETTE_TINT_NONE, PALETTES_ALL);
    fdPaletteFadeStartInterpolation(20);
    sySynch(30);
}

// Makes the metatiles of the four statues at the chamber's corners plain floor,
// taking the metatile behavior and flags of the floor west of each, once the
// statues' metatile behaviors are saved in metatiles 10 to 13 of the map's top
// row, which nothing reads back.
static void scSolSanctumEruptionClearStatueMetatiles(void)
{
    // Mars (north west), Jupiter (south west), Mercury (north east) and Venus
    // (south east), as sol_sanctum_elemental_star_room.c places them.
    fdMapGridCopyMetatileAttributes(14, 8, 1, 1, 10, 0);
    fdMapGridCopyMetatileAttributes(14, 28, 1, 1, 11, 0);
    fdMapGridCopyMetatileAttributes(44, 8, 1, 1, 12, 0);
    fdMapGridCopyMetatileAttributes(44, 28, 1, 1, 13, 0);
    fdMapGridCopyMetatileAttributes(13, 8, 1, 1, 14, 8);
    fdMapGridCopyMetatileAttributes(13, 28, 1, 1, 14, 28);
    fdMapGridCopyMetatileAttributes(43, 8, 1, 1, 44, 8);
    fdMapGridCopyMetatileAttributes(43, 28, 1, 1, 44, 28);
}

// Fades the backgrounds into or out of the pale tint the room flashes.
static void
scSolSanctumEruptionSetPaleTint(Sint32 enabled, Sint32 ticks, Sint32 waitTicks)
{
    if (enabled == 1)
    {
        sySoundPlay(SE_MATERIALIZE);
        fdPaletteFadeApplyTarget(PALETTE_TINT_CUSTOM | RGB(18, 18, 14),
                                 PALETTES_BG);
    }
    else
    {
        sySoundPlay(SOUND_FADE_OUT_ACTION_SE);
        fdPaletteFadeApplyTarget(PALETTE_TINT_NONE, PALETTES_BG);
    }
    fdPaletteFadeStartInterpolation(ticks);
    if (waitTicks != 0)
    {
        fdScriptWait(waitTicks);
    }
}

// Makes the Wise One flash white as it uses Psynergy, golden rings rising round
// it every sixteen ticks.
static void scSolSanctumEruptionFlashWiseOne(ACTOR *actor)
{
    if ((TickCount & 2) != 0)
    {
        fdActorSetColorMode(actor, SPRITE_COLOR_WHITE);
    }
    else
    {
        fdActorSetColorMode(actor, SPRITE_COLOR_NORMAL);
    }
    if ((TickCount & 15) == 0)
    {
        scSolSanctumEruptionRaiseGoldenRings(actor);
    }
}

// Cycles the actor through its colours swapped six ways as it glows, golden
// rings rising round it every sixteen ticks.
static void scSolSanctumEruptionCycleActorPalette(ACTOR *actor)
{
    if (TickCount & 1)
    {
        fdActorSetColorMode(actor, syMathRemainderUnsigned(TickCount >> 1, 6));
    }
    if ((TickCount & 15) == 0)
    {
        scSolSanctumEruptionRaiseGoldenRings(actor);
    }
}

#include "shared/field_effect_vertical.c"

// Sends golden rings up round the Wise One, to SE_ERUPTION_COLUMNS: two halves
// that rise together, one in front of it and one mirrored behind.
static void scSolSanctumEruptionRaiseGoldenRings(ACTOR *parent)
{
    ACTOR              *pair[2];
    ACTOR              *child;
    SPR                *sprite;
    FIELD_EFFECT_STATE *effectState = FieldEffectStateWork;
    Sint32              effectIndex;

    sySoundPlay(SE_ERUPTION_COLUMNS);
    for (effectIndex = 0; effectIndex < 2; ++effectIndex)
    {
        child             = scFieldActorCreate(SPRITE_GOLDEN_RINGS,
                                               parent->x.fixed,
                                               parent->y.fixed,
                                               parent->z.fixed);
        pair[effectIndex] = child;
        if (child != NULL)
        {
            child->groundHeight = parent->groundHeight;
            sprite              = child->sprite;
            child->motionFlags  = 0;
            child->timer        = 0;
            child->watchedActor = (ACTOR_OR_EFFECT *)parent;
            if (sprite != NULL)
            {
                fdSpriteStartAnimation(sprite, 0);
                sprite->flags = 0;
                syVRAMCacheFreeEntry(sprite->slot);
                sprite->slot             = effectState->tileSlot;
                sprite->retainCacheEntry = 1;
                sprite->image.tile =
                    (VramCacheEntries[sprite->slot].offset >> 5)
                    & OBJ_TILE_MASK;
                sprite->image.fullColor     = 0;
                sprite->image.shape         = RING_HALF_SHAPE;
                sprite->image.size          = RING_HALF_SIZE;
                sprite->entries[0]->picture = 0;
            }
        }
    }
    pair[0]->update = scFieldEffectRiseRingFrontHalf;
    pair[0]->sprite->image.priority =
        fdActorGet(ACTOR_WISE_ONE)->sprite->image.priority;
    {
        ACTOR *wiseOne                       = fdActorGet(ACTOR_WISE_ONE);
        ACTOR *risingEffect                  = pair[1];

        risingEffect->sprite->image.priority = wiseOne->sprite->image.priority;
        risingEffect->update                 = scFieldEffectRiseRingBackHalf;
        risingEffect->priorityFlags          = ACTOR_PRIORITY_UNDERFOOT;
    }
}

#include "shared/script_psynergy.c"

// Cycles the Wise One's palette while it glows.
static void scSolSanctumEruptionUpdateWiseOnePalette(void)
{
    scSolSanctumEruptionCycleActorPalette(fdActorGet(ACTOR_WISE_ONE));
}

#include "shared/sol_sanctum_elemental_star_lights.c"

// Unused: an actor script nothing starts. It sends an actor up at 6 pixels a
// tick, growing it by a 25th each tick of its loop, then sets it back to full
// size.
Sint32 SolSanctumEruptionUnusedRiseAndGrowScript[] = {
    SC_SET(SW_VELOCITY_Y, toFIXED(6)),
    SC_LABEL(1),
    SC_ADD(SW_SCALE_X, toFIXED(1) / 25),
    SC_ADD(SW_SCALE_Y, toFIXED(1) / 25),
    SC_WAIT(1),
    SC_LOOP(18, SC_TO(1)),
    SC_SET(SW_SCALE_X, toFIXED(1)),
    SC_SET(SW_SCALE_Y, toFIXED(1)),
    SC_END,
};

// clang-format off
// Where each of the ten elemental lights springs from: its x from its corner's, and its height, in
// 16.16 fixed-point pixels.
Sint32 EruptionRisingLightOrigins[] = {
    -toFIXED(6), 0,
    toFIXED(10), toFIXED(10),
    toFIXED(8), toFIXED(25),
    toFIXED(4), toFIXED(30),
    -toFIXED(5), toFIXED(20),
    toFIXED(2), toFIXED(5),
    -toFIXED(6), toFIXED(35),
    -toFIXED(8), toFIXED(15),
    toFIXED(2), toFIXED(40),
    -toFIXED(2), toFIXED(15),
};

#include "shared/sol_sanctum_star_room_entrances.c"

Uint32 SolSanctumEruptionExits[] = {
    SCENE_EXITS(SolSanctumEruption),
    SCENE_EXIT(SOL_SANCTUM_ERUPTION_TO_SOL_SANCTUM_LUNA_SOL_ROOMS, SolSanctumLunaSolRooms,
               SOL_SANCTUM_LUNA_SOL_ROOMS_FROM_SOL_SANCTUM_ERUPTION),
    SCENE_EXITS_END,
};

ACTOR_PLACE SolSanctumEruptionActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_GARET, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_SOUTH, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_JENNA, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_SOUTH, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_BLANK, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_EAST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_KRADEN, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_SOUTH, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_SATUROS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_SOUTH, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_MENARDI, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_SOUTH, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_FELIX_MASKED, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_SOUTH, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_FELIX, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_SOUTH, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_ALEX, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_SOUTH, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_WISE_ONE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_SOUTH, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_BLUE_CRYSTAL, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_EAST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_BLUE_CRYSTAL, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_EAST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_BLUE_CRYSTAL, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_EAST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_BLUE_CRYSTAL, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_EAST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_BLUE_CRYSTAL, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_EAST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_BLUE_CRYSTAL, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_EAST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_BLUE_CRYSTAL, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_EAST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_BLUE_CRYSTAL, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_EAST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_BLUE_CRYSTAL, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_EAST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_BLUE_CRYSTAL, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_EAST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_BLUE_CRYSTAL, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_EAST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_BLUE_CRYSTAL, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_EAST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_BLUE_CRYSTAL, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_EAST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_BLUE_CRYSTAL, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_EAST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_BLUE_CRYSTAL, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_EAST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_BLUE_CRYSTAL, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_EAST, TALK_FACING_PARTY, 0),
    { SCENE_TABLE_END },
};

CUE SolSanctumEruptionCues[] = {
    { CUE_TABLE_END },
};

#include "shared/sol_sanctum_star_metatiles.c"

Sint32 EruptionShardScript[] = {
    SC_CALL(scSolSanctumEruptionAlignShardToHeading),
    SC_END,
};

#include "shared/sol_sanctum_elemental_star_light_tables.c"
// clang-format on
