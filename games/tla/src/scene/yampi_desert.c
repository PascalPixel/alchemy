// The Yampi Desert, between southern Osenia and Alhafra: twelve rooms on one
// overlay (SceneIdYampiDesertEntrance to SceneIdYampiDesertCavern). In the
// first room Pound sinks the wooden stake before the Guardian Ring's chest. In
// the second, travelers from Madra chasing Briggs rest by the spring, beside a
// sand puddle that hides a ladder. In Blitz's room the stakes are Pounded into
// the sand or walked across on their tops, to the Antidote's chest and up to
// Blitz. Past the Psynergy Stone the King Scorpion moves under the sand: Pound
// on a stake makes it burst out and flee, east into the next room and there
// north, until the stakes of the trap corner it in the ring of rocks at the
// north of its room. Walking up to it, Felix is dragged down with it by its
// Scoop into its pit and fights it for the Scoop Gem; Scoop between the pit's
// four rocks then opens a geyser out. Back at the spring, Scoop opens the
// ladder, whose cave leads up to a ledge over the travelers, who then find
// their way north; the next room hides 315 coins in a sand puddle, and the cave
// beyond it, all slides of flowing sand, holds the Hard Nut and the Blow Mace.
// In the long room after it Reveal changes two rings of rocks, one to a hint
// and one to the Lucky Medal's chest, and Lash ties the rope to the Trainer's
// Whip's chest; Reveal also brings out a Psynergy Stone in the room that leads
// on from there to the World Map. Sand lets Felix travel under the sand, past
// rocks and standing stakes, in most of the rooms.
#include "field/field.h"
#include "field/field_effect.h"
#include "item_ids.h"
#include "macros.h"
#include "edition.h"
#include "field/actor_script.h"
#include "field/call.h"
#include "field/field_engine.h"
#include "game/game.h"
#include "graphics/glyph.h"
#include "scene/scene_actors.h"
#include "scene/exits/world_map.h"
#include "scene/exits/yampi_desert.h"
#include "field/field_psynergy_state.h"
#include "field/map_grid.h"
#include "scene/scene_effects.h"
#include "game/system_call.h"
#include "text/msg_ids.h"

// A field sprite (FIELD_SPR) read a byte at a time, as Yampi Desert's scorpion
// sets its colour mode and priority and loads its tiles.
typedef struct YAMPI_DESERT_VISUAL
{
    Uint8 link[4];
    Uint8 y;         // Attribute 0's y.
    Uint8 attr0High; // Attribute 0's high byte: bit 5 is full colour.
    Uint8 attr1[2];
    Uint8 tileLow;   // Attribute 2's low byte.
    // Attribute 2's high byte. bits: 7..4 palette | 3..2 priority | 1..0 tile
    // bits 9..8
    Uint8 attr2High;
    Uint8 attr3[2];
    Uint8 scale[4];
    // VRAM cache entry holding its tiles.
    Uint8 vramBlock;
    Uint8 cacheFlags;
    Uint8 rotation[2];
    Uint8 size[4];       // Width, height and the x and y offsets.
    Uint8 lastAnimation; // The animation number last selected.
    Uint8 dirty;         // Nonzero redraws its pixels.
    Uint8 flags;         // The sprite flags (SPR_FLAG).
    Uint8 layerCount;
} YAMPI_DESERT_VISUAL;

// Set as Pound on a stake of the Psynergy Stone's room stirs the King Scorpion
// out of the sand, and it flees into the King Scorpion's room.
#define FLAG_YAMPI_DESERT_SCORPION_STIRRED       0x889
// As FLAG_YAMPI_DESERT_SCORPION_STIRRED, in the King Scorpion's room, from
// whose south part it flees north.
#define FLAG_YAMPI_DESERT_SCORPION_STIRRED_AGAIN 0x88a
// Set once the King Scorpion is cornered at the ring of rocks at the north end
// of its room.
#define FLAG_YAMPI_DESERT_SCORPION_CORNERED      0x88b
// Set once the King Scorpion is beaten; it leaves the Scoop Gem.
#define FLAG_KING_SCORPION_BEATEN                0x88c
// Set once Scoop has opened the sand pit that hides the ladder.
#define FLAG_YAMPI_DESERT_LADDER_DUG_UP          0x88d
// Set once the travelers' elder has said he will not turn back.
#define FLAG_YAMPI_DESERT_ELDER_INSISTED         0x88f
// Set once Scoop has opened the sand pit between the four rocks.
#define FLAG_YAMPI_DESERT_ROCK_PIT_DUG_UP        0x8ed
// Set once the party has seen the travelers from the ledge above them; they
// stand about the spring from then on.
#define FLAG_YAMPI_DESERT_TRAVELERS_MET          0x8f0
// Set while the leader walks on the tops of the stakes Pound has not sunk.
#define FLAG_YAMPI_DESERT_ON_STAKE_TOPS          FLAG_SCENE_TEMP(0x0b)
// Set while the unseen blocks by the sand's flow are drawn.
#define FLAG_YAMPI_DESERT_BLOCKS_SHOWN           FLAG_SCENE_TEMP(0x0d)
// Set once Lash has tied the sand slides' rope.
#define FLAG_YAMPI_DESERT_ROPE_TIED              FLAG_SCENE_TEMP(0x0c)
// Set once Scoop has dug up the 315 coins in the room north of the spring.
#define FLAG_YAMPI_DESERT_COINS_PUDDLE_DUG_UP    FLAG_AREA_TEMP(0x02)

extern Uint16 YampiDesertEntranceStakes[];
extern Uint16 YampiDesertBlitzStakes[];
extern Uint16 YampiDesertPsynergyStoneStakes[];
extern Uint16 YampiDesertKingScorpionStakes[];
extern Uint16 YampiDesertCavernStakes[];
extern Sint32 YampiDesertRaisedCue;

// The cues the scene raises through YampiDesertRaisedCue while the King
// Scorpion is chased through the sand.
typedef enum YAMPI_DESERT_RAISED_CUE
{
    RAISED_STIR_SCORPION       = 200,
    RAISED_STIR_SCORPION_AGAIN = 201,
    RAISED_CORNER_SCORPION     = 202,
    RAISED_WATCH_SCORPION_STOP = 210
} YAMPI_DESERT_RAISED_CUE;

// The metatile behaviors the desert's code reads: sand that flows north, south,
// west or east and carries the leader, the rim round each stream, which carries
// nobody, and a rise to the upper level.
typedef enum YAMPI_DESERT_METATILE_BEHAVIOR
{
    METATILE_BEHAVIOR_YAMPI_DESERT_FLOW_NORTH = 10,
    METATILE_BEHAVIOR_YAMPI_DESERT_FLOW_SOUTH = 11,
    METATILE_BEHAVIOR_YAMPI_DESERT_FLOW_WEST  = 12,
    METATILE_BEHAVIOR_YAMPI_DESERT_FLOW_EAST  = 13,
    METATILE_BEHAVIOR_YAMPI_DESERT_FLOW_RIM   = 14,
    METATILE_BEHAVIOR_YAMPI_DESERT_RISE       = 20
} YAMPI_DESERT_METATILE_BEHAVIOR;

// The ways between the two parts of the Psynergy Stone's room and of the King
// Scorpion's, each part seen through its own camera box: the exit from the
// south part into the north and back, and the entrances they arrive by.
typedef enum YAMPI_DESERT_ROOM_PART
{
    EXIT_TO_NORTH_PART       = 2,
    EXIT_TO_SOUTH_PART       = 3,
    ENTRANCE_FROM_NORTH_PART = 2, // arriving in the south part
    ENTRANCE_FROM_SOUTH_PART = 3  // arriving in the north part
} YAMPI_DESERT_ROOM_PART;

// The ways between the two levels of the cave under the spring: the lower cave,
// which the ladder Scoop opens in the spring's sand puddle comes down into, and
// the small chamber above it, which opens onto the ledge over the travelers.
typedef enum YAMPI_DESERT_SPRING_CAVE_LEVEL
{
    SPRING_CAVE_TO_LOWER_CAVE   = 2, // the chamber's ladder down
    SPRING_CAVE_TO_CHAMBER      = 4,
    SPRING_CAVE_FROM_CHAMBER    = 4,
    SPRING_CAVE_FROM_LOWER_CAVE = 2
} YAMPI_DESERT_SPRING_CAVE_LEVEL;

// The metatiles the rooms' cue tables answer, by the behaviour each room's map
// gives them.
typedef enum YAMPI_DESERT_METATILE
{
    METATILE_ONTO_STAKE_TOPS      = 11, // The rooms with stakes: stepping from
                                        // the high ground beside the stakes,
                                        // and back down off them.
    METATILE_OFF_STAKE_TOPS       = 10,
    // The spring's room: the ring of metatiles round the sand puddle, the
    // puddle that hides the ladder, and the ledge over the spring.
    METATILE_AROUND_LADDER_PUDDLE = 5,
    METATILE_LADDER_PUDDLE        = 10,
    METATILE_LEDGE_OVER_SPRING    = 15,
    METATILE_COINS_PUDDLE         = 12, // The room north of the spring: the
                                        // sand puddle over the 315 coins.
    METATILE_BEFORE_TRAP          = 10, // The King Scorpion's room: before the
                                        // ring of rocks of the trap.
    METATILE_BETWEEN_FOUR_ROCKS   = 10, // The King Scorpion's pit: the sand
                                        // between its four rocks.
    METATILE_SPRING_CAVE_LADDER   = 2,  // The cave under the spring: the ladder
                                        // down in its small chamber.
    METATILE_FLOW_CORNER_INSIDE   = 7,  // The sand slides: the inner and outer
                                        // corner of the flowing sand by the
                                        // unseen blocks.
    METATILE_FLOW_CORNER_OUTSIDE  = 8
} YAMPI_DESERT_METATILE;

void          scYampiDesertStepOntoStakeTops(void);
void          scYampiDesertOpenLadderPit(void);
void          scYampiDesertSetBlocksShown(Sint32 show);
void          scYampiDesertHideBlocks(void);
void          scYampiDesertUpdateSandFlow(void);
void          scYampiDesertCheckUpperLevel(void);
void          scYampiDesertOpenScoopHole(void);
void          scActorHide(Sint32 id);
void          scYampiDesertRestoreBlocks(void);
void          scYampiDesertSetUpCavernBlocks(void);
void          scYampiDesertClimbDownLadder(ACTOR *actor,
                                           Sint32 x,
                                           Sint32 z,
                                           Sint32 exit);
void          scYampiDesertLayerStakesWithLeader(void);
void          scYampiDesertPlaceStakes(const void *script);
void          fdPoundSinkTarget(Uint16 *list, Sint32 mode, Sint32 count);
void          scYampiDesertElderRefusesToQuit(void);
void          scYampiDesertBlockPoundedStakes(Uint16 *list);
void          scYampiDesertOpenStakeMetatiles(Uint16 *list);
void          scFieldScriptWait(Sint32 ticks);
ACTOR        *scYampiDesertCreateScoopGem(void);
extern ACTOR *YampiDesertSandRipple;
void          scYampiDesertClearRaisedCue(void);
void          scYampiDesertPlayScorpionRumble(void);
void          scYampiDesertSetUpPsynergyStoneScorpion(void);
void          scYampiDesertSetStakeSunk(Sint32 id);
void          scYampiDesertCheckUpperLevelFromLower(void);
void fdActorSetMetatileOpen(Sint32 id, Uint32 kind, Sint32 flag, Sint32 layer);

// Places an actor at (x, z) on the ground, facing a direction.
static inline void
scYampiDesertSetPosAndFacing(Sint32 actorId, Sint32 x, Sint32 z, Uint16 facing)
{
    fdActorSetHorizontalPosAndAngleWithTerrain(actorId, x, z, facing);
}

// Places a rope between two posts.
static inline void
scYampiDesertPlaceRope(Sint32 index, Sint32 flag, Sint32 post, Sint32 otherPost)
{
    fdRopePlace(index, flag, post, otherPost);
}

// Scoop digs up a buried treasure: with `mode` RETURN_HOME_DUG_UP, the hidden
// item comes up at its home and its flag is set (fdActorReturnHome).
static inline void
scYampiDesertDigUpTreasure(Sint32 mode, Sint32 actorId, Sint32 flag)
{
    fdActorReturnHome(mode, actorId, flag);
}

// The stakes Pound sinks, the first rows of the rooms that have them (the
// entrance, Blitz's, the Psynergy Stone's, the King Scorpion's and the cavern):
// stake n is the placed actor STAKE(n), and FLAG_YAMPI_DESERT_STAKE_POUNDED(n)
// is set once Pound has sunk it.
#define STAKE(n)                           (ACTOR_FIRST_PLACED + (n))
#define FLAG_YAMPI_DESERT_STAKE_POUNDED(n) (FLAG_SCENE_TEMP(0x00) + (n))
// A row of a room's stake list, as fdPoundSinkTarget and fdActorSetMetatileOpen
// read it: the stake, its look (all the desert's are STAKE_WOOD) and its flag.
// A list ends at ACTOR_LIST_END.
#define STAKE_ROW(n)                       STAKE(n), STAKE_WOOD, FLAG_YAMPI_DESERT_STAKE_POUNDED(n)

// The travelers from Madra resting by the spring (SceneIdYampiDesertSpring), by
// the rows of YampiDesertSpringActorPlacements and
// YampiDesertSpringActorPlacementsAfterMeeting, chasing Briggs to Alhafra.
typedef enum YAMPI_DESERT_TRAVELERS_ACTOR_ID
{
    ACTOR_TRAVELER_FOLLOWING_THE_PIRATES =
        ACTOR_FIRST_PLACED,             // "We followed the pirates here from
                                        // Madra... Are you going to Alhafra?"
    ACTOR_TRAVELER_SEEKING_EVIDENCE,    // Who is to find evidence that Piers is
                                        // a Champa.
    ACTOR_DIZZY_TRAVELER,               // "Ooooh... This desert... It's so hot
                                        // out here! I feel dizzy!"
    ACTOR_PARCHED_TRAVELER,             // "Water... My throat is so parched!"
    ACTOR_TRAVELER_WHO_WOULD_TURN_BACK, // Who would forget about Briggs: "Can't
                                        // we just forget about Briggs?"
    ACTOR_ELDER,                        // Madra's elder, who will not stop
                                        // looking for Briggs.
    ACTOR_MAYOR                         // Madra's mayor, the elder's son, who
                                        // must get them through the desert.
} YAMPI_DESERT_TRAVELERS_ACTOR_ID;

// Blitz's room's last stake, standing at the foot of the cliff before a
// climbable wall, which shows once Pound has sunk it.
#define ACTOR_CLIMBABLE_WALL_STAKE STAKE(10)
// Blitz, the Jupiter Djinni, after Blitz's room's stakes.
#define ACTOR_BLITZ                STAKE(11)

// The King Scorpion and the ripple of sand that follows it while it is buried:
// in the Psynergy Stone's room after its eight stakes, in the King Scorpion's
// after its thirteen.
typedef enum YAMPI_DESERT_SCORPION_ACTOR_ID
{
    ACTOR_PSYNERGY_STONE_ROOM_KING_SCORPION = STAKE(8),
    ACTOR_PSYNERGY_STONE_ROOM_SAND_RIPPLE,
    ACTOR_KING_SCORPION_ROOM_KING_SCORPION = STAKE(13),
    ACTOR_KING_SCORPION_ROOM_SAND_RIPPLE,
    ACTOR_KING_SCORPION_ROOM_BOULDER // Unused: a brown boulder placed at the
                                     // origin, which nothing moves, so it is
                                     // never on stage.
} YAMPI_DESERT_SCORPION_ACTOR_ID;

// The sand slides' actors (SceneIdYampiDesertSandSlides).
typedef enum YAMPI_DESERT_SAND_SLIDES_ACTOR_ID
{
    // The posts of the rope Lash ties.
    ACTOR_ROPE_POST = ACTOR_FIRST_PLACED,
    ACTOR_ROPE_OTHER_POST,
    ACTOR_SIGN,
    ACTOR_SAND_SLIDES_FIRST_BLOCK, // Two unseen blocks by the sand's flow,
                                   // shown and hidden by the step cues beside
                                   // it (scYampiDesertSetBlocksShown).
    ACTOR_SAND_SLIDES_SECOND_BLOCK
} YAMPI_DESERT_SAND_SLIDES_ACTOR_ID;

// The scorpion pit's actors (SceneIdYampiDesertScorpionPit), where the King
// Scorpion is fought.
typedef enum YAMPI_DESERT_SCORPION_PIT_ACTOR_ID
{
    ACTOR_KING_SCORPION = ACTOR_FIRST_PLACED,
    ACTOR_GEYSER // The unseen point the geyser rises from, moved to the middle
                 // of the four rocks once Scoop has dug the pit there;
                 // scGeyserAdd takes its shadow off.
} YAMPI_DESERT_SCORPION_PIT_ACTOR_ID;

// The King Scorpion's sprite facing the party with its claws raised, as it
// cries out before its battle.
#define ANIM_KING_SCORPION_CLAWS_RAISED 3

// The room's hidden item: the Lucky Medal's chest in the sand slides, the
// Psynergy Stone of the south exit, and the 315 coins under the sand puddle
// north of the spring.
enum
{
    ACTOR_HIDDEN_TREASURE = FIELD_TREASURE_ACTOR
};

// The cavern's actors after its stake (SceneIdYampiDesertCavern): seven unseen
// blocks by the sand's flow, hidden as the room is set up.
typedef enum YAMPI_DESERT_CAVERN_ACTOR_ID
{
    ACTOR_CAVERN_FIRST_BLOCK = STAKE(1),
    ACTOR_CAVERN_LAST_BLOCK  = ACTOR_CAVERN_FIRST_BLOCK + 6
} YAMPI_DESERT_CAVERN_ACTOR_ID;

void scYampiDesertRippleFollowsScorpion(void);

// The points of YampiDesertSandCloudPoints.
#define SAND_CLOUD_POINTS 15

extern Uint16 YampiDesertSandCloudPoints[SAND_CLOUD_POINTS * 2];
extern Uint32 YampiDesertSandCloudDrifts[];

void          scYampiDesertScorpionUsesScoop(void);
// The centre of a metatile's column or row, in pixels.
Sint32 scYampiDesertMetatileCenter(Sint32 metatile) __attribute__((const));
extern Uint32         YampiDesertFlowDust[];
void                  scYampiDesertSetUpEntrance(void);
void                  scYampiDesertSetUpSpring(void);
void                  scYampiDesertSetUpBlitz(void);
void                  scYampiDesertSetUpPsynergyStone(void);
void                  scYampiDesertSetUpKingScorpion(void);
void                  scYampiDesertSetUpPuddles(void);
void                  scYampiDesertSetUpSandSlides(void);
void                  scYampiDesertSetUpSouthExit(void);
void                  scYampiDesertSetUpScorpionPit(void);
void                  scYampiDesertSetUpSpringCave(void);
void                  scYampiDesertSetUpCavern(void);
void                  scYampiDesertDropScoopGem(void);
void                  scYampiDesertTalkToElder(void);
void                  scYampiDesertReadSign(void);
void                  scYampiDesertStepOffStakeTops(void);
void                  scYampiDesertCastSand(void);
void                  scYampiDesertEndSand(void);
void                  scYampiDesertWatchScorpionStop(void);
void                  scYampiDesertStirScorpion(void);
void                  scYampiDesertStirScorpionAgain(void);
void                  scYampiDesertCornerScorpion(void);
void                  scYampiDesertTrapKingScorpion(void);
void                  scYampiDesertRevealRockHint(void);
void                  scYampiDesertHideRockHint(void);
void                  scYampiDesertRevealPsynergyStone(void);
void                  scYampiDesertShowBlocks(void);
void                  scYampiDesertClimbRevealedLadder(void);
void                  scYampiDesertClimbDownSpringCaveLadder(void);

extern Uint32         YampiDesertTravelerLooksAround[];
extern Uint32         YampiDesertOtherTravelerLooksAround[];

extern SCENE_ENTRANCE SceneEntrances[];
extern SCENE_ENTRANCE YampiDesertSpringCaveEntrances[];
extern SCENE_REGION   YampiDesertScorpionPitExitRegions[];
extern SCENE_REGION   YampiDesertSpringCaveExitRegions[];

// Talking to Blitz, the Jupiter Djinni at the top of the cliff in its room,
// starts its battle.
void                  scYampiDesertFightBlitz(void)
{
    fdRequestDjinnBattle(ACTOR_BLITZ, DJINNI_BLITZ);
}

// Where the party can enter: the cave under the spring has its own entrances.
const SCENE_ENTRANCE *scGetEntrances(void)
{
    if (MainRoutineStateWork.next == SCENE_YAMPI_DESERT_SPRING_CAVE)
        return YampiDesertSpringCaveEntrances;
    return SceneEntrances;
}

// The regions of the rooms whose exits are boxes: the scorpion pit and the cave
// under the spring.
const SCENE_REGION *scGetExitRegions(void)
{
    Sint16 scene = MainRoutineStateWork.next;

    if (scene == SCENE_YAMPI_DESERT_SCORPION_PIT)
        return YampiDesertScorpionPitExitRegions;
    if (scene == SCENE_YAMPI_DESERT_SPRING_CAVE)
        return YampiDesertSpringCaveExitRegions;
    return 0;
}

const Uint32 *scGetExits(void)
{
    return SceneExits;
}

extern ACTOR_PLACE YampiDesertPlacements[];
extern ACTOR_PLACE YampiDesertEntranceActorPlacements[];
extern ACTOR_PLACE YampiDesertSpringActorPlacements[];
extern ACTOR_PLACE YampiDesertSpringActorPlacementsAfterMeeting[];
extern ACTOR_PLACE YampiDesertBlitzActorPlacements[];
extern ACTOR_PLACE YampiDesertPsynergyStoneActorPlacements[];
extern ACTOR_PLACE YampiDesertKingScorpionActorPlacements[];
extern ACTOR_PLACE YampiDesertSandSlidesActorPlacements[];
extern ACTOR_PLACE YampiDesertScorpionPitActorPlacements[];
extern ACTOR_PLACE YampiDesertCavernActorPlacements[];

// The current room's actors; in the spring's room, the travelers stand about
// the spring once the party has seen them.
const ACTOR_PLACE *scGetActorPlacements(void)
{
    Sint16 scene = MainRoutineStateWork.next;

    if (scene == SCENE_YAMPI_DESERT_ENTRANCE)
        return YampiDesertEntranceActorPlacements;
    if (scene == SCENE_YAMPI_DESERT_SPRING)
    {
        if (slGameFlagGet(FLAG_YAMPI_DESERT_TRAVELERS_MET))
            return YampiDesertSpringActorPlacementsAfterMeeting;
        return YampiDesertSpringActorPlacements;
    }
    if (scene == SCENE_YAMPI_DESERT_BLITZ)
        return YampiDesertBlitzActorPlacements;
    if (scene == SCENE_YAMPI_DESERT_PSYNERGY_STONE)
        return YampiDesertPsynergyStoneActorPlacements;
    if (scene == SCENE_YAMPI_DESERT_KING_SCORPION)
        return YampiDesertKingScorpionActorPlacements;
    if (scene == SCENE_YAMPI_DESERT_SAND_SLIDES)
        return YampiDesertSandSlidesActorPlacements;
    if (scene == SCENE_YAMPI_DESERT_SCORPION_PIT)
        return YampiDesertScorpionPitActorPlacements;
    if (scene == SCENE_YAMPI_DESERT_CAVERN)
        return YampiDesertCavernActorPlacements;
    return YampiDesertPlacements;
}

// Scoop on the sand puddle on the east side of the room north of the spring
// (metatile (24, 23)) digs up 315 coins: "Felix got 315 coins."
void scYampiDesertDigUpCoins(Sint32 mode)
{
    scYampiDesertDigUpTreasure(
        mode, ACTOR_HIDDEN_TREASURE, FLAG_YAMPI_DESERT_COINS_PUDDLE_DUG_UP);
}

extern CUE YampiDesertCues[];
extern CUE YampiDesertEntranceCues[];
extern CUE YampiDesertSpringCues[];
extern CUE YampiDesertBlitzCues[];
extern CUE YampiDesertPsynergyStoneCues[];
extern CUE YampiDesertKingScorpionCues[];
extern CUE YampiDesertPuddlesCues[];
extern CUE YampiDesertSandPassCues[];
extern CUE YampiDesertSandSlidesCues[];
extern CUE YampiDesertSouthExitCues[];
extern CUE YampiDesertScorpionPitCues[];
extern CUE YampiDesertSpringCaveCues[];
extern CUE YampiDesertCavernCues[];

// The current room's cues.
const CUE *scGetCues(void)
{
    Sint16 scene = MainRoutineStateWork.next;

    if (scene == SCENE_YAMPI_DESERT_ENTRANCE)
        return YampiDesertEntranceCues;
    if (scene == SCENE_YAMPI_DESERT_SPRING)
        return YampiDesertSpringCues;
    if (scene == SCENE_YAMPI_DESERT_BLITZ)
        return YampiDesertBlitzCues;
    if (scene == SCENE_YAMPI_DESERT_PSYNERGY_STONE)
        return YampiDesertPsynergyStoneCues;
    if (scene == SCENE_YAMPI_DESERT_KING_SCORPION)
        return YampiDesertKingScorpionCues;
    if (scene == SCENE_YAMPI_DESERT_PUDDLES)
        return YampiDesertPuddlesCues;
    if (scene == SCENE_YAMPI_DESERT_SAND_PASS)
        return YampiDesertSandPassCues;
    if (scene == SCENE_YAMPI_DESERT_SAND_SLIDES)
        return YampiDesertSandSlidesCues;
    if (scene == SCENE_YAMPI_DESERT_SOUTH_EXIT)
        return YampiDesertSouthExitCues;
    if (scene == SCENE_YAMPI_DESERT_SCORPION_PIT)
        return YampiDesertScorpionPitCues;
    if (scene == SCENE_YAMPI_DESERT_SPRING_CAVE)
        return YampiDesertSpringCaveCues;
    if (scene == SCENE_YAMPI_DESERT_CAVERN)
        return YampiDesertCavernCues;
    return YampiDesertCues;
}

// The traveler who followed the pirates from Madra asks whether the party is
// going to Alhafra too.
void scYampiDesertTalkToTraveler(void)
{
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdScriptSetMessageId((Sint32)MsgWeFollowedThe);
    // "We followed the pirates here from Madra... Are you going to Alhafra,
    // too?" Yes: "I don't think you can get there through the desert..." No:
    // "You guys are lucky. We've gotta find some way through this desert."
    fdScriptAskYesNo(ACTOR_TRAVELER_FOLLOWING_THE_PIRATES, 0);
    fdScriptEnd();
}

// One traveler asks to forget about Briggs, and the elder refuses: there must
// be a way through the desert.
void scYampiDesertElderRefusesToQuit(void)
{
    fdScriptSetMessageId((Sint32)MsgCanTWe);
    fdActorSetAnimationById(ACTOR_TRAVELER_WHO_WOULD_TURN_BACK,
                            ANIM_SHAKE_HEAD);
    // "Can't we just forget about Briggs?"
    fdScriptShowMessageAndWait(ACTOR_TRAVELER_WHO_WOULD_TURN_BACK, 0);
    fdActorFaceDirection(ACTOR_ELDER, FACING_WEST, 20);
    fdActorSetAnimationById(ACTOR_ELDER, ANIM_SHAKE_HEAD);
    // "No. I'm not about to quit looking for him."
    fdScriptShowMessageAndWait(ACTOR_ELDER, 0);
    fdActorFaceDirectionById(ACTOR_ELDER, FACING_EAST, 20);
    fdActorFaceDirection(ACTOR_ELDER, FACING_SOUTH_SOUTHEAST, 20);
    fdActorFaceDirectionById(ACTOR_ELDER, FACING_EAST, 20);
    fdActorFaceDirection(ACTOR_ELDER, FACING_SOUTH_SOUTHEAST, 0);
    // "There must be some way through this desert! We must press onward!"
    fdScriptShowMessageAndWait(ACTOR_ELDER, 0);
}

// The traveler who would turn back, before the party is seen from the ledge:
// the first time, the elder refuses to quit (scYampiDesertElderRefusesToQuit);
// then the traveler says how insistent the elder is on finding a way through.
void scYampiDesertTalkToElderAboutWay(void)
{
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    if (!fdScriptGetFlag(FLAG_YAMPI_DESERT_ELDER_INSISTED))
        scYampiDesertElderRefusesToQuit();
    fdActorFaceActorById(ACTOR_TRAVELER_WHO_WOULD_TURN_BACK,
                         MainRoutineStateWork.leaderActorId,
                         0);
    fdScriptSetMessageId((Sint32)MsgAsYouCan);
    // "As you can see, the elder is quite insistent on finding a way..."
    fdScriptShowMessageAndWait(ACTOR_TRAVELER_WHO_WOULD_TURN_BACK, 0);
    slGameFlagSet(FLAG_YAMPI_DESERT_ELDER_INSISTED);
    fdScriptEnd();
}

// The elder, before the party is seen from the ledge: the first time, he
// refuses to quit (scYampiDesertElderRefusesToQuit); then he says this is where
// his son must prove himself as mayor.
void scYampiDesertTalkToElder(void)
{
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    if (!fdScriptGetFlag(FLAG_YAMPI_DESERT_ELDER_INSISTED))
        scYampiDesertElderRefusesToQuit();
    fdActorFaceActorById(ACTOR_ELDER, MainRoutineStateWork.leaderActorId, 0);
    fdScriptSetMessageId((Sint32)MsgThisIsWhere);
    // "This is where my son must prove himself as mayor... So, Son. How are..."
    fdScriptShowMessageAndWait(ACTOR_ELDER, 0);
    slGameFlagSet(FLAG_YAMPI_DESERT_ELDER_INSISTED);
    fdScriptEnd();
}

// The sign in the sand slides reads: north to Alhafra, south to Air's Rock,
// with a warning about what lies beyond.
void scYampiDesertReadSign(void)
{
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    // "North: Alhafra South: Air's Rock Warning: Beyond this point, there..."
    mnFieldMessageShow((Sint32)MsgNorthAlhafraSouth, 1);
    fdScriptEnd();
}

// Pound on one of the wooden stakes of the desert's entrance hammers it down
// into the sand; the one before the Guardian Ring's chest in the south-east
// corner opens the way to it.
void scYampiDesertPoundEntranceStake(Sint32 mode, Sint32 count)
{
    fdPoundSinkTarget(YampiDesertEntranceStakes, mode, count);
}

// Pound on one of the wooden stakes in Blitz's room hammers it down into the
// sand. The last one stands before the climbable wall that leads up to Blitz;
// the one below the Antidote's chest is best left standing, as its top is the
// way across.
void scYampiDesertPoundBlitzStake(Sint32 mode, Sint32 count)
{
    fdPoundSinkTarget(YampiDesertBlitzStakes, mode, count);
}

// Defines what Pound on one of a room's stakes does: it sinks
// (fdPoundSinkTarget), and once down it raises the watch for whether the King
// Scorpion is stopped.
#define DEFINE_POUND_STAKE_STOPPING_SCORPION(name, stakes)                     \
    void name(Sint32 mode, Sint32 count)                                       \
    {                                                                          \
        fdPoundSinkTarget(stakes, mode, count);                                \
        if (mode == POUND_STAGE_LANDED)                                        \
        {                                                                      \
            if (YampiDesertRaisedCue == 0)                                     \
                YampiDesertRaisedCue = RAISED_WATCH_SCORPION_STOP;             \
        }                                                                      \
    }

// Pound on one of the wooden stakes in the Psynergy Stone's room hammers it
// down into the sand. While the King Scorpion still roams under the sand, the
// camera then follows the ripple of sand over it until it stops.
DEFINE_POUND_STAKE_STOPPING_SCORPION(scYampiDesertPoundPsynergyStoneStake,
                                     YampiDesertPsynergyStoneStakes)

// Pound on the cavern's wooden stake, before the Blow Mace's chest, hammers it
// down into the sand.
void scYampiDesertPoundCavernStake(Sint32 mode, Sint32 count)
{
    fdPoundSinkTarget(YampiDesertCavernStakes, mode, count);
}

// Pound on one of the wooden stakes in the King Scorpion's room hammers it down
// into the sand. Until the King Scorpion is cornered, the camera then follows
// the ripple of sand over it until it stops.
DEFINE_POUND_STAKE_STOPPING_SCORPION(scYampiDesertPoundKingScorpionStake,
                                     YampiDesertKingScorpionStakes)

// Nothing visible happens when Felix steps from the high ground onto the
// metatiles beside the stakes in Blitz's room, the Psynergy Stone's or the King
// Scorpion's; the game makes the tops of the stakes still standing into squares
// he hops across at his height, so that a row of standing stakes is a way over
// the sand. Each stake's metatile gives up its wall and takes the hop flag, and
// its height rises by four steps.
void scYampiDesertStepOntoStakeTops(void)
{
    MAP_STATE *map  = RamHeapSlots->mapGrid;
    Uint16    *list = NULL;
    Uint8     *grid = MapShapeGrid;

    if (MainRoutineStateWork.next == SCENE_YAMPI_DESERT_BLITZ)
        list = YampiDesertBlitzStakes;
    else if (MainRoutineStateWork.next == SCENE_YAMPI_DESERT_PSYNERGY_STONE)
        list = YampiDesertPsynergyStoneStakes;
    else if (MainRoutineStateWork.next == SCENE_YAMPI_DESERT_KING_SCORPION)
        list = YampiDesertKingScorpionStakes;
    if (list == NULL)
        return;
    while (*list != ACTOR_LIST_END)
    {
        ACTOR *actor  = fdActorGetById(*list);

        list         += 2;
        if (!slGameFlagGet(*list))
        {
            Sint32        layer     = actor->layer;
            MAP_METATILE *metatiles = map->layers[layer].metatiles;
            Uint8        *shapes =
                (Uint8 *)((((Sint32)metatiles - (Sint32)RamMapMetatileBuffer)
                           >> 2)
                          + (Sint32)grid);
            Sint32 index = fdActorGetMetatileIndex(actor);
            Sint32 shape =
                fdMapGridGetTerrainKind(layer, actor->x.fixed, actor->z.fixed);
            Sint32 height = METATILE_HEIGHT_STEPS(
                fdMapGetTerrainHeight(layer, actor->x.fixed, actor->z.fixed));

            metatiles                += index;
            shapes                   += index;
            actor->motionFlags        = 0;
            metatiles->collisionCode  = METATILE_BEHAVIOR_NORMAL;
            metatiles->attributeB    |= MAP_METATILE_JUMP;
            *shapes = fdMapShapeFindOrAdd(layer, shape, height + 4);
        }
        list++;
    }
    slGameFlagSet(FLAG_YAMPI_DESERT_ON_STAKE_TOPS);
}

// Nothing visible happens when Felix steps back down off the stakes' tops; the
// game makes the standing stakes walls again at ground level.
void scYampiDesertStepOffStakeTops(void)
{
    MAP_STATE *map  = RamHeapSlots->mapGrid;
    Uint16    *list = NULL;
    Uint8     *grid = MapShapeGrid;

    if (MainRoutineStateWork.next == SCENE_YAMPI_DESERT_BLITZ)
        list = YampiDesertBlitzStakes;
    else if (MainRoutineStateWork.next == SCENE_YAMPI_DESERT_PSYNERGY_STONE)
        list = YampiDesertPsynergyStoneStakes;
    else if (MainRoutineStateWork.next == SCENE_YAMPI_DESERT_KING_SCORPION)
        list = YampiDesertKingScorpionStakes;
    if (list == NULL)
        return;
    for (; *list != ACTOR_LIST_END; list++)
    {
        ACTOR *actor  = fdActorGetById(*list);

        list         += 2;
        if (!slGameFlagGet(*list))
        {
            Sint32        layer     = actor->layer;
            MAP_METATILE *metatiles = map->layers[layer].metatiles;
            Uint8        *shapes =
                (Uint8 *)((((Sint32)metatiles - (Sint32)RamMapMetatileBuffer)
                           >> 2)
                          + (Sint32)grid);
            Sint32 index = fdActorGetMetatileIndex(actor);
            Sint32 shape =
                fdMapGridGetTerrainKind(layer, actor->x.fixed, actor->z.fixed);
            Sint32 height = METATILE_HEIGHT_STEPS(
                fdMapGetTerrainHeight(layer, actor->x.fixed, actor->z.fixed));

            metatiles                += index;
            shapes                   += index;
            actor->motionFlags        = 0;
            metatiles->collisionCode  = METATILE_BEHAVIOR_WALL;
            metatiles->attributeB    &= ~MAP_METATILE_JUMP;
            *shapes = fdMapShapeFindOrAdd(layer, shape, height - 4);
        }
    }
    slGameFlagClear(FLAG_YAMPI_DESERT_ON_STAKE_TOPS);
}

// As Sand is cast, walls off the metatile of each stake Pound has sunk, in the
// overhead layer Sand moves on.
void scYampiDesertBlockPoundedStakes(Uint16 *list)
{
    MAP_STATE *map = RamHeapSlots->mapGrid;

    for (; *list != ACTOR_LIST_END; list += 3)
    {
        ACTOR *actor = fdActorGetById(list[0]);

        if (slGameFlagGet(list[2]))
        {
            MAP_METATILE *metatile =
                &map->layers[MAPGRID_LAYER_OVERHEAD]
                     .metatiles[fdActorGetMetatileIndex(actor)];

            metatile->collisionCode = METATILE_BEHAVIOR_WALL;
        }
    }
}

// As Sand ends, makes each stake's metatile in the overhead layer sand again.
void scYampiDesertOpenStakeMetatiles(Uint16 *list)
{
    MAP_STATE *map = RamHeapSlots->mapGrid;

    for (; *list != ACTOR_LIST_END; list += 3)
    {
        MAP_METATILE *metatile =
            &map->layers[MAPGRID_LAYER_OVERHEAD]
                 .metatiles[fdActorGetMetatileIndex(fdActorGetById(list[0]))];

        metatile->collisionCode = METATILE_BEHAVIOR_SAND;
    }
}

// As Sand melts Felix into the sand, so that he can travel under it past rocks
// and standing stakes, the stakes Pound has hammered down still bar his way
// underground. He moves on the map's top layer while sunk, and each sunk
// stake's metatile there is made a wall.
void scYampiDesertCastSand(void)
{
    Sint16 scene;

    fdActorGetById(MainRoutineStateWork.leaderActorId)->layer =
        MAPGRID_LAYER_OVERHEAD;
    scene = MainRoutineStateWork.next;
    if (scene == SCENE_YAMPI_DESERT_ENTRANCE)
        scYampiDesertBlockPoundedStakes(YampiDesertEntranceStakes);
    else if (scene == SCENE_YAMPI_DESERT_BLITZ)
        scYampiDesertBlockPoundedStakes(YampiDesertBlitzStakes);
    else if (scene == SCENE_YAMPI_DESERT_PSYNERGY_STONE)
        scYampiDesertBlockPoundedStakes(YampiDesertPsynergyStoneStakes);
    else if (scene == SCENE_YAMPI_DESERT_KING_SCORPION)
        scYampiDesertBlockPoundedStakes(YampiDesertKingScorpionStakes);
}

// As Sand ends and Felix rises out of the sand, the sunk stakes' metatiles are
// sand again under him.
void scYampiDesertEndSand(void)
{
    ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    Sint16 scene;

    leader->layer = MAPGRID_LAYER_GROUND;
    scene         = MainRoutineStateWork.next;
    if (scene == SCENE_YAMPI_DESERT_ENTRANCE)
        scYampiDesertOpenStakeMetatiles(YampiDesertEntranceStakes);
    else if (scene == SCENE_YAMPI_DESERT_BLITZ)
        scYampiDesertOpenStakeMetatiles(YampiDesertBlitzStakes);
    else if (scene == SCENE_YAMPI_DESERT_PSYNERGY_STONE)
        scYampiDesertOpenStakeMetatiles(YampiDesertPsynergyStoneStakes);
    else if (scene == SCENE_YAMPI_DESERT_KING_SCORPION)
        scYampiDesertOpenStakeMetatiles(YampiDesertKingScorpionStakes);
}

// After a stake is Pounded while the King Scorpion roams under the sand, the
// camera follows the ripple of sand over it until it stops, then returns to
// Felix.
void scYampiDesertWatchScorpionStop(void)
{
    Sint16 scene;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    scene = MainRoutineStateWork.next;
    if (scene == SCENE_YAMPI_DESERT_PSYNERGY_STONE)
    {
        fdCameraFollowActor(ACTOR_PSYNERGY_STONE_ROOM_KING_SCORPION, 1);
        fdActorWatchAndSetScript(MainRoutineStateWork.leaderActorId,
                                 ACTOR_PSYNERGY_STONE_ROOM_KING_SCORPION);
    }
    else if (scene == SCENE_YAMPI_DESERT_KING_SCORPION)
    {
        fdCameraFollowActor(ACTOR_KING_SCORPION_ROOM_KING_SCORPION, 1);
        fdActorWatchAndSetScript(MainRoutineStateWork.leaderActorId,
                                 ACTOR_KING_SCORPION_ROOM_KING_SCORPION);
    }
    while (YampiDesertRaisedCue == RAISED_WATCH_SCORPION_STOP)
        slSynch(1);
    fdScriptEnd();
}

#include "shared/field_effect_advance_motion_priority.c"

#undef DEFINE_POUND_STAKE_STOPPING_SCORPION

void scFieldEffectSpawn(Sint32                x,
                        Sint32                y,
                        Sint32                z,
                        Sint32                velocityX,
                        Sint32                velocityY,
                        Sint32                velocityZ,
                        Uint32                flags,
                        const EFFECT_OPTIONS *options);

// The grains of sand in a burst.
#define SAND_BURST_GRAINS 17

// A burst of sand at (x, y, z): its grains thrown east, south, west and north
// in turn, each a little off at random.
void scYampiDesertBurstSand(Sint32 x, Sint32 y, Sint32 z)
{
    EFFECT_OPTIONS options;
    Uint32         i;

    options.update      = scEffectAdvanceMotionAtLeaderPriority;
    options.startScaleX = toFIXED(8) / 10;
    options.startScaleY = toFIXED(8) / 10;
    for (i = 0; i < SAND_BURST_GRAINS; i++)
    {
        Sint32 velocity[3];

        velocity[0]  = slCos(i * DEGtoANG(90));
        velocity[1]  = 0;
        velocity[2]  = slSin(i * DEGtoANG(90));
        velocity[0] += velocity[0] >> 1;
        velocity[0] += (Uint16)(slRandom() << 1) - toFIXED(1);
        velocity[2] += (Uint16)slRandom() - toFIXED(1) / 2;
        scFieldEffectSpawn(x,
                           y,
                           z,
                           velocity[0],
                           velocity[1],
                           velocity[2],
                           EFFECT_USE_UPDATE | EFFECT_SCRIPT_MEDIUM,
                           &options);
    }
}

// When the King Scorpion, roaming under the sand of the Psynergy Stone's room,
// stops against the stake Pound has hammered down, it bursts out of the sand
// with a spray, scuttles east and burrows away into the next room.
void scYampiDesertStirScorpion(void)
{
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    scYampiDesertClearRaisedCue();
    fdActorWatchAndSetScript(MainRoutineStateWork.leaderActorId,
                             ACTOR_PSYNERGY_STONE_ROOM_KING_SCORPION);
    fdCameraSetSpeed(2.4);
    fdCameraMoveTo(300, CAMERA_KEEP, 248, 1);
    fdActorMoveToAndWaitById(ACTOR_PSYNERGY_STONE_ROOM_KING_SCORPION, 254, 248);
    fdActorMoveToAndWaitById(ACTOR_PSYNERGY_STONE_ROOM_KING_SCORPION, 352, 240);
    slCloseEvent(scYampiDesertPlayScorpionRumble);
    scFieldScriptWait(10);
    slCloseEvent(scYampiDesertRippleFollowsScorpion);
    slSynch(1);
    fdActorSetPos(ACTOR_PSYNERGY_STONE_ROOM_SAND_RIPPLE, 0, 0);
    scFieldScriptWait(40);
    scYampiDesertBurstSand(toFIXED(352), 0, toFIXED(248));
    // The short hop Kolima's bridge plays in The Broken Seal, as the scorpion
    // leaps out.
    slSoundPlay(SE_KOLIMA_BRIDGE_HOP);
    fdActorGetById(ACTOR_PSYNERGY_STONE_ROOM_KING_SCORPION)->velocityY =
        toFIXED(6);
    fdActorSetSpriteColor(
        fdActorGetById(ACTOR_PSYNERGY_STONE_ROOM_KING_SCORPION),
        SPRITE_COLOR_NORMAL);
    fdActorSetSpriteFlags(
        fdActorGetById(ACTOR_PSYNERGY_STONE_ROOM_KING_SCORPION),
        SPRITE_FLAG_SHADOW);
    fdActorMoveToAndWaitById(ACTOR_PSYNERGY_STONE_ROOM_KING_SCORPION, 380, 248);
    fdActorStop(MainRoutineStateWork.leaderActorId);
    slSoundPlay(SE_WATER_MOVE);
    fdActorSetSpeed(ACTOR_PSYNERGY_STONE_ROOM_KING_SCORPION, 0.8);
    fdActorWalkToAndWaitById(ACTOR_PSYNERGY_STONE_ROOM_KING_SCORPION, 428, 248);
    slSoundPlay(SOUND_FADE_OUT_ACTION_SE);
    fdActorSetPos(ACTOR_PSYNERGY_STONE_ROOM_KING_SCORPION, 0, 0);
    slGameFlagSet(FLAG_YAMPI_DESERT_SCORPION_STIRRED);
    fdScriptEnd();
}

// When the King Scorpion, roaming under the sand of the south part of its own
// room, stops against the stake Pound has hammered down, it bursts out of the
// sand with a spray and scuttles north, burrowing away towards the trap.
void scYampiDesertStirScorpionAgain(void)
{
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    scYampiDesertClearRaisedCue();
    fdActorWatchAndSetScript(MainRoutineStateWork.leaderActorId,
                             ACTOR_KING_SCORPION_ROOM_KING_SCORPION);
    fdCameraSetSpeed(2.4);
    fdCameraMoveTo(246, CAMERA_KEEP, 616, 1);
    fdActorMoveToAndWait(ACTOR_KING_SCORPION_ROOM_KING_SCORPION, 248, 648);
    fdActorMoveToAndWait(ACTOR_KING_SCORPION_ROOM_KING_SCORPION, 248, 576);
    slCloseEvent(scYampiDesertPlayScorpionRumble);
    scFieldScriptWait(10);
    slCloseEvent(scYampiDesertRippleFollowsScorpion);
    slSynch(1);
    fdActorSetPos(ACTOR_KING_SCORPION_ROOM_SAND_RIPPLE, 0, 0);
    scFieldScriptWait(20);
    scYampiDesertBurstSand(toFIXED(248), 0, toFIXED(576));
    slSoundPlay(SE_KOLIMA_BRIDGE_HOP);
    fdActorGetById(ACTOR_KING_SCORPION_ROOM_KING_SCORPION)->velocityY =
        toFIXED(6);
    fdActorSetSpriteColor(
        fdActorGetById(ACTOR_KING_SCORPION_ROOM_KING_SCORPION),
        SPRITE_COLOR_NORMAL);
    fdActorSetSpriteFlags(
        fdActorGetById(ACTOR_KING_SCORPION_ROOM_KING_SCORPION),
        SPRITE_FLAG_SHADOW);
    fdActorMoveToAndWaitById(ACTOR_KING_SCORPION_ROOM_KING_SCORPION, 256, 560);
    scFieldScriptWait(20);
    fdActorStop(MainRoutineStateWork.leaderActorId);
    slSoundPlay(SE_WATER_MOVE);
    fdActorSetSpeed(ACTOR_KING_SCORPION_ROOM_KING_SCORPION, 0.8);
    fdActorWalkToAndWait(ACTOR_KING_SCORPION_ROOM_KING_SCORPION, 248, 496);
    slSoundPlay(SOUND_FADE_OUT_ACTION_SE);
    fdActorSetPos(ACTOR_KING_SCORPION_ROOM_KING_SCORPION, 0, 0);
    slGameFlagSet(FLAG_YAMPI_DESERT_SCORPION_STIRRED_AGAIN);
    fdScriptEnd();
}

// When the stakes of the trap have shut the King Scorpion's way, the camera
// follows its ripple of sand north into the ring of rocks at the north end of
// its room, where it stops, cornered.
void scYampiDesertCornerScorpion(void)
{
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    scYampiDesertClearRaisedCue();
    fdActorWatchAndSetScript(MainRoutineStateWork.leaderActorId,
                             ACTOR_KING_SCORPION_ROOM_KING_SCORPION);
    fdCameraSetSpeed(2.4);
    fdCameraMoveTo(232, CAMERA_KEEP, 328, 1);
    fdActorMoveToAndWait(ACTOR_KING_SCORPION_ROOM_KING_SCORPION, 232, 328);
    fdCameraMoveTo(232, CAMERA_KEEP, 200, 1);
    fdActorMoveToAndWait(ACTOR_KING_SCORPION_ROOM_KING_SCORPION, 232, 280);
    fdActorMoveToAndWaitById(ACTOR_KING_SCORPION_ROOM_KING_SCORPION, 232, 168);
    slCloseEvent(scYampiDesertPlayScorpionRumble);
    fdActorFaceDirectionById(
        ACTOR_KING_SCORPION_ROOM_KING_SCORPION, FACING_SOUTH, 0);
    fdActorStop(MainRoutineStateWork.leaderActorId);
    scFieldScriptWait(20);
    slGameFlagSet(FLAG_YAMPI_DESERT_SCORPION_CORNERED);
    fdScriptEnd();
}

// Raises a cloud of dust twice at each point of YampiDesertSandCloudPoints,
// each moved by -2 to +1 pixels at random, and draws the hole the King
// Scorpion's Scoop leaves in the ring of rocks at metatile (13, 9), on the
// middle layer, whose cells the room's map keeps 64 columns east.
void scYampiDesertRaiseSandCloud(void)
{
    Uint32 pass;
    Uint32 i;

    for (pass = 0; pass <= 1; pass++)
    {
        Uint16 *point;

        point = YampiDesertSandCloudPoints;
        for (i = 0; i < SAND_CLOUD_POINTS; i++)
        {
            Sint32 x     = *point++ + slRandomBelow(4);
            Sint32 z     = *point++ + slRandomBelow(4);
            ACTOR *actor = slImportActorCreate(
                SPRITE_DUST_CLOUD, INTtoFIXED(x - 2), 0, INTtoFIXED(z - 2));

            if (actor != NULL)
            {
                actor->speedLimit   = toFIXED(9) / 8;
                actor->acceleration = toFIXED(1) / 2;
                fdActorSetSpriteFlags((ACTOR *)actor, 0);
                fdActorSelectAnimation((ACTOR *)actor, 1);
                fdActorStartScript(actor, YampiDesertSandCloudDrifts);
            }
        }
    }
    fdMapGridCopyMetatileTilesIndicesRect(74, 71, 77, 9, 3, 3);
}

// Walking up to the cornered King Scorpion in the ring of rocks at the north of
// its room (metatile (14, 13)): its ripple of sand pulses, Felix stops with a
// question mark, and the scorpion bursts out before him and uses Scoop. Felix
// staggers back, raises his arms and sinks into the hole with it, and they drop
// into its pit below, where its battle begins.
void scYampiDesertTrapKingScorpion(void)
{
    ACTOR *leader   = fdActorGetById(MainRoutineStateWork.leaderActorId);
    ACTOR *scorpion = fdActorGetById(ACTOR_KING_SCORPION_ROOM_KING_SCORPION);
    Uint32 i;

    if (!slGameFlagGet(FLAG_YAMPI_DESERT_SCORPION_CORNERED))
        return;
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    do
    {
        YampiDesertSandRipple->scaleX -= toFIXED(8) / 100;
        YampiDesertSandRipple->scaleY -= toFIXED(8) / 100;
        slSynch(1);
    } while (YampiDesertSandRipple->scaleX >= toFIXED(8) / 10);
    do
    {
        YampiDesertSandRipple->scaleX += toFIXED(1) / 10;
        YampiDesertSandRipple->scaleY += toFIXED(1) / 10;
        slSynch(1);
    } while (YampiDesertSandRipple->scaleX <= toFIXED(18) / 10);
    do
    {
        YampiDesertSandRipple->scaleX -= toFIXED(4) / 100;
        YampiDesertSandRipple->scaleY -= toFIXED(4) / 100;
        slSynch(1);
    } while (YampiDesertSandRipple->scaleX >= toFIXED(2) / 10);
    fdActorSetPos(ACTOR_KING_SCORPION_ROOM_SAND_RIPPLE, 0, 0);
    scFieldScriptWait(20);
    fdCameraMoveTo(232, CAMERA_KEEP, 196, 1);
    fdActorShowEmoteById(
        MainRoutineStateWork.leaderActorId, EMOTE_IN_FRONT | EMOTE_QUESTION, 0);
    fdActorSetSpeed(MainRoutineStateWork.leaderActorId, 0.8);
    fdActorWalkToAndWaitById(MainRoutineStateWork.leaderActorId, 232, 164);
    scFieldScriptWait(20);
    scYampiDesertSetPosAndFacing(ACTOR_KING_SCORPION_ROOM_KING_SCORPION,
                                 toFIXED(232),
                                 toFIXED(184),
                                 FACING_SOUTH);
    slSynch(1);
    scYampiDesertBurstSand(toFIXED(232), 0, toFIXED(184));
    slSoundPlay(SE_KOLIMA_BRIDGE_HOP);
    scorpion->velocityY      = toFIXED(6);
    scorpion->priorityFlags &= ~ACTOR_PRIORITY_UNDERFOOT;
    fdActorSetSpritePriority(ACTOR_KING_SCORPION_ROOM_KING_SCORPION, 2);
    fdActorSetSpriteColor(
        fdActorGetById(ACTOR_KING_SCORPION_ROOM_KING_SCORPION),
        SPRITE_COLOR_NORMAL);
    fdActorSetSpriteFlags(
        fdActorGetById(ACTOR_KING_SCORPION_ROOM_KING_SCORPION),
        SPRITE_FLAG_SHADOW);
    fdActorSetSpeed(ACTOR_KING_SCORPION_ROOM_KING_SCORPION, 1.6);
    fdActorMoveToAndWaitById(ACTOR_KING_SCORPION_ROOM_KING_SCORPION, 216, 184);
    fdActorFaceDirectionById(
        MainRoutineStateWork.leaderActorId, FACING_SOUTH, 0);
    fdActorFaceDirectionAndRefreshById(ACTOR_KING_SCORPION_ROOM_KING_SCORPION,
                                       FACING_EAST);
    scFieldScriptWait(20);
    scYampiDesertScorpionUsesScoop();
    slSoundPlay(SE_WHOOSH);
    scYampiDesertRaiseSandCloud();
    fdActorSetSpriteFlags(fdActorGetById(MainRoutineStateWork.leaderActorId),
                          0);
    scFieldScriptWait(20);
    fdEffectSetAttached(MainRoutineStateWork.leaderActorId,
                        ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    fdActorSetAnimationById(MainRoutineStateWork.leaderActorId,
                            ANIM_LEADER_WALK_BACKWARDS);
    scFieldScriptWait(30);
    fdActorSetAnimationById(MainRoutineStateWork.leaderActorId,
                            ANIM_LEADER_ARMS_RAISED);
    scFieldScriptWait(10);
    slSoundPlay(SE_DUST_PUFF);
    for (i = 0; i < 14; i++)
    {
        leader->scaleX  -= toFIXED(1) / 64;
        leader->scaleY  -= toFIXED(1) / 64;
        leader->y.fixed += -toFIXED(2);
        slSynch(1);
    }
    fdActorSetSpriteColor(fdActorGetById(MainRoutineStateWork.leaderActorId),
                          SPRITE_COLOR_HIDDEN);
    slSoundPlay(SE_HIGH_JUMP);
    scorpion->velocityY = toFIXED(8);
    fdActorSetSpriteFlags(
        fdActorGetById(ACTOR_KING_SCORPION_ROOM_KING_SCORPION), 0);
    fdActorMoveToAndWaitById(ACTOR_KING_SCORPION_ROOM_KING_SCORPION, 232, 168);
    scFieldScriptWait(3);
    slSoundPlay(SE_DUST_PUFF);
    for (i = 0; i < 6; i++)
    {
        scorpion->scaleX  -= toFIXED(1) / 32;
        scorpion->scaleY  -= toFIXED(1) / 32;
        scorpion->y.fixed += -toFIXED(7);
        slSynch(1);
    }
    fdActorSetPos(ACTOR_KING_SCORPION_ROOM_KING_SCORPION, 0, 0);
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_LEADER);
    fdScriptFinishScreenTransition();
    fdScriptWaitTransitionTicks();
    slImportScriptSetExitRequest(
        YAMPI_DESERT_KING_SCORPION_YAMPI_DESERT_SCORPION_PIT);
}

// Scoop on the sand between the four rocks in the middle of the King Scorpion's
// pit (metatile (14, 12)) opens a geyser there, a column of water that rises
// and falls and carries the party up and out of the pit.
void scYampiDesertOpenGeyser(Sint32 mode)
{
    ACTOR *actor;
    Sint32 height;

    if (mode == SCOOP_STAGE_DUG)
    {
        actor = fdActorGetById(ACTOR_GEYSER);
        fdMapGridCopyMetatileTilesIndicesRect(35, 39, 13, 11, 3, 3);
        fdActorSetPos(ACTOR_GEYSER, 232, 200);
        height = fdMapGetTerrainHeight(
            MAPGRID_LAYER_GROUND, actor->x.fixed, actor->z.fixed);
        actor->y.fixed      = height;
        actor->groundHeight = height;
        slGameFlagSet(FLAG_YAMPI_DESERT_ROCK_PIT_DUG_UP);
    }
}

Sint32 scYampiDesertMetatileCenter(Sint32 metatile)
{
    return metatile * MAPGRID_METATILE_PIXELS + MAPGRID_METATILE_PIXELS / 2;
}

// Moves the leader to the centre of a metatile, in pixels.
#define MOVE_LEADER_TO(column, row)                                            \
    {                                                                          \
        Sint32 x_ = scYampiDesertMetatileCenter(column);                       \
        Sint32 z_ = scYampiDesertMetatileCenter(row);                          \
        fdActorSetHorizontalPosWithTerrain(                                    \
            MainRoutineStateWork.leaderActorId, toFIXED(x_), toFIXED(z_));     \
    }

// Reveal cast in the sand slides changes two rings of rocks while it lasts: the
// first (metatiles (15, 40) to (19, 45)), three rows of three rocks, shifts
// into an arrow of rocks pointing north-west (a row along the top, a short
// column down its west end and a line running down to the south-east from their
// corner), and the second (metatiles (36, 25) to (40, 29)) shows the Lucky
// Medal's chest in its middle. If Felix stands where a rock now appears, he is
// moved to the nearest open metatile.
void scYampiDesertRevealRockHint(void)
{
    ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    ACTOR *actor  = fdActorGetById(ACTOR_HIDDEN_TREASURE);
    Sint32 column = FIELD_METATILE(leader->x.fixed);
    Sint32 row    = FIELD_METATILE(leader->z.fixed);

    if (actor != NULL)
        fdActorSetPos(ACTOR_HIDDEN_TREASURE, 616, 444);
    fdMapGridCopyMetatileTilesIndicesRect(82, 82, 15, 40, 5, 6);
    fdMapGridCopyMetatileAttributes(82, 82, 5, 6, 15, 40);
    fdMapGridCopyMetatileTilesIndicesRect(88, 82, 36, 25, 5, 5);
    fdMapGridCopyMetatileAttributes(88, 82, 5, 5, 36, 25);
    if (column == 15)
    {
        if (row == 41)
        {
            MOVE_LEADER_TO(14, 41);
        }
        else if (row == 43)
        {
            MOVE_LEADER_TO(16, 43);
        }
    }
    else if (column == 16)
    {
        if (row == 40)
        {
            MOVE_LEADER_TO(16, 39);
        }
        else if (row == 41)
        {
            MOVE_LEADER_TO(16, 42);
        }
    }
    else if (column == 18)
    {
        if (row == 40)
        {
            MOVE_LEADER_TO(18, 41);
        }
        else if (row == 43)
        {
            MOVE_LEADER_TO(17, 43);
        }
    }
}

#undef MOVE_LEADER_TO

// Moves the leader to the centre of a metatile, as above.
#define MOVE_LEADER_TO(column, row)                                            \
    {                                                                          \
        MAIN_ROUTINE_STATE *state = &MainRoutineStateWork;                     \
        Sint32              x     = scYampiDesertMetatileCenter(column);       \
        Sint32              z     = scYampiDesertMetatileCenter(row);          \
        fdActorSetHorizontalPosWithTerrain(                                    \
            state->leaderActorId, toFIXED(x), toFIXED(z));                     \
    }

// As Reveal fades in the sand slides, both rings of rocks go back as they were
// and the Lucky Medal's chest is hidden again; Felix is moved off any metatile
// a rock returns to.
void scYampiDesertHideRockHint(void)
{
    ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    Sint32 column = FIELD_METATILE(leader->x.fixed);
    Sint32 row    = FIELD_METATILE(leader->z.fixed);

    if (fdActorGetById(ACTOR_HIDDEN_TREASURE) != NULL)
        fdActorSetPos(ACTOR_HIDDEN_TREASURE, 0, 0);
    fdMapGridCopyMetatileTilesIndicesRect(82, 89, 15, 40, 5, 6);
    fdMapGridCopyMetatileAttributes(82, 89, 5, 6, 15, 40);
    fdMapGridCopyMetatileTilesIndicesRect(88, 89, 36, 25, 5, 5);
    fdMapGridCopyMetatileAttributes(88, 89, 5, 5, 36, 25);
    if (column == 15 && row == 44)
    {
        MOVE_LEADER_TO(15, 43);
    }
    else if (column == 17 && row == 44)
    {
        MOVE_LEADER_TO(17, 43);
    }
    else if (column == 19)
    {
        if (row == 40)
        {
            MOVE_LEADER_TO(19, 41);
        }
        else if (row == 42)
        {
            MOVE_LEADER_TO(18, 42);
        }
    }
}

#undef MOVE_LEADER_TO

// Reveal cast in the south exit, leading from the sand slides to the World Map,
// brings out a hidden Psynergy Stone at metatile (18, 15), moving Felix a
// metatile south if he stands on its spot. Once Reveal fades the stone is gone
// again (scYampiDesertHidePsynergyStone), so it has to be touched while Reveal
// lasts.
void scYampiDesertRevealPsynergyStone(void)
{
    ACTOR *actor = fdActorGetById(ACTOR_HIDDEN_TREASURE);
    ACTOR *leader;

    if (actor != 0)
    {
        leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
        fdActorSetPos(ACTOR_HIDDEN_TREASURE, 288, 240);
        if (FIELD_METATILE(leader->x.fixed + toFIXED(8))
                == FIELD_METATILE(actor->x.fixed + toFIXED(8))
            && FIELD_METATILE(leader->z.fixed + toFIXED(8))
                   == FIELD_METATILE(actor->z.fixed + toFIXED(8)))
            fdActorSetPos(MainRoutineStateWork.leaderActorId, 288, 256);
    }
}

// As Reveal fades, the south exit's hidden Psynergy Stone is put away again.
void scYampiDesertHidePsynergyStone(void)
{
    if (fdActorGetById(ACTOR_HIDDEN_TREASURE))
        fdActorSetPos(ACTOR_HIDDEN_TREASURE, 0, 0);
}

// Opens the hole over the ladder in the spring's sand puddle.
void scYampiDesertOpenLadderPit(void)
{
    fdMapGridCopyMetatileTilesIndicesRect(64, 64, 72, 32, 1, 1);
    fdMapCopyMetatileAttributeRect(64, 64, 1, 1, 8, 32);
    fdMapCopyMetatileAttributeRect(64, 64, 1, 1, 8, 96);
}

// Scoop on the oddly shaped sand puddle at the south of the travelers' spring's
// room (metatile (8, 32)) digs it out to show a ladder going down.
void scYampiDesertScoopLadderPit(Sint32 mode)
{
    if (mode == SCOOP_STAGE_DUG)
    {
        scYampiDesertOpenLadderPit();
        slGameFlagSet(FLAG_YAMPI_DESERT_LADDER_DUG_UP);
    }
}

// Draws (`show` 1) or stops drawing the unseen blocks of the sand slides or the
// cavern.
void scYampiDesertSetBlocksShown(Sint32 show)
{
    Sint16 scene = MainRoutineStateWork.next;

    if (scene == SCENE_YAMPI_DESERT_SAND_SLIDES)
        scActorsSetDrawn(show, ACTOR_SAND_SLIDES_FIRST_BLOCK, 2);
    else if (scene == SCENE_YAMPI_DESERT_CAVERN)
        scActorsSetDrawn(show,
                         ACTOR_CAVERN_FIRST_BLOCK,
                         ACTOR_CAVERN_LAST_BLOCK - ACTOR_CAVERN_FIRST_BLOCK
                             + 1);
}

// Nothing visible happens when Felix steps onto the sand round the corner of
// the flowing sand in the sand slides (metatiles (48, 23) to (51, 23) and (48,
// 24) to (48, 26)) after the inner corner has stopped drawing the two blocks at
// metatiles (51, 26) and (51, 27): the game draws them again. The room's set-up
// hid both with scActorHide, see-through and out of play, so drawn or not they
// stop nothing and show nothing.
void scYampiDesertShowBlocks(void)
{
    scYampiDesertSetBlocksShown(1);
    slGameFlagSet(FLAG_YAMPI_DESERT_BLOCKS_SHOWN);
}

// Nothing visible happens when Felix steps onto the inner corner of the flowing
// sand in the sand slides (metatiles (49, 24) to (51, 24) and (49, 25)); the
// game stops drawing the two unseen blocks at metatiles (51, 26) and (51, 27).
void scYampiDesertHideBlocks(void)
{
    scYampiDesertSetBlocksShown(0);
    slGameFlagClear(FLAG_YAMPI_DESERT_BLOCKS_SHOWN);
}

#include "shared/actors_set_hidden.c"

extern Uint32 YampiDesertMayorRunsAhead[];
extern Uint32 YampiDesertTravelersFollow[];
extern Uint32 YampiDesertLastTravelersFollow[];

// Stepping out onto the ledge above the travelers' spring (metatiles (15, 12)
// and (16, 12)), the party is seen from below: "Hey! Look! Up there!" The
// travelers wonder how they got up there, the mayor finds the way, and they all
// run off along it.
void          scYampiDesertTravelersLookUp(Sint32 metatile)
{
    MAIN_ROUTINE_STATE *state;

    // The step cue's metatile is passed on to fdScriptStart, which takes
    // nothing.
    Call1((void (*)())fdScriptStart, metatile);
    fdScriptEndLastingPsynergy(0);
    fdScriptSetMessageId((Sint32)MsgHeyLookUp);
    fdActorStop(ACTOR_TRAVELER_SEEKING_EVIDENCE);
    slSynch(1);
    fdActorShowEmote(
        ACTOR_TRAVELER_SEEKING_EVIDENCE, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 0);
    fdActorFaceDirection(ACTOR_TRAVELER_SEEKING_EVIDENCE, FACING_EAST, 20);
    // "Hey! Look! Up there!"
    fdScriptShowMessageAndWait(ACTOR_TRAVELER_SEEKING_EVIDENCE, 0);
    fdActorStop(ACTOR_TRAVELER_FOLLOWING_THE_PIRATES);
    slSynch(1);
    fdActorFaceDirection(ACTOR_TRAVELER_FOLLOWING_THE_PIRATES, FACING_EAST, 0);
    fdActorFaceDirection(ACTOR_DIZZY_TRAVELER, FACING_EAST, 0);
    fdActorFaceDirection(ACTOR_PARCHED_TRAVELER, FACING_NORTH_NORTHEAST, 0);
    fdActorFaceDirection(
        ACTOR_TRAVELER_WHO_WOULD_TURN_BACK, FACING_NORTH_NORTHEAST, 0);
    fdActorFaceDirection(ACTOR_ELDER, FACING_NORTH_NORTHEAST, 0);
    fdActorFaceDirection(ACTOR_MAYOR, FACING_NORTH_NORTHEAST, 0);
    state = &MainRoutineStateWork;
    scFieldActorShowEmote(
        state->leaderActorId, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 0);
    fdActorFaceDirection(state->leaderActorId, FACING_WEST, 0);
    ((ACTOR *)fdCameraGetActor())->motionFlags = 0;
    fdCameraSetSpeed(1.6);
    fdCameraMoveTo(212, 0, 212, 1);
    fdCameraWaitForArrival();
    // "How did those guys get up there?"
    fdScriptShowMessageAndWait(ACTOR_TRAVELER_WHO_WOULD_TURN_BACK, 0);
    fdActorFaceDirection(ACTOR_PARCHED_TRAVELER, FACING_EAST, 10);
    // "Maybe there's a path up ahead that we missed..."
    fdScriptShowMessageAndWait(ACTOR_PARCHED_TRAVELER, 0);
    fdActorFaceDirection(ACTOR_ELDER, FACING_NORTH_NORTHWEST, 0);
    fdActorFaceDirection(ACTOR_MAYOR, FACING_SOUTH_SOUTHWEST, 20);
    fdActorJump(ACTOR_MAYOR, 4, 40);
    fdActorSetAnimationAndWait(ACTOR_ELDER, ANIM_NOD);
    fdActorSetAnimationAndWait(ACTOR_MAYOR, ANIM_NOD);
    fdActorWatchAndSetScript(ACTOR_TRAVELER_FOLLOWING_THE_PIRATES, ACTOR_MAYOR);
    fdActorWatchAndSetScript(ACTOR_TRAVELER_SEEKING_EVIDENCE, ACTOR_MAYOR);
    fdActorWatchAndSetScript(ACTOR_DIZZY_TRAVELER, ACTOR_MAYOR);
    fdActorWatchAndSetScript(ACTOR_PARCHED_TRAVELER, ACTOR_MAYOR);
    fdActorWatchAndSetScript(ACTOR_TRAVELER_WHO_WOULD_TURN_BACK, ACTOR_MAYOR);
    fdActorWatchAndSetScript(ACTOR_ELDER, ACTOR_MAYOR);
    fdActorSetSpeed(ACTOR_ELDER, 1);
    fdActorSetMovementTypeById(ACTOR_MAYOR, (Sint32)YampiDesertMayorRunsAhead);
    fdCameraSetSpeed(0.8);
    fdCameraMoveTo(240, CAMERA_KEEP, 260, 1);
    fdCameraWaitForArrival();
    fdActorStop(ACTOR_TRAVELER_FOLLOWING_THE_PIRATES);
    fdActorStop(ACTOR_TRAVELER_SEEKING_EVIDENCE);
    fdActorStop(ACTOR_DIZZY_TRAVELER);
    fdActorStop(ACTOR_PARCHED_TRAVELER);
    fdActorStop(ACTOR_TRAVELER_WHO_WOULD_TURN_BACK);
    fdActorStop(ACTOR_ELDER);
    fdCameraSetSpeed(2.4);
    fdCameraMoveTo(212, CAMERA_KEEP, 212, 1);
    fdCameraWaitForArrival();
    scFieldScriptWait(20);
    fdActorFaceDirection(
        ACTOR_TRAVELER_FOLLOWING_THE_PIRATES, FACING_NORTH_NORTHEAST, 0);
    fdActorFaceDirection(
        ACTOR_TRAVELER_SEEKING_EVIDENCE, FACING_SOUTH_SOUTHWEST, 20);
    // "Maybe... Maybe we can get through the desert after all!"
    fdScriptShowMessageAndWait(ACTOR_TRAVELER_SEEKING_EVIDENCE, 0);
    fdActorSetAnimationAndWait(ACTOR_TRAVELER_FOLLOWING_THE_PIRATES, ANIM_NOD);
    // "We can find a way through to Alhafra!"
    fdScriptShowMessageAndWait(ACTOR_TRAVELER_FOLLOWING_THE_PIRATES, 0);
    fdActorJump(ACTOR_DIZZY_TRAVELER, 4, 0);
    fdActorFaceDirection(ACTOR_DIZZY_TRAVELER, FACING_EAST, 0);
    fdActorSetAnimationById(ACTOR_DIZZY_TRAVELER, ANIM_SHAKE_HEAD);
    // "I don't care where we go, as long as it's cool."
    fdScriptShowMessageAndWait(ACTOR_DIZZY_TRAVELER, 0);
    fdActorFaceDirection(ACTOR_TRAVELER_FOLLOWING_THE_PIRATES, FACING_WEST, 0);
    fdActorFaceDirection(ACTOR_TRAVELER_SEEKING_EVIDENCE, FACING_WEST, 0);
    fdActorShowEmote(
        ACTOR_TRAVELER_FOLLOWING_THE_PIRATES, EMOTE_IN_FRONT | EMOTE_WINCE, 0);
    fdActorShowEmoteById(
        ACTOR_TRAVELER_SEEKING_EVIDENCE, EMOTE_IN_FRONT | EMOTE_WINCE, 80);
    // "Hey! I found it! I found a way through!"
    fdScriptShowMessageAndWait(ACTOR_MAYOR, 0);
    fdActorFaceDirection(
        ACTOR_TRAVELER_FOLLOWING_THE_PIRATES, FACING_NORTH_NORTHEAST, 0);
    fdActorFaceDirection(ACTOR_DIZZY_TRAVELER, FACING_SOUTH_SOUTHEAST, 0);
    fdActorFaceDirection(ACTOR_PARCHED_TRAVELER, FACING_NORTH_NORTHEAST, 0);
    fdActorFaceDirection(ACTOR_TRAVELER_WHO_WOULD_TURN_BACK, FACING_EAST, 0);
    fdActorFaceDirection(ACTOR_ELDER, FACING_WEST, 20);
    fdActorSetAnimationById(ACTOR_TRAVELER_FOLLOWING_THE_PIRATES, ANIM_NOD);
    fdActorSetAnimationById(ACTOR_TRAVELER_SEEKING_EVIDENCE, ANIM_NOD);
    fdActorSetAnimationById(ACTOR_DIZZY_TRAVELER, ANIM_NOD);
    fdActorSetAnimationById(ACTOR_PARCHED_TRAVELER, ANIM_NOD);
    fdActorSetAnimationById(ACTOR_TRAVELER_WHO_WOULD_TURN_BACK, ANIM_NOD);
    fdActorSetAnimationAndWait(ACTOR_ELDER, ANIM_NOD);
    fdActorSetSpeed(ACTOR_TRAVELER_FOLLOWING_THE_PIRATES, 1.6);
    fdActorSetSpeed(ACTOR_TRAVELER_SEEKING_EVIDENCE, 1.6);
    fdActorSetSpeed(ACTOR_DIZZY_TRAVELER, 1.6);
    fdActorSetSpeed(ACTOR_PARCHED_TRAVELER, 1.6);
    fdActorSetSpeed(ACTOR_TRAVELER_WHO_WOULD_TURN_BACK, 1.6);
    fdActorSetSpeed(ACTOR_ELDER, 1.6);
    fdActorWatchAndSetScript(state->leaderActorId, ACTOR_ELDER);
    {
        Sint32 path = (Sint32)YampiDesertTravelersFollow;

        fdActorSetMovementTypeById(ACTOR_ELDER, path);
        scFieldScriptWait(10);
        fdActorSetMovementTypeById(ACTOR_TRAVELER_WHO_WOULD_TURN_BACK, path);
        fdCameraSetSpeed(0.4);
        fdCameraMoveTo(240, CAMERA_KEEP, 280, 1);
        fdActorSetMovementTypeById(ACTOR_TRAVELER_FOLLOWING_THE_PIRATES, path);
        scFieldScriptWait(10);
        fdActorSetMovementTypeById(ACTOR_TRAVELER_SEEKING_EVIDENCE, path);
    }
    {
        Sint32 path = (Sint32)YampiDesertLastTravelersFollow;

        fdActorSetMovementTypeById(ACTOR_DIZZY_TRAVELER, path);
        scFieldScriptWait(20);
        fdActorSetMovementTypeAndWaitById(ACTOR_PARCHED_TRAVELER,
                                          (const void *)path);
    }
    fdActorStop(state->leaderActorId);
    slSynch(1);
    fdActorSetPos(ACTOR_TRAVELER_FOLLOWING_THE_PIRATES, 0, 0);
    fdActorSetPos(ACTOR_TRAVELER_SEEKING_EVIDENCE, 0, 0);
    fdActorSetPos(ACTOR_DIZZY_TRAVELER, 0, 0);
    fdActorSetPos(ACTOR_PARCHED_TRAVELER, 0, 0);
    fdActorSetPos(ACTOR_TRAVELER_WHO_WOULD_TURN_BACK, 0, 0);
    fdActorSetPos(ACTOR_ELDER, 0, 0);
    fdActorSetPos(ACTOR_MAYOR, 0, 0);
    scYampiDesertSetPosAndFacing(ACTOR_TRAVELER_FOLLOWING_THE_PIRATES,
                                 toFIXED(520),
                                 toFIXED(242),
                                 FACING_NORTH_NORTHWEST);
    scYampiDesertSetPosAndFacing(ACTOR_TRAVELER_SEEKING_EVIDENCE,
                                 toFIXED(533),
                                 toFIXED(271),
                                 FACING_WEST);
    scYampiDesertSetPosAndFacing(ACTOR_DIZZY_TRAVELER,
                                 toFIXED(435),
                                 toFIXED(232),
                                 FACING_SOUTH_SOUTHEAST);
    scYampiDesertSetPosAndFacing(ACTOR_PARCHED_TRAVELER,
                                 toFIXED(467),
                                 toFIXED(248),
                                 FACING_SOUTH_SOUTHWEST);
    scYampiDesertSetPosAndFacing(ACTOR_TRAVELER_WHO_WOULD_TURN_BACK,
                                 toFIXED(462),
                                 toFIXED(340),
                                 FACING_NORTH_NORTHEAST);
    scYampiDesertSetPosAndFacing(
        ACTOR_ELDER, toFIXED(482), toFIXED(340), FACING_NORTH_NORTHEAST);
    scYampiDesertSetPosAndFacing(
        ACTOR_MAYOR, toFIXED(489), toFIXED(320), FACING_NORTH_NORTHWEST);
    fdActorSetAnimationById(ACTOR_TRAVELER_FOLLOWING_THE_PIRATES, ANIM_STAND);
    fdActorSetAnimationById(ACTOR_TRAVELER_SEEKING_EVIDENCE, ANIM_STAND);
    fdActorSetAnimationById(ACTOR_DIZZY_TRAVELER, ANIM_STAND);
    fdActorSetAnimationById(ACTOR_PARCHED_TRAVELER, ANIM_STAND);
    fdActorSetAnimationById(ACTOR_TRAVELER_WHO_WOULD_TURN_BACK, ANIM_STAND);
    fdActorSetAnimationById(ACTOR_ELDER, ANIM_STAND);
    fdActorSetAnimationById(ACTOR_MAYOR, ANIM_STAND);
    slGameFlagSet(FLAG_YAMPI_DESERT_TRAVELERS_MET);
    slGameFlagSet(FLAG_YAMPI_DESERT_ELDER_INSISTED);
    fdScriptEnd();
}

// The Scoop Gem's icon as an actor, after the King Scorpion's battle.
ACTOR *scYampiDesertCreateScoopGem(void)
{
    ACTOR *actor = slImportActorCreate(
        SPRITE_UNSEEN_MARKER, toFIXED(232), toFIXED(32), toFIXED(200));
    ICON_TRANSFER       *icon = NULL;
    YAMPI_DESERT_VISUAL *visual;
    Sint32               mask;

    if (actor == NULL)
        return NULL;
    {
        visual = actor->sprite;
        // Sixteen colours, palette 0, priority 1.
        {
            Sint32 sixteenColors  = ~(OBJ_256_COLORS >> 8);

            visual->attr0High    &= sixteenColors;
        }
        mask                      = visual->attr2High & 0x0f;
        mask                     &= ~(OBJ_PRIORITY(3) >> 8);
        mask                     |= OBJ_PRIORITY(1) >> 8;
        visual->attr2High         = mask;
        actor->motionFlags        = 0;
        actor->retainSpriteCache  = ACTOR_KEEP_SPRITE_VRAM;
        visual->flags             = 0;
        visual->layerCount        = 0;
        icon =
            slHeapSlotAllocate(HEAP_SLOT_ICON_TRANSFER, sizeof(ICON_TRANSFER));
        mnIconDrawItem(ITEM_SCOOP_GEM);
        slVRAMCacheLoad(visual->vramBlock, ICON_TILE_BYTES, icon->tiles);
        slHeapSlotRelease(HEAP_SLOT_ICON_TRANSFER);
    }
    return actor;
}

// Back in the pit after the battle, Felix raises his arms with the Scoop Gem
// the King Scorpion left, its icon shown while the gem is given to the party.
void scYampiDesertDropScoopGem(void)
{
    ACTOR *actor;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdScriptStartScreenTransition();
    fdScriptWaitTransitionTicks();
    scFieldScriptWait(20);
    fdActorSetAnimationById(MainRoutineStateWork.leaderActorId,
                            ANIM_LEADER_ARMS_RAISED);
    actor = scYampiDesertCreateScoopGem();
    fdPartyInventoryGiveItem(ITEM_SCOOP_GEM, 0);
    if (actor != 0)
    {
        fdActorSetPosAndResetMotion((ACTOR *)actor, 0, 0, 0);
        slSynch(1);
        fdActorRelease(actor);
    }
    fdActorSetAnimationById(MainRoutineStateWork.leaderActorId, ANIM_STAND);
    slGameFlagSet(FLAG_KING_SCORPION_BEATEN);
    fdScriptEnd();
}

// Keeps the ripple of sand over the buried King Scorpion.
void scYampiDesertRippleFollowsScorpion(void)
{
    ACTOR *actor;
    Sint16 scene;

    FieldStateWork->raisedCue = YampiDesertRaisedCue;
    if (YampiDesertSandRipple != 0)
    {
        scene = MainRoutineStateWork.next;
        if (scene == SCENE_YAMPI_DESERT_PSYNERGY_STONE)
            actor = fdActorGetById(ACTOR_PSYNERGY_STONE_ROOM_KING_SCORPION);
        else if (scene == SCENE_YAMPI_DESERT_KING_SCORPION)
            actor = fdActorGetById(ACTOR_KING_SCORPION_ROOM_KING_SCORPION);
        else
            return;
        YampiDesertSandRipple->x.fixed = actor->x.fixed;
        YampiDesertSandRipple->z.fixed = actor->z.fixed;
        YampiDesertSandRipple->facing  = actor->facing;
    }
}

// The flowing sand carries the leader by (dx, dz), hiding his shadow and,
// unless he travels as Sand, throwing up a puff of dust every other tick; with
// no direction held, it draws him to the middle of its metatiles.
//
// The puff is moved as a field effect (scEffectAdvanceMotionAtLeaderPriority),
// which reads the actor's bounce, gravity and sceneWord as its velocity and its
// timer as its spin: it drifts with the flow plus a push a pixel a tick toward
// a random quarter turn, the flow counted twice with B held and the push halved
// with the pad let go.
void scYampiDesertCarryLeader(ACTOR *actor, FIXED dx, FIXED dz)
{
    fdActorSetSpriteFlags(fdActorGetById(MainRoutineStateWork.leaderActorId),
                          0);
    if (MainRoutineStateWork.movementMode != LEADER_MOVEMENT_SAND)
    {
        Uint32 odd = TickCount & 1;

        if (odd == 0)
        {
#if FIX_FUNCTION_SIGNATURES
            ACTOR *dust = slImportActorCreate(SPRITE_DUST_CLOUD,
                                              actor->x.fixed,
                                              actor->y.fixed,
                                              actor->z.fixed);
#else
            ACTOR *dust = (ACTOR *)Value4((Sint32 (*)())slImportActorCreate,
                                          SPRITE_DUST_CLOUD,
                                          actor->x.fixed,
                                          actor->y.fixed,
                                          actor->z.fixed);
#endif

            if (dust != NULL)
            {
                SPR *sprite;

                dust->motionFlags    = odd;
                dust->collisionFlags = odd;
                fdActorSetSpriteFlags(dust, 0);
                fdActorSelectAnimation(dust, 1);
                fdActorStartScript(dust, YampiDesertFlowDust);
                sprite                 = dust->sprite;
                sprite->image.priority = 1;
                if (PerWork.data != 0)
                {
                    dust->bounce    = slCos(slRandomBelow(8) << 14) + dx;
                    dust->sceneWord = slSin(slRandomBelow(8) << 14) + dz;
                    if (PerWork.data & KEY_B)
                    {
                        dust->bounce    += dx;
                        dust->sceneWord += dz;
                    }
                }
                else
                {
                    dust->bounce    = (slCos(slRandomBelow(8) << 14) >> 1) + dx;
                    dust->sceneWord = (slSin(slRandomBelow(8) << 14) >> 1) + dz;
                }
                dust->gravity      = 0;
                dust->timer        = slRandomBelow(512) - 256;
                dust->speedLimit   = 0;
                dust->acceleration = 0;
                dust->update       = scEffectAdvanceMotionAtLeaderPriority;
            }
        }
    }
    if (dx != 0)
    {
        actor->x.fixed += dx;
        if (!(PerWork.data & KEYS_DPAD))
        {
            Sint32 z        = FIXEDtoINT(actor->z.fixed);

            actor->z.fixed += toFIXED(8 - z % 16) >> 3;
        }
    }
    else
    {
        actor->z.fixed += dz;
        if (!(PerWork.data & KEYS_DPAD))
        {
            Sint32 x        = FIXEDtoINT(actor->x.fixed);

            actor->x.fixed += toFIXED(8 - x % 16) >> 3;
        }
    }
}

// The event of the rooms with flowing sand. Where the map's middle layer marks
// a stream, the sand carries the leader a pixel and a half a tick its way;
// where the ground layer marks one and the pad is held along it, he is carried
// only a quarter as fast. While Psynergy or a menu is up, nothing is carried
// and the leader's and the sand's animations stop.
void scYampiDesertUpdateSandFlow(void)
{
    FIELD_STATE  *state  = RamHeapSlots->fieldState;
    ACTOR        *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    Sint32        speed  = toFIXED(3) / 2;
    MAP_STATE    *map;
    MAP_METATILE *here, *ahead, *under;
    Sint32        index, column, row;
    MAP_METATILE *metatiles;

    if (state->psynergy != 0 || state->fieldMenu != 0 || state->pauseMenu != 0)
    {
        fdActorSetAnimationSpeed(leader, 0);
        fdTilesetAnimationSuspendAll();
        return;
    }
    map       = RamHeapSlots->mapGrid;
    index     = fdActorGetMetatileIndex(leader);
    column    = leader->x.fixed / toFIXED(16);
    row       = (leader->z.fixed + toFIXED(4)) / toFIXED(16);
    metatiles = map->layers[MAPGRID_LAYER_GROUND].metatiles;
    here      = metatiles + index;
    ahead     = metatiles + (column + row * MAPGRID_SIZE);
    under     = map->layers[MAPGRID_LAYER_MIDDLE].metatiles + index;
    fdActorSetAnimationSpeed(leader, ANIM_STEP_NORMAL);
    fdTilesetAnimationResumeAll();
    // On a stream or its rim, Felix travelling as Sand is not carried. On foot
    // his shadow is turned back on here, so that it shows on the rim;
    // scYampiDesertCarryLeader hides it again while the sand carries him.
    if ((Uint8)(under->collisionCode
                - METATILE_BEHAVIOR_YAMPI_DESERT_FLOW_NORTH)
        <= METATILE_BEHAVIOR_YAMPI_DESERT_FLOW_RIM
               - METATILE_BEHAVIOR_YAMPI_DESERT_FLOW_NORTH)
    {
        if (MainRoutineStateWork.movementMode == LEADER_MOVEMENT_SAND)
            speed = 0;
        else
            fdActorSetSpriteFlags(
                fdActorGetById(MainRoutineStateWork.leaderActorId),
                SPRITE_FLAG_SHADOW);
    }
    if (ahead->collisionCode == METATILE_BEHAVIOR_WALL)
        speed = 0;
    switch (here->collisionCode)
    {
        case METATILE_BEHAVIOR_YAMPI_DESERT_FLOW_NORTH:
            if (PerWork.data & KEY_UP)
            {
                scYampiDesertCarryLeader(leader, 0, -speed >> 2);
                return;
            }
            break;
        case METATILE_BEHAVIOR_YAMPI_DESERT_FLOW_SOUTH:
            if (PerWork.data & KEY_DOWN)
            {
                scYampiDesertCarryLeader(leader, 0, speed >> 2);
                return;
            }
            break;
        case METATILE_BEHAVIOR_YAMPI_DESERT_FLOW_WEST:
            if (PerWork.data & KEY_LEFT)
            {
                scYampiDesertCarryLeader(leader, -speed >> 2, 0);
                return;
            }
            break;
        case METATILE_BEHAVIOR_YAMPI_DESERT_FLOW_EAST:
            if (PerWork.data & KEY_RIGHT)
            {
                scYampiDesertCarryLeader(leader, speed >> 2, 0);
                return;
            }
            break;
    }
    switch (under->collisionCode)
    {
        case METATILE_BEHAVIOR_YAMPI_DESERT_FLOW_NORTH:
            scYampiDesertCarryLeader(leader, 0, -speed);
            break;
        case METATILE_BEHAVIOR_YAMPI_DESERT_FLOW_SOUTH:
            scYampiDesertCarryLeader(leader, 0, speed);
            break;
        case METATILE_BEHAVIOR_YAMPI_DESERT_FLOW_WEST:
            scYampiDesertCarryLeader(leader, -speed, 0);
            break;
        case METATILE_BEHAVIOR_YAMPI_DESERT_FLOW_EAST:
            scYampiDesertCarryLeader(leader, speed, 0);
            break;
    }
}

// Notes whether the leader stands on the upper level, more than 16 pixels up.
// In Blitz's room it keeps the stake before the climbable wall drawn as the
// leader is, and in the room's south-east (east of x 472, south of z 488) he
// counts as up from 16 pixels below the ground's level.
void scYampiDesertCheckUpperLevel(void)
{
    ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    FIXED  x;
    FIXED  y;
    FIXED  z;

    y = leader->y.fixed;
    if (y > toFIXED(16))
        MainRoutineStateWork.onUpperLevel = 1;
    else
        MainRoutineStateWork.onUpperLevel = 0;
    if (MainRoutineStateWork.next == SCENE_YAMPI_DESERT_BLITZ)
    {
        fdActorSetSpritePriority(ACTOR_CLIMBABLE_WALL_STAKE,
                                 ((FIELD_SPR *)leader->sprite)->priority);
        x = leader->x.fixed;
        if (x > toFIXED(472))
        {
            z = leader->z.fixed;
            if (z <= toFIXED(488))
                return;
            if (leader->y.fixed > -toFIXED(16))
                MainRoutineStateWork.onUpperLevel = 1;
            else
                MainRoutineStateWork.onUpperLevel = 0;
        }
    }
}

// Notes whether the leader has climbed above the lower level.
void scYampiDesertCheckUpperLevelFromLower(void)
{
    ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);

    if (leader->y.fixed > -toFIXED(16))
        MainRoutineStateWork.onUpperLevel = 1;
    else
        MainRoutineStateWork.onUpperLevel = 0;
}

// Unused: notes whether the leader stands high on the metatiles of
// METATILE_BEHAVIOR_YAMPI_DESERT_RISE.
UNUSED void scYampiDesertCheckUpperLevelOnRise(void)
{
    ACTOR        *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    MAP_STATE    *map    = RamHeapSlots->mapGrid;
    Sint32        index  = fdActorGetMetatileIndex(leader);
    MAP_METATILE *metatile =
        map->layers[MAPGRID_LAYER_GROUND].metatiles + index;
    MAIN_ROUTINE_STATE *party;
    FIXED               y;

    if (metatile->collisionCode == METATILE_BEHAVIOR_YAMPI_DESERT_RISE)
    {
        y = leader->y.fixed;
        if (y > toFIXED(16))
        {
            MainRoutineStateWork.onUpperLevel = 1;
            return;
        }
    }
    party               = &MainRoutineStateWork;
    party->onUpperLevel = 0;
}

// Unused: notes whether the leader stands near the scorpion pit's middle, where
// opening a menu raises a cue.
UNUSED void scYampiDesertCheckLeaderNearPit(void)
{
    ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    Uint32 x      = FIELD_METATILE(leader->x.fixed);
    Uint32 z      = FIELD_METATILE(leader->z.fixed);

    if (x > 12 && z > 10 && x <= 15 && z <= 13)
        slGameFlagSet(FLAG_MENUS_RAISE_CUE);
    else
        slGameFlagClear(FLAG_MENUS_RAISE_CUE);
}

// While the King Scorpion roams buried, a rumble every five ticks, but not
// while Psynergy is being cast, nor while Felix travels as Sand with a
// direction held.
void scYampiDesertPlayScorpionRumble(void)
{
    if (FieldStateWork->psynergy == 0 && TickCount % 5 == 0)
    {
        MAIN_ROUTINE_STATE *party = &MainRoutineStateWork;

        if (party->movementMode != LEADER_MOVEMENT_SAND || PerWork.data == 0)
            slSoundPlay(SE_SAND_MOVE);
    }
}

// Clears the cue the scorpion has raised.
void scYampiDesertClearRaisedCue(void)
{
    FieldStateWork->raisedCue = 0;
    YampiDesertRaisedCue      = 0;
}

// Whether an actor has no move target left.
Bool scYampiDesertHasArrived(ACTOR *actor)
{
    Sint32 x = actor->targetX;

    if (x == ACTOR_NO_TARGET && actor->targetZ == x)
        return TRUE;
    return FALSE;
}

// A step of the buried King Scorpion's rounds, kept in its sceneCount: sends it
// toward a point, in pixels, and goes on to the next step, which waits for it
// there.
#define WALK(state_, x, z)                                                     \
    case state_:                                                               \
        scFieldActorSetMoveTarget(actor, x, 0, z);                             \
        *state = state_ + 1;                                                   \
        break

// As WALK, after scYampiDesertClearRaisedCue.
#define WALK_ON(state_, x, z)                                                  \
    case state_:                                                               \
        scYampiDesertClearRaisedCue();                                         \
        scFieldActorSetMoveTarget(actor, x, 0, z);                             \
        *state = state_ + 1;                                                   \
        break

// Waits for the actor to arrive, then goes on to step next.
#define ARRIVE(state_, next)                                                   \
    case state_:                                                               \
        if (scYampiDesertHasArrived(actor))                                    \
            *state = next;                                                     \
        break

// Waits for the actor to arrive, then goes on to step turn once the flag is set
// and to step next while it is not.
#define ARRIVE_OR(state_, flag, turn, next)                                    \
    case state_:                                                               \
        if (scYampiDesertHasArrived(actor))                                    \
        {                                                                      \
            if (slGameFlagGet(flag))                                           \
                *state = turn;                                                 \
            else                                                               \
                *state = next;                                                 \
        }                                                                      \
        break

// The buried King Scorpion's round in the Psynergy Stone's room, a loop of
// steps, two to each point: an even step sends it toward the point, the odd one
// after waits for it there. Once Pound has sunk stake 3, it stops at the
// stake's south side and raises RAISED_STIR_SCORPION.
void scYampiDesertScorpionRoamsPsynergyStoneRoom(ACTOR *actor)
{
    Uint8 *state = &actor->sceneCount;

    switch (*state)
    {
        WALK(0, 280, 200);
        ARRIVE(1, 2);
        WALK(2, 280, 264);
        ARRIVE(3, 4);
        WALK(4, 184, 264);
        ARRIVE(5, 6);
        WALK(6, 184, 248);
        case 7:
            if (scYampiDesertHasArrived(actor))
            {
                if (slGameFlagGet(FLAG_YAMPI_DESERT_STAKE_POUNDED(3)))
                {
                    actor->update        = NULL;
                    YampiDesertRaisedCue = RAISED_STIR_SCORPION;
                }
                else
                {
                    *state = 8;
                }
            }
            break;
            WALK(8, 184, 200);
            ARRIVE(9, 0);
    }
}

// Buries a room's King Scorpion: it and its sand ripple are hidden, stopped and
// passable, drawn at priority 3 and following the ground, the ripple under the
// party's feet and kept in YampiDesertSandRipple, and the scorpion's speed is
// set to 1.6.
static inline void
scYampiDesertBuryScorpion(ACTOR *scorpion, Sint32 scorpionId, Sint32 rippleId)
{
    ACTOR  *actor;
    ACTOR **followed;

    followed              = &YampiDesertSandRipple;
    actor                 = fdActorGetById(rippleId);
    actor->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;
    *followed             = (ACTOR *)actor;
    actor->scaleX         = toFIXED(13) / 10;
    actor->scaleY         = toFIXED(13) / 10;
    fdActorDisableById(rippleId);
    (*followed)->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    fdActorSetSpritePriority(rippleId, 3);
    fdActorSetSpeed(scorpionId, 1.6);
    fdActorSetSpriteColor((ACTOR *)scorpion, SPRITE_COLOR_HIDDEN);
    fdActorSetSpritePriority(scorpionId, 3);
    fdActorDisableById(scorpionId);
    fdActorGetById(scorpionId)->motionFlags =
        ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
}

// Readies the Psynergy Stone room's King Scorpion and the sand ripple that
// follows it under the sand, and sets the scorpion on its round unless the
// party is back from a battle.
void scYampiDesertSetUpPsynergyStoneScorpion(void)
{
    ACTOR *scorpion = fdActorGetById(ACTOR_PSYNERGY_STONE_ROOM_KING_SCORPION);

    scFieldSetTickEvent(scYampiDesertPlayScorpionRumble, EVENT_PASS_TICK);
    scYampiDesertBuryScorpion(scorpion,
                              ACTOR_PSYNERGY_STONE_ROOM_KING_SCORPION,
                              ACTOR_PSYNERGY_STONE_ROOM_SAND_RIPPLE);
    if (!slGameFlagGet(FLAG_KEEP_PARTY_POSITION))
    {
        scorpion->sceneCount = 0;
        scorpion->update     = scYampiDesertScorpionRoamsPsynergyStoneRoom;
    }
    scYampiDesertClearRaisedCue();
    slSetEvent(scYampiDesertRippleFollowsScorpion, EVENT_PASS_TICK);
}

// The buried King Scorpion's round in the King Scorpion's room, about stake 0:
// once Pound has sunk the stake, it stops at its east side and raises
// RAISED_STIR_SCORPION_AGAIN, or, past that point, keeps from step 32 to a
// small loop south of it.
void scYampiDesertScorpionRoamsKingScorpionRoom(ACTOR *actor)
{
    Uint8 *state = &actor->sceneCount;

    switch (*state)
    {
        WALK(0, 312, 664);
        ARRIVE(1, 2);
        WALK(2, 312, 728);
        ARRIVE(3, 4);
        WALK(4, 246, 728);
        case 5:
            if (scYampiDesertHasArrived(actor))
            {
                if (slGameFlagGet(FLAG_YAMPI_DESERT_STAKE_POUNDED(0)))
                {
                    actor->update        = NULL;
                    YampiDesertRaisedCue = RAISED_STIR_SCORPION_AGAIN;
                }
                else
                {
                    *state = 6;
                }
            }
            break;
            WALK(6, 184, 728);
            ARRIVE(7, 8);
            WALK(8, 184, 712);
            ARRIVE(9, 10);
            WALK(10, 280, 712);
            ARRIVE(11, 12);
            WALK(12, 280, 760);
            ARRIVE(13, 14);
            WALK(14, 232, 760);
            ARRIVE(15, 16);
            WALK(16, 232, 744);
        case 17:
            if (scYampiDesertHasArrived(actor))
            {
                if (!slGameFlagGet(FLAG_YAMPI_DESERT_STAKE_POUNDED(0)))
                    *state = 18;
                else
                    *state = 32;
            }
            break;
            WALK(18, 232, 664);
            ARRIVE(19, 0);
            WALK_ON(32, 296, 744);
            ARRIVE(33, 34);
            WALK(34, 296, 760);
            ARRIVE(35, 36);
            WALK(36, 232, 760);
            ARRIVE(37, 38);
            WALK(38, 232, 744);
            ARRIVE(39, 32);
    }
}

// scYampiDesertSetUpPsynergyStoneScorpion's counterpart in the King Scorpion's
// room, which also places the scorpion at the start of its round.
void scYampiDesertSetUpKingScorpionRoomScorpion(void)
{
    ACTOR *scorpion = fdActorGetById(ACTOR_KING_SCORPION_ROOM_KING_SCORPION);

    scFieldSetTickEvent(scYampiDesertPlayScorpionRumble, EVENT_PASS_TICK);
    scYampiDesertBuryScorpion(scorpion,
                              ACTOR_KING_SCORPION_ROOM_KING_SCORPION,
                              ACTOR_KING_SCORPION_ROOM_SAND_RIPPLE);
    if (!slGameFlagGet(FLAG_KEEP_PARTY_POSITION))
    {
        scYampiDesertSetPosAndFacing(ACTOR_KING_SCORPION_ROOM_KING_SCORPION,
                                     toFIXED(232),
                                     toFIXED(664),
                                     0);
        scorpion->sceneCount = 0;
        scorpion->update     = scYampiDesertScorpionRoamsKingScorpionRoom;
    }
    scYampiDesertClearRaisedCue();
    slSetEvent(scYampiDesertRippleFollowsScorpion, EVENT_PASS_TICK);
}

// The buried King Scorpion's round in the King Scorpion's room once stirred
// again, between stakes 1 and 2 of the trap: stopped by stake 2 sunk to its
// west, it loops east of that stake from step 32, by stake 1 sunk to its east,
// west of that stake from step 48, and by stake 1 sunk to its north, east of
// stake 2 from step 34; reaching stake 2's north side once that is sunk, it is
// cornered and raises RAISED_CORNER_SCORPION.
void scYampiDesertScorpionRoamsToTrap(ACTOR *actor)
{
    Uint8 *state = &actor->sceneCount;

    switch (*state)
    {
        WALK(0, 312, 264);
        ARRIVE(1, 2);
        WALK(2, 312, 344);
        ARRIVE(3, 4);
        WALK(4, 296, 344);
        ARRIVE_OR(5, FLAG_YAMPI_DESERT_STAKE_POUNDED(2), 32, 6);
        WALK(6, 168, 344);
        ARRIVE(7, 8);
        WALK(8, 168, 296);
        ARRIVE(9, 10);
        WALK(10, 184, 296);
        ARRIVE_OR(11, FLAG_YAMPI_DESERT_STAKE_POUNDED(1), 48, 12);
        WALK(12, 280, 296);
        ARRIVE(13, 14);
        WALK(14, 280, 328);
        case 15:
            if (scYampiDesertHasArrived(actor))
            {
                if (slGameFlagGet(FLAG_YAMPI_DESERT_STAKE_POUNDED(2)))
                {
                    actor->update        = NULL;
                    YampiDesertRaisedCue = RAISED_CORNER_SCORPION;
                }
                else
                {
                    *state = 16;
                }
            }
            break;
            WALK(16, 280, 360);
            ARRIVE(17, 18);
            WALK(18, 200, 360);
            ARRIVE(19, 20);
            WALK(20, 200, 312);
            ARRIVE_OR(21, FLAG_YAMPI_DESERT_STAKE_POUNDED(1), 34, 22);
            WALK(22, 200, 264);
            ARRIVE(23, 0);
            WALK_ON(32, 296, 312);
            ARRIVE(33, 34);
            WALK_ON(34, 328, 312);
            ARRIVE(35, 36);
            WALK(36, 328, 376);
            ARRIVE(37, 38);
            WALK(38, 296, 376);
            ARRIVE(39, 32);
            WALK_ON(48, 184, 344);
            ARRIVE(49, 50);
            WALK(50, 168, 344);
            ARRIVE(51, 52);
            WALK(52, 168, 296);
            ARRIVE(53, 54);
            WALK(54, 184, 296);
            ARRIVE(55, 48);
    }
}

// scYampiDesertSetUpPsynergyStoneScorpion's counterpart in the King Scorpion's
// room once it is stirred again: once the scorpion is cornered
// (FLAG_YAMPI_DESERT_SCORPION_CORNERED) it is placed facing south; otherwise,
// unless the party is back from a battle (FLAG_KEEP_PARTY_POSITION), it is
// placed and given the update scYampiDesertScorpionRoamsToTrap.
void scYampiDesertSetUpTrappedScorpion(void)
{
    ACTOR  *scorpion = fdActorGetById(ACTOR_KING_SCORPION_ROOM_KING_SCORPION);
    ACTOR  *actor;
    ACTOR **followed;

    // scYampiDesertBuryScorpion's steps, written out in an order of their own
    // that the helper does not build.
    followed = &YampiDesertSandRipple;
    actor    = fdActorGetById(ACTOR_KING_SCORPION_ROOM_SAND_RIPPLE);
    actor->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;
    actor->scaleX         = toFIXED(13) / 10;
    actor->scaleY         = toFIXED(13) / 10;
    *followed             = (ACTOR *)actor;
    fdActorDisableById(ACTOR_KING_SCORPION_ROOM_SAND_RIPPLE);
    fdActorSetSpritePriority(ACTOR_KING_SCORPION_ROOM_SAND_RIPPLE, 3);
    (*followed)->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    fdActorSetSpeed(ACTOR_KING_SCORPION_ROOM_KING_SCORPION, 1.6);
    fdActorSetSpriteColor((ACTOR *)scorpion, SPRITE_COLOR_HIDDEN);
    fdActorSetSpritePriority(ACTOR_KING_SCORPION_ROOM_KING_SCORPION, 3);
    fdActorDisableById(ACTOR_KING_SCORPION_ROOM_KING_SCORPION);
    fdActorGetById(ACTOR_KING_SCORPION_ROOM_KING_SCORPION)->motionFlags =
        ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    if (slGameFlagGet(FLAG_YAMPI_DESERT_SCORPION_CORNERED))
    {
        scYampiDesertSetPosAndFacing(ACTOR_KING_SCORPION_ROOM_KING_SCORPION,
                                     toFIXED(232),
                                     toFIXED(168),
                                     FACING_SOUTH);
    }
    else
    {
        scFieldSetTickEvent(scYampiDesertPlayScorpionRumble, EVENT_PASS_TICK);
        if (!slGameFlagGet(FLAG_KEEP_PARTY_POSITION))
        {
            scYampiDesertSetPosAndFacing(ACTOR_KING_SCORPION_ROOM_KING_SCORPION,
                                         toFIXED(200),
                                         toFIXED(264),
                                         0);
            scorpion->sceneCount = 0;
            scorpion->update     = scYampiDesertScorpionRoamsToTrap;
        }
    }
    scYampiDesertClearRaisedCue();
    slSetEvent(scYampiDesertRippleFollowsScorpion, EVENT_PASS_TICK);
}

// While the King Scorpion's Scoop runs, opens the hole it digs.
void scYampiDesertOpenScoopHole(void)
{
    if (((FIELD_EFFECT_STATE *)RamHeapSlots->fieldEffectState)->stage != 0)
        fdMapGridCopyMetatileTilesIndicesRect(73, 76, 78, 11, 1, 1);
}

// The trapped King Scorpion digs its way out with Scoop.
void scYampiDesertScorpionUsesScoop(void)
{
    fdPsynergyLoadResources(ABILITY_SCOOP, 1);
    scFieldSetTickEvent(scYampiDesertOpenScoopHole, EVENT_PASS_TICK);
    fdPsynergySetupActorPair(ACTOR_KING_SCORPION_ROOM_KING_SCORPION, -1);
    fdPsynergyStartCast();
    fdPsynergyRunHandler(1);
    fdBattleEffectStopMainActor();
    slCloseEvent(scYampiDesertOpenScoopHole);
    fdPsynergyEnd();
}

#include "shared/actor_hide.c"

// Back from a battle, hides the unseen blocks again unless they were shown;
// otherwise marks them shown.
void scYampiDesertRestoreBlocks(void)
{
    if (slGameFlagGet(FLAG_KEEP_PARTY_POSITION))
    {
        if (slGameFlagGet(FLAG_YAMPI_DESERT_BLOCKS_SHOWN) == 0)
            scYampiDesertHideBlocks();
    }
    else
    {
        slGameFlagSet(FLAG_YAMPI_DESERT_BLOCKS_SHOWN);
    }
}

// Hides the sand slides' unseen blocks.
void scYampiDesertSetUpSandSlidesBlocks(void)
{
    scActorHide(ACTOR_SAND_SLIDES_FIRST_BLOCK);
    scActorHide(ACTOR_SAND_SLIDES_SECOND_BLOCK);
    scYampiDesertRestoreBlocks();
}

// Hides the cavern's unseen blocks.
void scYampiDesertSetUpCavernBlocks(void)
{
    Uint32 i;

    for (i = 0; i <= ACTOR_CAVERN_LAST_BLOCK - ACTOR_CAVERN_FIRST_BLOCK; i++)
        scActorHide(ACTOR_CAVERN_FIRST_BLOCK + i);
    scYampiDesertRestoreBlocks();
}

// The leader climbs down the ladder at (x, z) and leaves by `exit`.
void scYampiDesertClimbDownLadder(ACTOR *actor, Sint32 x, Sint32 z, Sint32 exit)
{
    MAIN_ROUTINE_STATE *party;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    actor->motionFlags = 0;
    party              = &MainRoutineStateWork;
    fdActorSetSpeed(party->leaderActorId, 1);
    fdActorWalkToAndWaitById(party->leaderActorId, x, z);
    fdActorFaceDirectionAndRefreshById(party->leaderActorId, FACING_NORTH);
    fdActorSetSpriteFlags(fdActorGetById(party->leaderActorId), 0);
    fdActorSetAnimationById(party->leaderActorId,
                            ANIM_LEADER_CLIMB_DOWN_FROM_TOP);
    fdActorSetMoveTarget(
        actor, actor->x.fixed, actor->y.fixed - toFIXED(10), actor->z.fixed);
    fdActorWaitForMove(actor);
    fdActorSetAnimationById(party->leaderActorId, ANIM_LEADER_CLIMB);
    slSoundPlay(SE_MAP_EXIT);
    fdScriptFinishScreenTransition();
    fdScriptWaitTransitionTicks();
    slImportScriptSetExitRequest(exit);
}

// Walking into the hole Scoop has dug in the sand puddle at the south of the
// spring's room (metatile (8, 32)), holding the pad towards it, Felix climbs
// down its ladder, facing north, into the cave under the spring.
void scYampiDesertClimbRevealedLadder(void)
{
    ACTOR *actor;
    Sint32 x;
    Sint32 z;

    if (slGameFlagGet(FLAG_YAMPI_DESERT_LADDER_DUG_UP))
    {
        actor = fdActorGetById(MainRoutineStateWork.leaderActorId);
        x     = FIELD_METATILE(actor->x.fixed);
        z     = FIELD_METATILE(actor->z.fixed);
        if (x == 8)
        {
            if (z == 31 && !(PerWork.data & KEY_DOWN))
                return;
            if (z == 33 && !(PerWork.data & KEY_UP))
                return;
        }
        else
        {
            if (z != 32)
                return;
            if (x == 7 && !(PerWork.data & KEY_RIGHT))
                return;
            if (x == 9 && !(PerWork.data & KEY_LEFT))
                return;
        }
        scYampiDesertClimbDownLadder(
            actor,
            136,
            516,
            YAMPI_DESERT_SPRING_YAMPI_DESERT_SPRING_CAVE_SOUTH);
    }
}

// Walking north into the ladder of the small chamber of the cave under the
// spring, Felix climbs down it to the cave below.
void scYampiDesertClimbDownSpringCaveLadder(void)
{
    scYampiDesertClimbDownLadder(
        fdActorGetById(MainRoutineStateWork.leaderActorId),
        408,
        432,
        SPRING_CAVE_TO_LOWER_CAVE);
}

// Felix and the King Scorpion drop into its pit and land in bursts of sand; the
// scorpion cries out, raises its claws and leaps at him, and its battle begins,
// one the party cannot run from.
void scYampiDesertLandAndFightKingScorpion(void)
{
    MAIN_ROUTINE_STATE *party    = &MainRoutineStateWork;
    ACTOR              *leader   = fdActorGetById(party->leaderActorId);
    ACTOR              *scorpion = fdActorGetById(ACTOR_KING_SCORPION);

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    slSoundPlay(SOUND_FADE_OUT_BGM);
    fdCameraMoveTo(CAMERA_KEEP, CAMERA_KEEP, CAMERA_KEEP, 0);
    fdCameraMoveTo(232, CAMERA_KEEP, 184, 0);
    fdMapGridCenterOnFollowedPoint();
    slSynch(1);
    fdActorSetSpriteFlags(fdActorGetById(party->leaderActorId), 0);
    leader->motionFlags = 0;
    leader->y.fixed     = toFIXED(130);
    leader->gravity     = toFIXED(1) / 2;
    leader->bounce      = 0;
    fdActorSetSpriteFlags(fdActorGetById(ACTOR_KING_SCORPION), 0);
    scYampiDesertSetPosAndFacing(
        ACTOR_KING_SCORPION, toFIXED(232), toFIXED(148), FACING_SOUTH);
    scorpion->motionFlags = 0;
    scorpion->y.fixed     = toFIXED(130);
    scorpion->gravity     = toFIXED(1) / 2;
    scorpion->bounce      = 0;
    slSynch(1);
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_CIRCLE);
    fdScriptStartScreenTransition();
    fdScriptWaitTransitionTicks();
    slSoundPlay(SE_DUST_PUFF);
    leader->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    fdActorSetSpriteFlags(fdActorGetById(party->leaderActorId),
                          SPRITE_FLAG_SHADOW);
    scFieldScriptWait(24);
    scYampiDesertBurstSand(leader->x.fixed, leader->y.fixed, leader->z.fixed);
    slSoundPlay(SE_THUMP);
    fdEffectSetAttached(party->leaderActorId,
                        ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ATTACH);
    fdActorSetAnimationAndWait(party->leaderActorId, ANIM_LEADER_SIT);
    slSoundPlay(SE_DUST_PUFF);
    scorpion->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    fdActorSetSpriteFlags(fdActorGetById(ACTOR_KING_SCORPION),
                          SPRITE_FLAG_SHADOW);
    scFieldScriptWait(24);
    scYampiDesertBurstSand(
        scorpion->x.fixed, scorpion->y.fixed, scorpion->z.fixed);
    slSoundPlay(SE_THUMP);
    fdActorFaceDirectionById(party->leaderActorId, FACING_NORTH, 0);
    scFieldScriptWait(40);
    slSoundPlay(SE_BEAST_CRY);
    fdActorSetAnimationById(ACTOR_KING_SCORPION,
                            ANIM_KING_SCORPION_CLAWS_RAISED);
    scFieldScriptWait(20);
    scorpion->velocityY = toFIXED(8);
    scorpion->gravity   = toFIXED(9) / 10;
    fdActorSetSpeed(ACTOR_KING_SCORPION, 1.6);
    fdActorMoveToAndWaitById(ACTOR_KING_SCORPION, 232, 184);
    party->battleType = BATTLE_TYPE_NO_ESCAPE;
    fdScriptSetAfterBattleDestination(
        SCENE_YAMPI_DESERT_SCORPION_PIT,
        YAMPI_DESERT_SCORPION_PIT_AFTER_KING_SCORPION_BATTLE);
    fdRequestBattleFromEncounterTable(
        ENCOUNTER_ZONE_SCRIPTED_YAMPI_DESERT_ALHAFRA, 0);
}

// Clears the scorpion's sand ripple and runs the entered room's setup; the sand
// pass has none.
Sint32 scInit(void)
{
    Sint16 scene;

    scYampiDesertClearRaisedCue();
    YampiDesertSandRipple = 0;
    scene                 = MainRoutineStateWork.next;
    if (scene == SCENE_YAMPI_DESERT_ENTRANCE)
        scYampiDesertSetUpEntrance();
    else if (scene == SCENE_YAMPI_DESERT_SPRING)
        scYampiDesertSetUpSpring();
    else if (scene == SCENE_YAMPI_DESERT_BLITZ)
        scYampiDesertSetUpBlitz();
    else if (scene == SCENE_YAMPI_DESERT_PSYNERGY_STONE)
        scYampiDesertSetUpPsynergyStone();
    else if (scene == SCENE_YAMPI_DESERT_KING_SCORPION)
        scYampiDesertSetUpKingScorpion();
    else if (scene == SCENE_YAMPI_DESERT_PUDDLES)
        scYampiDesertSetUpPuddles();
    else if (scene == SCENE_YAMPI_DESERT_SAND_SLIDES)
        scYampiDesertSetUpSandSlides();
    else if (scene == SCENE_YAMPI_DESERT_SOUTH_EXIT)
        scYampiDesertSetUpSouthExit();
    else if (scene == SCENE_YAMPI_DESERT_SCORPION_PIT)
        scYampiDesertSetUpScorpionPit();
    else if (scene == SCENE_YAMPI_DESERT_SPRING_CAVE)
        scYampiDesertSetUpSpringCave();
    else if (scene == SCENE_YAMPI_DESERT_CAVERN)
        scYampiDesertSetUpCavern();
    return 0;
}

Sint32 scPrepareMap(void)
{
    return 0;
}

// Sets up the entrance: its stakes, and the way in it was entered by.
void scYampiDesertSetUpEntrance(void)
{
    scYampiDesertPlaceStakes(YampiDesertEntranceStakes);
    fdEffectStartBlankOverlay(0);
    if (MainRoutineStateWork.entrance == YAMPI_DESERT_ENTRANCE_WORLD_MAP)
    {
        slGameFlagSet(FLAG_YAMPI_DESERT_ENTERED_BY_ENTRANCE);
        slGameFlagClear(FLAG_YAMPI_DESERT_ENTERED_BY_SAND_SLIDES);
        slGameFlagClear(FLAG_YAMPI_DESERT_ENTERED_BY_SOUTH_EXIT);
    }
}

// The travelers are gone once the Madrans have reached Alhafra
// (FLAG_ALHAFRA_MADRANS_ARRIVED); once met (FLAG_YAMPI_DESERT_TRAVELERS_MET)
// they stand about the spring.
void scYampiDesertSetUpSpring(void)
{
    Sint32 northNorthwest;
    Sint32 northNortheast;

    if (slGameFlagGet(FLAG_ALHAFRA_MADRANS_ARRIVED))
    {
        fdActorSetPos(ACTOR_TRAVELER_FOLLOWING_THE_PIRATES, 0, 0);
        fdActorSetPos(ACTOR_TRAVELER_SEEKING_EVIDENCE, 0, 0);
        fdActorSetPos(ACTOR_DIZZY_TRAVELER, 0, 0);
        fdActorSetPos(ACTOR_PARCHED_TRAVELER, 0, 0);
        fdActorSetPos(ACTOR_TRAVELER_WHO_WOULD_TURN_BACK, 0, 0);
        fdActorSetPos(ACTOR_ELDER, 0, 0);
        fdActorSetPos(ACTOR_MAYOR, 0, 0);
    }
    else if (slGameFlagGet(FLAG_YAMPI_DESERT_TRAVELERS_MET))
    {
        northNorthwest = FACING_NORTH_NORTHWEST;
        scYampiDesertSetPosAndFacing(ACTOR_TRAVELER_FOLLOWING_THE_PIRATES,
                                     toFIXED(520),
                                     toFIXED(242),
                                     northNorthwest);
        scYampiDesertSetPosAndFacing(ACTOR_TRAVELER_SEEKING_EVIDENCE,
                                     toFIXED(533),
                                     toFIXED(271),
                                     FACING_WEST);
        scYampiDesertSetPosAndFacing(ACTOR_DIZZY_TRAVELER,
                                     toFIXED(435),
                                     toFIXED(232),
                                     FACING_SOUTH_SOUTHEAST);
        scYampiDesertSetPosAndFacing(ACTOR_PARCHED_TRAVELER,
                                     toFIXED(467),
                                     toFIXED(248),
                                     FACING_SOUTH_SOUTHWEST);
        northNortheast = FACING_NORTH_NORTHEAST;
        scYampiDesertSetPosAndFacing(ACTOR_TRAVELER_WHO_WOULD_TURN_BACK,
                                     toFIXED(462),
                                     toFIXED(340),
                                     northNortheast);
        scYampiDesertSetPosAndFacing(
            ACTOR_ELDER, toFIXED(482), toFIXED(340), northNortheast);
        scYampiDesertSetPosAndFacing(
            ACTOR_MAYOR, toFIXED(489), toFIXED(320), northNorthwest);
    }
    if (slGameFlagGet(FLAG_YAMPI_DESERT_LADDER_DUG_UP))
        scYampiDesertOpenLadderPit();
    slSetEvent(scYampiDesertCheckUpperLevel, EVENT_PASS_TICK);
}

// Keeps two of Blitz's room's stakes drawn as the leader is.
void scYampiDesertLayerStakesWithLeader(void)
{
    Sint32 priority =
        ((FIELD_SPR *)fdActorGetById(MainRoutineStateWork.leaderActorId)
             ->sprite)
            ->priority;

    fdActorSetSpritePriority(STAKE(5), priority);
    fdActorSetSpritePriority(STAKE(6), priority);
}

// Sets up Blitz's room: its stakes and the events that layer them.
void scYampiDesertSetUpBlitz(void)
{
    scYampiDesertPlaceStakes(YampiDesertBlitzStakes);
    if (slGameFlagGet(FLAG_YAMPI_DESERT_ON_STAKE_TOPS))
    {
        scYampiDesertStepOntoStakeTops();
        slSynch(10);
    }
    scFieldSetTickEvent(scYampiDesertCheckUpperLevel, EVENT_PASS_TICK);
    scFieldSetTickEvent(scYampiDesertLayerStakesWithLeader, EVENT_PASS_TICK);
}

// Sets up a stake that stands sunk to its top from the start: drawn underfoot
// and behind the party in its sunk wooden pose, with no shadow, and neither
// moving nor colliding.
void scYampiDesertSetStakeSunk(Sint32 id)
{
    fdActorGetById(id)->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;
    fdActorSetSpritePriority(id, 3);
    fdActorDisableById(id);
    fdActorSetAnimationById(id, 2);
}

// Sets up the Psynergy Stone's room: its stakes, the four that stand sunk in
// its north part from the start, and the King Scorpion until it has been
// stirred.
void scYampiDesertSetUpPsynergyStone(void)
{
    fdEffectStartBlankOverlay(0);
    if (MainRoutineStateWork.entrance == ENTRANCE_FROM_SOUTH_PART
        || MainRoutineStateWork.entrance
               == YAMPI_DESERT_PSYNERGY_STONE_YAMPI_DESERT_KING_SCORPION)
    {
        if (fdScriptGetFlag(FLAG_YAMPI_DESERT_SCORPION_STIRRED))
            fdActorSetPos(ACTOR_PSYNERGY_STONE_ROOM_KING_SCORPION, 0, 0);
        else
            scYampiDesertSetUpPsynergyStoneScorpion();
    }
    scYampiDesertPlaceStakes(YampiDesertPsynergyStoneStakes);
    if (fdScriptGetFlag(FLAG_YAMPI_DESERT_ON_STAKE_TOPS))
    {
        scYampiDesertStepOntoStakeTops();
        slSynch(10);
    }
    scYampiDesertSetStakeSunk(STAKE(4));
    scYampiDesertSetStakeSunk(STAKE(5));
    scYampiDesertSetStakeSunk(STAKE(6));
    scYampiDesertSetStakeSunk(STAKE(7));
    if (MainRoutineStateWork.entrance
            == YAMPI_DESERT_PSYNERGY_STONE_YAMPI_DESERT_BLITZ
        || MainRoutineStateWork.entrance == ENTRANCE_FROM_NORTH_PART)
        slSetEvent(scYampiDesertCheckUpperLevelFromLower, EVENT_PASS_TICK);
}

// Sets up the King Scorpion's room: its stakes; in the south part, the King
// Scorpion once stirred from the Psynergy Stone's room; in the north, the ten
// stakes of the trap, and the scorpion until it is beaten, or the hole it
// leaves in the ring of rocks, which shows sand once the geyser is dug.
void scYampiDesertSetUpKingScorpion(void)
{
    fdEffectStartBlankOverlay(0);
    scYampiDesertPlaceStakes(YampiDesertKingScorpionStakes);
    scYampiDesertSetStakeSunk(STAKE(3));
    scYampiDesertSetStakeSunk(STAKE(4));
    scYampiDesertSetStakeSunk(STAKE(5));
    scYampiDesertSetStakeSunk(STAKE(6));
    scYampiDesertSetStakeSunk(STAKE(7));
    scYampiDesertSetStakeSunk(STAKE(8));
    scYampiDesertSetStakeSunk(STAKE(9));
    scYampiDesertSetStakeSunk(STAKE(10));
    scYampiDesertSetStakeSunk(STAKE(11));
    scYampiDesertSetStakeSunk(STAKE(12));
    if (MainRoutineStateWork.entrance
            == YAMPI_DESERT_KING_SCORPION_YAMPI_DESERT_PSYNERGY_STONE
        || MainRoutineStateWork.entrance == ENTRANCE_FROM_NORTH_PART)
    {
        if (slGameFlagGet(FLAG_YAMPI_DESERT_SCORPION_STIRRED)
            && !slGameFlagGet(FLAG_YAMPI_DESERT_SCORPION_STIRRED_AGAIN))
            scYampiDesertSetUpKingScorpionRoomScorpion();
    }
    else
    {
        fdActorSetPos(STAKE(3), 200, 248);
        fdActorSetPos(STAKE(4), 168, 280);
        fdActorSetPos(STAKE(5), 152, 344);
        fdActorSetPos(STAKE(6), 184, 360);
        fdActorSetPos(STAKE(7), 328, 264);
        fdActorSetPos(STAKE(8), 296, 296);
        fdActorSetPos(STAKE(9), 344, 312);
        fdActorSetPos(STAKE(10), 312, 360);
        fdActorSetPos(STAKE(11), 280, 376);
        fdActorSetPos(STAKE(12), 328, 392);
        // The ring of rocks at metatile (13, 9) keeps the hole the King
        // Scorpion's Scoop left, on the middle layer, whose cells the room's
        // map keeps 64 columns east; once the geyser is dug, it shows sand.
        if (slGameFlagGet(FLAG_KING_SCORPION_BEATEN))
        {
            if (slGameFlagGet(FLAG_YAMPI_DESERT_ROCK_PIT_DUG_UP))
            {
                fdMapGridCopyMetatileTilesIndicesRect(68, 77, 13, 9, 3, 3);
                fdMapGridCopyMetatileAttributes(68, 77, 3, 3, 13, 9);
            }
            else
            {
                fdMapGridCopyMetatileTilesIndicesRect(74, 71, 77, 9, 3, 3);
                fdMapGridCopyMetatileAttributes(74, 71, 3, 3, 13, 9);
            }
            fdMapGridCopyMetatileAttributes(63, 77, 3, 3, 13, 73);
        }
        else if (slGameFlagGet(FLAG_YAMPI_DESERT_SCORPION_STIRRED_AGAIN))
        {
            scYampiDesertSetUpTrappedScorpion();
        }
    }
}

// Sets up the puddles room, north of the spring: its 315 coins stay hidden
// until dug up.
void scYampiDesertSetUpPuddles(void)
{
    fdEffectStartBlankOverlay(0);
    if (slGameFlagGet(FLAG_YAMPI_DESERT_COINS_PUDDLE_DUG_UP) == 0)
        fdActorSetWideSprite(ACTOR_HIDDEN_TREASURE, TREASURE_SPOT_PUT_AWAY);
}

// Sets up the sand slides: its rope, sign and flowing sand, and the way in it
// was entered by. Entered from the Yampi Desert Cave, it sends Retreat to the
// World Map door the party last came in by (not in the Japanese edition).
void scYampiDesertSetUpSandSlides(void)
{
    ACTOR *actor = fdActorGetById(ACTOR_HIDDEN_TREASURE);

    // The flowing sand's sound: SE_KIRIN's hiss, looping, which rain starts
    // with too.
    fdQueueMusic(SE_KIRIN);
    fdRopeInit();
    scYampiDesertPlaceRope(
        0, FLAG_YAMPI_DESERT_ROPE_TIED, ACTOR_ROPE_POST, ACTOR_ROPE_OTHER_POST);
    if (actor != NULL)
        fdActorSetPos(ACTOR_HIDDEN_TREASURE, 0, 0);
    actor         = fdActorGetById(ACTOR_SIGN);
    actor->scaleX = toFIXED(7) / 10;
    actor->scaleY = toFIXED(7) / 10;
    actor->radius = 8;
    scYampiDesertSetUpSandSlidesBlocks();
    slSetEvent(scYampiDesertUpdateSandFlow, EVENT_PASS_TICK);
    if (MainRoutineStateWork.entrance == YAMPI_DESERT_SAND_SLIDES_WORLD_MAP)
    {
        slGameFlagClear(FLAG_YAMPI_DESERT_ENTERED_BY_ENTRANCE);
        slGameFlagSet(FLAG_YAMPI_DESERT_ENTERED_BY_SAND_SLIDES);
        slGameFlagClear(FLAG_YAMPI_DESERT_ENTERED_BY_SOUTH_EXIT);
    }
#if YAMPI_SAND_SLIDES_RETREAT_TO_LAST_DOOR
    else if (MainRoutineStateWork.entrance
             == YAMPI_DESERT_SAND_SLIDES_YAMPI_DESERT_CAVE_ENTRANCE)
    {
        if (slGameFlagGet(FLAG_YAMPI_DESERT_ENTERED_BY_ENTRANCE))
        {
            MainRoutineStateWork.retreatScene = SCENE_YAMPI_DESERT_ENTRANCE;
            MainRoutineStateWork.retreatEntrance =
                YAMPI_DESERT_ENTRANCE_WORLD_MAP;
        }
        else if (slGameFlagGet(FLAG_YAMPI_DESERT_ENTERED_BY_SAND_SLIDES))
        {
            MainRoutineStateWork.retreatScene = SCENE_YAMPI_DESERT_SAND_SLIDES;
            MainRoutineStateWork.retreatEntrance =
                YAMPI_DESERT_SAND_SLIDES_WORLD_MAP;
        }
        else if (slGameFlagGet(FLAG_YAMPI_DESERT_ENTERED_BY_SOUTH_EXIT))
        {
            MainRoutineStateWork.retreatScene = SCENE_YAMPI_DESERT_SOUTH_EXIT;
            MainRoutineStateWork.retreatEntrance =
                YAMPI_DESERT_SOUTH_EXIT_WORLD_MAP;
        }
    }
#endif
}

// Sets up the south exit, with its hidden Psynergy Stone, and the way in it was
// entered by.
void scYampiDesertSetUpSouthExit(void)
{
    if (fdActorGetById(ACTOR_HIDDEN_TREASURE) != 0)
        fdActorSetPos(ACTOR_HIDDEN_TREASURE, 0, 0);
    if (MainRoutineStateWork.entrance == YAMPI_DESERT_SOUTH_EXIT_WORLD_MAP)
    {
        slGameFlagClear(FLAG_YAMPI_DESERT_ENTERED_BY_ENTRANCE);
        slGameFlagClear(FLAG_YAMPI_DESERT_ENTERED_BY_SAND_SLIDES);
        slGameFlagSet(FLAG_YAMPI_DESERT_ENTERED_BY_SOUTH_EXIT);
    }
}

// The geyser Scoop opens in the scorpion pit: it rises and falls on its timer,
// carrying the platform at its top, as Gondowan Cliffs' geysers do.
typedef struct GEYSER
{
    Sint16 id;             // its actor; 0 for a free entry
    Sint16 timer;          // ticks into its period
    Sint16 height;         // pixels it has risen
    Sint16 period;         // ticks in one rise and fall
    Sint16 riseAt;         // the timer it starts to rise at
    Sint16 fallAt;         // the timer it starts to fall at
    Sint16 max;            // pixels it rises to
    Sint16 min;            // pixels it falls to
    Sint16 unreadSetToOne; // set to 1 by scGeyserAdd and never read
    Sint16 step;           // pixels a tick: 4 rising, -8 falling, 0 at rest
    Sint16 unreadCleared;  // cleared by scGeyserAdd and never read
    Sint16 phase;          // the platform's bob, 1/65536 turns
    ACTOR *rider;          // the platform at its top, which the leader rides
} GEYSER;

// The geysers' state, kept in the inventory snapshot's spare room.
typedef struct GEYSER_WORK
{
    Sint16 entry;        // The VRAM cache entry holding the column's tiles.
    Sint16 firstTerrain; // The terrain id and collision slot of the first
                         // entry.
    GEYSER entries[GEYSER_ENTRIES];
    void  *block;        // The OAM words btGeyserDraw queues: GEYSER_SPRITES
                         // sprites of three words.
} GEYSER_WORK;

void    scGeyserStart(Sint32 unused, Sint32 firstTerrain);
GEYSER *scGeyserAdd(
    Sint32 slot, Sint32 id, Sint32 timer, Sint32 minHeight, Sint32 maxHeight);

// Sets up the scorpion pit: dropped in, the King Scorpion's battle; back from
// it, the Scoop Gem; and the geyser between the four rocks once dug.
void scYampiDesertSetUpScorpionPit(void)
{
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_LEADER);
    slGameFlagSet(FLAG_RETREAT_BLOCKED);
    if (MainRoutineStateWork.entrance
            == YAMPI_DESERT_SCORPION_PIT_YAMPI_DESERT_KING_SCORPION
        && !slGameFlagGet(FLAG_KING_SCORPION_BEATEN))
    {
        scYampiDesertLandAndFightKingScorpion();
    }
    else
    {
        if (MainRoutineStateWork.entrance
                == YAMPI_DESERT_SCORPION_PIT_AFTER_KING_SCORPION_BATTLE
            && !slGameFlagGet(FLAG_KING_SCORPION_BEATEN))
            scYampiDesertDropScoopGem();
    }
    if (slGameFlagGet(FLAG_YAMPI_DESERT_ROCK_PIT_DUG_UP))
    {
        fdMapGridCopyMetatileTilesIndicesRect(35, 39, 13, 11, 3, 3);
        fdActorSetPos(ACTOR_GEYSER, 232, 200);
    }
    scGeyserStart(0, GEYSER_FIRST_TERRAIN);
    scGeyserAdd(0, ACTOR_GEYSER, 0, 0, GEYSER_MAX_HEIGHT);
    slSynch(10);
}

// Sets up the cave under the spring: it opens through a window transition.
void scYampiDesertSetUpSpringCave(void)
{
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
}

// Sets up the cavern: its stake and its flowing sand.
void scYampiDesertSetUpCavern(void)
{
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
    // The flowing sand's looping hiss, as in the sand slides.
    fdQueueMusic(SE_KIRIN);
    scYampiDesertPlaceStakes(YampiDesertCavernStakes);
    scYampiDesertSetUpCavernBlocks();
    scFieldSetTickEvent(scYampiDesertUpdateSandFlow, EVENT_PASS_TICK);
}

// Places each stake of a room's list, sunk if Pound has sunk it.
void scYampiDesertPlaceStakes(const void *script)
{
    const Uint16 *entry;

    if (*(const Uint16 *)script == ACTOR_LIST_END)
        return;
    for (entry = script; entry[0] != ACTOR_LIST_END; entry += 3)
    {
        Sint32 id              = entry[0];
        ACTOR *actor           = fdActorGetById(id);
        Sint32 kind            = (Sint16)entry[1];
        Sint32 flag            = (Sint16)entry[2];

        actor->collisionFlags &= ~ACTOR_SOLID;
        fdActorSetSpriteFlags(actor, 0);
        fdActorSetMetatileOpen(id, (Uint16)kind, (Uint16)flag, actor->layer);
    }
}

#undef WALK
#undef ARRIVE
#undef WALK_ON
#undef ARRIVE_OR

// The routines the desert shares with other scenes: Pound sinking a stake, a
// stake's metatile as its flag leaves it, and the geysers.
#include "shared/pound_sink_target.c"
#include "shared/actor_set_metatile_open.c"
#include "shared/geyser_update.c"
#include "shared/geyser_draw.c"
#include "shared/geyser_start.c"

// Makes actor id the geyser of entry slot, rising from minHeight to maxHeight
// pixels every six seconds, starting timer ticks into its round, with an unseen
// platform at its top for the leader.
GEYSER *scGeyserAdd(
    Sint32 slot, Sint32 id, Sint32 timer, Sint32 minHeight, Sint32 maxHeight)
{
    GEYSER_WORK *state = GEYSER_STATE;
    GEYSER      *entry = &state->entries[slot];
    ACTOR       *actor = fdActorGetById(id);
    ACTOR       *rider;

    // DEAD: the actor looked up again and dropped; the ROM keeps the call.
    fdActorGetById(id);
    fdActorSetSpriteFlags(actor, 0);
    if (!slGameFlagGet(FLAG_KEEP_PARTY_POSITION))
    {
        if (maxHeight < minHeight)
        {
            Sint32 swap = minHeight;

            minHeight   = maxHeight;
            maxHeight   = swap;
        }
        entry->id              = id;
        entry->height          = 0;
        entry->timer           = timer;
        entry->period          = GEYSER_PERIOD_TICKS;
        entry->max             = maxHeight;
        entry->riseAt          = GEYSER_RISE_TICK;
        entry->fallAt          = GEYSER_FALL_TICK;
        entry->min             = minHeight;
        entry->unreadSetToOne  = 1;
        actor->motionFlags     = 0;
        actor->collisionFlags  = ACTOR_NOT_TARGETED;
        entry->step            = 0;
        entry->phase           = 0;
        entry->unreadCleared   = 0;
        actor->priorityFlags  |= ACTOR_PRIORITY_UNDERFOOT;
    }
    rider = slImportActorCreate(ACTOR_CREATE_KIND(ACTOR_CREATE_NO_SPRITE),
                                actor->x.fixed,
                                actor->y.fixed,
                                actor->z.fixed);
    rider->collisionFlags  = 0;
    rider->motionFlags     = 0;
    rider->priorityFlags  |= ACTOR_PRIORITY_PLATFORM;
    entry->rider           = rider;
    return entry;
}

// clang-format off
// A field effect's actor that lasts a short, a medium or a long while, then goes back to the origin
// and frees itself (FieldEffectDurationScripts).

// Where the King Scorpion's cloud of dust rises: x and z in pixels.
Uint16 YampiDesertSandCloudPoints[SAND_CLOUD_POINTS * 2] ALIGNED(4) = {
    224, 152, 232, 152, 240, 152,
    216, 160, 224, 160, 232, 160, 240, 160, 248, 160,
    216, 168, 224, 168, 232, 168, 240, 168, 248, 168,
    216, 176, 248, 176,
};

// A puff of the flowing sand's dust, which frees itself after a while.
Uint32 YampiDesertFlowDust[] = {
    SC_WAIT(25),
    SC_SET(SW_HOOK, 0),
    SC_POSITION_ORIGIN,
    SC_WAIT(1),
    SC_RELEASE,
};
// clang-format on

void                    scYampiDesertFightBlitz(void);
void                    scYampiDesertTalkToTraveler(void);
void                    scYampiDesertTalkToElderAboutWay(void);
void                    scYampiDesertStepOntoStakeTops(void);
void                    scYampiDesertHidePsynergyStone(void);
void                    scYampiDesertHideBlocks(void);

LATE_DATA const Sint32 *FieldEffectDurationScripts[] = {
    FieldEffectShortScript,
    FieldEffectMediumScript,
    FieldEffectLongScript,
};

// clang-format off
// The two travelers resting at the spring look about them in turn.
LATE_DATA Uint32 YampiDesertTravelerLooksAround[] = {
    SC_SET(SW_FACING, FACING_NORTH_NORTHWEST),
    SC_WAIT(80),
    SC_SET(SW_FACING, FACING_EAST),
    SC_WAIT(80),
    SC_SET(SW_FACING, FACING_NORTH_NORTHEAST),
    SC_WAIT(20),
    SC_SET(SW_FACING, FACING_EAST),
    SC_WAIT(40),
    SC_LOOP(SC_FOREVER, SC_TOP),
};

// As YampiDesertTravelerLooksAround, for the other traveler, out of step with the first.
LATE_DATA Uint32 YampiDesertOtherTravelerLooksAround[] = {
    SC_SET(SW_FACING, FACING_NORTH_NORTHEAST),
    SC_WAIT(20),
    SC_SET(SW_FACING, FACING_EAST),
    SC_WAIT(40),
    SC_SET(SW_FACING, FACING_NORTH_NORTHWEST),
    SC_WAIT(80),
    SC_SET(SW_FACING, FACING_EAST),
    SC_WAIT(80),
    SC_LOOP(SC_FOREVER, SC_TOP),
};

// The mayor runs ahead to the travelers, and the others follow.
LATE_DATA Uint32 YampiDesertMayorRunsAhead[] = {
    SC_ANIMATION(ANIM_WALK),
    SC_MOVE(248, 0, 248),
    SC_SYNC,
    SC_MOVE(248, 0, 280),
    SC_SYNC,
    SC_MOVE(264, 0, 400),
    SC_SYNC,
    SC_ANIMATION(ANIM_STAND),
    SC_END,
};

// As YampiDesertMayorRunsAhead, for the travelers who follow.
LATE_DATA Uint32 YampiDesertTravelersFollow[] = {
    SC_ANIMATION(ANIM_WALK),
    SC_MOVE(240, 0, 280),
    SC_SYNC,
    SC_MOVE(264, 0, 400),
    SC_SYNC,
    SC_ANIMATION(ANIM_STAND),
    SC_END,
};

// As YampiDesertMayorRunsAhead, for the last travelers, from further back.
LATE_DATA Uint32 YampiDesertLastTravelersFollow[] = {
    SC_ANIMATION(ANIM_WALK),
    SC_MOVE(216, 0, 232),
    SC_SYNC,
    SC_MOVE(240, 0, 280),
    SC_SYNC,
    SC_MOVE(264, 0, 400),
    SC_SYNC,
    SC_ANIMATION(ANIM_STAND),
    SC_END,
};

// Each room's stakes, as STAKE_ROW lists them.
LATE_DATA Uint16 YampiDesertEntranceStakes[] = {
    STAKE_ROW(0), STAKE_ROW(1), STAKE_ROW(2), STAKE_ROW(3),
    STAKE_ROW(4), STAKE_ROW(5), ACTOR_LIST_END,
};

// Blitz's room's stakes.
LATE_DATA Uint16 YampiDesertBlitzStakes[] = {
    STAKE_ROW(0), STAKE_ROW(1), STAKE_ROW(2), STAKE_ROW(3),
    STAKE_ROW(4), STAKE_ROW(5), STAKE_ROW(6), STAKE_ROW(7),
    STAKE_ROW(8), STAKE_ROW(9), STAKE_ROW(10), ACTOR_LIST_END,
};

// The Psynergy Stone's room's stakes.
LATE_DATA Uint16 YampiDesertPsynergyStoneStakes[] = {
    STAKE_ROW(0), STAKE_ROW(1), STAKE_ROW(2), STAKE_ROW(3), ACTOR_LIST_END,
};

// The King Scorpion's room's stakes.
LATE_DATA Uint16 YampiDesertKingScorpionStakes[] = {
    STAKE_ROW(0), STAKE_ROW(1), STAKE_ROW(2), ACTOR_LIST_END,
};

// The cavern's stake.
LATE_DATA ALIGNED(4) Uint16 YampiDesertCavernStakes[] = {
    STAKE_ROW(0), ACTOR_LIST_END,
};

// The cue the scorpions raise for the scene to run, or 0.
LATE_DATA Sint32 YampiDesertRaisedCue = 0;

// The sand ripple that follows the room's King Scorpion under the sand.
LATE_DATA ACTOR *YampiDesertSandRipple = NULL;

#define SCENE_ENTRANCES_SECTION LATE_DATA
#include "shared/scene_entrances_default.c"

// Where the party arrives in the cave under the spring.
LATE_DATA SCENE_ENTRANCE YampiDesertSpringCaveEntrances[] = {
    {YAMPI_DESERT_SPRING_CAVE_YAMPI_DESERT_SPRING_NORTH, CONDITION_ALWAYS,
     408, 0, 480, FACING_NORTH, 0, 288, 376, 528, 536, 0},
    {SPRING_CAVE_FROM_LOWER_CAVE, CONDITION_ALWAYS,
     408, 0, 456, FACING_SOUTH, 0, 288, 376, 528, 536, 0},
    {YAMPI_DESERT_SPRING_CAVE_YAMPI_DESERT_SPRING_SOUTH, CONDITION_ALWAYS,
     120, 0, 424, FACING_SOUTH, 0, 0, 16, 448, 496, 0},
    {SPRING_CAVE_FROM_CHAMBER, CONDITION_ALWAYS, 376, 0, 88, FACING_SOUTH, 0, 0, 16, 448, 496, 0},
    {SCENE_TABLE_END},
};

// The way out of the scorpion's pit: the geyser's top, which carries the party up.
LATE_DATA SCENE_REGION YampiDesertScorpionPitExitRegions[] ALIGNED(4) = {
    {216, 44, 184, 248, 76, 216, CONDITION_ALWAYS,
     YAMPI_DESERT_SCORPION_PIT_YAMPI_DESERT_KING_SCORPION},
    {SCENE_TABLE_END},
};

// The two ways up out of the cave under the spring: to the spring and to the small chamber.
LATE_DATA SCENE_REGION YampiDesertSpringCaveExitRegions[] = {
    {112, 24, 416, 128, 40, 432, CONDITION_ALWAYS,
     YAMPI_DESERT_SPRING_CAVE_YAMPI_DESERT_SPRING_SOUTH},
    {368, 24, 80, 384, 40, 96, CONDITION_ALWAYS, SPRING_CAVE_TO_CHAMBER},
    {SCENE_TABLE_END},
};

LATE_DATA Uint32 SceneExits[] = {
    SCENE_EXITS(YampiDesertEntrance),
    SCENE_EXIT(YAMPI_DESERT_ENTRANCE_WORLD_MAP, WorldMap, WORLD_MAP_YAMPI_DESERT_ENTRANCE),
    SCENE_EXIT(YAMPI_DESERT_ENTRANCE_YAMPI_DESERT_SPRING,
               YampiDesertSpring,
               YAMPI_DESERT_SPRING_YAMPI_DESERT_ENTRANCE),
    SCENE_EXITS(YampiDesertSpring),
    SCENE_EXIT(YAMPI_DESERT_SPRING_YAMPI_DESERT_ENTRANCE,
               YampiDesertEntrance,
               YAMPI_DESERT_ENTRANCE_YAMPI_DESERT_SPRING),
    SCENE_EXIT(YAMPI_DESERT_SPRING_YAMPI_DESERT_PUDDLES,
               YampiDesertPuddles,
               YAMPI_DESERT_PUDDLES_YAMPI_DESERT_SPRING),
    SCENE_EXIT(YAMPI_DESERT_SPRING_YAMPI_DESERT_SPRING_CAVE_NORTH,
               YampiDesertSpringCave,
               YAMPI_DESERT_SPRING_CAVE_YAMPI_DESERT_SPRING_NORTH),
    SCENE_EXIT(YAMPI_DESERT_SPRING_YAMPI_DESERT_BLITZ,
               YampiDesertBlitz,
               YAMPI_DESERT_BLITZ_YAMPI_DESERT_SPRING),
    SCENE_EXIT(YAMPI_DESERT_SPRING_YAMPI_DESERT_SPRING_CAVE_SOUTH,
               YampiDesertSpringCave,
               YAMPI_DESERT_SPRING_CAVE_YAMPI_DESERT_SPRING_SOUTH),
    SCENE_EXITS(YampiDesertBlitz),
    SCENE_EXIT(YAMPI_DESERT_BLITZ_YAMPI_DESERT_SPRING,
               YampiDesertSpring,
               YAMPI_DESERT_SPRING_YAMPI_DESERT_BLITZ),
    SCENE_EXIT(YAMPI_DESERT_BLITZ_YAMPI_DESERT_PSYNERGY_STONE,
               YampiDesertPsynergyStone,
               YAMPI_DESERT_PSYNERGY_STONE_YAMPI_DESERT_BLITZ),
    SCENE_EXITS(YampiDesertPsynergyStone),
    SCENE_EXIT(YAMPI_DESERT_PSYNERGY_STONE_YAMPI_DESERT_BLITZ,
               YampiDesertBlitz,
               YAMPI_DESERT_BLITZ_YAMPI_DESERT_PSYNERGY_STONE),
    SCENE_EXIT(EXIT_TO_NORTH_PART, YampiDesertPsynergyStone, ENTRANCE_FROM_SOUTH_PART),
    SCENE_EXIT(EXIT_TO_SOUTH_PART, YampiDesertPsynergyStone, ENTRANCE_FROM_NORTH_PART),
    SCENE_EXIT(YAMPI_DESERT_PSYNERGY_STONE_YAMPI_DESERT_KING_SCORPION,
               YampiDesertKingScorpion,
               YAMPI_DESERT_KING_SCORPION_YAMPI_DESERT_PSYNERGY_STONE),
    SCENE_EXITS(YampiDesertKingScorpion),
    SCENE_EXIT(YAMPI_DESERT_KING_SCORPION_YAMPI_DESERT_PSYNERGY_STONE,
               YampiDesertPsynergyStone,
               YAMPI_DESERT_PSYNERGY_STONE_YAMPI_DESERT_KING_SCORPION),
    SCENE_EXIT(EXIT_TO_NORTH_PART, YampiDesertKingScorpion, ENTRANCE_FROM_SOUTH_PART),
    SCENE_EXIT(EXIT_TO_SOUTH_PART, YampiDesertKingScorpion, ENTRANCE_FROM_NORTH_PART),
    SCENE_EXIT(YAMPI_DESERT_KING_SCORPION_YAMPI_DESERT_SCORPION_PIT,
               YampiDesertScorpionPit,
               YAMPI_DESERT_SCORPION_PIT_YAMPI_DESERT_KING_SCORPION),
    SCENE_EXITS(YampiDesertPuddles),
    SCENE_EXIT(YAMPI_DESERT_PUDDLES_YAMPI_DESERT_SPRING,
               YampiDesertSpring,
               YAMPI_DESERT_SPRING_YAMPI_DESERT_PUDDLES),
    SCENE_EXIT(YAMPI_DESERT_PUDDLES_YAMPI_DESERT_CAVERN,
               YampiDesertCavern,
               YAMPI_DESERT_CAVERN_YAMPI_DESERT_PUDDLES),
    SCENE_EXITS(YampiDesertSandPass),
    SCENE_EXIT(YAMPI_DESERT_SAND_PASS_YAMPI_DESERT_CAVERN,
               YampiDesertCavern,
               YAMPI_DESERT_CAVERN_YAMPI_DESERT_SAND_PASS),
    SCENE_EXIT(YAMPI_DESERT_SAND_PASS_YAMPI_DESERT_SAND_SLIDES,
               YampiDesertSandSlides,
               YAMPI_DESERT_SAND_SLIDES_YAMPI_DESERT_SAND_PASS),
    SCENE_EXITS(YampiDesertSandSlides),
    SCENE_EXIT(YAMPI_DESERT_SAND_SLIDES_YAMPI_DESERT_SAND_PASS,
               YampiDesertSandPass,
               YAMPI_DESERT_SAND_PASS_YAMPI_DESERT_SAND_SLIDES),
    SCENE_EXIT(YAMPI_DESERT_SAND_SLIDES_WORLD_MAP,
               WorldMap,
               WORLD_MAP_YAMPI_DESERT_SAND_SLIDES),
    SCENE_EXIT(YAMPI_DESERT_SAND_SLIDES_YAMPI_DESERT_SOUTH_EXIT,
               YampiDesertSouthExit,
               YAMPI_DESERT_SOUTH_EXIT_YAMPI_DESERT_SAND_SLIDES),
    SCENE_EXIT(YAMPI_DESERT_SAND_SLIDES_YAMPI_DESERT_CAVE_ENTRANCE,
               YampiDesertCaveEntrance,
               YAMPI_DESERT_CAVE_ENTRANCE_YAMPI_DESERT_SAND_SLIDES),
    SCENE_EXITS(YampiDesertSouthExit),
    SCENE_EXIT(YAMPI_DESERT_SOUTH_EXIT_YAMPI_DESERT_SAND_SLIDES,
               YampiDesertSandSlides,
               YAMPI_DESERT_SAND_SLIDES_YAMPI_DESERT_SOUTH_EXIT),
    SCENE_EXIT(YAMPI_DESERT_SOUTH_EXIT_WORLD_MAP,
               WorldMap,
               WORLD_MAP_YAMPI_DESERT_SOUTH_EXIT),
    SCENE_EXITS(YampiDesertScorpionPit),
    SCENE_EXIT(YAMPI_DESERT_SCORPION_PIT_YAMPI_DESERT_KING_SCORPION,
               YampiDesertKingScorpion,
               YAMPI_DESERT_KING_SCORPION_YAMPI_DESERT_SCORPION_PIT),
    SCENE_EXITS(YampiDesertSpringCave),
    SCENE_EXIT(YAMPI_DESERT_SPRING_CAVE_YAMPI_DESERT_SPRING_NORTH,
               YampiDesertSpring,
               YAMPI_DESERT_SPRING_YAMPI_DESERT_SPRING_CAVE_NORTH),
    SCENE_EXIT(SPRING_CAVE_TO_LOWER_CAVE, YampiDesertSpringCave, SPRING_CAVE_FROM_CHAMBER),
    SCENE_EXIT(YAMPI_DESERT_SPRING_CAVE_YAMPI_DESERT_SPRING_SOUTH,
               YampiDesertSpring,
               YAMPI_DESERT_SPRING_YAMPI_DESERT_SPRING_CAVE_SOUTH),
    SCENE_EXIT(SPRING_CAVE_TO_CHAMBER, YampiDesertSpringCave, SPRING_CAVE_FROM_LOWER_CAVE),
    SCENE_EXITS(YampiDesertCavern),
    SCENE_EXIT(YAMPI_DESERT_CAVERN_YAMPI_DESERT_PUDDLES,
               YampiDesertPuddles,
               YAMPI_DESERT_PUDDLES_YAMPI_DESERT_CAVERN),
    SCENE_EXIT(YAMPI_DESERT_CAVERN_YAMPI_DESERT_SAND_PASS,
               YampiDesertSandPass,
               YAMPI_DESERT_SAND_PASS_YAMPI_DESERT_CAVERN),
    SCENE_EXITS_END,
};

// The actors of the rooms that place none.
LATE_DATA ACTOR_PLACE YampiDesertPlacements[] = {
    {SCENE_TABLE_END},
};

// The entrance's actors.
LATE_DATA ACTOR_PLACE YampiDesertEntranceActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    296, 0, 216, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    424, 0, 168, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    456, 0, 136, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    616, 0, 168, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    632, 0, 392, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    680, 0, 424, FACING_SOUTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

// The spring's room's actors before the party meets the travelers.
LATE_DATA ACTOR_PLACE YampiDesertSpringActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_MADRAN_SOLDIER, CONDITION_ALWAYS, (Sint32)YampiDesertTravelerLooksAround,
                    200, 0, 216, FACING_NORTH_NORTHEAST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_MADRAN_SOLDIER,
                    CONDITION_ALWAYS, (Sint32)YampiDesertOtherTravelerLooksAround,
                    216, 0, 200, FACING_NORTH_NORTHEAST,
                    TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_MAN_WITH_CURLY_HAIR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    152, 0, 200, FACING_SOUTH_SOUTHEAST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_RUFFIAN, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    162, 0, 232, FACING_EAST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_OLD_MAN_IN_GREY_ROBE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    212, 0, 246, FACING_EAST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_MADRAS_ELDER, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    230, 0, 248, FACING_EAST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_MADRAS_MAYOR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    234, 0, 230, FACING_EAST, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

// The spring's room's actors once the party has met the travelers.
LATE_DATA ACTOR_PLACE YampiDesertSpringActorPlacementsAfterMeeting[] = {
    ACTOR_PLACEMENT(SPRITE_MADRAN_SOLDIER, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    520, 0, 242, FACING_NORTH_NORTHWEST, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_MADRAN_SOLDIER, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    533, 0, 271, FACING_WEST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_MAN_WITH_CURLY_HAIR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    435, 0, 323, FACING_SOUTH_SOUTHEAST, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_RUFFIAN, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    467, 0, 248, FACING_SOUTH_SOUTHWEST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_OLD_MAN_IN_GREY_ROBE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    462, 0, 340, FACING_NORTH_NORTHEAST, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_MADRAS_ELDER, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    482, 0, 340, FACING_NORTH_NORTHEAST, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_MADRAS_MAYOR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    489, 0, 320, FACING_NORTH_NORTHWEST, TALK_FACING_PARTY_AND_BACK, 0),
    {SCENE_TABLE_END},
};

// Blitz's room's actors.
LATE_DATA ACTOR_PLACE YampiDesertBlitzActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    216, 0, 184, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    376, 0, 216, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    216, 0, 344, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    152, 0, 376, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    168, 0, 520, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    296, 0, 456, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    328, 0, 456, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    344, 0, 552, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    296, 0, 616, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    504, 0, 376, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    536, 0, 728, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_JUPITER_DJINNI, FLAG_DJINNI(DJINNI_BLITZ), MOVEMENT_TYPE_STAND,
                    504, 0, 568, FACING_SOUTH, TALK_FACING_PARTY, 0),
    {SCENE_TABLE_END},
};

// The Psynergy Stone's room's actors.
LATE_DATA ACTOR_PLACE YampiDesertPsynergyStoneActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    136, 0, 568, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    232, 0, 600, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    296, 0, 568, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    184, 0, 232, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    184, 0, 184, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    296, 0, 200, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    168, 0, 264, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    280, 0, 280, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_KING_SCORPION, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    232, 0, 200, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_SAND_RIPPLE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

// The King Scorpion's room's actors.
LATE_DATA ACTOR_PLACE YampiDesertKingScorpionActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    232, 0, 728, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    200, 0, 296, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    280, 0, 344, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    232, 0, 648, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    184, 0, 696, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    168, 0, 728, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    216, 0, 760, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    328, 0, 664, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    296, 0, 712, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    312, 0, 744, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    296, 0, 776, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    280, 0, 776, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_KING_SCORPION, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_SAND_RIPPLE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_BROWN_BOULDER, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

// The sand slides' actors.
LATE_DATA ACTOR_PLACE YampiDesertSandSlidesActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    408, 0, 360, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    360, 0, 360, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_SIGN, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    768, 0, 616, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_BLOCK, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    824, 0, 440, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_BLOCK, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    824, 0, 424, FACING_SOUTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

// The scorpion's pit's actors.
LATE_DATA ACTOR_PLACE YampiDesertScorpionPitActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_KING_SCORPION, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_MARKER, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

// The cavern's actors.
LATE_DATA ACTOR_PLACE YampiDesertCavernActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    520, 0, 152, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_BLOCK, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    488, 0, 184, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_BLOCK, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    504, 0, 184, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_BLOCK, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    520, 0, 184, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_BLOCK, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    520, 0, 200, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_BLOCK, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    536, 0, 216, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_BLOCK, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    584, 0, 264, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_BLOCK, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    776, 0, 264, FACING_SOUTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    {SCENE_TABLE_END},
};

// The cues of the rooms that have none.
LATE_DATA CUE YampiDesertCues[] = {
    {CUE_TABLE_END},
};

// The entrance's cues.
LATE_DATA CUE YampiDesertEntranceCues[] = {
    {CUE_EXIT,
     YAMPI_DESERT_ENTRANCE_WORLD_MAP, CONDITION_ALWAYS,
     YAMPI_DESERT_ENTRANCE_WORLD_MAP},
    {CUE_EXIT,
     YAMPI_DESERT_ENTRANCE_YAMPI_DESERT_SPRING, CONDITION_ALWAYS,
     YAMPI_DESERT_ENTRANCE_YAMPI_DESERT_SPRING},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     STAKE(0), FLAG_YAMPI_DESERT_STAKE_POUNDED(0),
     SCRIPT_REF(scYampiDesertPoundEntranceStake)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     STAKE(1), FLAG_YAMPI_DESERT_STAKE_POUNDED(1),
     SCRIPT_REF(scYampiDesertPoundEntranceStake)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     STAKE(2), FLAG_YAMPI_DESERT_STAKE_POUNDED(2),
     SCRIPT_REF(scYampiDesertPoundEntranceStake)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     STAKE(3), FLAG_YAMPI_DESERT_STAKE_POUNDED(3),
     SCRIPT_REF(scYampiDesertPoundEntranceStake)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     STAKE(4), FLAG_YAMPI_DESERT_STAKE_POUNDED(4),
     SCRIPT_REF(scYampiDesertPoundEntranceStake)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     STAKE(5), FLAG_YAMPI_DESERT_STAKE_POUNDED(5),
     SCRIPT_REF(scYampiDesertPoundEntranceStake)},
    {PSYNERGY_ANYWHERE(ABILITY_SAND, PSYNERGY_PHASE_AFTER_CAST),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scYampiDesertCastSand)},
    {PSYNERGY_ANYWHERE(ABILITY_SAND, PSYNERGY_PHASE_FADES),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scYampiDesertEndSand)},
    {CUE_TABLE_END},
};

// The spring's room's cues.
LATE_DATA CUE YampiDesertSpringCues[] = {
    {CUE_EXIT,
     YAMPI_DESERT_SPRING_YAMPI_DESERT_ENTRANCE, CONDITION_ALWAYS,
     YAMPI_DESERT_SPRING_YAMPI_DESERT_ENTRANCE},
    {CUE_EXIT,
     YAMPI_DESERT_SPRING_YAMPI_DESERT_PUDDLES, CONDITION_ALWAYS,
     YAMPI_DESERT_SPRING_YAMPI_DESERT_PUDDLES},
    {CUE_EXIT,
     YAMPI_DESERT_SPRING_YAMPI_DESERT_SPRING_CAVE_NORTH, CONDITION_ALWAYS,
     YAMPI_DESERT_SPRING_YAMPI_DESERT_SPRING_CAVE_NORTH},
    {CUE_EXIT,
     YAMPI_DESERT_SPRING_YAMPI_DESERT_BLITZ, CONDITION_ALWAYS,
     YAMPI_DESERT_SPRING_YAMPI_DESERT_BLITZ},
    {STEP_CUE_WALKING,
     METATILE_AROUND_LADDER_PUDDLE, CONDITION_ALWAYS,
     SCRIPT_REF(scYampiDesertClimbRevealedLadder)},
    {PSYNERGY_ANYWHERE(ABILITY_SAND, PSYNERGY_PHASE_AFTER_CAST),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scYampiDesertCastSand)},
    {PSYNERGY_ANYWHERE(ABILITY_SAND, PSYNERGY_PHASE_FADES),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scYampiDesertEndSand)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_SCOOP, PSYNERGY_PHASE_ACTS),
     METATILE_LADDER_PUDDLE, FLAG_YAMPI_DESERT_LADDER_DUG_UP,
     SCRIPT_REF(scYampiDesertScoopLadderPit)},
    {CUE_TALK,
     ACTOR_TRAVELER_FOLLOWING_THE_PIRATES, FLAG_YAMPI_DESERT_TRAVELERS_MET,
     SCRIPT_REF(scYampiDesertTalkToTraveler)},
    {CUE_TALK, ACTOR_TRAVELER_FOLLOWING_THE_PIRATES, CONDITION_ALWAYS, MSGNO(MsgAtLastWe)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_TRAVELER_FOLLOWING_THE_PIRATES, FLAG_YAMPI_DESERT_TRAVELERS_MET,
     MSGNO(MsgBriggsAndThe)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_TRAVELER_FOLLOWING_THE_PIRATES, CONDITION_ALWAYS,
     MSGNO(MsgOhNotAgain)},
    {CUE_TALK,
     ACTOR_TRAVELER_SEEKING_EVIDENCE, FLAG_YAMPI_DESERT_TRAVELERS_MET,
     MSGNO(MsgIfThatAccursed)},
    {CUE_TALK, ACTOR_TRAVELER_SEEKING_EVIDENCE, CONDITION_ALWAYS, MSGNO(MsgIWasCertain)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_TRAVELER_SEEKING_EVIDENCE, FLAG_YAMPI_DESERT_TRAVELERS_MET,
     MSGNO(MsgThatIsSo)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_TRAVELER_SEEKING_EVIDENCE, CONDITION_ALWAYS,
     MSGNO(MsgMyJobIs)},
    {CUE_TALK, ACTOR_DIZZY_TRAVELER, FLAG_YAMPI_DESERT_TRAVELERS_MET, MSGNO(MsgOooohThisDesert)},
    {CUE_TALK, ACTOR_DIZZY_TRAVELER, CONDITION_ALWAYS, MSGNO(MsgIMJust)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_DIZZY_TRAVELER, FLAG_YAMPI_DESERT_TRAVELERS_MET,
     MSGNO(MsgSureItS)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_DIZZY_TRAVELER, CONDITION_ALWAYS,
     MSGNO(MsgMaybeWeShould)},
    {CUE_TALK, ACTOR_PARCHED_TRAVELER, FLAG_YAMPI_DESERT_TRAVELERS_MET, MSGNO(MsgWaterMyThroat)},
    {CUE_TALK, ACTOR_PARCHED_TRAVELER, CONDITION_ALWAYS, MSGNO(MsgOhManThis)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_PARCHED_TRAVELER, FLAG_YAMPI_DESERT_TRAVELERS_MET,
     MSGNO(MsgThereSA)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_PARCHED_TRAVELER, CONDITION_ALWAYS,
     MSGNO(MsgIDonTWant)},
    {CUE_TALK,
     ACTOR_TRAVELER_WHO_WOULD_TURN_BACK, FLAG_YAMPI_DESERT_TRAVELERS_MET,
     SCRIPT_REF(scYampiDesertTalkToElderAboutWay)},
    {CUE_TALK, ACTOR_TRAVELER_WHO_WOULD_TURN_BACK, CONDITION_ALWAYS, MSGNO(MsgOseniaIsSo)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_TRAVELER_WHO_WOULD_TURN_BACK | CUE_SUBJECT_OWN_EFFECT, FLAG_YAMPI_DESERT_ELDER_INSISTED,
     SCRIPT_REF(scYampiDesertTalkToElderAboutWay)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_TRAVELER_WHO_WOULD_TURN_BACK, FLAG_YAMPI_DESERT_TRAVELERS_MET,
     MSGNO(MsgWeVeReached)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_TRAVELER_WHO_WOULD_TURN_BACK, CONDITION_ALWAYS,
     MSGNO(MsgHowMuchLonger)},
    {CUE_TALK, ACTOR_ELDER, FLAG_YAMPI_DESERT_TRAVELERS_MET, SCRIPT_REF(scYampiDesertTalkToElder)},
    {CUE_TALK, ACTOR_ELDER, CONDITION_ALWAYS, MSGNO(MsgMySonHas)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_ELDER | CUE_SUBJECT_OWN_EFFECT, FLAG_YAMPI_DESERT_ELDER_INSISTED,
     SCRIPT_REF(scYampiDesertTalkToElder)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_ELDER, FLAG_YAMPI_DESERT_TRAVELERS_MET,
     MSGNO(MsgMySonIs)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_ELDER, CONDITION_ALWAYS,
     MSGNO(MsgRegardlessOfWhat)},
    {CUE_TALK, ACTOR_MAYOR, FLAG_YAMPI_DESERT_TRAVELERS_MET, MSGNO(MsgFatherHowAm)},
    {CUE_TALK, ACTOR_MAYOR, CONDITION_ALWAYS, MSGNO(MsgIfWeRemain)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ),
     ACTOR_MAYOR, FLAG_YAMPI_DESERT_TRAVELERS_MET,
     MSGNO(MsgMyFatherS)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ), ACTOR_MAYOR, CONDITION_ALWAYS, MSGNO(MsgHoooICan)},
    {CUE_STEP,
     METATILE_LEDGE_OVER_SPRING, FLAG_YAMPI_DESERT_TRAVELERS_MET,
     SCRIPT_REF(scYampiDesertTravelersLookUp)},
    {CUE_TABLE_END},
};

// Blitz's room's cues.
LATE_DATA CUE YampiDesertBlitzCues[] = {
    {CUE_EXIT,
     YAMPI_DESERT_BLITZ_YAMPI_DESERT_SPRING, CONDITION_ALWAYS,
     YAMPI_DESERT_BLITZ_YAMPI_DESERT_SPRING},
    {CUE_EXIT,
     YAMPI_DESERT_BLITZ_YAMPI_DESERT_PSYNERGY_STONE, CONDITION_ALWAYS,
     YAMPI_DESERT_BLITZ_YAMPI_DESERT_PSYNERGY_STONE},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     STAKE(0), FLAG_YAMPI_DESERT_STAKE_POUNDED(0),
     SCRIPT_REF(scYampiDesertPoundBlitzStake)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     STAKE(1), FLAG_YAMPI_DESERT_STAKE_POUNDED(1),
     SCRIPT_REF(scYampiDesertPoundBlitzStake)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     STAKE(2), FLAG_YAMPI_DESERT_STAKE_POUNDED(2),
     SCRIPT_REF(scYampiDesertPoundBlitzStake)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     STAKE(3), FLAG_YAMPI_DESERT_STAKE_POUNDED(3),
     SCRIPT_REF(scYampiDesertPoundBlitzStake)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     STAKE(4), FLAG_YAMPI_DESERT_STAKE_POUNDED(4),
     SCRIPT_REF(scYampiDesertPoundBlitzStake)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     STAKE(5), FLAG_YAMPI_DESERT_STAKE_POUNDED(5),
     SCRIPT_REF(scYampiDesertPoundBlitzStake)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     STAKE(6), FLAG_YAMPI_DESERT_STAKE_POUNDED(6),
     SCRIPT_REF(scYampiDesertPoundBlitzStake)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     STAKE(7), FLAG_YAMPI_DESERT_STAKE_POUNDED(7),
     SCRIPT_REF(scYampiDesertPoundBlitzStake)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     STAKE(8), FLAG_YAMPI_DESERT_STAKE_POUNDED(8),
     SCRIPT_REF(scYampiDesertPoundBlitzStake)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     STAKE(9), FLAG_YAMPI_DESERT_STAKE_POUNDED(9),
     SCRIPT_REF(scYampiDesertPoundBlitzStake)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     STAKE(10), FLAG_YAMPI_DESERT_STAKE_POUNDED(10),
     SCRIPT_REF(scYampiDesertPoundBlitzStake)},
    {CUE_STEP,
     METATILE_ONTO_STAKE_TOPS, FLAG_YAMPI_DESERT_ON_STAKE_TOPS,
     SCRIPT_REF(scYampiDesertStepOntoStakeTops)},
    {CUE_STEP,
     METATILE_OFF_STAKE_TOPS, IF_FLAG_SET(FLAG_YAMPI_DESERT_ON_STAKE_TOPS),
     SCRIPT_REF(scYampiDesertStepOffStakeTops)},
    {PSYNERGY_ANYWHERE(ABILITY_SAND, PSYNERGY_PHASE_AFTER_CAST),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scYampiDesertCastSand)},
    {PSYNERGY_ANYWHERE(ABILITY_SAND, PSYNERGY_PHASE_FADES),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scYampiDesertEndSand)},
    {CUE_TALK, ACTOR_BLITZ, CONDITION_ALWAYS, SCRIPT_REF(scYampiDesertFightBlitz)},
    {CUE_TABLE_END},
};

// The Psynergy Stone's room's cues.
LATE_DATA CUE YampiDesertPsynergyStoneCues[] = {
    {CUE_EXIT,
     YAMPI_DESERT_PSYNERGY_STONE_YAMPI_DESERT_BLITZ, CONDITION_ALWAYS,
     YAMPI_DESERT_PSYNERGY_STONE_YAMPI_DESERT_BLITZ},
    {CUE_EXIT, EXIT_TO_NORTH_PART, CONDITION_ALWAYS, EXIT_TO_NORTH_PART},
    {CUE_EXIT, EXIT_TO_SOUTH_PART, CONDITION_ALWAYS, EXIT_TO_SOUTH_PART},
    {CUE_EXIT,
     YAMPI_DESERT_PSYNERGY_STONE_YAMPI_DESERT_KING_SCORPION, CONDITION_ALWAYS,
     YAMPI_DESERT_PSYNERGY_STONE_YAMPI_DESERT_KING_SCORPION},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     STAKE(0), FLAG_YAMPI_DESERT_STAKE_POUNDED(0),
     SCRIPT_REF(scYampiDesertPoundPsynergyStoneStake)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     STAKE(1), FLAG_YAMPI_DESERT_STAKE_POUNDED(1),
     SCRIPT_REF(scYampiDesertPoundPsynergyStoneStake)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     STAKE(2), FLAG_YAMPI_DESERT_STAKE_POUNDED(2),
     SCRIPT_REF(scYampiDesertPoundPsynergyStoneStake)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     STAKE(3), FLAG_YAMPI_DESERT_STAKE_POUNDED(3),
     SCRIPT_REF(scYampiDesertPoundPsynergyStoneStake)},
    {CUE_STEP,
     METATILE_ONTO_STAKE_TOPS, FLAG_YAMPI_DESERT_ON_STAKE_TOPS,
     SCRIPT_REF(scYampiDesertStepOntoStakeTops)},
    {CUE_STEP,
     METATILE_OFF_STAKE_TOPS, IF_FLAG_SET(FLAG_YAMPI_DESERT_ON_STAKE_TOPS),
     SCRIPT_REF(scYampiDesertStepOffStakeTops)},
    {PSYNERGY_ANYWHERE(ABILITY_SAND, PSYNERGY_PHASE_AFTER_CAST),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scYampiDesertCastSand)},
    {PSYNERGY_ANYWHERE(ABILITY_SAND, PSYNERGY_PHASE_FADES),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scYampiDesertEndSand)},
    {CUE_RAISED,
     RAISED_WATCH_SCORPION_STOP, CONDITION_ALWAYS,
     SCRIPT_REF(scYampiDesertWatchScorpionStop)},
    {CUE_RAISED, RAISED_STIR_SCORPION, CONDITION_ALWAYS, SCRIPT_REF(scYampiDesertStirScorpion)},
    {CUE_TABLE_END},
};

// The King Scorpion's room's cues.
LATE_DATA CUE YampiDesertKingScorpionCues[] = {
    {CUE_EXIT,
     YAMPI_DESERT_KING_SCORPION_YAMPI_DESERT_PSYNERGY_STONE, CONDITION_ALWAYS,
     YAMPI_DESERT_KING_SCORPION_YAMPI_DESERT_PSYNERGY_STONE},
    {CUE_EXIT, EXIT_TO_NORTH_PART, CONDITION_ALWAYS, EXIT_TO_NORTH_PART},
    {CUE_EXIT, EXIT_TO_SOUTH_PART, CONDITION_ALWAYS, EXIT_TO_SOUTH_PART},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     STAKE(0), FLAG_YAMPI_DESERT_STAKE_POUNDED(0),
     SCRIPT_REF(scYampiDesertPoundKingScorpionStake)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     STAKE(1), FLAG_YAMPI_DESERT_STAKE_POUNDED(1),
     SCRIPT_REF(scYampiDesertPoundKingScorpionStake)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     STAKE(2), FLAG_YAMPI_DESERT_STAKE_POUNDED(2),
     SCRIPT_REF(scYampiDesertPoundKingScorpionStake)},
    {PSYNERGY_ANYWHERE(ABILITY_SAND, PSYNERGY_PHASE_AFTER_CAST),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scYampiDesertCastSand)},
    {PSYNERGY_ANYWHERE(ABILITY_SAND, PSYNERGY_PHASE_FADES),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scYampiDesertEndSand)},
    {CUE_RAISED,
     RAISED_WATCH_SCORPION_STOP, FLAG_YAMPI_DESERT_SCORPION_CORNERED,
     SCRIPT_REF(scYampiDesertWatchScorpionStop)},
    {CUE_RAISED,
     RAISED_STIR_SCORPION_AGAIN, CONDITION_ALWAYS,
     SCRIPT_REF(scYampiDesertStirScorpionAgain)},
    {CUE_RAISED, RAISED_CORNER_SCORPION, CONDITION_ALWAYS, SCRIPT_REF(scYampiDesertCornerScorpion)},
    {CUE_STEP,
     METATILE_BEFORE_TRAP, FLAG_KING_SCORPION_BEATEN,
     SCRIPT_REF(scYampiDesertTrapKingScorpion)},
    {CUE_TABLE_END},
};

// The puddles room's cues.
LATE_DATA CUE YampiDesertPuddlesCues[] = {
    {CUE_EXIT,
     YAMPI_DESERT_PUDDLES_YAMPI_DESERT_SPRING, CONDITION_ALWAYS,
     YAMPI_DESERT_PUDDLES_YAMPI_DESERT_SPRING},
    {CUE_EXIT,
     YAMPI_DESERT_PUDDLES_YAMPI_DESERT_CAVERN, CONDITION_ALWAYS,
     YAMPI_DESERT_PUDDLES_YAMPI_DESERT_CAVERN},
    {PSYNERGY_ANYWHERE(ABILITY_SAND, PSYNERGY_PHASE_AFTER_CAST),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scYampiDesertCastSand)},
    {PSYNERGY_ANYWHERE(ABILITY_SAND, PSYNERGY_PHASE_FADES),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scYampiDesertEndSand)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_SCOOP, PSYNERGY_PHASE_ACTS),
     METATILE_COINS_PUDDLE, FLAG_YAMPI_DESERT_COINS_PUDDLE_DUG_UP,
     SCRIPT_REF(scYampiDesertDigUpCoins)},
    {CUE_TABLE_END},
};

// The sand pass's cues.
LATE_DATA CUE YampiDesertSandPassCues[] = {
    {CUE_EXIT,
     YAMPI_DESERT_SAND_PASS_YAMPI_DESERT_CAVERN, CONDITION_ALWAYS,
     YAMPI_DESERT_SAND_PASS_YAMPI_DESERT_CAVERN},
    {CUE_EXIT,
     YAMPI_DESERT_SAND_PASS_YAMPI_DESERT_SAND_SLIDES, CONDITION_ALWAYS,
     YAMPI_DESERT_SAND_PASS_YAMPI_DESERT_SAND_SLIDES},
    {PSYNERGY_ANYWHERE(ABILITY_SAND, PSYNERGY_PHASE_AFTER_CAST),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scYampiDesertCastSand)},
    {PSYNERGY_ANYWHERE(ABILITY_SAND, PSYNERGY_PHASE_FADES),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scYampiDesertEndSand)},
    {CUE_TABLE_END},
};

// The sand slides' cues.
LATE_DATA CUE YampiDesertSandSlidesCues[] = {
    {CUE_EXIT,
     YAMPI_DESERT_SAND_SLIDES_YAMPI_DESERT_SAND_PASS, CONDITION_ALWAYS,
     YAMPI_DESERT_SAND_SLIDES_YAMPI_DESERT_SAND_PASS},
    {CUE_EXIT,
     YAMPI_DESERT_SAND_SLIDES_WORLD_MAP, CONDITION_ALWAYS,
     YAMPI_DESERT_SAND_SLIDES_WORLD_MAP},
    {CUE_EXIT,
     YAMPI_DESERT_SAND_SLIDES_YAMPI_DESERT_SOUTH_EXIT, CONDITION_ALWAYS,
     YAMPI_DESERT_SAND_SLIDES_YAMPI_DESERT_SOUTH_EXIT},
    {CUE_EXIT,
     YAMPI_DESERT_SAND_SLIDES_YAMPI_DESERT_CAVE_ENTRANCE, CONDITION_ALWAYS,
     YAMPI_DESERT_SAND_SLIDES_YAMPI_DESERT_CAVE_ENTRANCE},
    {PSYNERGY_ON_ACTOR(ABILITY_LASH), ACTOR_ROPE_POST, FLAG_YAMPI_DESERT_ROPE_TIED, 0},
    {PSYNERGY_ANYWHERE(ABILITY_SAND, PSYNERGY_PHASE_AFTER_CAST),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scYampiDesertCastSand)},
    {PSYNERGY_ANYWHERE(ABILITY_SAND, PSYNERGY_PHASE_FADES),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scYampiDesertEndSand)},
    {PSYNERGY_ANYWHERE(ABILITY_REVEAL, PSYNERGY_PHASE_ACTS),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scYampiDesertRevealRockHint)},
    {PSYNERGY_ANYWHERE(ABILITY_REVEAL, PSYNERGY_PHASE_FADES),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scYampiDesertHideRockHint)},
    {CUE_TALK, ACTOR_SIGN, CONDITION_ALWAYS, SCRIPT_REF(scYampiDesertReadSign)},
    {CUE_STEP,
     METATILE_FLOW_CORNER_INSIDE, IF_FLAG_SET(FLAG_YAMPI_DESERT_BLOCKS_SHOWN),
     SCRIPT_REF(scYampiDesertHideBlocks)},
    {CUE_STEP,
     METATILE_FLOW_CORNER_OUTSIDE, FLAG_YAMPI_DESERT_BLOCKS_SHOWN,
     SCRIPT_REF(scYampiDesertShowBlocks)},
    {CUE_TABLE_END},
};

// The south exit's cues.
LATE_DATA CUE YampiDesertSouthExitCues[] = {
    {CUE_EXIT,
     YAMPI_DESERT_SOUTH_EXIT_YAMPI_DESERT_SAND_SLIDES, CONDITION_ALWAYS,
     YAMPI_DESERT_SOUTH_EXIT_YAMPI_DESERT_SAND_SLIDES},
    {CUE_EXIT,
     YAMPI_DESERT_SOUTH_EXIT_WORLD_MAP, CONDITION_ALWAYS,
     YAMPI_DESERT_SOUTH_EXIT_WORLD_MAP},
    {PSYNERGY_ANYWHERE(ABILITY_REVEAL, PSYNERGY_PHASE_ACTS),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scYampiDesertRevealPsynergyStone)},
    {PSYNERGY_ANYWHERE(ABILITY_REVEAL, PSYNERGY_PHASE_FADES),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scYampiDesertHidePsynergyStone)},
    {CUE_TABLE_END},
};

// The scorpion's pit's cues.
LATE_DATA CUE YampiDesertScorpionPitCues[] = {
    {PSYNERGY_ANYWHERE(ABILITY_SAND, PSYNERGY_PHASE_AFTER_CAST),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scYampiDesertCastSand)},
    {PSYNERGY_ANYWHERE(ABILITY_SAND, PSYNERGY_PHASE_FADES),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scYampiDesertEndSand)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_SCOOP, PSYNERGY_PHASE_ACTS),
     METATILE_BETWEEN_FOUR_ROCKS, FLAG_YAMPI_DESERT_ROCK_PIT_DUG_UP,
     SCRIPT_REF(scYampiDesertOpenGeyser)},
    {CUE_TABLE_END},
};

// The cues of the cave under the spring.
LATE_DATA CUE YampiDesertSpringCaveCues[] = {
    {CUE_EXIT,
     YAMPI_DESERT_SPRING_CAVE_YAMPI_DESERT_SPRING_NORTH, CONDITION_ALWAYS,
     YAMPI_DESERT_SPRING_CAVE_YAMPI_DESERT_SPRING_NORTH},
    {STEP_CUE_WALKING_INTO(FACING_NORTH),
     METATILE_SPRING_CAVE_LADDER, CONDITION_ALWAYS,
     SCRIPT_REF(scYampiDesertClimbDownSpringCaveLadder)},
    {CUE_TABLE_END},
};

// The cavern's cues.
LATE_DATA CUE YampiDesertCavernCues[] = {
    {CUE_EXIT,
     YAMPI_DESERT_CAVERN_YAMPI_DESERT_PUDDLES, CONDITION_ALWAYS,
     YAMPI_DESERT_CAVERN_YAMPI_DESERT_PUDDLES},
    {CUE_EXIT,
     YAMPI_DESERT_CAVERN_YAMPI_DESERT_SAND_PASS, CONDITION_ALWAYS,
     YAMPI_DESERT_CAVERN_YAMPI_DESERT_SAND_PASS},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     STAKE(0), FLAG_YAMPI_DESERT_STAKE_POUNDED(0),
     SCRIPT_REF(scYampiDesertPoundCavernStake)},
    {PSYNERGY_ANYWHERE(ABILITY_SAND, PSYNERGY_PHASE_AFTER_CAST),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scYampiDesertCastSand)},
    {PSYNERGY_ANYWHERE(ABILITY_SAND, PSYNERGY_PHASE_FADES),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scYampiDesertEndSand)},
    {CUE_TABLE_END},
};

// A puff of the King Scorpion's dust drifts aside and frees itself.
LATE_DATA Uint32 YampiDesertSandCloudDrifts[] = {
    SC_WAIT(1),
    SC_MOVE(232, 0, 186),
    SC_SYNC,
    SC_RELEASE,
};
// clang-format on
