// Eastern Alhafra, the harbour east of the town, where the sailing ship
// Briggs's Champa crew bought lies at the end of a pier with its broken mast
// fallen across the water to the eastern dock, the sail spread under it and a
// huge block of stone pinning its tip. On the first visit the party, coming
// aboard, overhears the sailors at the mast give up
// (scEasternAlhafraOverhearWorkers), then catches Briggs below decks
// (eastern_alhafra_ship.c). Coming out again, Kraden asks whether the party
// means to help (scEasternAlhafraAskToHelpWithMast), and the mast is cleared as
// a puzzle: the rocks pushed off the sail's poles into the water
// (scEasternAlhafraFinishPushing), the log rolled in (scEasternAlhafraRollLog),
// the crates Moved in as stepping stones, the stake on the cliff Pounded to
// free the ropes (scEasternAlhafraPoundStake), and at last, once the party has
// Burst from Tundaria Tower, the block blasted apart
// (scEasternAlhafraBurstMastBlock). Two workers see the block gone and run for
// the mayor (scEasternAlhafraWorkersSeeBlockGone), who comes down the pier to
// look and invites the party to his manor (scEasternAlhafraWorkersTellMayor),
// where Briggs escapes. Back at the pier, Briggs sails off in the ship
// (scEasternAlhafraBriggsStealsShip) and the mayor blames everyone
// (scEasternAlhafraMayorFindsShipGone). The harbour's water ripples all the
// while (scEasternAlhafraStartWave).
#include "field/field.h"
#include "flags.h"
#include "field/script_inline.h"
#include "scene/exits/alhafra.h"
#include "field/field_psynergy_state.h"
#include "field/map_grid.h"
#include "field/call.h"
#include "field/field_script.h"
#include "field/actor_script.h"
#include "scene/falling_rocks.h"
#include "scene/pushed_actor.h"
#include "graphics/palette_buffers.h"
#include "macros.h"

// Story flags of the mast puzzle and its scripts.
#define FLAG_DOCK_CRATE_SUNK               0x8a0 // ACTOR_DOCK_CRATE
#define FLAG_SAIL_CRATE_SUNK               0x8a1 // ACTOR_SAIL_CRATE
#define FLAG_EASTERN_ALHAFRA_STAKE_POUNDED 0x8a2
#define FLAG_EASTERN_ALHAFRA_ROPE_LASHED   0x8a3
#define FLAG_ROCK_UNDER_LOG_SUNK           0x8a4 // ACTOR_ROCK_UNDER_LOG
#define FLAG_EAST_POLE_ROCK_SUNK           0x8a5 // ACTOR_EAST_POLE_ROCK
#define FLAG_LOG_ROLLED                    0x8a6
#define FLAG_TALKED_TO_SAILOR              0x8a8
#define FLAG_OVERHEARD_WORKERS             0x8a9
#define FLAG_ASKED_TO_HELP                 0x8ac
#define FLAG_ASKED_IF_FINISHED             0x8ad
#define FLAG_REACHED_MAST_BLOCK            0x8be
#define FLAG_GAVE_UP_ON_MAST_BLOCK         0x8bf
#define FLAG_WORKERS_SAW_BLOCK_GONE        0x904

// Where the party is brought back to the docks once Briggs has taken the ship
// (scEasternAlhafraBriggsStealsShip), the workers knocked down; and four spots
// about the mast that nothing enters by: no exit of the game, no script, and
// not the debug menu's warp, which comes in by EASTERN_ALHAFRA_ALHAFRA.
enum
{
    ENTRANCE_BELOW_THE_BLOCK   = 0,
    ENTRANCE_ON_THE_DOCK       = 10,
    ENTRANCE_ON_THE_DECK       = 11,
    ENTRANCE_ON_THE_EAST_POLE  = 12,
    ENTRANCE_AFTER_SHIP_STOLEN = 99
};

// Alhafra Manor's entrance where the party arrives as Briggs escapes, as
// alhafra_manor.c names it.
enum
{
    ENTRANCE_MANOR_BRIGGS_ESCAPES = 81
};

// What the map's metatiles hold for this scene's cues, besides the two exits
// (whose metatiles hold their exit numbers).
typedef enum EASTERN_ALHAFRA_METATILE
{
    METATILE_MAST_BLOCK        = 10, // Under the huge block on the mast's tip,
                                     // metatile (30, 25).
    METATILE_BESIDE_LOG        = 11, // Beside the log's west end, metatiles
                                     // (19, 27) to (19, 31).
    METATILE_WEST_POLE         = 12, // Along the sail's west pole, where the
                                     // rock under the log rolls, metatiles (21,
                                     // 28) to (21, 31), and the pole's south
                                     // tip at (21, 32).
    METATILE_WEST_POLE_TIP     = 13,
    METATILE_BY_CABIN_DOOR     = 20, // The deck just southwest of the cabin
                                     // door, metatile (14, 24).
    METATILE_PIER              = 21, // Halfway down the pier, metatiles (8, 32)
                                     // and (9, 32), and at its foot, (7, 34) to
                                     // (9, 34).
    METATILE_PIER_FOOT         = 22,
    METATILE_ACROSS_DECK       = 23, // Across the deck south of the cabin door,
                                     // metatiles (14, 26) to (18, 26).
    METATILE_BELOW_MAST_BLOCK  = 24, // Two steps south of the huge block,
                                     // metatile (30, 27), and right beside it,
                                     // (30, 26).
    METATILE_BESIDE_MAST_BLOCK = 25,
} EASTERN_ALHAFRA_METATILE;

// The dock's things and people before Briggs is caught, numbering the rows of
// EasternAlhafraPlacements whose sprites are not the party's; the things keep
// their rows in EasternAlhafraPlacementsAfterBriggsCaught.
typedef enum EASTERN_ALHAFRA_ACTOR_ID
{
    ACTOR_ROPE_POST = ACTOR_FIRST_PLACED, // The posts Lash ties a rope between
                                          // (fdRopePlace): one at the tip of
                                          // the ship's bow, where Lash is cast,
                                          // and one on the cliff to its east.
    ACTOR_SECOND_ROPE_POST,
    ACTOR_DOCK_CRATE,                     // The two crates pushed or Moved into
                                          // the water, where each sinks and
                                          // stays as a stepping stone Felix
                                          // hops across: the one on the dock
                                          // east of the sail, and the one at
                                          // the foot of the sail.
    ACTOR_SAIL_CRATE,
    ACTOR_TIGHTROPE_START,                // The ends of the tightrope from the
                                          // top of the sail's west pole across
                                          // to its east pole
                                          // (fdTightropePlace).
    ACTOR_TIGHTROPE_END,
    ACTOR_STAKE,                          // The stake on the cliff top east of
                                          // the sail, which Pound drives down,
                                          // freeing the two ropes it holds
                                          // taut.
    ACTOR_LOG,                            // The log lying across the sail's
                                          // west pole, rolled into the water
                                          // (scEasternAlhafraRollLog).
    ACTOR_ROCK_UNDER_LOG,                 // The two pale round rocks among the
                                          // junk: one on the sail's west pole
                                          // just south of the log, which rolls
                                          // only once this rock has sunk, and
                                          // one on the sail's east pole.
    ACTOR_EAST_POLE_ROCK,
    // The two ropes from the sail's east pole to the stake, each from its start
    // on the pole to its end at the stake, until the stake is Pounded.
    ACTOR_FIRST_STAKE_ROPE_START,
    ACTOR_FIRST_STAKE_ROPE_END,
    ACTOR_SECOND_STAKE_ROPE_START,
    ACTOR_SECOND_STAKE_ROPE_END,
    ACTOR_SAILOR_GIVING_UP,             // The Champa sailors working on the
                                        // mast: "It's... It's no use!"
    ACTOR_SAILOR_WHO_PAID_FOR_THE_SHIP, // "We paid big money for this ship.
                                        // It's ours now..."
    ACTOR_SAILOR_WAITING_FOR_HIS_PAL,   // "We sent my pal into town to get some
                                        // supplies..."
    ACTOR_SAILOR_LONGING_FOR_CHAMPA,    // "If we could just raise the mast, we
                                        // could head back to Champa..."
    ACTOR_KRADEN                        // Kraden, after the party's own rows,
                                        // in both tables.
} EASTERN_ALHAFRA_ACTOR_ID;

// The people of EasternAlhafraPlacementsAfterBriggsCaught, after the things of
// the first table.
typedef enum EASTERN_ALHAFRA_AFTER_BRIGGS_ACTOR_ID
{
    ACTOR_BRIGGS = ACTOR_SAILOR_GIVING_UP,
    ACTOR_CHAUCHA,
    ACTOR_EOLEO,
    ACTOR_ALHAFRAS_MAYOR,          // The Alhafran Mayor: "My prize ship, stolen
                                   // by a bunch of filthy pirate scum!"
    ACTOR_JIYA = ACTOR_KRADEN + 1, // Jiya, the mayor's aide (AlhafraManor's):
                                   // "Excellent news, Mayor!"
    ACTOR_FIRST_WORKER,            // The workers who find the block on the mast
                                   // gone and tell the mayor, running by
                                   // EasternAlhafraFirstWorkerCheerScript and
                                   // the second's.
    ACTOR_SECOND_WORKER,
    ACTOR_YOUNG_MAN_KNOCKED_DOWN,  // The Alhafrans Briggs's pirates knock down
                                   // as they take the ship: "Briggs's
                                   // pirates... They attacked us..."
    ACTOR_MAN_KNOCKED_DOWN         // "I just came down to see the repaired
                                   // mast, and they jumped..."
} EASTERN_ALHAFRA_AFTER_BRIGGS_ACTOR_ID;

// A townsperson's own animation 13: lying flat on the ground, as the people
// Briggs's pirates knocked down lie at the pier's foot.
enum
{
    ANIM_LYING_DOWN = 13
};

// The junk's own animations: the log (SPRITE_LOG_WEST_EAST) rolling as it is
// pushed south, dropping into the water with a splash, and bobbing there; a
// crate (SPRITE_TALL_CRATE) settling into the water, and sunk to its lid (a
// white rock's sprite has neither: a rock is gone once sunk).
typedef enum EASTERN_ALHAFRA_JUNK_ANIMATION
{
    ANIM_LOG_ROLL_SOUTH  = 3,
    ANIM_LOG_FLOAT       = 4,
    ANIM_LOG_SPLASH_DOWN = 8,
    ANIM_CRATE_SUNK      = 2,
    ANIM_CRATE_SINK      = 4
} EASTERN_ALHAFRA_JUNK_ANIMATION;

// Briggs's own animations as he taunts the party from the ship: raising his
// hands to his face, then sticking his tongue out (also the two at once, and
// slower), and wagging his head from side to side.
typedef enum EASTERN_ALHAFRA_BRIGGS_ANIMATION
{
    ANIM_BRIGGS_PULL_FACE        = 5,
    ANIM_BRIGGS_TONGUE_OUT       = 6,
    ANIM_BRIGGS_HANDS_TO_FACE    = 7,
    ANIM_BRIGGS_WAG_HEAD         = 8,
    ANIM_BRIGGS_PULL_FACE_SLOWLY = 9
} EASTERN_ALHAFRA_BRIGGS_ANIMATION;

// The Alhafran Mayor's own animation 5: shaking his head again and again.
enum
{
    ANIM_MAYOR_KEEP_SHAKING_HEAD = 5
};

struct ACTOR;
struct EFFECT_SPR;
struct VECTOR3;

static void        scEasternAlhafraPlaceClearedDebris(void);

// A party member walks to the leader and is gone, back in the party.
static inline void scActorRejoinLeader(Sint32 id)
{
    ACTOR *leader;

    fdActorSetSpeed(id, 1.2);
    fdActorSetAnimation(id, ANIM_WALK);
    leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    if (leader != 0)
    {
        fdActorSetDestination(
            id, leader->x.part[0].integer, leader->z.part[0].integer);
    }
    scFieldActorWaitForMoveById(id);
    fdActorSetPos(id, 0, 0);
}

static void   scRockSpawn(Sint32 x, Sint32 y, Sint32 z, Sint32 count);

static void   scEasternAlhafraStartFallingRocks(void);
void          scRockEndFalling(void);

static void   scEasternAlhafraAskIfFinished(void);
static void   scEasternAlhafraWorkersSeeBlockGone(void);
static void   scEasternAlhafraMayorFindsShipGone(void);

static Sint32 EasternAlhafraFirstWorkerCheerScript[];
static Sint32 EasternAlhafraSecondWorkerCheerScript[];
static Uint32 EasternAlhafraFirstWorkerRunScript[];
static Uint32 EasternAlhafraSecondWorkerRunScript[];
static Sint32 EasternAlhafraRunOffScript[];

// Sets up a falling rock's width by height sprite of the given shape at its
// first tile.
void          scEasternAlhafraInitRockSprite(EFFECT_SPR *sprite,
                                             Sint32      width,
                                             Sint32      height,
                                             Uint32      attributes,
                                             Sint32      tile);

void          scParticleUpdateFalling(void);

extern Uint16 PushKinds[];

static ACTOR *
scPushTargetFindAhead(Sint32 *direction, Sint32 *number, Sint32 *kind);

static void scActorStopAtPushTarget(ACTOR *actor);

void fdActorSetMetatileOpen(Sint32 id, Uint32 kind, Sint32 flag, Sint32 layer);

// fdLeaderPushObjectAhead through this overlay's own stub: pushes the object
// ahead of the leader on by a metatile.
Sint32 scEasternAlhafraPushObjectAhead();
// The harbour water's two tables of BG1 offsets, a halfword a screen line: one
// an HBlank DMA reads while the other is filled for the next tick.
Uint16 EasternAlhafraWaveLines[2][DISPLAY_HEIGHT] BSS_DATA ALIGNED(16);

static Uint16         EasternAlhafraPoundStakes[];
static ACTOR_PLACE    EasternAlhafraPlacements[];
static ACTOR_PLACE    EasternAlhafraPlacementsAfterBriggsCaught[];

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
    if (fdScriptGetFlag(FLAG_BRIGGS_CAUGHT))
        return EasternAlhafraPlacementsAfterBriggsCaught;
    return EasternAlhafraPlacements;
}

// Felix casts Burst on the huge block pinning the mast's tip, at the east end
// of the mast by the dock (metatile (30, 25)), and it is blasted apart. Each
// small blast throws two chips of rock from it and the great one thirty; as the
// blasts die down the mast is clear.
static void scEasternAlhafraBurstMastBlock(Sint32 mode, Sint32 frame)
{
    if (frame == 0)
        scEasternAlhafraStartFallingRocks();
    if (mode == BURST_STAGE_DYING_DOWN)
    {
        fdScriptSetFlag(FLAG_ALHAFRA_MAST_CLEARED);
        scEasternAlhafraPlaceClearedDebris();
    }
    if (mode == BURST_STAGE_SMALL_BLAST)
        scRockSpawn(toFIXED(498), toFIXED(16), toFIXED(412), 2);
    if (mode == BURST_STAGE_GREAT_BLAST)
        scRockSpawn(toFIXED(498), toFIXED(16), toFIXED(412), 30);
    if (frame == PSYNERGY_SCRIPT_LAST_TICK)
        scRockEndFalling();
}

void        fdPoundSinkTarget(Uint16 *list, Sint32 mode, Sint32 count);

// Felix Pounds the stake on the cliff top east of the sail: it sinks into the
// ground, and the two ropes it held taut fall slack onto the sail's east pole.
// The ropes are redrawn each tick, for up to a second, until both their loose
// ends have arrived.
static void scEasternAlhafraPoundStake(Sint32 mode, Sint32 frame)
{
    ACTOR *firstEnd;
    ACTOR *secondEnd;
    Sint32 ticks;

    fdPoundSinkTarget(EasternAlhafraPoundStakes, mode, frame);
    if (mode == POUND_STAGE_LANDED)
    {
        firstEnd                = fdActorGet(ACTOR_FIRST_STAKE_ROPE_END);
        secondEnd               = fdActorGet(ACTOR_SECOND_STAKE_ROPE_END);
        firstEnd->speedLimit    = toFIXED(4);
        firstEnd->acceleration  = toFIXED(1) / 2;
        secondEnd->acceleration = toFIXED(1) / 2;
        secondEnd->speedLimit   = toFIXED(4);
        scFieldActorSetPosAndResetMotion(
            firstEnd, toFIXED(488), firstEnd->y.fixed, toFIXED(312));
        scFieldActorSetMoveTarget(firstEnd, 440, 0, 312);
        scFieldActorSetPosAndResetMotion(
            secondEnd, toFIXED(488), secondEnd->y.fixed, toFIXED(312));
        scFieldActorSetMoveTarget(secondEnd, 440, 0, 376);
        fdTightropeRelease(1);
        fdTightropeRelease(2);
        ticks = 0;
        do
        {
            fdTightropePlace(
                1, ACTOR_FIRST_STAKE_ROPE_START, ACTOR_FIRST_STAKE_ROPE_END);
            fdTightropePlace(
                2, ACTOR_SECOND_STAKE_ROPE_START, ACTOR_SECOND_STAKE_ROPE_END);
            slSynch(1);
            fdTightropeRelease(1);
            fdTightropeRelease(2);
            if (fdActorHasArrived(firstEnd) != 0
                && fdActorHasArrived(secondEnd) != 0)
                break;
            ticks++;
        } while (ticks < 60);
    }
}

// Nothing visible happens as Felix begins to push or Move one of the crates or
// rocks of the mast's junk; the game only lets it keep its height as it moves,
// instead of following the ground under it. When he stands just west of the
// dock crate, on its first two metatiles, his own metatile is walled until
// scEasternAlhafraFinishPushing, so that a pull of Move cannot drag the crate
// onto him.
static void scEasternAlhafraStartPushing(Sint32 unused, Sint32 id)
{
    ACTOR *leader;
    ACTOR *actor;
    Sint32 leaderX;
    Sint32 x;
    Sint32 z;

    leader             = fdActorGet(MainRoutineStateWork.leaderActorId);
    actor              = fdActorGet(id);
    actor->motionFlags = 0;
    if (id == ACTOR_DOCK_CRATE)
    {
        leaderX = FIELD_METATILE(leader->x.fixed);
        x       = FIELD_METATILE(actor->x.fixed);
        z       = FIELD_METATILE(actor->z.fixed);
        if (x == 34 && z == 32 && leaderX == 33)
            scFieldMapGridSetMetatileBehavior(
                toFIXED(528), toFIXED(512), 2, METATILE_BEHAVIOR_WALL);
        if (x == 33 && z == 32 && leaderX == 32)
            scFieldMapGridSetMetatileBehavior(
                toFIXED(512), toFIXED(512), 2, METATILE_BEHAVIOR_WALL);
    }
}

#include "text/msg_ids.h"

static Bool     scPushTargetFillRectangle(Sint32 id);
static Bool     scPushTargetFindStop(PUSH_TARGET *target);

static MAP_EDIT EasternAlhafraShipDoor;

// A crate or rock that Felix has pushed or Moved off the junk into the water
// falls in and sinks with three splashes. Each has its own spot: the dock crate
// at metatile (31, 32), the crate at the foot of the sail at (25, 33), the rock
// under the log at (21, 33) and the east pole's rock at (27, 33). A crate stays
// there just under the water as a stepping stone Felix can hop across; a rock
// is gone. Stopping anywhere else, nothing happens.
static void     scEasternAlhafraFinishPushing(Sint32 mode, Sint32 id)
{
    ACTOR *actor;
    ACTOR *splashes[4];
    ACTOR *splash;
    Sint32 x;
    Sint32 z;
    Sint32 sinks;
    Sint32 i;

    actor = fdActorGet(id);
    x     = FIELD_METATILE(actor->x.fixed);
    sinks = 0;
    z     = FIELD_METATILE(actor->z.fixed);
    if (id == ACTOR_DOCK_CRATE)
    {
        scFieldMapGridSetMetatileBehavior(toFIXED(528), toFIXED(512), 2, 0);
        scFieldMapGridSetMetatileBehavior(toFIXED(512), toFIXED(512), 2, 0);
    }
    if (x == 31 && z == 32)
    {
        fdScriptSetFlag(FLAG_DOCK_CRATE_SUNK);
        sinks = 1;
    }
    if (x == 25 && z == 33)
    {
        fdScriptSetFlag(FLAG_SAIL_CRATE_SUNK);
        sinks = 1;
    }
    if (x == 21 && z == 33)
    {
        fdScriptSetFlag(FLAG_ROCK_UNDER_LOG_SUNK);
        sinks = 1;
    }
    if (x == 27 && z == 33)
    {
        fdScriptSetFlag(FLAG_EAST_POLE_ROCK_SUNK);
        sinks = 1;
    }
    if (sinks)
    {
        if (id != ACTOR_DOCK_CRATE)
            fdScriptPlaySound(SE_FALL);
        actor->gravity     = toFIXED(9) / 100;
        actor->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
        fdActorSetSpriteFlags(fdActorGet(id), SPRITE_FLAG_SHADOW);
        slSynch(5);
        for (i = 0; i < 60 && actor->y.fixed > 0; i++)
            slSynch(1);
        fdScriptPlaySound(SE_STOP_EXIT_SE);
        slSynch(1);
        fdScriptPlaySound(SE_LOG_FALL);
        actor->collisionFlags  = 0;
        actor->priorityFlags  |= ACTOR_PRIORITY_UNDERFOOT;
        fdActorSelectAnimation(actor, ANIM_CRATE_SINK);
        for (i = 0; i <= 2; i++)
        {
            splash         = (scFieldActorCreate(
                SPRITE_SPLASH, actor->x.fixed, actor->y.fixed, actor->z.fixed));
            splashes[i]    = splash;
            splash->scaleX = toFIXED(13) / 20;
            fdActorSelectAnimation(splash, 1);
            fdActorSetSpriteFlags(splash, 0);
            fdScriptPlaySound(SE_CAST);
            slSynch(5);
        }
        scEasternAlhafraPlaceClearedDebris();
        scFieldActorStop(MainRoutineStateWork.leaderActorId);
        slSynch(30);
        for (i = 0; i <= 2; i++)
            fdActorRelease(splashes[i]);
    }
}

// Nothing visible happens as Felix begins to push the rock under the log along
// the sail's west pole. The game walls the metatiles on either side of the
// pole, so that the rock can only roll along it, and opens the water at the
// pole's south tip (metatile (21, 33)) for it to fall into.
static void scEasternAlhafraStartPushingRockUnderLog(Sint32 unused, Sint32 id)
{
    scEasternAlhafraStartPushing(unused, id);
    scFieldMapGridSetMetatileBehavior(
        toFIXED(320), toFIXED(464), 2, METATILE_BEHAVIOR_WALL);
    scFieldMapGridSetMetatileBehavior(
        toFIXED(320), toFIXED(480), 2, METATILE_BEHAVIOR_WALL);
    scFieldMapGridSetMetatileBehavior(
        toFIXED(320), toFIXED(496), 2, METATILE_BEHAVIOR_WALL);
    scFieldMapGridSetMetatileBehavior(
        toFIXED(320), toFIXED(512), 2, METATILE_BEHAVIOR_WALL);
    scFieldMapGridSetMetatileBehavior(
        toFIXED(352), toFIXED(464), 2, METATILE_BEHAVIOR_WALL);
    scFieldMapGridSetMetatileBehavior(
        toFIXED(352), toFIXED(480), 2, METATILE_BEHAVIOR_WALL);
    scFieldMapGridSetMetatileBehavior(
        toFIXED(352), toFIXED(496), 2, METATILE_BEHAVIOR_WALL);
    scFieldMapGridSetMetatileBehavior(
        toFIXED(352), toFIXED(512), 2, METATILE_BEHAVIOR_WALL);
    scFieldMapGridSetMetatileBehavior(toFIXED(336), toFIXED(528), 2, 0);
}

// The rock under the log stops after a push along the sail's west pole. If it
// has come off the pole's south tip into the water (metatile (21, 33)), the
// camera turns to watch it sink and comes back to Felix. The walls beside the
// pole come down again.
static void scEasternAlhafraFinishPushingRockUnderLog(Sint32 mode, Sint32 id)
{
    ACTOR *actor;
    Sint32 x;
    Sint32 z;
    Sint32 open;

    actor = fdActorGet(id);
    x     = FIELD_METATILE(actor->x.fixed);
    z     = FIELD_METATILE(actor->z.fixed);
    open  = 0;
    if (x == 21 && z == 33)
        open = 1;
    scFieldMapGridSetMetatileBehavior(toFIXED(320), toFIXED(464), 2, 0);
    scFieldMapGridSetMetatileBehavior(toFIXED(320), toFIXED(480), 2, 0);
    scFieldMapGridSetMetatileBehavior(toFIXED(320), toFIXED(496), 2, 0);
    scFieldMapGridSetMetatileBehavior(toFIXED(320), toFIXED(512), 2, 0);
    scFieldMapGridSetMetatileBehavior(toFIXED(352), toFIXED(464), 2, 0);
    scFieldMapGridSetMetatileBehavior(toFIXED(352), toFIXED(480), 2, 0);
    scFieldMapGridSetMetatileBehavior(toFIXED(352), toFIXED(496), 2, 0);
    scFieldMapGridSetMetatileBehavior(toFIXED(352), toFIXED(512), 2, 0);
    scFieldMapGridSetMetatileBehavior(
        toFIXED(336), toFIXED(528), 2, METATILE_BEHAVIOR_WALL);
    if (open)
        fdCameraMoveTo(336, CAMERA_KEEP, 560, 1);
    scEasternAlhafraFinishPushing(mode, id);
    if (open)
        scScriptCameraFollowActor(MainRoutineStateWork.leaderActorId, 1);
}

static void scEasternAlhafraOverhearWorkers(void);
static void scPushTargetPush(PUSH_TARGET target);

// Felix walks into the log lying across the sail's west pole from its west end
// (metatiles (19, 27) to (19, 31)). Once the rock under the log has sunk,
// pushing it south: the camera pans down the pole, the log rolls south off it
// and drops into the water with a splash, where it floats by the ship's stern,
// and the camera comes back to Felix, the way along the pole open. Pushing it
// north instead takes the ordinary push (scPushTargetPush). Nothing visible
// happens when he walks into it, from the north or the south, before the rock
// has sunk: the log does not move.
static void scEasternAlhafraRollLog(void)
{
    ACTOR      *log;
    ACTOR      *rock;
    PUSH_TARGET target;
    Sint32      facing;
    Sint32      ticks;

    log    = fdActorGetById(ACTOR_LOG);
    rock   = fdActorGetById(ACTOR_ROCK_UNDER_LOG);
    // The cardinal heading nearest the leader's facing.
    facing = FACING_QUARTER(
        fdActorGetById(MainRoutineStateWork.leaderActorId)->facing
        + DEGtoANG(45));
    if (rock != NULL && fdScriptGetFlag(FLAG_ROCK_UNDER_LOG_SUNK) == 0)
        fdMapGridSetMetatileBehavior(
            rock->x.fixed, rock->z.fixed, 2, METATILE_BEHAVIOR_WALL);
    if (scPushTargetFindStop(&target) != 0)
    {
        if (fdScriptGetFlag(FLAG_ROCK_UNDER_LOG_SUNK) == 0
            || facing == FACING_NORTH)
        {
            scPushTargetPush(target);
        }
        else
        {
            fdScriptSetFlag(FLAG_LOG_ROLLED);
            fdScriptStart();
            scFieldScriptEndLastingPsynergy(0);
            fdCameraMoveTo(336, CAMERA_KEEP, 560, 1);
            scPushTargetPush(target);
            fdMapGridSetMetatileBehavior(
                log->x.fixed - toFIXED(24), log->z.fixed, 0, 0);
            fdMapGridSetMetatileBehavior(
                log->x.fixed + toFIXED(8), log->z.fixed, 0, 0);
            fdMapGridSetMetatileBehavior(
                log->x.fixed - toFIXED(24), log->z.fixed, 2, 0);
            fdMapGridSetMetatileBehavior(
                log->x.fixed - toFIXED(8), log->z.fixed, 2, 0);
            fdMapGridSetMetatileBehavior(
                log->x.fixed + toFIXED(8), log->z.fixed, 2, 0);
            fdMapGridSetMetatileBehavior(
                log->x.fixed + toFIXED(24), log->z.fixed, 2, 0);
            fdActorSetAnimation(ACTOR_LOG, ANIM_LOG_ROLL_SOUTH);
            fdActorSetDestinationOffset(ACTOR_LOG, 0, 16);
            scFieldScriptWait(20);
            log->gravity     = toFIXED(1) / 20;
            log->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
            ticks            = 0;
            if (log->y.fixed > 0)
            {
                for (; ticks < 60 && log->y.fixed > 0; ticks++)
                {
                    slSynch(1);
                }
            }
            scEasternAlhafraPlaceClearedDebris();
            fdScriptPlaySound(SE_LOG_FALL);
            fdActorSetAnimation(ACTOR_LOG, ANIM_LOG_SPLASH_DOWN);
            scFieldScriptWait(60);
            scScriptCameraFollowActor(MainRoutineStateWork.leaderActorId, 1);
            fdScriptEnd();
        }
    }
    if (rock != NULL && fdScriptGetFlag(FLAG_ROCK_UNDER_LOG_SUNK) == 0)
        fdMapGridSetMetatileBehavior(rock->x.fixed, rock->z.fixed, 2, 0);
}

// Felix walks north or south into the rock under the log, along the sail's west
// pole (metatiles (21, 28) to (21, 32)), and pushes it a metatile along the
// pole; if the log is ahead of him instead, he pushes the log
// (scEasternAlhafraRollLog).
static void scEasternAlhafraPushAhead(Sint32 mode)
{
    Sint32 target;

    target = fdFindNearbyTalkTarget(MainRoutineStateWork.leaderActorId);
    if (target == ACTOR_ROCK_UNDER_LOG)
    {
        scEasternAlhafraStartPushingRockUnderLog(mode, ACTOR_ROCK_UNDER_LOG);
        if (fdLeaderCanPushObjectAhead() != 0)
            scEasternAlhafraPushObjectAhead();
        scEasternAlhafraFinishPushingRockUnderLog(mode, ACTOR_ROCK_UNDER_LOG);
    }
    else if (target == ACTOR_LOG)
    {
        scEasternAlhafraRollLog();
    }
}

// Felix talks to the Champa sailor standing by the log at the edge of the ship,
// who has given up on the mast. He asks whether the party is new in town and
// curious about the ship, and tells what a sailing ship is; Mind Read on him
// before talking starts the same talk.
static void scEasternAlhafraTalkToSailor(void)
{
    fdScriptSetFlag(FLAG_TALKED_TO_SAILOR);
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    scFieldScriptSetMessageId(MsgWhatSYour);
    fdActorShowEmote(
        ACTOR_SAILOR_GIVING_UP, EMOTE_IN_FRONT | EMOTE_QUESTION, 40);
    fdActorFaceActor(
        ACTOR_SAILOR_GIVING_UP, MainRoutineStateWork.leaderActorId, 0);
    scFieldScriptWait(20);
    // "What's your problem?"
    scFieldScriptShowMessageThenWait(ACTOR_SAILOR_GIVING_UP, 0, 10);
    fdActorRunRepeatedMotion(ACTOR_SAILOR_GIVING_UP, 2);
    scFieldScriptWait(10);
    // "You're new in town, aren't you?" Yes: "You're probably curious about
    // this here ship..." No: "Well, I've never seen you before, but
    // whatever..."
    fdScriptOpenMessage(ACTOR_SAILOR_GIVING_UP, 0);
    if (scFieldScriptAskYesNoWithActorAnimation(ACTOR_FELIX, 0) != 0)
    {
        scFieldScriptWait(30);
        // "Well, I've never seen you before, but whatever..."
        scFieldScriptShowMessageThenWait(ACTOR_SAILOR_GIVING_UP, 0, 0);
    }
    else
    {
        scFieldScriptWait(20);
        FieldStateWork->msg += 1;
        // "You're probably curious about this here ship, huh?" Yes: "They call
        // this a "sailing" ship... Wind is..." No: "Masted ships like this were
        // originally built..."
        fdScriptOpenMessage(ACTOR_SAILOR_GIVING_UP, 0);
        if (scFieldScriptAskYesNoWithActorAnimation(ACTOR_FELIX, 0) != 0)
        {
            scFieldScriptWait(30);
            // "Masted ships like this were originally built by the Champa...
            // Oh..."
            scFieldScriptShowMessageThenWait(ACTOR_SAILOR_GIVING_UP, 0, 0);
        }
        else
        {
            scFieldScriptWait(20);
            FieldStateWork->msg += 1;
            // "They call this a "sailing" ship... Wind is the only thing
            // that'll..." Yes: "Yeah, well, think how surprised we were to..."
            // No: "You kids today, with your "been there, done..."
            fdScriptOpenMessage(ACTOR_SAILOR_GIVING_UP, 0);
            if (scFieldScriptAskYesNoWithActorAnimation(ACTOR_FELIX, 0) != 0)
            {
                scFieldScriptWait(30);
                // "You kids today, with your "been there, done that"
                // attitudes... It's..."
                scFieldScriptShowMessageThenWait(ACTOR_SAILOR_GIVING_UP, 0, 0);
            }
            else
            {
                scFieldScriptWait(20);
                FieldStateWork->msg += 1;
                // "Yeah, well, think how surprised we were to find that Alhafra
                // had..."
                scFieldScriptShowMessageThenWait(ACTOR_SAILOR_GIVING_UP, 0, 0);
            }
        }
    }
    fdActorFaceDirection(ACTOR_SAILOR_GIVING_UP, FACING_EAST, 0);
    fdScriptEnd();
}

// Felix walks over the deck just southwest of the cabin door (metatile (14,
// 24)). The first time, before Briggs is caught, the party overhears the
// sailors at the mast (scEasternAlhafraOverhearWorkers). After he is caught,
// once the dock crate has sunk while no one has Burst, Kraden asks whether the
// party is finished here (scEasternAlhafraAskIfFinished). Once the block is
// Burst, two workers see it gone (scEasternAlhafraWorkersSeeBlockGone).
// Otherwise nothing happens.
static void scEasternAlhafraStepByCabinDoor(void)
{
    if (fdScriptGetFlag(FLAG_ALHAFRA_MAST_CLEARED))
    {
        if (fdScriptGetFlag(FLAG_WORKERS_SAW_BLOCK_GONE) == 0)
        {
            fdScriptSetFlag(FLAG_WORKERS_SAW_BLOCK_GONE);
            scEasternAlhafraWorkersSeeBlockGone();
        }
    }
    else if (fdScriptGetFlag(FLAG_BRIGGS_CAUGHT))
    {
        if (fdScriptGetFlag(FLAG_DOCK_CRATE_SUNK)
            && gmPartyFindOwnerWithAction(ABILITY_BURST) == -1
            && fdScriptGetFlag(FLAG_ASKED_IF_FINISHED) == 0)
        {
            fdScriptSetFlag(FLAG_ASKED_IF_FINISHED);
            scEasternAlhafraAskIfFinished();
        }
    }
    else if (fdScriptGetFlag(FLAG_OVERHEARD_WORKERS) == 0)
    {
        fdScriptSetFlag(FLAG_OVERHEARD_WORKERS);
        scEasternAlhafraOverhearWorkers();
    }
}

#include "shared/leader_open_door_and_enter.c"

// Felix walks north into the cabin door at the north end of the ship's deck
// (metatile (16, 23)); it opens and he goes inside, down into the ship.
static void scEasternAlhafraEnterShip(Sint32 countdown)
{
    scLeaderOpenDoorAndEnter(&EasternAlhafraShipDoor, countdown, 0);
}

// Nothing happens when Felix walks diagonally into the log or the rock under it
// on the sail's west pole (toward the northwest or southeast, or between those
// and north or south); only walking straight north or south pushes them.
static void scEasternAlhafraIgnoreDiagonalStep(void)
{
}

// Nothing visible happens when Felix steps up beside the huge block on the
// mast's tip (metatile (30, 26)); the game only notes it, so that walking away
// again without Burst has Jenna speak (scEasternAlhafraGiveUpOnMastBlock).
static void scEasternAlhafraReachMastBlock(void)
{
    slGameFlagSet(FLAG_REACHED_MAST_BLOCK);
}

// Walking south away from the huge block on the mast (metatile (30, 27)) after
// standing beside it, while no one in the party has Burst, Jenna comes up to
// Felix: "I don't know what we're going to do about this rock...". She says it
// once; after that, and once anyone can Burst, nothing happens.
static void scEasternAlhafraGiveUpOnMastBlock(void)
{
    ACTOR *leader;

    while (fdScriptGetFlag(FLAG_BRIGGS_CAUGHT)
           && fdScriptGetFlag(FLAG_ALHAFRA_MAST_CLEARED) == 0
           && fdScriptGetFlag(FLAG_REACHED_MAST_BLOCK))
    {
        if (gmPartyFindOwnerWithAction(ABILITY_BURST) != -1)
            return;
        fdScriptSetFlag(FLAG_GAVE_UP_ON_MAST_BLOCK);
        fdScriptStart();
        scFieldScriptEndLastingPsynergy(0);
        fdActorWalkToAndWait(ACTOR_FELIX, 488, 440);
        scFieldActorLaunchFromLeader(ACTOR_JENNA, -16, 0, FACING_EAST);
        fdActorFaceDirectionAndWait(ACTOR_FELIX, FACING_WEST);
        scFieldScriptWait(20);
        scFieldScriptSetMessageId(MsgIDonTKnowWhatWe);
        // "I don't know what we're going to do about this rock... I think
        // we've..."
        scFieldScriptShowMessageThenWait(ACTOR_JENNA, 0, 5);
        fdActorSetAnimation(ACTOR_JENNA, ANIM_WALK);
        leader = fdActorGet(MainRoutineStateWork.leaderActorId);
        if (leader != NULL)
            fdActorSetDestination(ACTOR_JENNA,
                                  leader->x.part[0].integer,
                                  leader->z.part[0].integer);
        scFieldActorWaitForMoveById(ACTOR_JENNA);
        fdActorSetPos(ACTOR_JENNA, 0, 0);
        fdScriptEnd();
        return;
    }
}

const CUE *scGetCues(void)
{
    return SceneCues;
}

static Uint8 EasternAlhafraWaveTableIndex[];

// Each VBlank, starts DMA 0 copying the finished table of the water's line
// offsets into BG1's vertical offset at each HBlank, while the other table is
// filled for the next tick.
static void  scEasternAlhafraStartWaveDMA(void)
{
    Uint16 *line = EasternAlhafraWaveLines[EasternAlhafraWaveTableIndex[0] ^ 1];
    volatile Uint16 *channel;

    REG_BG1VOFS  = line[0];
    channel      = REG_DMA0;
    channel[5]  &= ~DMA_START_TIMING_DRQ_REPEAT;
    channel[5]  &= ~DMA_ENABLE;
    line++;
    (void)channel[5];
    slDMAXCopy(line,
               (void *)&REG_BG1VOFS,
               DMA_HBLANK_HALFWORD_PER_LINE,
               (volatile Uint32 *)channel);
}

// Fills the other table: each line of the screen takes layer 2's vertical
// scroll plus a sine of up to 2 pixels that moves up the screen a line each
// tick.
static void scEasternAlhafraFillWaveLines(void)
{
    MAP_LAYER *layer = fdMapGridGetLayer(2);
    Uint16    *line;
    Sint32     i = 0;

    line         = EasternAlhafraWaveLines[EasternAlhafraWaveTableIndex[0] ^ 1];
    for (i = 0; i != DISPLAY_HEIGHT; i++)
    {
        *line++ =
            FIXEDtoINT(layer->y)
            + FIXEDtoINT_TWICE(slSin(
                ((Uint8)TickCount - i - FIXEDtoINT(layer->y) + DISPLAY_HEIGHT)
                << 9));
    }
    EasternAlhafraWaveTableIndex[0] ^= 1;
}

// The harbour's water ripples from the moment the scene starts: each line of
// the background layer BG1 is shifted up or down by up to 2 pixels along a wave
// that climbs the screen. A table of the lines is filled each tick and handed
// to an HBlank DMA in the VBlank pass.
static void scEasternAlhafraStartWave(void)
{
    slSetTickEvent(scEasternAlhafraFillWaveLines, EVENT_PASS_TICK);
    slSetTickEvent(scEasternAlhafraStartWaveDMA, EVENT_PASS_VBLANK);
}

static void scPillarPlace(const Uint16 *list);

// Sets up the harbour: the rippling water; once the workers have fetched the
// mayor, the ship gone from the pier with all the junk, and until Briggs has
// sailed off, the people his pirates knocked down lying at the pier's foot; the
// mayor finding the ship gone, when the party comes back after Briggs sails
// off; and the junk the party has sunk, the Lashed rope, the ropes to the stake
// and the stake.
Sint32      scInit(void)
{
    ACTOR *actor;
    Sint32 flag;

    FieldStateWork->transition = SCENE_TRANSITION(TRANSITION_BACKDROP_FADE, 0);
    scEasternAlhafraStartWave();
    fdActorGet(MainRoutineStateWork.leaderActorId)->priorityFlags |=
        ACTOR_PRIORITY_IGNORES_RISES;
    if (fdScriptGetFlag(FLAG_ALHAFRA_MAST_CLEARED) != 0)
    {
        if (fdScriptGetFlag(FLAG_WORKERS_TOLD_MAYOR) != 0
            && fdScriptGetFlag(FLAG_ALHAFRA_SHIP_GONE) == 0)
        {
            fdActorSetPos(ACTOR_YOUNG_MAN_KNOCKED_DOWN, 184, 616);
            fdActorSetPos(ACTOR_MAN_KNOCKED_DOWN, 136, 600);
            fdActorSetPos(ACTOR_FIRST_WORKER, 168, 584);
            fdActorFaceDirection(ACTOR_FIRST_WORKER, FACING_SOUTH, 0);
            fdActorFallOverWithAnimationById(
                ACTOR_YOUNG_MAN_KNOCKED_DOWN, 0, ANIM_LYING_DOWN);
            Call3(fdActorFallOverWithAnimationById,
                  ACTOR_MAN_KNOCKED_DOWN,
                  FACING_WEST,
                  ANIM_LYING_DOWN);
            fdActorFallOverWithAnimationById(
                ACTOR_FIRST_WORKER, 0, ANIM_LYING_DOWN);
            fdActorSetPos(ACTOR_ALHAFRAS_MAYOR, 112, 432);
            fdActorSetPos(ACTOR_JIYA, 176, 408);
            fdActorSetPos(ACTOR_SECOND_WORKER, 152, 376);
            fdActorFaceDirection(ACTOR_SECOND_WORKER, FACING_SOUTH, 0);
            scFieldActorSetSpriteRotationById(ACTOR_ALHAFRAS_MAYOR,
                                              DEGtoANG(90));
            fdActorSetSpriteFlags(fdActorGet(ACTOR_ALHAFRAS_MAYOR), 0);
            scFieldActorSetSpriteRotationById(ACTOR_JIYA, TRIG_TURN * 3 / 4);
            fdActorSetSpriteFlags(fdActorGet(ACTOR_JIYA), 0);
            scFieldActorSetSpriteRotationById(ACTOR_SECOND_WORKER,
                                              DEGtoANG(90));
            fdActorSetSpriteFlags(fdActorGet(ACTOR_SECOND_WORKER), 0);
            fdActorSetAnimation(ACTOR_ALHAFRAS_MAYOR, ANIM_LYING_DOWN);
            fdActorSetAnimation(ACTOR_JIYA, ANIM_LYING_DOWN);
            fdActorSetAnimation(ACTOR_SECOND_WORKER, ANIM_LYING_DOWN);
        }
        // Once the workers have fetched the mayor the ship is gone from the
        // pier: open water, kept on the map outside the room, is copied over
        // it, and the posts, crates and log go too. The first copy covers the
        // ship and its sail; the second the same square amidships in layer 1,
        // whose metatiles the map numbers from 64 across, from 176 to 336
        // pixels across and 240 to 400 down. The last gives the metatile east
        // of the pier's (10, 24), where the ship lay alongside, the pier's
        // height: 32 pixels where it was 40.
        if (fdScriptGetFlag(FLAG_WORKERS_TOLD_MAYOR) != 0)
        {
            fdMapGridCopyMetatilesLayered(40, 0, 24, 31, 11, 6);
            fdMapGridCopyMetatilesLayered(84, 15, 10, 10, 75, 15);
            fdMapGridCopyMetatileAttributes(10, 24, 1, 1, 11, 24);
            fdActorSetPos(ACTOR_SECOND_ROPE_POST, 0, 0);
            fdActorSetPos(ACTOR_ROPE_POST, 0, 0);
            fdActorSetPos(ACTOR_DOCK_CRATE, 0, 0);
            fdActorSetPos(ACTOR_SAIL_CRATE, 0, 0);
            fdActorSetPos(ACTOR_LOG, 0, 0);
        }
    }
    if (MainRoutineStateWork.entrance == ENTRANCE_AFTER_SHIP_STOLEN)
    {
        MainRoutineStateWork.returnEntrance = 1;
        MainRoutineStateWork.entrance       = 1;
        fdActorSetPos(ACTOR_FELIX, 136, 552);
        fdActorSetPos(ACTOR_KRADEN, 120, 552);
        fdActorSetPos(ACTOR_YOUNG_MAN_KNOCKED_DOWN, 184, 616);
        fdActorSetPos(ACTOR_MAN_KNOCKED_DOWN, 136, 600);
        fdActorSetPos(ACTOR_FIRST_WORKER, 160, 584);
        scFieldActorSetSpriteRotationById(ACTOR_YOUNG_MAN_KNOCKED_DOWN,
                                          DEGtoANG(90));
        fdActorSetSpriteFlags(fdActorGet(ACTOR_YOUNG_MAN_KNOCKED_DOWN), 0);
        scFieldActorSetSpriteRotationById(ACTOR_MAN_KNOCKED_DOWN,
                                          TRIG_TURN * 3 / 4);
        fdActorSetSpriteFlags(fdActorGet(ACTOR_MAN_KNOCKED_DOWN), 0);
        scFieldActorSetSpriteRotationById(ACTOR_FIRST_WORKER, DEGtoANG(90));
        fdActorSetSpriteFlags(fdActorGet(ACTOR_FIRST_WORKER), 0);
        scFieldActorSetSpritePriority(ACTOR_JIYA, 2);
        scFieldActorSetSpritePriority(ACTOR_ALHAFRAS_MAYOR, 2);
        scFieldActorSetSpritePriority(ACTOR_SECOND_WORKER, 2);
        fdActorSetPos(ACTOR_ALHAFRAS_MAYOR, 160, 392);
        fdActorSetPos(ACTOR_JIYA, 176, 408);
        fdActorSetPos(ACTOR_SECOND_WORKER, 152, 376);
        scFieldActorSetSpriteRotationById(ACTOR_JIYA, TRIG_TURN * 3 / 4);
        fdActorSetSpriteFlags(fdActorGet(ACTOR_JIYA), 0);
        scFieldActorSetSpriteRotationById(ACTOR_SECOND_WORKER, DEGtoANG(90));
        fdActorSetSpriteFlags(fdActorGet(ACTOR_SECOND_WORKER), 0);
        fdActorFaceDirection(ACTOR_ALHAFRAS_MAYOR, FACING_NORTH_NORTHEAST, 0);
        fdActorFaceDirection(ACTOR_SECOND_WORKER, FACING_SOUTH, 0);
        fdActorSetAnimation(ACTOR_JIYA, ANIM_LYING_DOWN);
        fdActorSetAnimation(ACTOR_SECOND_WORKER, ANIM_LYING_DOWN);
        fdActorSetAnimation(ACTOR_YOUNG_MAN_KNOCKED_DOWN, ANIM_LYING_DOWN);
        fdActorSetAnimation(ACTOR_MAN_KNOCKED_DOWN, ANIM_LYING_DOWN);
        fdActorSetAnimation(ACTOR_FIRST_WORKER, ANIM_LYING_DOWN);
        scEasternAlhafraMayorFindsShipGone();
    }
    scEasternAlhafraPlaceClearedDebris();
    if (fdScriptGetFlag(FLAG_LOG_ROLLED) == 0)
        scPushTargetFillRectangle(ACTOR_LOG);
    fdRopeInit();
    fdRopePlace(0,
                FLAG_EASTERN_ALHAFRA_ROPE_LASHED,
                ACTOR_ROPE_POST,
                ACTOR_SECOND_ROPE_POST);
    fdActorGet(ACTOR_ROPE_POST)->priorityFlags |= ACTOR_PRIORITY_IGNORES_RISES;
    fdActorGet(ACTOR_SECOND_ROPE_POST)->priorityFlags |=
        ACTOR_PRIORITY_IGNORES_RISES;
    fdTightropeInit();
    fdTightropePlace(0, ACTOR_TIGHTROPE_START, ACTOR_TIGHTROPE_END);
    fdActorSetSpriteFlags(fdActorGet(ACTOR_TIGHTROPE_START), 0);
    fdActorSetSpriteFlags(fdActorGet(ACTOR_TIGHTROPE_END), 0);
    scPillarPlace(EasternAlhafraPoundStakes);
    fdActorSetSpriteFlags(fdActorGet(ACTOR_STAKE), 0);
    flag = fdScriptGetFlag(FLAG_EASTERN_ALHAFRA_STAKE_POUNDED);
    if (flag == 0)
    {
        actor                  = fdActorGet(ACTOR_FIRST_STAKE_ROPE_START);
        actor->collisionFlags |= ACTOR_NOT_TARGETED;
        actor                  = fdActorGet(ACTOR_FIRST_STAKE_ROPE_END);
        actor->motionFlags     = flag;
        actor->y.fixed         = toFIXED(16);
        fdTightropePlace(
            1, ACTOR_FIRST_STAKE_ROPE_START, ACTOR_FIRST_STAKE_ROPE_END);
        fdTightropeSettle(1);
        actor                  = fdActorGet(ACTOR_SECOND_STAKE_ROPE_START);
        actor->collisionFlags |= ACTOR_NOT_TARGETED;
        actor                  = fdActorGet(ACTOR_SECOND_STAKE_ROPE_END);
        actor->motionFlags     = flag;
        actor->y.fixed         = toFIXED(16);
        fdTightropePlace(
            2, ACTOR_SECOND_STAKE_ROPE_START, ACTOR_SECOND_STAKE_ROPE_END);
    }
    actor = fdActorGet(ACTOR_ROCK_UNDER_LOG);
    fdActorSetSpriteFlags(actor, 0);
    actor = fdActorGet(ACTOR_EAST_POLE_ROCK);
    fdActorSetSpriteFlags(actor, 0);
    scFieldActorSetSpritePriority(ACTOR_DOCK_CRATE, 2);
    // The sailor who paid for the ship can never be pushed
    // (fdLeaderCanPushObjectAhead refuses an actor whose sceneCount is set).
    fdActorGet(ACTOR_SAILOR_WHO_PAID_FOR_THE_SHIP)->sceneCount = 1;
    if (fdScriptGetFlag(FLAG_BRIGGS_CAUGHT) != 0
        && fdScriptGetFlag(FLAG_ALHAFRA_MAST_CLEARED) == 0)
    {
        fdActorSetPos(ACTOR_BRIGGS, 0, 0);
        fdActorSetPos(ACTOR_CHAUCHA, 0, 0);
        fdActorSetPos(ACTOR_EOLEO, 0, 0);
        fdActorSetPos(ACTOR_ALHAFRAS_MAYOR, 0, 0);
    }
    return 0;
}

Sint32 scPrepareMap(void)
{
    return 0;
}

// Puts the log and crates the party has sunk under the water, where Felix can
// hop across the crates, takes the sunk rocks away, and once the block is Burst
// clears its metatiles from the mast's tip.
static void scEasternAlhafraPlaceClearedDebris(void)
{
    ACTOR *actor;

    if (fdScriptGetFlag(FLAG_LOG_ROLLED))
    {
        actor = fdActorGet(ACTOR_LOG);
        fdActorSetPos(ACTOR_LOG, 336, 536);
        fdActorSetAnimation(ACTOR_LOG, ANIM_LOG_FLOAT);
        actor->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;
        actor->motionFlags    = ACTOR_FALLS;
        actor->velocityY      = 0;
        actor->y.fixed        = -toFIXED(4);
        actor->groundHeight   = -toFIXED(4);
        scFieldMapGridSetMetatileBehavior(toFIXED(336), toFIXED(528), 2, 0);
        scFieldMapGridSetMetatileBehavior(toFIXED(336), toFIXED(528), 0, 0);
        scFieldMapGridSetMetatileBehavior(toFIXED(352), toFIXED(528), 0, 0);
    }
    if (fdScriptGetFlag(FLAG_ROCK_UNDER_LOG_SUNK))
    {
        fdActorSetPos(ACTOR_ROCK_UNDER_LOG, 0, 0);
    }
    if (fdScriptGetFlag(FLAG_EAST_POLE_ROCK_SUNK))
    {
        fdActorSetPos(ACTOR_EAST_POLE_ROCK, 0, 0);
    }
    if (fdScriptGetFlag(FLAG_DOCK_CRATE_SUNK))
    {
        actor = fdActorGet(ACTOR_DOCK_CRATE);
        fdActorSetPos(ACTOR_DOCK_CRATE, 504, 520);
        fdActorSetAnimation(ACTOR_DOCK_CRATE, ANIM_CRATE_SUNK);
        actor->collisionFlags  = 0;
        actor->priorityFlags  |= ACTOR_PRIORITY_UNDERFOOT;
        scFieldMapGridSetMetatileBehavior(actor->x.fixed, actor->z.fixed, 0, 0);
        fdMapGridSetMetatileAttributesAt(
            actor->x.fixed, actor->z.fixed, 0, MAP_METATILE_JUMP);
    }
    if (fdScriptGetFlag(FLAG_SAIL_CRATE_SUNK))
    {
        actor = fdActorGet(ACTOR_SAIL_CRATE);
        fdActorSetPos(ACTOR_SAIL_CRATE, 408, 536);
        fdActorSetAnimation(ACTOR_SAIL_CRATE, ANIM_CRATE_SUNK);
        actor->collisionFlags  = 0;
        actor->priorityFlags  |= ACTOR_PRIORITY_UNDERFOOT;
        scFieldMapGridSetMetatileBehavior(actor->x.fixed, actor->z.fixed, 0, 0);
        fdMapGridSetMetatileAttributesAt(
            actor->x.fixed, actor->z.fixed, 0, MAP_METATILE_JUMP);
    }
    if (fdScriptGetFlag(FLAG_ALHAFRA_MAST_CLEARED))
    {
        fdMapGridCopyMetatiles(32, 24, 2, 2, 30, 24);
    }
}

// The first time Felix comes aboard and walks by the cabin door, the party
// lines up at the deck's edge to watch the Champa sailors at the mast: "It's...
// It's no use!" They grumble that the junk has to come off the mast, the rope
// has to be untangled and the huge rock is beyond them, and that they can do
// nothing until Zack finishes the canoe.
static void scEasternAlhafraOverhearWorkers(void)
{
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    scFieldScriptSetMessageId((Sint32)MsgItSIt);
    fdCameraSetSpeed(4);
    // "It's... It's no use!"
    scFieldScriptShowMessageThenWait(ACTOR_SAILOR_GIVING_UP, 0, 10);
    fdActorWalkToAndWait(ACTOR_FELIX, 232, 392);
    scFieldActorLaunchFromLeader(ACTOR_KRADEN, 0, -16, FACING_SOUTHEAST);
    scFieldActorLaunchFromLeader(ACTOR_JENNA, 0, 0, FACING_SOUTHEAST);
    scFieldActorLaunchFromLeader(ACTOR_SHEBA, 0, 16, FACING_SOUTHEAST);
    fdActorWalkByAndWait(ACTOR_FELIX, 16, 0);
    fdActorFaceDirection(ACTOR_FELIX, FACING_SOUTHEAST, 0);
    scFieldScriptWait(30);
    scScriptCameraMoveToActor(ACTOR_SAILOR_GIVING_UP, 1);
    fdCameraWaitForArrival();
    scFieldScriptWait(10);
    fdActorRunRepeatedMotion(ACTOR_SAILOR_GIVING_UP, 2);
    scFieldScriptWait(10);
    // "The mast just won't budge, no matter how many people we get to help us!"
    scFieldScriptShowMessageThenWait(ACTOR_SAILOR_GIVING_UP, 0, 10);
    scScriptCameraMoveToActor(ACTOR_SAILOR_WHO_PAID_FOR_THE_SHIP, 1);
    fdCameraWaitForArrival();
    scFieldScriptWait(10);
    scFieldActorJump(ACTOR_SAILOR_WHO_PAID_FOR_THE_SHIP, 6, 15);
    scFieldActorJump(ACTOR_SAILOR_WHO_PAID_FOR_THE_SHIP, 6, 23);
    // "We're going to have to get all this junk off the mast first."
    scFieldScriptShowMessageThenWait(ACTOR_SAILOR_WHO_PAID_FOR_THE_SHIP, 0, 10);
    fdActorFaceDirection(ACTOR_SAILOR_GIVING_UP, FACING_SOUTHEAST, 0);
    fdActorFaceDirection(ACTOR_SAILOR_WAITING_FOR_HIS_PAL, FACING_SOUTHEAST, 0);
    fdActorFaceDirection(
        ACTOR_SAILOR_LONGING_FOR_CHAMPA, FACING_SOUTH_SOUTHWEST, 0);
    scFieldScriptWait(20);
    scScriptCameraMoveToActor(ACTOR_SAIL_CRATE, 1);
    fdCameraWaitForArrival();
    scFieldScriptWait(10);
    // "If we could just get some decent footing, we could have this thing..."
    scFieldScriptShowMessageThenWait(ACTOR_SAILOR_WHO_PAID_FOR_THE_SHIP, 0, 10);
    scScriptCameraMoveToActor(ACTOR_SAILOR_WAITING_FOR_HIS_PAL, 1);
    fdCameraWaitForArrival();
    scFieldScriptWait(10);
    fdActorSetAnimationAndWait(ACTOR_SAILOR_WAITING_FOR_HIS_PAL,
                               ANIM_SHAKE_HEAD);
    // "There's more to it than that, though..."
    scFieldScriptShowMessageThenWait(ACTOR_SAILOR_WAITING_FOR_HIS_PAL, 0, 10);
    fdActorFaceDirection(ACTOR_SAILOR_WAITING_FOR_HIS_PAL, FACING_NORTHEAST, 0);
    scFieldScriptWait(20);
    scScriptCameraMoveToActor(ACTOR_SAILOR_LONGING_FOR_CHAMPA, 1);
    fdCameraWaitForArrival();
    scFieldScriptWait(10);
    fdActorFaceDirection(ACTOR_SAILOR_LONGING_FOR_CHAMPA, FACING_NORTHEAST, 0);
    scFieldScriptWait(30);
    fdActorSetAnimationAndWait(ACTOR_SAILOR_LONGING_FOR_CHAMPA, ANIM_NOD);
    scFieldScriptWait(10);
    // "We still have to do something about that rope over there."
    scFieldScriptShowMessageThenWait(ACTOR_SAILOR_LONGING_FOR_CHAMPA, 0, 10);
    fdActorFaceDirection(ACTOR_SAILOR_GIVING_UP, FACING_EAST, 0);
    fdActorFaceDirection(
        ACTOR_SAILOR_WHO_PAID_FOR_THE_SHIP, FACING_NORTH_NORTHEAST, 0);
    scFieldScriptWait(20);
    scScriptCameraMoveToActor(ACTOR_STAKE, 1);
    fdCameraWaitForArrival();
    scFieldScriptWait(10);
    // "Untangling that'll be a piece of cake, once we get a boat we can use..."
    scFieldScriptShowMessageThenWait(ACTOR_SAILOR_LONGING_FOR_CHAMPA, 0, 10);
    scScriptCameraMoveToActor(ACTOR_SAILOR_GIVING_UP, 1);
    fdCameraWaitForArrival();
    scFieldScriptWait(10);
    fdActorShowEmote(ACTOR_SAILOR_GIVING_UP, EMOTE_IN_FRONT | EMOTE_SCOWL, 40);
    // "Oh, yeah... A piece of cake... Except for that huge rock over there!"
    scFieldScriptShowMessageThenWait(ACTOR_SAILOR_GIVING_UP, 0, 10);
    fdCameraMoveTo(488, 0, 416, 1);
    fdCameraWaitForArrival();
    scFieldScriptWait(20);
    fdActorShowEmote(
        ACTOR_SAILOR_WHO_PAID_FOR_THE_SHIP, EMOTE_IN_FRONT | EMOTE_WINCE, 50);
    fdActorFaceDirection(ACTOR_SAILOR_WHO_PAID_FOR_THE_SHIP, FACING_EAST, 0);
    scFieldScriptWait(20);
    // "Oh yeah... The rock..."
    scFieldScriptShowMessageThenWait(ACTOR_SAILOR_WHO_PAID_FOR_THE_SHIP, 0, 10);
    fdActorFaceDirection(ACTOR_SAILOR_WAITING_FOR_HIS_PAL, FACING_EAST, 0);
    fdActorFaceDirection(ACTOR_SAILOR_LONGING_FOR_CHAMPA, FACING_SOUTHEAST, 0);
    scFieldScriptWait(20);
    scFieldActorStartRepeatedMotion(ACTOR_SAILOR_LONGING_FOR_CHAMPA, 3);
    fdActorSetAttachedEffect(ACTOR_SAILOR_LONGING_FOR_CHAMPA,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    scFieldScriptWait(40);
    // "How are we supposed to get the mast out from under that thing? It's..."
    scFieldScriptShowMessageThenWait(ACTOR_SAILOR_LONGING_FOR_CHAMPA, 0, 10);
    fdCameraMoveTo(392, 16, 416, 1);
    fdCameraWaitForArrival();
    scFieldScriptWait(20);
    fdActorSetAnimationAndWait(ACTOR_SAILOR_WAITING_FOR_HIS_PAL,
                               ANIM_SHAKE_HEAD);
    // "There's no way we're gonna move it by ourselves..."
    scFieldScriptShowMessageThenWait(ACTOR_SAILOR_WAITING_FOR_HIS_PAL, 0, 10);
    fdActorFaceDirection(ACTOR_SAILOR_WHO_PAID_FOR_THE_SHIP, FACING_WEST, 0);
    scFieldScriptWait(30);
    fdActorShowEmote(
        ACTOR_SAILOR_GIVING_UP, EMOTE_IN_FRONT | EMOTE_ELLIPSIS, 0);
    fdActorShowEmote(
        ACTOR_SAILOR_WHO_PAID_FOR_THE_SHIP, EMOTE_IN_FRONT | EMOTE_ELLIPSIS, 0);
    fdActorShowEmote(
        ACTOR_SAILOR_LONGING_FOR_CHAMPA, EMOTE_IN_FRONT | EMOTE_ELLIPSIS, 50);
    scFieldScriptWait(20);
    fdActorRunRepeatedMotion(ACTOR_SAILOR_LONGING_FOR_CHAMPA, 2);
    scFieldScriptWait(10);
    fdActorFaceDirection(
        ACTOR_SAILOR_LONGING_FOR_CHAMPA, FACING_SOUTH_SOUTHWEST, 0);
    scFieldScriptWait(20);
    // "Well, either way, we can't do anything until Zack finishes the canoe."
    scFieldScriptShowMessageThenWait(ACTOR_SAILOR_LONGING_FOR_CHAMPA, 0, 20);
    fdActorSetAnimation(ACTOR_SAILOR_GIVING_UP, ANIM_NOD);
    fdActorSetAnimation(ACTOR_SAILOR_WHO_PAID_FOR_THE_SHIP, ANIM_NOD);
    fdActorSetAnimationAndWait(ACTOR_SAILOR_WAITING_FOR_HIS_PAL, ANIM_NOD);
    scFieldScriptWait(20);
    fdActorFaceDirection(ACTOR_SAILOR_GIVING_UP, FACING_EAST, 0);
    fdActorFaceDirection(
        ACTOR_SAILOR_WHO_PAID_FOR_THE_SHIP, FACING_SOUTH_SOUTHWEST, 0);
    fdActorFaceDirection(ACTOR_SAILOR_WAITING_FOR_HIS_PAL, FACING_NORTH, 0);
    fdActorFaceDirection(ACTOR_SAILOR_LONGING_FOR_CHAMPA, FACING_NORTHEAST, 0);
    scFieldScriptWait(20);
    scScriptCameraMoveToActor(MainRoutineStateWork.leaderActorId, 1);
    fdCameraWaitForArrival();
    scFieldScriptWait(20);
    scActorRejoinLeader(ACTOR_JENNA);
    scActorRejoinLeader(ACTOR_SHEBA);
    scActorRejoinLeader(ACTOR_KRADEN);
    scScriptCameraFollowActor(MainRoutineStateWork.leaderActorId, 1);
    fdCameraWaitForArrival();
    fdScriptEnd();
}

// After Briggs is caught, when Felix crosses the deck from the cabin door
// (metatiles (14, 26) to (18, 26)), Kraden asks: "You do plan to help with the
// mast, right?" Sheba and Jenna talk it over, and the party agrees to get to
// work. It happens once, and not after the mast is clear.
static void scEasternAlhafraAskToHelpWithMast(void)
{
    if (fdScriptGetFlag(FLAG_BRIGGS_CAUGHT) == 0)
        return;
    if (fdScriptGetFlag(FLAG_ALHAFRA_MAST_CLEARED) != 0)
        return;
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    scFieldScriptSetMessageId((Sint32)MsgYouDoPlan);
    fdScriptSetFlag(FLAG_ASKED_TO_HELP);
    fdActorWalkToAndWait(ACTOR_FELIX, 264, 448);
    scFieldActorLaunchFromLeader(ACTOR_KRADEN, 0, -16, FACING_SOUTH);
    scFieldActorLaunchFromLeader(ACTOR_JENNA, 16, 0, FACING_WEST);
    scFieldActorLaunchFromLeader(ACTOR_SHEBA, 16, -16, FACING_SOUTHWEST);
    if (fdScriptGetFlag(FLAG_IN_PARTY(ACTOR_PIERS)) != 0)
    {
        scFieldActorLaunchFromLeader(ACTOR_PIERS, 8, 16, FACING_NORTH);
    }
    scFieldActorWaitForMoveById(ACTOR_SHEBA);
    fdActorFaceDirection(ACTOR_FELIX, FACING_EAST, 0);
    scFieldScriptWait(20);
    fdActorSetAnimationAndWait(ACTOR_KRADEN, ANIM_NOD);
    scFieldScriptWait(10);
    // "You do plan to help with the mast, right?"
    scFieldScriptShowMessageThenWait(ACTOR_KRADEN, 0, 10);
    fdActorFaceDirection(ACTOR_FELIX, FACING_NORTH, 0);
    scFieldScriptWait(20);
    fdActorShowEmote(ACTOR_SHEBA, EMOTE_IN_FRONT | EMOTE_WINCE, 30);
    // "Not even Briggs and his pirates could fix that mast. How are we..."
    scFieldScriptShowMessageThenWait(ACTOR_SHEBA, 0, 10);
    fdActorFaceDirection(ACTOR_JENNA, FACING_NORTH, 0);
    scFieldScriptWait(10);
    // "They need our help... We at least have to try..."
    scFieldScriptShowMessageThenWait(ACTOR_JENNA, 0, 10);
    fdActorFaceDirection(ACTOR_JENNA, FACING_WEST, 0);
    scFieldScriptWait(10);
    // "Isn't that right, Felix?"
    scFieldScriptShowMessageThenWait(ACTOR_JENNA, 0, 10);
    fdActorFaceDirection(ACTOR_FELIX, FACING_EAST, 0);
    scFieldScriptWait(20);
    fdActorSetAnimationAndWait(ACTOR_FELIX, ANIM_NOD);
    scFieldScriptWait(30);
    fdActorShowEmote(ACTOR_KRADEN, EMOTE_IN_FRONT | EMOTE_LIGHT_BULB, 30);
    // "Well then, we'd better get right to it, hadn't we?"
    scFieldScriptShowMessageThenWait(ACTOR_KRADEN, 0, 10);
    if (fdScriptGetFlag(FLAG_IN_PARTY(ACTOR_PIERS)) != 0)
    {
        scActorRejoinLeader(ACTOR_PIERS);
    }
    scActorRejoinLeader(ACTOR_JENNA);
    scActorRejoinLeader(ACTOR_SHEBA);
    scActorRejoinLeader(ACTOR_KRADEN);
    fdScriptEnd();
}

// Once the dock crate has sunk and only the huge block is left, while no one in
// the party has Burst, Kraden asks: "Are you finished here, Felix?" Sheba and
// Jenna differ over giving up; without Piers, Kraden muses on asking the
// Madrans for their ship, and the party moves on.
static void scEasternAlhafraAskIfFinished(void)
{
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    scFieldScriptSetMessageId((Sint32)MsgAreYouFinished);
    fdActorWalkToAndWait(ACTOR_FELIX, 232, 392);
    scFieldActorLaunchFromLeader(ACTOR_KRADEN, 0, -16, FACING_SOUTH);
    scFieldActorLaunchFromLeader(ACTOR_JENNA, 16, 0, FACING_WEST);
    scFieldActorLaunchFromLeader(ACTOR_SHEBA, 16, -16, FACING_SOUTHWEST);
    if (fdScriptGetFlag(FLAG_IN_PARTY(ACTOR_PIERS)) != 0)
    {
        scFieldActorLaunchFromLeader(ACTOR_PIERS, 8, 16, FACING_NORTH);
    }
    scFieldActorWaitForMoveById(ACTOR_SHEBA);
    fdActorFaceDirection(ACTOR_FELIX, FACING_NORTH, 0);
    scFieldScriptWait(20);
    fdActorRunRepeatedMotion(ACTOR_KRADEN, 2);
    scFieldScriptWait(10);
    // "Are you finished here, Felix?"
    fdScriptOpenMessage(ACTOR_KRADEN, 0);
    if (scFieldScriptAskYesNoWithActorAnimation(ACTOR_FELIX, 0) == 0)
    {
        scFieldScriptWait(20);
        fdActorShowEmote(ACTOR_SHEBA, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 30);
        // "Wait, you wanted to do this, and now you're telling me we should
        // just give up?"
        scFieldScriptShowMessageThenWait(ACTOR_SHEBA, 0, 10);
        fdActorFaceDirection(ACTOR_FELIX, FACING_NORTHEAST, 0);
        fdActorFaceDirection(ACTOR_JENNA, FACING_NORTH, 0);
        scFieldScriptWait(10);
        fdActorSetAnimationAndWait(ACTOR_JENNA, ANIM_SHAKE_HEAD);
        // "I just don't see how much more help we can be here, Sheba."
        scFieldScriptShowMessageThenWait(ACTOR_JENNA, 0, 10);
        FieldStateWork->msg += 2;
    }
    else
    {
        FieldStateWork->msg += 2;
        scFieldScriptWait(40);
        fdActorSetAnimationAndWait(ACTOR_SHEBA, ANIM_NOD);
        fdActorFaceDirection(ACTOR_FELIX, FACING_NORTHEAST, 0);
        scFieldScriptWait(20);
        // "Oh, don't be ridiculous! We've already done so much."
        scFieldScriptShowMessageThenWait(ACTOR_SHEBA, 0, 10);
        fdActorSetAnimationAndWait(ACTOR_JENNA, ANIM_SHAKE_HEAD);
        // "I know how you feel, but there's nothing else we can do right now."
        scFieldScriptShowMessageThenWait(ACTOR_JENNA, 0, 10);
    }
    if (fdScriptGetFlag(FLAG_IN_PARTY(ACTOR_PIERS)) != 0)
    {
        fdActorFaceDirection(ACTOR_FELIX, FACING_NORTH, 0);
        fdActorFaceDirection(ACTOR_JENNA, FACING_NORTHWEST, 0);
        fdActorFaceDirectionAndWait(ACTOR_SHEBA, FACING_WEST);
        scFieldScriptWait(10);
    }
    else
    {
        scFieldActorShowEmote(ACTOR_KRADEN, EMOTE_IN_FRONT | EMOTE_WINCE, 30);
        // "So... Maybe we should start searching for another ship then..."
        scFieldScriptShowMessageThenWait(ACTOR_KRADEN, 0, 10);
        fdActorFaceDirection(ACTOR_FELIX, FACING_NORTH, 0);
        fdActorFaceDirection(ACTOR_JENNA, FACING_NORTHWEST, 0);
        fdActorFaceDirection(ACTOR_SHEBA, FACING_WEST, 0);
        scFieldScriptWait(30);
        fdActorShowEmote(ACTOR_KRADEN, EMOTE_IN_FRONT | EMOTE_QUESTION, 30);
        fdActorSetAnimationAndWait(ACTOR_KRADEN, ANIM_SHAKE_HEAD);
        // "...Not that I was planning on "borrowing" the Madran's ship!"
        scFieldScriptShowMessageThenWait(ACTOR_KRADEN, 0, 10);
        scFieldActorShowEmote(
            ACTOR_KRADEN, EMOTE_IN_FRONT | EMOTE_SWEAT_DROP, 30);
        // "Although...I did plan on asking them if we could use it once we got
        // back to Madra..."
        scFieldScriptShowMessageThenWait(ACTOR_KRADEN, 0, 10);
        fdActorFaceDirection(ACTOR_JENNA, FACING_NORTH, 0);
        fdActorFaceDirection(ACTOR_SHEBA, FACING_SOUTH, 0);
        scFieldScriptWait(40);
        fdActorFaceDirection(ACTOR_JENNA, FACING_NORTHWEST, 0);
        fdActorFaceDirection(ACTOR_SHEBA, FACING_WEST, 0);
        scFieldScriptWait(10);
        fdActorSetAnimationAndWait(ACTOR_KRADEN, ANIM_SHAKE_HEAD);
        // "But it doesn't look like the ship will be leaving anytime soon."
        scFieldScriptShowMessageThenWait(ACTOR_KRADEN, 0, 10);
    }
    scFieldScriptSetMessageId((Sint32)MsgSoIThink);
    fdActorSetAnimationAndWait(ACTOR_KRADEN, ANIM_NOD);
    scFieldScriptWait(10);
    // "So I think maybe we should just forget about that and start on our..."
    scFieldScriptShowMessageThenWait(ACTOR_KRADEN, 0, 10);
    fdActorSetAnimation(ACTOR_PIERS, ANIM_NOD);
    fdActorSetAnimation(ACTOR_JENNA, ANIM_NOD);
    fdActorSetAnimation(ACTOR_SHEBA, ANIM_NOD);
    fdActorSetAnimationAndWait(ACTOR_FELIX, ANIM_NOD);
    scFieldScriptWait(10);
    if (fdScriptGetFlag(FLAG_IN_PARTY(ACTOR_PIERS)) != 0)
    {
        scActorRejoinLeader(ACTOR_PIERS);
    }
    scActorRejoinLeader(ACTOR_JENNA);
    scActorRejoinLeader(ACTOR_SHEBA);
    scActorRejoinLeader(ACTOR_KRADEN);
    fdScriptEnd();
}

static Uint32 QuestionMarkScript[];

// Pops a "?" bubble up at (x, y, z), tilted by rotation, for the given ticks,
// as shared/question_mark_pop.c does but on sprite priority 1.
static void
scQuestionMarkPop(FIXED x, FIXED y, FIXED z, Uint16 rotation, Sint32 ticks)
{
    ACTOR *mark;
    SPR   *sprite;

    mark = scFieldActorCreate(SPRITE_EMOTE, x, y, z);
    if (mark != NULL)
    {
        sprite = mark->sprite;
        fdActorSelectAnimation(mark, EMOTE_QUESTION);
        fdActorStartScript(mark, QuestionMarkScript);
        fdActorSetSpritePriorityDirect(mark, 1);
        mark->motionFlags = 0;
        mark->wait        = ticks;
        sprite->flags     = 0;
        sprite->rotation  = rotation;
    }
}

#include "shared/actor_pop_question_marks.c"

// Heading off the ship once the block is Burst, Felix sees two workers below
// the ship find it gone: "Hey! That block on the mast has disappeared!" They
// run to tell the mayor, and Chaucha, brought by Eoleo, guesses the party did
// it and goes to tell Briggs.
static void scEasternAlhafraWorkersSeeBlockGone(void)
{
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    scFieldScriptSetMessageId((Sint32)MsgHeyThatBlock);
    fdActorSetSpeed(ACTOR_FIRST_WORKER, 2.8);
    fdActorSetSpeed(ACTOR_SECOND_WORKER, 2.8);
    fdActorSetSpeed(ACTOR_CHAUCHA, 1.8);
    fdActorSetSpeed(ACTOR_EOLEO, 1.8);
    fdActorSetPos(ACTOR_FIRST_WORKER, 328, 616);
    fdActorFaceDirection(ACTOR_FIRST_WORKER, FACING_NORTHEAST, 0);
    fdActorSetPos(ACTOR_SECOND_WORKER, 296, 616);
    fdActorFaceDirection(ACTOR_SECOND_WORKER, FACING_NORTHEAST, 0);
    // "Hey! That block on the mast has disappeared!"
    scFieldScriptShowMessageThenWait(ACTOR_FIRST_WORKER, 0, 10);
    fdActorFaceDirection(ACTOR_FELIX, FACING_SOUTH, 0);
    fdCameraMoveTo(328, CAMERA_KEEP, 632, 1);
    fdCameraWaitForArrival();
    scFieldScriptWait(20);
    scFieldActorStartRepeatedMotion(ACTOR_FIRST_WORKER, 3);
    fdActorSetAttachedEffect(ACTOR_FIRST_WORKER,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    scFieldScriptWait(50);
    scFieldActorShowEmote(
        ACTOR_SECOND_WORKER, EMOTE_IN_FRONT | EMOTE_WINCE, 30);
    // "Hey! Now, we can raise the mast and use the sail again!"
    scFieldScriptShowMessageThenWait(ACTOR_FIRST_WORKER, 0, 10);
    fdActorFaceDirection(ACTOR_FIRST_WORKER, FACING_WEST, 0);
    scFieldScriptWait(20);
    fdActorSetAnimationAndWait(ACTOR_FIRST_WORKER, ANIM_NOD);
    scFieldScriptWait(10);
    // "Hey, mate, let's go tell the mayor the good news!"
    scFieldScriptShowMessageThenWait(ACTOR_FIRST_WORKER, 0, 10);
    fdActorFaceDirection(ACTOR_SECOND_WORKER, FACING_EAST, 0);
    scFieldScriptWait(20);
    fdActorSetAnimationAndWait(ACTOR_SECOND_WORKER, ANIM_NOD);
    scFieldScriptWait(10);
    // "Yeah, let's do that!"
    scFieldScriptShowMessageThenWait(ACTOR_FIRST_WORKER, 0, 10);
    fdActorFaceDirection(ACTOR_SECOND_WORKER, FACING_WEST, 0);
    scFieldScriptWait(10);
    fdActorWalkBy(ACTOR_FIRST_WORKER, -160, 0);
    fdActorWalkByAndWait(ACTOR_SECOND_WORKER, -160, 0);
    fdActorSetPos(ACTOR_FIRST_WORKER, 0, 0);
    fdActorSetPos(ACTOR_SECOND_WORKER, 0, 0);
    scFieldScriptWait(30);
    fdActorSetPos(ACTOR_CHAUCHA, 264, 384);
    fdActorFaceDirection(ACTOR_CHAUCHA, FACING_EAST, 0);
    fdActorSetPos(ACTOR_EOLEO, 280, 392);
    fdActorFaceDirection(ACTOR_EOLEO, FACING_EAST, 0);
    fdActorSetPos(ACTOR_FELIX, 232, 384);
    fdActorFaceDirection(ACTOR_FELIX, FACING_EAST, 0);
    // "Baba babubu!!"
    scFieldScriptShowMessageThenWait(ACTOR_EOLEO, 0, 10);
    // "What is it, Eoleo? What are you so excited about?"
    scFieldScriptShowMessageThenWait(ACTOR_CHAUCHA, 0, 10);
    // "Baba babubu!"
    scFieldScriptShowMessageThenWait(ACTOR_EOLEO, 0, 10);
    // "It's true! The block that was pinning the mast down is gone!"
    scFieldScriptShowMessageThenWait(ACTOR_CHAUCHA, 0, 10);
    fdCameraMoveTo(264, CAMERA_KEEP, 392, 1);
    fdCameraWaitForArrival();
    scFieldScriptWait(20);
    fdActorWalkByAndWait(ACTOR_CHAUCHA, -16, 0);
    scFieldScriptWait(20);
    // "You were the ones who did it, weren't you?"
    fdScriptOpenMessage(ACTOR_CHAUCHA, 0);
    if (scFieldScriptAskYesNoWithActorAnimation(ACTOR_FELIX, 0) == 0)
    {
        scFieldScriptWait(20);
        fdActorSetAnimationAndWait(ACTOR_CHAUCHA, ANIM_NOD);
        scFieldScriptWait(10);
        // "I knew you would do it someday."
        scFieldScriptShowMessageThenWait(ACTOR_CHAUCHA, 0, 10);
        FieldStateWork->msg += 1;
    }
    else
    {
        scFieldScriptWait(40);
        fdActorSetAnimationAndWait(ACTOR_CHAUCHA, ANIM_SHAKE_HEAD);
        scFieldScriptWait(10);
        FieldStateWork->msg += 1;
        // "But, of course, I also know that you didn't do it for our benefit."
        scFieldScriptShowMessageThenWait(ACTOR_CHAUCHA, 0, 10);
    }
    fdActorFaceDirection(ACTOR_CHAUCHA, FACING_EAST, 0);
    scFieldScriptWait(20);
    fdActorFaceDirection(ACTOR_EOLEO, FACING_WEST, 0);
    scFieldScriptWait(30);
    // "Still, Briggs will be pleased when he hears about this."
    scFieldScriptShowMessageThenWait(ACTOR_CHAUCHA, 0, 10);
    scFieldActorShowEmote(ACTOR_EOLEO, EMOTE_IN_FRONT | EMOTE_SMILE, 45);
    scFieldActorJump(ACTOR_EOLEO, 6, 15);
    scFieldActorJump(ACTOR_EOLEO, 6, 23);
    scFieldScriptWait(10);
    fdActorSetAnimationAndWait(ACTOR_CHAUCHA, ANIM_NOD);
    scFieldScriptWait(10);
    // "Well then, let's go tell him!"
    scFieldScriptShowMessageThenWait(ACTOR_CHAUCHA, 0, 10);
    fdActorSetAnimationAndWait(ACTOR_EOLEO, ANIM_NOD);
    scFieldScriptWait(10);
    fdActorSetAnimationAndWait(ACTOR_EOLEO, ANIM_NOD);
    scFieldScriptWait(20);
    fdActorWalkByAndWait(ACTOR_CHAUCHA, 0, 8);
    scFieldActorWatchAndSetScript(ACTOR_FELIX, ACTOR_CHAUCHA);
    fdActorWalkBy(ACTOR_EOLEO, -96, 0);
    fdActorWalkByAndWait(ACTOR_CHAUCHA, -96, 0);
    fdActorWalkBy(ACTOR_CHAUCHA, 0, 80);
    fdActorWalkByAndWait(ACTOR_EOLEO, -32, 0);
    fdActorWalkByAndWait(ACTOR_EOLEO, 0, 80);
    scFieldActorStop(ACTOR_FELIX);
    fdActorSetPos(ACTOR_EOLEO, 0, 0);
    fdActorSetPos(ACTOR_CHAUCHA, 0, 0);
    scScriptCameraFollowActor(ACTOR_FELIX, 1);
    fdCameraWaitForArrival();
    fdScriptEnd();
}

// Walking down the pier toward town once the block is Burst (metatiles (8, 32)
// and (9, 32)), Felix meets the workers bringing the mayor and Jiya to see:
// "It's gone! That huge block is really gone!" The mayor sends the workers to
// gather the townspeople to raise the mast and invites the party back to his
// manor to rest, where a guard brings word that Briggs has escaped.
static void scEasternAlhafraWorkersTellMayor(void)
{
    if (fdScriptGetFlag(FLAG_ALHAFRA_MAST_CLEARED) == 0)
        return;
    fdScriptSetFlag(FLAG_WORKERS_TOLD_MAYOR);
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    scFieldScriptSetMessageId((Sint32)MsgIStillJust);
    fdCameraSetSpeed(4);
    fdActorSetPos(ACTOR_ALHAFRAS_MAYOR, 56, 632);
    fdActorFaceDirection(ACTOR_ALHAFRAS_MAYOR, FACING_EAST, 0);
    fdActorSetPos(ACTOR_JIYA, 56, 648);
    fdActorFaceDirection(ACTOR_JIYA, FACING_EAST, 0);
    fdActorSetPos(ACTOR_FIRST_WORKER, 48, 616);
    fdActorFaceDirection(ACTOR_FIRST_WORKER, FACING_EAST, 0);
    fdActorSetPos(ACTOR_SECOND_WORKER, 32, 608);
    fdActorFaceDirection(ACTOR_SECOND_WORKER, FACING_EAST, 0);
    scFieldScriptWait(10);
    // "I still just can't quite believe that the stone block on top of the..."
    scFieldScriptShowMessageThenWait(ACTOR_ALHAFRAS_MAYOR, 0, 10);
    fdCameraMoveTo(144, CAMERA_KEEP, 664, 1);
    scFieldScriptWait(10);
    fdActorSetSpeed(ACTOR_FIRST_WORKER, 1);
    fdActorSetSpeed(ACTOR_SECOND_WORKER, 1);
    fdActorSetSpeed(ACTOR_ALHAFRAS_MAYOR, 1);
    fdActorSetSpeed(ACTOR_JIYA, 1);
    fdActorWalkBy(ACTOR_ALHAFRAS_MAYOR, 32, 0);
    fdActorWalkBy(ACTOR_JIYA, 32, 0);
    fdActorWalkBy(ACTOR_FIRST_WORKER, 24, 24);
    fdActorWalkBy(ACTOR_SECOND_WORKER, 24, 24);
    scFieldActorWaitForMoveById(ACTOR_FIRST_WORKER);
    scFieldActorWaitForMoveById(ACTOR_SECOND_WORKER);
    fdActorFaceDirection(ACTOR_FIRST_WORKER, FACING_EAST, 0);
    fdActorFaceDirection(ACTOR_SECOND_WORKER, FACING_EAST, 0);
    fdCameraWaitForArrival();
    scFieldScriptWait(10);
    scFieldActorShowEmote(ACTOR_FIRST_WORKER, EMOTE_IN_FRONT | EMOTE_SCOWL, 0);
    scFieldActorShowEmote(ACTOR_FIRST_WORKER, EMOTE_IN_FRONT | EMOTE_SCOWL, 40);
    fdActorSetSpeed(ACTOR_FIRST_WORKER, 3);
    fdActorSetSpeed(ACTOR_SECOND_WORKER, 3);
    fdActorSetScript(ACTOR_FIRST_WORKER, EasternAlhafraFirstWorkerCheerScript);
    fdActorSetScript(ACTOR_SECOND_WORKER,
                     EasternAlhafraSecondWorkerCheerScript);
    scFieldActorWaitForScriptEndById(ACTOR_FIRST_WORKER);
    scFieldActorWaitForScriptEndById(ACTOR_SECOND_WORKER);
    scFieldScriptWait(10);
    fdActorRunRepeatedMotion(ACTOR_FIRST_WORKER, 2);
    // "I'm telling you, Mayor, I saw it with my own eyes! ...I mean, I..."
    scFieldScriptShowMessageThenWait(ACTOR_FIRST_WORKER, 0, 10);
    scFieldActorJump(ACTOR_SECOND_WORKER, 6, 15);
    scFieldActorJump(ACTOR_SECOND_WORKER, 6, 23);
    // "If you don't believe us, you can go see for yourself!"
    scFieldScriptShowMessageThenWait(ACTOR_SECOND_WORKER, 0, 10);
    fdActorSetSpeed(ACTOR_FIRST_WORKER, 1.6);
    fdActorSetSpeed(ACTOR_SECOND_WORKER, 1.6);
    fdActorSetSpeed(ACTOR_ALHAFRAS_MAYOR, 1.6);
    fdActorSetSpeed(ACTOR_JIYA, 1.6);
    scFieldActorStartRepeatedMotion(ACTOR_ALHAFRAS_MAYOR, 3);
    fdActorSetAttachedEffect(ACTOR_ALHAFRAS_MAYOR,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    scFieldActorStartRepeatedMotion(ACTOR_JIYA, 3);
    fdActorSetAttachedEffect(ACTOR_JIYA,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    scFieldScriptWait(40);
    fdActorSetScript(ACTOR_FIRST_WORKER, EasternAlhafraFirstWorkerRunScript);
    fdActorSetScript(ACTOR_SECOND_WORKER, EasternAlhafraSecondWorkerRunScript);
    scFieldScriptWait(20);
    scScriptCameraFollowActor(ACTOR_ALHAFRAS_MAYOR, 1);
    fdActorWalkBy(ACTOR_ALHAFRAS_MAYOR, 64, 0);
    fdActorWalkByAndWait(ACTOR_JIYA, 64, 0);
    fdActorWalkTo(ACTOR_ALHAFRAS_MAYOR, 168, 616);
    fdActorWalkToAndWait(ACTOR_JIYA, 184, 616);
    scFieldActorWaitForScriptEndById(ACTOR_ALHAFRAS_MAYOR);
    fdActorSetAnimation(ACTOR_ALHAFRAS_MAYOR, ANIM_STAND);
    fdActorFaceDirection(ACTOR_ALHAFRAS_MAYOR, FACING_NORTHEAST, 0);
    fdActorFaceDirection(ACTOR_JIYA, FACING_NORTHEAST, 0);
    scFieldActorWaitForScriptEndById(ACTOR_FIRST_WORKER);
    scFieldActorWaitForScriptEndById(ACTOR_SECOND_WORKER);
    scFieldScriptWait(20);
    scFieldActorStartRepeatedMotion(ACTOR_ALHAFRAS_MAYOR, 3);
    fdActorSetAttachedEffect(ACTOR_ALHAFRAS_MAYOR,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    scFieldActorStartRepeatedMotion(ACTOR_JIYA, 3);
    fdActorSetAttachedEffect(ACTOR_JIYA,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    scFieldScriptWait(40);
    fdCameraSetSpeed(6);
    fdCameraMoveTo(384, CAMERA_KEEP, 480, 1);
    fdCameraWaitForArrival();
    scFieldScriptWait(10);
    // "Huh?"
    scFieldScriptShowMessageThenWait(ACTOR_ALHAFRAS_MAYOR, 0, 10);
    fdCameraSetSpeed(6);
    fdCameraMoveTo(480, CAMERA_KEEP, 344, 1);
    fdCameraWaitForArrival();
    scFieldScriptWait(10);
    // "What?"
    scFieldScriptShowMessageThenWait(ACTOR_ALHAFRAS_MAYOR, 0, 10);
    fdCameraSetSpeed(6);
    fdCameraMoveTo(488, CAMERA_KEEP, 456, 1);
    fdCameraWaitForArrival();
    scFieldScriptWait(10);
    // "Whoa, hey!!!"
    scFieldScriptShowMessageThenWait(ACTOR_ALHAFRAS_MAYOR, 0, 10);
    fdCameraSetSpeed(6);
    fdCameraMoveTo(192, CAMERA_KEEP, 616, 1);
    fdCameraWaitForArrival();
    scFieldScriptWait(20);
    scFieldActorShowEmote(
        ACTOR_ALHAFRAS_MAYOR, EMOTE_IN_FRONT | EMOTE_WINCE, 30);
    fdActorFaceDirection(ACTOR_ALHAFRAS_MAYOR, FACING_NORTH, 0);
    scFieldScriptWait(20);
    // "It's gone! That huge block is really gone!"
    scFieldScriptShowMessageThenWait(ACTOR_ALHAFRAS_MAYOR, 0, 10);
    fdActorFaceDirection(ACTOR_FIRST_WORKER, FACING_SOUTH_SOUTHEAST, 0);
    fdActorFaceDirection(ACTOR_SECOND_WORKER, FACING_SOUTH_SOUTHWEST, 0);
    scFieldScriptWait(30);
    fdActorSetAnimation(ACTOR_FIRST_WORKER, ANIM_NOD);
    fdActorSetAnimationAndWait(ACTOR_SECOND_WORKER, ANIM_NOD);
    scFieldScriptWait(20);
    fdActorFaceDirection(ACTOR_JIYA, FACING_WEST, 0);
    scFieldScriptWait(30);
    scFieldActorShowEmote(ACTOR_JIYA, EMOTE_IN_FRONT | EMOTE_SMILE, 30);
    // "Excellent news, Mayor!"
    scFieldScriptShowMessageThenWait(ACTOR_JIYA, 0, 10);
    fdActorFaceDirection(ACTOR_ALHAFRAS_MAYOR, FACING_EAST, 0);
    scFieldScriptWait(20);
    fdActorSetAnimationAndWait(ACTOR_ALHAFRAS_MAYOR, ANIM_NOD);
    scFieldScriptWait(10);
    // "Unfortunately, the mayor of Madra will probably try to take it from..."
    scFieldScriptShowMessageThenWait(ACTOR_ALHAFRAS_MAYOR, 0, 10);
    fdActorSetAnimation(ACTOR_FIRST_WORKER, ANIM_NOD);
    fdActorSetAnimationAndWait(ACTOR_SECOND_WORKER, ANIM_NOD);
    scFieldScriptWait(20);
    fdActorFaceDirection(ACTOR_ALHAFRAS_MAYOR, FACING_NORTH_NORTHEAST, 0);
    fdActorFaceDirection(ACTOR_JIYA, FACING_NORTH_NORTHWEST, 0);
    scFieldScriptWait(40);
    scFieldActorShowEmote(
        ACTOR_ALHAFRAS_MAYOR, EMOTE_IN_FRONT | EMOTE_QUESTION, 30);
    // "But that can wait. Who was able to move the block?"
    scFieldScriptShowMessageThenWait(ACTOR_ALHAFRAS_MAYOR, 0, 10);
    scFieldActorStartRepeatedMotion(ACTOR_FIRST_WORKER, 3);
    fdActorSetAttachedEffect(ACTOR_FIRST_WORKER,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    scFieldActorStartRepeatedMotion(ACTOR_SECOND_WORKER, 3);
    fdActorSetAttachedEffect(ACTOR_SECOND_WORKER,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    scFieldScriptWait(50);
    fdActorFaceDirection(ACTOR_FIRST_WORKER, FACING_NORTH_NORTHWEST, 0);
    fdActorFaceDirection(ACTOR_SECOND_WORKER, FACING_NORTH_NORTHWEST, 0);
    scFieldScriptWait(40);
    scFieldActorShowEmote(
        ACTOR_FIRST_WORKER, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 0);
    scFieldActorShowEmote(
        ACTOR_SECOND_WORKER, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 40);
    fdActorFaceDirection(ACTOR_ALHAFRAS_MAYOR, FACING_NORTH_NORTHWEST, 0);
    fdActorFaceDirection(ACTOR_JIYA, FACING_NORTH_NORTHWEST, 0);
    scFieldScriptWait(20);
    fdCameraMoveTo(144, CAMERA_KEEP, 544, 1);
    fdCameraWaitForArrival();
    scFieldScriptWait(20);
    // "Felix!"
    scFieldScriptShowMessageThenWait(ACTOR_ALHAFRAS_MAYOR, 0, 10);
    scFieldActorShowEmote(ACTOR_FELIX, EMOTE_IN_FRONT | EMOTE_WINCE, 30);
    fdActorSetSpeed(ACTOR_ALHAFRAS_MAYOR, 1.5);
    fdActorSetSpeed(ACTOR_JIYA, 1.5);
    fdActorWalkBy(ACTOR_ALHAFRAS_MAYOR, -32, -32);
    fdActorWalkByAndWait(ACTOR_JIYA, -32, -32);
    fdActorWalkBy(ACTOR_ALHAFRAS_MAYOR, 0, -24);
    fdActorWalkByAndWait(ACTOR_JIYA, 0, -24);
    scFieldActorWaitForMoveById(ACTOR_ALHAFRAS_MAYOR);
    fdActorFaceDirection(ACTOR_ALHAFRAS_MAYOR, FACING_NORTH_NORTHEAST, 0);
    fdActorFaceDirection(ACTOR_JIYA, FACING_NORTH_NORTHWEST, 0);
    scFieldScriptWait(20);
    scFieldActorShowEmote(
        ACTOR_ALHAFRAS_MAYOR, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 30);
    // "Felix, did you do this?"
    scFieldScriptShowMessageThenWait(ACTOR_ALHAFRAS_MAYOR, 0, 10);
    fdActorWalkToAndWait(ACTOR_FELIX, 136, 520);
    scFieldActorLaunchFromLeader(ACTOR_KRADEN, 16, 0, FACING_SOUTH_SOUTHWEST);
    fdActorFaceDirection(ACTOR_FELIX, FACING_SOUTH, 0);
    scFieldActorWaitForMoveById(ACTOR_KRADEN);
    scFieldScriptWait(30);
    fdActorSetAnimationAndWait(ACTOR_KRADEN, ANIM_NOD);
    scFieldScriptWait(10);
    // "Surprised to see us, Mayor?"
    scFieldScriptShowMessageThenWait(
        SPEAKER_PORTRAIT_RIGHT | ACTOR_KRADEN, 0, 10);
    fdActorSetAnimationAndWait(ACTOR_ALHAFRAS_MAYOR, ANIM_NOD);
    scFieldScriptWait(10);
    // "Did you do this?"
    scFieldScriptShowMessageThenWait(ACTOR_ALHAFRAS_MAYOR, 0, 10);
    fdActorSetAnimationAndWait(ACTOR_KRADEN, ANIM_SHAKE_HEAD);
    // "We left Alhafra some time ago, but we just returned and destroyed..."
    scFieldScriptShowMessageThenWait(
        SPEAKER_PORTRAIT_RIGHT | ACTOR_KRADEN, 0, 10);
    scFieldActorShowEmote(
        ACTOR_ALHAFRAS_MAYOR, EMOTE_IN_FRONT | EMOTE_SWEAT_DROP, 30);
    // "Exploring? What brought you back to Alhafra right now?"
    scFieldScriptShowMessageThenWait(ACTOR_ALHAFRAS_MAYOR, 0, 10);
    fdActorFaceDirection(ACTOR_KRADEN, FACING_WEST, 0);
    scFieldScriptWait(20);
    // "Felix had a hunch that we might be needed here."
    scFieldScriptShowMessageThenWait(
        SPEAKER_PORTRAIT_RIGHT | ACTOR_KRADEN, 0, 10);
    fdActorRunRepeatedMotion(ACTOR_JIYA, 2);
    scFieldScriptWait(20);
    fdActorFaceDirection(ACTOR_KRADEN, FACING_SOUTH_SOUTHWEST, 0);
    fdActorFaceDirection(ACTOR_JIYA, FACING_WEST, 0);
    scFieldScriptWait(20);
    // "Mayor, not to interrupt, but shouldn't we begin repairs on your ship..."
    scFieldScriptShowMessageThenWait(ACTOR_JIYA, 0, 10);
    scFieldActorShowEmote(
        ACTOR_ALHAFRAS_MAYOR, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 30);
    fdActorFaceDirection(ACTOR_ALHAFRAS_MAYOR, FACING_EAST, 0);
    scFieldScriptWait(20);
    // "Yes, yes... You're right, of course."
    scFieldScriptShowMessageThenWait(ACTOR_ALHAFRAS_MAYOR, 0, 10);
    fdActorFaceDirection(ACTOR_JIYA, FACING_SOUTH_SOUTHEAST, 0);
    fdActorFaceDirection(ACTOR_ALHAFRAS_MAYOR, FACING_SOUTH_SOUTHEAST, 0);
    scFieldScriptWait(20);
    scFieldActorJump(ACTOR_ALHAFRAS_MAYOR, 6, 15);
    scFieldActorJump(ACTOR_ALHAFRAS_MAYOR, 6, 23);
    // "Gather the townspeople and get them to work on the mast."
    scFieldScriptShowMessageThenWait(ACTOR_ALHAFRAS_MAYOR, 0, 10);
    fdActorRunRepeatedMotion(ACTOR_FIRST_WORKER, 2);
    scFieldScriptWait(10);
    // "Yes, sir! We're on our way!"
    scFieldScriptShowMessageThenWait(ACTOR_FIRST_WORKER, 0, 10);
    fdActorSetAnimationAndWait(ACTOR_ALHAFRAS_MAYOR, ANIM_NOD);
    scFieldScriptWait(20);
    fdActorRunRepeatedMotion(ACTOR_SECOND_WORKER, 2);
    scFieldScriptWait(10);
    // "We shouldn't need too many people to raise the mast!"
    scFieldScriptShowMessageThenWait(ACTOR_SECOND_WORKER, 0, 10);
    fdActorSetAnimationAndWait(ACTOR_ALHAFRAS_MAYOR, ANIM_NOD);
    scFieldScriptWait(10);
    // "All right. I'm counting on you."
    scFieldScriptShowMessageThenWait(ACTOR_ALHAFRAS_MAYOR, 0, 20);
    fdActorWalkBy(ACTOR_FIRST_WORKER, 0, 64);
    fdActorWalkBy(ACTOR_SECOND_WORKER, 0, 64);
    scFieldScriptWait(60);
    fdActorSetPos(ACTOR_FIRST_WORKER, 0, 0);
    fdActorSetPos(ACTOR_SECOND_WORKER, 0, 0);
    fdActorFaceDirection(ACTOR_JIYA, FACING_NORTH_NORTHWEST, 0);
    fdActorFaceDirection(ACTOR_ALHAFRAS_MAYOR, FACING_NORTH_NORTHEAST, 0);
    scFieldScriptWait(20);
    // "Destroying that stone must have been quite a challenge."
    scFieldScriptShowMessageThenWait(ACTOR_ALHAFRAS_MAYOR, 0, 10);
    fdActorSetAnimationAndWait(ACTOR_ALHAFRAS_MAYOR, ANIM_NOD);
    scFieldScriptWait(10);
    // "Why don't you come back to my manor to get some rest?"
    fdScriptOpenMessage(ACTOR_ALHAFRAS_MAYOR, 0);
    if (scFieldScriptAskYesNoWithActorAnimation(ACTOR_FELIX, 0) != 0)
    {
        scFieldScriptWait(40);
        fdActorFaceDirection(ACTOR_KRADEN, FACING_WEST, 0);
        scFieldScriptWait(20);
        fdActorSetAnimationAndWait(ACTOR_KRADEN, ANIM_SHAKE_HEAD);
        // "We could use the rest, Felix. We should accept the mayor's offer."
        scFieldScriptShowMessageThenWait(
            SPEAKER_PORTRAIT_RIGHT | ACTOR_KRADEN, 0, 10);
        FieldStateWork->msg += 1;
    }
    else
    {
        scFieldScriptWait(30);
        fdActorFaceDirection(ACTOR_KRADEN, FACING_WEST, 0);
        scFieldScriptWait(20);
        fdActorSetAnimationAndWait(ACTOR_KRADEN, ANIM_NOD);
        scFieldScriptWait(10);
        FieldStateWork->msg += 1;
        // "You're too kind, Mayor. We'd be happy to..."
        scFieldScriptShowMessageThenWait(
            SPEAKER_PORTRAIT_RIGHT | ACTOR_KRADEN, 0, 10);
    }
    fdActorFaceDirection(ACTOR_FELIX, FACING_EAST, 0);
    scFieldScriptWait(20);
    fdActorSetAnimationAndWait(ACTOR_FELIX, ANIM_NOD);
    scFieldScriptWait(30);
    fdActorSetAnimationAndWait(ACTOR_ALHAFRAS_MAYOR, ANIM_NOD);
    scFieldScriptWait(30);
    fdActorFaceDirection(ACTOR_FELIX, FACING_SOUTH, 0);
    fdActorFaceDirection(ACTOR_KRADEN, FACING_SOUTH_SOUTHEAST, 0);
    scFieldScriptWait(20);
    fdActorFaceDirection(ACTOR_ALHAFRAS_MAYOR, FACING_SOUTH_SOUTHEAST, 0);
    fdActorFaceDirection(ACTOR_JIYA, FACING_SOUTH_SOUTHEAST, 0);
    scFieldScriptWait(20);
    fdActorSetSpeed(ACTOR_FELIX, 0.8);
    fdActorSetSpeed(ACTOR_KRADEN, 0.8);
    fdActorSetSpeed(ACTOR_ALHAFRAS_MAYOR, 0.8);
    fdActorSetSpeed(ACTOR_JIYA, 0.8);
    fdActorGetById(ACTOR_FELIX)->motionFlags          = 0;
    fdActorGetById(ACTOR_KRADEN)->motionFlags         = 0;
    fdActorGetById(ACTOR_ALHAFRAS_MAYOR)->motionFlags = 0;
    fdActorGetById(ACTOR_JIYA)->motionFlags           = 0;
    fdActorWalkBy(ACTOR_FELIX, 0, 120);
    fdActorWalkBy(ACTOR_KRADEN, 0, 120);
    fdActorWalkBy(ACTOR_JIYA, 0, 80);
    fdActorWalkByAndWait(ACTOR_ALHAFRAS_MAYOR, 0, 80);
    {
        FIELD_STATE *event     = RamHeapSlots->fieldState;

        event->transitionFrame = 60;
        event->transition      = SCENE_TRANSITION(TRANSITION_BACKDROP_FADE, 0);
    }
    fdScriptFinishScreenTransition();
    fdScriptWaitTransitionTicks();
    fdScriptSetDestination(SCENE_ALHAFRA_MANOR, ENTRANCE_MANOR_BRIGGS_ESCAPES);
    fdScriptEnd();
}

// Back at the foot of the pier after Briggs's escape (metatiles (7, 34) to (9,
// 34)), Felix sees Briggs sailing off in the ship with Chaucha: "Briggs, where
// are you taking my boat?" Briggs says he paid for it fair and square, taunts
// the party from the deck ("Neener neener neener!") and sails away. The music
// fades, and the party finds itself back on the pier with the mayor
// (scEasternAlhafraMayorFindsShipGone).
static void scEasternAlhafraBriggsStealsShip(void)
{
    MAP_STATE *map;
    Sint32     ticks;
    FIXED      step = toFIXED(1);

    if (fdScriptGetFlag(FLAG_ALHAFRA_MAST_CLEARED) == 0)
        return;
    fdScriptSetFlag(FLAG_ALHAFRA_SHIP_GONE);
    fdScriptSetFlag(FLAG_BRIGGS_SAILED_FROM_ALHAFRA);
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    scFieldScriptSetMessageId((Sint32)MsgEasternAlhafraBriggs);
    // "Briggs!!!"
    scFieldScriptShowMessageThenWait(ACTOR_SECOND_WORKER, 0, 10);
    fdActorWalkToAndWait(ACTOR_FELIX, 136, 552);
    scFieldActorLaunchFromLeader(ACTOR_KRADEN, -16, 0, FACING_NORTHWEST);
    fdActorFaceDirectionById(ACTOR_FELIX, FACING_NORTH, 0);
    scFieldActorWaitForMoveById(ACTOR_KRADEN);
    scFieldScriptWait(20);
    scFieldActorShowEmote(ACTOR_KRADEN, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 30);
    fdCameraMoveTo(176, CAMERA_KEEP, 392, 1);
    fdCameraWaitForArrival();
    scFieldScriptWait(20);
    fdActorRunRepeatedMotion(ACTOR_ALHAFRAS_MAYOR, 2);
    scFieldScriptWait(10);
    // "Briggs, where are you taking my boat?"
    scFieldScriptShowMessageThenWait(ACTOR_ALHAFRAS_MAYOR, 0, 10);
    fdActorRunRepeatedMotion(ACTOR_JIYA, 2);
    scFieldScriptWait(10);
    // "He's attempting to steal it! Thief! Thief!"
    scFieldScriptShowMessageThenWait(ACTOR_JIYA, 0, 10);
    fdActorSetPos(ACTOR_BRIGGS, 224, 8);
    // "Did you call me a thief?"
    scFieldScriptShowMessageThenWait(ACTOR_BRIGGS, 0, 10);
    // The camera may now leave the room for the whole map, out to the ship at
    // sea off its edge.
    ((MAP_STATE *)RamHeapSlots->mapGrid)->minX = 0;
    ((MAP_STATE *)RamHeapSlots->mapGrid)->maxX = toFIXED(1024);
    ((MAP_STATE *)RamHeapSlots->mapGrid)->minZ = 0;
    ((MAP_STATE *)RamHeapSlots->mapGrid)->maxZ = toFIXED(1024);
    fdCameraSetSpeed(4);
    fdCameraMoveTo(208, CAMERA_KEEP, 168, 1);
    scFieldScriptWait(50);
    fdScriptPlaySound(SOUND_FADE_OUT_BGM);
    fdScriptFinishScreenTransition();
    fdPaletteFadeInterpolate(16);
    fdScriptWaitTransitionTicks();
    fdCameraMoveTo(CAMERA_KEEP, CAMERA_KEEP, CAMERA_KEEP, 0);
    scFieldScriptWait(10);
    fdCameraMoveTo(808, CAMERA_KEEP, 664, 0);
    {
        ACTOR *center = FieldStateWork->camera;

        scFieldActorSetPosAndResetMotion(
            center, center->x.fixed, center->y.fixed, center->z.fixed);
    }
    scFieldScriptWait(50);
    scFieldActorSetSpritePriority(ACTOR_BRIGGS, 1);
    scFieldActorSetSpritePriority(ACTOR_CHAUCHA, 1);
    fdActorSetSpeed(ACTOR_CHAUCHA, 1.2);
    fdActorSetSpeed(ACTOR_BRIGGS, 1.2);
    fdActorSetPos(ACTOR_BRIGGS, 792, 856);
    fdActorSetPos(ACTOR_CHAUCHA, 824, 856);
    fdActorSetPos(ACTOR_KRADEN, 744, 1016);
    fdActorSetPos(ACTOR_ALHAFRAS_MAYOR, 744, 1016);
    fdScriptPlaySound(MUS_BRIGGS_STEALS_SHIP);
    fdPaletteFadeApplyTarget(PALETTE_TINT_NONE, PALETTES_ALL);
    fdScriptStartScreenTransition();
    fdScriptWaitTransitionTicks();
    scFieldScriptWait(30);
    fdCameraSetSpeed(2);
    fdCameraMoveTo(808, CAMERA_KEEP, 848, 1);
    fdCameraWaitForArrival();
    scFieldScriptWait(20);
    scFieldActorJump(ACTOR_BRIGGS, 6, 15);
    scFieldActorJump(ACTOR_BRIGGS, 6, 23);
    // "I paid for this boat, fair and square. I'm no thief."
    scFieldScriptShowMessageThenWait(ACTOR_BRIGGS, 0, 10);
    fdActorSetAnimationAndWait(ACTOR_CHAUCHA, ANIM_NOD);
    scFieldScriptWait(10);
    // "You're the thieves! You tried to take our boat away, after we paid..."
    scFieldScriptShowMessageThenWait(ACTOR_CHAUCHA, 0, 10);
    // "... ..."
    scFieldScriptShowMessageThenWait(ACTOR_ALHAFRAS_MAYOR, 0, 10);
    fdActorFaceDirectionById(ACTOR_BRIGGS, FACING_EAST, 0);
    fdActorFaceDirection(ACTOR_CHAUCHA, FACING_WEST, 0);
    scFieldScriptWait(25);
    fdActorSetAnimationAndWait(ACTOR_BRIGGS, ANIM_NOD);
    scFieldScriptWait(20);
    fdActorSetAnimationAndWait(ACTOR_CHAUCHA, ANIM_NOD);
    scFieldScriptWait(20);
    fdActorFaceDirection(ACTOR_BRIGGS, FACING_SOUTH_SOUTHWEST, 0);
    fdActorFaceDirection(ACTOR_CHAUCHA, FACING_SOUTH_SOUTHWEST, 0);
    scFieldScriptWait(20);
    // "You're the one who stole OUR boat!"
    scFieldScriptShowMessageThenWait(ACTOR_BRIGGS, 0, 10);
    // "Ahoy, Briggs!"
    scFieldScriptShowMessageThenWait(ACTOR_KRADEN, 0, 10);
    scFieldActorShowEmote(ACTOR_CHAUCHA, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 0);
    scFieldActorShowEmote(ACTOR_BRIGGS, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 50);
    scFieldActorStartRepeatedMotion(ACTOR_BRIGGS, 3);
    fdActorSetAttachedEffect(ACTOR_BRIGGS,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    scFieldScriptWait(40);
    fdActorWalkByAndWait(ACTOR_BRIGGS, 0, 16);
    scFieldScriptWait(20);
    scFieldActorShowEmote(ACTOR_BRIGGS, EMOTE_IN_FRONT | EMOTE_WINCE, 30);
    // "Uh-oh... It's Felix!"
    scFieldScriptShowMessageThenWait(ACTOR_BRIGGS, 0, 10);
    fdActorWalkByAndWait(ACTOR_CHAUCHA, 0, 16);
    fdActorFaceDirection(ACTOR_CHAUCHA, FACING_WEST, 0);
    scFieldScriptWait(20);
    scFieldActorShowEmote(ACTOR_CHAUCHA, EMOTE_IN_FRONT | EMOTE_SWEAT_DROP, 30);
    // "You're not afraid of them, are you?"
    scFieldScriptShowMessageThenWait(ACTOR_CHAUCHA, 0, 10);
    fdActorFaceDirection(ACTOR_CHAUCHA, FACING_SOUTH_SOUTHWEST, 0);
    scFieldScriptWait(50);
    fdActorFaceDirection(ACTOR_CHAUCHA, FACING_WEST, 0);
    scFieldScriptWait(20);
    // "Look how far away they are... There's no way they can catch us now!"
    scFieldScriptShowMessageThenWait(ACTOR_CHAUCHA, 0, 10);
    fdActorFaceDirectionById(ACTOR_BRIGGS, FACING_EAST, 0);
    scFieldScriptWait(20);
    scFieldActorShowEmote(ACTOR_BRIGGS, EMOTE_IN_FRONT | EMOTE_QUESTION, 45);
    fdActorWalkByAndWait(ACTOR_BRIGGS, 0, 32);
    scFieldScriptWait(30);
    scFieldActorShowEmote(ACTOR_BRIGGS, EMOTE_IN_FRONT | EMOTE_LIGHT_BULB, 45);
    fdActorWalkByAndWait(ACTOR_BRIGGS, 0, -32);
    fdActorFaceDirectionById(ACTOR_BRIGGS, FACING_EAST, 0);
    scFieldScriptWait(20);
    fdActorSetAnimationAndWait(ACTOR_BRIGGS, ANIM_NOD);
    scFieldScriptWait(10);
    // "You're right... They're stuck on the land, and we've got this boat!"
    scFieldScriptShowMessageThenWait(ACTOR_BRIGGS, 0, 10);
    fdActorFaceDirection(ACTOR_CHAUCHA, FACING_SOUTH_SOUTHWEST, 0);
    scFieldScriptWait(50);
    fdActorFaceDirectionById(ACTOR_CHAUCHA, FACING_WEST, 0);
    scFieldScriptWait(20);
    scFieldActorShowEmote(ACTOR_CHAUCHA, EMOTE_IN_FRONT | EMOTE_SMILE, 30);
    // "They can't catch us... What would they do, swim?"
    scFieldScriptShowMessageThenWait(ACTOR_CHAUCHA, 0, 10);
    scFieldActorShowEmote(ACTOR_BRIGGS, EMOTE_IN_FRONT | EMOTE_QUESTION, 50);
    fdActorWalkByAndWait(ACTOR_BRIGGS, 0, 32);
    scFieldScriptWait(30);
    scFieldActorShowEmote(ACTOR_BRIGGS, EMOTE_IN_FRONT | EMOTE_LIGHT_BULB, 50);
    fdActorWalkByAndWait(ACTOR_BRIGGS, 0, -32);
    fdActorFaceDirectionById(ACTOR_BRIGGS, FACING_EAST, 0);
    scFieldScriptWait(20);
    fdActorSetAnimationAndWait(ACTOR_BRIGGS, ANIM_NOD);
    scFieldScriptWait(10);
    // "Hah! You're right! They can't board us from way over there!"
    scFieldScriptShowMessageThenWait(ACTOR_BRIGGS, 0, 10);
    scFieldActorShowEmote(ACTOR_CHAUCHA, EMOTE_IN_FRONT | EMOTE_SWEAT_DROP, 30);
    // "Wasn't there something you wanted to do the next time you saw Felix?"
    scFieldScriptShowMessageThenWait(ACTOR_CHAUCHA, 0, 10);
    fdActorFaceDirection(ACTOR_BRIGGS, FACING_SOUTH_SOUTHWEST, 0);
    scFieldScriptWait(30);
    scActorPopQuestionMarks(ACTOR_BRIGGS);
    fdScriptPlaySound(SE_CURSE);
    scFieldActorShowEmote(ACTOR_BRIGGS, EMOTE_IN_FRONT | EMOTE_ELLIPSIS, 50);
    fdActorFaceDirectionById(ACTOR_BRIGGS, FACING_EAST, 0);
    scFieldScriptWait(20);
    fdActorSetAnimationAndWait(ACTOR_CHAUCHA, ANIM_SHAKE_HEAD);
    // "Don't tell me you forgot... It's all you ever talked about when you..."
    scFieldScriptShowMessageThenWait(ACTOR_CHAUCHA, 0, 10);
    fdActorFaceDirection(ACTOR_BRIGGS, FACING_SOUTH_SOUTHWEST, 0);
    scFieldScriptWait(30);
    scActorPopQuestionMarks(ACTOR_BRIGGS);
    scFieldActorShowEmote(ACTOR_BRIGGS, EMOTE_IN_FRONT | EMOTE_LIGHT_BULB, 50);
    fdActorFaceDirectionById(ACTOR_BRIGGS, FACING_EAST, 0);
    scFieldScriptWait(20);
    fdActorSetAnimationAndWait(ACTOR_BRIGGS, ANIM_NOD);
    scFieldScriptWait(10);
    // "Oh yeah... I almost forgot."
    scFieldScriptShowMessageThenWait(ACTOR_BRIGGS, 0, 10);
    scFieldActorShowEmote(ACTOR_CHAUCHA, EMOTE_IN_FRONT | EMOTE_SWEAT_DROP, 30);
    // "So now's your chance! Do what you swore to do!"
    scFieldScriptShowMessageThenWait(ACTOR_CHAUCHA, 0, 10);
    fdActorRunRepeatedMotion(ACTOR_BRIGGS, 2);
    scFieldScriptWait(20);
    fdActorSetAnimationAndWait(ACTOR_BRIGGS, ANIM_NOD);
    scFieldScriptWait(20);
    fdActorFaceDirectionAndWait(ACTOR_BRIGGS, FACING_SOUTH_SOUTHWEST);
    fdActorSetAnimation(ACTOR_BRIGGS, ANIM_BRIGGS_HANDS_TO_FACE);
    scFieldScriptWait(20);
    fdActorSetAnimation(ACTOR_BRIGGS, ANIM_BRIGGS_TONGUE_OUT);
    scFieldScriptWait(5);
    // "Bleah!"
    scFieldScriptShowMessageThenWait(ACTOR_BRIGGS, 0, 10);
    scFieldActorJump(ACTOR_CHAUCHA, 6, 15);
    scFieldActorJump(ACTOR_CHAUCHA, 6, 23);
    // "Is that the best you could come up with?"
    scFieldScriptShowMessageThenWait(ACTOR_CHAUCHA, 0, 10);
    scFieldActorShowEmote(ACTOR_BRIGGS, EMOTE_IN_FRONT | EMOTE_WINCE, 50);
    fdActorSetAnimation(ACTOR_BRIGGS, ANIM_BRIGGS_HANDS_TO_FACE);
    scFieldScriptWait(20);
    fdActorSetAnimation(ACTOR_BRIGGS, ANIM_STAND);
    fdActorFaceDirectionById(ACTOR_BRIGGS, FACING_EAST, 0);
    scFieldScriptWait(15);
    // "But, Chaucha, they're an awfully tough bunch..."
    scFieldScriptShowMessageThenWait(ACTOR_BRIGGS, 0, 10);
    scFieldActorShowEmote(ACTOR_CHAUCHA, EMOTE_IN_FRONT | EMOTE_ANGER_VEIN, 30);
    // "See? It's that attitude right there! That's why you'll never amount..."
    scFieldScriptShowMessageThenWait(ACTOR_CHAUCHA, 0, 10);
    scFieldActorShowEmote(ACTOR_BRIGGS, EMOTE_IN_FRONT | EMOTE_LIGHT_BULB, 40);
    // "You know what? You're right!"
    scFieldScriptShowMessageThenWait(ACTOR_BRIGGS, 0, 10);
    fdActorWalkByAndWait(ACTOR_BRIGGS, 0, 8);
    fdActorWalkByAndWait(ACTOR_BRIGGS, 10, 16);
    fdActorFaceDirection(ACTOR_CHAUCHA, FACING_SOUTH_SOUTHWEST, 0);
    fdActorWalkByAndWait(ACTOR_BRIGGS, 6, 16);
    fdActorFaceDirectionById(ACTOR_BRIGGS, FACING_SOUTH_SOUTHWEST, 0);
    scFieldScriptWait(10);
    scFieldActorJump(ACTOR_BRIGGS, 6, 15);
    scFieldActorJump(ACTOR_BRIGGS, 6, 23);
    // "Hey! Felix! You guys take care! And keep Alhafra safe from thieves..."
    scFieldScriptShowMessageThenWait(
        SPEAKER_WINDOW_ABOVE | ACTOR_BRIGGS, 0, 10);
    // "What!?!"
    scFieldScriptShowMessageThenWait(ACTOR_KRADEN, 0, 10);
    scFieldActorShowEmote(ACTOR_BRIGGS, EMOTE_IN_FRONT | EMOTE_SMILE, 30);
    // "I doubt we'll ever meet again, but if we do, remember this!"
    scFieldScriptShowMessageThenWait(
        SPEAKER_WINDOW_ABOVE | ACTOR_BRIGGS, 0, 20);
    fdActorSetAnimation(ACTOR_BRIGGS, ANIM_BRIGGS_WAG_HEAD);
    scFieldScriptWait(10);
    // "Neener neener neener! Neener neener neener!"
    scFieldScriptShowMessageThenWait(ACTOR_BRIGGS, 0, 10);
    scFieldActorJump(ACTOR_BRIGGS, 7, 0);
    for (ticks = 0; ticks < 16; ticks++)
    {
        *(Sint16 *)&fdActorGetById(ACTOR_BRIGGS)->facing -= TRIG_TURN / 16;
        slSynch(1);
    }
    fdActorSetAnimation(ACTOR_BRIGGS, ANIM_BRIGGS_PULL_FACE);
    scFieldScriptWait(7);
    // "Neener neener bleah!"
    scFieldScriptShowMessageThenWait(ACTOR_BRIGGS, 0, 20);
    scFieldActorShowEmote(ACTOR_CHAUCHA, EMOTE_IN_FRONT | EMOTE_SMILE, 50);
    fdActorWalkByAndWait(ACTOR_CHAUCHA, 0, 36);
    scFieldScriptWait(15);
    fdActorSetAnimation(ACTOR_BRIGGS, ANIM_STAND);
    scFieldScriptWait(20);
    scFieldActorJump(ACTOR_CHAUCHA, 6, 15);
    scFieldActorJump(ACTOR_CHAUCHA, 6, 23);
    // "That may have been a bit much. If you make him mad, he might chase us
    // right back to Champa."
    scFieldScriptShowMessageThenWait(
        SPEAKER_WINDOW_ABOVE | ACTOR_CHAUCHA, 0, 15);
    fdActorSetAnimationAndWait(ACTOR_BRIGGS, ANIM_NOD);
    scFieldScriptWait(10);
    fdActorSetAnimationAndWait(ACTOR_BRIGGS, ANIM_NOD);
    scFieldScriptWait(10);
    fdActorSetAnimation(ACTOR_BRIGGS, ANIM_BRIGGS_PULL_FACE_SLOWLY);
    scFieldScriptWait(70);
    map                                        = RamHeapSlots->mapGrid;
    fdActorGetById(ACTOR_BRIGGS)->motionFlags  = 0;
    fdActorGetById(ACTOR_CHAUCHA)->motionFlags = 0;
    // The ship sails off north: the two map layers it is drawn on scroll it up
    // the screen a pixel a tick for 240 ticks, Briggs and Chaucha carried
    // along, and the four rows under its stern are copied twice below
    // themselves so that water fills in behind it.
    fdMapGridCopyMetatilesLayered(42, 60, 17, 4, 42, 64);
    fdMapGridCopyMetatilesLayered(42, 60, 17, 4, 42, 68);
    fdMapGridCopyMetatilesLayered(106, 60, 17, 4, 106, 64);
    fdMapGridCopyMetatilesLayered(106, 60, 17, 4, 106, 68);
    for (ticks = 0; ticks < 240; ticks++)
    {
        map->layers[0].offsetY                 += step;
        map->layers[1].offsetY                 += toFIXED(1);
        fdActorGetById(ACTOR_BRIGGS)->z.fixed  -= step;
        fdActorGetById(ACTOR_CHAUCHA)->z.fixed -= step;
        slSynch(1);
    }
    fdScriptPlaySound(SOUND_FADE_OUT_BGM);
    scFieldScriptWait(30);
    fdScriptEnd();
    fdCameraMoveTo(CAMERA_KEEP, CAMERA_KEEP, CAMERA_KEEP, 0);
    fdScriptSetDestination(SCENE_EASTERN_ALHAFRA, ENTRANCE_AFTER_SHIP_STOLEN);
}

// Moves an actor dz pixels south (north when negative) and waits a tick,
// without turning it to face the way it moves: the mayor stepping back and
// lunging, and the worker and Jiya hauled up a few pixels at a time, turned a
// little further round between hauls so that each spins as he is dragged to his
// feet.
#define STEP_WITHOUT_TURNING(id, dz)                                           \
    fdActorGetById(id)->steeringFlags &= ~ACTOR_FACES_MOTION;                  \
    fdActorWalkByAndWait(id, 0, dz);                                           \
    scFieldScriptWait(1);                                                      \
    fdActorGetById(id)->steeringFlags |= ACTOR_FACES_MOTION

// Back on the pier after Briggs has sailed off: the mayor shouts "What!!! You
// let Briggs get away!", hauls the knocked-down workers to their feet, blames
// them all, tells Felix there will be no reward and storms off to his manor.
// Kraden thinks Briggs is heading back to Champa.
static void scEasternAlhafraMayorFindsShipGone(void)
{
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    scFieldScriptSetMessageId((Sint32)MsgWhatYouLet);
    fdCameraMoveTo(152, CAMERA_KEEP, 272, 0);
    {
        ACTOR *center = FieldStateWork->camera;

        scFieldActorSetPosAndResetMotion(
            center, center->x.fixed, center->y.fixed, center->z.fixed);
    }
    scFieldScriptWait(30);
    fdPaletteFadeApplyTarget(PALETTE_TINT_NONE, PALETTES_ALL);
    fdScriptStartScreenTransition();
    fdScriptWaitTransitionTicks();
    scFieldScriptWait(15);
    // "What!!! You let Briggs get away!"
    scFieldScriptShowMessageThenWait(ACTOR_ALHAFRAS_MAYOR, 0, 10);
    fdCameraMoveTo(152, CAMERA_KEEP, 392, 1);
    fdCameraWaitForArrival();
    scFieldScriptWait(20);
    scFieldActorShowEmote(
        ACTOR_ALHAFRAS_MAYOR, EMOTE_IN_FRONT | EMOTE_ANGER_VEIN, 30);
    // "You and your friends talk a good game, but when trouble happens..."
    scFieldScriptShowMessageThenWait(
        SPEAKER_PORTRAIT_LEFT | ACTOR_ALHAFRAS_MAYOR, 0, 10);
    fdActorFaceDirection(ACTOR_ALHAFRAS_MAYOR, FACING_SOUTH_SOUTHWEST, 0);
    scFieldScriptWait(30);
    // "Well, isn't this a fine mess!"
    scFieldScriptShowMessageThenWait(
        SPEAKER_PORTRAIT_LEFT | ACTOR_ALHAFRAS_MAYOR, 0, 10);
    scFieldActorJump(ACTOR_ALHAFRAS_MAYOR, 6, 15);
    scFieldActorJump(ACTOR_ALHAFRAS_MAYOR, 6, 23);
    scFieldScriptWait(10);
    scFieldActorShowEmote(
        ACTOR_ALHAFRAS_MAYOR, EMOTE_IN_FRONT | EMOTE_SWEAT_DROP, 30);
    // "My prize ship, stolen by a bunch of filthy pirate scum!"
    scFieldScriptShowMessageThenWait(
        SPEAKER_PORTRAIT_LEFT | ACTOR_ALHAFRAS_MAYOR, 0, 10);
    fdActorFaceDirection(ACTOR_ALHAFRAS_MAYOR, FACING_NORTH_NORTHEAST, 0);
    scFieldScriptWait(30);
    scFieldActorShowEmote(
        ACTOR_ALHAFRAS_MAYOR, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 30);
    fdActorSetSpeed(ACTOR_ALHAFRAS_MAYOR, 0.7);
    STEP_WITHOUT_TURNING(ACTOR_ALHAFRAS_MAYOR, 8);
    scFieldScriptWait(20);
    fdActorRunRepeatedMotion(ACTOR_ALHAFRAS_MAYOR, 2);
    scFieldScriptWait(10);
    fdActorSetSpeed(ACTOR_ALHAFRAS_MAYOR, 2.4);
    STEP_WITHOUT_TURNING(ACTOR_ALHAFRAS_MAYOR, -16);
    fdActorGetById(ACTOR_ALHAFRAS_MAYOR)->steeringFlags &= ~ACTOR_FACES_MOTION;
    fdActorWalkBy(ACTOR_ALHAFRAS_MAYOR, 0, 8);
    fdScriptPlaySound(SE_IMPACT);
    fdActorSetSpeed(ACTOR_SECOND_WORKER, 2.4);
    STEP_WITHOUT_TURNING(ACTOR_SECOND_WORKER, -4);
    fdActorGetById(ACTOR_SECOND_WORKER)->facing = FACING_WEST;
    STEP_WITHOUT_TURNING(ACTOR_SECOND_WORKER, -4);
    fdActorGetById(ACTOR_SECOND_WORKER)->facing = FACING_NORTH_NORTHWEST;
    STEP_WITHOUT_TURNING(ACTOR_SECOND_WORKER, -4);
    fdActorGetById(ACTOR_SECOND_WORKER)->facing = FACING_NORTH_NORTHEAST;
    STEP_WITHOUT_TURNING(ACTOR_SECOND_WORKER, -4);
    fdActorGetById(ACTOR_SECOND_WORKER)->facing = FACING_EAST;
    STEP_WITHOUT_TURNING(ACTOR_SECOND_WORKER, -4);
    fdActorGetById(ACTOR_SECOND_WORKER)->facing = FACING_SOUTH_SOUTHEAST;
    scFieldScriptWait(20);
    fdActorGetById(ACTOR_ALHAFRAS_MAYOR)->steeringFlags |= ACTOR_FACES_MOTION;
    // "Get up!"
    scFieldScriptShowMessageThenWait(
        SPEAKER_PORTRAIT_LEFT | ACTOR_ALHAFRAS_MAYOR, 0, 10);
    fdActorSetPos(ACTOR_SECOND_WORKER, 168, 368);
    scFieldActorSetSpriteRotationById(ACTOR_SECOND_WORKER, 0);
    fdActorSetSpriteFlags(fdActorGetById(ACTOR_SECOND_WORKER),
                          SPRITE_FLAG_SHADOW);
    fdActorFaceDirection(ACTOR_SECOND_WORKER, FACING_SOUTH_SOUTHWEST, 0);
    scFieldActorJump(ACTOR_SECOND_WORKER, 6, 40);
    scFieldActorShowEmote(
        ACTOR_SECOND_WORKER, EMOTE_IN_FRONT | EMOTE_WINCE, 40);
    fdActorFaceDirectionById(ACTOR_ALHAFRAS_MAYOR, FACING_SOUTH_SOUTHEAST, 0);
    scFieldScriptWait(30);
    fdActorSetSpeed(ACTOR_ALHAFRAS_MAYOR, 0.7);
    STEP_WITHOUT_TURNING(ACTOR_ALHAFRAS_MAYOR, -8);
    scFieldScriptWait(20);
    fdActorSetSpeed(ACTOR_ALHAFRAS_MAYOR, 2.4);
    STEP_WITHOUT_TURNING(ACTOR_ALHAFRAS_MAYOR, 16);
    fdScriptPlaySound(SE_IMPACT);
    fdActorSetSpeed(ACTOR_SECOND_WORKER, 2.4);
    STEP_WITHOUT_TURNING(ACTOR_JIYA, 3);
    fdActorGetById(ACTOR_JIYA)->facing = FACING_EAST;
    STEP_WITHOUT_TURNING(ACTOR_JIYA, 3);
    fdActorGetById(ACTOR_JIYA)->facing = FACING_NORTH_NORTHEAST;
    STEP_WITHOUT_TURNING(ACTOR_JIYA, 3);
    fdActorGetById(ACTOR_JIYA)->facing = FACING_NORTH_NORTHWEST;
    STEP_WITHOUT_TURNING(ACTOR_JIYA, 3);
    fdActorGetById(ACTOR_JIYA)->facing = FACING_WEST;
    STEP_WITHOUT_TURNING(ACTOR_JIYA, 3);
    fdActorGetById(ACTOR_JIYA)->facing = FACING_SOUTH_SOUTHWEST;
    scFieldScriptWait(20);
    // "They're gone, and you let them escape!"
    scFieldScriptShowMessageThenWait(
        SPEAKER_PORTRAIT_LEFT | ACTOR_ALHAFRAS_MAYOR, 0, 10);
    fdActorSetPos(ACTOR_JIYA, 168, 424);
    scFieldActorSetSpriteRotationById(ACTOR_JIYA, 0);
    fdActorSetSpriteFlags(fdActorGetById(ACTOR_JIYA), SPRITE_FLAG_SHADOW);
    fdActorGetById(ACTOR_JIYA)->facing = FACING_NORTH_NORTHWEST;
    scFieldActorJump(ACTOR_JIYA, 6, 40);
    scFieldActorShowEmote(ACTOR_JIYA, EMOTE_IN_FRONT | EMOTE_WINCE, 40);
    fdActorFaceDirectionById(ACTOR_ALHAFRAS_MAYOR, FACING_NORTH_NORTHEAST, 0);
    scFieldScriptWait(30);
    scFieldActorShowEmote(
        ACTOR_ALHAFRAS_MAYOR, EMOTE_IN_FRONT | EMOTE_SCOWL, 30);
    // "You guys have royally botched this one. This ruins everything!"
    scFieldScriptShowMessageThenWait(
        SPEAKER_PORTRAIT_LEFT | ACTOR_ALHAFRAS_MAYOR, 0, 10);
    scFieldActorShowEmote(
        ACTOR_SECOND_WORKER, EMOTE_IN_FRONT | EMOTE_SWEAT_DROP, 50);
    fdActorFaceDirectionById(ACTOR_ALHAFRAS_MAYOR, FACING_SOUTH_SOUTHEAST, 0);
    scFieldScriptWait(30);
    scFieldActorShowEmote(
        ACTOR_ALHAFRAS_MAYOR, EMOTE_IN_FRONT | EMOTE_SCOWL, 30);
    // "You all ought to be ashamed! All of you were cowering, while I was..."
    scFieldScriptShowMessageThenWait(
        SPEAKER_PORTRAIT_LEFT | ACTOR_ALHAFRAS_MAYOR, 0, 10);
    scFieldActorShowEmote(ACTOR_JIYA, EMOTE_IN_FRONT | EMOTE_WINCE, 50);
    fdActorSetAnimation(ACTOR_ALHAFRAS_MAYOR, ANIM_MAYOR_KEEP_SHAKING_HEAD);
    scFieldScriptWait(30);
    // "All of you!"
    scFieldScriptShowMessageThenWait(
        SPEAKER_PORTRAIT_LEFT | ACTOR_ALHAFRAS_MAYOR, 0, 10);
    fdActorFaceDirectionById(ACTOR_SECOND_WORKER, FACING_SOUTH_SOUTHEAST, 0);
    fdActorFaceDirectionById(ACTOR_JIYA, FACING_NORTH_NORTHEAST, 0);
    scFieldScriptWait(20);
    scFieldActorStartRepeatedMotion(ACTOR_SECOND_WORKER, 3);
    fdActorSetAttachedEffect(ACTOR_SECOND_WORKER,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    scFieldActorStartRepeatedMotion(ACTOR_JIYA, 3);
    fdActorSetAttachedEffect(ACTOR_JIYA,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    scFieldScriptWait(40);
    fdActorSetSpeed(ACTOR_SECOND_WORKER, 1.8);
    fdActorWalkByAndWait(ACTOR_SECOND_WORKER, 16, 16);
    fdActorWalkByAndWait(ACTOR_SECOND_WORKER, 0, 40);
    fdActorFaceDirectionById(ACTOR_SECOND_WORKER, FACING_NORTH_NORTHWEST, 0);
    scFieldScriptWait(30);
    fdActorSetAnimation(ACTOR_ALHAFRAS_MAYOR, ANIM_STAND);
    scFieldScriptWait(30);
    fdActorFaceDirectionById(ACTOR_SECOND_WORKER, FACING_NORTH_NORTHWEST, 0);
    fdActorFaceDirectionById(ACTOR_JIYA, FACING_NORTH_NORTHWEST, 0);
    // "I'm going back to my manor!"
    scFieldScriptShowMessageThenWait(
        SPEAKER_PORTRAIT_LEFT | ACTOR_ALHAFRAS_MAYOR, 0, 10);
    fdActorSetAnimation(ACTOR_JIYA, ANIM_NOD);
    fdActorSetAnimationAndWait(ACTOR_SECOND_WORKER, ANIM_NOD);
    scFieldScriptWait(20);
    fdActorSetSpeed(ACTOR_ALHAFRAS_MAYOR, 0.8);
    fdActorSetSpeed(ACTOR_JIYA, 0.8);
    fdActorSetSpeed(ACTOR_SECOND_WORKER, 0.8);
    fdActorSetSpeed(ACTOR_FIRST_WORKER, 0.8);
    fdActorSetSpeed(ACTOR_YOUNG_MAN_KNOCKED_DOWN, 0.8);
    fdActorSetSpeed(ACTOR_MAN_KNOCKED_DOWN, 0.8);
    scScriptCameraFollowActor(ACTOR_ALHAFRAS_MAYOR, 1);
    fdActorWalkByAndWait(ACTOR_ALHAFRAS_MAYOR, -16, 16);
    fdActorWalkByAndWait(ACTOR_ALHAFRAS_MAYOR, 0, 16);
    fdActorWalkTo(ACTOR_ALHAFRAS_MAYOR, 152, 504);
    fdActorWalkBy(ACTOR_SECOND_WORKER, -16, 0);
    fdActorWalkByAndWait(ACTOR_JIYA, -16, 16);
    fdActorWalkBy(ACTOR_SECOND_WORKER, -16, 16);
    fdActorWalkByAndWait(ACTOR_JIYA, 0, 16);
    fdActorWalkTo(ACTOR_JIYA, 152, 488);
    fdActorWalkToAndWait(ACTOR_SECOND_WORKER, 152, 472);
    fdActorSetAnimation(ACTOR_ALHAFRAS_MAYOR, ANIM_STAND);
    fdActorSetAnimation(ACTOR_JIYA, ANIM_STAND);
    fdActorFaceDirectionById(ACTOR_SECOND_WORKER, FACING_SOUTH_SOUTHWEST, 0);
    fdActorFaceDirectionById(ACTOR_JIYA, FACING_SOUTH_SOUTHWEST, 0);
    fdActorFaceDirectionById(ACTOR_ALHAFRAS_MAYOR, FACING_SOUTH_SOUTHWEST, 0);
    scFieldScriptWait(30);
    fdActorSetAnimationAndWait(ACTOR_ALHAFRAS_MAYOR, ANIM_SHAKE_HEAD);
    // "And you, Felix. I am extremely disappointed in you."
    scFieldScriptShowMessageThenWait(
        SPEAKER_PORTRAIT_RIGHT | SPEAKER_WINDOW_ABOVE | ACTOR_ALHAFRAS_MAYOR,
        0,
        10);
    scFieldActorStartRepeatedMotion(ACTOR_FELIX, 3);
    fdActorSetAttachedEffect(ACTOR_FELIX,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    scFieldActorStartRepeatedMotion(ACTOR_KRADEN, 3);
    fdActorSetAttachedEffect(ACTOR_KRADEN,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    scFieldScriptWait(40);
    fdActorWalkBy(ACTOR_JIYA, 0, 64);
    fdActorWalkBy(ACTOR_SECOND_WORKER, 0, 64);
    fdActorWalkByAndWait(ACTOR_ALHAFRAS_MAYOR, 0, 64);
    scFieldActorShowEmote(
        ACTOR_ALHAFRAS_MAYOR, EMOTE_IN_FRONT | EMOTE_LIGHT_BULB, 40);
    // "There will be no reward for you, Felix!"
    scFieldScriptShowMessageThenWait(
        SPEAKER_PORTRAIT_RIGHT | ACTOR_ALHAFRAS_MAYOR, 0, 10);
    fdActorFaceDirectionById(ACTOR_KRADEN, FACING_SOUTH_SOUTHEAST, 0);
    fdActorFaceDirectionById(ACTOR_FELIX, FACING_SOUTHEAST, 0);
    scFieldScriptWait(30);
    fdActorSetAnimationAndWait(ACTOR_ALHAFRAS_MAYOR, ANIM_NOD);
    scFieldScriptWait(20);
    // "You let that Briggs steal MY ship! You're lucky I don't lock you up..."
    scFieldScriptShowMessageThenWait(
        SPEAKER_PORTRAIT_RIGHT | ACTOR_ALHAFRAS_MAYOR, 0, 10);
    fdActorWalkByAndWait(ACTOR_ALHAFRAS_MAYOR, 0, 16);
    scFieldScriptWait(10);
    fdActorRunRepeatedMotion(ACTOR_ALHAFRAS_MAYOR, 2);
    scFieldScriptWait(10);
    // "Bah! I've had enough of this! Don't just stand there with your..."
    scFieldScriptShowMessageThenWait(ACTOR_ALHAFRAS_MAYOR, 0, 10);
    scFieldActorStartRepeatedMotion(ACTOR_YOUNG_MAN_KNOCKED_DOWN, 2);
    scFieldActorStartRepeatedMotion(ACTOR_MAN_KNOCKED_DOWN, 2);
    fdActorRunRepeatedMotion(ACTOR_FIRST_WORKER, 2);
    scFieldScriptWait(20);
    fdActorSetPos(ACTOR_FIRST_WORKER, 176, 592);
    scFieldActorSetSpriteRotationById(ACTOR_FIRST_WORKER, 0);
    fdActorSetSpriteFlags(fdActorGetById(ACTOR_FIRST_WORKER),
                          SPRITE_FLAG_SHADOW);
    scFieldActorJump(ACTOR_FIRST_WORKER, 6, 20);
    fdActorFaceDirectionById(ACTOR_FIRST_WORKER, FACING_WEST, 0);
    fdActorSetPos(ACTOR_MAN_KNOCKED_DOWN, 128, 608);
    scFieldActorSetSpriteRotationById(ACTOR_MAN_KNOCKED_DOWN, 0);
    fdActorSetSpriteFlags(fdActorGetById(ACTOR_MAN_KNOCKED_DOWN),
                          SPRITE_FLAG_SHADOW);
    scFieldActorJump(ACTOR_MAN_KNOCKED_DOWN, 6, 20);
    fdActorFaceDirectionById(ACTOR_MAN_KNOCKED_DOWN, FACING_NORTH_NORTHEAST, 0);
    fdActorSetPos(ACTOR_YOUNG_MAN_KNOCKED_DOWN, 192, 616);
    scFieldActorSetSpriteRotationById(ACTOR_YOUNG_MAN_KNOCKED_DOWN, 0);
    fdActorSetSpriteFlags(fdActorGetById(ACTOR_YOUNG_MAN_KNOCKED_DOWN),
                          SPRITE_FLAG_SHADOW);
    scFieldActorJump(ACTOR_YOUNG_MAN_KNOCKED_DOWN, 6, 20);
    fdActorFaceDirectionById(
        ACTOR_YOUNG_MAN_KNOCKED_DOWN, FACING_NORTH_NORTHWEST, 0);
    scFieldScriptWait(20);
    fdActorSetAnimationAndWait(ACTOR_ALHAFRAS_MAYOR, ANIM_SHAKE_HEAD);
    // "We don't have a boat, so there's no reason for anyone to be here at..."
    scFieldScriptShowMessageThenWait(ACTOR_ALHAFRAS_MAYOR, 0, 10);
    fdActorSetAnimation(ACTOR_YOUNG_MAN_KNOCKED_DOWN, ANIM_NOD);
    fdActorSetAnimation(ACTOR_MAN_KNOCKED_DOWN, ANIM_NOD);
    fdActorSetAnimationAndWait(ACTOR_FIRST_WORKER, ANIM_NOD);
    scFieldScriptWait(30);
    scFieldActorWatchAndSetScript(ACTOR_FELIX, ACTOR_ALHAFRAS_MAYOR);
    scFieldActorWatchAndSetScript(ACTOR_KRADEN, ACTOR_ALHAFRAS_MAYOR);
    scFieldActorWatchAndSetScript(ACTOR_YOUNG_MAN_KNOCKED_DOWN,
                                  ACTOR_ALHAFRAS_MAYOR);
    scFieldActorWatchAndSetScript(ACTOR_MAN_KNOCKED_DOWN, ACTOR_ALHAFRAS_MAYOR);
    scFieldActorWatchAndSetScript(ACTOR_FIRST_WORKER, ACTOR_ALHAFRAS_MAYOR);
    fdActorSetScript(ACTOR_ALHAFRAS_MAYOR, EasternAlhafraRunOffScript);
    fdActorSetScript(ACTOR_JIYA, EasternAlhafraRunOffScript);
    scFieldScriptWait(10);
    fdActorSetScript(ACTOR_SECOND_WORKER, EasternAlhafraRunOffScript);
    scFieldScriptWait(70);
    fdActorWalkByAndWait(ACTOR_FIRST_WORKER, -16, 0);
    fdActorSetScript(ACTOR_FIRST_WORKER, EasternAlhafraRunOffScript);
    scFieldScriptWait(33);
    fdActorWalkByAndWait(ACTOR_MAN_KNOCKED_DOWN, 16, 0);
    fdActorSetScript(ACTOR_MAN_KNOCKED_DOWN, EasternAlhafraRunOffScript);
    scFieldScriptWait(15);
    fdActorSetScript(ACTOR_YOUNG_MAN_KNOCKED_DOWN, EasternAlhafraRunOffScript);
    scFieldActorWaitForScriptEndById(ACTOR_ALHAFRAS_MAYOR);
    fdActorFaceDirectionById(ACTOR_KRADEN, FACING_SOUTH_SOUTHWEST, 0);
    scFieldActorWaitForScriptEndById(ACTOR_YOUNG_MAN_KNOCKED_DOWN);
    scFieldScriptWait(20);
    scScriptCameraFollowActor(ACTOR_FELIX, 1);
    fdCameraWaitForArrival();
    scFieldScriptWait(40);
    scFieldActorShowEmote(ACTOR_KRADEN, EMOTE_IN_FRONT | EMOTE_ELLIPSIS, 50);
    fdActorFaceDirectionById(ACTOR_KRADEN, FACING_EAST, 0);
    fdActorFaceDirectionById(ACTOR_FELIX, FACING_WEST, 0);
    scFieldScriptWait(20);
    // "What an awful person. Do you suppose he's always this self-centered?"
    fdScriptOpenMessage(ACTOR_KRADEN, 0);
    if (scFieldScriptAskYesNoWithActorAnimation(ACTOR_FELIX, 0) == 0)
    {
        scFieldScriptWait(20);
        // "Yes, he's terribly irritating. You're quite right, Felix."
        scFieldScriptShowMessageThenWait(ACTOR_KRADEN, 0, 10);
        FieldStateWork->msg += 1;
    }
    else
    {
        scFieldScriptWait(40);
        FieldStateWork->msg += 1;
        // "You can stay calm after listening to that windbag? That's quite
        // mature of you."
        scFieldScriptShowMessageThenWait(ACTOR_KRADEN, 0, 10);
    }
    fdActorSetSpeed(ACTOR_KRADEN, 0.8);
    fdActorWalkByAndWait(ACTOR_KRADEN, 0, -16);
    fdActorFaceDirection(ACTOR_FELIX, FACING_NORTH, 0);
    fdActorFaceDirectionById(ACTOR_KRADEN, FACING_NORTH_NORTHEAST, 0);
    scFieldScriptWait(20);
    fdActorRunRepeatedMotion(ACTOR_KRADEN, 2);
    scFieldScriptWait(20);
    // "I'll wager Briggs is returning to Champa, personally."
    scFieldScriptShowMessageThenWait(ACTOR_KRADEN, 0, 10);
    fdActorWalkByAndWait(ACTOR_KRADEN, 0, 16);
    fdActorFaceDirection(ACTOR_FELIX, FACING_WEST, 0);
    fdActorFaceDirectionById(ACTOR_KRADEN, FACING_EAST, 0);
    scFieldScriptWait(20);
    // "Well, it doesn't matter. I think I've had enough of this town. Shall we
    // be leaving?"
    fdScriptOpenMessage(ACTOR_KRADEN, 0);
    if (scFieldScriptAskYesNoWithActorAnimation(ACTOR_FELIX, 0) != 0)
    {
        scFieldScriptWait(40);
        // "Ah, yes, well... If you still have business to attend to here."
        scFieldScriptShowMessageThenWait(ACTOR_KRADEN, 0, 10);
        fdActorSetAnimationAndWait(ACTOR_KRADEN, ANIM_NOD);
        scFieldScriptWait(10);
        // "All right. But the sooner we leave, the better. Lead on, Felix!"
        scFieldScriptShowMessageThenWait(ACTOR_KRADEN, 0, 10);
        FieldStateWork->msg += 2;
    }
    else
    {
        scFieldScriptWait(20);
        FieldStateWork->msg += 2;
        // "Great! Let's leave as soon as possible, shall we?"
        scFieldScriptShowMessageThenWait(ACTOR_KRADEN, 0, 10);
    }
    fdActorSetAnimationAndWait(ACTOR_FELIX, ANIM_NOD);
    scFieldScriptWait(20);
    fdActorSetSpeed(ACTOR_KRADEN, 1.2);
    fdActorSetAnimation(ACTOR_KRADEN, ANIM_WALK);
    {
        ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);

        if (leader != NULL)
            fdActorSetDestination(ACTOR_KRADEN,
                                  leader->x.part[0].integer,
                                  leader->z.part[0].integer);
    }
    scFieldActorWaitForMoveById(ACTOR_KRADEN);
    fdActorSetPos(ACTOR_KRADEN, 0, 0);
    scFieldScriptWait(10);
    fdScriptEnd();
}

#include "shared/particle_update_falling.c"

// Spawns count rocks around (x, y, z), each pushed out at a random angle and
// thrown up and out along it.
#include "shared/rock_spawn.c"

// Loads the falling rocks' tiles and sprites into the menu heap slot and starts
// their update.
static void scEasternAlhafraStartFallingRocks(void)
{
    ROCK_STATE *state = slHeapSlotAllocate(HEAP_SLOT_MENU, sizeof(ROCK_STATE));
    Sint32      entry;
    Sint32      tile;
    Sint32      i;
    ROCK       *rock;
    EFFECT_SPR *sprite;

    slDecompressTaggedLZ(slResourceGetTableEntry(RESOURCE_FALLING_ROCK), state);
    entry           = slVRAMCacheFindFreeEntry();
    tile            = mnVRAMLoad(entry, sizeof(state->tiles), state);
    state->tileBase = tile;
    state->resource = entry;
    rock            = state->rocks;
    for (i = 0; i < ROCK_COUNT; i++)
    {
        sprite = &state->sprites[i];
        scEasternAlhafraInitRockSprite(sprite, 8, 8, OBJ_SIZE_16X16, tile);
        sprite->oam.fullColor = 1;
        sprite->oam.palette   = 0;
        sprite->oam.priority  = 0;
        sprite->depth         = OAM_DEPTH_WINDOW;
        rock->timer           = -1;
        rock++;
    }
    state->next = 0;
    scFieldSetTickEvent(scParticleUpdateFalling, EVENT_PASS_TICK);
}

#include "shared/rock_end_falling.c"

extern Sint8 PushRectangles[][4];

#include "shared/push_target_fill_rectangle.c"
#include "shared/map_metatile_fill.c"

extern Sint32 PushLeaderSteps[];

#include "shared/push_target_find_stop.c"
#include "shared/push_target_find_ahead.c"
#include "shared/push_target_push.c"
#include "shared/actor_stop_at_push_target.c"
#include "shared/pillar_place.c"
// clang-format off

// Unused: a list of one actor, the dock crate, ended by ACTOR_LIST_END.
Uint16 EasternAlhafraUnusedActorList[] = {
    ACTOR_DOCK_CRATE, ACTOR_LIST_END,
};

// The stake Pound sinks: its actor, its look and its flag (fdActorSetMetatileOpen).
static Uint16 EasternAlhafraPoundStakes[] = {
    ACTOR_STAKE, 1, FLAG_EASTERN_ALHAFRA_STAKE_POUNDED, ACTOR_LIST_END,
};

// Besides the party's return to the pier after the ship is stolen, four unused spots about the mast:
// below the huge block, on the dock by its crate, on the deck, and at the top of the sail's east
// pole.
SCENE_ENTRANCE SceneEntrances[] = {
    {ENTRANCE_BELOW_THE_BLOCK, CONDITION_ALWAYS, 488, 0, 424, FACING_NORTH, 0, -1, -1, -1, -1, 0},
    {ENTRANCE_ON_THE_DOCK, CONDITION_ALWAYS, 520, 0, 520, FACING_NORTH, 0, -1, -1, -1, -1, 0},
    {ENTRANCE_ON_THE_DECK, CONDITION_ALWAYS, 264, 0, 424, FACING_EAST, 0, -1, -1, -1, -1, 0},
    {ENTRANCE_ON_THE_EAST_POLE, CONDITION_ALWAYS, 440, 0, 344, FACING_SOUTH, 0, -1, -1, -1, -1, 0},
    {ENTRANCE_AFTER_SHIP_STOLEN, CONDITION_ALWAYS, 136, 0, 568, FACING_NORTH,
     0, 32, 0, 608, 704, 0},
    {SCENE_TABLE_END},
};

Uint32 SceneExits[] = {
    SCENE_EXITS(EasternAlhafra),
    SCENE_EXIT_UNLESS(EASTERN_ALHAFRA_ALHAFRA, Alhafra, ALHAFRA_EASTERN_ALHAFRA,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(EASTERN_ALHAFRA_EASTERN_ALHAFRA_SHIP, EasternAlhafraShip,
                      EASTERN_ALHAFRA_SHIP_EASTERN_ALHAFRA, EXIT_FLAG_NONE),
    SCENE_EXITS_END,
};

static ACTOR_PLACE EasternAlhafraPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 280, 0, 232,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 376, 0, 232,
                    FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_TALL_CRATE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 552, 0, 520,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_TALL_CRATE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 408, 0, 520,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_MARKER, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 344, 0, 312,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_MARKER, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 440, 0, 312,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 488, 0, 312, FACING_SOUTH,
                    TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_LOG_WEST_EAST, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
                    336, 0, 456, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WHITE_ROCK, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 344, 0, 472,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WHITE_ROCK, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 440, 0, 456,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_MARKER, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
                    444, 0, 312, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_MARKER, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
                    482, 0, 312, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_MARKER, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
                    444, 0, 376, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_MARKER, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
                    492, 0, 312, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_CHAMPA_SAILOR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 312, 0, 440,
                    FACING_EAST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_CHAMPA_SAILOR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 440, 0, 424,
                    FACING_SOUTH_SOUTHWEST, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_CHAMPA_SAILOR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 344, 0, 488,
                    FACING_NORTH, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_CHAMPA_SAILOR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 440, 0, 376,
                    FACING_NORTHEAST, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_JENNA, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 8, 0, 8, FACING_NORTH,
                    TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_SHEBA, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 8, 0, 8, FACING_NORTH,
                    TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_PIERS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 8, 0, 8, FACING_NORTH,
                    TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_KRADEN, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 8, 0, 8, FACING_NORTH,
                    TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

static ACTOR_PLACE EasternAlhafraPlacementsAfterBriggsCaught[] = {
    ACTOR_PLACEMENT(SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 280, 0, 232,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 376, 0, 232,
                    FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_TALL_CRATE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 552, 0, 520,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_TALL_CRATE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 408, 0, 520,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_MARKER, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 344, 0, 312,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_MARKER, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 440, 0, 312,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 488, 0, 312, FACING_SOUTH,
                    TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_LOG_WEST_EAST, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
                    336, 0, 456, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WHITE_ROCK, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 344, 0, 472,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WHITE_ROCK, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 440, 0, 456,
                    FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_MARKER, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
                    444, 0, 312, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_MARKER, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
                    482, 0, 312, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_MARKER, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
                    444, 0, 376, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_MARKER, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
                    492, 0, 312, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_BRIGGS, CONDITION_ALWAYS, MOVEMENT_TYPE_IGNORE_RISES, -56, 0, -56,
                    FACING_SOUTH, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_CHAUCHA, CONDITION_ALWAYS, MOVEMENT_TYPE_IGNORE_RISES, -56, 0, -56,
                    FACING_SOUTH, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_EOLEO, CONDITION_ALWAYS, MOVEMENT_TYPE_IGNORE_RISES, -56, 0, -56,
                    FACING_WEST, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_ALHAFRAS_MAYOR, CONDITION_ALWAYS, MOVEMENT_TYPE_IGNORE_RISES,
                    -56, 0, -56, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_JENNA, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 8, 0, 8, FACING_NORTH,
                    TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_SHEBA, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 8, 0, 8, FACING_NORTH,
                    TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_PIERS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 8, 0, 8, FACING_NORTH,
                    TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_KRADEN, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND, 8, 0, 8, FACING_NORTH,
                    TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_OLD_MAN_IN_GREY_ROBE, CONDITION_ALWAYS, MOVEMENT_TYPE_IGNORE_RISES,
                    -56, 0, -56, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_BALD_MUSCULAR_MAN, CONDITION_ALWAYS, MOVEMENT_TYPE_IGNORE_RISES,
                    -56, 0, -56, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STRONGMAN, CONDITION_ALWAYS, MOVEMENT_TYPE_IGNORE_RISES, -56, 0, -56,
                    FACING_EAST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_SUNSHINES_CHILD, CONDITION_ALWAYS, MOVEMENT_TYPE_IGNORE_RISES,
                    -56, 0, -56, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_MAN_WITH_CURLY_HAIR, CONDITION_ALWAYS, MOVEMENT_TYPE_IGNORE_RISES,
                    -56, 0, -56, FACING_SOUTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

// How the ship's door opens: one tick of metatiles copied over it.
Uint16 EasternAlhafraShipDoorOpening[] = {
    MAP_EDIT_STEP_ROW(0, 0, 1, 2, 6),
    MAP_EDIT_STEPS_END,
};

// The ship's door opening as Felix walks into it.
static MAP_EDIT EasternAlhafraShipDoor = {
    .steps = EasternAlhafraShipDoorOpening, .x = 16, .y = 17,
};

CUE SceneCues[] = {
    {CUE_EXIT, EASTERN_ALHAFRA_ALHAFRA, CONDITION_ALWAYS, EASTERN_ALHAFRA_ALHAFRA},
    {STEP_CUE_WALKING_INTO(FACING_NORTH), EASTERN_ALHAFRA_EASTERN_ALHAFRA_SHIP, CONDITION_ALWAYS,
     SCRIPT_REF(scEasternAlhafraEnterShip)},
    {CUE_TALK, ACTOR_SAILOR_GIVING_UP, CONDITION_ALWAYS, SCRIPT_REF(scEasternAlhafraTalkToSailor)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ), ACTOR_SAILOR_GIVING_UP | CUE_SUBJECT_OWN_EFFECT,
     FLAG_TALKED_TO_SAILOR, SCRIPT_REF(scEasternAlhafraTalkToSailor)},
    {CUE_TALK, ACTOR_SAILOR_WHO_PAID_FOR_THE_SHIP, CONDITION_ALWAYS, MSGNO(MsgWePaidBig)},
    {CUE_TALK, ACTOR_SAILOR_WAITING_FOR_HIS_PAL, CONDITION_ALWAYS, MSGNO(MsgWeSentMy)},
    {CUE_TALK, ACTOR_SAILOR_LONGING_FOR_CHAMPA, CONDITION_ALWAYS, MSGNO(MsgIfWeCould)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ), ACTOR_SAILOR_GIVING_UP, CONDITION_ALWAYS,
     MSGNO(MsgPeopleCallUs)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ), ACTOR_SAILOR_WHO_PAID_FOR_THE_SHIP, CONDITION_ALWAYS,
     MSGNO(MsgIThoughtIt)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ), ACTOR_SAILOR_WAITING_FOR_HIS_PAL, CONDITION_ALWAYS,
     MSGNO(MsgThatLousyRat)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ), ACTOR_SAILOR_LONGING_FOR_CHAMPA, CONDITION_ALWAYS,
     MSGNO(MsgWhenIThink)},
    {CUE_TALK, ACTOR_YOUNG_MAN_KNOCKED_DOWN, CONDITION_ALWAYS, MSGNO(MsgOooogOw)},
    {CUE_TALK, ACTOR_MAN_KNOCKED_DOWN, CONDITION_ALWAYS, MSGNO(MsgWhyDoThese)},
    {CUE_TALK, ACTOR_FIRST_WORKER, CONDITION_ALWAYS, MSGNO(MsgStupidBriggs)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ), ACTOR_YOUNG_MAN_KNOCKED_DOWN, CONDITION_ALWAYS,
     MSGNO(MsgBriggsSPirates)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ), ACTOR_MAN_KNOCKED_DOWN, CONDITION_ALWAYS,
     MSGNO(MsgIJustCame)},
    {PSYNERGY_ON_ACTOR(ABILITY_MIND_READ), ACTOR_FIRST_WORKER, CONDITION_ALWAYS,
     MSGNO(MsgBriggsSaidTheBoat)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_ACTS), METATILE_MAST_BLOCK,
     FLAG_ALHAFRA_MAST_CLEARED, SCRIPT_REF(scEasternAlhafraBurstMastBlock)},
    {PSYNERGY_ON_ACTOR(ABILITY_LASH), ACTOR_ROPE_POST, FLAG_EASTERN_ALHAFRA_ROPE_LASHED, 0},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS), ACTOR_STAKE,
     FLAG_EASTERN_ALHAFRA_STAKE_POUNDED, SCRIPT_REF(scEasternAlhafraPoundStake)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST), ACTOR_DOCK_CRATE,
     FLAG_DOCK_CRATE_SUNK, SCRIPT_REF(scEasternAlhafraStartPushing)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_DOCK_CRATE, FLAG_DOCK_CRATE_SUNK,
     SCRIPT_REF(scEasternAlhafraFinishPushing)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST), ACTOR_SAIL_CRATE,
     FLAG_SAIL_CRATE_SUNK, SCRIPT_REF(scEasternAlhafraStartPushing)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_SAIL_CRATE, FLAG_SAIL_CRATE_SUNK,
     SCRIPT_REF(scEasternAlhafraFinishPushing)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST), ACTOR_ROCK_UNDER_LOG,
     FLAG_ROCK_UNDER_LOG_SUNK, SCRIPT_REF(scEasternAlhafraStartPushingRockUnderLog)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_ROCK_UNDER_LOG, FLAG_ROCK_UNDER_LOG_SUNK,
     SCRIPT_REF(scEasternAlhafraFinishPushingRockUnderLog)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST), ACTOR_EAST_POLE_ROCK,
     FLAG_EAST_POLE_ROCK_SUNK, SCRIPT_REF(scEasternAlhafraStartPushing)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_EAST_POLE_ROCK, FLAG_EAST_POLE_ROCK_SUNK,
     SCRIPT_REF(scEasternAlhafraFinishPushing)},
    {CUE_PUSH, 0, CONDITION_ALWAYS, SCRIPT_REF(scEasternAlhafraStartPushing)},
    {CUE_PUSHED, 0, CONDITION_ALWAYS, SCRIPT_REF(scEasternAlhafraFinishPushing)},
    {STEP_CUE_WALKING_INTO(FACING_NORTH), METATILE_WEST_POLE, CONDITION_ALWAYS,
     SCRIPT_REF(scEasternAlhafraPushAhead)},
    {STEP_CUE_WALKING_INTO(FACING_SOUTH), METATILE_WEST_POLE, CONDITION_ALWAYS,
     SCRIPT_REF(scEasternAlhafraPushAhead)},
    {STEP_CUE_WALKING_INTO(FACING_NORTH), METATILE_WEST_POLE_TIP, CONDITION_ALWAYS,
     SCRIPT_REF(scEasternAlhafraPushAhead)},
    {STEP_CUE_WALKING_INTO(FACING_NORTH), METATILE_BESIDE_LOG, CONDITION_ALWAYS,
     SCRIPT_REF(scEasternAlhafraRollLog)},
    {STEP_CUE_WALKING_INTO(FACING_SOUTH), METATILE_BESIDE_LOG, CONDITION_ALWAYS,
     SCRIPT_REF(scEasternAlhafraRollLog)},
    {STEP_CUE_WALKING_INTO(FACING_NORTHWEST), METATILE_WEST_POLE, CONDITION_ALWAYS,
     SCRIPT_REF(scEasternAlhafraIgnoreDiagonalStep)},
    {STEP_CUE_WALKING_INTO(FACING_NORTH_NORTHWEST), METATILE_WEST_POLE, CONDITION_ALWAYS,
     SCRIPT_REF(scEasternAlhafraIgnoreDiagonalStep)},
    {STEP_CUE_WALKING_INTO(FACING_SOUTHEAST), METATILE_WEST_POLE, CONDITION_ALWAYS,
     SCRIPT_REF(scEasternAlhafraIgnoreDiagonalStep)},
    {STEP_CUE_WALKING_INTO(FACING_SOUTH_SOUTHEAST), METATILE_WEST_POLE, CONDITION_ALWAYS,
     SCRIPT_REF(scEasternAlhafraIgnoreDiagonalStep)},
    {STEP_CUE_WALKING_INTO(FACING_NORTHWEST), METATILE_BESIDE_LOG, CONDITION_ALWAYS,
     SCRIPT_REF(scEasternAlhafraIgnoreDiagonalStep)},
    {STEP_CUE_WALKING_INTO(FACING_NORTH_NORTHWEST), METATILE_BESIDE_LOG, CONDITION_ALWAYS,
     SCRIPT_REF(scEasternAlhafraIgnoreDiagonalStep)},
    {STEP_CUE_WALKING_INTO(FACING_SOUTHEAST), METATILE_BESIDE_LOG, CONDITION_ALWAYS,
     SCRIPT_REF(scEasternAlhafraIgnoreDiagonalStep)},
    {STEP_CUE_WALKING_INTO(FACING_SOUTH_SOUTHEAST), METATILE_BESIDE_LOG, CONDITION_ALWAYS,
     SCRIPT_REF(scEasternAlhafraIgnoreDiagonalStep)},
    {CUE_STEP, METATILE_BY_CABIN_DOOR, CONDITION_ALWAYS,
     SCRIPT_REF(scEasternAlhafraStepByCabinDoor)},
    {CUE_STEP, METATILE_PIER, FLAG_WORKERS_TOLD_MAYOR,
     SCRIPT_REF(scEasternAlhafraWorkersTellMayor)},
    {CUE_STEP, METATILE_PIER_FOOT, FLAG_ALHAFRA_SHIP_GONE,
     SCRIPT_REF(scEasternAlhafraBriggsStealsShip)},
    {CUE_STEP, METATILE_ACROSS_DECK, FLAG_ASKED_TO_HELP,
     SCRIPT_REF(scEasternAlhafraAskToHelpWithMast)},
    {CUE_STEP, METATILE_BELOW_MAST_BLOCK, FLAG_GAVE_UP_ON_MAST_BLOCK,
     SCRIPT_REF(scEasternAlhafraGiveUpOnMastBlock)},
    {CUE_STEP, METATILE_BESIDE_MAST_BLOCK, FLAG_REACHED_MAST_BLOCK,
     SCRIPT_REF(scEasternAlhafraReachMastBlock)},
    {CUE_TABLE_END},
};

// Which of EasternAlhafraWaveLines' two tables the screen reads; the other is being filled.
static Uint8 EasternAlhafraWaveTableIndex[] = {
    0,
};

// The two workers' steps about the mayor as they insist the block is gone
// (scEasternAlhafraWorkersTellMayor), each ending facing west.
static Sint32 EasternAlhafraFirstWorkerCheerScript[] = {
    SC_ANIMATION(ANIM_WALK),
    SC_MOVE_BY(0, 0, 8),
    SC_SYNC,
    SC_MOVE_BY(16, 0, 16),
    SC_SYNC,
    SC_MOVE_BY(16, 0, -16),
    SC_SYNC,
    SC_MOVE_BY(0, 0, -16),
    SC_SYNC,
    SC_ANIMATION(ANIM_STAND),
    SC_SET(SW_FACING, FACING_WEST),
    SC_WAIT(1),
    SC_END,
};

static Sint32 EasternAlhafraSecondWorkerCheerScript[] = {
    SC_ANIMATION(ANIM_WALK),
    SC_MOVE_BY(32, 0, 32),
    SC_SYNC,
    SC_MOVE_BY(16, 0, -16),
    SC_SYNC,
    SC_MOVE_BY(2, 0, -6),
    SC_SYNC,
    SC_ANIMATION(ANIM_STAND),
    SC_SET(SW_FACING, FACING_WEST),
    SC_WAIT(1),
    SC_END,
};

// The two workers running ahead of the mayor to the pier's foot, each ending turned north-east.
static Uint32 EasternAlhafraFirstWorkerRunScript[] = {
    SC_ANIMATION(ANIM_WALK),
    SC_MOVE_BY(48, 0, 0),
    SC_SYNC,
    SC_MOVE(168, 0, 584),
    SC_SYNC,
    SC_ANIMATION(ANIM_STAND),
    SC_SET(SW_FACING, FACING_NORTHEAST),
    SC_WAIT(1),
    SC_END,
};

static Uint32 EasternAlhafraSecondWorkerRunScript[] = {
    SC_ANIMATION(ANIM_WALK),
    SC_MOVE_BY(48, 0, 0),
    SC_SYNC,
    SC_MOVE(184, 0, 584),
    SC_SYNC,
    SC_ANIMATION(ANIM_STAND),
    SC_SET(SW_FACING, FACING_NORTHEAST),
    SC_WAIT(1),
    SC_END,
};

// The mayor, Jiya and the workers leaving the pier for town, one after another
// (scEasternAlhafraMayorFindsShipGone).
static Sint32 EasternAlhafraRunOffScript[] = {
    SC_ANIMATION(ANIM_WALK),
    SC_MOVE(152, 0, 640),
    SC_SYNC,
    SC_MOVE_BY(-80, 0, 0),
    SC_SYNC,
    SC_MOVE_BY(-32, 0, -32),
    SC_SYNC,
    SC_MOVE_BY(-24, 0, 0),
    SC_SYNC,
    SC_WAIT(1),
    SC_END,
};
// clang-format on

// The "?" bubbles scActorPopQuestionMarks pops: each frees itself once its wait
// is over.
static Uint32 QuestionMarkScript[] = {
    SC_RELEASE,
};
