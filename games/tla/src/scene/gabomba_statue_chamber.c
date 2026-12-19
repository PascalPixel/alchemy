// The innermost rooms of the Gabomba Statue at Kibombo, three in this overlay:
// the small idol's chamber in the statue's head, the corridor with the lift,
// and the final chamber where the Great Gabomba speaks.
//
// In the small idol's chamber a groove runs from the idol at the north, down
// the statue's tongue between two pink drums. A ladder in the west alcove leads
// down to the room of pinions, and one in the east up to the room of the arrow
// panels behind the eyes. Once the ceremony's charges reach the statue it
// swallows the black orb, and the party comes in to find it gone
// (scGabombaStatueChamberWhereIsTheOrb): they remember it rolling up the groove
// into the hole under the idol, and Akafubu comes up the tongue behind them.
// When the party has told him where the orb went, he sets the Dragon's Eye in
// the idol, which slides east to open a passage north
// (scGabombaStatueChamberAkafubuOffersToHelp). The passage leads to a long
// corridor whose lift carries Felix down a shaft
// (scGabombaStatueChamberRideLiftDown) to the final chamber. There Akafubu
// waits before a seated idol with the orb in its hands
// (scGabombaStatueChamberAkafubuReachesChamber). Examining the idol, Felix
// hears the Great Gabomba name Akafubu witch doctor, give a message for him,
// open a hole east of the idol and give back the orb
// (scGabombaStatueChamberGabombaNamesWitchDoctor). On a later visit that hole's
// ladder leads down to the Gabomba Catacombs.
#include "item_ids.h"
#include "field/field_engine.h"
#include "flags.h"
#include "graphics/palette_buffers.h"
#include "graphics/glyph.h"
#include "scene/exits/gabomba.h"
#include "scene/exits/kibombo.h"
#include "field/map_grid.h"
#include "text/msg_ids.h"
#include "field/sprite.h"
#include "field/script_inline.h"
#include "field/field_engine_script.h"
#include "edition.h"
#include "field/actor_script.h"

// Set once Akafubu, in the final chamber, has said "I do not know..."
#define FLAG_AKAFUBU_REACHED_CHAMBER 0x8fe

// How far, in pixels, the lift goes down the shaft, a pixel a tick. The lift
// stays on screen and the map's layers move up past it.
#define LIFT_TRAVEL                  352
// The ticks over which the corridor around the lift fades into the shaft's
// brick walls, or back, a step every four ticks.
#define LIFT_BLEND_TICKS             63
// The lift's blend weight for its second target at the given step, rising one
// every four steps; the first target keeps the rest of BLEND_WEIGHT_MAX
// (BLEND_ALPHA's bottom and top).
#define LIFT_BLEND_BOTTOM(step)      (((step) + 1) / 4)
// Going down, the corridor starts fading this many pixels into the ride.
#define LIFT_DESCENT_BLEND_START     17
// Coming back up, it has faded back in this many pixels before the top.
#define LIFT_ASCENT_BLEND_END        33
// The ticks the Black Crystal rises over the idol, half a pixel a tick, as the
// Great Gabomba begins, and the tick Akafubu startles at it.
#define CRYSTAL_RISE_TICKS           80
#define AKAFUBU_STARTLED_TICK        20
// The stone door halves in the final chamber's six alcoves, three to each,
// along the path up to the idol.
#define STONE_DOOR_HALVES            18
// Set once the lift has carried Felix, while he stays on it, so that it does
// not set off again until he steps off its south edge at the top.
#define FLAG_LEADER_ON_LIFT          FLAG_SCENE_TEMP(0x06)
// Set once Felix has ridden the lift down to the foot of the shaft.
#define FLAG_LIFT_DOWN               FLAG_SCENE_TEMP(0x07)

// The small idol's chamber (SceneIdGabombaStatueChamberIdol): the seated idol,
// and Kraden ("It vanished into that hole!") and Akafubu ("Who... Who are
// you!?"); Piers's, Sheba's and Jenna's rows take their own numbers.
enum
{
    ACTOR_SEATED_IDOL = ACTOR_FIRST_PLACED,
    // The two pink drums either side of the groove where the tongue begins,
    // which turn as the black orb rolls between them.
    ACTOR_LEFT_DRUM,
    ACTOR_RIGHT_DRUM,
    ACTOR_KRADEN,
    ACTOR_AKAFUBU,
    ACTOR_BLACK_CRYSTAL // The black orb rolling up the groove into the hole, as
                        // the party remembers it, drawn as the Black Crystal's
                        // item icon.
};

// The seated idol's animations, by where the scene picks them: at rest, as the
// Great Gabomba speaks a line through it, and as its power works (as the voice
// begins, as Akafubu changes, and as the second hole opens).
enum
{
    ANIM_IDOL_AT_REST = 1,
    ANIM_IDOL_SPEAKING,
    ANIM_IDOL_WORKING_POWER
};

// The pink drums' animations, numbered as the cogs' in gabomba_statue.c: still,
// and turning.
enum
{
    ANIM_DRUM_STILL = 1,
    ANIM_DRUM_TURNING
};

// Akafubu's witch doctor sheet's animations as the gift comes to him: light
// flickers over his feathers, then over his gown, a picture every three ticks.
enum
{
    ANIM_WITCH_DOCTOR_FEATHERS_GLEAM = 5,
    ANIM_WITCH_DOCTOR_GOWN_GLEAMS
};

// The final chamber, where the Great Gabomba names the witch doctor: Kraden,
// Akafubu ("I have followed Oeia's instructions and entered the final
// chamber!"), the chest, and Akafubu again in the witch doctor's dress.
enum
{
    ACTOR_CHAMBER_KRADEN = ACTOR_FIRST_PLACED + 1,
    ACTOR_CHAMBER_AKAFUBU,
    ACTOR_CHAMBER_CHEST = ACTOR_FIRST_PLACED + 4,
    ACTOR_HOLE_COVER,     // Unseen until the Great Gabomba's flash, when it
                          // turns white over the floor where the second hole
                          // opens, hiding the change. Its "?" earlier in the
                          // scene is shown while it is still off the map, where
                          // nobody sees it.
    ACTOR_WITCH_DOCTOR,
    ACTOR_FIRST_DOOR_HALF // the first of the STONE_DOOR_HALVES
};

// The metatile behaviors of the cue tables. A hole's metatiles take the number
// of the exit its ladder leaves by, and a doorway's that of its exit.
typedef enum GABOMBA_STATUE_CHAMBER_METATILE_BEHAVIOR
{
    METATILE_BEHAVIOR_LIFT = 3,           // The lift, at the north end of the
                                          // corridor: metatiles (18, 11) to
                                          // (22, 11).
    METATILE_BEHAVIOR_SOUTH_OF_LIFT,      // The corridor just south of the
                                          // lift: metatiles (19, 12) to (21,
                                          // 12).
    METATILE_BEHAVIOR_BELOW_AKAFUBU = 10, // The final chamber's path a few
                                          // steps south of where Akafubu
                                          // stands: metatiles (23, 11) to (25,
                                          // 11).
    METATILE_BEHAVIOR_IDOL                // The final chamber's seated idol,
                                          // holding the black orb: metatile
                                          // (24, 5).
} GABOMBA_STATUE_CHAMBER_METATILE_BEHAVIOR;

static ACTOR_PLACE    GabombaStatueChamberIdolActorPlacements[];
static ACTOR_PLACE    GabombaStatueChamberWitchDoctorActorPlacements[];
static ACTOR_PLACE    GabombaStatueChamberPlacements[];
static CUE            GabombaStatueChamberIdolCues[];
static CUE            GabombaStatueChamberLiftCues[];
static CUE            GabombaStatueChamberWitchDoctorCues[];
static CUE            GabombaStatueChamberCues[];
static SCENE_REGION   GabombaStatueChamberIdolExitRegions[];
static Sint32         GabombaStatueChamberMirroredScript[];
static Uint32         GabombaStatueChamberSpinScript[];
static Sint32         GabombaStatueChamberChestDescendsScript[];
static Uint32         GabombaStatueChamberChestRisesScript[];
static Uint32         GabombaStatueChamberPartyLeavesScript[];
static Uint32         GabombaStatueChamberWalkOffScript[];
static Uint32         GabombaStatueChamberRejoinLeaderScript[];

// The item shown on the idol, while it is there: the Dragon's Eye in the small
// idol's chamber, the black orb in the final chamber.
static ACTOR         *GabombaStatueChamberShownItem;

static void           scGabombaStatueChamberDropIntoHole(Sint32 x, Sint32 z);
static void           scGabombaStatueChamberOpenSecondHole(void);
static void           scGabombaStatueChamberKeepItemWithIdol();
static void           scGabombaStatueChamberInitIdol(void);
static void           scGabombaStatueChamberInitLift(void);
static void           scGabombaStatueChamberInitWitchDoctor(void);
// Counts one more weird answer Felix gives (fdScriptCountAnswer, through the
// overlay's stub).
void                  scGabombaStatueChamberCountAnswer();

const SCENE_ENTRANCE *scGetEntrances(void)
{
    return SceneEntrances;
}

const SCENE_REGION *scGetExitRegions(void)
{
    Sint16 scene = MainRoutineStateWork.next;

    if (scene == SCENE_GABOMBA_STATUE_CHAMBER_IDOL)
        return GabombaStatueChamberIdolExitRegions;
    return 0;
}

const Uint32 *scGetExits(void)
{
    return SceneExits;
}

const ACTOR_PLACE *scGetActorPlacements(void)
{
    Sint16 scene = MainRoutineStateWork.next;

    if (scene == SCENE_GABOMBA_STATUE_CHAMBER_IDOL)
        return GabombaStatueChamberIdolActorPlacements;
    if (scene == SCENE_GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR)
        return GabombaStatueChamberWitchDoctorActorPlacements;
    return GabombaStatueChamberPlacements;
}

const CUE *scGetCues(void)
{
    Sint16 scene = MainRoutineStateWork.next;

    if (scene == SCENE_GABOMBA_STATUE_CHAMBER_IDOL)
        return GabombaStatueChamberIdolCues;
    if (scene == SCENE_GABOMBA_STATUE_CHAMBER_LIFT)
        return GabombaStatueChamberLiftCues;
    if (scene == SCENE_GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR)
        return GabombaStatueChamberWitchDoctorCues;
    return GabombaStatueChamberCues;
}

// The Great Gabomba speaks a line through the seated idol: the idol glows gold,
// and its words appear in white across the middle of the screen, with no
// window.
static void scGabombaStatueChamberStatueSpeaks(void)
{
    volatile Uint16 *color = (volatile Uint16 *)&CENTERED_TEXT_COLOR;
    FIELD_STATE     *state;

    fdActorSetAnimationById(ACTOR_SEATED_IDOL, ANIM_IDOL_SPEAKING);
    fdPaletteFadeApplySource(PALETTE_TINT_NONE, 2);
    fdPaletteFadeSetTarget(PALETTE_TINT_WARM, 2);
    fdPaletteFadeStartInterpolation(20);
    slSynch(20);
    *color = RGB_WHITE;
    slSynch(1);
    state = RamHeapSlots->fieldState;
    mnFieldMessageShowCentered((Sint16)state->msg++, 0, 2);
    fdPaletteFadeSetTarget(PALETTE_TINT_NONE, 2);
    fdPaletteFadeStartInterpolation(20);
    slSynch(20);
    fdActorSetAnimationById(ACTOR_SEATED_IDOL, ANIM_IDOL_AT_REST);
}

// Felix examines the seated idol in the final chamber (metatile (24, 5)), the
// black orb in its hands, and the Great Gabomba speaks: the room darkens, the
// orb rises over the idol, and the voice names Akafubu witch doctor. He changes
// into feathers and gown and hurries off south, too soon for the gift, a chest,
// that sinks before the idol. The Gabomba gives Felix its message for Akafubu,
// opens a hole with a ladder east of the idol in a flash of white, and gives
// him the orb. The screen goes dark, and Felix tells Akafubu the message in
// Kibombo by dawn.
//
// The Black Crystal is the item the party calls the black orb. The chest is the
// Gabomba's magic, kept back until Akafubu earns it; it rises away again as the
// voice says it will pass the magic on to no one yet. The second hole is
// scGabombaStatueChamberOpenSecondHole, drawn while ACTOR_HOLE_COVER whitens
// its metatile. Kraden's two yes-or-no questions only choose his replies.
static void scGabombaStatueChamberGabombaNamesWitchDoctor(void)
{
    ACTOR *actor, *leader;
    Uint32 i;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    slSoundPlay(MUS_JUPITER_LIGHTHOUSE);
    slSoundPlay(SE_POWER_UP);
    fdActorSetAnimationById(ACTOR_SEATED_IDOL, ANIM_IDOL_WORKING_POWER);
    fdPaletteFadeApplySource(PALETTE_TINT_NONE, 2);
    fdPaletteFadeApplyTarget(PALETTE_TINT_NONE, 2);
    fdPaletteFadeSetSource(PALETTE_TINT_NONE, 1);
    fdPaletteFadeSetTarget(PALETTE_TINT_BLEND | RGB(8, 8, 12), 1);
    fdPaletteFadeStartInterpolation(40);
    slSynch(40);
    slSoundPlay(SE_GABOMBA_VOICE);
    slSynch(1);
    if (GabombaStatueChamberShownItem != 0)
    {
        for (i = 0; i < CRYSTAL_RISE_TICKS; i++)
        {
            if (i == AKAFUBU_STARTLED_TICK)
                fdActorShowEmote(ACTOR_CHAMBER_AKAFUBU,
                                 EMOTE_IN_FRONT | EMOTE_EXCLAMATION,
                                 0);
            GabombaStatueChamberShownItem->y.fixed += toFIXED(1) / 2;
            slSynch(1);
        }
        GabombaStatueChamberShownItem->motionFlags = ACTOR_FLOATS;
    }
    fdActorSetAnimationById(ACTOR_SEATED_IDOL, ANIM_IDOL_AT_REST);
    fdActorSetSpeed(MainRoutineStateWork.leaderActorId, 0.8);
    fdActorWalkToAndWaitById(MainRoutineStateWork.leaderActorId, 358, 108);
    fdActorFaceDirection(
        MainRoutineStateWork.leaderActorId, FACING_NORTHEAST, 0);
    fdActorPlaceOnActor(ACTOR_CHAMBER_KRADEN,
                        MainRoutineStateWork.leaderActorId);
    slSynch(1);
    fdActorSetSpeed(ACTOR_CHAMBER_KRADEN, 0.8);
    fdActorWalkToAndWait(ACTOR_CHAMBER_KRADEN, 364, 124);
    fdActorFaceDirection(ACTOR_CHAMBER_KRADEN, FACING_NORTH_NORTHEAST, 0);
    fdScriptSetMessageId(MsgOhYoungWitch);
    // "Oh, young witch doctor... You have succeeded in your task. You have..."
    scGabombaStatueChamberStatueSpeaks();
    fdActorFaceDirectionById(ACTOR_CHAMBER_AKAFUBU, FACING_EAST, 20);
    fdActorFaceDirection(ACTOR_CHAMBER_AKAFUBU, FACING_WEST, 40);
    fdActorFaceDirectionById(ACTOR_CHAMBER_AKAFUBU, FACING_EAST, 20);
    // "Wh-Who speaks?"
    fdScriptShowMessage(SPEAKER_PORTRAIT_RIGHT | ACTOR_CHAMBER_AKAFUBU, 0);
    fdActorSetAttachedEffect(ACTOR_CHAMBER_KRADEN,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    // "It sounded like it was the statue of the Great Gabomba."
    fdScriptShowMessageAndWait(ACTOR_CHAMBER_KRADEN, 0);
    fdActorFaceDirectionAndWait(ACTOR_CHAMBER_AKAFUBU, FACING_NORTH_NORTHWEST);
    fdActorJump(ACTOR_CHAMBER_AKAFUBU, 4, 20);
    // "That's ridiculous..."
    fdScriptShowMessageAndWait(SPEAKER_PORTRAIT_RIGHT | ACTOR_CHAMBER_AKAFUBU,
                               0);
    // "Akafubu! Your magic has grown strong! At last, you are worthy of the..."
    scGabombaStatueChamberStatueSpeaks();
    fdActorFaceDirection(MainRoutineStateWork.leaderActorId, FACING_SOUTH, 0);
    fdActorFaceDirection(ACTOR_CHAMBER_KRADEN, FACING_NORTH_NORTHWEST, 40);
    // "I give you the feathers and gown that are the badges of your office!"
    scGabombaStatueChamberStatueSpeaks();
    fdActorShowEmote(MainRoutineStateWork.leaderActorId,
                     EMOTE_IN_FRONT | EMOTE_EXCLAMATION,
                     0);
    fdActorShowEmote(
        ACTOR_CHAMBER_KRADEN, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 0);
    fdActorFaceDirection(
        MainRoutineStateWork.leaderActorId, FACING_SOUTHEAST, 0);
    fdActorFaceDirection(ACTOR_CHAMBER_KRADEN, FACING_SOUTH_SOUTHEAST, 0);
    fdActorSetAnimationById(ACTOR_SEATED_IDOL, ANIM_IDOL_WORKING_POWER);
    fdActorFaceDirectionById(ACTOR_CHAMBER_AKAFUBU, FACING_SOUTH_SOUTHEAST, 20);
    actor         = fdActorGet(ACTOR_WITCH_DOCTOR);
    actor->facing = fdActorGet(ACTOR_CHAMBER_AKAFUBU)->facing;
    slSynch(1);
    fdActorPlaceOnActor(ACTOR_WITCH_DOCTOR, ACTOR_CHAMBER_AKAFUBU);
    fdActorSetPos(ACTOR_CHAMBER_AKAFUBU, 0, 0);
    slSoundPlay(SE_CHIME);
    fdActorSetAnimationById(ACTOR_WITCH_DOCTOR,
                            ANIM_WITCH_DOCTOR_FEATHERS_GLEAM);
    fdScriptWait(60);
    fdScriptWait(20);
    fdActorFaceDirection(ACTOR_WITCH_DOCTOR, FACING_NORTH_NORTHWEST, 0);
    fdActorSetAnimationById(ACTOR_SEATED_IDOL, ANIM_IDOL_AT_REST);
    fdScriptWait(40);
    fdActorSetAnimationById(ACTOR_SEATED_IDOL, ANIM_IDOL_WORKING_POWER);
    slSoundPlay(SE_CHIME);
    fdActorSetAnimationById(ACTOR_WITCH_DOCTOR, ANIM_WITCH_DOCTOR_GOWN_GLEAMS);
    fdScriptWait(60);
    fdActorSetAnimationById(ACTOR_WITCH_DOCTOR, ANIM_STAND);
    fdScriptWait(20);
    fdActorSetAnimationById(ACTOR_SEATED_IDOL, ANIM_IDOL_AT_REST);
    fdScriptWait(40);
    // "Akafubu, from this day forward, you shall be Kibombo's witch doctor."
    scGabombaStatueChamberStatueSpeaks();
    fdActorJump(ACTOR_WITCH_DOCTOR, 2, 10);
    fdActorJump(ACTOR_WITCH_DOCTOR, 4, 10);
    // "I've done it! I've finally earned the right to be witch doctor!"
    fdScriptShowMessage(SPEAKER_PORTRAIT_RIGHT | ACTOR_WITCH_DOCTOR, 0);
    fdActorSetMovementTypeAndWaitById(ACTOR_WITCH_DOCTOR,
                                      GabombaStatueChamberSpinScript);
    // "At last!"
    fdScriptShowMessageAndWait(SPEAKER_PORTRAIT_RIGHT | ACTOR_WITCH_DOCTOR, 0);
    fdActorSetSpeed(ACTOR_WITCH_DOCTOR, 1.6);
    fdActorWalkToAndWait(ACTOR_WITCH_DOCTOR, 392, 164);
    fdActorShowEmoteById(ACTOR_WITCH_DOCTOR, EMOTE_IN_FRONT | EMOTE_SMILE, 0);
    fdActorJump(ACTOR_WITCH_DOCTOR, 6, 20);
    // "Yes!"
    fdScriptShowMessageAndWait(
        SPEAKER_PORTRAIT_RIGHT | SPEAKER_WINDOW_ABOVE | ACTOR_WITCH_DOCTOR, 0);
    fdActorWalkToAndWait(ACTOR_WITCH_DOCTOR, 392, 220);
    fdActorSetPos(ACTOR_WITCH_DOCTOR, 0, 0);
    fdActorFaceDirectionById(
        MainRoutineStateWork.leaderActorId, FACING_EAST, 0);
    fdActorFaceDirectionById(ACTOR_CHAMBER_KRADEN, FACING_EAST, 0);
    fdActorGet(ACTOR_CHAMBER_CHEST)->motionFlags = 0;
    fdActorSetMovementTypeAndWaitById(ACTOR_CHAMBER_CHEST,
                                      GabombaStatueChamberChestDescendsScript);
    fdScriptWait(20);
    // "And there is one thing that remains for me to give you..."
    scGabombaStatueChamberStatueSpeaks();
    fdActorShowEmote(
        MainRoutineStateWork.leaderActorId, EMOTE_IN_FRONT | EMOTE_QUESTION, 0);
    fdActorShowEmote(ACTOR_CHAMBER_KRADEN, EMOTE_IN_FRONT | EMOTE_QUESTION, 0);
    fdActorFaceDirection(
        MainRoutineStateWork.leaderActorId, FACING_NORTHEAST, 0);
    fdActorFaceDirection(ACTOR_CHAMBER_KRADEN, FACING_NORTH_NORTHEAST, 80);
    // "Akafubu... You hasty fool... I had something else to give you, and..."
    scGabombaStatueChamberStatueSpeaks();
    fdScriptWait(20);
    // "Say, you there..."
    scGabombaStatueChamberStatueSpeaks();
    fdActorFaceDirection(
        MainRoutineStateWork.leaderActorId, FACING_SOUTHEAST, 20);
    fdActorFaceDirectionById(
        MainRoutineStateWork.leaderActorId, FACING_WEST, 40);
    fdActorFaceDirection(
        MainRoutineStateWork.leaderActorId, FACING_SOUTHEAST, 20);
    fdActorSetAnimationById(ACTOR_SEATED_IDOL, ANIM_IDOL_WORKING_POWER);
    fdPaletteFadeApplySource(PALETTE_TINT_NONE, 2);
    fdPaletteFadeSetTarget(PALETTE_TINT_WARM, 2);
    {
        volatile Uint16 *color = (volatile Uint16 *)&CENTERED_TEXT_COLOR;

        fdPaletteFadeStartInterpolation(10);
        slSynch(10);
        *color = RGB_WHITE;
        slSynch(1);
    }
    // "Yes! You! You, looking around there!"
    mnFieldMessageShowCentered((Sint16)(FieldStateWork->msg)++, 0, 2);
    fdPaletteFadeApplyTarget(PALETTE_TINT_NONE, 2);
    fdPaletteFadeStartInterpolation(20);
    slSynch(20);
    fdActorSetAnimationById(ACTOR_SEATED_IDOL, ANIM_IDOL_AT_REST);
    fdActorFaceDirection(
        MainRoutineStateWork.leaderActorId, FACING_NORTHEAST, 0);
    fdActorShowEmoteById(MainRoutineStateWork.leaderActorId,
                         EMOTE_IN_FRONT | EMOTE_EXCLAMATION,
                         40);
    fdActorFaceDirection(MainRoutineStateWork.leaderActorId, FACING_SOUTH, 0);
    fdActorFaceDirection(ACTOR_CHAMBER_KRADEN, FACING_NORTH_NORTHWEST, 20);
    // "I have magic for Akafubu, magic that he will soon need, ...but he is..."
    scGabombaStatueChamberStatueSpeaks();
    fdActorFaceDirection(
        MainRoutineStateWork.leaderActorId, FACING_NORTHEAST, 0);
    fdActorFaceDirection(ACTOR_CHAMBER_KRADEN, FACING_NORTH_NORTHEAST, 0);
    // "As a result, I have decided that I shall not pass this magic on to..."
    scGabombaStatueChamberStatueSpeaks();
    fdActorShowEmote(
        MainRoutineStateWork.leaderActorId, EMOTE_IN_FRONT | EMOTE_QUESTION, 0);
    fdActorShowEmote(ACTOR_CHAMBER_KRADEN, EMOTE_IN_FRONT | EMOTE_QUESTION, 40);
    // "Tell this to Akafubu: If he desires this new magic, then he must
    // earn..."
    scGabombaStatueChamberStatueSpeaks();
    fdActorFaceDirectionById(
        MainRoutineStateWork.leaderActorId, FACING_EAST, 0);
    fdActorFaceDirectionById(ACTOR_CHAMBER_KRADEN, FACING_EAST, 0);
    fdActorSetMovementTypeAndWaitById(ACTOR_CHAMBER_CHEST,
                                      GabombaStatueChamberChestRisesScript);
    // "If Akafubu does not refine his magical arts, then he will never earn..."
    scGabombaStatueChamberStatueSpeaks();
    fdActorSetAttachedEffect(MainRoutineStateWork.leaderActorId,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    fdActorSetAttachedEffect(ACTOR_CHAMBER_KRADEN,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    fdActorFaceDirection(
        MainRoutineStateWork.leaderActorId, FACING_NORTHEAST, 0);
    fdActorFaceDirection(ACTOR_CHAMBER_KRADEN, FACING_NORTH_NORTHEAST, 20);
    // "This power shall not be realized until he ceases living only for..."
    scGabombaStatueChamberStatueSpeaks();
    fdActorFaceDirection(MainRoutineStateWork.leaderActorId, FACING_SOUTH, 0);
    fdActorFaceDirection(ACTOR_CHAMBER_KRADEN, FACING_NORTH_NORTHWEST, 20);
    // "Tell him so!"
    scGabombaStatueChamberStatueSpeaks();
    fdActorFaceDirectionAndWait(ACTOR_CHAMBER_KRADEN, FACING_NORTH_NORTHEAST);
    // "I don't suppose you could just...give that magic to us?"
    fdScriptShowMessageAndWait(ACTOR_CHAMBER_KRADEN, 0);
    fdActorFaceDirection(
        MainRoutineStateWork.leaderActorId, FACING_NORTHEAST, 0);
    fdActorShowEmoteById(ACTOR_HOLE_COVER, EMOTE_IN_FRONT | EMOTE_QUESTION, 40);
    // "What do you mean?"
    scGabombaStatueChamberStatueSpeaks();
    // "I'm just asking if maybe we could earn that magic before Akafubu."
    fdScriptShowMessageThenWait(ACTOR_CHAMBER_KRADEN, 0, 40);
    // "The power can be claimed by another, but only if Akafubu lacks the..."
    scGabombaStatueChamberStatueSpeaks();
    fdActorJump(ACTOR_CHAMBER_KRADEN, 4, 10);
    // "Aha! So we CAN get it!"
    fdScriptShowMessageAndWait(ACTOR_CHAMBER_KRADEN, 0);
    // "Perhaps if he must compete for his power, he will focus and take his..."
    scGabombaStatueChamberStatueSpeaks();
    fdActorFaceDirectionById(
        MainRoutineStateWork.leaderActorId, FACING_SOUTH, 0);
    fdActorFaceDirectionAndWait(ACTOR_CHAMBER_KRADEN, FACING_NORTH_NORTHWEST);
    fdActorSetAnimationAndWait(ACTOR_CHAMBER_KRADEN, ANIM_NOD);
    // "But before you do this thing, you must convey to Akafubu all that I..."
    scGabombaStatueChamberStatueSpeaks();
    fdActorFaceDirectionById(
        MainRoutineStateWork.leaderActorId, FACING_NORTHEAST, 0);
    fdActorFaceDirectionAndWait(ACTOR_CHAMBER_KRADEN, FACING_NORTH_NORTHEAST);
    fdActorSetAnimationById(ACTOR_CHAMBER_KRADEN, ANIM_SHAKE_HEAD);
    // "Oh, of course! We wouldn't dream of cheating him... We will tell him..."
    fdScriptShowMessageAndWait(ACTOR_CHAMBER_KRADEN, 0);
    // "Follow that path, and you will find a cavern..."
    scGabombaStatueChamberStatueSpeaks();
    slSoundPlay(MUS_SILENCE);
    slSoundPlay(SE_SHIMMER);
    fdActorSetAnimationById(ACTOR_SEATED_IDOL, ANIM_IDOL_WORKING_POWER);
    fdActorSetSpriteColor(fdActorGetById(ACTOR_HOLE_COVER), SPRITE_COLOR_WHITE);
    fdActorSetPos(ACTOR_HOLE_COVER, 424, 104);
    fdPaletteFadeSetTarget(RGB_WHITE, 0);
    fdPaletteFadeStartInterpolation(40);
    slSynch(40);
    scGabombaStatueChamberOpenSecondHole();
    fdActorSetPos(ACTOR_HOLE_COVER, 0, 0);
    fdScriptWait(1);
    fdPaletteFadeApplyTarget(PALETTE_TINT_NONE, 2);
    fdPaletteFadeSetTarget(PALETTE_TINT_BLEND | RGB(8, 8, 12), 1);
    fdPaletteFadeStartInterpolation(60);
    slSynch(60);
    // "But now, I shall sleep...until the time comes when I must anoint a..."
    scGabombaStatueChamberStatueSpeaks();
    fdPaletteFadeSetTarget(PALETTE_TINT_NONE, 1);
    fdPaletteFadeStartInterpolation(20);
    slSynch(20);
    GabombaStatueChamberShownItem->motionFlags =
        ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    fdScriptWait(10);
    slSoundPlay(SE_STAR_BOUNCE);
    fdScriptWait(40);
    slSoundPlay(MUS_INSIDE_THE_GABOMBA_STATUE);
    fdScriptWait(40);
    fdActorFaceDirectionById(
        MainRoutineStateWork.leaderActorId, FACING_SOUTHEAST, 0);
    fdActorFaceDirectionAndWait(ACTOR_CHAMBER_KRADEN, FACING_NORTH_NORTHWEST);
    // "Felix... Go get Piers's precious orb."
    fdScriptShowMessageAndWait(ACTOR_CHAMBER_KRADEN, 0);
    fdActorSetAnimationAndWait(MainRoutineStateWork.leaderActorId, ANIM_NOD);
    fdActorFaceDirection(ACTOR_CHAMBER_KRADEN, FACING_NORTH_NORTHEAST, 0);
    fdActorWalkToAndWaitById(MainRoutineStateWork.leaderActorId, 392, 104);
    fdActorFaceDirectionAndRefreshById(MainRoutineStateWork.leaderActorId,
                                       FACING_NORTH);
    fdActorSetAnimationById(MainRoutineStateWork.leaderActorId,
                            ANIM_LEADER_ARMS_RAISED);
    if (GabombaStatueChamberShownItem != 0)
    {
        leader             = fdActorGet(MainRoutineStateWork.leaderActorId);
        actor              = GabombaStatueChamberShownItem;
        actor->motionFlags = 0;
        fdActorSetMoveTarget(actor,
                             leader->x.fixed,
                             leader->y.fixed + toFIXED(36),
                             leader->z.fixed);
        fdActorWaitForMove(GabombaStatueChamberShownItem);
    }
    fdPartyInventoryGiveItem(ITEM_BLACK_CRYSTAL, 0);
    if (GabombaStatueChamberShownItem != 0)
        fdActorRelease(GabombaStatueChamberShownItem);
    fdActorSetAnimationById(MainRoutineStateWork.leaderActorId, ANIM_STAND);
    fdActorFaceDirectionById(
        MainRoutineStateWork.leaderActorId, FACING_SOUTHWEST, 0);
    fdActorFaceDirection(ACTOR_CHAMBER_KRADEN, FACING_NORTH_NORTHEAST, 40);
    // "Felix... Do you have any idea exactly what this \"Great Gabomba\" really
    // is?" Yes: "If you have unraveled that which I cannot, then perhaps..."
    // No: "You do not understand either? Then I do not feel quite so
    // foolish..."
    fdMessageShowAtActor(ACTOR_CHAMBER_KRADEN, 0);
    if (fdScriptAskYesNoWithActorAnimation(MainRoutineStateWork.leaderActorId,
                                           0)
        == 0)
    {
        fdActorSetAnimationById(ACTOR_CHAMBER_KRADEN, ANIM_SHAKE_HEAD);
        // "If you have unraveled that which I cannot, then perhaps you are
        // the..."
        fdScriptShowMessageAndWait(ACTOR_CHAMBER_KRADEN, 0);
        FieldStateWork->msg += 1;
    }
    else
    {
        FieldStateWork->msg += 1;
        fdActorSetAnimationById(ACTOR_CHAMBER_KRADEN, ANIM_NOD);
        // "You do not understand either? Then I do not feel quite so
        // foolish..."
        fdScriptShowMessageAndWait(ACTOR_CHAMBER_KRADEN, 0);
    }
    fdActorWalkToAndWaitById(ACTOR_CHAMBER_KRADEN, 376, 124);
    fdScriptWait(20);
    // "But doesn't this witch doctor magic seem not unlike some kind of..."
    fdScriptShowMessageAndWait(ACTOR_CHAMBER_KRADEN, 0);
    fdActorFaceDirectionAndWait(ACTOR_CHAMBER_KRADEN, FACING_NORTH_NORTHEAST);
    // "Wouldn't it be quite fortunate if we were to get our hands on that power
    // ourselves?" Yes: "Oh! You didn't need much convincing at all, did you,
    // Felix?" No: "Hrmm... You would feel guilty about taking it, eh,..."
    fdMessageShowAtActor(ACTOR_CHAMBER_KRADEN, 0);
    if (fdScriptAskYesNoWithActorAnimation(MainRoutineStateWork.leaderActorId,
                                           0)
        == 0)
    {
        // "Oh! You didn't need much convincing at all, did you, Felix?"
        fdScriptShowMessageAndWait(ACTOR_CHAMBER_KRADEN, 0);
        FieldStateWork->msg += 1;
    }
    else
    {
        FieldStateWork->msg += 1;
        // "Hrmm... You would feel guilty about taking it, eh, Felix?"
        fdScriptShowMessageAndWait(ACTOR_CHAMBER_KRADEN, 0);
    }
    fdActorSetAnimationById(ACTOR_CHAMBER_KRADEN, ANIM_SHAKE_HEAD);
    // "I needn't remind you, but... We're going to need every kind of..."
    fdScriptShowMessageAndWait(ACTOR_CHAMBER_KRADEN, 0);
    fdActorSetAnimationAndWait(MainRoutineStateWork.leaderActorId, ANIM_NOD);
    // "Either way, Felix, we are, at the very least, obligated to deliver..."
    fdScriptShowMessageAndWait(ACTOR_CHAMBER_KRADEN, 0);
    fdActorSetAnimationAndWait(ACTOR_CHAMBER_KRADEN, ANIM_NOD);
    // "We must fulfill our promise to the Gabomba."
    fdScriptShowMessageAndWait(ACTOR_CHAMBER_KRADEN, 0);
    // "Then, maybe we can come back inside this Gabomba statue some other..."
    fdScriptShowMessageAndWait(ACTOR_CHAMBER_KRADEN, 0);
    fdActorSetAnimationAndWait(MainRoutineStateWork.leaderActorId, ANIM_NOD);
    fdActorSetMovementTypeById(ACTOR_CHAMBER_KRADEN,
                               GabombaStatueChamberPartyLeavesScript);
    fdScriptWait(20);
    fdActorSetMovementTypeById(MainRoutineStateWork.leaderActorId,
                               GabombaStatueChamberPartyLeavesScript);
    fdScriptWait(40);
    fdPaletteFadeSetTarget(0, 0);
    fdPaletteFadeStartInterpolation(60);
    slSynch(64);
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_SHAPE);
    FieldStateWork->transitionFrame = 10;
    fdScriptFinishScreenTransition();
    fdScriptWaitTransitionTicks();
    fdPaletteFadeSetTarget(PALETTE_TINT_NONE, 0);
    FieldStateWork->transitionFrame = 1;
    fdPaletteFadeStartInterpolation(1);
    fdActorSystemSuspendProjectionAndShowSprites();
    mnFieldMessageShowCentered(MsgCarriedTheMessage, 0, 3);
    fdActorSystemResumeProjectionAndHideLayers();
    slGameFlagSet(FLAG_GABOMBA_MESSAGE_CARRIED);
    slGameFlagClear(FLAG_KIBOMBO_AT_CEREMONY);
    slGameFlagClear(FLAG_GABOMBA_CEREMONY_UNDER_WAY);
    MainRoutineStateWork.retreatScene    = SCENE_KIBOMBO;
    MainRoutineStateWork.retreatEntrance = KIBOMBO_WORLD_MAP;
    MainRoutineStateWork.restartScene    = SCENE_KIBOMBO_HOUSES;
    MainRoutineStateWork.restartEntrance = KIBOMBO_HOUSES_KIBOMBO_NORTHEAST;
    slImportScriptSetExitRequest(
        GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR_TO_KIBOMBO_HOUSES);
}

// Felix walks to the hole at (x, z), in pixels, turns north and climbs down its
// ladder out of sight, and the screen goes dark. He leaves by the exit whose
// number the hole's metatiles hold.
static void scGabombaStatueChamberDropIntoHole(Sint32 x, Sint32 z)
{
    FIELD_STATE *state = RamHeapSlots->fieldState;
    ACTOR       *actor = fdActorGetById(MainRoutineStateWork.leaderActorId);

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    actor->motionFlags = 0;
    fdActorSetSpeed(MainRoutineStateWork.leaderActorId, 1);
    fdActorWalkToAndWaitById(MainRoutineStateWork.leaderActorId, x, z);
    fdActorFaceDirectionById(
        MainRoutineStateWork.leaderActorId, FACING_NORTH, 0);
    fdActorWaitForScriptEndById(MainRoutineStateWork.leaderActorId);
    fdActorSetSpriteFlags(fdActorGetById(MainRoutineStateWork.leaderActorId),
                          0);
    fdActorSetAnimationById(MainRoutineStateWork.leaderActorId,
                            ANIM_LEADER_CLIMB_DOWN_FROM_TOP);
    scFieldActorSetMoveTarget(actor, x, -12, z);
    fdActorWaitForMove(actor);
    fdActorSetAnimationById(MainRoutineStateWork.leaderActorId,
                            ANIM_LEADER_CLIMB);
    slSoundPlay(SE_MAP_EXIT);
    fdScriptFinishScreenTransition();
    fdScriptWaitTransitionTicks();
    slImportScriptSetExitRequest(state->stepCue);
}

// Felix walks north into the hole in the small idol's chamber, in the narrow
// alcove west of the idol (metatile (19, 10)), and climbs down its ladder to
// the room of pinions below.
static void scGabombaStatueChamberStepIntoFirstHole(void)
{
    scGabombaStatueChamberDropIntoHole(312, 144);
}

// Felix walks into the hole the Great Gabomba opened east of the final
// chamber's idol (metatile (26, 6)) and climbs down its ladder to the Gabomba
// Catacombs. The four metatiles beside the hole answer only while he presses
// toward it, so that he can walk round it without falling in.
static void scGabombaStatueChamberStepIntoSecondHole(void)
{
    ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    Sint32 x      = FIELD_METATILE(leader->x.fixed);
    Sint32 z      = FIELD_METATILE(leader->z.fixed);

    if (x == 26)
    {
        if (z == 5 && (PerWork.data & KEY_DOWN) == 0)
            return;
        if (z == 7 && (PerWork.data & KEY_UP) == 0)
            return;
    }
    else if (z == 6)
    {
        if (x == 25 && (PerWork.data & KEY_RIGHT) == 0)
            return;
        if (x == 27 && (PerWork.data & KEY_LEFT) == 0)
            return;
    }
    scGabombaStatueChamberDropIntoHole(424, 100);
}

// Coming back from the final chamber, Felix arrives at the foot of the lift
// shaft, steps south onto the lift, and it carries him up to the top, the brick
// walls sliding down past it until the corridor fades back in around him. It
// stops at the north end of the corridor (metatile (20, 11)) that leads south
// to the small idol's chamber.
//
// The ride is the descent played backwards: the map's layers start LIFT_TRAVEL
// pixels on and come back a pixel a tick.
static void scGabombaStatueChamberRideLiftBackUp(void)
{
    MAP_STATE *map   = RamHeapSlots->mapGrid;
    MAP_LAYER *lower = &map->layers[0];
    MAP_LAYER *upper = &map->layers[2];
    Sint32     i, step;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdBlendScriptSuspend();
    step = 1;
    for (i = 0; i < LIFT_TRAVEL; i++)
    {
        if (i >= LIFT_DESCENT_BLEND_START
            && i < LIFT_DESCENT_BLEND_START + LIFT_BLEND_TICKS)
        {
            Sint32 blend  = LIFT_BLEND_BOTTOM(step) << 8;

            blend        |= BLEND_WEIGHT_MAX - LIFT_BLEND_BOTTOM(step);
            REG_BLDALPHA  = blend;
            step++;
        }
        lower->offsetY += toFIXED(1);
        upper->offsetY += toFIXED(1);
    }
    fdMapGridCenterOnFollowedPoint();
    slSynch(1);
    fdScriptStartScreenTransition();
    fdScriptWaitTransitionTicks();
    fdActorSetSpeed(MainRoutineStateWork.leaderActorId, 0.8);
    fdActorWalkToAndWaitById(MainRoutineStateWork.leaderActorId, 328, 184);
    fdScriptWait(20);
    slSoundPlay(SE_MATERIALIZE);
    fdActorSetSpritePriority(MainRoutineStateWork.leaderActorId, 2);
    for (; i != 0; i--)
    {
        if (i >= LIFT_ASCENT_BLEND_END
            && i < LIFT_ASCENT_BLEND_END + LIFT_BLEND_TICKS)
        {
            Sint32 blend  = LIFT_BLEND_BOTTOM(step) << 8;

            blend        |= BLEND_WEIGHT_MAX - LIFT_BLEND_BOTTOM(step);
            REG_BLDALPHA  = blend;
            step--;
        }
        lower->offsetY += -toFIXED(1);
        upper->offsetY += -toFIXED(1);
        slSynch(1);
    }
    fdActorSetSpritePriority(MainRoutineStateWork.leaderActorId, 1);
    slSoundPlay(SE_STOP_EXIT_SE);
    slSynch(1);
    slSoundPlay(SE_CHEST_CLOSE);
    fdScriptWait(20);
    slGameFlagSet(FLAG_LEADER_ON_LIFT);
    fdScriptEnd();
}

// Felix steps onto the lift at the north end of the corridor from the small
// idol's chamber (metatiles (18, 11) to (22, 11)), turns to face south, and it
// carries him down the shaft: the corridor fades into brick walls that slide up
// past him until the lift stops at the foot, where the way on leads north to
// the final chamber.
//
// The lift never moves on screen; both map layers scroll LIFT_TRAVEL pixels,
// and Felix is put on the lower floor's layer at the end.
static void scGabombaStatueChamberRideLiftDown(void)
{
    MAP_STATE *map   = RamHeapSlots->mapGrid;
    MAP_LAYER *lower = &map->layers[0];
    MAP_LAYER *upper = &map->layers[2];
    Sint32     i, step;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdBlendScriptSuspend();
    fdActorSetSpeed(MainRoutineStateWork.leaderActorId, 0.8);
    fdActorSetDestinationOffsetById(MainRoutineStateWork.leaderActorId, 0, -8);
    fdActorWaitForMoveById(MainRoutineStateWork.leaderActorId);
    fdActorFaceDirectionAndRefreshById(MainRoutineStateWork.leaderActorId,
                                       FACING_SOUTH);
    slSoundPlay(SE_MATERIALIZE);
    step = 1;
    fdActorSetSpritePriority(MainRoutineStateWork.leaderActorId, 2);
    for (i = 0; i <= LIFT_TRAVEL - 1; i++)
    {
        if ((Uint32)(i - LIFT_DESCENT_BLEND_START) <= LIFT_BLEND_TICKS - 1)
        {
            Sint32 blend  = LIFT_BLEND_BOTTOM(step) << 8;

            blend        |= BLEND_WEIGHT_MAX - LIFT_BLEND_BOTTOM(step);
            REG_BLDALPHA  = blend;
            step++;
        }
        lower->offsetY += toFIXED(1);
        upper->offsetY += toFIXED(1);
        slSynch(1);
    }
    fdActorSetSpritePriority(MainRoutineStateWork.leaderActorId, 1);
    slSoundPlay(SE_STOP_EXIT_SE);
    slSynch(1);
    slSoundPlay(SE_CHEST_CLOSE);
    fdScriptWait(20);
    fdActorGetById(MainRoutineStateWork.leaderActorId)->layer = 1;
    slGameFlagSet(FLAG_LEADER_ON_LIFT);
    slGameFlagSet(FLAG_LIFT_DOWN);
    fdScriptEnd();
}

// Nothing visible happens when Felix steps off the lift at the top onto the
// corridor south of it (metatiles (19, 12) to (21, 12)). The game notes that he
// has left it, so that stepping back on carries him down again.
static void scGabombaStatueChamberStepOffLift(void)
{
    slGameFlagClear(FLAG_LEADER_ON_LIFT);
}

// As Felix walks up the path of the final chamber towards the idol (metatiles
// (23, 11) to (25, 11)), the view moves up to Akafubu standing before it, who
// says he has followed Oeia's instructions to this chamber but does not know
// what he must do here to become witch doctor. It plays once.
static void scGabombaStatueChamberAkafubuReachesChamber(void)
{
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdCameraMoveTo(392, CAMERA_KEEP, 120, 1);
    fdCameraWaitForArrival();
    fdScriptWait(20);
    fdScriptSetMessageId((Sint32)MsgIHaveFollowed);
    fdActorSetAttachedEffect(ACTOR_CHAMBER_AKAFUBU,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    // "I have followed Oeia's instructions and entered the final chamber!"
    fdScriptShowMessageAndWait(ACTOR_CHAMBER_AKAFUBU, 0);
    fdActorFaceDirectionAndWait(ACTOR_CHAMBER_AKAFUBU, FACING_WEST);
    // "He told me that if I reached this chamber, I would become Kibombo's..."
    fdScriptShowMessageAndWait(ACTOR_CHAMBER_AKAFUBU, 0);
    fdActorFaceDirectionAndRefreshById(ACTOR_CHAMBER_AKAFUBU, FACING_EAST);
    // "But what must I do here to become a witch doctor?"
    fdScriptShowMessageAndWait(ACTOR_CHAMBER_AKAFUBU, 0);
    fdActorFaceDirectionAndWait(ACTOR_CHAMBER_AKAFUBU, FACING_NORTH_NORTHEAST);
    fdActorSetAnimationAndWait(ACTOR_CHAMBER_AKAFUBU, ANIM_SHAKE_HEAD);
    // "I do not know..."
    fdScriptShowMessageAndWait(ACTOR_CHAMBER_AKAFUBU, 0);
    slGameFlagSet(FLAG_AKAFUBU_REACHED_CHAMBER);
    fdScriptEnd();
}

// Each tick, keeps the item shown on the idol with the idol, so that the
// Dragon's Eye slides aside with it.
static void scGabombaStatueChamberKeepItemWithIdol(ACTOR *actor)
{
    actor->x.fixed = fdActorGetById(ACTOR_SEATED_IDOL)->x.fixed;
}

// Shows an item's icon resting on the idol, carried with it as it moves.
#define DEFINE_GABOMBA_STATUE_CHAMBER_SHOW_ITEM(name, itemId)                  \
    static void name(void)                                                     \
    {                                                                          \
        ACTOR *idol = fdActorGetById(ACTOR_SEATED_IDOL);                       \
        Sint32 x    = idol->x.fixed;                                           \
        Sint32 z    = idol->z.fixed;                                           \
        ACTOR *item;                                                           \
        SPR   *sprite;                                                         \
        Uint8 *icon;                                                           \
        Uint8  clear                  = 0;                                     \
                                                                               \
        GabombaStatueChamberShownItem = item =                                 \
            slImportActorCreate(SPRITE_UNSEEN_MARKER, x, toFIXED(18), z);      \
        if (item != NULL)                                                      \
        {                                                                      \
            sprite                  = item->sprite;                            \
            sprite->image.fullColor = 0;                                       \
            sprite->image.palette   = 0;                                       \
            sprite->image.priority  = 2;                                       \
            item->motionFlags       = clear;                                   \
            item->retainSpriteCache = ACTOR_KEEP_SPRITE_VRAM;                  \
            item->update            = scGabombaStatueChamberKeepItemWithIdol;  \
            sprite->flags           = clear;                                   \
            sprite->count           = clear;                                   \
            icon = slHeapSlotAllocate(HEAP_SLOT_ICON_TRANSFER,                 \
                                      sizeof(ICON_TRANSFER));                  \
            mnIconDrawItem(itemId);                                            \
            slVRAMCacheLoad(sprite->slot,                                      \
                            ICON_TILE_BYTES,                                   \
                            ((ICON_TRANSFER *)icon)->tiles);                   \
            slHeapSlotRelease(HEAP_SLOT_ICON_TRANSFER);                        \
        }                                                                      \
    }

// The Dragon's Eye, its red item icon, set in the front of the small idol,
// where Akafubu places it.
DEFINE_GABOMBA_STATUE_CHAMBER_SHOW_ITEM(scGabombaStatueChamberShowDragonsEye,
                                        ITEM_DRAGONS_EYE)

// The black orb, the Black Crystal's item icon, resting in the hands of the
// final chamber's idol.
DEFINE_GABOMBA_STATUE_CHAMBER_SHOW_ITEM(scGabombaStatueChamberShowBlackCrystal,
                                        ITEM_BLACK_CRYSTAL)

#undef DEFINE_GABOMBA_STATUE_CHAMBER_SHOW_ITEM

// Unrolls the statue's tongue in the map: the orange roll between the two pink
// drums becomes a tongue running south out of the small idol's chamber, its end
// (metatiles (23, 21) to (25, 21)) the way out to the statue grounds.
static void scGabombaStatueChamberUnrollTongue(void)
{
    fdMapGridCopyMetatileTilesIndicesRect(85, 78, 22, 79, 5, 11);
    fdMapGridCopyMetatileAttributes(85, 78, 5, 11, 22, 15);
    fdMapGridCopyMetatilesTo(86, 30, 86, 20, 5, 2);
    fdMapGridCopyMetatileTilesIndicesRect(86, 30, 84, 22, 9, 2);
}

// Moves the small idol's place in the map with it as it slides east: its old
// metatile (24, 9), in front of the passage north, is freed and metatile (26,
// 9) blocked.
static void scGabombaStatueChamberUncoverPassage(void)
{
    fdMapCopyMetatileAttributeRect(23, 1, 3, 1, 23, 9);
    fdMapCopyMetatileAttributeRect(23, 0, 3, 1, 25, 9);
}

// Opens the hole east of the final chamber's idol in the map, its ladder the
// way down to the Gabomba Catacombs: the hole at metatile (26, 6) and the four
// metatiles around it that lead in.
static void scGabombaStatueChamberOpenSecondHole(void)
{
    fdMapGridCopyMetatileTilesIndicesRect(0, 1, 26, 6, 1, 1);
    fdMapGridCopyMetatileTilesIndicesRect(0, 65, 26, 70, 1, 1);
    fdMapGridCopyMetatileAttributes(0, 2, 3, 3, 25, 5);
}

// The party comes into the small idol's chamber after the statue has swallowed
// the black orb, and Piers asks where it is. In sepia, the view follows the orb
// as they remember it rolling up the groove between the pink drums and
// vanishing into the hole under the idol. Sheba sees light beyond the hole,
// Akafubu comes up the tongue demanding who they are, and Jenna leads him off
// east with the party to the room of the arrow panels.
//
// It plays on arriving from the ceremony by
// GABOMBA_STATUE_CHAMBER_IDOL_FROM_KIBOMBO_STATUE_GROUNDS_CEREMONY_NORTH. The
// question "Are you Kibombo!?" only chooses Akafubu's reply.
static void scGabombaStatueChamberWhereIsTheOrb(void)
{
    ACTOR *crystal = fdActorGetById(ACTOR_BLACK_CRYSTAL);
    SPR   *sprite;
    Uint8 *block;
    Sint32 westSideFacing, eastSideFacing;
    Sint32 leader;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdCameraMoveTo(CAMERA_KEEP, CAMERA_KEEP, CAMERA_KEEP, 0);
    scFieldActorSetPosAndResetMotion(
        fdActorGetById(ACTOR_BLACK_CRYSTAL), toFIXED(392), 0, toFIXED(268));
    slSynch(1);
    leader = MainRoutineStateWork.leaderActorId;
    fdActorSetPosAndFacing(
        leader, toFIXED(360), toFIXED(184), westSideFacing = FACING_NORTHEAST);
    fdActorSetPosAndFacing(
        ACTOR_PIERS, toFIXED(376), toFIXED(184), westSideFacing);
    fdActorSetPosAndFacing(
        ACTOR_KRADEN, toFIXED(360), toFIXED(168), westSideFacing);
    fdActorSetPosAndFacing(ACTOR_SHEBA,
                           toFIXED(423),
                           toFIXED(168),
                           eastSideFacing = FACING_NORTHWEST);
    fdActorSetPosAndFacing(
        ACTOR_JENNA, toFIXED(408), toFIXED(184), eastSideFacing);
    if (crystal != 0)
    {
        sprite                     = crystal->sprite;
        sprite->flags              = 0;
        sprite->count              = 0;
        sprite->image.fullColor    = 0;
        sprite->image.palette      = 0;
        sprite->image.priority     = 1;
        crystal->retainSpriteCache = ACTOR_KEEP_SPRITE_VRAM;
        block = (Uint8 *)slHeapSlotAllocate(HEAP_SLOT_ICON_TRANSFER,
                                            sizeof(ICON_TRANSFER));
        mnIconDrawItem(ITEM_BLACK_CRYSTAL);
        slVRAMCacheLoad(
            sprite->slot, ICON_TILE_BYTES, ((ICON_TRANSFER *)block)->tiles);
        slHeapSlotRelease(HEAP_SLOT_ICON_TRANSFER);
    }
    scGabombaStatueChamberUnrollTongue();
    FieldStateWork->transition = SCENE_TRANSITION(TRANSITION_BACKDROP_FADE, 0);
    fdScriptStartScreenTransition();
    fdScriptWaitTransitionTicks();
    fdScriptWait(40);
    fdActorJump(ACTOR_PIERS, 4, 10);
    fdScriptSetMessageId(MsgTheBlackOrb);
    // "The black orb... Where is it?"
    fdScriptShowMessageAndWait(ACTOR_PIERS, 0);
    fdActorSetAttachedEffect(ACTOR_SHEBA,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    fdActorFaceDirectionAndWait(ACTOR_SHEBA, FACING_WEST);
    // "I saw it roll in there..."
    fdScriptShowMessage(SPEAKER_WINDOW_ABOVE | ACTOR_SHEBA, 0);
    fdActorShowEmoteById(ACTOR_JENNA, EMOTE_IN_FRONT | EMOTE_SWEAT_DROP, 20);
    // "It came in through there and rolled along this groove in the floor..."
    fdScriptShowMessageAndWait(ACTOR_JENNA, 0);
    scFieldActorSetPosAndResetMotion(
        fdActorGetById(ACTOR_BLACK_CRYSTAL), toFIXED(392), 0, toFIXED(340));
    slSoundPlay(SOUND_FADE_OUT_BGM);
    fdPaletteFadeSetTarget(PALETTE_TINT_SEPIA, 0);
    fdPaletteFadeStartInterpolation(40);
    slSynch(40);
    fdActorSetAnimationById(ACTOR_LEFT_DRUM, ANIM_DRUM_TURNING);
    fdActorSetAnimationById(ACTOR_RIGHT_DRUM, ANIM_DRUM_TURNING);
    fdActorWatchAndSetScript(MainRoutineStateWork.leaderActorId,
                             ACTOR_BLACK_CRYSTAL);
    fdActorWatchAndSetScript(ACTOR_JENNA, ACTOR_BLACK_CRYSTAL);
    fdActorWatchAndSetScript(ACTOR_SHEBA, ACTOR_BLACK_CRYSTAL);
    fdActorWatchAndSetScript(ACTOR_PIERS, ACTOR_BLACK_CRYSTAL);
    fdActorWatchAndSetScript(ACTOR_KRADEN, ACTOR_BLACK_CRYSTAL);
    fdScriptWait(10);
    fdCameraSetSpeed(0.8);
    fdCameraMoveTo(392, CAMERA_KEEP, 246, 1);
    fdActorSetSpeed(ACTOR_BLACK_CRYSTAL, 0.8);
    fdActorMoveToAndWait(ACTOR_BLACK_CRYSTAL, 392, 246);
    fdActorSetAnimationById(ACTOR_LEFT_DRUM, ANIM_DRUM_STILL);
    fdActorSetAnimationById(ACTOR_RIGHT_DRUM, ANIM_DRUM_STILL);
    crystal->velocityY = toFIXED(3);
    crystal->gravity   = toFIXED(1) / 2;
    fdActorSetSpeed(ACTOR_BLACK_CRYSTAL, 1.6);
    fdActorMoveToAndWait(ACTOR_BLACK_CRYSTAL, 392, 234);
    fdScriptWait(10);
    fdCameraMoveTo(392, CAMERA_KEEP, 168, 1);
    fdActorSetSpeed(ACTOR_BLACK_CRYSTAL, 0.8);
    fdActorMoveToAndWaitById(ACTOR_BLACK_CRYSTAL, 392, 160);
    fdActorStop(MainRoutineStateWork.leaderActorId);
    fdActorStop(ACTOR_JENNA);
    fdActorStop(ACTOR_SHEBA);
    fdActorStop(ACTOR_PIERS);
    fdActorStop(ACTOR_KRADEN);
    slSynch(1);
    fdActorSetPos(ACTOR_BLACK_CRYSTAL, 0, 0);
    fdScriptWait(20);
    fdPaletteFadeSetTarget(PALETTE_TINT_NONE, 0);
    fdPaletteFadeStartInterpolation(40);
    slSynch(40);
    gmPlayMusic();
    fdActorShowEmoteById(ACTOR_KRADEN, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 40);
    // "It vanished into that hole!"
    fdScriptShowMessage(SPEAKER_WINDOW_ABOVE | ACTOR_KRADEN, 0);
    fdActorShowEmoteById(ACTOR_SHEBA, EMOTE_IN_FRONT | EMOTE_ELLIPSIS, 20);
    // "It looks pretty deep..."
    fdScriptShowMessage(SPEAKER_WINDOW_ABOVE | ACTOR_SHEBA, 0);
    fdActorFaceDirectionAndRefreshById(ACTOR_JENNA, westSideFacing);
    // "Can you see it? Do you think you can reach it?"
    fdScriptShowMessageAndWait(SPEAKER_PORTRAIT_LEFT | ACTOR_JENNA, 0);
    fdActorFaceDirectionById(ACTOR_JENNA, FACING_NORTHWEST, 0);
    fdActorSetSpeed(ACTOR_SHEBA, 0.8);
    fdActorWalkToAndWait(ACTOR_SHEBA, 400, 172);
    fdActorSetAnimationById(ACTOR_SHEBA, ANIM_LEADER_LOOK_AROUND);
    fdScriptWait(20);
    // "Hm... No, I can't even see it."
    fdScriptShowMessage(SPEAKER_WINDOW_ABOVE | ACTOR_SHEBA, 0);
    fdActorSetAnimationById(ACTOR_PIERS, ANIM_SHAKE_HEAD);
    // "It's no use... Now, I'll never see Lemuria again... I am lost..."
    fdScriptShowMessageAndWait(ACTOR_PIERS, 0);
    // "Wait, hold on... I can see light on the other side of this hole..."
    fdScriptShowMessageAndWait(SPEAKER_WINDOW_ABOVE | ACTOR_SHEBA, 0);
    fdActorShowEmoteById(ACTOR_KRADEN, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 0);
    // "A light?"
    fdScriptShowMessage(SPEAKER_WINDOW_ABOVE | ACTOR_KRADEN, 0);
    fdActorFaceDirectionAndWait(ACTOR_KRADEN, FACING_SOUTH_SOUTHEAST);
    // "There must be a room on the other side of this statue..."
    fdScriptShowMessageAndWait(SPEAKER_WINDOW_ABOVE | ACTOR_KRADEN, 0);
    fdActorSetAnimationAndWait(MainRoutineStateWork.leaderActorId, ANIM_NOD);
    slSoundPlay(MUS_SILENCE);
    {
        Sint32 turn = FACING_NORTH_NORTHEAST;
        fdActorSetHorizontalPosAndAngleWithTerrain(
            ACTOR_AKAFUBU, toFIXED(400), toFIXED(320), turn);
    }
    slSynch(1);
    // "Who... Who are you!?"
    fdScriptShowMessageAndWait(ACTOR_AKAFUBU, 0);
    fdActorSetAnimationById(ACTOR_SHEBA, ANIM_STAND);
    slSynch(1);
    fdActorFaceDirection(MainRoutineStateWork.leaderActorId, FACING_SOUTH, 0);
    fdActorFaceDirection(ACTOR_JENNA, FACING_SOUTH, 0);
    fdActorFaceDirection(ACTOR_SHEBA, FACING_SOUTH, 0);
    fdActorFaceDirection(ACTOR_PIERS, FACING_SOUTH, 0);
    fdActorFaceDirection(ACTOR_KRADEN, FACING_SOUTH_SOUTHEAST, 0);
    fdCameraSetSpeed(1.6);
    fdCameraMoveTo(392, CAMERA_KEEP, 200, 1);
    fdActorSetSpeed(ACTOR_AKAFUBU, 1.2);
    fdActorWalkToAndWait(ACTOR_AKAFUBU, 404, 220);
    fdActorJump(ACTOR_AKAFUBU, 4, 10);
    // "What are you doing here? Are you Kibombo!?" Yes: "What? Do you take me
    // for a naive fool!?" No: "Then what are you doing inside the Great..."
    fdMessageShowAtActor(ACTOR_AKAFUBU, 0);
    if (fdScriptAskYesNoWithActorAnimation(MainRoutineStateWork.leaderActorId,
                                           0)
        == 0)
    {
        fdEffectSetAttached(ACTOR_AKAFUBU,
                            ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
        fdScriptWait(20);
        // "What? Do you take me for a naive fool!?"
        fdScriptShowMessageAndWait(ACTOR_AKAFUBU, 0);
        FieldStateWork->msg += 1;
    }
    else
    {
        FieldStateWork->msg += 1;
        fdActorShowEmote(ACTOR_AKAFUBU, EMOTE_IN_FRONT | EMOTE_ANGER_VEIN, 20);
        // "Then what are you doing inside the Great Gabomba!?"
        fdScriptShowMessageAndWait(ACTOR_AKAFUBU, 0);
    }
    fdActorShowEmote(ACTOR_PIERS, EMOTE_IN_FRONT | EMOTE_SCOWL, 20);
    // "We've come to reclaim the black orb you stole!"
    fdScriptShowMessageAndWait(ACTOR_PIERS, 0);
    fdActorShowEmoteById(ACTOR_AKAFUBU, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 40);
    // "Do you really believe I would permit you to take it!?"
    fdScriptShowMessageAndWait(ACTOR_AKAFUBU, 0);
    fdActorShowEmoteById(ACTOR_SHEBA, EMOTE_IN_FRONT | EMOTE_SCOWL, 20);
    // "Hey, watch it! You wouldn't even be in here if it weren't for us!"
    fdScriptShowMessageAndWait(ACTOR_SHEBA, 0);
    fdEffectSetAttached(ACTOR_AKAFUBU,
                        ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    fdScriptWait(20);
    // "What is that supposed to mean?"
    fdScriptShowMessageAndWait(ACTOR_AKAFUBU, 0);
    fdActorSetAnimationById(MainRoutineStateWork.leaderActorId, ANIM_NOD);
    fdActorSetAnimationById(ACTOR_JENNA, ANIM_NOD);
    fdActorSetAnimationById(ACTOR_SHEBA, ANIM_NOD);
    fdActorSetAnimationById(ACTOR_PIERS, ANIM_NOD);
    fdActorSetAnimationAndWait(ACTOR_KRADEN, ANIM_NOD);
    fdActorSetAnimationById(ACTOR_AKAFUBU, ANIM_SHAKE_HEAD);
    // "Why should I believe you? I am Akafubu, the chosen witch doctor of..."
    fdScriptShowMessageAndWait(ACTOR_AKAFUBU, 0);
    fdActorShowEmoteById(ACTOR_JENNA, EMOTE_IN_FRONT | EMOTE_ELLIPSIS, 20);
    fdActorSetSpeed(ACTOR_JENNA, 0.8);
    fdActorWalkToAndWait(ACTOR_JENNA, 420, 228);
    fdActorFaceDirectionAndRefreshById(ACTOR_JENNA, FACING_NORTHWEST);
    fdScriptWait(10);
    fdActorSetSpeed(ACTOR_JENNA, 1.6);
    fdActorWalkToAndWait(ACTOR_JENNA, 412, 222);
    fdActorSetSpeed(ACTOR_JENNA, 1);
    fdActorSetSpeed(ACTOR_AKAFUBU, 1);
    fdActorSetMovementTypeById(ACTOR_JENNA, GabombaStatueChamberWalkOffScript);
    fdScriptWait(10);
    fdActorSetMovementTypeById(ACTOR_AKAFUBU,
                               GabombaStatueChamberWalkOffScript);
    fdScriptWait(60);
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_NOISE);
    fdScriptFinishScreenTransition();
    fdScriptWaitTransitionTicks();
    slGameFlagSet(FLAG_KEEP_PARTY_POSITION);
    slImportScriptSetExitRequest(
        GABOMBA_STATUE_CHAMBER_IDOL_GABOMBA_STATUE_EYES_EAST);
}

// Back in the small idol's chamber with the party, Akafubu walks up to the idol
// and sets the Dragon's Eye in it, and the idol slides east, opening a passage
// north behind it. He says he might be able to retrieve the orb and goes in,
// and the party talks over whether to trust him before following.
//
// It plays on arriving from the room of the arrow panels by
// GABOMBA_STATUE_CHAMBER_IDOL_FROM_GABOMBA_STATUE_EYES_WEST. Answering No to
// Jenna's question counts as one of Felix's weird answers.
static void scGabombaStatueChamberAkafubuOffersToHelp(void)
{
    HEAP_SLOTS *heap;
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    fdCameraMoveTo(CAMERA_KEEP, CAMERA_KEEP, CAMERA_KEEP, 0);
    slSynch(1);
    scGabombaStatueChamberUnrollTongue();
    fdMapGridCenterOnFollowedPoint();
    slSynch(1);
    fdActorSetPosAndFacing(MainRoutineStateWork.leaderActorId,
                           toFIXED(360),
                           toFIXED(216),
                           FACING_NORTHEAST);
    fdActorSetPosAndFacing(
        ACTOR_PIERS, toFIXED(376), toFIXED(216), FACING_NORTHEAST);
    fdActorSetPosAndFacing(ACTOR_KRADEN, toFIXED(360), toFIXED(200), 0);
    fdActorSetPosAndFacing(
        ACTOR_JENNA, toFIXED(408), toFIXED(216), FACING_NORTHWEST);
    fdActorSetPosAndFacing(
        ACTOR_SHEBA, toFIXED(424), toFIXED(200), FACING_WEST);
    fdActorSetPosAndFacing(
        ACTOR_AKAFUBU, toFIXED(392), toFIXED(200), FACING_NORTH_NORTHWEST);
    heap = RamHeapSlots;
    slSynch(1);
    ((FIELD_STATE *)heap->fieldState)->transition =
        SCENE_TRANSITION(TRANSITION_BACKDROP_FADE, 0);
    fdScriptStartScreenTransition();
    fdScriptWaitTransitionTicks();
    scFieldScriptWait(40);
    fdActorFaceDirection(ACTOR_AKAFUBU, FACING_NORTH_NORTHEAST, 20);
    fdActorFaceDirectionAndWait(ACTOR_AKAFUBU, FACING_SOUTH_SOUTHWEST);
    fdActorShowEmoteById(ACTOR_AKAFUBU, EMOTE_IN_FRONT | EMOTE_LIGHT_BULB, 40);
    fdActorFaceDirection(ACTOR_PIERS, FACING_NORTH, 0);
    fdActorFaceDirection(ACTOR_JENNA, FACING_NORTH, 0);
    fdActorFaceDirection(ACTOR_KRADEN, FACING_NORTH_NORTHEAST, 0);
    fdActorFaceDirection(ACTOR_SHEBA, FACING_NORTHWEST, 0);
    fdActorSetSpeed(ACTOR_AKAFUBU, 0.8);
    fdActorWalkToAndWait(ACTOR_AKAFUBU, 392, 168);
    fdScriptPlaySound(SE_HIDDEN_PASSAGE_OPEN);
    scGabombaStatueChamberShowDragonsEye();
    scFieldScriptWait(40);
    fdScriptPlaySound(SE_PUSH);
    fdActorGetById(ACTOR_SEATED_IDOL)->motionFlags = 0;
    scGabombaStatueChamberUncoverPassage();
    fdActorSetSpeed(ACTOR_SEATED_IDOL, 0.4);
    fdActorMoveToAndWait(ACTOR_SEATED_IDOL, 424, 152);
    fdActorFaceDirectionAndWait(ACTOR_AKAFUBU, FACING_SOUTH_SOUTHWEST);
    scFieldScriptSetMessageId((Sint32)MsgIMightBe);
    // "I might be able to retrieve the orb."
    fdScriptShowMessage(SPEAKER_WINDOW_ABOVE | ACTOR_AKAFUBU, 0);
    fdActorSetAnimationAndWait(ACTOR_AKAFUBU, ANIM_NOD);
    fdActorWalkToAndWait(ACTOR_AKAFUBU, 392, 140);
    slSynch(1);
    fdActorSetPos(ACTOR_AKAFUBU, 0, 0);
    slSynch(1);
    fdActorShowEmoteById(ACTOR_JENNA, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 20);
    fdActorFaceDirection(ACTOR_JENNA, FACING_WEST, 0);
    // "Do you think Akafubu will really return the orb to us?" Yes: "Maybe we
    // had him all wrong..." No: "I think Jenna is right. It sounds like
    // he's..."
    fdMessageShowAtActor(SPEAKER_WINDOW_ABOVE | ACTOR_JENNA, 0);
    if (fdScriptAskYesNoWithActorAnimation(MainRoutineStateWork.leaderActorId,
                                           0)
        == 0)
    {
        fdActorFaceDirectionAndWait(ACTOR_PIERS, FACING_EAST);
        fdActorSetAnimation(ACTOR_PIERS, ANIM_NOD);
        // "Maybe we had him all wrong..."
        fdScriptShowMessage(SPEAKER_WINDOW_ABOVE | ACTOR_PIERS, 0);
        ((FIELD_STATE *)heap->fieldState)->msg++;
    }
    else
    {
        ((FIELD_STATE *)heap->fieldState)->msg++;
        fdActorFaceDirectionAndWait(ACTOR_PIERS, FACING_WEST);
        // "I think Jenna is right. It sounds like he's going to return what
        // he..."
        fdScriptShowMessage(SPEAKER_WINDOW_ABOVE | ACTOR_PIERS, 0);
        scGabombaStatueChamberCountAnswer();
    }
    fdActorFaceDirection(ACTOR_SHEBA, FACING_WEST, 0);
    fdActorSetAttachedEffect(ACTOR_SHEBA,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    scFieldScriptWait(20);
    // "I thought Akafubu was an evil man, but I guess we were wrong..."
    fdScriptShowMessage(SPEAKER_WINDOW_ABOVE | ACTOR_SHEBA, 0);
    fdActorFaceDirectionAndWait(ACTOR_KRADEN, FACING_EAST);
    fdActorSetAnimation(ACTOR_KRADEN, ANIM_SHAKE_HEAD);
    // "You never can tell, Sheba..."
    fdScriptShowMessage(SPEAKER_WINDOW_ABOVE | ACTOR_KRADEN, 0);
    fdActorFaceDirectionAndWait(ACTOR_KRADEN, FACING_NORTH_NORTHEAST);
    // "We have little choice but to trust that he will return it. Come on!"
    fdScriptShowMessage(SPEAKER_WINDOW_ABOVE | ACTOR_KRADEN, 0);
    fdActorFaceDirectionAndWait(ACTOR_KRADEN, FACING_SOUTH_SOUTHEAST);
    fdActorSetAnimationAndWait(ACTOR_KRADEN, ANIM_NOD);
    // "Let's go, Felix!"
    fdScriptShowMessage(SPEAKER_WINDOW_ABOVE | ACTOR_KRADEN, 0);
    fdActorFaceDirection(ACTOR_PIERS, FACING_WEST, 0);
    fdActorFaceDirection(ACTOR_PIERS, FACING_WEST, 20);
    fdActorSetAnimation(MainRoutineStateWork.leaderActorId, ANIM_NOD);
    fdActorSetAnimation(ACTOR_PIERS, ANIM_NOD);
    fdActorSetAnimation(ACTOR_JENNA, ANIM_NOD);
    fdActorSetAnimationAndWait(ACTOR_SHEBA, ANIM_NOD);
    fdActorSetSpeed(ACTOR_KRADEN, 0.8);
    fdActorSetSpeed(ACTOR_PIERS, 0.8);
    fdActorSetSpeed(ACTOR_JENNA, 1);
    fdActorSetSpeed(ACTOR_SHEBA, 1.2);
    {
        const Uint32 *path = GabombaStatueChamberRejoinLeaderScript;

        fdActorSetScript(ACTOR_KRADEN, path);
        fdActorSetScript(ACTOR_PIERS, path);
        fdActorSetScript(ACTOR_JENNA, path);
        fdActorRunScriptAndWait(ACTOR_SHEBA, path);
    }
    fdScriptSetFlag(FLAG_AKAFUBU_OFFERED_HELP);
    fdScriptEnd();
}

// Sets up whichever of the three rooms is being entered.
Sint32 scInit(void)
{
    FIELD_STATE *state;
    Sint16       scene;

    state = RamHeapSlots->fieldState;
    state->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_LEADER);
    ((ACTOR *)fdActorGetById(fdPartyGetLeaderActor()))->priorityFlags |=
        ACTOR_PRIORITY_IGNORES_RISES;
    scene = MainRoutineStateWork.next;
    if (scene == SCENE_GABOMBA_STATUE_CHAMBER_IDOL)
        scGabombaStatueChamberInitIdol();
    else if (scene == SCENE_GABOMBA_STATUE_CHAMBER_LIFT)
        scGabombaStatueChamberInitLift();
    else if (scene == SCENE_GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR)
        scGabombaStatueChamberInitWitchDoctor();
    return 0;
}

Sint32 scPrepareMap(void)
{
    return 0;
}

// Sets up the small idol's chamber. Once Akafubu has offered his help, the
// tongue is out and the idol stands aside from the passage, the Dragon's Eye in
// it; before that, arriving from the ceremony or from the arrow panels plays
// his two scenes. Coming in by the tongue makes Retreat in the final chamber
// lead back to it.
static void scGabombaStatueChamberInitIdol(void)
{
    fdActorDisableById(ACTOR_SEATED_IDOL);
    fdActorDisableById(ACTOR_LEFT_DRUM);
    fdActorDisableById(ACTOR_RIGHT_DRUM);
    slSynch(1);
    if (slGameFlagGet(FLAG_AKAFUBU_OFFERED_HELP))
    {
        scGabombaStatueChamberUnrollTongue();
        scGabombaStatueChamberUncoverPassage();
        fdActorSetPos(ACTOR_SEATED_IDOL, 424, 152);
        slSynch(1);
        scGabombaStatueChamberShowDragonsEye();
    }
    else
    {
        Sint32 entrance;

        entrance = MainRoutineStateWork.entrance;
        if (entrance
            == GABOMBA_STATUE_CHAMBER_IDOL_FROM_KIBOMBO_STATUE_GROUNDS_CEREMONY_NORTH)
        {
            scGabombaStatueChamberWhereIsTheOrb();
            return;
        }
        if (entrance
            == GABOMBA_STATUE_CHAMBER_IDOL_FROM_GABOMBA_STATUE_EYES_WEST)
        {
            scGabombaStatueChamberAkafubuOffersToHelp();
            return;
        }
    }
    {
        MAIN_ROUTINE_STATE *routine = &MainRoutineStateWork;

        if (routine->entrance
            == GABOMBA_STATUE_CHAMBER_IDOL_KIBOMBO_STATUE_GROUNDS)
        {
            slGameFlagClear(FLAG_GABOMBA_RETREAT_TO_ENTRANCE);
            slGameFlagSet(FLAG_GABOMBA_RETREAT_TO_IDOL);
        }
    }
}

// Sets up the corridor with the lift: with the lift at the foot of the shaft if
// the party left it there, or riding back up if the party arrives from the
// final chamber.
static void scGabombaStatueChamberInitLift(void)
{
    if (slGameFlagGet(FLAG_KEEP_PARTY_POSITION))
    {
        if (slGameFlagGet(FLAG_LIFT_DOWN))
        {
            MAP_STATE *map   = RamHeapSlots->mapGrid;
            MAP_LAYER *front = &map->layers[0];
            MAP_LAYER *back  = &map->layers[2];
            Sint32     step  = 1;
            Sint32     i;

            fdBlendScriptSuspend();
            for (i = 0; i < LIFT_TRAVEL; i++)
            {
                if (i >= LIFT_DESCENT_BLEND_START
                    && i <= LIFT_DESCENT_BLEND_START + LIFT_BLEND_TICKS - 1)
                {
                    Uint32 blend  = LIFT_BLEND_BOTTOM(step) << 8;

                    blend        |= BLEND_WEIGHT_MAX - LIFT_BLEND_BOTTOM(step);
                    REG_BLDALPHA  = blend;
                    step++;
                }
                front->offsetY += toFIXED(1);
                back->offsetY  += toFIXED(1);
            }
            fdMapGridCenterOnFollowedPoint();
            slSynch(1);
        }
    }
    else if (MainRoutineStateWork.entrance
             == GABOMBA_STATUE_CHAMBER_LIFT_GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR)
    {
        scGabombaStatueChamberRideLiftBackUp();
    }
}

// Sets up the final chamber: once the Gabomba's message is carried, its hole is
// open and Akafubu gone; before that, the black orb rests in the idol's hands.
// Climbing up from the Gabomba Catacombs, Retreat leads back to where the party
// came into the statue: the room of pinions, or the tongue.
static void scGabombaStatueChamberInitWitchDoctor(void)
{
    Uint32 i;

    for (i = 0; i <= STONE_DOOR_HALVES - 1; i++)
        fdActorSetSpritePriority(i + ACTOR_FIRST_DOOR_HALF, 2);
    fdActorDisableById(ACTOR_SEATED_IDOL);
    fdActorGetById(ACTOR_SEATED_IDOL)->y.fixed = 0;
    if (slGameFlagGet(FLAG_GABOMBA_MESSAGE_CARRIED))
    {
        scGabombaStatueChamberOpenSecondHole();
        fdActorSetPos(ACTOR_CHAMBER_AKAFUBU, 0, 0);
    }
    else
    {
        scGabombaStatueChamberShowBlackCrystal();
    }
// The Japanese edition does not set the retreat.
#if GABOMBA_WITCH_DOCTOR_RETREAT_TO_LAST_DOOR
    if (MainRoutineStateWork.entrance
        == GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR_GABOMBA_CATACOMBS_TELEPORTERS)
    {
        if (slGameFlagGet(FLAG_GABOMBA_RETREAT_TO_ENTRANCE))
        {
            MainRoutineStateWork.retreatScene = SCENE_GABOMBA_STATUE_ENTRANCE;
            MainRoutineStateWork.retreatEntrance =
                GABOMBA_STATUE_ENTRANCE_KIBOMBO_STATUE_GROUNDS;
        }
        else if (slGameFlagGet(FLAG_GABOMBA_RETREAT_TO_IDOL))
        {
            MainRoutineStateWork.retreatScene =
                SCENE_GABOMBA_STATUE_CHAMBER_IDOL;
            MainRoutineStateWork.retreatEntrance =
                GABOMBA_STATUE_CHAMBER_IDOL_KIBOMBO_STATUE_GROUNDS;
        }
    }
#endif
}

// clang-format off
// Jenna, then Akafubu, walks east out of the small idol's chamber.
static Uint32 GabombaStatueChamberWalkOffScript[] = {
    SC_ANIMATION(ANIM_WALK),
    SC_MOVE(428, 0, 234),
    SC_SYNC,
    SC_MOVE(488, 0, 234),
    SC_SYNC,
    SC_END,
};

// A companion walks to Felix's place and is put away, as the party follows Akafubu.
static Uint32 GabombaStatueChamberRejoinLeaderScript[] = {
    SC_ANIMATION(ANIM_WALK),
    SC_MOVE(360, 0, 216),
    SC_SYNC,
    SC_ANIMATION(ANIM_STAND),
    SC_POSITION_ORIGIN,
    SC_END,
};

// The new witch doctor spins round once, a 32nd of a turn a tick.
static Uint32 GabombaStatueChamberSpinScript[] = {
    SC_ADD(SW_FACING, TRIG_TURN / 32),
    SC_WAIT(1),
    SC_LOOP(32, SC_TOP),
    SC_END,
};

// The chest appears 64 pixels above the floor before the idol and sinks to it, a pixel a tick.
static Sint32 GabombaStatueChamberChestDescendsScript[] = {
    SC_POSITION(392, 64, 124),
    SC_WAIT(1),
    SC_LABEL(1),
    SC_ADD(SW_Y, toFIXED(-1)),
    SC_WAIT(1),
    SC_LOOP(64, SC_TO(1)),
    SC_WAIT(1),
    SC_END,
};

// The chest rises away, two pixels a tick for 80 ticks, and is put away.
static Uint32 GabombaStatueChamberChestRisesScript[] = {
    SC_ADD(SW_Y, toFIXED(2)),
    SC_WAIT(1),
    SC_LOOP(80, SC_TOP),
    SC_POSITION_ORIGIN,
    SC_END,
};

// Kraden, then Felix, walks to the path below the idol and down it, south, out of the final
// chamber.
static Uint32 GabombaStatueChamberPartyLeavesScript[] = {
    SC_ANIMATION(ANIM_WALK), SC_MOVE(392, 0, 148),
    SC_SYNC,   SC_MOVE(392, 0, 236),
    SC_SYNC,   SC_ANIMATION(ANIM_STAND),
    SC_END,
};

// Turns a stone door half the other way: the halves east of the path.
static Sint32 GabombaStatueChamberMirroredScript[] = {
    SC_SET(SW_SCALE_X, -toFIXED(1)),
    SC_END,
};

static ACTOR *GabombaStatueChamberShownItem = NULL;

SCENE_ENTRANCE SceneEntrances[] = {
    {0, CONDITION_ALWAYS, 392, 0, 152, FACING_SOUTH, 0, -1, -1, -1, -1, 0},
    {SCENE_TABLE_END},
};

static SCENE_REGION GabombaStatueChamberIdolExitRegions[] = {
    {464, 16, 144, 480, 32, 160, CONDITION_ALWAYS,
     GABOMBA_STATUE_CHAMBER_IDOL_GABOMBA_STATUE_EYES_EAST},
    {SCENE_TABLE_END},
};

Uint32 SceneExits[] = {
    SCENE_EXITS(GabombaStatueChamberIdol),
    SCENE_EXIT_UNLESS(GABOMBA_STATUE_CHAMBER_IDOL_GABOMBA_STATUE_UPPER_COGS,
                      GabombaStatueUpperCogs,
                      GABOMBA_STATUE_UPPER_COGS_GABOMBA_STATUE_CHAMBER_IDOL,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(GABOMBA_STATUE_CHAMBER_IDOL_GABOMBA_STATUE_EYES_EAST, GabombaStatueEyes,
                      GABOMBA_STATUE_EYES_GABOMBA_STATUE_CHAMBER_IDOL_EAST, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(GABOMBA_STATUE_CHAMBER_IDOL_KIBOMBO_STATUE_GROUNDS,
                      KibomboStatueGrounds,
                      KIBOMBO_STATUE_GROUNDS_GABOMBA_STATUE_CHAMBER_IDOL,
                      FLAG_KIBOMBO_AT_CEREMONY),
    SCENE_EXIT_UNLESS(GABOMBA_STATUE_CHAMBER_IDOL_KIBOMBO_STATUE_GROUNDS,
                      KibomboStatueGroundsCeremony,
                      KIBOMBO_STATUE_GROUNDS_CEREMONY_GABOMBA_STATUE_CHAMBER_IDOL_SOUTH,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(GABOMBA_STATUE_CHAMBER_IDOL_GABOMBA_STATUE_CHAMBER_LIFT,
                      GabombaStatueChamberLift,
                      GABOMBA_STATUE_CHAMBER_LIFT_GABOMBA_STATUE_CHAMBER_IDOL,
                      EXIT_FLAG_NONE),
    SCENE_EXITS(GabombaStatueChamberLift),
    SCENE_EXIT(GABOMBA_STATUE_CHAMBER_LIFT_GABOMBA_STATUE_CHAMBER_IDOL, GabombaStatueChamberIdol,
               GABOMBA_STATUE_CHAMBER_IDOL_GABOMBA_STATUE_CHAMBER_LIFT),
    SCENE_EXIT(GABOMBA_STATUE_CHAMBER_LIFT_GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR,
               GabombaStatueChamberWitchDoctor,
               GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR_GABOMBA_STATUE_CHAMBER_LIFT),
    SCENE_EXITS(GabombaStatueChamberWitchDoctor),
    SCENE_EXIT(GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR_GABOMBA_STATUE_CHAMBER_LIFT,
               GabombaStatueChamberLift,
               GABOMBA_STATUE_CHAMBER_LIFT_GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR),
    SCENE_EXIT(GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR_GABOMBA_CATACOMBS_TELEPORTERS,
               GabombaCatacombsTeleporters,
               GABOMBA_CATACOMBS_TELEPORTERS_GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR),
    SCENE_EXIT(GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR_TO_KIBOMBO_HOUSES, KibomboHouses,
               KIBOMBO_HOUSES_FROM_GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR),
    SCENE_EXITS_END,
};

static ACTOR_PLACE GabombaStatueChamberIdolActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_SEATED_IDOL, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        392, 0, 152, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_PINK_DRUM, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        328, 0, 256, FACING_EAST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_PINK_DRUM, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        456, 0, 256, FACING_EAST, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_PIERS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_KRADEN, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_SHEBA, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_JENNA, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_AKAFUBU, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_MARKER, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

static ACTOR_PLACE GabombaStatueChamberWitchDoctorActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_SEATED_IDOL, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        392, 0, 88, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_KRADEN, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_AKAFUBU, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        392, 0, 136, FACING_NORTH_NORTHEAST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_MARKER, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
        392, 0, 84, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_CHEST, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
        0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_BLOCK, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
        0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_AKAFUBU_WITCH_DOCTOR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_NORTH_NORTHEAST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STONE_DOOR_HALF, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        336, 0, 264, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STONE_DOOR_HALF, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        352, 0, 264, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_STONE_DOOR_HALF, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        368, 0, 264, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_STONE_DOOR_HALF, CONDITION_ALWAYS,
        (Sint32)GabombaStatueChamberMirroredScript,
        416, 0, 264, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_STONE_DOOR_HALF, CONDITION_ALWAYS,
        (Sint32)GabombaStatueChamberMirroredScript,
        432, 0, 264, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_STONE_DOOR_HALF, CONDITION_ALWAYS,
        (Sint32)GabombaStatueChamberMirroredScript,
        448, 0, 264, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_STONE_DOOR_HALF, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        336, 0, 328, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_STONE_DOOR_HALF, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        352, 0, 328, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_STONE_DOOR_HALF, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        368, 0, 328, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_STONE_DOOR_HALF, CONDITION_ALWAYS,
        (Sint32)GabombaStatueChamberMirroredScript,
        416, 0, 328, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_STONE_DOOR_HALF, CONDITION_ALWAYS,
        (Sint32)GabombaStatueChamberMirroredScript,
        432, 0, 328, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_STONE_DOOR_HALF, CONDITION_ALWAYS,
        (Sint32)GabombaStatueChamberMirroredScript,
        448, 0, 328, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_STONE_DOOR_HALF, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        336, 0, 392, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_STONE_DOOR_HALF, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        352, 0, 392, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_STONE_DOOR_HALF, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        368, 0, 392, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_STONE_DOOR_HALF, CONDITION_ALWAYS,
        (Sint32)GabombaStatueChamberMirroredScript,
        416, 0, 392, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_STONE_DOOR_HALF, CONDITION_ALWAYS,
        (Sint32)GabombaStatueChamberMirroredScript,
        432, 0, 392, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_STONE_DOOR_HALF, CONDITION_ALWAYS,
        (Sint32)GabombaStatueChamberMirroredScript,
        448, 0, 392, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    {SCENE_TABLE_END},
};

static ACTOR_PLACE GabombaStatueChamberPlacements[] = {
    {SCENE_TABLE_END},
};
// clang-format on

static CUE GabombaStatueChamberIdolCues[] = {
    {STEP_CUE_WALKING_INTO(FACING_NORTH),
     GABOMBA_STATUE_CHAMBER_IDOL_GABOMBA_STATUE_UPPER_COGS, CONDITION_ALWAYS,
     SCRIPT_REF(scGabombaStatueChamberStepIntoFirstHole)},
    {CUE_EXIT,
     GABOMBA_STATUE_CHAMBER_IDOL_KIBOMBO_STATUE_GROUNDS, CONDITION_ALWAYS,
     GABOMBA_STATUE_CHAMBER_IDOL_KIBOMBO_STATUE_GROUNDS},
    {CUE_EXIT,
     GABOMBA_STATUE_CHAMBER_IDOL_GABOMBA_STATUE_CHAMBER_LIFT, CONDITION_ALWAYS,
     GABOMBA_STATUE_CHAMBER_IDOL_GABOMBA_STATUE_CHAMBER_LIFT},
    {CUE_TABLE_END},
};

static CUE GabombaStatueChamberLiftCues[] = {
    {CUE_EXIT,
     GABOMBA_STATUE_CHAMBER_LIFT_GABOMBA_STATUE_CHAMBER_IDOL, CONDITION_ALWAYS,
     GABOMBA_STATUE_CHAMBER_LIFT_GABOMBA_STATUE_CHAMBER_IDOL},
    {CUE_EXIT,
     GABOMBA_STATUE_CHAMBER_LIFT_GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR, CONDITION_ALWAYS,
     GABOMBA_STATUE_CHAMBER_LIFT_GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR},
    {CUE_STEP,
     METATILE_BEHAVIOR_LIFT, FLAG_LEADER_ON_LIFT,
     SCRIPT_REF(scGabombaStatueChamberRideLiftDown)},
    {CUE_STEP,
     METATILE_BEHAVIOR_SOUTH_OF_LIFT, CONDITION_ALWAYS,
     SCRIPT_REF(scGabombaStatueChamberStepOffLift)},
    {CUE_TABLE_END},
};

static CUE GabombaStatueChamberWitchDoctorCues[] = {
    {CUE_EXIT,
     GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR_GABOMBA_STATUE_CHAMBER_LIFT, CONDITION_ALWAYS,
     GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR_GABOMBA_STATUE_CHAMBER_LIFT},
    {STEP_CUE_WALKING,
     GABOMBA_STATUE_CHAMBER_WITCH_DOCTOR_GABOMBA_CATACOMBS_TELEPORTERS, CONDITION_ALWAYS,
     SCRIPT_REF(scGabombaStatueChamberStepIntoSecondHole)},
    {CUE_STEP,
     METATILE_BEHAVIOR_BELOW_AKAFUBU, FLAG_AKAFUBU_REACHED_CHAMBER,
     SCRIPT_REF(scGabombaStatueChamberAkafubuReachesChamber)},
    {CUE_TALK, ACTOR_CHAMBER_AKAFUBU, CONDITION_ALWAYS, MSGNO(MsgYourBlackOrb)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_CHAMBER_AKAFUBU, CONDITION_ALWAYS,
     MSGNO(MsgOeiaWhatAm)},
    {EXAMINE_CUE_FACING(FACING_NORTH),
     METATILE_BEHAVIOR_IDOL, FLAG_GABOMBA_MESSAGE_CARRIED,
     SCRIPT_REF(scGabombaStatueChamberGabombaNamesWitchDoctor)},
    {CUE_TABLE_END},
};

static CUE GabombaStatueChamberCues[] = {
    {CUE_TABLE_END},
};
