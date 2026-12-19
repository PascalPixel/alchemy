// Inside Alhafra's houses, inn, shop and Sanctum, whose people are taking in
// neighbors who lost their homes to the tidal wave.
//
// The first time Felix walks into the inn's upstairs room he finds Alex there,
// also waiting for a boat; in the crowded house an old couple of houseguests
// send the lady of the house for tea. After Briggs is caught Alex asks about
// it, and once the boat's mast is cleared and Alex has gone, a game carried
// over from Golden Sun in which Isaac beat Deadbeard has two sailors in his
// room telling how Isaac picked Crossbone Isle clean. The people's tables
// change at those two points (FLAG_BRIGGS_CAUGHT and
// FLAG_ALHAFRA_MAST_CLEARED).

#include "field/field_engine.h"
#include "field/field_engine_script.h"
#include "flags.h"
#include "macros.h"
#include "scene/exits/alhafra.h"
#include "field/script_inline.h"
#include "field/call.h"
#include "edition.h"
#include "field/actor_script.h"
#include "shop/shop.h"
#include "text/msg_ids.h"

// The old couple's heads and shoulders, drawn again over the crates they stand
// in front of (scAlhafraRoomsDrawFirstGuestSprite,
// scAlhafraRoomsDrawSecondGuestSprite).
EFFECT_SPR AlhafraRoomsSecondGuestSprite BSS_DATA ALIGNED(16);
EFFECT_SPR AlhafraRoomsFirstGuestSprite BSS_DATA  ALIGNED(16);

// Talks each person gives once, the first time spoken to.
#define FLAG_GUESTS_ASKED_FOR_TEA 0x8b1
#define FLAG_HOST_TOLD_OF_REPAIRS 0x8b8

// Set, once the mast is cleared, when Felix comes into the rooms east of x 512
// on the map; only then are the sailors of the Crossbone Isle tale placed.
#define FLAG_ENTERED_IN_THE_EAST  FLAG_SCENE_TEMP(0x00)

// The metatile behaviours the step and examine cues answer, by their behaviour
// in the map.
enum
{
    METATILE_BEHAVIOR_MEET_ALEX        = 30, // Across the inn's upstairs room,
                                             // metatiles (28, 19) to (28, 21):
                                             // Felix meets Alex.
    METATILE_BEHAVIOR_SAILORS_TALE     = 31, // Across Alex's old room,
                                             // metatiles (31, 19) to (31, 22):
                                             // the sailors' tale.
    // The stoves and the oven, by what is cooking on them: seasonal veggies
    // with lamb, metatile (5, 4); a seafood pie, metatiles (4, 18) and (5, 18);
    // a seafood soup, metatile (23, 4); and Alhafra's famous broiled lobster,
    // metatiles (46, 4) and (47, 4).
    METATILE_BEHAVIOR_VEGGIES_AND_LAMB = 214,
    METATILE_BEHAVIOR_SEAFOOD_PIE      = 215,
    METATILE_BEHAVIOR_SEAFOOD_SOUP     = 216,
    METATILE_BEHAVIOR_BROILED_LOBSTER  = 217,
    // Unused: no metatile of the map has it. Its row tells of a seafood stew.
    METATILE_BEHAVIOR_SEAFOOD_STEW     = 200
};

// The ways between the east building's rooms: from its hall into the small back
// room with a bed and out again, from the room upstairs into the family's room
// behind it and out, and up the hall's stairs to the room upstairs and down. A
// way's exit and the entrance it leads to share its number.
typedef enum ALHAFRA_ROOMS_WAY
{
    WAY_OUT_OF_THE_BACK_ROOM = 20,
    WAY_INTO_THE_BACK_ROOM,
    WAY_OUT_OF_THE_FAMILYS_ROOM,
    WAY_INTO_THE_FAMILYS_ROOM,
    WAY_DOWN_THE_STAIRS,
    WAY_UP_THE_STAIRS
} ALHAFRA_ROOMS_WAY;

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

// Alhafra's houses' people, numbering the rows of all three placement tables:
// the same row is the same person in each, put out of sight (-56, -56) while
// away. The tables part only in their last rows.
typedef enum ALHAFRA_ROOMS_ACTOR_ID
{
    ACTOR_ITEM_SHOPKEEPER = ACTOR_FIRST_PLACED,
    ACTOR_PRIEST,                     // The Sanctum's priest, who tells of
                                      // Garoh's curse.
    ACTOR_WOMAN_ANGRY_AT_THE_SALE,    // "I don't care if it WAS broken! The
                                      // mayor shouldn't have up and sold..."
    ACTOR_WOMAN_ON_THE_SHABBY_BUYERS, // "Those guys who bought the boat looked
                                      // kinda shabby..."
    // The couple taking in neighbors whose house the tidal wave destroyed, and
    // their two guests, the old man who keeps asking for tea and his wife.
    ACTOR_HOST,
    ACTOR_HOSTESS,
    ACTOR_DEMANDING_GUEST,
    ACTOR_DEMANDING_GUESTS_WIFE,
    ACTOR_INNKEEPER,
    ACTOR_INN_WORKER,                     // "You see how full our inn is? You'd
                                          // think we'd be making money..."
    ACTOR_MAN_ASKING_FOR_MONEY,           // The townsfolk lodged at the inn.
                                          // "The town ought to give money to
                                          // all the people who suffered..."
    ACTOR_WOMAN_ON_THE_CRAMMED_ROOMS,     // "I can't believe the innkeeper is
                                          // renting out more rooms..."
    ACTOR_INN_COOK,                       // "The innkeeper told me to use only
                                          // the cheapest ingredients..."
    ACTOR_MAN_ON_THE_MEALS,               // "The innkeeper serves his paying
                                          // guests better meals than we
                                          // Alhafrans"
    ACTOR_WOMAN_ON_THE_MEALS,             // "We're all guests in the same inn,
                                          // so why is my meal so awful?"
    ACTOR_HUNGRY_CHILD,                   // "Ohhh... I'm hungry... My tummy
                                          // hurts..."
    ACTOR_CHILD_MISSING_MEAT,             // "I don't think I've had a bite of
                                          // meat or fish..."
    ACTOR_MAN_ANGRY_AT_THE_MAYOR,         // The family crowded into one room.
                                          // "I'll never forgive the mayor for
                                          // failing to come to our aid..."
    ACTOR_WOMAN_WORRIED_ABOUT_HER_GUESTS, // "Our guests are very upset with the
                                          // mayor."
    ACTOR_BOY_ON_THE_MAYORS_TREASURE,     // "My pop's been lookin' around, an'
                                          // he says the mayor keeps all his
                                          // treasure..."
    ACTOR_CHILD_COOPED_UP,                // "Why do we all have to be cooped up
                                          // in such a small room?"
    ACTOR_MAN_BEARING_THE_DISCOMFORT,     // "We all have to bear the discomfort
                                          // of this place..."
    ACTOR_WOMAN_EYEING_THE_WARRIOR,       // Who eyes the warrior next door:
                                          // "...so suave and handsome."
    ACTOR_ALEX                            // Alex, in the room next door, until
                                          // the mast is cleared.
} ALHAFRA_ROOMS_ACTOR_ID;

// The last rows of AlhafraRoomsActorPlacementsOnceTheMastIsCleared: two sailors
// in Alex's room, one telling the other of Crossbone Isle.
typedef enum ALHAFRA_ROOMS_SAILORS_ACTOR_ID
{
    ACTOR_SAILOR_TELLING_OF_CROSSBONE_ISLE = ACTOR_ALEX,
    ACTOR_SAILOR_EAGER_TO_JOIN // "If he's looking for a pirate crew, he can
                               // count me in!"
} ALHAFRA_ROOMS_SAILORS_ACTOR_ID;

extern ACTOR_PLACE ActorPlacements[];
static ACTOR_PLACE AlhafraRoomsActorPlacementsOnceBriggsIsCaught[];
static ACTOR_PLACE AlhafraRoomsActorPlacementsOnceTheMastIsCleared[];
static CUE         AlhafraRoomsCues[];
static CUE         AlhafraRoomsCuesOnceBriggsIsCaught[];
static CUE         AlhafraRoomsCuesOnceTheMastIsCleared[];
static Uint32      AlhafraRoomsTravelersWalkOffScript[];

// The houses' people: before Briggs is caught, after, and once the mast is
// cleared.
const ACTOR_PLACE *scGetActorPlacements(void)
{
    if (fdScriptGetFlag(FLAG_ALHAFRA_MAST_CLEARED))
        return AlhafraRoomsActorPlacementsOnceTheMastIsCleared;
    if (fdScriptGetFlag(FLAG_BRIGGS_CAUGHT))
        return AlhafraRoomsActorPlacementsOnceBriggsIsCaught;
    return ActorPlacements;
}

// The first time Felix walks into the inn's upstairs room (metatiles (28, 19)
// to (28, 21)), he walks up to Alex, who says the town's only boat has been
// sold and that he too is resting here while he looks for one.
static void scAlhafraRoomsMeetAlex(void)
{
    fdScriptSetFlag(FLAG_ALHAFRA_MET_ALEX);
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    scFieldScriptSetMessageId((Sint32)MsgAlhafraRoomsSoYouveFinallyCome);
    fdCameraMoveToActorById(ACTOR_ALEX, 1);
    fdActorWalkToAndWait(ACTOR_FELIX, 452, 335);
    fdActorFaceDirection(ACTOR_FELIX, FACING_WEST, 0);
    fdCameraWaitForArrival();
    fdActorFaceDirection(ACTOR_ALEX, FACING_SOUTHEAST, 0);
    scFieldScriptWait(20);
    // "So, you've finally come."
    scFieldScriptShowMessageThenWait(SPEAKER_WINDOW_BELOW | ACTOR_ALEX, 0, 10);
    scFieldActorStartRepeatedMotion(ACTOR_FELIX, 3);
    fdActorSetAttachedEffect(ACTOR_FELIX,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    scFieldScriptWait(50);
    fdActorSetAnimationAndWait(ACTOR_ALEX, ANIM_NOD);
    scFieldScriptWait(10);
    // "I had suspected we might run into each other again, since we both..."
    scFieldScriptShowMessageThenWait(SPEAKER_WINDOW_BELOW | ACTOR_ALEX, 0, 10);
    fdActorSetAnimationAndWait(ACTOR_FELIX, ANIM_NOD);
    scFieldScriptWait(20);
    fdActorSetAnimationAndWait(ACTOR_ALEX, ANIM_SHAKE_HEAD);
    // "Unfortunately, the only boat this town possesses has already been sold."
    scFieldScriptShowMessageThenWait(SPEAKER_WINDOW_BELOW | ACTOR_ALEX, 0, 10);
    fdActorRunRepeatedMotion(ACTOR_ALEX, 2);
    scFieldScriptWait(10);
    // "I will be resting here in Alhafra a bit longer. I have traveled long..."
    scFieldScriptShowMessageThenWait(SPEAKER_WINDOW_BELOW | ACTOR_ALEX, 0, 10);
    fdActorSetAnimationAndWait(ACTOR_ALEX, ANIM_NOD);
    scFieldScriptWait(10);
    // "Perhaps we can get along at least until we both depart."
    scFieldScriptShowMessageThenWait(SPEAKER_WINDOW_BELOW | ACTOR_ALEX, 0, 10);
    fdActorFaceDirection(ACTOR_ALEX, FACING_NORTH, 0);
    scFieldScriptWait(20);
    scScriptCameraFollowActor(MainRoutineStateWork.leaderActorId, 1);
    fdCameraWaitForArrival();
    fdScriptEnd();
}

// Alhafra's shops, as mnShopRun numbers them.
enum
{
    SHOP_ALHAFRA_ITEMS = 9
};

// Alhafra's inn, as mnInnCheckIn numbers the inns.
enum
{
    INN_ID_ALHAFRA = 2
};

// Felix talks to the item merchant: across his counter, the shop opens; from
// anywhere else he asks Felix not to mention the tidal wave.
static void scAlhafraRoomsTalkToItemMerchant(Sint32 actor)
{
    Uint16 facing = fdActorGetById(MainRoutineStateWork.leaderActorId)->facing;

    if (FACING_NEAREST_CARDINAL(facing) == FACING_NORTH)
    {
        mnShopRun(SHOP_ALHAFRA_ITEMS, actor);
    }
    else
    {
        fdScriptSetMessageId((Sint32)MsgAlhafraRoomsDontMentionTheTidalWave);
        // "Don't mention the tidal wave to the other merchants... It did a
        // lot..."
        fdScriptShowMessageAndWait(actor, 0);
    }
}

// Felix talks to the innkeeper: across his counter, the inn; from anywhere else
// he tells of the townsfolk who lost their homes.
static void scAlhafraRoomsTalkToInnkeeper(Sint32 actor)
{
    Uint16 facing = fdActorGetById(MainRoutineStateWork.leaderActorId)->facing;

    if (FACING_NEAREST_CARDINAL(facing) == FACING_NORTH)
    {
        mnInnCheckIn(INN_ID_ALHAFRA, actor);
    }
    else
    {
        fdScriptSetMessageId((Sint32)MsgAlhafraRoomsMaybeYouveNoticedButA);
        // "Maybe you've noticed, but a lot of folk here lost their homes in
        // the..."
        fdScriptShowMessageAndWait(actor, 0);
    }
}

// Felix talks to the priest: across his counter, the Sanctum; from anywhere
// else he tells of a terrible village in the middle of Osenia.
static void scAlhafraRoomsTalkToPriest(Sint32 actor)
{
    Uint16 facing = fdActorGetById(MainRoutineStateWork.leaderActorId)->facing;

    if (FACING_NEAREST_CARDINAL(facing) == FACING_NORTH)
    {
        mnSanctumRun(actor);
    }
    else
    {
        fdScriptSetMessageId((Sint32)MsgAlhafraRoomsInTheMiddleOfOsenia);
        // "In the middle of Osenia, there's a terrible village where they..."
        fdScriptShowMessageAndWait(actor, 0);
    }
}

// Felix talks to the lady of the house, who scowls, worn out by her
// houseguests.
static void scAlhafraRoomsTalkToHostess(Sint32 actor)
{
    fdActorShowEmote(actor, EMOTE_IN_FRONT | EMOTE_SCOWL, 30);
    scFieldScriptSetMessageId((Sint32)MsgAlhafraRoomsAughWithAllTheseDemanding);
    // "Augh! With all these demanding houseguests, I feel like I've lost..."
    fdScriptShowMessage(actor, 0);
}

// The first time Felix talks to the old houseguest, or reads his mind, he steps
// up to the old couple, who ask the lady of the house for tea; she tells them
// to fix it themselves.
static void scAlhafraRoomsGuestsAskForTea(void)
{
    fdScriptSetFlag(FLAG_GUESTS_ASKED_FOR_TEA);
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    fdActorWalkToAndWait(MainRoutineStateWork.leaderActorId, 152, 328);
    fdActorFaceDirection(MainRoutineStateWork.leaderActorId, FACING_NORTH, 0);
    scFieldScriptSetMessageId((Sint32)MsgAlhafraRoomsArentYouThirstyMyDear);
    fdActorFaceDirection(ACTOR_DEMANDING_GUEST, FACING_EAST, 0);
    scFieldScriptWait(20);
    // "Aren't you thirsty, my dear?"
    scFieldScriptShowMessageThenWait(ACTOR_DEMANDING_GUEST, 0, 10);
    fdActorFaceDirection(ACTOR_DEMANDING_GUESTS_WIFE, FACING_WEST, 0);
    scFieldScriptWait(20);
    fdActorSetAnimationAndWait(ACTOR_DEMANDING_GUESTS_WIFE, ANIM_NOD);
    scFieldScriptWait(10);
    // "Oh, you're right, dear. I am!"
    scFieldScriptShowMessageThenWait(ACTOR_DEMANDING_GUESTS_WIFE, 0, 10);
    fdActorSetSpeed(ACTOR_DEMANDING_GUEST, 0.5);
    fdActorWalkByAndWait(ACTOR_DEMANDING_GUEST, -32, 0);
    scFieldScriptWait(10);
    // "Sorry to bother you, but we'd like some tea."
    scFieldScriptShowMessageThenWait(ACTOR_DEMANDING_GUEST, 0, 10);
    fdActorRunRepeatedMotion(ACTOR_HOSTESS, 2);
    scFieldScriptWait(10);
    fdActorFaceDirection(ACTOR_HOSTESS, FACING_EAST, 0);
    scFieldScriptWait(20);
    fdActorShowEmote(ACTOR_HOSTESS, EMOTE_IN_FRONT | EMOTE_SCOWL, 30);
    // "Are you talking to me?!"
    scFieldScriptShowMessageThenWait(ACTOR_HOSTESS, 0, 10);
    scFieldActorStartRepeatedMotion(ACTOR_DEMANDING_GUEST, 3);
    fdActorSetAttachedEffect(ACTOR_DEMANDING_GUEST,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    scFieldActorStartRepeatedMotion(ACTOR_DEMANDING_GUESTS_WIFE, 3);
    fdActorSetAttachedEffect(ACTOR_DEMANDING_GUESTS_WIFE,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    scFieldScriptWait(50);
    fdActorRunRepeatedMotion(ACTOR_HOSTESS, 2);
    scFieldScriptWait(20);
    fdActorFaceDirection(ACTOR_HOSTESS, FACING_NORTH_NORTHWEST, 0);
    scFieldScriptWait(10);
    // "If you want tea, you can go right ahead and fix it yourself!"
    scFieldScriptShowMessageThenWait(ACTOR_HOSTESS, 0, 10);
    scFieldScriptWait(10);
    fdActorWalkToAndWait(ACTOR_DEMANDING_GUEST, 152, 312);
    scFieldScriptWait(10);
    fdActorSetAnimation(ACTOR_DEMANDING_GUESTS_WIFE, ANIM_SHAKE_HEAD);
    fdActorSetAnimationAndWait(ACTOR_DEMANDING_GUEST, ANIM_SHAKE_HEAD);
    scFieldScriptWait(10);
    fdActorFaceDirection(ACTOR_DEMANDING_GUEST, FACING_SOUTH_SOUTHEAST, 0);
    fdActorFaceDirection(ACTOR_DEMANDING_GUESTS_WIFE, FACING_SOUTH, 0);
    fdScriptEnd();
}

// Felix talks to the old houseguest, who grumbles that the lady of the house is
// no lady at all.
static void scAlhafraRoomsTalkToDemandingGuest(Sint32 actor)
{
    fdActorFaceEachOther(actor, MainRoutineStateWork.leaderActorId, 0);
    scFieldScriptSetMessageId((Sint32)MsgAlhafraRoomsWellISayItSeems);
    // "Well! I say! It seems the lady of the house is no lady at all!"
    fdScriptShowMessage(actor, 0);
    fdActorFaceDirection(ACTOR_DEMANDING_GUEST, FACING_SOUTH_SOUTHEAST, 0);
}

// Felix casts Mind Read on Alex, who turns to him and asks him to stop.
static void scAlhafraRoomsReadAlexsMind(Sint32 unused, Sint32 actor)
{
    fdActorFaceEachOther(actor, MainRoutineStateWork.leaderActorId, 0);
    scFieldScriptSetMessageId((Sint32)MsgAlhafraRoomsReallyIDoWishYou);
    // "Really, I do wish you would quit using your Mind Read on me... Trust..."
    fdScriptShowMessage(actor, 0);
    fdActorFaceDirection(actor, FACING_NORTHEAST, 0);
}

// The first time Felix talks to the master of the house, he tells that the town
// has started repairing the houses, and smiles that his guests will soon be
// gone.
static void scAlhafraRoomsHostTellsOfRepairs(Sint32 actor)
{
    fdScriptSetFlag(FLAG_HOST_TOLD_OF_REPAIRS);
    scFieldScriptSetMessageId(
        (Sint32)MsgAlhafraRoomsWeveAllStartedWorkingTogether);
    // "We've all started working together to repair the houses!"
    fdScriptShowMessage(actor, 0);
    scFieldScriptWait(10);
    fdActorShowEmote(actor, EMOTE_IN_FRONT | EMOTE_SMILE, 30);
    // "Oooh... Not much longer, and then I can kick these folks out of my..."
    fdScriptShowMessage(actor, 0);
}

// Felix talks to Alex after Briggs is caught, and Alex asks whether it was he
// who caught him.
static void scAlhafraRoomsAlexHearsOfBriggs(Sint32 actor)
{
    Sint32 msg = (Sint32)MsgAlhafraRoomsSoIHearYouCaught;

    scFieldScriptSetMessageId(msg);
    // "So, I hear you caught Briggs..." Yes: "Mia, a young girl from my clan,
    // was very kind, much like you are..." No: "You have no need to hide such
    // fine exploits from me. Working hard..."
    fdScriptOpenMessage(actor, 0);
    if (scFieldScriptAskYesNoWithActorAnimation(scFieldPartyGetLeaderActor(), 0)
        == 0)
    {
        scFieldScriptWait(10);
        scFieldScriptSetMessageId(msg + 1);
    }
    else
    {
        scFieldScriptWait(20);
        scFieldScriptSetMessageId(msg + 2);
    }
    fdScriptShowMessage(actor, 0);
}

// The houses' cues.
const CUE *scGetCues(void)
{
    if (fdScriptGetFlag(FLAG_ALHAFRA_MAST_CLEARED))
        return AlhafraRoomsCuesOnceTheMastIsCleared;
    if (fdScriptGetFlag(FLAG_BRIGGS_CAUGHT))
        return AlhafraRoomsCuesOnceBriggsIsCaught;
    return AlhafraRoomsCues;
}

// The old houseguest's update: draws his head and upper body again, 12 pixels
// above him, over the stack of crates he stands in front of; without it the
// crates cover him from the waist up and only his legs show.
static Sint32 scAlhafraRoomsDrawFirstGuestSprite(ACTOR *guest)
{
    fdEffectSpriteDrawAtWorldXYZ(&AlhafraRoomsFirstGuestSprite,
                                 guest->x.fixed,
                                 guest->y.fixed + toFIXED(12),
                                 guest->z.fixed);
    return 0;
}

// His wife's: the same, 8 pixels above her, so she too shows whole in front of
// the crates.
static Sint32 scAlhafraRoomsDrawSecondGuestSprite(ACTOR *guest)
{
    fdEffectSpriteDrawAtWorldXYZ(&AlhafraRoomsSecondGuestSprite,
                                 guest->x.fixed,
                                 guest->y.fixed + toFIXED(8),
                                 guest->z.fixed);
    return 0;
}

// Sets up the houses: the old couple's second sprites, and once the mast is
// cleared the two sailors in Alex's room.
Sint32 scInit(void)
{
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_LEADER);
    fdActorGet(ACTOR_INNKEEPER)->collisionFlags |= ACTOR_NEAR_TALK;
    fdActorGet(ACTOR_INNKEEPER)->collisionFlags |= ACTOR_NEAR_PSYNERGY;
    scFieldActorSetSpritePriority(ACTOR_PRIEST, 3);
    scFieldActorSetSpritePriority(ACTOR_ALEX, 3);
    scFieldActorSetSpritePriority(ACTOR_DEMANDING_GUEST, 3);
    scFieldActorSetSpritePriority(ACTOR_DEMANDING_GUESTS_WIFE, 3);
    fdFadeOverlayFillTiles(0);
    Call4((void (*)())fdEffectSpriteInitWithFadeOverlay,
          (Sint32)&AlhafraRoomsFirstGuestSprite,
          8,
          15,
          OBJ_SIZE_16X16);
    Call4((void (*)())fdEffectSpriteInitWithFadeOverlay,
          (Sint32)&AlhafraRoomsSecondGuestSprite,
          8,
          15,
          OBJ_SIZE_16X16);
    AlhafraRoomsSecondGuestSprite.scaleY = toFIXED(3) / 2;
    fdActorGet(ACTOR_DEMANDING_GUEST)->update =
        scAlhafraRoomsDrawFirstGuestSprite;
    fdActorGet(ACTOR_DEMANDING_GUESTS_WIFE)->update =
        scAlhafraRoomsDrawSecondGuestSprite;
    if (fdScriptGetFlag(FLAG_ALHAFRA_MAST_CLEARED))
    {
// The Japanese edition leaves the sailors where their rows place them whichever
// way Felix came in.
#if CROSSBONE_TALE_NEEDS_EAST_ENTRY
        if (fdActorGet(MainRoutineStateWork.leaderActorId)->x.fixed
            >= toFIXED(512))
            fdScriptSetFlag(FLAG_ENTERED_IN_THE_EAST);
        else
            fdScriptClearFlag(FLAG_ENTERED_IN_THE_EAST);
        if (fdScriptGetFlag(FLAG_ENTERED_IN_THE_EAST)
            && fdScriptGetFlag(FLAG_ISAAC_CLEARED_CROSSBONE_ISLE)
            && !fdScriptGetFlag(FLAG_ALHAFRA_HEARD_OF_CROSSBONE_ISLE))
        {
            fdActorSetPos(ACTOR_SAILOR_TELLING_OF_CROSSBONE_ISLE, 376, 316);
            fdActorSetPos(ACTOR_SAILOR_EAGER_TO_JOIN, 392, 344);
        }
        else
        {
            fdActorSetPos(ACTOR_ALEX, 0, 0);
            fdActorSetPos(ACTOR_SAILOR_EAGER_TO_JOIN, 0, 0);
        }
#else
        if (!fdScriptGetFlag(FLAG_ISAAC_CLEARED_CROSSBONE_ISLE)
            || fdScriptGetFlag(FLAG_ALHAFRA_HEARD_OF_CROSSBONE_ISLE))
        {
            fdActorSetPos(ACTOR_ALEX, 0, 0);
            fdActorSetPos(ACTOR_SAILOR_EAGER_TO_JOIN, 0, 0);
        }
#endif
    }
    else if (fdScriptGetFlag(FLAG_BRIGGS_CAUGHT))
    {
        if (fdScriptGetFlag(FLAG_CHAMPA_MET_ALEX))
            fdActorSetPos(ACTOR_ALEX, 0, 0);
    }
    else
    {
        scFieldActorSetSpritePriority(ACTOR_CHILD_MISSING_MEAT, 2);
        scFieldActorSetSpritePriority(ACTOR_WOMAN_ON_THE_CRAMMED_ROOMS, 3);
        scFieldActorSetSpritePriority(ACTOR_CHILD_COOPED_UP, 2);
        scFieldActorSetSpritePriority(ACTOR_MAN_ANGRY_AT_THE_MAYOR, 3);
    }
    return 0;
}

Sint32 scPrepareMap(void)
{
    return 0;
}

// In a game carried over from Golden Sun in which Isaac beat Deadbeard, Felix
// walks into Alex's old room upstairs in the inn after the mast is cleared
// (metatiles (31, 19) to (31, 22)) and overhears two sailors: Isaac picked
// Crossbone Isle clean and beat its ghost pirate, so he is their leader now.
// They walk out past Felix, and it happens once.
//
// It runs while FLAG_ISAAC_CLEARED_CROSSBONE_ISLE is set and sets
// FLAG_ALHAFRA_HEARD_OF_CROSSBONE_ISLE; outside the Japanese edition, only when
// Felix came in from the east of the map (FLAG_ENTERED_IN_THE_EAST).
static void scAlhafraRoomsOverhearCrossboneIsleTale(void)
{
    if (fdScriptGetFlag(FLAG_ALHAFRA_HEARD_OF_CROSSBONE_ISLE))
        return;
// The Japanese edition does not check FLAG_ENTERED_IN_THE_EAST.
#if CROSSBONE_TALE_NEEDS_EAST_ENTRY
    if (!fdScriptGetFlag(FLAG_ENTERED_IN_THE_EAST))
        return;
#endif
    fdScriptSetFlag(FLAG_ALHAFRA_HEARD_OF_CROSSBONE_ISLE);
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    scFieldScriptSetMessageId(
        (Sint32)MsgAlhafraRoomsLegendsSaidThatCrossboneIsle);
    fdActorWalkToAndWait(ACTOR_FELIX, 504, 328);
    fdActorFaceDirectionAndWait(ACTOR_FELIX, FACING_WEST);
    fdCameraMoveTo(408, CAMERA_KEEP, 328, 1);
    fdCameraWaitForArrival();
    scFieldScriptWait(10);
    fdActorRunRepeatedMotion(ACTOR_SAILOR_TELLING_OF_CROSSBONE_ISLE, 2);
    scFieldScriptWait(5);
    // "Legends said that Crossbone Isle could be found in the middle of..."
    scFieldScriptShowMessageThenWait(
        ACTOR_SAILOR_TELLING_OF_CROSSBONE_ISLE, 0, 5);
    fdActorShowEmote(
        ACTOR_SAILOR_EAGER_TO_JOIN, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 30);
    // "Ah... Crossbone Isle... Wait, did you say "could"? Is it not there..."
    scFieldScriptShowMessageThenWait(ACTOR_SAILOR_EAGER_TO_JOIN, 0, 5);
    fdActorShowEmote(ACTOR_SAILOR_TELLING_OF_CROSSBONE_ISLE,
                     EMOTE_IN_FRONT | EMOTE_SWEAT_DROP,
                     30);
    // "Well, it's still there, but there's no point in going. Someone..."
    scFieldScriptShowMessageThenWait(
        ACTOR_SAILOR_TELLING_OF_CROSSBONE_ISLE, 0, 5);
    fdActorShowEmote(
        ACTOR_SAILOR_EAGER_TO_JOIN, EMOTE_IN_FRONT | EMOTE_WINCE, 30);
    // "What, he took all the treasure?"
    scFieldScriptShowMessageThenWait(ACTOR_SAILOR_EAGER_TO_JOIN, 0, 5);
    fdActorSetAnimationAndWait(ACTOR_SAILOR_TELLING_OF_CROSSBONE_ISLE,
                               ANIM_NOD);
    scFieldScriptWait(10);
    // "Yeah. And apparently, he even defeated the ancient ghost pirate..."
    scFieldScriptShowMessageThenWait(
        ACTOR_SAILOR_TELLING_OF_CROSSBONE_ISLE, 0, 5);
    scFieldActorJump(ACTOR_SAILOR_EAGER_TO_JOIN, 6, 15);
    scFieldActorJump(ACTOR_SAILOR_EAGER_TO_JOIN, 6, 23);
    // "What about the stories that if you beat the ghost pirate, you..."
    scFieldScriptShowMessageThenWait(ACTOR_SAILOR_EAGER_TO_JOIN, 0, 5);
    fdActorSetAnimationAndWait(ACTOR_SAILOR_TELLING_OF_CROSSBONE_ISLE,
                               ANIM_NOD);
    scFieldScriptWait(10);
    // "Well, you see, that means that Isaac is our leader now."
    scFieldScriptShowMessageThenWait(
        ACTOR_SAILOR_TELLING_OF_CROSSBONE_ISLE, 0, 5);
    fdActorShowEmote(
        ACTOR_SAILOR_EAGER_TO_JOIN, EMOTE_IN_FRONT | EMOTE_SWEAT_DROP, 30);
    // "Wow... just like that? I'll bet he's pretty tough."
    scFieldScriptShowMessageThenWait(ACTOR_SAILOR_EAGER_TO_JOIN, 0, 5);
    fdActorRunRepeatedMotion(ACTOR_SAILOR_TELLING_OF_CROSSBONE_ISLE, 2);
    scFieldScriptWait(5);
    // "No doubt. But you know, he must be a reliable guy, too..."
    scFieldScriptShowMessageThenWait(
        ACTOR_SAILOR_TELLING_OF_CROSSBONE_ISLE, 0, 5);
    fdActorSetAnimationAndWait(ACTOR_SAILOR_EAGER_TO_JOIN, ANIM_NOD);
    scFieldScriptWait(10);
    // "You think?"
    scFieldScriptShowMessageThenWait(ACTOR_SAILOR_EAGER_TO_JOIN, 0, 5);
    fdActorFaceDirectionAndWait(ACTOR_SAILOR_TELLING_OF_CROSSBONE_ISLE,
                                FACING_NORTH_NORTHEAST);
    scFieldScriptWait(15);
    // "You'd have to be to beat that ghost. That's why we're looking for..."
    scFieldScriptShowMessageThenWait(
        ACTOR_SAILOR_TELLING_OF_CROSSBONE_ISLE, 0, 5);
    fdActorSetAnimationAndWait(ACTOR_SAILOR_EAGER_TO_JOIN, ANIM_NOD);
    scFieldScriptWait(10);
    // "If he's looking for a pirate crew, he can count me in!"
    scFieldScriptShowMessageThenWait(ACTOR_SAILOR_EAGER_TO_JOIN, 0, 5);
    fdActorFaceDirectionAndWait(ACTOR_SAILOR_TELLING_OF_CROSSBONE_ISLE,
                                FACING_SOUTH_SOUTHEAST);
    scFieldScriptWait(15);
    fdActorSetAnimationAndWait(ACTOR_SAILOR_TELLING_OF_CROSSBONE_ISLE,
                               ANIM_NOD);
    scFieldScriptWait(20);
    fdActorSetAnimationAndWait(ACTOR_SAILOR_EAGER_TO_JOIN, ANIM_NOD);
    scFieldScriptWait(20);
    fdActorSetSpeed(ACTOR_SAILOR_TELLING_OF_CROSSBONE_ISLE, 1);
    fdActorSetSpeed(ACTOR_SAILOR_EAGER_TO_JOIN, 1);
    scFieldActorSetSpritePriority(ACTOR_SAILOR_TELLING_OF_CROSSBONE_ISLE, 2);
    scFieldActorSetSpritePriority(ACTOR_SAILOR_EAGER_TO_JOIN, 2);
    scScriptCameraFollowActor(ACTOR_SAILOR_EAGER_TO_JOIN, 1);
    fdActorWalkTo(ACTOR_SAILOR_TELLING_OF_CROSSBONE_ISLE, 394, 342);
    scFieldScriptWait(10);
    fdActorWalkTo(ACTOR_SAILOR_EAGER_TO_JOIN, 450, 346);
    scFieldActorWaitForMoveById(ACTOR_SAILOR_TELLING_OF_CROSSBONE_ISLE);
    fdActorWalkTo(ACTOR_SAILOR_TELLING_OF_CROSSBONE_ISLE, 450, 346);
    scFieldActorWaitForMoveById(ACTOR_SAILOR_EAGER_TO_JOIN);
    fdActorWalkTo(ACTOR_SAILOR_EAGER_TO_JOIN, 470, 328);
    scFieldActorWaitForMoveById(ACTOR_SAILOR_TELLING_OF_CROSSBONE_ISLE);
    fdActorWalkTo(ACTOR_SAILOR_TELLING_OF_CROSSBONE_ISLE, 470, 328);
    scFieldActorWaitForMoveById(ACTOR_SAILOR_EAGER_TO_JOIN);
    fdActorWalkTo(ACTOR_SAILOR_EAGER_TO_JOIN, 486, 328);
    scFieldActorWaitForMoveById(ACTOR_SAILOR_EAGER_TO_JOIN);
    fdActorSetAnimation(ACTOR_SAILOR_EAGER_TO_JOIN, ANIM_STAND);
    fdActorFaceDirectionAndWait(ACTOR_SAILOR_EAGER_TO_JOIN, FACING_EAST);
    scFieldActorWaitForMoveById(ACTOR_SAILOR_TELLING_OF_CROSSBONE_ISLE);
    fdActorSetAnimation(ACTOR_SAILOR_TELLING_OF_CROSSBONE_ISLE, ANIM_STAND);
    fdActorFaceDirectionAndWait(ACTOR_SAILOR_TELLING_OF_CROSSBONE_ISLE,
                                FACING_EAST);
    fdActorWalkByAndWait(ACTOR_FELIX, 0, -16);
    fdActorFaceDirectionAndWait(ACTOR_FELIX, FACING_SOUTH);
    scFieldScriptWait(10);
    fdActorSetScript(ACTOR_SAILOR_EAGER_TO_JOIN,
                     AlhafraRoomsTravelersWalkOffScript);
    scFieldScriptWait(10);
    fdActorSetScript(ACTOR_SAILOR_TELLING_OF_CROSSBONE_ISLE,
                     AlhafraRoomsTravelersWalkOffScript);
    scFieldScriptWait(10);
    scFieldActorWatchAndSetScript(ACTOR_FELIX, ACTOR_SAILOR_EAGER_TO_JOIN);
    scFieldScriptWait(60);
    scFieldActorSetSpritePriority(ACTOR_SAILOR_TELLING_OF_CROSSBONE_ISLE, 3);
    scFieldActorSetSpritePriority(ACTOR_SAILOR_EAGER_TO_JOIN, 3);
    scFieldActorWaitForScriptEndById(ACTOR_SAILOR_EAGER_TO_JOIN);
    scFieldActorStop(ACTOR_FELIX);
    fdCameraMoveTo(CAMERA_KEEP, CAMERA_KEEP, CAMERA_KEEP, 0);
    fdActorSetPos(ACTOR_SAILOR_EAGER_TO_JOIN, 0, 0);
    fdScriptPlaySound(SE_MAP_EXIT);
    scFieldActorWaitForScriptEndById(ACTOR_SAILOR_TELLING_OF_CROSSBONE_ISLE);
    fdActorSetPos(ACTOR_SAILOR_TELLING_OF_CROSSBONE_ISLE, 0, 0);
    fdScriptPlaySound(SE_MAP_EXIT);
    scFieldScriptWait(10);
    fdScriptEnd();
}

// clang-format off
static Uint32 AlhafraRoomsTravelersWalkOffScript[] = {
    SC_ANIMATION(ANIM_WALK),
    SC_MOVE(520, 0, 328),
    SC_SYNC,
    SC_MOVE(520, 0, 312),
    SC_SYNC,
    SC_MOVE(552, 0, 312),
    SC_SYNC,
    SC_END,
};

#include "shared/scene_entrances_default.c"

Uint32 SceneExits[] = {
    SCENE_EXITS(AlhafraRooms),
    SCENE_EXIT_UNLESS(ALHAFRA_ROOMS_ALHAFRA_NORTH,
                      Alhafra,
                      ALHAFRA_ALHAFRA_ROOMS_NORTH,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(ALHAFRA_ROOMS_ALHAFRA_SOUTH,
                      Alhafra,
                      ALHAFRA_ALHAFRA_ROOMS_SOUTH,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(ALHAFRA_ROOMS_ALHAFRA_NORTHWEST,
                      Alhafra,
                      ALHAFRA_ALHAFRA_ROOMS_NORTHWEST,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(ALHAFRA_ROOMS_ALHAFRA_EAST,
                      Alhafra,
                      ALHAFRA_ALHAFRA_ROOMS_EAST,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(ALHAFRA_ROOMS_ALHAFRA_WEST,
                      Alhafra,
                      ALHAFRA_ALHAFRA_ROOMS_WEST,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(WAY_OUT_OF_THE_BACK_ROOM,
                      AlhafraRooms,
                      WAY_OUT_OF_THE_BACK_ROOM,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(WAY_INTO_THE_BACK_ROOM, AlhafraRooms, WAY_INTO_THE_BACK_ROOM, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(WAY_OUT_OF_THE_FAMILYS_ROOM,
                      AlhafraRooms,
                      WAY_OUT_OF_THE_FAMILYS_ROOM,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(WAY_INTO_THE_FAMILYS_ROOM,
                      AlhafraRooms,
                      WAY_INTO_THE_FAMILYS_ROOM,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(WAY_DOWN_THE_STAIRS, AlhafraRooms, WAY_DOWN_THE_STAIRS, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(WAY_UP_THE_STAIRS, AlhafraRooms, WAY_UP_THE_STAIRS, EXIT_FLAG_NONE),
    SCENE_EXITS_END,
};

ACTOR_PLACE ActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_WOMAN_WITH_TEAL_HEADBAND, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        488, 0, 88, FACING_SOUTH, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_BEARDED_MAN_IN_LONG_ROBE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        160, 0, 544, FACING_SOUTH, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_SUNSHINES_CHILD, CONDITION_ALWAYS, MOVEMENT_TYPE_WANDER,
        184, 0, 104, FACING_SOUTH, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_WOMAN_IN_PURPLE_SKIRT, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        72, 0, 104, FACING_WEST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_MAN_WITH_CURLY_HAIR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        72, 0, 344, FACING_NORTHEAST, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_WOMAN_IN_GREEN_SKIRT, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        88, 0, 312, FACING_NORTH_NORTHWEST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_OLD_MAN_IN_GREY_ROBE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        152, 0, 312, FACING_SOUTHEAST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_OLD_WOMAN_WITH_HEADBAND, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        176, 0, 312, FACING_SOUTH, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_MAN_WITH_DARK_HAIR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        664, 0, 84, FACING_SOUTH, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_WOMAN_IN_PINK_APRON, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        648, 0, 152, FACING_EAST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_SUNSHINES_CHILD, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        648, 0, 120, FACING_NORTHWEST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_WOMAN_IN_PURPLE_SKIRT, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        840, 0, 280, FACING_SOUTHWEST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_COOK, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        762, 0, 84, FACING_NORTH, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_SUNSHINES_CHILD, CONDITION_ALWAYS, MOVEMENT_TYPE_WANDER,
        864, 0, 120, FACING_SOUTH, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_WOMAN_IN_PURPLE_SKIRT, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        712, 0, 136, FACING_EAST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_BOY_WITH_FAIR_HAIR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        744, 0, 152, FACING_NORTH, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_GIRL_WITH_PIGTAILS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        728, 0, 112, FACING_SOUTH, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_MAN_WITH_CURLY_HAIR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        568, 0, 520, FACING_SOUTHEAST, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_WOMAN_IN_GREEN_SKIRT, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        584, 0, 536, FACING_NORTHWEST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_BOY_WITH_FAIR_HAIR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        504, 0, 552, FACING_NORTHEAST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_GIRL_WITH_PIGTAILS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        544, 0, 544, FACING_SOUTH, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_OLD_MAN_IN_GREY_ROBE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        568, 0, 344, FACING_SOUTH_SOUTHWEST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_OLD_WOMAN_WITH_HEADBAND, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        552, 0, 360, FACING_WEST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_ALEX, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        376, 0, 312, FACING_NORTHEAST, TALK_FACING_PARTY_AND_BACK, 0),
    {SCENE_TABLE_END},
};

static ACTOR_PLACE AlhafraRoomsActorPlacementsOnceBriggsIsCaught[] = {
    ACTOR_PLACEMENT(SPRITE_WOMAN_WITH_TEAL_HEADBAND, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        488, 0, 88, FACING_SOUTH, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_BEARDED_MAN_IN_LONG_ROBE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        160, 0, 544, FACING_SOUTH, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_SUNSHINES_CHILD, CONDITION_ALWAYS, MOVEMENT_TYPE_WANDER,
        184, 0, 104, FACING_SOUTH, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_WOMAN_IN_PURPLE_SKIRT, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        72, 0, 104, FACING_WEST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_MAN_WITH_CURLY_HAIR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        72, 0, 344, FACING_NORTHEAST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_WOMAN_IN_GREEN_SKIRT, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        88, 0, 312, FACING_NORTH_NORTHWEST, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_OLD_MAN_IN_GREY_ROBE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        152, 0, 312, FACING_SOUTHEAST, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_OLD_WOMAN_WITH_HEADBAND, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        176, 0, 312, FACING_SOUTH, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_MAN_WITH_DARK_HAIR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        664, 0, 84, FACING_SOUTH, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_WOMAN_IN_PINK_APRON, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        648, 0, 152, FACING_EAST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_SUNSHINES_CHILD, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        648, 0, 120, FACING_NORTHWEST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_WOMAN_IN_PURPLE_SKIRT, CONDITION_ALWAYS, MOVEMENT_TYPE_WANDER,
        864, 0, 120, FACING_SOUTH, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_COOK, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        762, 0, 84, FACING_NORTH, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_SUNSHINES_CHILD, CONDITION_ALWAYS, MOVEMENT_TYPE_WANDER,
        -56, 0, -56, FACING_SOUTH, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_WOMAN_IN_PURPLE_SKIRT, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        -56, 0, -56, FACING_EAST, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_BOY_WITH_FAIR_HAIR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        -56, 0, -56, FACING_NORTH, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_GIRL_WITH_PIGTAILS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        712, 0, 136, FACING_EAST, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_MAN_WITH_CURLY_HAIR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        -56, 0, -56, FACING_SOUTHEAST, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_WOMAN_IN_GREEN_SKIRT, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        -56, 0, -56, FACING_NORTHWEST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_BOY_WITH_FAIR_HAIR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        -56, 0, -56, FACING_NORTHEAST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_GIRL_WITH_PIGTAILS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        -56, 0, -56, FACING_SOUTH, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_OLD_MAN_IN_GREY_ROBE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        512, 0, 536, FACING_SOUTH_SOUTHWEST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_OLD_WOMAN_WITH_HEADBAND, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        504, 0, 552, FACING_NORTHWEST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_ALEX, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        376, 0, 312, FACING_NORTHEAST, TALK_FACING_PARTY_AND_BACK, 0),
    {SCENE_TABLE_END},
};

static ACTOR_PLACE AlhafraRoomsActorPlacementsOnceTheMastIsCleared[] = {
    ACTOR_PLACEMENT(SPRITE_WOMAN_WITH_TEAL_HEADBAND, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        488, 0, 88, FACING_SOUTH, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_BEARDED_MAN_IN_LONG_ROBE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        160, 0, 544, FACING_SOUTH, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_SUNSHINES_CHILD, CONDITION_ALWAYS, MOVEMENT_TYPE_WANDER,
        184, 0, 104, FACING_SOUTH, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_WOMAN_IN_PURPLE_SKIRT, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        72, 0, 104, FACING_WEST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_MAN_WITH_CURLY_HAIR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        72, 0, 344, FACING_NORTHEAST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_WOMAN_IN_GREEN_SKIRT, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        88, 0, 312, FACING_NORTH_NORTHWEST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_OLD_MAN_IN_GREY_ROBE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        152, 0, 312, FACING_SOUTHEAST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_OLD_WOMAN_WITH_HEADBAND, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        176, 0, 312, FACING_SOUTH, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_MAN_WITH_DARK_HAIR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        664, 0, 84, FACING_SOUTH, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_WOMAN_IN_PINK_APRON, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        648, 0, 152, FACING_EAST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_SUNSHINES_CHILD, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        648, 0, 120, FACING_NORTHWEST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_WOMAN_IN_PURPLE_SKIRT, CONDITION_ALWAYS, MOVEMENT_TYPE_WANDER,
        864, 0, 120, FACING_SOUTH, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_COOK, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        762, 0, 84, FACING_NORTH, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_SUNSHINES_CHILD, CONDITION_ALWAYS, MOVEMENT_TYPE_WANDER,
        -56, 0, -56, FACING_SOUTH, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_WOMAN_IN_PURPLE_SKIRT, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        -56, 0, -56, FACING_EAST, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_BOY_WITH_FAIR_HAIR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        -56, 0, -56, FACING_NORTH, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_GIRL_WITH_PIGTAILS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        712, 0, 136, FACING_EAST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_MAN_WITH_CURLY_HAIR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        -56, 0, -56, FACING_SOUTHEAST, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_WOMAN_IN_GREEN_SKIRT, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        -56, 0, -56, FACING_NORTHWEST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_BOY_WITH_FAIR_HAIR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        -56, 0, -56, FACING_NORTHEAST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_GIRL_WITH_PIGTAILS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        -56, 0, -56, FACING_SOUTH, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_OLD_MAN_IN_GREY_ROBE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        512, 0, 536, FACING_SOUTH_SOUTHWEST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_OLD_WOMAN_WITH_HEADBAND, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        504, 0, 552, FACING_NORTHWEST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_MAN_IN_RED_BANDANA, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        376, 0, 316, FACING_SOUTH_SOUTHEAST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_MAN_IN_BLUE_BANDANA, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        392, 0, 344, FACING_NORTH_NORTHWEST, TALK_FACING_PARTY, 0),
    {SCENE_TABLE_END},
};
// clang-format on

static CUE AlhafraRoomsCues[] = {
    {CUE_EXIT | CUE_FLAG_FACING | FACING_SOUTH,
     1, CONDITION_ALWAYS,
     ALHAFRA_ROOMS_ALHAFRA_NORTH},
    {CUE_EXIT | CUE_FLAG_FACING | FACING_SOUTH,
     2, CONDITION_ALWAYS,
     ALHAFRA_ROOMS_ALHAFRA_SOUTH},
    {CUE_EXIT | CUE_FLAG_FACING | FACING_SOUTH,
     5, CONDITION_ALWAYS,
     ALHAFRA_ROOMS_ALHAFRA_NORTHWEST},
    {CUE_EXIT | CUE_FLAG_FACING | FACING_SOUTH,
     6, CONDITION_ALWAYS,
     ALHAFRA_ROOMS_ALHAFRA_EAST},
    {CUE_EXIT | CUE_FLAG_FACING | FACING_SOUTH,
     7, CONDITION_ALWAYS,
     ALHAFRA_ROOMS_ALHAFRA_WEST},
    {CUE_EXIT, 20, CONDITION_ALWAYS, WAY_OUT_OF_THE_BACK_ROOM},
    {CUE_EXIT, 21, CONDITION_ALWAYS, WAY_INTO_THE_BACK_ROOM},
    {CUE_EXIT, 22, CONDITION_ALWAYS, WAY_OUT_OF_THE_FAMILYS_ROOM},
    {CUE_EXIT, 23, CONDITION_ALWAYS, WAY_INTO_THE_FAMILYS_ROOM},
    {CUE_EXIT, 24, CONDITION_ALWAYS, WAY_DOWN_THE_STAIRS},
    {CUE_EXIT, 25, CONDITION_ALWAYS, WAY_UP_THE_STAIRS},
    {TALK_CUE_FACING(FACING_NORTH),
     ACTOR_ITEM_SHOPKEEPER, CONDITION_ALWAYS,
     SCRIPT_REF(scAlhafraRoomsTalkToItemMerchant)},
    {TALK_CUE_FACING(FACING_NORTH),
     ACTOR_INNKEEPER, CONDITION_ALWAYS,
     SCRIPT_REF(scAlhafraRoomsTalkToInnkeeper)},
    {TALK_CUE_FACING(FACING_NORTH),
     ACTOR_PRIEST, CONDITION_ALWAYS,
     SCRIPT_REF(scAlhafraRoomsTalkToPriest)},
    {EXAMINE_CUE(EXAMINE_OVEN),
     METATILE_BEHAVIOR_VEGGIES_AND_LAMB, CONDITION_ALWAYS,
     FIND_MESSAGE(MSGNO(MsgAlhafraRoomsSeasonalVeggiesBoilingWithSome))},
    {EXAMINE_CUE(EXAMINE_OVEN),
     METATILE_BEHAVIOR_SEAFOOD_PIE, CONDITION_ALWAYS,
     FIND_MESSAGE(MSGNO(MsgAlhafraRoomsThereIsASeafoodPie))},
    {EXAMINE_CUE(EXAMINE_OVEN),
     METATILE_BEHAVIOR_SEAFOOD_SOUP, CONDITION_ALWAYS,
     FIND_MESSAGE(MSGNO(MsgAlhafraRoomsItLooksLikeSomeKind))},
    {EXAMINE_CUE(EXAMINE_OVEN),
     METATILE_BEHAVIOR_BROILED_LOBSTER, CONDITION_ALWAYS,
     FIND_MESSAGE(MSGNO(MsgAlhafraRoomsItsAlhafrasFamousBroiledLobsterits))},
    {EXAMINE_CUE(EXAMINE_OVEN),
     METATILE_BEHAVIOR_SEAFOOD_STEW, CONDITION_ALWAYS,
     FIND_MESSAGE(MSGNO(MsgAlhafraRoomsThatSeafoodStewHasAn))},
    {CUE_STEP,
     METATILE_BEHAVIOR_MEET_ALEX, FLAG_ALHAFRA_MET_ALEX,
     SCRIPT_REF(scAlhafraRoomsMeetAlex)},
    {CUE_TALK,
     ACTOR_WOMAN_ANGRY_AT_THE_SALE, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsIDontCareIfIt)},
    {CUE_TALK,
     ACTOR_WOMAN_ON_THE_SHABBY_BUYERS, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsThoseGuysWhoBoughtThe)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_WOMAN_ANGRY_AT_THE_SALE, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsIWonderIfTheMayor)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_WOMAN_ON_THE_SHABBY_BUYERS, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsWhyWouldAnyonePaySo)},
    {CUE_TALK,
     ACTOR_DEMANDING_GUEST, FLAG_GUESTS_ASKED_FOR_TEA,
     SCRIPT_REF(scAlhafraRoomsGuestsAskForTea)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_DEMANDING_GUEST | CUE_SUBJECT_OWN_EFFECT,
     FLAG_GUESTS_ASKED_FOR_TEA, SCRIPT_REF(scAlhafraRoomsGuestsAskForTea)},
    {CUE_TALK,
     ACTOR_HOST, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsWereTakingCareOfSome)},
    {CUE_TALK,
     ACTOR_HOSTESS, CONDITION_ALWAYS,
     SCRIPT_REF(scAlhafraRoomsTalkToHostess)},
    {CUE_TALK,
     ACTOR_DEMANDING_GUEST, CONDITION_ALWAYS,
     SCRIPT_REF(scAlhafraRoomsTalkToDemandingGuest)},
    {CUE_TALK,
     ACTOR_DEMANDING_GUESTS_WIFE, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsWhenWeLostOurHouse)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_HOST, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsIJustWishThatOld)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_HOSTESS, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsIDontMindHelpingPeople)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_DEMANDING_GUEST, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsAllIAskIsFor)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_DEMANDING_GUESTS_WIFE, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsIsThisHowAYoung)},
    {CUE_TALK,
     ACTOR_ITEM_SHOPKEEPER, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsDontMentionTheTidalWave)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_ITEM_SHOPKEEPER, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsIfAllMyGoodsWere)},
    {CUE_TALK,
     ACTOR_INNKEEPER, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsMaybeYouveNoticedButA)},
    {CUE_TALK,
     ACTOR_INN_WORKER, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsYouSeeHowFullOur)},
    {CUE_TALK,
     ACTOR_MAN_ASKING_FOR_MONEY, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsTheTownOughtToGive)},
    {CUE_TALK,
     ACTOR_WOMAN_ON_THE_CRAMMED_ROOMS, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsICantBelieveTheInnkeeper)},
    {CUE_TALK,
     ACTOR_INN_COOK, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsTheInnkeeperToldMeTo)},
    {CUE_TALK,
     ACTOR_MAN_ON_THE_MEALS, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsTheInnkeeperServesHisPaying)},
    {CUE_TALK,
     ACTOR_WOMAN_ON_THE_MEALS, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsWereAllGuestsInThe)},
    {CUE_TALK,
     ACTOR_HUNGRY_CHILD, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsOhhhImHungryMyTummy)},
    {CUE_TALK,
     ACTOR_CHILD_MISSING_MEAT, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsIDontThinkIveHad)},
    {CUE_TALK,
     ACTOR_MAN_ANGRY_AT_THE_MAYOR, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsIllNeverForgiveTheMayor)},
    {CUE_TALK,
     ACTOR_WOMAN_WORRIED_ABOUT_HER_GUESTS, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsOurGuestsAreVeryUpset)},
    {CUE_TALK,
     ACTOR_BOY_ON_THE_MAYORS_TREASURE, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsMyPopsBeenLookinAround)},
    {CUE_TALK,
     ACTOR_CHILD_COOPED_UP, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsWhyDoWeAllHave)},
    {CUE_TALK,
     ACTOR_MAN_BEARING_THE_DISCOMFORT, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsWeAllHaveToBear)},
    {CUE_TALK,
     ACTOR_WOMAN_EYEING_THE_WARRIOR, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsIHeardTheresOnlyOne)},
    {CUE_TALK,
     ACTOR_ALEX, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsTheBrokenMastOnThe)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_INNKEEPER, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsINeverImaginedAnyoneFrom)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_INN_WORKER, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsPerhapsTheMayorWillCover)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_MAN_ASKING_FOR_MONEY, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsIBetTheMasterOf)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_WOMAN_ON_THE_CRAMMED_ROOMS, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsICantBelieveTheInnkeeperIs)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_INN_COOK, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsICantBelieveImOnly)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_MAN_ON_THE_MEALS, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsMaybeItsCauseAllWeve)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_WOMAN_ON_THE_MEALS, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsIThinkIveLostWeight)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_HUNGRY_CHILD, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsMaybeImJustHungryBut)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_CHILD_MISSING_MEAT, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsSniffSniffThatSmellThats)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_MAN_ANGRY_AT_THE_MAYOR, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsIHopeTheMayorsTreasure)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_WOMAN_WORRIED_ABOUT_HER_GUESTS, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsIKnowOurMayorsBad)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_BOY_ON_THE_MAYORS_TREASURE, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsEveryoneSaysTheHillBeneath)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_CHILD_COOPED_UP, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsIThinkTheyPutMe)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_MAN_BEARING_THE_DISCOMFORT, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsWhenYoureLivingPackedIn)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_WOMAN_EYEING_THE_WARRIOR, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsThatWarriorNextDoorIs)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_ALEX | CUE_SUBJECT_OWN_EFFECT,
     CONDITION_ALWAYS, SCRIPT_REF(scAlhafraRoomsReadAlexsMind)},
    {CUE_TALK,
     ACTOR_PRIEST, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsInTheMiddleOfOsenia)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_PRIEST, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsThePeopleOfGarohBrought)},
    {CUE_TABLE_END},
};

static CUE AlhafraRoomsCuesOnceBriggsIsCaught[] = {
    {CUE_EXIT | CUE_FLAG_FACING | FACING_SOUTH,
     1, CONDITION_ALWAYS,
     ALHAFRA_ROOMS_ALHAFRA_NORTH},
    {CUE_EXIT | CUE_FLAG_FACING | FACING_SOUTH,
     2, CONDITION_ALWAYS,
     ALHAFRA_ROOMS_ALHAFRA_SOUTH},
    {CUE_EXIT | CUE_FLAG_FACING | FACING_SOUTH,
     5, CONDITION_ALWAYS,
     ALHAFRA_ROOMS_ALHAFRA_NORTHWEST},
    {CUE_EXIT | CUE_FLAG_FACING | FACING_SOUTH,
     6, CONDITION_ALWAYS,
     ALHAFRA_ROOMS_ALHAFRA_EAST},
    {CUE_EXIT | CUE_FLAG_FACING | FACING_SOUTH,
     7, CONDITION_ALWAYS,
     ALHAFRA_ROOMS_ALHAFRA_WEST},
    {CUE_EXIT, 20, CONDITION_ALWAYS, WAY_OUT_OF_THE_BACK_ROOM},
    {CUE_EXIT, 21, CONDITION_ALWAYS, WAY_INTO_THE_BACK_ROOM},
    {CUE_EXIT, 22, CONDITION_ALWAYS, WAY_OUT_OF_THE_FAMILYS_ROOM},
    {CUE_EXIT, 23, CONDITION_ALWAYS, WAY_INTO_THE_FAMILYS_ROOM},
    {CUE_EXIT, 24, CONDITION_ALWAYS, WAY_DOWN_THE_STAIRS},
    {CUE_EXIT, 25, CONDITION_ALWAYS, WAY_UP_THE_STAIRS},
    {TALK_CUE_FACING(FACING_NORTH),
     ACTOR_ITEM_SHOPKEEPER, CONDITION_ALWAYS,
     SCRIPT_REF(scAlhafraRoomsTalkToItemMerchant)},
    {TALK_CUE_FACING(FACING_NORTH),
     ACTOR_INNKEEPER, CONDITION_ALWAYS,
     SCRIPT_REF(scAlhafraRoomsTalkToInnkeeper)},
    {TALK_CUE_FACING(FACING_NORTH),
     ACTOR_PRIEST, CONDITION_ALWAYS,
     SCRIPT_REF(scAlhafraRoomsTalkToPriest)},
    {EXAMINE_CUE(EXAMINE_OVEN),
     METATILE_BEHAVIOR_VEGGIES_AND_LAMB, CONDITION_ALWAYS,
     FIND_MESSAGE(MSGNO(MsgAlhafraRoomsSeasonalVeggiesBoilingWithSome))},
    {EXAMINE_CUE(EXAMINE_OVEN),
     METATILE_BEHAVIOR_SEAFOOD_PIE, CONDITION_ALWAYS,
     FIND_MESSAGE(MSGNO(MsgAlhafraRoomsThereIsASeafoodPie))},
    {EXAMINE_CUE(EXAMINE_OVEN),
     METATILE_BEHAVIOR_SEAFOOD_SOUP, CONDITION_ALWAYS,
     FIND_MESSAGE(MSGNO(MsgAlhafraRoomsItLooksLikeSomeKind))},
    {EXAMINE_CUE(EXAMINE_OVEN),
     METATILE_BEHAVIOR_BROILED_LOBSTER, CONDITION_ALWAYS,
     FIND_MESSAGE(MSGNO(MsgAlhafraRoomsItsAlhafrasFamousBroiledLobsterits))},
    {EXAMINE_CUE(EXAMINE_OVEN),
     METATILE_BEHAVIOR_SEAFOOD_STEW, CONDITION_ALWAYS,
     FIND_MESSAGE(MSGNO(MsgAlhafraRoomsThatSeafoodStewHasAn))},
    {CUE_TALK,
     ACTOR_WOMAN_EYEING_THE_WARRIOR, IF_FLAG_SET(FLAG_CHAMPA_MET_ALEX),
     MSGNO(MsgAlhafraRoomsThatCuteBoyNextDoor)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_WOMAN_EYEING_THE_WARRIOR, IF_FLAG_SET(FLAG_CHAMPA_MET_ALEX),
     MSGNO(MsgAlhafraRoomsTheFellowNextDoorWas)},
    {CUE_TALK,
     ACTOR_WOMAN_ANGRY_AT_THE_SALE, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsImAmazedThoseGuysWho)},
    {CUE_TALK,
     ACTOR_WOMAN_ON_THE_SHABBY_BUYERS, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsIThoughtItWasWeird)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_WOMAN_ANGRY_AT_THE_SALE, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsPiratesHereInAlhafraThats)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_WOMAN_ON_THE_SHABBY_BUYERS, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsThoseGuysWereJustTrying)},
    {CUE_TALK,
     ACTOR_HOST, FLAG_HOST_TOLD_OF_REPAIRS,
     SCRIPT_REF(scAlhafraRoomsHostTellsOfRepairs)},
    {CUE_TALK,
     ACTOR_HOST, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsOoohNotMuchLongerAnd)},
    {CUE_TALK,
     ACTOR_HOSTESS, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsOnceMyOldNeighborsHouse)},
    {CUE_TALK,
     ACTOR_DEMANDING_GUEST, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsOnceEveryoneStartedWorkingTo)},
    {CUE_TALK,
     ACTOR_DEMANDING_GUESTS_WIFE, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsIWonderWhatHappenedThats)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_HOST, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsAhhItsSoRelievingTo)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_HOSTESS, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsItWontBeLongUntil)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_DEMANDING_GUEST, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsTheLadyOfThisHouse)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_DEMANDING_GUESTS_WIFE, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsTheLadyOfTheHouse)},
    {CUE_TALK,
     ACTOR_ITEM_SHOPKEEPER, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsTheMadransDroppedInAnd)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_ITEM_SHOPKEEPER, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsTheMadransMustHaveBeen)},
    {CUE_TALK,
     ACTOR_INNKEEPER, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsAsSoonAsImDone)},
    {CUE_TALK,
     ACTOR_INN_WORKER, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsWereAllTakingTurnsHelping)},
    {CUE_TALK,
     ACTOR_MAN_ASKING_FOR_MONEY, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsEveryonesWorkingSoHardTo)},
    {CUE_TALK,
     ACTOR_WOMAN_ON_THE_CRAMMED_ROOMS, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsTheresStillPlentyOfWork)},
    {CUE_TALK,
     ACTOR_INN_COOK, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsTonightsMealIsChockFull)},
    {CUE_TALK,
     ACTOR_CHILD_MISSING_MEAT, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsMomSaidWereGonnaHave)},
    {CUE_TALK,
     ACTOR_MAN_BEARING_THE_DISCOMFORT, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsMySonHasTerribleLuck)},
    {CUE_TALK,
     ACTOR_WOMAN_EYEING_THE_WARRIOR, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsTheGuyNextToUs)},
    {CUE_TALK,
     ACTOR_ALEX, CONDITION_ALWAYS,
     SCRIPT_REF(scAlhafraRoomsAlexHearsOfBriggs)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_INNKEEPER, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsWhyDoIHaveTo)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_INN_WORKER, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsIMayNotLookVery)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_MAN_ASKING_FOR_MONEY, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsWeHeardALoudPopping)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_WOMAN_ON_THE_CRAMMED_ROOMS, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsIWonderWhatOurNew)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_INN_COOK, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsIWasToldToUse)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_CHILD_MISSING_MEAT, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsOhIfWeGetA)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_MAN_BEARING_THE_DISCOMFORT, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsIGuessIJustDont)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_WOMAN_EYEING_THE_WARRIOR, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsOurNeighborIsSoMellow)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_ALEX, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsFeelFreeToHelpWhomever)},
    {CUE_TALK,
     ACTOR_PRIEST, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsCapturingTheDreadedBriggsWas)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_PRIEST, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsIThinkThisManMight)},
    {CUE_TABLE_END},
};

static CUE AlhafraRoomsCuesOnceTheMastIsCleared[] = {
    {CUE_EXIT | CUE_FLAG_FACING | FACING_SOUTH,
     1, CONDITION_ALWAYS,
     ALHAFRA_ROOMS_ALHAFRA_NORTH},
    {CUE_EXIT | CUE_FLAG_FACING | FACING_SOUTH,
     2, CONDITION_ALWAYS,
     ALHAFRA_ROOMS_ALHAFRA_SOUTH},
    {CUE_EXIT | CUE_FLAG_FACING | FACING_SOUTH,
     5, CONDITION_ALWAYS,
     ALHAFRA_ROOMS_ALHAFRA_NORTHWEST},
    {CUE_EXIT | CUE_FLAG_FACING | FACING_SOUTH,
     6, CONDITION_ALWAYS,
     ALHAFRA_ROOMS_ALHAFRA_EAST},
    {CUE_EXIT | CUE_FLAG_FACING | FACING_SOUTH,
     7, CONDITION_ALWAYS,
     ALHAFRA_ROOMS_ALHAFRA_WEST},
    {CUE_EXIT, 20, CONDITION_ALWAYS, WAY_OUT_OF_THE_BACK_ROOM},
    {CUE_EXIT, 21, CONDITION_ALWAYS, WAY_INTO_THE_BACK_ROOM},
    {CUE_EXIT, 22, CONDITION_ALWAYS, WAY_OUT_OF_THE_FAMILYS_ROOM},
    {CUE_EXIT, 23, CONDITION_ALWAYS, WAY_INTO_THE_FAMILYS_ROOM},
    {CUE_EXIT, 24, CONDITION_ALWAYS, WAY_DOWN_THE_STAIRS},
    {CUE_EXIT, 25, CONDITION_ALWAYS, WAY_UP_THE_STAIRS},
    {TALK_CUE_FACING(FACING_NORTH),
     ACTOR_ITEM_SHOPKEEPER, CONDITION_ALWAYS,
     SCRIPT_REF(scAlhafraRoomsTalkToItemMerchant)},
    {TALK_CUE_FACING(FACING_NORTH),
     ACTOR_INNKEEPER, CONDITION_ALWAYS,
     SCRIPT_REF(scAlhafraRoomsTalkToInnkeeper)},
    {TALK_CUE_FACING(FACING_NORTH),
     ACTOR_PRIEST, CONDITION_ALWAYS,
     SCRIPT_REF(scAlhafraRoomsTalkToPriest)},
    {EXAMINE_CUE(EXAMINE_OVEN),
     METATILE_BEHAVIOR_VEGGIES_AND_LAMB, CONDITION_ALWAYS,
     FIND_MESSAGE(MSGNO(MsgAlhafraRoomsSeasonalVeggiesBoilingWithSome))},
    {EXAMINE_CUE(EXAMINE_OVEN),
     METATILE_BEHAVIOR_SEAFOOD_PIE, CONDITION_ALWAYS,
     FIND_MESSAGE(MSGNO(MsgAlhafraRoomsThereIsASeafoodPie))},
    {EXAMINE_CUE(EXAMINE_OVEN),
     METATILE_BEHAVIOR_SEAFOOD_SOUP, CONDITION_ALWAYS,
     FIND_MESSAGE(MSGNO(MsgAlhafraRoomsItLooksLikeSomeKind))},
    {EXAMINE_CUE(EXAMINE_OVEN),
     METATILE_BEHAVIOR_BROILED_LOBSTER, CONDITION_ALWAYS,
     FIND_MESSAGE(MSGNO(MsgAlhafraRoomsItsAlhafrasFamousBroiledLobsterits))},
    {EXAMINE_CUE(EXAMINE_OVEN),
     METATILE_BEHAVIOR_SEAFOOD_STEW, CONDITION_ALWAYS,
     FIND_MESSAGE(MSGNO(MsgAlhafraRoomsThatSeafoodStewHasAn))},
    {CUE_STEP,
     METATILE_BEHAVIOR_SAILORS_TALE, IF_FLAG_SET(FLAG_ISAAC_CLEARED_CROSSBONE_ISLE),
     SCRIPT_REF(scAlhafraRoomsOverhearCrossboneIsleTale)},
    {CUE_TALK,
     ACTOR_WOMAN_ANGRY_AT_THE_SALE, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsIDontWantToSay)},
    {CUE_TALK,
     ACTOR_WOMAN_ON_THE_SHABBY_BUYERS, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsBriggsDidntCommitAnyCrimes)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_WOMAN_ANGRY_AT_THE_SALE, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsBriggsPaidForTheBoat)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_WOMAN_ON_THE_SHABBY_BUYERS, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsIDontBelieveForOne)},
    {CUE_TALK,
     ACTOR_HOST, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsFixingThatOldGuysHouse)},
    {CUE_TALK,
     ACTOR_HOSTESS, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsTheRepairsOnOurNeighbors)},
    {CUE_TALK,
     ACTOR_DEMANDING_GUEST, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsMyHouseIsDamagedMore)},
    {CUE_TALK,
     ACTOR_DEMANDING_GUESTS_WIFE, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsMyHusbandAndIDont)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_HOST, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsWillTheyEverGetOut)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_HOSTESS, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsIDontHaveAnythingTo)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_DEMANDING_GUEST, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsIDontMindNotBeing)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_DEMANDING_GUESTS_WIFE, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsIHatedThisPlaceAt)},
    {CUE_TALK,
     ACTOR_ITEM_SHOPKEEPER, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsTheBridgeToTheWest)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_ITEM_SHOPKEEPER, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsPeopleWillStartTravelingAgain)},
    {CUE_TALK,
     ACTOR_INNKEEPER, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsWereStillRecoveringFromThe)},
    {CUE_TALK,
     ACTOR_INN_WORKER, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsTheMayorUsedTheMoney)},
    {CUE_TALK,
     ACTOR_MAN_ASKING_FOR_MONEY, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsItSeemsThatBriggsBroke)},
    {CUE_TALK,
     ACTOR_WOMAN_ON_THE_CRAMMED_ROOMS, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsBriggsMightHaveHadA)},
    {CUE_TALK,
     ACTOR_INN_COOK, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsABiggerBoatCouldHaul)},
    {CUE_TALK,
     ACTOR_CHILD_MISSING_MEAT, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsIJustWantAHouse)},
    {CUE_TALK,
     ACTOR_MAN_BEARING_THE_DISCOMFORT, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsSomeoneSaidMySonAnd)},
    {CUE_TALK,
     ACTOR_WOMAN_EYEING_THE_WARRIOR, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsSoThatAlexFellowLeft)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_INNKEEPER, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsAfterTheTidalWaveIt)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_INN_WORKER, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsTheMayorMayHavePulled)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_MAN_ASKING_FOR_MONEY, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsBriggsAndHisWifeWere)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_WOMAN_ON_THE_CRAMMED_ROOMS, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsIfIHadAKey)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_INN_COOK, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsSoWhatIfTradeBrings)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_CHILD_MISSING_MEAT, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsIdReallyLikeToHave)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_MAN_BEARING_THE_DISCOMFORT, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsIsntAnyoneHelpingMyFamily)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_WOMAN_EYEING_THE_WARRIOR, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsHeWasJustMyType)},
    {CUE_TALK,
     ACTOR_PRIEST, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsIHeardYouWereThere)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_PRIEST, CONDITION_ALWAYS,
     MSGNO(MsgAlhafraRoomsTheyWereSoConfidentWhen)},
    {CUE_TABLE_END},
};
