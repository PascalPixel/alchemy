// Taopo Swamp, over the bridge west of Yallam: an optional dungeon of eleven rooms that share this
// overlay.
//
// In the swamp outside, Move pulls the stump at the end of the broken plank bridge into the mud so
// Felix can hop the gap, and each step through the mud sinks him deeper until he goes under and
// comes up on firm ground, unless a bubble lifts him out first. Whirlwind blows away the weeds over
// three cave mouths at the foot of the cliffs, and Growth grows the sprout beside the eastern cave
// into a vine. Behind the westernmost clump of weeds, a small cave holds a buried Tear Stone.
// Behind the eastern clump of weeds, stairs lead down to the vents room, where vents in the north
// wall puff gusts that blow Felix off the ledge into the room below; there Cyclone scatters the
// weeds hiding the Bramble Seed and a Mad Plant. Moving the vents room's east pillar over its vent
// sends the next gust onto Flower, the Venus Djinni, which falls to that same room below. A passage
// north from the vents room ends at the second Tear Stone. Behind the third clump of weeds lie the
// pool, the ice pillar room with a round spot in a gust that Douse wets and Frost freezes into an
// ice pillar, and the rope room, where drops from the ceiling fill a second spot. Below them,
// glowing red rocks cooled with Douse and pushed into the lava make stepping stones (in the lava
// stream room, and in the lava rocks' room with the Vial's chest); Tremor on the pillar under a
// rock pile dries a lava stream into a passage; and in the dark rooms beyond, cooling the last
// glowing rock shows where the Star Dust is buried.
#include "edition.h"
#include "field/actor_script.h"
#include "field/call.h"
#include "field/script_inline.h"
#include "field/field_engine.h"
#include "field/field_engine_script.h"
#include "field/field_sprite.h"
#include "game/game.h"
#include "scene/scene.h"
#include "scene/ground_effects.h"

Sint32 fdMapGetTerrainHeight(Sint32 terrain, Sint32 x, Sint32 z);

// What the rooms' map metatiles do when Felix steps on them or casts at them, beside their exits,
// which scene_exits.h numbers, and the vents' gusts (CUE_FIRST_GUST).
enum
{
    // Outside: the swamp's mud, its bubbles, and the four metatiles at its edges that count as firm
    // ground.
    CUE_MUD                = 60,
    CUE_BUBBLE             = 61,
    CUE_FIRM_GROUND        = 62,
    // The buried Tear Stones' spots, in the cave behind the westernmost clump of weeds and in the
    // cave north of the vents room.
    CUE_FIRST_TEAR_STONE   = 50,
    CUE_SECOND_TEAR_STONE  = 51,
    // In the room below the vents: weeds Cyclone scatters, the weeds over the Bramble Seed and
    // those the Mad Plant hides in.
    CUE_WEEDS              = 30,
    CUE_BRAMBLE_SEED_WEEDS = 31,
    CUE_MAD_PLANT_WEEDS    = 32,
    // In the lava rocks' room, the metatile Felix jumps from onto the sunken rock.
    CUE_JUMP_TO_ROCK       = 64,
    // The Star Dust's spot in the last dark chamber.
    CUE_STAR_DUST          = 50
};

// The doors between rooms that share one map, each numbered as the exit at its side and as the
// entrance the other side's exit leads to.
enum
{
    // The stairs down from the passage north of the vents room into the cave of the second Tear
    // Stone, and back up.
    TEAR_STONES_PASSAGE_TO_CAVE      = 8,
    TEAR_STONES_CAVE_TO_PASSAGE      = 9,
    // In the ice pillar room, past the pool, the way from the pillar's south room to the round
    // spot's north room, and back.
    ICE_PILLAR_SOUTH_TO_NORTH_ROOM   = 4,
    ICE_PILLAR_NORTH_TO_SOUTH_ROOM   = 5,
    // The rope room's passage: the doorway in the north wall of the round spot's part, and the
    // south end of the rope posts' part.
    ROPE_ROUND_SPOT_TO_ROPE_POSTS    = 4,
    ROPE_ROPE_POSTS_TO_ROUND_SPOT    = 5,
    // The Star Dust's three dark rooms: the first, below the lava stream room, the middle one, and
    // the last chamber.
    STAR_DUST_FIRST_TO_MIDDLE_ROOM   = 3,
    STAR_DUST_MIDDLE_TO_FIRST_ROOM   = 4,
    STAR_DUST_MIDDLE_TO_LAST_CHAMBER = 5,
    STAR_DUST_LAST_CHAMBER_TO_MIDDLE = 6
};

// The swamp's actors outside (SceneIdTaopoSwampMud).
typedef enum TAOPO_SWAMP_MUD_ACTOR_ID
{
    // The five bushes of weeds Whirlwind blows away (SPRITE_WEEDS), each kept gone by its flag,
    // FLAG_TAOPO_SWAMP_BUSH_BLOWN plus its id. Three of them cover cave mouths at the foot of the
    // cliffs, which open once they are gone.
    ACTOR_FIRST_BUSH            = ACTOR_FIRST_PLACED,
    // The westernmost bush, at metatile (13, 8), over the cave of the first Tear Stone; the next
    // two, east of it, cover nothing.
    ACTOR_TEAR_STONES_WEST_BUSH = ACTOR_FIRST_BUSH,
    // The bush at metatile (37, 11), over the way to the pool.
    ACTOR_POOL_BUSH             = ACTOR_FIRST_BUSH + 3,
    // The bush at metatile (44, 16), over the stairs down to the vents room.
    ACTOR_TEAR_STONES_EAST_BUSH,
    ACTOR_LAST_BUSH = ACTOR_TEAR_STONES_EAST_BUSH,
    // The sprout at metatile (47, 17), east of the eastern cave, which Growth grows into a vine
    // (SPRITE_SPROUT).
    ACTOR_MUD_SPROUT,
    // The stump at the east end of the broken plank bridge, metatile (13, 16), which Move pulls
    // into the mud (SPRITE_STUMP).
    ACTOR_MUD_STUMP
} TAOPO_SWAMP_MUD_ACTOR_ID;

// Flower, the Venus Djinni: on its ledge in the vents room, then, blown off it, in the room below
// (SceneIdTaopoSwampFlower).
#define ACTOR_FLOWER ACTOR_FIRST_PLACED

// The vents room's pillars Move pushes over a vent (SceneIdTaopoSwampVents).
typedef enum TAOPO_SWAMP_VENTS_ACTOR_ID
{
    ACTOR_WEST_VENT_PILLAR = ACTOR_FLOWER + 1,
    ACTOR_EAST_VENT_PILLAR
} TAOPO_SWAMP_VENTS_ACTOR_ID;

// The actors of the rooms past the pool (SceneIdTaopoSwampIcePillar): the round spot in the north
// room, and the pillar by the gap in the south one.
typedef enum TAOPO_SWAMP_ICE_PILLAR_ACTOR_ID
{
    // The round spot in a vent's gust that Douse wets and Frost freezes (SPRITE_PUDDLE).
    ACTOR_ICE_PILLAR_PUDDLE = ACTOR_FIRST_PLACED,
    // The pillar Move drops into the gap.
    ACTOR_GAP_PILLAR
} TAOPO_SWAMP_ICE_PILLAR_ACTOR_ID;

// The rope room's actors (SceneIdTaopoSwampRope).
typedef enum TAOPO_SWAMP_ROPE_ACTOR_ID
{
    // The two posts Lash ties a rope between (SPRITE_TIGHTROPE_POST).
    ACTOR_WEST_ROPE_POST = ACTOR_FIRST_PLACED,
    ACTOR_EAST_ROPE_POST,
    // The round spot the ceiling drips onto, in a vent's gust (SPRITE_PUDDLE).
    ACTOR_DRIP_PUDDLE
} TAOPO_SWAMP_ROPE_ACTOR_ID;

// The lava rocks' room's two glowing rocks (SceneIdTaopoSwampLavaRocks, SPRITE_EMBER_STONE): on the
// way to the chest and by the way out.
typedef enum TAOPO_SWAMP_LAVA_ROCKS_ACTOR_ID
{
    ACTOR_CHEST_ROCK = ACTOR_FIRST_PLACED,
    ACTOR_EXIT_ROCK
} TAOPO_SWAMP_LAVA_ROCKS_ACTOR_ID;

// The lava stream room's actors (SceneIdTaopoSwampLavaStream).
typedef enum TAOPO_SWAMP_LAVA_STREAM_ACTOR_ID
{
    // The glowing rock by the lava, and the one Tremor knocks out of the pillar
    // (SPRITE_EMBER_STONE).
    ACTOR_TREMOR_LAVA_ROCK = ACTOR_FIRST_PLACED + 1,
    ACTOR_TREMOR_PILLAR_ROCK,
    // The pillar Tremor shakes, and the rock pile on it that rolls off.
    ACTOR_TREMOR_PILLAR,
    ACTOR_TREMOR_ROCK_PILE = ACTOR_FIRST_PLACED + 11
} TAOPO_SWAMP_LAVA_STREAM_ACTOR_ID;

// The clods Tremor bursts out of the pillar.
#define TREMOR_CLODS          16

// The pictures of the lava stream room's pool cooling, 13 by 5 metatiles each, stacked up the map
// from row 114 to row 64 at x 50.
#define POOL_COOLING_PICTURES 11

// The glowing rocks that light the Star Dust's rooms, the first room's and the last chamber's
// (SceneIdTaopoSwampStarDust, SPRITE_EMBER_STONE).
typedef enum TAOPO_SWAMP_STAR_DUST_ACTOR_ID
{
    ACTOR_DARK_ROCK = ACTOR_FIRST_PLACED,
    ACTOR_LAST_ROCK
} TAOPO_SWAMP_STAR_DUST_ACTOR_ID;

// Whirlwind's flags for the swamp's bushes, one per actor id from ACTOR_FIRST_BUSH.
#define FLAG_TAOPO_SWAMP_BUSH_BLOWN                 0x8d8
// Set once the swamp's stump has sunk.
#define FLAG_TAOPO_SWAMP_STUMP_SUNK                 0x8e5
// Set once Move has left the vents room's west or east pillar over its vent.
#define FLAG_TAOPO_SWAMP_WEST_PILLAR_OVER_VENT      0xa6d
#define FLAG_TAOPO_SWAMP_EAST_PILLAR_OVER_VENT      0xa6e
// Set once the pillar has dropped into the gap.
#define FLAG_TAOPO_SWAMP_PILLAR_IN_GAP              0xa6f
// Set once the party has taken the Bramble Seed buried under the Flower room's weeds, at
// (BRAMBLE_SEED_X, BRAMBLE_SEED_Z).
#define FLAG_TAOPO_SWAMP_BRAMBLE_SEED_TAKEN         0xf99
#define BRAMBLE_SEED_X                              264
#define BRAMBLE_SEED_Z                              664
// Set once Scoop has dug up the Star Dust.
#define FLAG_TAOPO_SWAMP_STAR_DUST_DUG_UP           FLAG_AREA_TEMP_48
// Set once the Mad Plant hiding in the Flower room's weeds has been beaten.
#define FLAG_TAOPO_SWAMP_MAD_PLANT_BEATEN           0x9b6
// Set once Growth has grown the swamp's sprout into a vine.
#define FLAG_TAOPO_SWAMP_VINE_GROWN                 FLAG_SCENE_TEMP_20
// The round spot in a vent's gust (ACTOR_ICE_PILLAR_PUDDLE, ACTOR_DRIP_PUDDLE): set while it holds
// water, a puddle or an ice pillar.
#define FLAG_TAOPO_SWAMP_SPOT_WET                   FLAG_SCENE_TEMP_20
// Set while Frost has turned the spot's water into an ice pillar.
#define FLAG_TAOPO_SWAMP_SPOT_FROZEN                FLAG_SCENE_TEMP_21
// Set while the spot holds a puddle Frost can freeze.
#define FLAG_TAOPO_SWAMP_SPOT_PUDDLE                FLAG_SCENE_TEMP_22
// The drops the rope room's spot has caught, up to four: a byte of flags.
#define FLAG_BYTE_TAOPO_SWAMP_DROPS_CAUGHT          FLAG_SCENE_TEMP_30
// Set once Scoop has dug up the tear stones' room's buried Tear Stone n (0 or 1), under treasure
// actor n.
#define FLAG_TAOPO_SWAMP_TREASURE_DUG_UP(n)         (FLAG_AREA_TEMP_00 + (n))
// Set once Flower has been blown off its ledge into its own room.
#define FLAG_TAOPO_SWAMP_FLOWER_OFF_LEDGE           FLAG_AREA_TEMP_10
// Set once Tremor has dried the lava stream north of the pillar into a passage, and cooled the pool
// below.
#define FLAG_TAOPO_SWAMP_PASSAGE_OPEN               FLAG_AREA_TEMP_30
// Set once Lash has tied the rope between the rope room's two posts.
#define FLAG_TAOPO_SWAMP_ROPE_TIED                  FLAG_AREA_TEMP_08
// Each glowing rock's flags: _COOLED once Douse has cooled it, _UNMOVABLE while Move cannot push it
// (until it is cooled, and once it has sunk), _SUNK once it has sunk into the lava as a stepping
// stone.
#define FLAG_TAOPO_SWAMP_TREMOR_LAVA_ROCK_COOLED    FLAG_AREA_TEMP_31
#define FLAG_TAOPO_SWAMP_TREMOR_LAVA_ROCK_UNMOVABLE FLAG_AREA_TEMP_32
#define FLAG_TAOPO_SWAMP_TREMOR_LAVA_ROCK_SUNK      FLAG_AREA_TEMP_33
#define FLAG_TAOPO_SWAMP_PILLAR_ROCK_COOLED         FLAG_AREA_TEMP_34
#define FLAG_TAOPO_SWAMP_PILLAR_ROCK_UNMOVABLE      FLAG_AREA_TEMP_35
#define FLAG_TAOPO_SWAMP_PILLAR_ROCK_SUNK           FLAG_AREA_TEMP_36
#define FLAG_TAOPO_SWAMP_CHEST_ROCK_COOLED          FLAG_AREA_TEMP_38
#define FLAG_TAOPO_SWAMP_CHEST_ROCK_UNMOVABLE       FLAG_AREA_TEMP_39
#define FLAG_TAOPO_SWAMP_CHEST_ROCK_SUNK            FLAG_AREA_TEMP_3A
#define FLAG_TAOPO_SWAMP_EXIT_ROCK_COOLED           FLAG_AREA_TEMP_3B
#define FLAG_TAOPO_SWAMP_EXIT_ROCK_UNMOVABLE        FLAG_AREA_TEMP_3C
#define FLAG_TAOPO_SWAMP_EXIT_ROCK_SUNK             FLAG_AREA_TEMP_3D
#define FLAG_TAOPO_SWAMP_DARK_ROCK_COOLED           FLAG_AREA_TEMP_40
#define FLAG_TAOPO_SWAMP_DARK_ROCK_UNMOVABLE        FLAG_AREA_TEMP_41
#define FLAG_TAOPO_SWAMP_LAST_ROCK_COOLED           FLAG_AREA_TEMP_42
#define FLAG_TAOPO_SWAMP_LAST_ROCK_UNMOVABLE        FLAG_AREA_TEMP_43

void          syGameFlagSetByte(Sint32 flag, Sint32 value);
void          scVentSetGust(Sint32 index, FIXED speed);
void          scVentSetId(Sint32 slot, Sint32 id);

extern Sint32 TaopoSwampSteamPuffs;
extern Sint32 TaopoSwampPassageTicks;
extern Sint32 TaopoSwampPoolTicks;
extern Uint32 TaopoSwampPuffSteamScript[];
void          scTaopoSwampDarkenRoom(Sint32 fade);
// Shows message in a script; when someone in the party has Scoop, the field menu then opens
// (fdScriptShowMessageAndOfferScoop, through the overlay's own import row).
void          scTaopoSwampShowMessage(Sint32 msg);
Sint32        scVentGetCounter(void);
#ifdef MODERN
void scVentSetBlowing(Sint32 index, Sint32 blowing);
#endif
Sint32 scVentAdvanceCounter(Sint32 limit);

// Where Felix stands in the swamp outside (SCENE_STATE.footing).
typedef enum MUD_FOOTING
{
    FOOTING_FIRM_GROUND = 0,
    FOOTING_MUD         = 1, // sinking a little with each step
    FOOTING_BUBBLE      = 2  // lifted out of the mud by a bubble
} MUD_FOOTING;

// SCENE_STATE.depth for one row of the leader sunk.
#define MUD_DEPTH_ROW 256

// The swamp's state outside: where Felix stands, how deep he has sunk (MUD_DEPTH_ROW to a row of
// the sprite) and the middle of the last firm metatile he stood on.
typedef struct SCENE_STATE
{
    Sint16 footing; // MUD_FOOTING
    Sint16 depth;
    FIXED  x;
    FIXED  z;
} SCENE_STATE;

// The scene's view of SceneStateWork (system/globals.h).
#define SceneStateWork   (*(SCENE_STATE *)SceneStateWork)

// The colour of the sprite palette the mud's splashes are drawn in (SPRITE_COLOR_FILL reads it from
// DecodeFillByte).
#define MUD_COLOR        93

// How many rows the leader sinks into the mud before it pulls them back out, and how many the stump
// sinks before it is gone.
#define LEADER_SINK_ROWS 20
#define STUMP_SINK_ROWS  24
// Each tick the leader walks on the mud sinks them by this share of the full depth, and 1 more.
#define MUD_SINK_TICKS   96

// The vents' gusts: each vent blows south along a column of metatiles whose step cue is
// CUE_FIRST_GUST plus its place in its room's list (TaopoSwampVentsGustVents,
// TaopoSwampIcePillarGustVents), and walking south off the end of one of the vents room's first
// seven, or the round spot's, drops the leader to the room below by the exit of the same number.
enum
{
    CUE_FIRST_GUST       = 10,
    // Past the pool, the gust's metatile beyond the round spot, and its metatiles from the vent to
    // the spot, which an ice pillar on the spot stops.
    CUE_PAST_SPOT_GUST   = CUE_FIRST_GUST,
    CUE_SPOT_GUST        = CUE_FIRST_GUST + 2,
    // In the vents room, the gusts of the vents the east and west pillars can be moved over.
    CUE_EAST_PILLAR_GUST = CUE_FIRST_GUST + 2,
    CUE_WEST_PILLAR_GUST = CUE_FIRST_GUST + 8,
    // Raised while the vent beside the covered one blows on Flower's ledge.
    CUE_FLOWER_IN_GUST   = 100
};

// The vents room's vents beside the two its pillars can cover, as places in TaopoSwampVentsVents:
// covering one makes the one beside it blow twice as far, and the one beside the east pillar's then
// reaches Flower's ledge.
enum
{
    VENT_BESIDE_WEST_PILLAR = 2,
    VENT_BESIDE_EAST_PILLAR = 8
};

void                   scVentBounce(ACTOR *actor);
extern Uint32          DustBurstScript[];
extern Sint32          TaopoSwampSparkleTick;
void                   scTaopoSwampSparkleStarDust(void);
void                   scTaopoSwampFocusMapOn(Sint32 x, Sint32 z);
void                   scTaopoSwampSaveFirmGround(void);
void                   scTaopoSwampFillDripSpot(Sint32 caster, Sint32 id);
extern Sint32          TaopoSwampDripFromCeilingScript[];
extern Sint32          TaopoSwampDropFalls[];
void                   scTaopoSwampShatterIcePillar(Sint32 id);
void                   scTaopoSwampBlowAwayPuddle(Sint32 id);
extern Uint32          TaopoSwampSparkFades[];
extern Sint32          TaopoSwampDripAtRandomScript[];
extern Uint8           MsgIThoughtI;
void                   scTaopoSwampPuffSteam(void);
void                   scTaopoSwampOpenPassage(void);
void                   scTaopoSwampFlickerPool(void);

// Copies what metatiles do and their flags, as the frozen spots do
// (fdMapGridCopyMetatileAttributes).
static __inline__ void scTaopoSwampCopyMetatileAttributes(
    Sint32 srcX, Sint32 srcZ, Sint32 width, Sint32 height, Sint32 x, Sint32 z)
{
    fdMapGridCopyMetatileAttributes(srcX, srcZ, width, height, x, z);
}

// Actor id jumps down off the ledge before it (fdActorJumpDownLedge).
static __inline__ void scTaopoSwampJumpDownLedge(Sint32 id, Sint32 pose, Sint32 param)
{
    fdActorJumpDownLedge(id, pose, param);
}

// Copies the map metatiles the leader's Psynergy touches (fdTileCopiesCopyTouchedMetatiles).
static __inline__ void scTaopoSwampCopyTouchedMetatiles(
    Sint32 srcX, Sint32 srcZ, Sint32 width, Sint32 height, Sint32 x, Sint32 z, Sint32 layer)
{
    fdTileCopiesCopyTouchedMetatiles(srcX, srcZ, width, height, x, z, layer);
}

// Cyclone scatters the Flower room's weeds where it touches them: the weeds' 14 by 8 metatiles from
// (14, 37) take the metatiles of the bare block at (76, 70).
#define scTaopoSwampScatterWeedMetatiles()                                                         \
    scTaopoSwampCopyTouchedMetatiles(76, 70, 14, 8, 14, 37, 0)

// Creates an actor of sprite type at x, y, z.
static __inline__ ACTOR *scTaopoSwampCreateActor(Sint32 type, Sint32 x, Sint32 y, Sint32 z)
{
    return syImportActorCreate(type, x, y, z);
}

// The Mad Plant leaps out of the weeds at the leader (fdMadPlantLeapAtLeader).
static __inline__ void scTaopoSwampLeapAtLeader(Sint32 sprite, Sint32 x, Sint32 z)
{
    fdMadPlantLeapAtLeader(sprite, x, z);
}

Sint32 scVentIsBlowing(Sint32 index);

void   scTaopoSwampFocusMapMiddle();
void   scTaopoSwampJumpForward(void);

void   scTaopoSwampGrowVine(void);

void   scTaopoSwampUncoverBrambleSeed(void);

void   scTaopoSwampStartMadPlantBattle(void);

void   scTaopoSwampTremorPillar(void);

void   scTaopoSwampSinkInMud(void);

void   scTaopoSwampRiseOnBubble(void);

void   scTaopoSwampStepOnFirmGround(void);

// Talking to Flower, the Venus Djinni, starts its battle.
void   scTaopoSwampFightFlower(void)
{
    fdRequestDjinnBattle(ACTOR_FLOWER, DJINNI_FLOWER);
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

extern ACTOR_PLACE TaopoSwampPlacements[];
extern ACTOR_PLACE TaopoSwampMudActorPlacements[];
extern ACTOR_PLACE TaopoSwampFlowerActorPlacements[];
extern ACTOR_PLACE TaopoSwampVentsActorPlacements[];
extern ACTOR_PLACE TaopoSwampIcePillarActorPlacements[];
extern ACTOR_PLACE TaopoSwampRopeActorPlacements[];
extern ACTOR_PLACE TaopoSwampLavaStreamActorPlacements[];
extern ACTOR_PLACE TaopoSwampLavaRocksActorPlacements[];
extern ACTOR_PLACE TaopoSwampStarDustActorPlacements[];

const ACTOR_PLACE *scGetActorPlacements(void)
{
    Sint16 scene = MainRoutineStateWork.next;

    if (scene == SCENE_TAOPO_SWAMP_MUD)
        return TaopoSwampMudActorPlacements;
    if (scene == SCENE_TAOPO_SWAMP_FLOWER)
        return TaopoSwampFlowerActorPlacements;
    if (scene == SCENE_TAOPO_SWAMP_VENTS)
        return TaopoSwampVentsActorPlacements;
    if (scene == SCENE_TAOPO_SWAMP_ICE_PILLAR)
        return TaopoSwampIcePillarActorPlacements;
    if (scene == SCENE_TAOPO_SWAMP_ROPE)
        return TaopoSwampRopeActorPlacements;
    if (scene == SCENE_TAOPO_SWAMP_LAVA_ROCKS)
        return TaopoSwampLavaRocksActorPlacements;
    if (scene == SCENE_TAOPO_SWAMP_LAVA_STREAM)
        return TaopoSwampLavaStreamActorPlacements;
    if (scene == SCENE_TAOPO_SWAMP_STAR_DUST)
        return TaopoSwampStarDustActorPlacements;
    return TaopoSwampPlacements;
}

// Whirlwind on one of the five bushes of weeds at the foot of the swamp's cliffs blows it away for
// good. Three hide cave mouths: the westernmost, at metatile (13, 8), the way to the first Tear
// Stone; the one at metatile (37, 11), the way to the pool; and the one at metatile (44, 16), the
// stairs down to the vents room. The two just east of the first, at (16, 7) and (18, 7), hide
// nothing. The bush's flag, FLAG_TAOPO_SWAMP_BUSH_BLOWN plus its actor, keeps it gone and opens the
// exit behind it.
void scTaopoSwampBlowAwayBush(Sint32 unused, Sint32 id)
{
    syGameFlagSet(FLAG_TAOPO_SWAMP_BUSH_BLOWN + id);
}

// Growth on the sprout beside the eastern cave, metatile (47, 17), grows it into a vine up the
// cliff, which Felix can then climb. Its two metatiles take the climbable metatiles kept at (50,
// 16).
void scTaopoSwampGrowVine(void)
{
    fdMapGridCopyMetatileAttributes(50, 16, 1, 2, 47, 16);
    fdScriptSetFlag(FLAG_TAOPO_SWAMP_VINE_GROWN);
}

struct CHILD_GROUP;

extern Uint32 TaopoSwampSplashFades[];

// Move pulling the stump at the east end of the broken plank bridge west into the gap at metatile
// (12, 16) drops it into the mud there: it slowly sinks, throwing up mud, two rings spread where it
// went under, and it stays gone, so Felix can hop across the gap. It sinks a row of its picture
// every three ticks, and FLAG_TAOPO_SWAMP_STUMP_SUNK keeps it from being placed again.
void          scTaopoSwampSinkStump(Sint32 unused, Sint32 id)
{
    ACTOR     *actor = fdActorGetById(id);
    ACTOR     *splash, *spark;
    FIELD_SPR *sprite, *splashSprite, *sparkSprite;
    Sint32     i;
    FIXED      x, z;
    Sint32     k;

    if (FIELD_METATILE(actor->x.fixed) != 12)
        return;
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    actor->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    sySynch(5);
    actor->motionFlags = 0;
    actor->velocityY   = 0;
    actor->y.fixed     = toFIXED(4);
    sprite             = actor->sprite;
    for (i = 0; i <= STUMP_SINK_ROWS; i++)
    {
        ((SPR *)sprite)->sunkRows  = i;
        sprite->flags             |= SPRITE_FLAG_SUNK;
        sprite->flags             &= ~SPRITE_FLAG_SHADOW;
        k                          = i;
        sprite->dirty              = 1;
        k                         &= 3;
        if (k == 0)
        {
            x      = actor->x.fixed + syRandom() * 2 - syRandom() * 2;
            z      = actor->z.fixed + syRandom() * 2 - syRandom() * 2;
            splash = (scFieldActorCreate(SPRITE_WADING_SPLASH, x, actor->y.fixed, z));
            if (splash != 0)
            {
                splashSprite         = splash->sprite;
                splash->groundHeight = actor->groundHeight;
                fdActorStartScript(splash, TaopoSwampSplashFades);
                splash->motionFlags = 0;
                if (splashSprite != 0)
                {
                    fdSpriteStartAnimation(splashSprite, 1);
                    splashSprite->flags    = k;
                    splashSprite->priority = sprite->priority;
                    fdSpriteSetAnimationColorModes(splashSprite, SPRITE_COLOR_FILL);
                    fdSpriteSetAnimationSpeed(splashSprite, ANIM_STEP_NORMAL / 2);
                }
            }
        }
        sySynch(3);
    }

    actor->spriteStorageKind = 0;
    actor->y.fixed           = 0;
    for (i = 0; i < 2; i++)
    {
        spark = (scFieldActorCreate(
            SPRITE_SPLASH_RING, actor->x.fixed, actor->y.fixed, actor->z.fixed));
        if (spark != 0)
        {
            sparkSprite = spark->sprite;
            fdActorStartScript(spark, TaopoSwampSplashFades);
            spark->motionFlags = 0;
            spark->layer       = 1;
            if (sparkSprite != 0)
            {
                fdSpriteStartAnimation(sparkSprite, 2);
                sparkSprite->flags    = 0;
                sparkSprite->priority = 2;
            }
        }
        sySynch(15);
    }
    scFieldScriptWait(30);
    actor->spriteStorageKind = 1;
    fdActorSetPos(id, 0, 0);
    fdScriptEnd();
    fdScriptSetFlag(FLAG_TAOPO_SWAMP_STUMP_SUNK);
}

// Scoop on the ring of small stones in the middle of the cave at the end of the passage north of
// the vents room, metatile (25, 43), digs up a Tear Stone.
void scTaopoSwampScoopSecondTearStone(Sint32 mode)
{
    fdScriptDigUpTreasure(mode, FIELD_TREASURE_ACTOR + 1, FLAG_TAOPO_SWAMP_TREASURE_DUG_UP(1));
}

// Scoop on the ring of small stones in the middle of the small cave behind the westernmost clump of
// weeds, metatile (25, 7), digs up a Tear Stone.
void scTaopoSwampScoopFirstTearStone(Sint32 mode)
{
    fdScriptDigUpTreasure(mode, FIELD_TREASURE_ACTOR, FLAG_TAOPO_SWAMP_TREASURE_DUG_UP(0));
}

// Cyclone on the green weeds dotting the west of the room below the vents scatters their leaves and
// clears the weeds it touched.
void scTaopoSwampScatterWeeds(void)
{
    scTaopoSwampScatterWeedMetatiles();
}

// Cyclone on the weeds at metatile (16, 41), in the room below the vents, scatters them and
// uncovers the Bramble Seed there, until it has been taken. Felix, if he stands on that metatile,
// hops a step north off it.
void scTaopoSwampUncoverBrambleSeed(void)
{
    ACTOR *leader = fdActorGet(MainRoutineStateWork.leaderActorId);

    scTaopoSwampScatterWeedMetatiles();
    if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_BRAMBLE_SEED_TAKEN) == 0)
    {
        fdActorSetPos(FIELD_TREASURE_ACTOR, BRAMBLE_SEED_X, BRAMBLE_SEED_Z);
        if (FIELD_METATILE(leader->x.fixed) == FIELD_METATILE(toFIXED(BRAMBLE_SEED_X))
            && FIELD_METATILE(leader->z.fixed) == FIELD_METATILE(toFIXED(BRAMBLE_SEED_Z)))
        {
            fdScriptStart();
            scFieldScriptEndLastingPsynergy(0);
            fdActorSetAttachedEffect(MainRoutineStateWork.leaderActorId,
                                     ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
            fdActorSetDestinationOffset(MainRoutineStateWork.leaderActorId, 0, -16);
            leader->velocityY = toFIXED(6);
            scFieldActorWaitForMoveById(MainRoutineStateWork.leaderActorId);
            fdScriptEnd();
        }
    }
}

// Cyclone on the weeds at metatile (21, 40), in the room below the vents, scatters them, and until
// it is beaten a Mad Plant leaps out of them at Felix and the party must fight it, with no escape.
void scTaopoSwampStartMadPlantBattle(void)
{
    scTaopoSwampScatterWeedMetatiles();
    if (!fdScriptGetFlag(FLAG_TAOPO_SWAMP_MAD_PLANT_BEATEN))
    {
        scTaopoSwampLeapAtLeader(SPRITE_MAD_PLANT, 344, 648);
        MainRoutineStateWork.pendingDjinni = IF_FLAG_SET(FLAG_TAOPO_SWAMP_MAD_PLANT_BEATEN);
        SET_BATTLE_TYPE(BATTLE_TYPE_NO_ESCAPE);
        fdRequestBattleFromEncounterTable(ENCOUNTER_ZONE_MAD_PLANTS, 1);
    }
}

// Walking south off the ledge at the foot of a vent's gust, or blown off it, Felix springs down and
// lands in the room below: from the vents room's seven gusts (their ends from metatile (12, 16) in
// the west to (39, 16) in the east) into the room of the weeds below the vents, and from the round
// spot's gust, metatile (26, 10), into the rope room. Each gust's metatiles and the exit it leaves
// by share their number.
void scTaopoSwampDropToLowerFloor(Sint32 exit)
{
    scFieldActorSetSpritePriority(MainRoutineStateWork.leaderActorId, 3);
    scTaopoSwampJumpDownLedge(
        MainRoutineStateWork.leaderActorId, ANIM_LEADER_SPRING, LEDGE_JUMP_NO_LANDING_WAIT);
    fdScriptPlaySound(SE_FALL);
    fdScriptSetFlag(FLAG_ARRIVE_FALLING);
    scFieldScriptSetExitRequest(exit);
}

// Move pushing one of the vents room's two stone pillars in front of the vent beside it, the west
// one to metatile (17, 14) or the east one to metatile (29, 15), blocks that vent's gust and makes
// the next vent blow twice as hard; from the east pillar's, the gust then reaches Flower's ledge.
// The pillar's flag keeps it there.
void scTaopoSwampPushPillarOverVent(Sint32 unused, Sint32 id)
{
    ACTOR *actor = fdActorGet(id);

    if (id == ACTOR_WEST_VENT_PILLAR)
    {
        if (FIELD_METATILE(actor->x.fixed) == 17)
        {
            actor->z.fixed += toFIXED(1);
            scVentSetGust(VENT_BESIDE_WEST_PILLAR, toFIXED(8));
            fdScriptSetFlag(FLAG_TAOPO_SWAMP_WEST_PILLAR_OVER_VENT);
        }
    }
    else if (id == ACTOR_EAST_VENT_PILLAR)
    {
        if (FIELD_METATILE(actor->x.fixed) == 29)
        {
            actor->z.fixed += toFIXED(1);
            scVentSetGust(VENT_BESIDE_EAST_PILLAR, toFIXED(8));
            fdScriptSetFlag(FLAG_TAOPO_SWAMP_EAST_PILLAR_OVER_VENT);
        }
    }
}

extern Uint8 TaopoSwampVentsGustVents[];
extern Uint8 TaopoSwampIcePillarGustVents[];

// Stepping into the gust in front of a vent while it puffs (in the vents room, the ice pillar
// room, the rope room or the lava rocks' room), Felix is blown south, spinning, until a wall stops
// him or off the ledge into the room below. An ice pillar on a round spot, or a pillar Moved before
// a vent, stops the gust.
void         scTaopoSwampStepIntoGust(Sint32 gust)
{
    ACTOR  *leader;
    VECTOR3 pos;
    Sint32  found, result, slip;

    if (MainRoutineStateWork.next == SCENE_TAOPO_SWAMP_VENTS)
    {
        found = scVentIsBlowing(TaopoSwampVentsGustVents[gust - CUE_FIRST_GUST]);
        if (gust == CUE_EAST_PILLAR_GUST && fdScriptGetFlag(FLAG_TAOPO_SWAMP_EAST_PILLAR_OVER_VENT))
            return;
        if (gust == CUE_WEST_PILLAR_GUST && fdScriptGetFlag(FLAG_TAOPO_SWAMP_WEST_PILLAR_OVER_VENT))
            return;
    }
    if (MainRoutineStateWork.next == SCENE_TAOPO_SWAMP_ICE_PILLAR)
    {
        found = scVentIsBlowing(TaopoSwampIcePillarGustVents[gust - CUE_FIRST_GUST]);
        if (gust == CUE_PAST_SPOT_GUST && fdScriptGetFlag(FLAG_TAOPO_SWAMP_SPOT_FROZEN))
            return;
        if (gust == CUE_SPOT_GUST && fdScriptGetFlag(FLAG_TAOPO_SWAMP_SPOT_FROZEN))
            return;
    }
    if (MainRoutineStateWork.next == SCENE_TAOPO_SWAMP_ROPE)
    {
        found = scVentIsBlowing(gust - CUE_FIRST_GUST);
        if (gust == CUE_FIRST_GUST && fdScriptGetFlag(FLAG_TAOPO_SWAMP_SPOT_FROZEN))
            return;
    }
    if (MainRoutineStateWork.next == SCENE_TAOPO_SWAMP_LAVA_ROCKS)
        found = scVentIsBlowing(gust - CUE_FIRST_GUST);
    if (found == 0)
        return;
    leader = fdActorGet(MainRoutineStateWork.leaderActorId);
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    // The gust carries the leader south 2 pixels a tick, spinning, and draws them to the middle of
    // their column of metatiles.
    for (;;)
    {
        pos.x  = leader->x.fixed;
        pos.y  = leader->y.fixed;
        pos.z  = leader->z.fixed + toFIXED(8);
        result = fdMapGridCheckCollision(leader, &pos);
        if (result > 0)
            break;
        if (result < 0)
        {
            leader->facing = FACING_SOUTH;
            scTaopoSwampDropToLowerFloor(gust);
            return;
        }
        leader->z.fixed += toFIXED(2);
        slip             = (leader->x.fixed & ~FIELD_METATILE_MASK) - toFIXED(8);
        if (slip > toFIXED(1))
            slip = toFIXED(1);
        if (slip < -toFIXED(1))
            slip = -toFIXED(1);
        leader->x.fixed -= slip;
        leader->facing  += TRIG_TURN / 16;
        sySynch(1);
    }
}

// Once the east pillar covers its vent, the next gust of the vent beside it reaches Flower, the
// Venus Djinni, on its ledge at metatile (25, 19): Felix turns to it with a start, the camera moves
// to Flower, and it hops three times and falls off the ledge into the room below, where it waits
// (FLAG_TAOPO_SWAMP_FLOWER_OFF_LEDGE).
void scTaopoSwampBlowFlowerOffLedge(void)
{
    ACTOR *actor = fdActorGet(ACTOR_FLOWER);
    FIXED  speed;
    Sint32 i;

    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    fdActorFaceActor(MainRoutineStateWork.leaderActorId, ACTOR_FLOWER, 0);
    scFieldActorShowEmote(
        MainRoutineStateWork.leaderActorId, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 30);
    fdCameraMoveTo(408, CAMERA_KEEP, 312, 1);
    fdCameraWaitForArrival();
    fdActorSetAttachedEffect(ACTOR_FLOWER, ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ATTACH);
    speed = toFIXED(1) / 2;
    for (i = 0; i < 3; i++)
    {
        actor->velocityY = toFIXED(2);
        fdScriptPlaySound(SE_JUMP);
        actor->speedLimit   = speed;
        actor->acceleration = speed / 2;
        fdActorWalkByAndWait(ACTOR_FLOWER, 0, 8);
        speed += toFIXED(0.25);
    }
    fdScriptPlaySound(SE_FALL);
    actor->velocityY = toFIXED(4);
    fdActorWalkByAndWait(ACTOR_FLOWER, 0, 8);
    scFieldScriptWait(60);
    fdScriptSetFlag(FLAG_TAOPO_SWAMP_FLOWER_OFF_LEDGE);
    fdScriptEnd();
}

#include "shared/actor_wait_to_land.c"

// Move pushing the stone pillar on the ledge in the south room past the pool, metatile (15, 26),
// east off it drops the pillar into the gap at metatile (16, 26), and its top becomes a stepping
// stone Felix hops across the gap on (FLAG_TAOPO_SWAMP_PILLAR_IN_GAP). The gap's metatile takes the
// hop of the pillar's old one.
void scTaopoSwampDropPillarIntoGap(Sint32 unused, Sint32 id)
{
    ACTOR *actor = fdActorGet(id);

    if (id == ACTOR_GAP_PILLAR && FIELD_METATILE(actor->x.fixed) == 16)
    {
        scActorWaitToLand(ACTOR_GAP_PILLAR);
        fdMapGridCopyMetatileAttributes(15, 26, 1, 1, 16, 26);
        fdScriptSetFlag(FLAG_TAOPO_SWAMP_PILLAR_IN_GAP);
    }
}

// Douse on the round spot at the dead end in the north room past the pool, metatile (26, 8), in the
// gust of the vent above it, leaves a puddle there, which the next gust blows away unless Frost
// turns it to an ice pillar first.
void scTaopoSwampDouseVentSpot(Sint32 unused, Sint32 id)
{
    scFieldActorSetSpritePriority(id, 3);
    fdActorGet(id)->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;
    fdActorSetAnimation(id, 1);
    fdScriptSetFlag(FLAG_TAOPO_SWAMP_SPOT_WET);
    fdScriptSetFlag(FLAG_TAOPO_SWAMP_SPOT_PUDDLE);
}

// Frost on a round spot's puddle freezes it into a pillar of ice, which stops the gust, and Felix
// can hop onto it from the stepping stones beside it to cross the gust. The spot's metatile (spotX,
// z) takes the hop of the stepping stone at (pillarX, z): (26, 8) past the pool, (25, 27) in the
// rope room.
#define DEFINE_TAOPO_SWAMP_FREEZE_SPOT(name, pillarX, z, spotX)                                    \
    void name(Sint32 unused, Sint32 id)                                                            \
    {                                                                                              \
        scTaopoSwampCopyMetatileAttributes(pillarX, z, 1, 1, spotX, z);                            \
        scFieldActorSetSpritePriority(id, 2);                                                      \
        fdActorGet(id)->priorityFlags &= ~ACTOR_PRIORITY_UNDERFOOT;                                \
        scVentSetId(0, id);                                                                        \
        fdScriptSetFlag(FLAG_TAOPO_SWAMP_SPOT_FROZEN);                                             \
        fdScriptClearFlag(FLAG_TAOPO_SWAMP_SPOT_PUDDLE);                                           \
    }

// Frost on the puddle on the round spot past the pool, metatile (26, 8).
DEFINE_TAOPO_SWAMP_FREEZE_SPOT(TaopoSwampFreezeVentSpot, 28, 8, 26)

// The next gust shatters the ice pillar on the round spot past the pool, and Felix, if he stands on
// it, hops off south and turns to face it.
void scTaopoSwampShatterIcePillar(Sint32 id)
{
    ACTOR *leader;
    ACTOR *actor;

    fdActorSetAnimation(id, 8);
    scFieldActorSetSpritePriority(id, 3);
    fdActorGet(id)->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;
    fdActorGet(id)->update         = 0;
    scVentSetId(0, 0);
    fdScriptClearFlag(FLAG_TAOPO_SWAMP_SPOT_WET);
    fdScriptClearFlag(FLAG_TAOPO_SWAMP_SPOT_FROZEN);
    fdScriptClearFlag(FLAG_TAOPO_SWAMP_SPOT_PUDDLE);
    leader = fdActorGet(MainRoutineStateWork.leaderActorId);
    actor  = fdActorGet(id);
    if (FIELD_METATILE(actor->x.fixed) == FIELD_METATILE(leader->x.fixed)
        && FIELD_METATILE(actor->z.fixed) == FIELD_METATILE(leader->z.fixed))
    {
        fdActorSetAttachedEffect(MainRoutineStateWork.leaderActorId,
                                 ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
        fdActorWalkByAndWait(MainRoutineStateWork.leaderActorId, 0, 16);
        scFieldScriptWait(2);
        fdActorFaceDirection(MainRoutineStateWork.leaderActorId, FACING_NORTH, 0);
        scFieldScriptWait(10);
    }
    fdMapGridCopyMetatileAttributes(22, 8, 1, 1, 26, 8);
}

// The next gust blows the puddle off the round spot past the pool.
void scTaopoSwampBlowAwayPuddle(Sint32 id)
{
    fdActorSetAnimation(id, 7);
    scFieldActorSetSpritePriority(id, 3);
    fdActorGet(id)->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;
    fdActorGet(id)->update         = 0;
    scVentSetId(0, 0);
    fdScriptClearFlag(FLAG_TAOPO_SWAMP_SPOT_WET);
    fdScriptClearFlag(FLAG_TAOPO_SWAMP_SPOT_PUDDLE);
}

// A drop from the ceiling, or Douse, on the round spot in the rope room, metatile (25, 27), shows
// a puddle there, which Frost can freeze once it has caught four drops. Douse alone does not do it
// with Felix leading: cast from beside the spot it rains on it and leaves the puddle, and Frost
// cast on that puddle then only scatters its snowflakes, the puddle staying as it was. Douse runs
// this with the caster's actor (fdPsynergyDouse passes FIELD_EFFECT_STATE.casterId) and a drop with
// 0, and of the casters only Jenna's actor counts.
void scTaopoSwampFillDripSpot(Sint32 caster, Sint32 id)
{
    scFieldActorSetSpritePriority(id, 3);
    fdActorGet(id)->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;
    fdActorSetAnimation(id, 1);
    if (caster == ACTOR_JENNA || scFieldGameFlagGetByte(FLAG_BYTE_TAOPO_SWAMP_DROPS_CAUGHT) > 3)
    {
        fdScriptSetFlag(FLAG_TAOPO_SWAMP_SPOT_WET);
        fdScriptSetFlag(FLAG_TAOPO_SWAMP_SPOT_PUDDLE);
    }
}

// Frost on the puddle on the rope room's round spot, metatile (25, 27).
DEFINE_TAOPO_SWAMP_FREEZE_SPOT(TaopoSwampFreezeDripSpot, 23, 27, 25)

// The next gust from the vent shatters the ice pillar on the rope room's round spot: the tall
// pillar Frost froze from the puddle there breaks into a lump of ice that is gone a moment later,
// leaving the spot bare for the drops to fill again, and the drops it has caught start again from
// none (FLAG_BYTE_TAOPO_SWAMP_DROPS_CAUGHT). The puddle freezes only once it has caught four drops
// or Douse was cast by a caster whose actor is 5 (scTaopoSwampFillDripSpot). The vents blow and the
// ceiling drips only when the room is entered by entrance 2, 4 or 9 (scInit).
void scTaopoSwampShatterDripIcePillar(Sint32 id)
{
    ACTOR *leader;
    ACTOR *actor;

    fdActorSetAnimation(id, 8);
    scFieldActorSetSpritePriority(id, 3);
    fdActorGet(id)->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;
    fdActorGet(id)->update         = 0;
    scVentSetId(0, 0);
    fdScriptClearFlag(FLAG_TAOPO_SWAMP_SPOT_WET);
    fdScriptClearFlag(FLAG_TAOPO_SWAMP_SPOT_FROZEN);
    fdScriptClearFlag(FLAG_TAOPO_SWAMP_SPOT_PUDDLE);
    syGameFlagSetByte(FLAG_BYTE_TAOPO_SWAMP_DROPS_CAUGHT, 0);
    leader = fdActorGet(MainRoutineStateWork.leaderActorId);
    actor  = fdActorGet(id);
    if (FIELD_METATILE(actor->x.fixed) == FIELD_METATILE(leader->x.fixed)
        && FIELD_METATILE(actor->z.fixed) == FIELD_METATILE(leader->z.fixed))
    {
        fdActorSetAttachedEffect(MainRoutineStateWork.leaderActorId,
                                 ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
        fdActorWalkByAndWait(MainRoutineStateWork.leaderActorId, 0, 16);
        scFieldScriptWait(2);
        fdActorFaceDirection(MainRoutineStateWork.leaderActorId, FACING_NORTH, 0);
        scFieldScriptWait(10);
    }
    fdMapGridCopyMetatileAttributes(1, 1, 1, 1, 25, 27);
}

// The next gust blows the puddle off the rope room's round spot, and the drops it has caught start
// again from none.
void scTaopoSwampBlowAwayDripPuddle(Sint32 id)
{
    fdActorSetAnimation(id, 7);
    scFieldActorSetSpritePriority(id, 3);
    fdActorGet(id)->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;
    fdActorGet(id)->update         = 0;
    scVentSetId(0, 0);
    fdScriptClearFlag(FLAG_TAOPO_SWAMP_SPOT_WET);
    syGameFlagSetByte(FLAG_BYTE_TAOPO_SWAMP_DROPS_CAUGHT, 0);
}

// Douse on the glowing red rock at the edge of the lava in the lava stream room's west, metatile
// (8, 15), cools it, and Move can push it.
void scTaopoSwampCoolLavaRock(Sint32 unused, Sint32 id)
{
    fdActorSetAnimation(id, 2);
    fdScriptSetFlag(FLAG_TAOPO_SWAMP_TREMOR_LAVA_ROCK_COOLED);
    fdScriptClearFlag(FLAG_TAOPO_SWAMP_TREMOR_LAVA_ROCK_UNMOVABLE);
}

// Move pushing the cooled rock in the lava stream room's west into the lava at metatile (7, 15)
// sinks it there as a stepping stone, which Felix hops across on to reach the bottom of the room.
void scTaopoSwampPushLavaRockIn(Sint32 unused, Sint32 id)
{
    ACTOR *actor = fdActorGet(id);

    if (FIELD_METATILE(actor->x.fixed) == 7)
    {
        fdActorSetAnimation(id, 3);
        actor->collisionFlags  = 0;
        actor->priorityFlags  |= ACTOR_PRIORITY_UNDERFOOT;
        fdScriptSetFlag(FLAG_TAOPO_SWAMP_TREMOR_LAVA_ROCK_UNMOVABLE);
        fdScriptSetFlag(FLAG_TAOPO_SWAMP_TREMOR_LAVA_ROCK_SUNK);
        fdMapGridCopyMetatileAttributes(7, 17, 1, 1, 7, 15);
    }
}

// Douse on the red rock Tremor knocked out of the pillar, where it landed west of it at metatile
// (27, 14), cools it, and Move can push it.
void scTaopoSwampCoolPillarRock(Sint32 unused, Sint32 id)
{
    fdActorSetAnimation(id, 2);
    fdScriptSetFlag(FLAG_TAOPO_SWAMP_PILLAR_ROCK_COOLED);
    fdScriptClearFlag(FLAG_TAOPO_SWAMP_PILLAR_ROCK_UNMOVABLE);
    fdMapGridCopyMetatileAttributes(27, 14, 1, 1, 27, 13);
}

// Move pushing the cooled rock from the pillar south to metatile (27, 16) sends it sliding two
// metatiles west, to metatile (25, 16), where it sinks as a stepping stone.
void scTaopoSwampPushPillarRockIn(Sint32 unused, Sint32 id)
{
    ACTOR *actor = fdActorGet(id);

    if (FIELD_METATILE(actor->z.fixed) == 16)
    {
        fdActorSetAnimation(id, 3);
        actor->collisionFlags  = 0;
        actor->priorityFlags  |= ACTOR_PRIORITY_UNDERFOOT;
        fdScriptSetFlag(FLAG_TAOPO_SWAMP_PILLAR_ROCK_UNMOVABLE);
        fdScriptSetFlag(FLAG_TAOPO_SWAMP_PILLAR_ROCK_SUNK);
        fdActorSetSpeed(id, 0.5);
        fdActorSetDestinationOffset(id, -32, 0);
        scFieldActorWaitForMoveById(id);
        fdActorSetAnimation(id, 3);
        fdMapGridCopyMetatileAttributes(25, 18, 1, 1, 25, 16);
    }
}

// The update of the rock pile Tremor knocks off the pillar: it turns back a thirty-second of a turn
// each tick as it rolls.
void scTaopoSwampSpinRockPile(ACTOR *actor)
{
    ((FIELD_SPR *)actor->sprite)->rotation -= TRIG_TURN / 32;
}

// An event: one puff of steam from the cooling pool each tick, until the count runs out.
void scTaopoSwampPuffSteam(void)
{
    Sint32 a;
    Sint32 x;
    Sint32 z;
    ACTOR *actor;

    TaopoSwampSteamPuffs--;
    a     = syRandom() * 32;
    x     = syRandom() * 16 + a + toFIXED(300);
    z     = syRandom() * 16 + a + toFIXED(260);
    actor = scFieldActorCreate(SPRITE_DUST_CLOUD, x, 0, z);
    fdActorStartScript(actor, TaopoSwampPuffSteamScript);
    fdActorSetSpriteFlags(actor, 0);
    fdActorSetBlendMode(actor, 1);
    if (TaopoSwampSteamPuffs == 0)
        scFieldCloseEvent(scTaopoSwampPuffSteam);
}

// An event: the lava stream north of the pillar dries into a passage, from its south end up, a row
// of metatiles every eight ticks.
void scTaopoSwampOpenPassage(void)
{
    Sint32 timer = --TaopoSwampPassageTicks;
    Sint32 step  = timer / 8;

    fdMapGridCopyMetatiles(47 - (timer & 1) * 2, 64 - step, 2, step, 29, 15 - step);
    if (TaopoSwampPassageTicks == 0)
        scFieldCloseEvent(scTaopoSwampOpenPassage);
}

// An event: the cooled pool's two pictures in turn, until the count runs out.
void scTaopoSwampFlickerPool(void)
{
    Sint32 n = --TaopoSwampPoolTicks;

    fdMapGridCopyMetatiles(50, (n & 1) * 5 + 59, 13, 5, 18, 15);
    if (TaopoSwampPoolTicks == 0)
        scFieldCloseEvent(scTaopoSwampFlickerPool);
}

extern Uint32 DebrisScript[];

// Tremor on the pillar with the huge rock pile on top, in the middle of the lava stream room: the
// pile rolls off and lands with a thump, a glowing red rock pops out of the pillar, clods burst
// out, the lava stream north of it dries into a passage from its south end up, and the camera turns
// to the lava pool to the south-west, which cools, steaming (FLAG_TAOPO_SWAMP_PASSAGE_OPEN).
void          scTaopoSwampTremorPillar(void)
{
    ACTOR *rock = fdActorGet(ACTOR_TREMOR_ROCK_PILE);
    ACTOR *clod;
    Sint32 i, row;
    FIXED  cosine;
    Uint32 angle, speed, scale;

    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    for (i = 0; i < 10; i++)
    {
        sySynch(1);
        ((FIELD_SPR *)rock->sprite)->rotation -= TRIG_TURN / 256;
        rock->x.fixed                         -= syCos(((FIELD_SPR *)rock->sprite)->rotation) / 2;
        rock->targetX                          = ACTOR_NO_TARGET;
    }
    rock->update = scTaopoSwampSpinRockPile;
    fdActorSetSpeed(ACTOR_TREMOR_ROCK_PILE, 2);
    fdActorSetDestination(ACTOR_TREMOR_ROCK_PILE, 492, 246);
    rock->gravity     = toFIXED(4) / 5;
    rock->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    rock->layer       = 0;
    scFieldActorWaitForMoveById(ACTOR_TREMOR_ROCK_PILE);
    rock->velocityY = 0;
    rock->y.fixed   = rock->groundHeight;
    fdActorSetPos(ACTOR_TREMOR_ROCK_PILE, 480, 248);
    ((FIELD_SPR *)rock->sprite)->rotation = 0;
    fdScriptPlaySound(SE_THUMP);
    fdMapGridSetShake(5, 5, 1);
    fdScriptPlaySound(SE_RUMBLE);
    fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
    fdActorSetPos(ACTOR_TREMOR_PILLAR_ROCK, 480, 248);
    fdActorSetDestination(ACTOR_TREMOR_PILLAR_ROCK, 440, 232);
    fdActorGet(ACTOR_TREMOR_PILLAR_ROCK)->velocityY = toFIXED(10);
    rock->update                                    = 0;
    for (i = 0; i < TREMOR_CLODS; i++)
    {
        clod = (scFieldActorCreate(
            SPRITE_ROCK, rock->x.fixed, rock->y.fixed + toFIXED(16), rock->z.fixed));
        if (clod != 0)
        {

            angle = syRandom();
            speed = syRandom();
            scale = (syRandom() >> 2) + toFIXED(1) / 16;
            fdActorStartScript(clod, DebrisScript);
            fdActorSetSpriteFlags(clod, 0);
            clod->velocityY      = (angle << 2) + toFIXED(2);
            cosine               = syCos(angle);
            speed              <<= 3;
            clod->velocityZ      = syMulFX(speed, cosine);
            clod->velocityX      = syMulFX(speed, sySin(angle));
            clod->acceleration   = 0;
            clod->gravity        = toFIXED(0.33);
            clod->scaleX         = scale;
            clod->scaleY         = scale;
            clod->bounce         = toFIXED(1) / 2;
        }
    }
    scFieldMapGridWaitForShakeToSettle();
    sySetTickEvent(scTaopoSwampOpenPassage, EVENT_PASS_TICK);
    sySynch(40);
    fdCameraSetSpeed(0.9);
    fdCameraMoveTo(336, CAMERA_KEEP, 280, 1);
    i   = POOL_COOLING_PICTURES;
    row = 114;
    do
    {
        fdMapGridCopyMetatiles(50, row, 13, 5, 18, 15);
        sySynch(8);
        row -= 5;
    } while (--i > 0);
    sySetTickEvent(scTaopoSwampPuffSteam, EVENT_PASS_TICK);
    sySynch(60);
    sySetTickEvent(scTaopoSwampFlickerPool, EVENT_PASS_TICK);
    sySynch(24);
    scFieldScriptWait(120);
    fdScriptEnd();
    fdScriptSetFlag(FLAG_TAOPO_SWAMP_PASSAGE_OPEN);
}

// Douse on the glowing red rock in the lava rocks' room's lower left corner, metatile (11, 22), on
// the way to the Vial's chest, cools it, and Move can push it.
void scTaopoSwampCoolChestRock(Sint32 unused, Sint32 id)
{
    fdActorSetAnimation(id, 2);
    fdScriptSetFlag(FLAG_TAOPO_SWAMP_CHEST_ROCK_COOLED);
    fdScriptClearFlag(FLAG_TAOPO_SWAMP_CHEST_ROCK_UNMOVABLE);
}

// Move pushing the cooled rock in the lava rocks' room's lower left corner north into the lava at
// metatile (11, 21) sinks it there as a stepping stone on the way to the Vial's chest.
void scTaopoSwampPushChestRockIn(Sint32 unused, Sint32 id)
{
    ACTOR *actor = fdActorGet(id);

    if (FIELD_METATILE(actor->z.fixed) == 21)
    {
        fdActorSetAnimation(id, 3);
        actor->collisionFlags  = 0;
        actor->priorityFlags  |= ACTOR_PRIORITY_UNDERFOOT;
        fdScriptSetFlag(FLAG_TAOPO_SWAMP_CHEST_ROCK_UNMOVABLE);
        fdScriptSetFlag(FLAG_TAOPO_SWAMP_CHEST_ROCK_SUNK);
        fdMapGridCopyMetatileAttributes(11, 19, 1, 1, 11, 21);
    }
}

// Douse on the glowing red rock in the lava rocks' room's upper right corner, metatile (32, 13), by
// the way back to the lava stream room, cools it, and Move can push it.
void scTaopoSwampCoolExitRock(Sint32 unused, Sint32 id)
{
    fdActorSetAnimation(id, 2);
    fdScriptSetFlag(FLAG_TAOPO_SWAMP_EXIT_ROCK_COOLED);
    fdScriptClearFlag(FLAG_TAOPO_SWAMP_EXIT_ROCK_UNMOVABLE);
}

// Move pushing the cooled rock in the lava rocks' room's upper right corner west into the lava
// stream at metatile (31, 13) sends it sliding two metatiles north to metatile (31, 11), where it
// sinks as a stepping stone across the stream, the way back to the lava stream room.
void scTaopoSwampPushExitRockIn(Sint32 unused, Sint32 id)
{
    ACTOR *actor = fdActorGet(id);

    if (FIELD_METATILE(actor->x.fixed) == 31)
    {
        fdActorSetAnimation(id, 3);
        actor->collisionFlags  = 0;
        actor->priorityFlags  |= ACTOR_PRIORITY_UNDERFOOT;
        fdScriptSetFlag(FLAG_TAOPO_SWAMP_EXIT_ROCK_UNMOVABLE);
        fdScriptSetFlag(FLAG_TAOPO_SWAMP_EXIT_ROCK_SUNK);
        fdActorSetSpeed(id, 0.5);
        fdActorSetDestinationOffset(id, 0, -32);
        scFieldActorWaitForMoveById(id);
        fdActorSetAnimation(id, 3);
        fdMapGridCopyMetatileAttributes(30, 13, 1, 1, 31, 11);
    }
}

#if TAOPO_CHEST_ROCK_JUMP
// Walking east from metatile (9, 21) in the lava rocks' room, Felix jumps two metatiles over the
// lava onto the rock sunk at metatile (11, 21), once it is there. The Japanese release has no such
// cue.
void scTaopoSwampJumpForward(void)
{
    fdTryJumpForward();
}
#endif

// Douse on the glowing rock lighting the first dark room below the lava stream room, metatile (7,
// 39), puts its light out, the room going dark, and Move can push it aside.
void scTaopoSwampCoolDarkRock(Sint32 unused, Sint32 id)
{
    fdActorSetAnimation(id, 2);
    fdScriptSetFlag(FLAG_TAOPO_SWAMP_DARK_ROCK_COOLED);
    fdScriptClearFlag(FLAG_TAOPO_SWAMP_DARK_ROCK_UNMOVABLE);
    fdMapGridCopyMetatileAttributes(7, 39, 1, 1, 7, 38);
    scTaopoSwampDarkenRoom(1);
}

// Douse on the glowing rock in the last chamber, metatile (32, 39), puts its light out, and in the
// dark a light shows on the ground where the Star Dust is buried.
void scTaopoSwampCoolLastRock(Sint32 unused, Sint32 id)
{
    fdActorSetAnimation(id, 2);
    fdScriptSetFlag(FLAG_TAOPO_SWAMP_LAST_ROCK_COOLED);
    fdScriptClearFlag(FLAG_TAOPO_SWAMP_LAST_ROCK_UNMOVABLE);
    scTaopoSwampDarkenRoom(1);
}

// Scoop on the light on the ground in the last chamber, metatile (27, 37), digs up the Star Dust
// (FLAG_TAOPO_SWAMP_STAR_DUST_DUG_UP).
void scTaopoSwampScoopStarDust(Sint32 mode)
{
    fdScriptDigUpTreasure(mode, FIELD_TREASURE_ACTOR, FLAG_TAOPO_SWAMP_STAR_DUST_DUG_UP);
}

// Searching the ground at the Star Dust's spot in the last chamber, metatile (27, 37), before it is
// dug up: "I thought I saw something sparkling in the ground!"
void scTaopoSwampShowSparkleMessage(void)
{
    scTaopoSwampShowMessage((Sint32)&MsgIThoughtI);
}

extern CUE TaopoSwampCues[];
extern CUE TaopoSwampEntranceCues[];
extern CUE TaopoSwampMudCues[];
extern CUE TaopoSwampTearStonesCues[];
extern CUE TaopoSwampFlowerCues[];
extern CUE TaopoSwampVentsCues[];
extern CUE TaopoSwampPoolCues[];
extern CUE TaopoSwampIcePillarCues[];
extern CUE TaopoSwampRopeCues[];
extern CUE TaopoSwampLavaStreamCues[];
extern CUE TaopoSwampLavaRocksCues[];
extern CUE TaopoSwampStarDustCues[];

const CUE *scGetCues(void)
{
    Sint16 scene = MainRoutineStateWork.next;

    if (scene == SCENE_TAOPO_SWAMP_ENTRANCE)
        return (const CUE *)TaopoSwampEntranceCues;
    if (scene == SCENE_TAOPO_SWAMP_MUD)
        return (const CUE *)TaopoSwampMudCues;
    if (scene == SCENE_TAOPO_SWAMP_TEAR_STONES)
        return (const CUE *)TaopoSwampTearStonesCues;
    if (scene == SCENE_TAOPO_SWAMP_FLOWER)
        return (const CUE *)TaopoSwampFlowerCues;
    if (scene == SCENE_TAOPO_SWAMP_VENTS)
        return (const CUE *)TaopoSwampVentsCues;
    if (scene == SCENE_TAOPO_SWAMP_POOL)
        return (const CUE *)TaopoSwampPoolCues;
    if (scene == SCENE_TAOPO_SWAMP_ICE_PILLAR)
        return (const CUE *)TaopoSwampIcePillarCues;
    if (scene == SCENE_TAOPO_SWAMP_ROPE)
        return (const CUE *)TaopoSwampRopeCues;
    if (scene == SCENE_TAOPO_SWAMP_LAVA_ROCKS)
        return TaopoSwampLavaRocksCues;
    if (scene == SCENE_TAOPO_SWAMP_LAVA_STREAM)
        return (const CUE *)TaopoSwampLavaStreamCues;
    if (scene == SCENE_TAOPO_SWAMP_STAR_DUST)
        return (const CUE *)TaopoSwampStarDustCues;
    return (const CUE *)TaopoSwampCues;
}

// A falling drop splashes where it lands.
Bool scTaopoSwampLandDrop(ACTOR *actor)
{
    FIXED  y = actor->y.fixed;
    ACTOR *spark;
    FIXED  scale;

    if (y + actor->velocityY < actor->groundHeight)
    {
        spark = scTaopoSwampCreateActor(SPRITE_SPLASH_RING, actor->x.fixed, y, actor->z.fixed);
        scale = toFIXED(55) / 100;
        if (spark)
        {
            spark->scaleX = scale;
            spark->scaleY = scale;
            fdActorStartScript(spark, TaopoSwampSparkFades);
            fdActorSetSpriteFlags(spark, 0);
            fdActorSelectAnimation(spark, 2);
        }
        fdScriptPlaySound(SE_DRIP);
        actor->y.fixed   = actor->groundHeight;
        actor->velocityY = 0;
        return FALSE;
    }
    return TRUE;
}

// An event: on one in four of every eighth tick, a drop falls into the swamp's water at a random
// place near its east end.
void scTaopoSwampDripAtRandom(void)
{
    if ((TickCount & 7) == 0 && (Uint32)syRandom() < 16384)
    {
        Sint32 x     = (syRandom() << 5) + toFIXED(520);
        Sint32 z     = toFIXED(176) - (syRandom() << 3);
        FIXED  y     = toFIXED(160);
        ACTOR *actor = scFieldActorCreate(SPRITE_DROPLET, x, y, z);
        FIXED  scale = toFIXED(33) / 100;

        if (actor != NULL)
        {
            actor->scaleX  = scale;
            actor->scaleY  = scale;
            actor->gravity = toFIXED(0.45);
            fdActorStartScript(actor, TaopoSwampDripAtRandomScript);
            fdActorSetSpriteFlags(actor, 0);
            fdActorSetSpritePriorityDirect(actor, 3);
        }
    }
}

// The vents' cycle in the vents room, the ice pillar room and the rope room.
#define VENT_CYCLE_TICKS           480
// The lava rocks' room's vents blow for ROCK_ROOM_VENTS_BLOW_TICKS of every
// ROCK_ROOM_VENT_CYCLE_TICKS.
#define ROCK_ROOM_VENTS_BLOW_TICKS 180
#define ROCK_ROOM_VENT_CYCLE_TICKS 240

// The vents room's cycle of VENT_CYCLE_TICKS: two sets of vents blow in turn, and while the second
// blows with the east pillar over its vent, Flower is blown off its ledge.
void scTaopoSwampCycleDjinniVents(void)
{
    Sint32 timer = scVentGetCounter();

    switch (timer)
    {
        case 0:
            scVentSetBlowing(0, 1);
            scVentSetBlowing(1, 1);
            scVentSetBlowing(4, 1);
            scVentSetBlowing(5, 1);
            fdQueueMusic(SE_AMBIENT_WATER);
            break;
        case 180:
            scVentSetBlowing(0, 0);
            scVentSetBlowing(1, 0);
            scVentSetBlowing(4, 0);
            scVentSetBlowing(5, 0);
            fdQueueMusic(-1);
            break;
        case 240:
            scVentSetBlowing(2, 1);
            scVentSetBlowing(3, 1);
            scVentSetBlowing(6, 1);
            scVentSetBlowing(7, 1);
            scVentSetBlowing(8, 1);
            scVentSetBlowing(9, 1);
            fdQueueMusic(SE_AMBIENT_WATER);
            break;
        case 420:
            scVentSetBlowing(2, 0);
            scVentSetBlowing(3, 0);
            scVentSetBlowing(6, 0);
            scVentSetBlowing(7, 0);
            scVentSetBlowing(8, 0);
            scVentSetBlowing(9, 0);
            fdQueueMusic(-1);
            break;
    }
    // Ticks 251 to 429: from 11 ticks after the second set starts blowing to 9 after it stops.
    if ((Uint32)(timer - 251) <= 178 && fdScriptGetFlag(FLAG_TAOPO_SWAMP_EAST_PILLAR_OVER_VENT)
        && !fdScriptGetFlag(FLAG_DJINNI(DJINNI_FLOWER))
        && !fdScriptGetFlag(FLAG_TAOPO_SWAMP_FLOWER_OFF_LEDGE))
        FieldStateWork->raisedCue = CUE_FLOWER_IN_GUST;
    scVentAdvanceCounter(VENT_CYCLE_TICKS);
}

// The cycle of the vents by the round spot past the pool: they blow for 120 ticks in
// VENT_CYCLE_TICKS, and while they blow they break the spot's ice pillar or blow its puddle away.
void scTaopoSwampCycleSpotVent(void)
{
    Sint32 timer = scVentGetCounter();

    switch (timer)
    {
        case 0:
            scVentSetBlowing(0, 1);
            scVentSetBlowing(1, 1);
            fdQueueMusic(SE_AMBIENT_WATER);
            break;
        case 120:
            scVentSetBlowing(0, 0);
            scVentSetBlowing(1, 0);
            fdQueueMusic(-1);
            break;
    }
    if ((Uint32)(timer - 11) <= 118)
    {
        if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_SPOT_FROZEN))
            scTaopoSwampShatterIcePillar(ACTOR_ICE_PILLAR_PUDDLE);
        else if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_SPOT_WET))
            scTaopoSwampBlowAwayPuddle(ACTOR_ICE_PILLAR_PUDDLE);
    }
    scVentAdvanceCounter(VENT_CYCLE_TICKS);
}

// As scTaopoSwampCycleSpotVent, for the spot the ceiling drips onto.
void scTaopoSwampCycleDripVent(void)
{
    Sint32 timer = scVentGetCounter();

    switch (timer)
    {
        case 0:
            scVentSetBlowing(0, 1);
            scVentSetBlowing(1, 1);
            fdQueueMusic(SE_AMBIENT_WATER);
            break;
        case 120:
            scVentSetBlowing(0, 0);
            scVentSetBlowing(1, 0);
            fdQueueMusic(-1);
            break;
    }
    if ((Uint32)(timer - 11) <= 118)
    {
        if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_SPOT_FROZEN))
            scTaopoSwampShatterDripIcePillar(ACTOR_DRIP_PUDDLE);
        else if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_SPOT_WET))
            scTaopoSwampBlowAwayDripPuddle(ACTOR_DRIP_PUDDLE);
    }
    scVentAdvanceCounter(VENT_CYCLE_TICKS);
}

// The lava rocks' room's vents' cycle.
void scTaopoSwampCycleRockRoomVents(void)
{
    switch (scVentGetCounter())
    {
        case 0:
            scVentSetBlowing(0, 1);
            scVentSetBlowing(1, 1);
            fdQueueMusic(SE_AMBIENT_WATER);
            break;
        case ROCK_ROOM_VENTS_BLOW_TICKS:
            scVentSetBlowing(0, 0);
            scVentSetBlowing(1, 0);
            fdQueueMusic(-1);
            break;
    }
    scVentAdvanceCounter(ROCK_ROOM_VENT_CYCLE_TICKS);
}

// A drop from the ceiling lands: it splashes and grows the puddle below by one, up to four.
Bool scTaopoSwampLandDrip(ACTOR *actor)
{
    Sint32 flag;
    Sint32 count;
    ACTOR *spark;
    FIXED  scale;

    if (actor->y.fixed + actor->velocityY < actor->groundHeight)
    {
        flag = fdScriptGetFlag(FLAG_TAOPO_SWAMP_SPOT_FROZEN);
        if (flag)
        {
            fdScriptPlaySound(SE_DRIP);
            return FALSE;
        }
        spark = scTaopoSwampCreateActor(
            SPRITE_SPLASH_RING, actor->x.fixed, actor->y.fixed, actor->z.fixed);
        scale = toFIXED(55) / 100;
        if (spark)
        {
            spark->scaleX = scale;
            spark->scaleY = scale;
            fdActorStartScript(spark, TaopoSwampSparkFades);
            fdActorSetSpriteFlags(spark, 0);
            fdActorSelectAnimation(spark, 2);
        }
        fdScriptPlaySound(SE_DRIP);
        actor->y.fixed   = actor->groundHeight;
        actor->velocityY = 0;
        if (fdScriptGetFlag(FLAG_FIELD_HANDLING_REQUESTS) == 0)
        {
            count = scFieldGameFlagGetByte(FLAG_BYTE_TAOPO_SWAMP_DROPS_CAUGHT);
            if (count <= 3)
            {
                count++;
                syGameFlagSetByte(FLAG_BYTE_TAOPO_SWAMP_DROPS_CAUGHT, count);
            }
            if (count != 0)
                scTaopoSwampFillDripSpot(0, ACTOR_DRIP_PUDDLE);
            actor         = fdActorGet(ACTOR_DRIP_PUDDLE);
            actor->scaleX = count * (toFIXED(1) / 4);
            actor->scaleY = count * (toFIXED(1) / 4);
        }
        return FALSE;
    }
    return TRUE;
}

// An event: every 64 ticks a drop falls from the ceiling onto the rope room's spot.
void scTaopoSwampDripFromCeiling(void)
{
    if ((TickCount & 63) == 0)
    {
        FIXED  x     = toFIXED(408);
        FIXED  z     = toFIXED(440);
        FIXED  y     = toFIXED(160);
        ACTOR *actor = scFieldActorCreate(SPRITE_DROPLET, x, y, z);
        FIXED  scale = toFIXED(33) / 100;

        if (actor != NULL)
        {
            actor->scaleX  = scale;
            actor->scaleY  = scale;
            actor->gravity = toFIXED(0.45);
            fdActorStartScript(actor, TaopoSwampDripFromCeilingScript);
            fdActorSetSpriteFlags(actor, 0);
        }
    }
}

// A drop's script test: whether it is still above the floor.
Bool scTaopoSwampIsDropFalling(ACTOR *actor)
{
    if (actor->y.fixed + actor->velocityY < -toFIXED(48))
        return FALSE;
    return TRUE;
}

// An event: on one in four of every eighth tick, a drop falls from the ceiling at a random place on
// the 32 pixels running east and north from (x0, z0).
#define DEFINE_DRIP_AT_RANDOM(name, x0, z0)                                                        \
    void name(void)                                                                                \
    {                                                                                              \
        if ((TickCount & 7) == 0 && (Uint32)syRandom() < 16384)                                    \
        {                                                                                          \
            Sint32 offset = syRandom() << 5;                                                       \
            Sint32 x      = offset + x0;                                                           \
            Sint32 z      = z0 - offset;                                                           \
            Sint32 y      = toFIXED(160);                                                          \
            ACTOR *actor  = scFieldActorCreate(SPRITE_DROPLET, x, y, z);                           \
            Sint32 scale  = toFIXED(33) / 100;                                                     \
            if (actor != NULL)                                                                     \
            {                                                                                      \
                actor->scaleX       = scale;                                                       \
                actor->scaleY       = scale;                                                       \
                actor->motionFlags  = ACTOR_FALLS;                                                 \
                actor->groundHeight = -toFIXED(64);                                                \
                actor->gravity      = toFIXED(0.45);                                               \
                fdActorStartScript(actor, TaopoSwampDropFalls);                                    \
                fdActorSetSpriteFlags(actor, 0);                                                   \
            }                                                                                      \
        }                                                                                          \
    }

// The drops falling in the ice pillar room, from (384, 400).
DEFINE_DRIP_AT_RANDOM(TaopoSwampDripInIcePillarRoom, toFIXED(384), toFIXED(400))

// The drops falling in the rope room, from (416, 352).
DEFINE_DRIP_AT_RANDOM(TaopoSwampDripInRopeRoom, toFIXED(416), toFIXED(352))

extern Uint16 TaopoSwampVentsVents[];
extern Uint16 TaopoSwampVentsPillars[];
extern Uint16 TaopoSwampIcePillarVents[];
extern Uint16 TaopoSwampRopeVents[];
extern Uint16 TaopoSwampRockRoomVents[];
void          scTaopoSwampResetMud(void);
void          scVentsStart(Uint16 *points, Uint16 *ids, void (*cycle)(void));

#if !REVISED_ENTRANCE_TRANSITIONS
// Sets up the room the party arrives in as its flags left it: the mud's bushes, vine and stump, the
// vents and their cycles, the spots, the rope, the glowing rocks and the passage.
Sint32 scInit(void)
{
    Sint32     scene = MainRoutineStateWork.next;
    MAP_STATE *map   = RamHeapSlots->mapGrid;
    ACTOR     *actor, *stump, *piece;
    Sint32     id, entrance;

    FieldStateWork->transition = SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_SHAPE);
    if (scene == SCENE_TAOPO_SWAMP_MUD)
    {
        MainRoutineStateWork.retreatScene    = SCENE_TAOPO_SWAMP_ENTRANCE;
        MainRoutineStateWork.retreatEntrance = TAOPO_SWAMP_ENTRANCE_FROM_WORLD_MAP;
        scTaopoSwampResetMud();
        for (id = ACTOR_FIRST_BUSH; id <= ACTOR_LAST_BUSH; id++)
        {
            if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_BUSH_BLOWN + id))
                fdActorSetPos(id, 0, 0);
            else
                fdActorGetById(id)->scaleY = toFIXED(5) / 4;
        }
        fdActorSetSpritePriority(ACTOR_MUD_SPROUT, 3);
        fdActorGetById(ACTOR_MUD_SPROUT)->collisionFlags = 0;
        if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_VINE_GROWN))
            fdMapGridCopyMetatileAttributes(50, 16, 1, 2, 47, 16);
        stump = fdActorGetById(ACTOR_MUD_STUMP);
        if (stump != 0)
        {
            stump->scaleX      = toFIXED(3) / 4;
            stump->scaleY      = toFIXED(3) / 4;
            stump->motionFlags = 0;
        }
        sySetEvent(scTaopoSwampDripAtRandom, EVENT_PASS_TICK);
        ((MAP_STATE_GROUND_EFFECTS *)map)->wading = MAP_WADING_MUD;
        DecodeFillByte                            = MUD_COLOR;
    }
    else if (scene == SCENE_TAOPO_SWAMP_TEAR_STONES)
    {
        if (!fdScriptGetFlag(FLAG_TAOPO_SWAMP_TREASURE_DUG_UP(0)))
            fdActorSetWideSprite(FIELD_TREASURE_ACTOR, TREASURE_SPOT_WIDE);
        if (!fdScriptGetFlag(FLAG_TAOPO_SWAMP_TREASURE_DUG_UP(1)))
            fdActorSetWideSprite(FIELD_TREASURE_ACTOR + 1, TREASURE_SPOT_WIDE);
    }
    else if (scene == SCENE_TAOPO_SWAMP_FLOWER)
    {
        fdEffectStartBlankOverlay(0);
        if (!fdScriptGetFlag(FLAG_TAOPO_SWAMP_FLOWER_OFF_LEDGE))
            fdActorSetPos(ACTOR_FLOWER, 0, 0);
    }
    else if (scene == SCENE_TAOPO_SWAMP_VENTS)
    {
        fdEffectStartBlankOverlay(0);
        if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_FLOWER_OFF_LEDGE))
            fdActorSetPos(ACTOR_FLOWER, 0, 0);
        if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_WEST_PILLAR_OVER_VENT))
            fdActorSetPos(ACTOR_WEST_VENT_PILLAR, 280, 232);
        if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_EAST_PILLAR_OVER_VENT))
            fdActorSetPos(ACTOR_EAST_VENT_PILLAR, 472, 248);
        scVentsStart(TaopoSwampVentsVents, TaopoSwampVentsPillars, scTaopoSwampCycleDjinniVents);
    }
    else if (scene == SCENE_TAOPO_SWAMP_ICE_PILLAR)
    {
        fdEffectStartBlankOverlay(0);
        sySetEvent(TaopoSwampDripInIcePillarRoom, EVENT_PASS_TICK);
        // Only the north room has the round spot and its vents.
        if (MainRoutineStateWork.entrance == TAOPO_SWAMP_ICE_PILLAR_FROM_TAOPO_SWAMP_ROPE_NORTHWEST
            || MainRoutineStateWork.entrance == ICE_PILLAR_NORTH_TO_SOUTH_ROOM)
            scVentsStart(TaopoSwampIcePillarVents, 0, scTaopoSwampCycleSpotVent);
        piece              = fdActorGetById(ACTOR_ICE_PILLAR_PUDDLE);
        piece->motionFlags = 0;
        fdActorSetSpriteFlags(piece, 0);
        if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_SPOT_FROZEN))
        {
            fdMapGridCopyMetatileAttributes(28, 8, 1, 1, 26, 8);
            fdActorSelectAnimation(piece, 0);
        }
        else
        {
            fdMapGridCopyMetatileAttributes(22, 8, 1, 1, 26, 8);
            fdActorSetSpritePriority(ACTOR_ICE_PILLAR_PUDDLE, 3);
            piece->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;
            if (!fdScriptGetFlag(FLAG_TAOPO_SWAMP_SPOT_WET))
                fdActorSelectAnimation(piece, 7);
        }
        piece              = fdActorGetById(ACTOR_GAP_PILLAR);
        piece->motionFlags = 0;
        if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_PILLAR_IN_GAP))
        {
            fdActorSetPos(ACTOR_GAP_PILLAR, 264, 424);
            piece->groundHeight = 0;
            piece->y.fixed      = 0;
            fdMapGridCopyMetatileAttributes(15, 26, 1, 1, 16, 26);
        }
    }
    else if (scene == SCENE_TAOPO_SWAMP_ROPE)
    {
        // Arriving from the lava stream room, the ice pillar room's northwest door or the round
        // spot, the party is by the rope posts; otherwise, by the round spot with its vents and
        // drips.
        if (MainRoutineStateWork.entrance != TAOPO_SWAMP_ROPE_FROM_TAOPO_SWAMP_ICE_PILLAR_SOUTH
            && MainRoutineStateWork.entrance != ROPE_ROUND_SPOT_TO_ROPE_POSTS
            && MainRoutineStateWork.entrance != TAOPO_SWAMP_ROPE_FROM_TAOPO_SWAMP_ICE_PILLAR_EAST)
        {
            fdRopeInit();
            Call4(fdRopePlace,
                  0,
                  FLAG_TAOPO_SWAMP_ROPE_TIED,
                  ACTOR_WEST_ROPE_POST,
                  ACTOR_EAST_ROPE_POST);
        }
        else
        {
            Value3((Sint32 (*)())scVentsStart,
                   (Sint32)TaopoSwampRopeVents,
                   0,
                   (Sint32)scTaopoSwampCycleDripVent);
            fdActorGetById(MainRoutineStateWork.leaderActorId)->priorityFlags |=
                ACTOR_PRIORITY_IGNORES_RISES;
            scFieldSetTickEvent(TaopoSwampDripInRopeRoom, EVENT_PASS_TICK);
            scFieldSetTickEvent(scTaopoSwampDripFromCeiling, EVENT_PASS_TICK);
            actor              = fdActorGetById(ACTOR_DRIP_PUDDLE);
            actor->motionFlags = 0;
            fdActorSetSpriteFlags(actor, 0);
            if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_SPOT_FROZEN))
            {
                fdActorSelectAnimation(actor, 0);
            }
            else
            {
                fdActorSetSpritePriority(ACTOR_DRIP_PUDDLE, 3);
                actor->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;
                if (!fdScriptGetFlag(FLAG_TAOPO_SWAMP_SPOT_WET))
                    fdActorSelectAnimation(actor, 7);
            }
            fdMapGridCopyMetatiles(50, 36, 13, 13, 60, 5);
        }
    }
    else if (scene == SCENE_TAOPO_SWAMP_LAVA_ROCKS)
    {
        scVentsStart(TaopoSwampRockRoomVents, 0, scTaopoSwampCycleRockRoomVents);
        if (!fdScriptGetFlag(FLAG_TAOPO_SWAMP_CHEST_ROCK_COOLED))
        {
            fdScriptSetFlag(FLAG_TAOPO_SWAMP_CHEST_ROCK_UNMOVABLE);
        }
        else if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_CHEST_ROCK_SUNK))
        {
            fdActorSetAnimation(ACTOR_CHEST_ROCK, 3);
            fdActorSetPos(ACTOR_CHEST_ROCK, 184, 344);
            fdActorGetById(ACTOR_CHEST_ROCK)->collisionFlags  = 0;
            fdActorGetById(ACTOR_CHEST_ROCK)->priorityFlags  |= ACTOR_PRIORITY_UNDERFOOT;
            fdActorSetSpritePriority(ACTOR_CHEST_ROCK, 3);
            fdMapGridCopyMetatileAttributes(11, 19, 1, 1, 11, 21);
        }
        if (!fdScriptGetFlag(FLAG_TAOPO_SWAMP_EXIT_ROCK_COOLED))
        {
            fdScriptSetFlag(FLAG_TAOPO_SWAMP_EXIT_ROCK_UNMOVABLE);
        }
        else if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_EXIT_ROCK_SUNK))
        {
            fdActorSetAnimation(ACTOR_EXIT_ROCK, 3);
            fdActorSetPos(ACTOR_EXIT_ROCK, 504, 184);
            fdActorGetById(ACTOR_EXIT_ROCK)->collisionFlags  = 0;
            fdActorGetById(ACTOR_EXIT_ROCK)->priorityFlags  |= ACTOR_PRIORITY_UNDERFOOT;
            fdMapGridCopyMetatileAttributes(30, 13, 1, 1, 31, 11);
        }
    }
    else if (scene == SCENE_TAOPO_SWAMP_LAVA_STREAM)
    {
        piece = fdActorGetById(ACTOR_TREMOR_ROCK_PILE);
        if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_PASSAGE_OPEN))
        {
            fdActorSetPos(ACTOR_TREMOR_ROCK_PILE, 480, 248);
            if (!fdScriptGetFlag(FLAG_KEEP_PARTY_POSITION))
                fdActorSetPos(ACTOR_TREMOR_PILLAR_ROCK, 440, 232);
            fdMapGridCopyMetatiles(47, 50, 2, 14, 29, 1);
            fdMapGridCopyMetatiles(50, 59, 13, 5, 18, 15);
        }
        else
        {
            piece->motionFlags = 0;
            piece->y.fixed     = toFIXED(32);
        }
        if (!fdScriptGetFlag(FLAG_TAOPO_SWAMP_TREMOR_LAVA_ROCK_COOLED))
        {
            fdScriptSetFlag(FLAG_TAOPO_SWAMP_TREMOR_LAVA_ROCK_UNMOVABLE);
        }
        else if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_TREMOR_LAVA_ROCK_SUNK))
        {
            fdActorSetAnimation(ACTOR_TREMOR_LAVA_ROCK, 3);
            fdActorSetPos(ACTOR_TREMOR_LAVA_ROCK, 120, 248);
            fdActorGetById(ACTOR_TREMOR_LAVA_ROCK)->collisionFlags  = 0;
            fdActorGetById(ACTOR_TREMOR_LAVA_ROCK)->priorityFlags  |= ACTOR_PRIORITY_UNDERFOOT;
            fdMapGridCopyMetatileAttributes(7, 17, 1, 1, 7, 15);
        }
        else
        {
            fdActorSetAnimation(ACTOR_TREMOR_LAVA_ROCK, 0);
        }
        if (!fdScriptGetFlag(FLAG_TAOPO_SWAMP_PILLAR_ROCK_COOLED))
        {
            fdScriptSetFlag(FLAG_TAOPO_SWAMP_PILLAR_ROCK_UNMOVABLE);
        }
        else
        {
            fdMapGridCopyMetatileAttributes(27, 14, 1, 1, 27, 13);
            if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_PILLAR_ROCK_SUNK))
            {
                fdActorSetAnimation(ACTOR_TREMOR_PILLAR_ROCK, 3);
                fdActorSetPos(ACTOR_TREMOR_PILLAR_ROCK, 408, 264);
                fdActorGetById(ACTOR_TREMOR_PILLAR_ROCK)->collisionFlags = 0;
                fdActorGetById(ACTOR_TREMOR_PILLAR_ROCK)->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;
                fdMapGridCopyMetatileAttributes(25, 18, 1, 1, 25, 16);
            }
            else
            {
                fdActorSetAnimation(ACTOR_TREMOR_PILLAR_ROCK, 0);
            }
        }
    }
    else if (scene == SCENE_TAOPO_SWAMP_STAR_DUST)
    {
        if (!fdScriptGetFlag(FLAG_TAOPO_SWAMP_DARK_ROCK_COOLED))
        {
            fdScriptSetFlag(FLAG_TAOPO_SWAMP_DARK_ROCK_UNMOVABLE);
        }
        else
        {
            fdActorSetAnimation(ACTOR_DARK_ROCK, 0);
            fdMapGridCopyMetatileAttributes(7, 39, 1, 1, 7, 38);
        }
        if (!fdScriptGetFlag(FLAG_TAOPO_SWAMP_LAST_ROCK_COOLED))
            fdScriptSetFlag(FLAG_TAOPO_SWAMP_LAST_ROCK_UNMOVABLE);
        else
            fdActorSetAnimation(ACTOR_LAST_ROCK, 0);
        if (!fdScriptGetFlag(FLAG_TAOPO_SWAMP_STAR_DUST_DUG_UP))
            fdActorSetWideSprite(FIELD_TREASURE_ACTOR, TREASURE_SPOT_PUT_AWAY);
        entrance = MainRoutineStateWork.entrance;
        if (entrance == TAOPO_SWAMP_STAR_DUST_FROM_TAOPO_SWAMP_LAVA_STREAM
            || entrance == STAR_DUST_FIRST_TO_MIDDLE_ROOM)
        {
            if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_DARK_ROCK_COOLED))
                scTaopoSwampDarkenRoom(0);
            else
                scTaopoSwampFocusMapMiddle(0);
        }
        if (entrance == STAR_DUST_LAST_CHAMBER_TO_MIDDLE)
        {
            if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_LAST_ROCK_COOLED))
                scTaopoSwampDarkenRoom(0);
            else
                scTaopoSwampFocusMapMiddle(0);
        }
        if (entrance == STAR_DUST_MIDDLE_TO_FIRST_ROOM
            || entrance == STAR_DUST_MIDDLE_TO_LAST_CHAMBER)
            fdBlendScriptSuspend();
    }
    return 0;
}
#else
// As above; from the first patch on, the entrance and the swamp outside fade in from black and the
// other rooms open with the interlaced wipe, where the Japanese edition opens every room with a
// window shape.
Sint32 scInit(void)
{
    Sint32     scene  = MainRoutineStateWork.next;
    MAP_STATE *map    = RamHeapSlots->mapGrid;
    Sint32    *effect = &FieldStateWork->transition;
    ACTOR     *actor, *stump, *piece;
    Sint32     id, entrance;

    *effect = SCENE_TRANSITION(TRANSITION_FADE, 0);
    if (scene == SCENE_TAOPO_SWAMP_MUD)
    {
        MainRoutineStateWork.retreatScene    = SCENE_TAOPO_SWAMP_ENTRANCE;
        MainRoutineStateWork.retreatEntrance = TAOPO_SWAMP_ENTRANCE_FROM_WORLD_MAP;
        scTaopoSwampResetMud();
        for (id = ACTOR_FIRST_BUSH; id <= ACTOR_LAST_BUSH; id++)
        {
            if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_BUSH_BLOWN + id))
                fdActorSetPos(id, 0, 0);
            else
                fdActorGetById(id)->scaleY = toFIXED(5) / 4;
        }
        fdActorSetSpritePriority(ACTOR_MUD_SPROUT, 3);
        fdActorGetById(ACTOR_MUD_SPROUT)->collisionFlags = 0;
        if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_VINE_GROWN))
            fdMapGridCopyMetatileAttributes(50, 16, 1, 2, 47, 16);
        stump = fdActorGetById(ACTOR_MUD_STUMP);
        if (stump != 0)
        {
            stump->scaleX      = toFIXED(3) / 4;
            stump->scaleY      = toFIXED(3) / 4;
            stump->motionFlags = 0;
        }
        sySetEvent(scTaopoSwampDripAtRandom, EVENT_PASS_TICK);
        ((MAP_STATE_GROUND_EFFECTS *)map)->wading = MAP_WADING_MUD;
        DecodeFillByte                            = MUD_COLOR;
    }
    else if (scene == SCENE_TAOPO_SWAMP_TEAR_STONES)
    {
        *effect = SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
        if (!fdScriptGetFlag(FLAG_TAOPO_SWAMP_TREASURE_DUG_UP(0)))
            fdActorSetWideSprite(FIELD_TREASURE_ACTOR, TREASURE_SPOT_WIDE);
        if (!fdScriptGetFlag(FLAG_TAOPO_SWAMP_TREASURE_DUG_UP(1)))
            fdActorSetWideSprite(FIELD_TREASURE_ACTOR + 1, TREASURE_SPOT_WIDE);
    }
    else if (scene == SCENE_TAOPO_SWAMP_FLOWER)
    {
        *effect = SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
        fdEffectStartBlankOverlay(0);
        if (!fdScriptGetFlag(FLAG_TAOPO_SWAMP_FLOWER_OFF_LEDGE))
            fdActorSetPos(ACTOR_FLOWER, 0, 0);
    }
    else if (scene == SCENE_TAOPO_SWAMP_VENTS)
    {
        *effect = SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
        fdEffectStartBlankOverlay(0);
        if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_FLOWER_OFF_LEDGE))
            fdActorSetPos(ACTOR_FLOWER, 0, 0);
        if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_WEST_PILLAR_OVER_VENT))
            fdActorSetPos(ACTOR_WEST_VENT_PILLAR, 280, 232);
        if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_EAST_PILLAR_OVER_VENT))
            fdActorSetPos(ACTOR_EAST_VENT_PILLAR, 472, 248);
        scVentsStart(TaopoSwampVentsVents, TaopoSwampVentsPillars, scTaopoSwampCycleDjinniVents);
    }
    else if (scene == SCENE_TAOPO_SWAMP_POOL)
    {
        *effect = SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
    }
    else if (scene == SCENE_TAOPO_SWAMP_ICE_PILLAR)
    {
        *effect = SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
        fdEffectStartBlankOverlay(0);
        sySetEvent(TaopoSwampDripInIcePillarRoom, EVENT_PASS_TICK);
        // Only the north room has the round spot and its vents.
        if (MainRoutineStateWork.entrance == TAOPO_SWAMP_ICE_PILLAR_FROM_TAOPO_SWAMP_ROPE_NORTHWEST
            || MainRoutineStateWork.entrance == ICE_PILLAR_NORTH_TO_SOUTH_ROOM)
            scVentsStart(TaopoSwampIcePillarVents, 0, scTaopoSwampCycleSpotVent);
        piece              = fdActorGetById(ACTOR_ICE_PILLAR_PUDDLE);
        piece->motionFlags = 0;
        fdActorSetSpriteFlags(piece, 0);
        if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_SPOT_FROZEN))
        {
            fdMapGridCopyMetatileAttributes(28, 8, 1, 1, 26, 8);
            fdActorSelectAnimation(piece, 0);
        }
        else
        {
            fdMapGridCopyMetatileAttributes(22, 8, 1, 1, 26, 8);
            fdActorSetSpritePriority(ACTOR_ICE_PILLAR_PUDDLE, 3);
            piece->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;
            if (!fdScriptGetFlag(FLAG_TAOPO_SWAMP_SPOT_WET))
                fdActorSelectAnimation(piece, 7);
        }
        piece              = fdActorGetById(ACTOR_GAP_PILLAR);
        piece->motionFlags = 0;
        if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_PILLAR_IN_GAP))
        {
            fdActorSetPos(ACTOR_GAP_PILLAR, 264, 424);
            piece->groundHeight = 0;
            piece->y.fixed      = 0;
            fdMapGridCopyMetatileAttributes(15, 26, 1, 1, 16, 26);
        }
    }
    else if (scene == SCENE_TAOPO_SWAMP_ROPE)
    {
        *effect = SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
        // Arriving from the lava stream room, the ice pillar room's northwest door or the round
        // spot, the party is by the rope posts; otherwise, by the round spot with its vents and
        // drips.
        if (MainRoutineStateWork.entrance != TAOPO_SWAMP_ROPE_FROM_TAOPO_SWAMP_ICE_PILLAR_SOUTH
            && MainRoutineStateWork.entrance != ROPE_ROUND_SPOT_TO_ROPE_POSTS
            && MainRoutineStateWork.entrance != TAOPO_SWAMP_ROPE_FROM_TAOPO_SWAMP_ICE_PILLAR_EAST)
        {
            fdRopeInit();
            Call4(fdRopePlace,
                  0,
                  FLAG_TAOPO_SWAMP_ROPE_TIED,
                  ACTOR_WEST_ROPE_POST,
                  ACTOR_EAST_ROPE_POST);
        }
        else
        {
            Value3((Sint32 (*)())scVentsStart,
                   (Sint32)TaopoSwampRopeVents,
                   0,
                   (Sint32)scTaopoSwampCycleDripVent);
            fdActorGetById(MainRoutineStateWork.leaderActorId)->priorityFlags |=
                ACTOR_PRIORITY_IGNORES_RISES;
            scFieldSetTickEvent(TaopoSwampDripInRopeRoom, EVENT_PASS_TICK);
            scFieldSetTickEvent(scTaopoSwampDripFromCeiling, EVENT_PASS_TICK);
            actor              = fdActorGetById(ACTOR_DRIP_PUDDLE);
            actor->motionFlags = 0;
            fdActorSetSpriteFlags(actor, 0);
            if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_SPOT_FROZEN))
            {
                fdActorSelectAnimation(actor, 0);
            }
            else
            {
                fdActorSetSpritePriority(ACTOR_DRIP_PUDDLE, 3);
                actor->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;
                if (!fdScriptGetFlag(FLAG_TAOPO_SWAMP_SPOT_WET))
                    fdActorSelectAnimation(actor, 7);
            }
            fdMapGridCopyMetatiles(50, 36, 13, 13, 60, 5);
        }
    }
    else if (scene == SCENE_TAOPO_SWAMP_LAVA_ROCKS)
    {
        *effect = SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
        scVentsStart(TaopoSwampRockRoomVents, 0, scTaopoSwampCycleRockRoomVents);
        if (!fdScriptGetFlag(FLAG_TAOPO_SWAMP_CHEST_ROCK_COOLED))
        {
            fdScriptSetFlag(FLAG_TAOPO_SWAMP_CHEST_ROCK_UNMOVABLE);
        }
        else if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_CHEST_ROCK_SUNK))
        {
            fdActorSetAnimation(ACTOR_CHEST_ROCK, 3);
            fdActorSetPos(ACTOR_CHEST_ROCK, 184, 344);
            fdActorGetById(ACTOR_CHEST_ROCK)->collisionFlags  = 0;
            fdActorGetById(ACTOR_CHEST_ROCK)->priorityFlags  |= ACTOR_PRIORITY_UNDERFOOT;
            fdActorSetSpritePriority(ACTOR_CHEST_ROCK, 3);
            fdMapGridCopyMetatileAttributes(11, 19, 1, 1, 11, 21);
        }
        if (!fdScriptGetFlag(FLAG_TAOPO_SWAMP_EXIT_ROCK_COOLED))
        {
            fdScriptSetFlag(FLAG_TAOPO_SWAMP_EXIT_ROCK_UNMOVABLE);
        }
        else if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_EXIT_ROCK_SUNK))
        {
            fdActorSetAnimation(ACTOR_EXIT_ROCK, 3);
            fdActorSetPos(ACTOR_EXIT_ROCK, 504, 184);
            fdActorGetById(ACTOR_EXIT_ROCK)->collisionFlags  = 0;
            fdActorGetById(ACTOR_EXIT_ROCK)->priorityFlags  |= ACTOR_PRIORITY_UNDERFOOT;
            fdMapGridCopyMetatileAttributes(30, 13, 1, 1, 31, 11);
        }
    }
    else if (scene == SCENE_TAOPO_SWAMP_LAVA_STREAM)
    {
        *effect = SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
        piece   = fdActorGetById(ACTOR_TREMOR_ROCK_PILE);
        if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_PASSAGE_OPEN))
        {
            fdActorSetPos(ACTOR_TREMOR_ROCK_PILE, 480, 248);
            if (!fdScriptGetFlag(FLAG_KEEP_PARTY_POSITION))
                fdActorSetPos(ACTOR_TREMOR_PILLAR_ROCK, 440, 232);
            fdMapGridCopyMetatiles(47, 50, 2, 14, 29, 1);
            fdMapGridCopyMetatiles(50, 59, 13, 5, 18, 15);
        }
        else
        {
            piece->motionFlags = 0;
            piece->y.fixed     = toFIXED(32);
        }
        if (!fdScriptGetFlag(FLAG_TAOPO_SWAMP_TREMOR_LAVA_ROCK_COOLED))
        {
            fdScriptSetFlag(FLAG_TAOPO_SWAMP_TREMOR_LAVA_ROCK_UNMOVABLE);
        }
        else if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_TREMOR_LAVA_ROCK_SUNK))
        {
            fdActorSetAnimation(ACTOR_TREMOR_LAVA_ROCK, 3);
            fdActorSetPos(ACTOR_TREMOR_LAVA_ROCK, 120, 248);
            fdActorGetById(ACTOR_TREMOR_LAVA_ROCK)->collisionFlags  = 0;
            fdActorGetById(ACTOR_TREMOR_LAVA_ROCK)->priorityFlags  |= ACTOR_PRIORITY_UNDERFOOT;
            fdMapGridCopyMetatileAttributes(7, 17, 1, 1, 7, 15);
        }
        else
        {
            fdActorSetAnimation(ACTOR_TREMOR_LAVA_ROCK, 0);
        }
        if (!fdScriptGetFlag(FLAG_TAOPO_SWAMP_PILLAR_ROCK_COOLED))
        {
            fdScriptSetFlag(FLAG_TAOPO_SWAMP_PILLAR_ROCK_UNMOVABLE);
        }
        else
        {
            fdMapGridCopyMetatileAttributes(27, 14, 1, 1, 27, 13);
            if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_PILLAR_ROCK_SUNK))
            {
                fdActorSetAnimation(ACTOR_TREMOR_PILLAR_ROCK, 3);
                fdActorSetPos(ACTOR_TREMOR_PILLAR_ROCK, 408, 264);
                fdActorGetById(ACTOR_TREMOR_PILLAR_ROCK)->collisionFlags = 0;
                fdActorGetById(ACTOR_TREMOR_PILLAR_ROCK)->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;
                fdMapGridCopyMetatileAttributes(25, 18, 1, 1, 25, 16);
            }
            else
            {
                fdActorSetAnimation(ACTOR_TREMOR_PILLAR_ROCK, 0);
            }
        }
    }
    else if (scene == SCENE_TAOPO_SWAMP_STAR_DUST)
    {
        *effect = SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
        if (!fdScriptGetFlag(FLAG_TAOPO_SWAMP_DARK_ROCK_COOLED))
        {
            fdScriptSetFlag(FLAG_TAOPO_SWAMP_DARK_ROCK_UNMOVABLE);
        }
        else
        {
            fdActorSetAnimation(ACTOR_DARK_ROCK, 0);
            fdMapGridCopyMetatileAttributes(7, 39, 1, 1, 7, 38);
        }
        if (!fdScriptGetFlag(FLAG_TAOPO_SWAMP_LAST_ROCK_COOLED))
            fdScriptSetFlag(FLAG_TAOPO_SWAMP_LAST_ROCK_UNMOVABLE);
        else
            fdActorSetAnimation(ACTOR_LAST_ROCK, 0);
        if (!fdScriptGetFlag(FLAG_TAOPO_SWAMP_STAR_DUST_DUG_UP))
            fdActorSetWideSprite(FIELD_TREASURE_ACTOR, TREASURE_SPOT_PUT_AWAY);
        entrance = MainRoutineStateWork.entrance;
        if (entrance == TAOPO_SWAMP_STAR_DUST_FROM_TAOPO_SWAMP_LAVA_STREAM
            || entrance == STAR_DUST_FIRST_TO_MIDDLE_ROOM)
        {
            if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_DARK_ROCK_COOLED))
                scTaopoSwampDarkenRoom(0);
            else
                scTaopoSwampFocusMapMiddle(0);
        }
        if (entrance == STAR_DUST_LAST_CHAMBER_TO_MIDDLE)
        {
            if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_LAST_ROCK_COOLED))
                scTaopoSwampDarkenRoom(0);
            else
                scTaopoSwampFocusMapMiddle(0);
        }
        if (entrance == STAR_DUST_MIDDLE_TO_FIRST_ROOM
            || entrance == STAR_DUST_MIDDLE_TO_LAST_CHAMBER)
            fdBlendScriptSuspend();
    }
    return 0;
}
#endif

Sint32 scPrepareMap(void)
{
    return 0;
}

// An event: the Star Dust's sparkle in the dark, a 3 by 3 picture of metatiles that steps through
// four pictures and back every 60 ticks, until it is dug up and the last picture stays
// (FLAG_TAOPO_SWAMP_STAR_DUST_DUG_UP). The pictures are stacked at x 45 of the map from row 50.
void scTaopoSwampSparkleStarDust(void)
{
    Sint32 row = -1;

    if (fdScriptGetFlag(FLAG_TAOPO_SWAMP_STAR_DUST_DUG_UP))
    {
        row = 62;
    }
    else
    {
        switch (TaopoSwampSparkleTick)
        {
            case 0 : row = 59; break;
            case 10:
            case 50: row = 56; break;
            case 20:
            case 40: row = 53; break;
            case 30: row = 50; break;
        }
        if (++TaopoSwampSparkleTick > 59)
            TaopoSwampSparkleTick = 0;
    }
    if (row != -1)
        fdMapGridCopyMetatilesLayered(45, row, 3, 3, 76, 61);
}

extern Uint8 MapGridMetatileBuffer[];

// Shows the Star Dust rooms' light, the map's layer 2, from its 8-pixel tile (x, z) on, and the
// screen follows.
void         scTaopoSwampFocusMapOn(Sint32 x, Sint32 z)
{
    MAP_STATE *map = RamHeapSlots->mapGrid;
    MAP_LAYER *layer;
    Sint32     index, fx = FIELD_HALF_METATILE_ORIGIN(x);

    layer          = &map->layers[2];
    layer->offsetX = fx;
    layer->offsetY = FIELD_HALF_METATILE_ORIGIN(z);
    layer->maskX   = MAPGRID_SIZE - 1;
    layer->maskY   = MAPGRID_ROW_MASK;
    layer->originY = z << 7;
    layer->originX = x;
    layer->speedX  = 0;
    layer->speedY  = 0;
    layer->phaseX  = 0;
    layer->phaseY  = 0;
    index          = (z / 2 << 7) + x / 2;
    layer->scaleY = layer->scaleX = toFIXED(1);
    layer->metatiles              = (MAP_METATILE *)(MapGridMetatileBuffer + index * 4);
    layer->terrainIds             = MapShapeGrid + index;
    layer->x                      = syMulFX(map->view[0], toFIXED(1)) + layer->offsetX;
    layer->y                      = syMulFX(map->view[1], layer->scaleY) + layer->offsetY;
    fdMapGridCenterOnFollowedPoint();
    sySynch(1);
}

// The light goes out, over 50 ticks when fade is set, from tile (100, 50) on, and in the last
// chamber the Star Dust's sparkle starts.
void scTaopoSwampDarkenRoom(Sint32 fade)
{
    fdBlendScriptSuspend();
    if (fade)
    {
        IO_WRITE16(BLEND_ALPHA(6, 14), (Uint16 *)&REG_BLDALPHA);
        sySynch(10);
        IO_WRITE16(BLEND_ALPHA(4, 13), (Uint16 *)&REG_BLDALPHA);
        sySynch(10);
        IO_WRITE16(BLEND_ALPHA(2, 13), (Uint16 *)&REG_BLDALPHA);
        sySynch(10);
        IO_WRITE16(BLEND_ALPHA(1, 12), (Uint16 *)&REG_BLDALPHA);
        sySynch(10);
        IO_WRITE16(BLEND_ALPHA(0, 12), (Uint16 *)&REG_BLDALPHA);
        sySynch(10);
    }
    scTaopoSwampFocusMapOn(100, 50);
    IO_WRITE16(BLEND_ALPHA(7, 12), (Uint16 *)&REG_BLDALPHA);
    if (MainRoutineStateWork.entrance == STAR_DUST_LAST_CHAMBER_TO_MIDDLE)
        scFieldSetTickEvent(scTaopoSwampSparkleStarDust, EVENT_PASS_TICK);
}

// Shows the Star Dust rooms' light lit, from tile (100, 100).
void scTaopoSwampFocusMapMiddle(void)
{
    scTaopoSwampFocusMapOn(100, 100);
}

// Entering the swamp outside afresh (not back from a menu or battle), Felix starts out of the mud.
void scTaopoSwampResetMud(void)
{
    SCENE_STATE *state = &SceneStateWork;

    if (fdScriptGetFlag(FLAG_KEEP_PARTY_POSITION) == 0)
        syWordsClearEntry(state, sizeof(SCENE_STATE));
}

// Each step Felix takes through the swamp's mud sinks him a little deeper. Sunk all the way, he
// goes under, two rings spread on the mud, and he comes back up on the last of the mud's firm
// metatiles he crossed.
void scTaopoSwampSinkInMud(void)
{
    SCENE_STATE *state  = &SceneStateWork;
    ACTOR       *actor  = fdActorGet(scFieldPartyGetLeaderActor());
    SPR         *sprite = actor->sprite;
    ACTOR       *spark;
    FIELD_SPR   *sparkSprite;
    Sint32       step, i;

    if (sprite->entries[1] != 0)
        sprite->entries[1]->priority = 1;
    sprite->flags |= SPRITE_FLAG_SUNK;
    sprite->flags &= ~SPRITE_FLAG_SHADOW;
    IO_WRITE8(1, &sprite->dirty);
    // Walking, the leader sinks all the way in about 95 ticks; running, in 64.
    if (PerWork.data & KEYS_DPAD)
    {
        step = LEADER_SINK_ROWS * MUD_DEPTH_ROW;
        if (PerWork.data & KEY_B)
            step = step * 3 >> 1;
        state->depth += step / MUD_SINK_TICKS + 1;
    }
    sprite->sunkRows = state->depth / MUD_DEPTH_ROW;
    state->footing   = FOOTING_MUD;
    if (state->depth < LEADER_SINK_ROWS * MUD_DEPTH_ROW)
        return;
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    actor->spriteStorageKind = 0;
    for (i = 0; i < 2; i++)
    {
        spark = (scFieldActorCreate(
            SPRITE_SPLASH_RING, actor->x.fixed, actor->y.fixed, actor->z.fixed));
        if (spark != 0)
        {
            sparkSprite = spark->sprite;
            fdActorStartScript(spark, TaopoSwampSplashFades);
            spark->motionFlags = 0;
            spark->layer       = 1;
            if (sparkSprite != 0)
            {
                fdSpriteStartAnimation(sparkSprite, 2);
                sparkSprite->flags    = 0;
                sparkSprite->priority = 2;
            }
        }
        sySynch(15);
    }
    scFieldScriptWait(30);
    actor->spriteStorageKind = 1;
    sprite->sunkRows         = 0;
    sprite->flags            = 0;
    fdScriptEnd();
    actor->x.fixed = state->x;
    actor->z.fixed = state->z;
    state->footing = FOOTING_FIRM_GROUND;
    state->depth   = 0;
}

// Stepping onto one of the bubbles in the swamp's mud, Felix is drawn to its middle and lifted back
// out to full height.
void scTaopoSwampRiseOnBubble(void)
{
    SCENE_STATE *state = &SceneStateWork;
    ACTOR       *actor;
    SPR         *sprite;

    if (state->footing != FOOTING_BUBBLE)
    {
        actor  = fdActorGet(scFieldPartyGetLeaderActor());
        sprite = actor->sprite;
        fdScriptStart();
        scFieldScriptEndLastingPsynergy(0);
        scFieldActorSetMoveTargetFX(actor,
                                    (actor->x.fixed & -toFIXED(16)) + toFIXED(8),
                                    actor->y.fixed,
                                    (actor->z.fixed & -toFIXED(16)) + toFIXED(8));
        scFieldActorWaitForMove(actor);
        while (sprite->sunkRows != 0)
        {
            sprite->sunkRows--;
            sprite->dirty = 1;
            sySynch(1);
        }
        fdScriptEnd();
        sprite->flags  |= SPRITE_FLAG_SUNK;
        sprite->flags  &= ~SPRITE_FLAG_SHADOW;
        state->footing  = FOOTING_BUBBLE;
        state->depth    = 0;
    }
}

// Stepping onto one of the four firm metatiles at the edges of the swamp's mud, (22, 9), (37, 14),
// (39, 19) and (8, 25), Felix stands at full height again, and the mud will bring him back here if
// he sinks.
void scTaopoSwampStepOnFirmGround(void)
{
    SCENE_STATE *state = &SceneStateWork;
    SPR         *sprite;

    scTaopoSwampSaveFirmGround();
    if (state->footing != FOOTING_FIRM_GROUND)
    {
        sprite = fdActorGet(scFieldPartyGetLeaderActor())->sprite;
        if (sprite->entries[1])
            sprite->entries[1]->priority = SPRITE_LAYER_NOT_DRAWN;
        sprite->flags    = (sprite->flags & ~SPRITE_FLAG_SUNK) | SPRITE_FLAG_SHADOW;
        sprite->sunkRows = 0;
        sprite->dirty    = 1;
        state->footing   = FOOTING_FIRM_GROUND;
        state->depth     = 0;
    }
}

// Keeps the metatile Felix stands on as the one the mud returns him to.
void scTaopoSwampSaveFirmGround(void)
{
    SCENE_STATE *state = &SceneStateWork;
    ACTOR       *actor = fdActorGet(scFieldPartyGetLeaderActor());

    state->x           = (actor->x.fixed & -toFIXED(16)) + toFIXED(8);
    state->z           = (actor->z.fixed & -toFIXED(16)) + toFIXED(8);
}

#include "shared/actor_vent_bounce.c"
#include "shared/actor_start_scripted.c"

// A puff of dust from a vent at position, as its gust blows.
void scVentPuff(Sint32 *pos, Sint32 base)
{
    ACTOR *actor = scTaopoSwampCreateActor(SPRITE_DUST_CLOUD, pos[0], pos[1], pos[2] - toFIXED(2));

    if (actor != 0)
    {
        actor->bounce    = syCos((syRandomBelow(TRIG_TURN * 3 / 16)) + TRIG_TURN * 3 / 16);
        actor->gravity   = (Uint16)syRandom();
        actor->sceneWord = (Uint16)(syRandom() << 1) + base;
        // A spin of up to half a turn a tick, either way.
        actor->timer     = syRandomBelow(TRIG_TURN) - DEGtoANG(180);
        scActorStartScripted(actor, 3);
        actor->update = (OBJECT_UPDATE)scVentBounce;
        fdActorSetBlendMode(actor, 1);
    }
}

#include "shared/vent_update.c"
#include "shared/vents_start.c"
#include "shared/vent_is_blowing.c"

// Starts or stops vent index's gust.
void scVentSetBlowing(Sint32 index, Sint32 blowing)
{
    VENT_WORK *state;

    state                                    = VENT_STATE;
    VENT_AT(state, index)->entries[0].active = blowing;
}

// The vents' tick counter, which their cycles time their gusts by.
Sint32 scVentGetCounter(void)
{
    return VENT_STATE->count;
}

#include "shared/vent_advance_counter.c"
#include "shared/vent_set_gust.c"
#include "shared/vent_set_id.c"

#undef DEFINE_TAOPO_SWAMP_FREEZE_SPOT
#undef DEFINE_DRIP_AT_RANDOM

void  scTaopoSwampFightFlower(void);
void  scTaopoSwampScatterWeeds(void);
void  scTaopoSwampBlowFlowerOffLedge(void);
void  scTaopoSwampShowSparkleMessage(void);

// The vent whose gust each of the vents room's gust cues is, from CUE_FIRST_GUST on, as places in
// TaopoSwampVentsVents.
Uint8 TaopoSwampVentsGustVents[] = {
    0,
    2,
    9,
    6,
    4,
    6,
    5,
    1,
    3,
};

// The same for the ice pillar room, as places in TaopoSwampIcePillarVents.
Uint8 TaopoSwampIcePillarGustVents[] = {
    0,
    1,
    0,
    1,
    0,
    0,
    0,
};

// clang-format off
Uint32 TaopoSwampPuffSteamScript[] = {
    SC_SET(SW_MOTION, 0),
    SC_ANIMATION(2),
    SC_LABEL(1),
    SC_ADD(SW_Y, toFIXED(1)),
    SC_WAIT(1),
    SC_LOOP(30, SC_TO(1)),
    SC_RELEASE,
};

#include "shared/debris_script.c"

Uint32 TaopoSwampSparkFades[] = {
    SC_WAIT(30),
    SC_RELEASE,
};

Sint32 TaopoSwampDripAtRandomScript[] = {
    SC_CALL((Sint32)scTaopoSwampLandDrop),
    SC_RELEASE,
};

Sint32 TaopoSwampDripFromCeilingScript[] = {
    SC_CALL((Sint32)scTaopoSwampLandDrip),
    SC_RELEASE,
};

Sint32 TaopoSwampDropFalls[] = {
    SC_CALL(scTaopoSwampIsDropFalling),
    SC_RELEASE,
};

// Each room's vents for scVentsStart: a vent's x and z in pixels and the speed of its gust, ended
// by 0.
Uint16 TaopoSwampVentsVents[] = {
    200, 200, 4,
    264, 200, 4,
    232, 216, 4,
    280, 216, 4,
    568, 200, 4,
    632, 200, 4,
    536, 216, 4,
    600, 216, 4,
    408, 232, 4,
    472, 232, 4,
    0,
};

// The actors the vents room's puffs land on, its two pillars, ended by 0.
Uint16 TaopoSwampVentsPillars[] = {ACTOR_WEST_VENT_PILLAR, ACTOR_EAST_VENT_PILLAR, 0};

// The ice pillar room's vents, as TaopoSwampVentsVents.
Uint16 TaopoSwampIcePillarVents[] = {
    424, 104, 4,
    536, 136, 4,
    0,
};

// The rope room's vents, as TaopoSwampVentsVents.
Uint16 TaopoSwampRopeVents[] = {
    408, 408, 4,
    472, 360, 4,
    0,
};

// The rock room's vents, as TaopoSwampVentsVents.
Uint16 TaopoSwampRockRoomVents[] = {
    216, 184, 4,
    312, 136, 4,
    0, 0,
};

Uint32 TaopoSwampSplashFades[] = {
    SC_WAIT(32),
    SC_RELEASE,
};

#include "shared/dust_burst_script.c"

#include "shared/scene_entrances_default.c"

Uint32 SceneExits[] = {
    SCENE_EXITS(TaopoSwampEntrance),
    SCENE_EXIT(TAOPO_SWAMP_ENTRANCE_TO_WORLD_MAP, WorldMap, WORLD_MAP_FROM_TAOPO_SWAMP_ENTRANCE),
    SCENE_EXIT(TAOPO_SWAMP_ENTRANCE_TO_TAOPO_SWAMP_MUD_NORTH,
               TaopoSwampMud,
               TAOPO_SWAMP_MUD_FROM_TAOPO_SWAMP_ENTRANCE_NORTH),
    SCENE_EXIT(TAOPO_SWAMP_ENTRANCE_TO_TAOPO_SWAMP_MUD_SOUTH,
               TaopoSwampMud,
               TAOPO_SWAMP_MUD_FROM_TAOPO_SWAMP_ENTRANCE_SOUTH),
    SCENE_EXITS(TaopoSwampMud),
    SCENE_EXIT(TAOPO_SWAMP_MUD_TO_TAOPO_SWAMP_ENTRANCE_NORTH,
               TaopoSwampEntrance,
               TAOPO_SWAMP_ENTRANCE_FROM_TAOPO_SWAMP_MUD_NORTH),
    SCENE_EXIT(TAOPO_SWAMP_MUD_TO_TAOPO_SWAMP_ENTRANCE_SOUTH,
               TaopoSwampEntrance,
               TAOPO_SWAMP_ENTRANCE_FROM_TAOPO_SWAMP_MUD_SOUTH),
    SCENE_EXIT(TAOPO_SWAMP_MUD_TO_TAOPO_SWAMP_TEAR_STONES_WEST,
               TaopoSwampTearStones,
               TAOPO_SWAMP_TEAR_STONES_FROM_TAOPO_SWAMP_MUD_WEST),
    SCENE_EXIT(TAOPO_SWAMP_MUD_TO_TAOPO_SWAMP_POOL,
               TaopoSwampPool,
               TAOPO_SWAMP_POOL_FROM_TAOPO_SWAMP_MUD),
    SCENE_EXIT(TAOPO_SWAMP_MUD_TO_TAOPO_SWAMP_TEAR_STONES_EAST,
               TaopoSwampTearStones,
               TAOPO_SWAMP_TEAR_STONES_FROM_TAOPO_SWAMP_MUD_EAST),
    SCENE_EXITS(TaopoSwampTearStones),
    SCENE_EXIT(TAOPO_SWAMP_TEAR_STONES_TO_TAOPO_SWAMP_MUD_WEST,
               TaopoSwampMud,
               TAOPO_SWAMP_MUD_FROM_TAOPO_SWAMP_TEAR_STONES_WEST),
    SCENE_EXIT(TAOPO_SWAMP_TEAR_STONES_TO_TAOPO_SWAMP_MUD_EAST,
               TaopoSwampMud,
               TAOPO_SWAMP_MUD_FROM_TAOPO_SWAMP_TEAR_STONES_EAST),
    SCENE_EXIT(TAOPO_SWAMP_TEAR_STONES_TO_TAOPO_SWAMP_VENTS_NORTH,
               TaopoSwampVents,
               TAOPO_SWAMP_VENTS_FROM_TAOPO_SWAMP_TEAR_STONES_NORTH),
    SCENE_EXIT(TAOPO_SWAMP_TEAR_STONES_TO_TAOPO_SWAMP_VENTS_SOUTH,
               TaopoSwampVents,
               TAOPO_SWAMP_VENTS_FROM_TAOPO_SWAMP_TEAR_STONES_SOUTH),
    SCENE_EXIT(TEAR_STONES_PASSAGE_TO_CAVE, TaopoSwampTearStones, TEAR_STONES_CAVE_TO_PASSAGE),
    SCENE_EXIT(TEAR_STONES_CAVE_TO_PASSAGE, TaopoSwampTearStones, TEAR_STONES_PASSAGE_TO_CAVE),
    SCENE_EXITS(TaopoSwampFlower),
    SCENE_EXIT(TAOPO_SWAMP_FLOWER_TO_TAOPO_SWAMP_VENTS_WEST_A,
               TaopoSwampVents,
               TAOPO_SWAMP_VENTS_FROM_TAOPO_SWAMP_FLOWER_WEST_A),
    SCENE_EXIT(TAOPO_SWAMP_FLOWER_TO_TAOPO_SWAMP_VENTS_EAST_A,
               TaopoSwampVents,
               TAOPO_SWAMP_VENTS_FROM_TAOPO_SWAMP_FLOWER_EAST_A),
    SCENE_EXITS(TaopoSwampVents),
    SCENE_EXIT(TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_FLOWER_WEST_A,
               TaopoSwampFlower,
               TAOPO_SWAMP_FLOWER_FROM_TAOPO_SWAMP_VENTS_WEST_A),
    SCENE_EXIT(TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_TEAR_STONES_NORTH,
               TaopoSwampTearStones,
               TAOPO_SWAMP_TEAR_STONES_FROM_TAOPO_SWAMP_VENTS_NORTH),
    SCENE_EXIT(TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_TEAR_STONES_SOUTH,
               TaopoSwampTearStones,
               TAOPO_SWAMP_TEAR_STONES_FROM_TAOPO_SWAMP_VENTS_SOUTH),
    SCENE_EXIT(TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_FLOWER_EAST_A,
               TaopoSwampFlower,
               TAOPO_SWAMP_FLOWER_FROM_TAOPO_SWAMP_VENTS_EAST_A),
    SCENE_EXIT(TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_FLOWER_WEST_B,
               TaopoSwampFlower,
               TAOPO_SWAMP_FLOWER_FROM_TAOPO_SWAMP_VENTS_WEST_B),
    SCENE_EXIT(TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_FLOWER_WEST_C,
               TaopoSwampFlower,
               TAOPO_SWAMP_FLOWER_FROM_TAOPO_SWAMP_VENTS_WEST_C),
    SCENE_EXIT(TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_FLOWER_SOUTHEAST,
               TaopoSwampFlower,
               TAOPO_SWAMP_FLOWER_FROM_TAOPO_SWAMP_VENTS_SOUTHEAST),
    SCENE_EXIT(TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_FLOWER_EAST_B,
               TaopoSwampFlower,
               TAOPO_SWAMP_FLOWER_FROM_TAOPO_SWAMP_VENTS_EAST_B),
    SCENE_EXIT(TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_FLOWER_EAST_C,
               TaopoSwampFlower,
               TAOPO_SWAMP_FLOWER_FROM_TAOPO_SWAMP_VENTS_EAST_C),
    SCENE_EXIT(TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_FLOWER_EAST_D,
               TaopoSwampFlower,
               TAOPO_SWAMP_FLOWER_FROM_TAOPO_SWAMP_VENTS_EAST_D),
    SCENE_EXIT(TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_FLOWER_EAST_E,
               TaopoSwampFlower,
               TAOPO_SWAMP_FLOWER_FROM_TAOPO_SWAMP_VENTS_EAST_E),
    SCENE_EXITS(TaopoSwampPool),
    SCENE_EXIT(TAOPO_SWAMP_POOL_TO_TAOPO_SWAMP_ICE_PILLAR,
               TaopoSwampIcePillar,
               TAOPO_SWAMP_ICE_PILLAR_FROM_TAOPO_SWAMP_POOL),
    SCENE_EXIT(TAOPO_SWAMP_POOL_TO_TAOPO_SWAMP_MUD,
               TaopoSwampMud,
               TAOPO_SWAMP_MUD_FROM_TAOPO_SWAMP_POOL),
    SCENE_EXITS(TaopoSwampIcePillar),
    SCENE_EXIT(TAOPO_SWAMP_ICE_PILLAR_TO_TAOPO_SWAMP_POOL,
               TaopoSwampPool,
               TAOPO_SWAMP_POOL_FROM_TAOPO_SWAMP_ICE_PILLAR),
    SCENE_EXIT(TAOPO_SWAMP_ICE_PILLAR_TO_TAOPO_SWAMP_ROPE_SOUTH,
               TaopoSwampRope,
               TAOPO_SWAMP_ROPE_FROM_TAOPO_SWAMP_ICE_PILLAR_SOUTH),
    SCENE_EXIT(TAOPO_SWAMP_ICE_PILLAR_TO_TAOPO_SWAMP_ROPE_NORTHWEST,
               TaopoSwampRope,
               TAOPO_SWAMP_ROPE_FROM_TAOPO_SWAMP_ICE_PILLAR_NORTHWEST),
    SCENE_EXIT(ICE_PILLAR_SOUTH_TO_NORTH_ROOM, TaopoSwampIcePillar, ICE_PILLAR_NORTH_TO_SOUTH_ROOM),
    SCENE_EXIT(ICE_PILLAR_NORTH_TO_SOUTH_ROOM, TaopoSwampIcePillar, ICE_PILLAR_SOUTH_TO_NORTH_ROOM),
    SCENE_EXIT(TAOPO_SWAMP_ICE_PILLAR_TO_TAOPO_SWAMP_ROPE_EAST_A,
               TaopoSwampRope,
               TAOPO_SWAMP_ROPE_FROM_TAOPO_SWAMP_ICE_PILLAR_EAST),
    SCENE_EXIT(TAOPO_SWAMP_ICE_PILLAR_TO_TAOPO_SWAMP_ROPE_EAST_B,
               TaopoSwampRope,
               TAOPO_SWAMP_ROPE_FROM_TAOPO_SWAMP_ICE_PILLAR_EAST),
    SCENE_EXITS(TaopoSwampRope),
    SCENE_EXIT(TAOPO_SWAMP_ROPE_TO_TAOPO_SWAMP_LAVA_STREAM,
               TaopoSwampLavaStream,
               TAOPO_SWAMP_LAVA_STREAM_FROM_TAOPO_SWAMP_ROPE),
    SCENE_EXIT(TAOPO_SWAMP_ROPE_TO_TAOPO_SWAMP_ICE_PILLAR_SOUTH,
               TaopoSwampIcePillar,
               TAOPO_SWAMP_ICE_PILLAR_FROM_TAOPO_SWAMP_ROPE_SOUTH),
    SCENE_EXIT(TAOPO_SWAMP_ROPE_TO_TAOPO_SWAMP_ICE_PILLAR_NORTHWEST,
               TaopoSwampIcePillar,
               TAOPO_SWAMP_ICE_PILLAR_FROM_TAOPO_SWAMP_ROPE_NORTHWEST),
    SCENE_EXIT(ROPE_ROUND_SPOT_TO_ROPE_POSTS, TaopoSwampRope, ROPE_ROPE_POSTS_TO_ROUND_SPOT),
    SCENE_EXIT(ROPE_ROPE_POSTS_TO_ROUND_SPOT, TaopoSwampRope, ROPE_ROUND_SPOT_TO_ROPE_POSTS),
    SCENE_EXITS(TaopoSwampLavaStream),
    SCENE_EXIT(TAOPO_SWAMP_LAVA_STREAM_TO_TAOPO_SWAMP_ROPE,
               TaopoSwampRope,
               TAOPO_SWAMP_ROPE_FROM_TAOPO_SWAMP_LAVA_STREAM),
    SCENE_EXIT(TAOPO_SWAMP_LAVA_STREAM_TO_TAOPO_SWAMP_STAR_DUST,
               TaopoSwampStarDust,
               TAOPO_SWAMP_STAR_DUST_FROM_TAOPO_SWAMP_LAVA_STREAM),
    SCENE_EXIT(TAOPO_SWAMP_LAVA_STREAM_TO_TAOPO_SWAMP_LAVA_ROCKS_EAST,
               TaopoSwampLavaRocks,
               TAOPO_SWAMP_LAVA_ROCKS_FROM_TAOPO_SWAMP_LAVA_STREAM_EAST),
    SCENE_EXIT(TAOPO_SWAMP_LAVA_STREAM_TO_TAOPO_SWAMP_LAVA_ROCKS_WEST,
               TaopoSwampLavaRocks,
               TAOPO_SWAMP_LAVA_ROCKS_FROM_TAOPO_SWAMP_LAVA_STREAM_WEST),
    SCENE_EXITS(TaopoSwampLavaRocks),
    SCENE_EXIT(TAOPO_SWAMP_LAVA_ROCKS_TO_TAOPO_SWAMP_LAVA_STREAM_EAST,
               TaopoSwampLavaStream,
               TAOPO_SWAMP_LAVA_STREAM_FROM_TAOPO_SWAMP_LAVA_ROCKS_EAST),
    SCENE_EXIT(TAOPO_SWAMP_LAVA_ROCKS_TO_TAOPO_SWAMP_LAVA_STREAM_WEST,
               TaopoSwampLavaStream,
               TAOPO_SWAMP_LAVA_STREAM_FROM_TAOPO_SWAMP_LAVA_ROCKS_WEST),
    SCENE_EXITS(TaopoSwampStarDust),
    SCENE_EXIT(TAOPO_SWAMP_STAR_DUST_TO_TAOPO_SWAMP_LAVA_STREAM,
               TaopoSwampLavaStream,
               TAOPO_SWAMP_LAVA_STREAM_FROM_TAOPO_SWAMP_STAR_DUST),
    SCENE_EXIT(STAR_DUST_FIRST_TO_MIDDLE_ROOM, TaopoSwampStarDust, STAR_DUST_MIDDLE_TO_FIRST_ROOM),
    SCENE_EXIT(STAR_DUST_MIDDLE_TO_FIRST_ROOM, TaopoSwampStarDust, STAR_DUST_FIRST_TO_MIDDLE_ROOM),
    SCENE_EXIT(STAR_DUST_MIDDLE_TO_LAST_CHAMBER,
               TaopoSwampStarDust,
               STAR_DUST_LAST_CHAMBER_TO_MIDDLE),
    SCENE_EXIT(STAR_DUST_LAST_CHAMBER_TO_MIDDLE,
               TaopoSwampStarDust,
               STAR_DUST_MIDDLE_TO_LAST_CHAMBER),
    SCENE_EXITS_END,
};

ACTOR_PLACE TaopoSwampPlacements[] = {
    {SCENE_TABLE_END},
};

ACTOR_PLACE TaopoSwampMudActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_WEEDS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    216, 0, 128, FACING_NORTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WEEDS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    264, 0, 112, FACING_NORTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WEEDS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    296, 0, 112, FACING_NORTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WEEDS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    600, 0, 176, FACING_NORTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WEEDS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    712, 0, 256, FACING_NORTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_SPROUT, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    760, 0, 272, FACING_NORTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STUMP, FLAG_TAOPO_SWAMP_STUMP_SUNK, MOVEMENT_TYPE_STAND,
                    216, 0, 264, FACING_NORTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

ACTOR_PLACE TaopoSwampFlowerActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_VENUS_DJINNI, FLAG_DJINNI(DJINNI_FLOWER), MOVEMENT_TYPE_STAND,
                    440, 0, 632, FACING_SOUTH, TALK_FACING_PARTY, 0),
    {SCENE_TABLE_END},
};

ACTOR_PLACE TaopoSwampVentsActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_VENUS_DJINNI, FLAG_DJINNI(DJINNI_FLOWER), MOVEMENT_TYPE_STAND,
                    408, 0, 312, FACING_SOUTH, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    296, 0, 232, FACING_NORTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    440, 0, 248, FACING_NORTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

ACTOR_PLACE TaopoSwampIcePillarActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_PUDDLE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    424, 0, 136, FACING_NORTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    248, 0, 424, FACING_NORTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

ACTOR_PLACE TaopoSwampRopeActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    120, 0, 200, FACING_NORTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    152, 0, 200, FACING_NORTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_PUDDLE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    408, 0, 440, FACING_NORTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

ACTOR_PLACE TaopoSwampLavaStreamActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_UNSEEN_MARKER, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    0, 0, 0, FACING_NORTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_EMBER_STONE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    136, 0, 248, FACING_NORTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_EMBER_STONE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    0, 0, 0, FACING_NORTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    504, 0, 248, FACING_NORTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    568, 0, 296, FACING_NORTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    488, 0, 312, FACING_NORTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    552, 0, 360, FACING_NORTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    456, 0, 376, FACING_NORTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_ROCK_PILE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    384, 0, 320, FACING_NORTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_ROCK_PILE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    416, 0, 336, FACING_NORTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_ROCK_PILE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    368, 0, 352, FACING_NORTH,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_ROCK_PILE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    504, 0, 248, FACING_NORTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

ACTOR_PLACE TaopoSwampLavaRocksActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_EMBER_STONE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    184, 0, 360, FACING_NORTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_EMBER_STONE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    520, 0, 216, FACING_NORTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

ACTOR_PLACE TaopoSwampStarDustActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_EMBER_STONE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    120, 0, 632, FACING_NORTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_EMBER_STONE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    520, 0, 632, FACING_NORTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

CUE TaopoSwampCues[] = {
    {CUE_TABLE_END},
};

CUE TaopoSwampEntranceCues[] = {
    {CUE_EXIT, 1, CONDITION_ALWAYS, TAOPO_SWAMP_ENTRANCE_TO_WORLD_MAP},
    {CUE_EXIT, 2, CONDITION_ALWAYS, TAOPO_SWAMP_ENTRANCE_TO_TAOPO_SWAMP_MUD_NORTH},
    {CUE_EXIT, 3, CONDITION_ALWAYS, TAOPO_SWAMP_ENTRANCE_TO_TAOPO_SWAMP_MUD_SOUTH},
    {CUE_TABLE_END},
};

CUE TaopoSwampMudCues[] = {
    {CUE_EXIT, 1, CONDITION_ALWAYS, TAOPO_SWAMP_MUD_TO_TAOPO_SWAMP_ENTRANCE_NORTH},
    {CUE_EXIT, 2, CONDITION_ALWAYS, TAOPO_SWAMP_MUD_TO_TAOPO_SWAMP_ENTRANCE_SOUTH},
    {CUE_EXIT | STEP_CUE_FLAG_WALKING | STEP_CUE_FLAG_QUICK | CUE_FLAG_FACING | FACING_NORTH,
     3, IF_FLAG_SET(FLAG_TAOPO_SWAMP_BUSH_BLOWN + ACTOR_TEAR_STONES_WEST_BUSH),
     TAOPO_SWAMP_MUD_TO_TAOPO_SWAMP_TEAR_STONES_WEST},
    {CUE_EXIT | STEP_CUE_FLAG_WALKING | STEP_CUE_FLAG_QUICK | CUE_FLAG_FACING | FACING_NORTH,
     4, IF_FLAG_SET(FLAG_TAOPO_SWAMP_BUSH_BLOWN + ACTOR_POOL_BUSH),
     TAOPO_SWAMP_MUD_TO_TAOPO_SWAMP_POOL},
    {CUE_EXIT | STEP_CUE_FLAG_WALKING | STEP_CUE_FLAG_QUICK | CUE_FLAG_FACING | FACING_NORTH,
     5, IF_FLAG_SET(FLAG_TAOPO_SWAMP_BUSH_BLOWN + ACTOR_TEAR_STONES_EAST_BUSH),
     TAOPO_SWAMP_MUD_TO_TAOPO_SWAMP_TEAR_STONES_EAST},
    {CUE_STEP, CUE_MUD, CONDITION_ALWAYS, SCRIPT_REF(scTaopoSwampSinkInMud)},
    {CUE_STEP, CUE_BUBBLE, CONDITION_ALWAYS, SCRIPT_REF(scTaopoSwampRiseOnBubble)},
    {CUE_STEP, CUE_FIRM_GROUND, CONDITION_ALWAYS, SCRIPT_REF(scTaopoSwampStepOnFirmGround)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND),
     ACTOR_TEAR_STONES_WEST_BUSH, CONDITION_ALWAYS,
     SCRIPT_REF(scTaopoSwampBlowAwayBush)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND),
     ACTOR_FIRST_BUSH + 1, CONDITION_ALWAYS,
     SCRIPT_REF(scTaopoSwampBlowAwayBush)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND),
     ACTOR_FIRST_BUSH + 2, CONDITION_ALWAYS,
     SCRIPT_REF(scTaopoSwampBlowAwayBush)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND),
     ACTOR_POOL_BUSH, CONDITION_ALWAYS,
     SCRIPT_REF(scTaopoSwampBlowAwayBush)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND),
     ACTOR_TEAR_STONES_EAST_BUSH, CONDITION_ALWAYS,
     SCRIPT_REF(scTaopoSwampBlowAwayBush)},
    {PSYNERGY_ON_ACTOR(ABILITY_GROWTH),
     ACTOR_MUD_SPROUT, CONDITION_ALWAYS,
     SCRIPT_REF(scTaopoSwampGrowVine)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_MUD_STUMP, CONDITION_ALWAYS,
     SCRIPT_REF(scTaopoSwampSinkStump)},
    {CUE_TABLE_END},
};

CUE TaopoSwampTearStonesCues[] = {
    {CUE_EXIT, 3, CONDITION_ALWAYS, TAOPO_SWAMP_TEAR_STONES_TO_TAOPO_SWAMP_MUD_WEST},
    {CUE_EXIT, 5, CONDITION_ALWAYS, TAOPO_SWAMP_TEAR_STONES_TO_TAOPO_SWAMP_MUD_EAST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     6, CONDITION_ALWAYS,
     TAOPO_SWAMP_TEAR_STONES_TO_TAOPO_SWAMP_VENTS_NORTH},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     7, CONDITION_ALWAYS,
     TAOPO_SWAMP_TEAR_STONES_TO_TAOPO_SWAMP_VENTS_SOUTH},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN, 8, CONDITION_ALWAYS, TEAR_STONES_PASSAGE_TO_CAVE},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP, 9, CONDITION_ALWAYS, TEAR_STONES_CAVE_TO_PASSAGE},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_SCOOP, PSYNERGY_PHASE_ACTS),
     CUE_SECOND_TEAR_STONE, FLAG_TAOPO_SWAMP_TREASURE_DUG_UP(1),
     SCRIPT_REF(scTaopoSwampScoopSecondTearStone)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_SCOOP, PSYNERGY_PHASE_ACTS),
     CUE_FIRST_TEAR_STONE, FLAG_TAOPO_SWAMP_TREASURE_DUG_UP(0),
     SCRIPT_REF(scTaopoSwampScoopFirstTearStone)},
    {CUE_TABLE_END},
};

CUE TaopoSwampFlowerCues[] = {
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     1, CONDITION_ALWAYS,
     TAOPO_SWAMP_FLOWER_TO_TAOPO_SWAMP_VENTS_WEST_A},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     2, CONDITION_ALWAYS,
     TAOPO_SWAMP_FLOWER_TO_TAOPO_SWAMP_VENTS_EAST_A},
    {CUE_TALK, 8, CONDITION_ALWAYS, SCRIPT_REF(scTaopoSwampFightFlower)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_CYCLONE, PSYNERGY_PHASE_ACTS),
     CUE_WEEDS, CONDITION_ALWAYS,
     SCRIPT_REF(scTaopoSwampScatterWeeds)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_CYCLONE, PSYNERGY_PHASE_ACTS),
     CUE_BRAMBLE_SEED_WEEDS, CONDITION_ALWAYS,
     SCRIPT_REF(scTaopoSwampUncoverBrambleSeed)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_CYCLONE, PSYNERGY_PHASE_ACTS),
     CUE_MAD_PLANT_WEEDS, CONDITION_ALWAYS,
     SCRIPT_REF(scTaopoSwampStartMadPlantBattle)},
    {CUE_TABLE_END},
};

CUE TaopoSwampVentsCues[] = {
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     1, CONDITION_ALWAYS,
     TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_FLOWER_WEST_A},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     2, CONDITION_ALWAYS,
     TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_TEAR_STONES_NORTH},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     3, CONDITION_ALWAYS,
     TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_TEAR_STONES_SOUTH},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     4, CONDITION_ALWAYS,
     TAOPO_SWAMP_VENTS_TO_TAOPO_SWAMP_FLOWER_EAST_A},
    {STEP_CUE_WALKING_INTO(FACING_SOUTH),
     CUE_FIRST_GUST, CONDITION_ALWAYS,
     SCRIPT_REF(scTaopoSwampDropToLowerFloor)},
    {STEP_CUE_WALKING_INTO(FACING_SOUTH),
     CUE_FIRST_GUST + 1, CONDITION_ALWAYS,
     SCRIPT_REF(scTaopoSwampDropToLowerFloor)},
    {STEP_CUE_WALKING_INTO(FACING_SOUTH),
     CUE_FIRST_GUST + 2, CONDITION_ALWAYS,
     SCRIPT_REF(scTaopoSwampDropToLowerFloor)},
    {STEP_CUE_WALKING_INTO(FACING_SOUTH),
     CUE_FIRST_GUST + 3, CONDITION_ALWAYS,
     SCRIPT_REF(scTaopoSwampDropToLowerFloor)},
    {STEP_CUE_WALKING_INTO(FACING_SOUTH),
     CUE_FIRST_GUST + 4, CONDITION_ALWAYS,
     SCRIPT_REF(scTaopoSwampDropToLowerFloor)},
    {STEP_CUE_WALKING_INTO(FACING_SOUTH),
     CUE_FIRST_GUST + 5, CONDITION_ALWAYS,
     SCRIPT_REF(scTaopoSwampDropToLowerFloor)},
    {STEP_CUE_WALKING_INTO(FACING_SOUTH),
     CUE_FIRST_GUST + 6, CONDITION_ALWAYS,
     SCRIPT_REF(scTaopoSwampDropToLowerFloor)},
    {CUE_STEP, CUE_FIRST_GUST, CONDITION_ALWAYS, SCRIPT_REF(scTaopoSwampStepIntoGust)},
    {CUE_STEP, CUE_FIRST_GUST + 1, CONDITION_ALWAYS, SCRIPT_REF(scTaopoSwampStepIntoGust)},
    {CUE_STEP, CUE_FIRST_GUST + 2, CONDITION_ALWAYS, SCRIPT_REF(scTaopoSwampStepIntoGust)},
    {CUE_STEP, CUE_FIRST_GUST + 3, CONDITION_ALWAYS, SCRIPT_REF(scTaopoSwampStepIntoGust)},
    {CUE_STEP, CUE_FIRST_GUST + 4, CONDITION_ALWAYS, SCRIPT_REF(scTaopoSwampStepIntoGust)},
    {CUE_STEP, CUE_FIRST_GUST + 5, CONDITION_ALWAYS, SCRIPT_REF(scTaopoSwampStepIntoGust)},
    {CUE_STEP, CUE_FIRST_GUST + 6, CONDITION_ALWAYS, SCRIPT_REF(scTaopoSwampStepIntoGust)},
    {CUE_STEP, CUE_FIRST_GUST + 7, CONDITION_ALWAYS, SCRIPT_REF(scTaopoSwampStepIntoGust)},
    {CUE_STEP, CUE_FIRST_GUST + 8, CONDITION_ALWAYS, SCRIPT_REF(scTaopoSwampStepIntoGust)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_WEST_VENT_PILLAR, FLAG_TAOPO_SWAMP_WEST_PILLAR_OVER_VENT,
     SCRIPT_REF(scTaopoSwampPushPillarOverVent)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_EAST_VENT_PILLAR, FLAG_TAOPO_SWAMP_EAST_PILLAR_OVER_VENT,
     SCRIPT_REF(scTaopoSwampPushPillarOverVent)},
    {CUE_PUSHED, 0, CONDITION_ALWAYS, SCRIPT_REF(scTaopoSwampPushPillarOverVent)},
    {CUE_RAISED,
     CUE_FLOWER_IN_GUST, FLAG_TAOPO_SWAMP_FLOWER_OFF_LEDGE,
     SCRIPT_REF(scTaopoSwampBlowFlowerOffLedge)},
    {CUE_TABLE_END},
};

CUE TaopoSwampPoolCues[] = {
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     1, CONDITION_ALWAYS,
     TAOPO_SWAMP_POOL_TO_TAOPO_SWAMP_ICE_PILLAR},
    {CUE_EXIT, 4, CONDITION_ALWAYS, TAOPO_SWAMP_POOL_TO_TAOPO_SWAMP_MUD},
    {CUE_TABLE_END},
};
// clang-format on

CUE TaopoSwampIcePillarCues[] = {
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     1, CONDITION_ALWAYS,
     TAOPO_SWAMP_ICE_PILLAR_TO_TAOPO_SWAMP_POOL},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     2, CONDITION_ALWAYS,
     TAOPO_SWAMP_ICE_PILLAR_TO_TAOPO_SWAMP_ROPE_SOUTH},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     3, CONDITION_ALWAYS,
     TAOPO_SWAMP_ICE_PILLAR_TO_TAOPO_SWAMP_ROPE_NORTHWEST},
    {CUE_EXIT, 4, CONDITION_ALWAYS, ICE_PILLAR_SOUTH_TO_NORTH_ROOM},
    {CUE_EXIT, 5, CONDITION_ALWAYS, ICE_PILLAR_NORTH_TO_SOUTH_ROOM},
    {STEP_CUE_WALKING_INTO(FACING_SOUTH),
     CUE_PAST_SPOT_GUST, CONDITION_ALWAYS,
     SCRIPT_REF(scTaopoSwampDropToLowerFloor)},
    {CUE_STEP, CUE_PAST_SPOT_GUST, CONDITION_ALWAYS, SCRIPT_REF(scTaopoSwampStepIntoGust)},
    {CUE_STEP, CUE_SPOT_GUST, CONDITION_ALWAYS, SCRIPT_REF(scTaopoSwampStepIntoGust)},
    {CUE_STEP, CUE_FIRST_GUST + 1, CONDITION_ALWAYS, SCRIPT_REF(scTaopoSwampStepIntoGust)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_GAP_PILLAR, FLAG_TAOPO_SWAMP_PILLAR_IN_GAP,
     SCRIPT_REF(scTaopoSwampDropPillarIntoGap)},
    {CUE_PUSHED, 0, CONDITION_ALWAYS, SCRIPT_REF(scTaopoSwampDropPillarIntoGap)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_DOUSE, PSYNERGY_PHASE_ACTS),
     ACTOR_ICE_PILLAR_PUDDLE, FLAG_TAOPO_SWAMP_SPOT_WET,
     SCRIPT_REF(scTaopoSwampDouseVentSpot)},
    {PSYNERGY_ON_ACTOR(ABILITY_FROST),
     ACTOR_ICE_PILLAR_PUDDLE, IF_FLAG_SET(FLAG_TAOPO_SWAMP_SPOT_PUDDLE),
     SCRIPT_REF(TaopoSwampFreezeVentSpot)},
    {CUE_TABLE_END},
};

CUE TaopoSwampRopeCues[] = {
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     1, CONDITION_ALWAYS,
     TAOPO_SWAMP_ROPE_TO_TAOPO_SWAMP_LAVA_STREAM},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     2, CONDITION_ALWAYS,
     TAOPO_SWAMP_ROPE_TO_TAOPO_SWAMP_ICE_PILLAR_SOUTH},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     3, CONDITION_ALWAYS,
     TAOPO_SWAMP_ROPE_TO_TAOPO_SWAMP_ICE_PILLAR_NORTHWEST},
    {CUE_EXIT, 4, CONDITION_ALWAYS, 4},
    {CUE_EXIT, 5, CONDITION_ALWAYS, 5},
    {CUE_STEP, CUE_FIRST_GUST, CONDITION_ALWAYS, SCRIPT_REF(scTaopoSwampStepIntoGust)},
    {PSYNERGY_ON_ACTOR(ABILITY_LASH), ACTOR_WEST_ROPE_POST, FLAG_TAOPO_SWAMP_ROPE_TIED, 0},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_DOUSE, PSYNERGY_PHASE_ACTS),
     ACTOR_DRIP_PUDDLE, FLAG_TAOPO_SWAMP_SPOT_WET,
     SCRIPT_REF(scTaopoSwampFillDripSpot)},
    {PSYNERGY_ON_ACTOR(ABILITY_FROST),
     ACTOR_DRIP_PUDDLE, IF_FLAG_SET(FLAG_TAOPO_SWAMP_SPOT_PUDDLE),
     SCRIPT_REF(TaopoSwampFreezeDripSpot)},
    {CUE_TABLE_END},
};

// The cooled pool's countdowns: the steam puffs still to rise, one a tick (scTaopoSwampPuffSteam);
// the ticks the passage takes to dry, eight to a row (scTaopoSwampOpenPassage); and the pool's
// flickers (scTaopoSwampFlickerPool).
Sint32 TaopoSwampSteamPuffs       = 112;
Sint32 TaopoSwampPassageTicks     = 120;
Sint32 TaopoSwampPoolTicks        = 24;

CUE    TaopoSwampLavaStreamCues[] = {
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     1, CONDITION_ALWAYS,
     TAOPO_SWAMP_LAVA_STREAM_TO_TAOPO_SWAMP_ROPE},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     2, CONDITION_ALWAYS,
     TAOPO_SWAMP_LAVA_STREAM_TO_TAOPO_SWAMP_STAR_DUST},
    {CUE_EXIT, 3, CONDITION_ALWAYS, TAOPO_SWAMP_LAVA_STREAM_TO_TAOPO_SWAMP_LAVA_ROCKS_EAST},
    {CUE_EXIT, 4, CONDITION_ALWAYS, TAOPO_SWAMP_LAVA_STREAM_TO_TAOPO_SWAMP_LAVA_ROCKS_WEST},
    {PSYNERGY_ON_ACTOR(ABILITY_DOUSE),
     ACTOR_TREMOR_LAVA_ROCK, FLAG_TAOPO_SWAMP_TREMOR_LAVA_ROCK_COOLED,
     SCRIPT_REF(scTaopoSwampCoolLavaRock)},
    {PSYNERGY_ON_ACTOR(ABILITY_DOUSE),
     ACTOR_TREMOR_PILLAR_ROCK, FLAG_TAOPO_SWAMP_PILLAR_ROCK_COOLED,
     SCRIPT_REF(scTaopoSwampCoolPillarRock)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_TREMOR_LAVA_ROCK, FLAG_TAOPO_SWAMP_TREMOR_LAVA_ROCK_UNMOVABLE,
     SCRIPT_REF(scTaopoSwampPushLavaRockIn)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_TREMOR_PILLAR_ROCK, FLAG_TAOPO_SWAMP_PILLAR_ROCK_UNMOVABLE,
     SCRIPT_REF(scTaopoSwampPushPillarRockIn)},
    {CUE_PUSHED,
     0, FLAG_TAOPO_SWAMP_PILLAR_ROCK_UNMOVABLE,
     SCRIPT_REF(scTaopoSwampPushPillarRockIn)},
    {PSYNERGY_ON_ACTOR(ABILITY_TREMOR),
     ACTOR_TREMOR_PILLAR, FLAG_TAOPO_SWAMP_PASSAGE_OPEN,
     SCRIPT_REF(scTaopoSwampTremorPillar)},
    {CUE_TABLE_END},
};

CUE TaopoSwampLavaRocksCues[] = {
    {CUE_EXIT, 3, CONDITION_ALWAYS, TAOPO_SWAMP_LAVA_ROCKS_TO_TAOPO_SWAMP_LAVA_STREAM_EAST},
    {CUE_EXIT, 4, CONDITION_ALWAYS, TAOPO_SWAMP_LAVA_ROCKS_TO_TAOPO_SWAMP_LAVA_STREAM_WEST},
    {CUE_STEP, CUE_FIRST_GUST, CONDITION_ALWAYS, SCRIPT_REF(scTaopoSwampStepIntoGust)},
    {CUE_STEP, CUE_FIRST_GUST + 1, CONDITION_ALWAYS, SCRIPT_REF(scTaopoSwampStepIntoGust)},
#if TAOPO_CHEST_ROCK_JUMP
    {STEP_CUE_WALKING_INTO(FACING_EAST),
     CUE_JUMP_TO_ROCK, CONDITION_ALWAYS,
     SCRIPT_REF(scTaopoSwampJumpForward)},
#endif
    {PSYNERGY_ON_ACTOR(ABILITY_DOUSE),
     ACTOR_CHEST_ROCK, FLAG_TAOPO_SWAMP_CHEST_ROCK_COOLED,
     SCRIPT_REF(scTaopoSwampCoolChestRock)},
    {PSYNERGY_ON_ACTOR(ABILITY_DOUSE),
     ACTOR_EXIT_ROCK, FLAG_TAOPO_SWAMP_EXIT_ROCK_COOLED,
     SCRIPT_REF(scTaopoSwampCoolExitRock)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_CHEST_ROCK, FLAG_TAOPO_SWAMP_CHEST_ROCK_UNMOVABLE,
     SCRIPT_REF(scTaopoSwampPushChestRockIn)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_EXIT_ROCK, FLAG_TAOPO_SWAMP_EXIT_ROCK_UNMOVABLE,
     SCRIPT_REF(scTaopoSwampPushExitRockIn)},
    {CUE_TABLE_END},
};

CUE TaopoSwampStarDustCues[] = {
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     2, CONDITION_ALWAYS,
     TAOPO_SWAMP_STAR_DUST_TO_TAOPO_SWAMP_LAVA_STREAM},
    {CUE_EXIT, 3, CONDITION_ALWAYS, STAR_DUST_FIRST_TO_MIDDLE_ROOM},
    {CUE_EXIT, 4, CONDITION_ALWAYS, STAR_DUST_MIDDLE_TO_FIRST_ROOM},
    {CUE_EXIT, 5, CONDITION_ALWAYS, STAR_DUST_MIDDLE_TO_LAST_CHAMBER},
    {CUE_EXIT, 6, CONDITION_ALWAYS, STAR_DUST_LAST_CHAMBER_TO_MIDDLE},
    {EXAMINE_CUE(EXAMINE_GROUND),
     CUE_STAR_DUST, FLAG_TAOPO_SWAMP_STAR_DUST_DUG_UP,
     SCRIPT_REF(scTaopoSwampShowSparkleMessage)},
    {PSYNERGY_ON_ACTOR(ABILITY_DOUSE),
     ACTOR_DARK_ROCK, FLAG_TAOPO_SWAMP_DARK_ROCK_COOLED,
     SCRIPT_REF(scTaopoSwampCoolDarkRock)},
    {PSYNERGY_ON_ACTOR(ABILITY_DOUSE),
     ACTOR_LAST_ROCK, FLAG_TAOPO_SWAMP_LAST_ROCK_COOLED,
     SCRIPT_REF(scTaopoSwampCoolLastRock)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_DARK_ROCK, FLAG_TAOPO_SWAMP_DARK_ROCK_UNMOVABLE, 0},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_LAST_ROCK, FLAG_TAOPO_SWAMP_LAST_ROCK_UNMOVABLE, 0},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_SCOOP, PSYNERGY_PHASE_ACTS),
     CUE_STAR_DUST, FLAG_TAOPO_SWAMP_STAR_DUST_DUG_UP,
     SCRIPT_REF(scTaopoSwampScoopStarDust)},
    {CUE_TABLE_END},
};

// The Star Dust's sparkle, in ticks from 0 to 59.
Sint32 TaopoSwampSparkleTick = 0;
