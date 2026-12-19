// Magma Rock's outside: the climb up the mountain across the river from
// Naribwe, past yellow statues that answer Burst, to the great fire on its top
// that hides the way down into it. Felix comes here for a Magma Ball to load
// Loho's cannon.
//
// At the entrance (`SceneIdMagmaRockEntrance`) Lift moves a boulder off the
// path, and the cave mouth above it, between two statues throwing a fireball
// back and forth, leads a little way inside. Felix then climbs the wall by the
// cave mouth. Burst on the statue on the ledge above makes it spit a fireball
// that breaks a cracked pillar; pushing two stone pillars opens the climb, and
// Burst on the statue further west makes its cap rise on a column of flame,
// carrying Felix up to the next ledge.
//
// The cliff above (`SceneIdMagmaRockCliff`, with the Salamander Tail's chest)
// is four screens on one map, which the code calls levels and tells apart by
// the entrance Felix came in by: the low east and low west halves of the cliff,
// then the high west and high east halves above them. Growth grows vines up its
// walls, Lash ties a rope, two dark pillars crumble under Felix's feet, more
// statues spit fire or lift him, and on the high east wall three pairs of
// statues throw fireballs that knock him off it. At the top
// (`SceneIdMagmaRockSummit`) Burst on the statue east of the great fire makes
// it spit a fireball into the fire, and the blast opens the way into Magma
// Rock.
#include "field/field_engine.h"
#include "field/script_inline.h"
#include "field/map_grid.h"
#include "scene/magma_rock.h"
#include "field/field_effect.h"

struct ACTOR;

static Sint32 scMapMetatileGetAttributes(Uint32 layer, Sint32 x, Sint32 z);
static void   scStatueFlashUnderBurst(struct ACTOR *actor);
static void   fdActorSetMetatileShape(Sint32 level, Sint32 layer, Sint32 id);
static struct ACTOR *scActorFindInMetatile(Sint32 *pos, struct ACTOR *self);
void                 scMagmaRockPlaceTightrope();
static void          scDustScatter(Sint32 spread);
extern Uint32        DustScatterScript[];
extern Uint32        DustBurstScript[];

static Sint16        MagmaRockEntrancePillars[];
static Sint16        MagmaRockCliffHighWestPillars[];
static Sint16        MagmaRockCliffHighEastPillars[];
static Sint16        MagmaRockCliffLowWestPillars[];
static Sint16        MagmaRockCliffLowEastPillars[];
static void          scMagmaRockMoveFireball(struct ACTOR *actor);
static void          scMagmaRockBurnStatue(struct ACTOR *actor);
static Sint16        MagmaRockEntranceStatues[];
static Sint16        MagmaRockCliffHighWestStatues[];
static Sint16        MagmaRockCliffHighEastStatues[];
static Sint16        MagmaRockCliffLowWestStatues[];
static Sint16        MagmaRockCliffLowEastStatues[];
static Sint16        MagmaRockSummitStatues[];
static void   scMagmaRockDropRocks(Sint32 x, Sint32 y, Sint32 z, Sint32 count);
static void   scMagmaRockStartFallingRocks(void);
static void   scMagmaRockBurstCrackedPillar(Sint32 mode, Sint32 sound);
static Sint16 MagmaRockCrumblingPillars[];
static void   scMagmaRockRestoreCrumblingPillars(const Uint16 *table);
static void   scMagmaRockFireStatue(void);
static void   scMagmaRockIgniteStatue(void);
static void   scMagmaRockResetCaveDoor(void);
static void   scMagmaRockEnterCave(void);
static void   scMagmaRockResolveBeforeBurst(void);
static void   scMagmaRockCheckCrumblingPillars(void);
static void   scMagmaRockReadyHighWestStatue(void);
static void   scMagmaRockResetHighWestStatue(void);
static void   scMagmaRockKnockLeaderOffWall(void);
static void   scMagmaRockPushPillarEast(void);
static void   scMagmaRockPushPillarWest(void);
#include "flags.h"
#include "macros.h"
#include "field/call.h"
#include "scene/falling_rocks.h"
#include "field/field_psynergy_state.h"
#include "field/actor_script.h"
#include "scene/exits/magma_rock.h"
#include "scene/exits/world_map.h"

// Each pushed pillar's flag keeps it where it was pushed: two at the entrance,
// one on each of the cliff's high west, high east and low west levels and two
// on its low east level.
#define FLAG_ENTRANCE_PILLAR_A_PUSHED   0x8d5
#define FLAG_ENTRANCE_PILLAR_B_PUSHED   0x8d6
#define FLAG_HIGH_WEST_PILLAR_B_PUSHED  0x8d7
#define FLAG_HIGH_EAST_PILLAR_PUSHED    0x8d8
#define FLAG_LOW_WEST_PILLAR_PUSHED     0x8d9
#define FLAG_LOW_EAST_PILLAR_A_PUSHED   0x8da
#define FLAG_LOW_EAST_PILLAR_B_PUSHED   0x8db
// The top's great fire is put out and the rocks round it scattered, which opens
// the way into Magma Rock (scMagmaRockScatterEmbers).
#define FLAG_WAY_IN_BLASTED             0x8dc
// Set as Burst breaks each cracked pillar, until the scene is left.
#define FLAG_CRACKED_PILLAR_A_BURST     FLAG_SCENE_TEMP(0x00)
#define FLAG_CRACKED_PILLAR_B_BURST     FLAG_SCENE_TEMP(0x01)
#define FLAG_CRACKED_PILLAR_C_BURST     FLAG_SCENE_TEMP(0x02)
#define FLAG_CRACKED_PILLAR_D_BURST     FLAG_SCENE_TEMP(0x03)
#define FLAG_CRACKED_PILLAR_E_BURST     FLAG_SCENE_TEMP(0x04)
// The high west level's crumbling pillars: each one's flag is set once it has
// cracked under the leader, and the flag after it once it has fallen. The
// first's is FLAG_CRACKED_PILLAR_A_BURST's too.
#define FLAG_CRUMBLING_PILLAR_A_CRACKED FLAG_SCENE_TEMP(0x00)
#define FLAG_CRUMBLING_PILLAR_B_CRACKED FLAG_SCENE_TEMP(0x02)
// Set once Felix has been on the cave mouth's metatile (scMagmaRockEnterCave),
// so that when the game moves him onto it he is not sent straight in; his next
// step there by himself clears it (scMagmaRockResetCaveDoor).
#define FLAG_CAVE_DOOR_USED             FLAG_SCENE_TEMP(0xf8)
// Set while Felix stands just behind the high west level's statue, the one
// place Burst can wake it from (scMagmaRockReadyHighWestStatue).
#define FLAG_HIGH_WEST_STATUE_READY     FLAG_SCENE_TEMP(0x12)
// Set while a fireball knocks Felix off the high east wall
// (scMagmaRockKnockLeaderOffWall); the fireballs stop whooshing meanwhile.
#define FLAG_LEADER_KNOCKED_DOWN        FLAG_SCENE_TEMP(0x60)
// The cliff's low east level: each vine Growth has grown there.
#define FLAG_VINE_A_GROWN               FLAG_SCENE_TEMP(0x50)
#define FLAG_VINE_B_GROWN               FLAG_SCENE_TEMP(0x51)
#define FLAG_VINE_C_GROWN               FLAG_SCENE_TEMP(0x52)
// Its low west level: the rope Lash ties between the two posts.
#define FLAG_LOW_WEST_ROPE_LASHED       FLAG_SCENE_TEMP(0x50)

// The cliff's four levels, by the last entrance of each: its high west and high
// east halves, then the low west and low east halves below them. They share one
// map, but to the player each is a screen of its own, with its own placed
// actors and cues, left by climbing a wall off its top or foot. From the
// entrance the party climbs onto the low east level, and the high east level's
// wall leads up to the top.
typedef enum MAGMA_ROCK_CLIFF_LEVEL
{
    CLIFF_HIGH_WEST_LAST_ENTRANCE = 3,
    CLIFF_HIGH_EAST_LAST_ENTRANCE = 8,
    CLIFF_LOW_WEST_LAST_ENTRANCE  = 12
} MAGMA_ROCK_CLIFF_LEVEL;

// The cliff's entrances from within the scene, by the level each opens onto and
// the level it leads from; scene/exits/magma_rock.h names those from the
// entrance and the top. Two walls lead up from the low west level to the high
// west level, A the western, and one from the low east level to the high east
// level; a path leads from the high west level to the high east, and two from
// the low west level to the low east.
typedef enum MAGMA_ROCK_CLIFF_ENTRANCE
{
    ENTRANCE_HIGH_WEST_FROM_BELOW_A = 1,
    ENTRANCE_HIGH_WEST_FROM_BELOW_B,
    ENTRANCE_HIGH_WEST_FROM_HIGH_EAST,
    ENTRANCE_HIGH_EAST_FROM_HIGH_WEST,
    ENTRANCE_HIGH_EAST_FROM_BELOW  = 7,
    ENTRANCE_LOW_WEST_FROM_ABOVE_A = 9,
    ENTRANCE_LOW_WEST_FROM_ABOVE_B,
    ENTRANCE_LOW_WEST_FROM_LOW_EAST_A,
    ENTRANCE_LOW_WEST_FROM_LOW_EAST_B,
    ENTRANCE_LOW_EAST_FROM_LOW_WEST_A,
    ENTRANCE_LOW_EAST_FROM_ABOVE,
    ENTRANCE_LOW_EAST_FROM_LOW_WEST_B
} MAGMA_ROCK_CLIFF_ENTRANCE;

// The cliff's exits from one of its levels to another, each leading to the
// entrance of the same letter: the high west level's two walls down to the low
// west level and the high east level's down to the low east level, the walls
// back up, and the paths between the levels side by side.
typedef enum MAGMA_ROCK_CLIFF_EXIT
{
    EXIT_HIGH_WEST_DOWN_A = 1,
    EXIT_HIGH_WEST_DOWN_B,
    EXIT_HIGH_WEST_TO_HIGH_EAST,
    EXIT_HIGH_EAST_TO_HIGH_WEST,
    EXIT_HIGH_EAST_DOWN = 7,
    EXIT_LOW_WEST_UP_A  = 9,
    EXIT_LOW_WEST_UP_B,
    EXIT_LOW_WEST_TO_LOW_EAST_A,
    EXIT_LOW_WEST_TO_LOW_EAST_B,
    EXIT_LOW_EAST_TO_LOW_WEST_A,
    EXIT_LOW_EAST_UP,
    EXIT_LOW_EAST_TO_LOW_WEST_B
} MAGMA_ROCK_CLIFF_EXIT;

// The metatile behaviours the scene's cues answer. The three maps and the
// cliff's four levels each read them their own way, so one number can stand for
// two places. Metatiles on raised ground hold their behaviour some rows south
// of where they show on screen.
typedef enum MAGMA_ROCK_METATILE_BEHAVIOR
{
    METATILE_BEHAVIOR_MAGMA_ROCK_CAVE_DOOR        = 2,  // The cave mouth above
                                                        // the entrance's four
                                                        // cracked pillars,
                                                        // metatile (16, 28).
    METATILE_BEHAVIOR_MAGMA_ROCK_CRUMBLING_PILLAR = 20, // The tops of the high
                                                        // west level's two
                                                        // crumbling pillars,
                                                        // metatiles (15, 29)
                                                        // and (17, 29).
    METATILE_BEHAVIOR_MAGMA_ROCK_FIRING_STATUE    = 30, // A statue that spits a
                                                        // fireball once Burst
                                                        // wakes it
    // (scMagmaRockFireStatue):
    // the entrance's, at
    // metatile (25, 25), the
    // high west level's while
    // Felix stands behind it,
    // and the low east level's
    // upper one, at metatile
    // (48, 39).
    METATILE_BEHAVIOR_MAGMA_ROCK_FIRING_STATUE_B  = 31, // The low east level's
                                                        // lower statue that
                                                        // spits fire, metatile
                                                        // (52, 40).
    // The cracked pillars Burst breaks, lettered as the scripts that break
    // them: at the entrance A to D in front of the cave mouth, metatiles (15,
    // 31), (17, 31), (14, 34) and (18, 34), and E on the ledge above, metatile
    // (20, 25); on the cliff A on the high west level, metatile (22, 34), and B
    // on the low east level, metatile (42, 39).
    METATILE_BEHAVIOR_MAGMA_ROCK_CRACKED_PILLAR_A = 31,
    METATILE_BEHAVIOR_MAGMA_ROCK_CRACKED_PILLAR_B,
    METATILE_BEHAVIOR_MAGMA_ROCK_CRACKED_PILLAR_C,
    METATILE_BEHAVIOR_MAGMA_ROCK_CRACKED_PILLAR_D,
    METATILE_BEHAVIOR_MAGMA_ROCK_CRACKED_PILLAR_E,
    METATILE_BEHAVIOR_MAGMA_ROCK_PILLAR_PUSH = 40, // Where walking into a
                                                   // stone pillar pushes
                                                   // it: west of the low
                                                   // west level's pillar,
                                                   // metatile (14, 36), and
                                                   // east of the low east
                                                   // level's, metatiles
                                                   // (37, 38) to (40, 38).
    METATILE_BEHAVIOR_MAGMA_ROCK_COLUMN_STATUE_A =
        50,                                        // A statue whose grey
                                                   // cap rides up on a
                                                   // column of flame a
                                                   // while after Burst
                                                   // wakes it
                                                   // (scMagmaRockIgniteStatue),
                                                   // a level's first and
                                                   // second: the entrance's
                                                   // at metatile (9, 25),
                                                   // the high east level's
                                                   // at metatiles (54, 33)
                                                   // and (58, 34), the low
                                                   // west level's at (6,
                                                   // 38) and (26, 41) and
                                                   // the low east level's
                                                   // at (44, 39).
    METATILE_BEHAVIOR_MAGMA_ROCK_COLUMN_STATUE_B         = 51,
    METATILE_BEHAVIOR_MAGMA_ROCK_BESIDE_HIGH_WEST_STATUE = 50, // On the high
                                                               // west level,
                                                               // the metatile
                                                               // just behind
                                                               // its statue,
                                                               // metatile (15,
                                                               // 34), and the
                                                               // one behind
                                                               // that, metatile
                                                               // (14, 34).
    METATILE_BEHAVIOR_MAGMA_ROCK_PAST_HIGH_WEST_STATUE   = 51,
    // The statue east of the great fire on the top, metatile (50, 22).
    METATILE_BEHAVIOR_MAGMA_ROCK_SUMMIT_STATUE           = 50
} MAGMA_ROCK_METATILE_BEHAVIOR;

// The cue a fireball raises as it runs into the leader (FIELD_STATE.raisedCue),
// which the high east level answers by knocking him off the wall.
enum
{
    CUE_FIREBALL_HITS_LEADER = 200
};

// A burning statue's flame column (scMagmaRockBurnStatue): from tick 35 of its
// burning each part rises 8 pixels a tick to its level, 16 pixels above the one
// below, and from tick 332 sinks as fast; the cap on top rises a tick ahead of
// the column.
#define FLAME_RISE_TICK     35
#define FLAME_SINK_TICK     332
#define FLAME_SPEED         toFIXED(8)
#define FLAME_LEVEL_HEIGHT  toFIXED(16)

// The tick of Burst's explosions at which a cracked pillar they shake starts to
// crumble to a stump (its animation 3), before the last blast takes it away.
#define PILLAR_CRUMBLE_TICK 178

// The entrance: its two stone pillars, the statue on the west of the upper
// ledge whose cap rides up on a column of flame, the statue on the east of it
// that spits fire, the pair of statues on either side of the cave mouth with a
// fireball flying between them, and its cracked pillars, lettered as the
// scripts that break them: E on the upper ledge, A to D in front of the cave
// mouth.
typedef enum MAGMA_ROCK_ENTRANCE_ACTOR_ID
{
    ACTOR_ENTRANCE_PILLAR_A = ACTOR_FIRST_PLACED,
    ACTOR_ENTRANCE_COLUMN_STATUE,
    ACTOR_ENTRANCE_PILLAR_B,
    ACTOR_CRACKED_PILLAR_E,
    ACTOR_ENTRANCE_FIRING_STATUE,
    ACTOR_ENTRANCE_PAIR_WEST_STATUE,
    ACTOR_ENTRANCE_PAIR_EAST_STATUE,
    ACTOR_CRACKED_PILLAR_A,
    ACTOR_CRACKED_PILLAR_B,
    ACTOR_CRACKED_PILLAR_C,
    ACTOR_CRACKED_PILLAR_D,
    ACTOR_ENTRANCE_BOULDER, // The boulder Lift raises off the path.
    ACTOR_ENTRANCE_STATUE_CAP,
    ACTOR_ENTRANCE_FIREBALL // The fireball flying between the pair, drawn as
                            // SPRITE_FLAME_PUFF.
} MAGMA_ROCK_ENTRANCE_ACTOR_ID;

// The cliff's high west level: two stone pillars to push, the two crumbling
// pillars, the tightrope's posts, and the statue that spits fire at the cracked
// pillar east of it.
typedef enum MAGMA_ROCK_CLIFF_HIGH_WEST_ACTOR_ID
{
    ACTOR_HIGH_WEST_PILLAR_A = ACTOR_FIRST_PLACED,
    ACTOR_CRUMBLING_PILLAR_A,
    ACTOR_CRUMBLING_PILLAR_B,
    ACTOR_HIGH_WEST_TIGHTROPE_WEST_POST,
    ACTOR_HIGH_WEST_TIGHTROPE_EAST_POST,
    ACTOR_HIGH_WEST_FIRING_STATUE,
    ACTOR_HIGH_WEST_CRACKED_PILLAR_A,
    ACTOR_HIGH_WEST_PILLAR_B
} MAGMA_ROCK_CLIFF_HIGH_WEST_ACTOR_ID;

// Its high east level: three pairs of statues facing each other across the wall
// Felix climbs, one above another, with a fireball flying between each pair,
// two statues whose caps ride up on columns of flame, and a stone pillar to
// push.
typedef enum MAGMA_ROCK_CLIFF_HIGH_EAST_ACTOR_ID
{
    ACTOR_STATUE_PAIR_A_WEST = ACTOR_FIRST_PLACED,
    ACTOR_STATUE_PAIR_A_EAST,
    ACTOR_STATUE_PAIR_B_WEST,
    ACTOR_STATUE_PAIR_B_EAST,
    ACTOR_STATUE_PAIR_C_WEST,
    ACTOR_STATUE_PAIR_C_EAST,
    ACTOR_HIGH_EAST_COLUMN_STATUE_A,
    ACTOR_HIGH_EAST_STATUE_CAP_A,
    ACTOR_HIGH_EAST_PILLAR,
    ACTOR_HIGH_EAST_COLUMN_STATUE_B,
    ACTOR_HIGH_EAST_STATUE_CAP_B,
    ACTOR_FIREBALL_A,
    ACTOR_FIREBALL_B,
    ACTOR_FIREBALL_C
} MAGMA_ROCK_CLIFF_HIGH_EAST_ACTOR_ID;

// Its low west level: a stone pillar to push, two statues whose caps ride up on
// columns of flame, and the posts Lash ties the rope between.
typedef enum MAGMA_ROCK_CLIFF_LOW_WEST_ACTOR_ID
{
    ACTOR_LOW_WEST_PILLAR = ACTOR_FIRST_PLACED,
    ACTOR_LOW_WEST_COLUMN_STATUE_A,
    ACTOR_LOW_WEST_STATUE_CAP_A,
    ACTOR_LOW_WEST_COLUMN_STATUE_B,
    ACTOR_LOW_WEST_STATUE_CAP_B,
    ACTOR_LOW_WEST_ROPE_WEST_POST,
    ACTOR_LOW_WEST_ROPE_EAST_POST
} MAGMA_ROCK_CLIFF_LOW_WEST_ACTOR_ID;

// Its low east level: two stone pillars to push, the cracked pillar, two
// statues that spit fire, one whose cap rides up on a column of flame, and
// three sprouts.
typedef enum MAGMA_ROCK_CLIFF_LOW_EAST_ACTOR_ID
{
    ACTOR_LOW_EAST_PILLAR_A = ACTOR_FIRST_PLACED,
    ACTOR_LOW_EAST_PILLAR_B,
    ACTOR_LOW_EAST_CRACKED_PILLAR,
    ACTOR_LOW_EAST_FIRING_STATUE_A,
    ACTOR_LOW_EAST_COLUMN_STATUE,
    ACTOR_LOW_EAST_STATUE_CAP,
    ACTOR_LOW_EAST_FIRING_STATUE_B = ACTOR_FIRST_PLACED + 7,
    ACTOR_LOW_EAST_SPROUT_A, // Growth grows a vine from each
    ACTOR_LOW_EAST_SPROUT_B,
    ACTOR_LOW_EAST_SPROUT_C
} MAGMA_ROCK_CLIFF_LOW_EAST_ACTOR_ID;

// The top: the great fire before the way in, and the statue east of it that
// spits fire at it.
typedef enum MAGMA_ROCK_SUMMIT_ACTOR_ID
{
    ACTOR_GREAT_FIRE = ACTOR_FIRST_PLACED,
    ACTOR_SUMMIT_STATUE
} MAGMA_ROCK_SUMMIT_ACTOR_ID;

static void fdLeaderSetMetatileShapeAt(Sint32 level, Sint32 layer);
static void scMagmaRockStepOnCrumblingPillar(Uint16 *list);
void        scRockEndFalling(void);

// Unused: creates a hidden effect actor at a place: no motion, never targeted,
// drawn under the actors.
static UNUSED ACTOR *
scMagmaRockCreateEffectActor(Sint32 x, Sint32 y, Sint32 z, Sint32 kind)
{
    ACTOR *actor = (scFieldActorCreate(kind, x, y, z));

    if (actor != NULL)
    {
        scSetActorSpritePriority(actor, 1);
        actor->motionFlags    = 0;
        actor->collisionFlags = ACTOR_NOT_TARGETED;
        fdActorSetSpriteFlags(actor, 0);
        scFieldActorSetSpriteColor(actor, SPRITE_COLOR_HIDDEN);
        actor->priorityFlags |=
            ACTOR_PRIORITY_IGNORES_RISES | ACTOR_PRIORITY_UNDERFOOT;
        return actor;
    }
    return NULL;
}

#include "../field/field_effect_move.c"

#define EFFECT_SET_MODE   fdActorSelectAnimation
#define EFFECT_SET_SCRIPT fdActorStartScript
#define EFFECT_SPRITE_PRIORITY
#include "shared/field_effect_spawn.c"
#include "shared/position_distance.c"
#include "shared/actor_find_at_metatile.c"

extern Sint32 PushLeaderSteps[];

#include "shared/block_push_onto.c"
#include "shared/map_metatile_fill_byte.c"

// Unused: talking to Fury starts its battle, as in Magma Rock's inside; no Fury
// stands outside.
static UNUSED void scMagmaRockFightFury(void)
{
    fdRequestDjinnBattle(ACTOR_FIRST_PLACED, DJINNI_FURY);
}

#include "shared/position_flat_distance.c"

Sint32 fdMapGetTerrainHeight(Sint32 layer, Sint32 x, Sint32 z);

#include "shared/map_metatile_set_shape.c"
#include "shared/map_metatile_get.c"
#include "shared/actors_raise_metatiles.c"
#include "shared/blocks_mark_metatiles.c"

#include "shared/block_clear_metatiles.c"

// For each pillar of a list ended by ACTOR_LIST_END: raises its metatile to its
// top, keeps the metatile's attributes, and where it stands on a climbable
// metatile (MAP_METATILE_CLIMBABLE) blocks the metatiles ahead of and behind
// it.
static void scMagmaRockSettleBlocks(Uint16 *ids)
{
    for (; *ids != ACTOR_LIST_END; ids++)
    {
        ACTOR *actor     = fdActorGet(*ids);
        Uint8 *terrainId = &actor->layer;
        Sint32 height =
            fdMapGetTerrainHeight(*terrainId, actor->x.fixed, actor->z.fixed);
        Uint8         *blocked;
        MAP_STATE     *map;
        MAP_METATILE **metatiles;
        MAP_METATILE  *metatile;
        Sint32         x, z;

        actor->sceneWord =
            METATILE_ATTRIBUTE_BITS
            & scMapMetatileGetAttributes(MAPGRID_LAYER_GROUND,
                                         FIELD_METATILE(actor->x.fixed),
                                         FIELD_METATILE(actor->z.fixed));
        actor->motionFlags    = 0;
        actor->collisionFlags = 0;
        fdActorSetSpriteFlags(actor, 0);
        scMagmaRockInsideSetMetatileShape(*terrainId,
                                          FIELD_METATILE(actor->x.fixed),
                                          FIELD_METATILE(actor->z.fixed),
                                          METATILE_HEIGHT_STEPS(height) + 4);
        blocked  = &actor->sceneByte;
        *blocked = 0;
        if (scMapMetatileGetAttributes(MAPGRID_LAYER_GROUND,
                                       FIELD_METATILE(actor->x.fixed),
                                       FIELD_METATILE(actor->z.fixed))
            & MAP_METATILE_CLIMBABLE)
        {
            map = RamHeapSlots->mapGrid;
            if (map == NULL)
                return;
            metatiles  = &map->layers[MAPGRID_LAYER_OVERHEAD].metatiles;
            z          = FIELD_METATILE(actor->z.fixed - actor->y.fixed);
            x          = FIELD_METATILE(actor->x.fixed);
            metatile   = *metatiles;
            metatile  += x + ((z + 1) << 7);
            metatile->collisionCode  = METATILE_BEHAVIOR_WALL;
            metatile                 = *metatiles;
            metatile                += x + ((z - 1) << 7);
            metatile->collisionCode  = METATILE_BEHAVIOR_WALL;
            *blocked                 = 1;
        }
    }
}

const SCENE_ENTRANCE *scGetEntrances(void)
{
    return SceneEntrances;
}

static SCENE_REGION MagmaRockRegions[];
static SCENE_REGION MagmaRockCliffRegions[];
static SCENE_REGION MagmaRockSummitRegions[];

const SCENE_REGION *scGetExitRegions(void)
{
    if (MainRoutineStateWork.next == SCENE_MAGMA_ROCK_CLIFF)
        return MagmaRockCliffRegions;
    if (MainRoutineStateWork.next == SCENE_MAGMA_ROCK_SUMMIT)
        return MagmaRockSummitRegions;
    return MagmaRockRegions;
}

const Uint32 *scGetExits(void)
{
    return SceneExits;
}

static ACTOR_PLACE MagmaRockPlacements[];
static ACTOR_PLACE MagmaRockCliffHighWestPlacements[];
static ACTOR_PLACE MagmaRockCliffHighEastPlacements[];
static ACTOR_PLACE MagmaRockCliffLowWestPlacements[];
static ACTOR_PLACE MagmaRockCliffLowEastPlacements[];
static ACTOR_PLACE MagmaRockSummitPlacements[];

const ACTOR_PLACE *scGetActorPlacements(void)
{
    if (MainRoutineStateWork.next == SCENE_MAGMA_ROCK_CLIFF)
    {
        if (MainRoutineStateWork.entrance <= CLIFF_HIGH_WEST_LAST_ENTRANCE)
            return MagmaRockCliffHighWestPlacements;
        if (MainRoutineStateWork.entrance <= CLIFF_HIGH_EAST_LAST_ENTRANCE)
            return MagmaRockCliffHighEastPlacements;
        if (MainRoutineStateWork.entrance <= CLIFF_LOW_WEST_LAST_ENTRANCE)
            return MagmaRockCliffLowWestPlacements;
        return MagmaRockCliffLowEastPlacements;
    }
    if (MainRoutineStateWork.next == SCENE_MAGMA_ROCK_SUMMIT)
        return MagmaRockSummitPlacements;
    return MagmaRockPlacements;
}

// Nothing visible happens as Felix starts to push one of the striped stone
// pillars, with Move or by walking into it; the push itself is the field
// engine's. The game first takes the pillar out of the map, so that its
// metatile is plain ground under it as it slides. At the entrance and on the
// low west and low east levels it also clears the walls the map's upper layer
// keeps along the pillars' paths (copied from spare metatiles off the screen),
// so that the pillar can slide along them; scMagmaRockFinishPushingPillar puts
// them back.
static void scMagmaRockStartPushingPillar(void)
{
    // At the entrance the upper layer closes columns 15 and 17 of rows 20 to
    // 23, round the upper pillar's metatile (15, 22), and columns 14, 16 and 18
    // of rows 23 to 26, round the lower pillar's (16, 25). The copies open its
    // cells (78, 21) to (81, 26), which stand over the map's (14, 21) to (17,
    // 26). While no pillar moves, columns 15 and 17 also keep Felix from
    // climbing down from the ledge on row 27 anywhere but from metatile (16,
    // 27), down the pegs to the cave mouth above the four cracked pillars.
    FIELD_STATE        *fieldState = RamHeapSlots->fieldState;
    FIELD_EFFECT_STATE *state      = RamHeapSlots->fieldEffectState;

    if (MainRoutineStateWork.next == SCENE_MAGMA_ROCK_ENTRANCE)
    {
        fdMapGridCopyMetatileAttributes(98, 18, 4, 3, 78, 21);
        fdMapGridCopyMetatileAttributes(98, 24, 4, 3, 78, 24);
        fdActorLiftTargetBlock(MagmaRockEntrancePillars);
    }
    else if (MainRoutineStateWork.next == SCENE_MAGMA_ROCK_CLIFF)
    {
        if (MainRoutineStateWork.entrance <= CLIFF_HIGH_WEST_LAST_ENTRANCE)
        {
            fdActorLiftTargetBlock(MagmaRockCliffHighWestPillars);
        }
        // Unlike the rest of the scene, these tests give the high east level's
        // last entrance to the low west level's pillars, and the low west
        // level's last to the low east level's.
        else if (MainRoutineStateWork.entrance < CLIFF_HIGH_EAST_LAST_ENTRANCE)
        {
            fdActorLiftTargetBlock(MagmaRockCliffHighEastPillars);
        }
        else if (MainRoutineStateWork.entrance < CLIFF_LOW_WEST_LAST_ENTRANCE)
        {
            fdMapGridCopyMetatileAttributes(79, 46, 2, 1, 79, 36);
            fdActorLiftTargetBlock(MagmaRockCliffLowWestPillars);
        }
        else
        {
            if (state->target->z.part[0].integer == 600)
                fdMapGridCopyMetatileAttributes(104, 38, 1, 1, 103, 38);
            else
                fdMapGridCopyMetatileAttributes(94, 44, 5, 1, 99, 38);
            fdActorLiftTargetBlock(MagmaRockCliffLowEastPillars);
        }
    }
    scMagmaRockInsideClearBlockMetatiles(fieldState->movedBlock);
}

// The overlay's stub to fdScriptEnd.
Sint32        scMagmaRockEndScript();

// A striped stone pillar comes to rest after a push, and stands in the way
// again where it stopped. One that has reached the place the climb needs stays
// there when the party comes back: at the entrance the pillar on the statues'
// ledge pushed west out of the way, to metatile (15, 25), and the one on the
// ledge above pushed east, to metatile (16, 22), before the climb to the cliff;
// on the cliff the high west level's second pillar at metatile (27, 33), the
// high east level's at (55, 35), the low west level's at (16, 36), and the low
// east level's two at (40, 37) and (35, 38). The game stands the pillar in the
// map again, puts back the upper layer's walls scMagmaRockStartPushingPillar
// cleared, and sets the pillar's flag.
static Sint32 scMagmaRockFinishPushingPillar(void)
{
    ACTOR *pillar = FieldStateWork->movedBlock;
    Sint32 x, z;

    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    fdActorPlaceMovedBlock();
    if (MainRoutineStateWork.next == SCENE_MAGMA_ROCK_ENTRANCE)
    {
        fdMapGridCopyMetatileAttributes(98, 21, 4, 3, 78, 21);
        fdMapGridCopyMetatileAttributes(98, 27, 4, 3, 78, 24);
        scBlocksMarkMetatiles(MagmaRockEntrancePillars);
    }
    else if (MainRoutineStateWork.next == SCENE_MAGMA_ROCK_CLIFF)
    {
        if (MainRoutineStateWork.entrance <= CLIFF_HIGH_WEST_LAST_ENTRANCE)
        {
            scBlocksMarkMetatiles(MagmaRockCliffHighWestPillars);
        }
        else if (MainRoutineStateWork.entrance <= CLIFF_HIGH_EAST_LAST_ENTRANCE)
        {
            scBlocksMarkMetatiles(MagmaRockCliffHighEastPillars);
        }
        else if (MainRoutineStateWork.entrance <= CLIFF_LOW_WEST_LAST_ENTRANCE)
        {
            fdMapGridCopyMetatileAttributes(79, 37, 2, 1, 79, 36);
            scBlocksMarkMetatiles(MagmaRockCliffLowWestPillars);
        }
        else
        {
            fdMapGridCopyMetatileAttributes(103, 39, 1, 1, 103, 38);
            fdMapGridCopyMetatileAttributes(99, 42, 5, 1, 99, 38);
            scBlocksMarkMetatiles(MagmaRockCliffLowEastPillars);
        }
    }
    x = FIELD_METATILE(pillar->x.fixed);
    z = FIELD_METATILE(pillar->z.fixed);
    if (MainRoutineStateWork.next == SCENE_MAGMA_ROCK_ENTRANCE)
    {
        if (x == 15 && z == 25)
            fdScriptSetFlag(FLAG_ENTRANCE_PILLAR_B_PUSHED);
        else if (x == 16 && z == 22)
            fdScriptSetFlag(FLAG_ENTRANCE_PILLAR_A_PUSHED);
    }
    else if (MainRoutineStateWork.next == SCENE_MAGMA_ROCK_CLIFF)
    {
        if (MainRoutineStateWork.entrance <= CLIFF_HIGH_WEST_LAST_ENTRANCE)
        {
            if (x == 27 && z == 33)
                fdScriptSetFlag(FLAG_HIGH_WEST_PILLAR_B_PUSHED);
        }
        else if (MainRoutineStateWork.entrance <= CLIFF_HIGH_EAST_LAST_ENTRANCE)
        {
            if (x == 55 && z == 35)
                fdScriptSetFlag(FLAG_HIGH_EAST_PILLAR_PUSHED);
        }
        else if (MainRoutineStateWork.entrance <= CLIFF_LOW_WEST_LAST_ENTRANCE)
        {
            if (x == 16 && z == 36)
                fdScriptSetFlag(FLAG_LOW_WEST_PILLAR_PUSHED);
        }
        else if (x == 40 && z == 37)
        {
            fdScriptSetFlag(FLAG_LOW_EAST_PILLAR_A_PUSHED);
        }
        else if (x == 35 && z == 38)
        {
            fdScriptSetFlag(FLAG_LOW_EAST_PILLAR_B_PUSHED);
        }
    }
    return scMagmaRockEndScript();
}

// The overlay's import stub that sets up a field Psynergy's caster and target.
void        slImportFieldPsynergySetupActorPair(Sint32 owner, Uint16 value);

// Plays Burst from the leader at an actor, outside the cue table: the explosion
// a statue's fireball makes where it lands.
static void scMagmaRockPlayBurst(Uint16 value)
{
    MAIN_ROUTINE_STATE *party;

    fdPsynergyLoadResources(ABILITY_BURST, 1);
    party = &MainRoutineStateWork;
    slImportFieldPsynergySetupActorPair(party->leaderActorId, value);
    fdPsynergyRunHandler(1);
    fdBattleEffectStopMainActor();
    fdPsynergyEnd();
}

extern Sint32 MagmaRockFlameEmberScript[];

// A statue's update when the fireball of its pair reaches it: it throws embers
// and blinks red, faster and faster, flashes white, and after 144 ticks spits
// the fireball back.
static void   scMagmaRockThrowEmbers(ACTOR *actor)
{
    ACTOR  *linked = &actor->watchedActor->actor;
    Sint16 *timer  = &actor->timer;

    if (*timer < 50)
    {
        Uint32 phase = TickCount & 3;

        if (phase == 0)
        {
            EFFECT_OPTIONS options;
            Sint32         dx;
            Sint32         dy;

            options.type     = SPRITE_FLAME_PUFF;
            options.priority = 1;
            options.script   = MagmaRockFlameEmberScript;
            dx               = (slRandom() & 15) - 8;
            dy               = slRandom() & 31;
            scFieldEffectSpawn(actor->x.fixed + toFIXED(dx),
                               actor->y.fixed + toFIXED(dy) - toFIXED(8),
                               actor->z.fixed,
                               0,
                               phase,
                               phase,
                               EFFECT_USE_SCRIPT | EFFECT_USE_TYPE
                                   | EFFECT_USE_PRIORITY | 1,
                               &options);
        }
        if (TickCount & 4)
            scFieldActorSetSpriteColor(actor, SPRITE_COLOR_RED_TINT);
        else
            scFieldActorSetSpriteColor(actor, SPRITE_COLOR_NORMAL);
    }
    else if (*timer < 100)
    {
        if (TickCount & 4)
            scFieldActorSetSpriteColor(actor, SPRITE_COLOR_RED_TINT);
        else
            scFieldActorSetSpriteColor(actor, SPRITE_COLOR_NORMAL);
    }
    else if (*timer < 140)
    {
        if (TickCount & 2)
            scFieldActorSetSpriteColor(actor, SPRITE_COLOR_RED_TINT);
        else
            scFieldActorSetSpriteColor(actor, SPRITE_COLOR_NORMAL);
    }
    else if (*timer < 144)
    {
        scFieldActorSetSpriteColor(actor, SPRITE_COLOR_WHITE);
    }
    else
    {
        scFieldActorSetSpriteColor(actor, SPRITE_COLOR_NORMAL);
        actor->update   = NULL;
        linked->x.fixed = actor->x.fixed;
        linked->y.fixed = actor->y.fixed;
        linked->z.fixed = actor->z.fixed;
        linked->update  = scMagmaRockMoveFireball;
    }
    (*timer)++;
}

void        fdActorPlaySoundInView(ACTOR *actor, Sint32 value);

// The update of a fireball or a statue's fire: every fourth tick it leaves an
// ember near it, drifting a little north or south, and every sixteenth it
// whooshes, unless one has just knocked Felix down.
static void scMagmaRockLeaveEmbers(ACTOR *actor)
{
    Uint32 tick = TickCount;

    if ((tick & 3) == 0)
    {
        EFFECT_OPTIONS options;
        Sint32         dz;
        Sint32         velocityZ;
        FIXED          z;

        options.type     = SPRITE_FLAME_PUFF;
        options.priority = 2;
        options.script   = MagmaRockEmberScript;
        if ((tick & 15) == 0 && !fdScriptGetFlag(FLAG_LEADER_KNOCKED_DOWN))
            fdActorPlaySoundInView(actor, SE_WHOOSH);
        dz        = ((slRandom() & 15) - 8) * (toFIXED(1) / 2);
        velocityZ = ((slRandom() & 31) - 16) * (toFIXED(1) / 16);
        z         = actor->z.fixed;
        scFieldEffectSpawn(actor->x.fixed,
                           actor->y.fixed,
                           z + dz,
                           0,
                           0,
                           velocityZ,
                           EFFECT_USE_SCRIPT | EFFECT_USE_TYPE
                               | EFFECT_USE_PRIORITY | 1,
                           &options);
    }
}

// A fireball's update: it flies toward the other statue of its pair leaving
// embers; running into Felix raises CUE_FIREBALL_HITS_LEADER and takes it away,
// and reaching the statue hands it over (scMagmaRockThrowEmbers).
static void scMagmaRockMoveFireball(ACTOR *actor)
{
    FIXED  step;
    ACTOR *partner;
    ACTOR *leader;

    step            = slCos(actor->facing);
    partner         = fdActorGet(actor->fireballPairFirst + actor->rollSide);
    leader          = fdActorGet(MainRoutineStateWork.leaderActorId);
    actor->x.fixed += step * 2;
    scMagmaRockLeaveEmbers(actor);
    if (leader->x.fixed - toFIXED(8) < actor->x.fixed + toFIXED(6)
        && actor->x.fixed - toFIXED(6) < leader->x.fixed + toFIXED(8)
        && leader->z.fixed - toFIXED(8) < actor->z.fixed + toFIXED(6)
        && actor->z.fixed - toFIXED(6) < leader->z.fixed + toFIXED(8)
        && leader->y.fixed < actor->y.fixed + toFIXED(8)
        && actor->y.fixed - toFIXED(8) < leader->y.fixed + toFIXED(15))
    {
        FieldStateWork->raisedCue = CUE_FIREBALL_HITS_LEADER;
        actor->update             = NULL;
        actor->x.fixed            = 0;
        actor->y.fixed            = 0;
        actor->z.fixed            = 0;
    }
    if (scPosFlatDistance(&actor->x.fixed, &partner->x.fixed) <= 8
        && FIELD_METATILE(actor->y.fixed) == FIELD_METATILE(partner->y.fixed))
    {
        actor->x.fixed         = 0;
        actor->update          = NULL;
        // It turns back, every other time a sixteenth of a turn off the line,
        // so it rolls a little slower one way than the other.
        actor->facing         ^= FACING_WEST | TRIG_TURN / 16;
        actor->y.fixed         = 0;
        actor->z.fixed         = 0;
        actor->rollSide       ^= 1;
        partner->timer         = 0;
        partner->update        = (void *)scMagmaRockThrowEmbers;
        partner->watchedActor  = (FIELD_OBJECT *)actor;
    }
}

// Unless the party keeps its place: sets a fireball on one statue of the pair
// whose first statue is `first` (`side` 0 that one, 1 the other), facing the
// other, and starts it flying.
static void scMagmaRockPlaceFireball(Uint16 id, Sint16 first, Sint16 side)
{
    ACTOR  *actor = fdActorGet(id);
    ACTOR  *firstStatue;
    ACTOR  *secondStatue;
    Uint16  firstId;
    Uint16  startSide;
    Sint32  startId;
    Sint32  secondId;
    Uint8  *flags;
    Uint8   rollSide;
    Sint16 *pairFirst;

    if (fdScriptGetFlag(FLAG_KEEP_PARTY_POSITION))
        return;
    firstId        = first;
    startSide      = side;
    startId        = firstId + startSide;
    actor->x.fixed = fdActorGet(startId)->x.fixed;
    actor->y.fixed = fdActorGet(startId)->y.fixed;
    actor->z.fixed = fdActorGet(startId)->z.fixed;
    scSetActorSpritePriority(actor, 2);
    pairFirst       = &actor->fireballPairFirst;
    *pairFirst      = first;
    rollSide        = side ^ 1;
    actor->rollSide = rollSide;
    actor->update   = (void *)scMagmaRockMoveFireball;
    secondId        = firstId + 1;
    flags           = &actor->motionFlags;
    if (startSide != 0)
    {
        firstStatue  = fdActorGet(firstId);
        secondStatue = fdActorGet(secondId);
        if (firstStatue->x.fixed < secondStatue->x.fixed)
            actor->facing = FACING_WEST;
        else
            actor->facing = FACING_EAST;
    }
    else
    {
        firstStatue  = fdActorGet(firstId);
        secondStatue = fdActorGet(secondId);
        if (firstStatue->x.fixed > secondStatue->x.fixed)
            actor->facing = FACING_WEST;
        else
            actor->facing = FACING_EAST;
    }
    *flags = 0;
}

#include "shared/statue_flash_under_burst.c"

// The update of a statue Burst has woken, counting down from 1,024 while no
// menu, Psynergy or item is in use: it blinks red quickly, then slowly from
// 528, and from 400 it burns (scMagmaRockBurnStatue).
static void scMagmaRockWarnStatue(ACTOR *actor)
{
    FIELD_STATE *state = RamHeapSlots->fieldState;

    if (actor->timer > 528)
    {
        if (actor->timer & 2)
            scFieldActorSetSpriteColor(actor, SPRITE_COLOR_RED_TINT);
        else
            scFieldActorSetSpriteColor(actor, SPRITE_COLOR_NORMAL);
    }
    else if (actor->timer > 400)
    {
        if (actor->timer & 16)
            scFieldActorSetSpriteColor(actor, SPRITE_COLOR_RED_TINT);
        else
            scFieldActorSetSpriteColor(actor, SPRITE_COLOR_NORMAL);
    }
    else
    {
        actor->update = scMagmaRockBurnStatue;
        actor->timer  = 1;
    }
    if (state->psynergy == 0 && state->fieldMenu == 0 && state->pauseMenu == 0
        && state->item == 0 && state->transitionActive != 0)
        actor->timer--;
}

#include "shared/statue_find_under_burst.c"

// Looks up the metatile at (x, z) in an (actor, metatile, value) table ended by
// ACTOR_LIST_END and returns the value of its row.
static Sint32 scMagmaRockLookUpMetatileStatue(Sint32 x, Sint32 z, Uint16 *table)
{
    Sint32 result = 0;
    Sint32 code   = scMapMetatileGetAttributes(MAPGRID_LAYER_GROUND,
                                             FIELD_METATILE(x),
                                             FIELD_METATILE(z))
               >> 8;

    while (*table != ACTOR_LIST_END)
    {
        table++;
        if (code == *table)
        {
            result = table[1];
            break;
        }
        table++;
        result = *table++;
    }
    return result;
}

// Felix casts Burst at one of the yellow statues, and it glows red while the
// explosions go off round it, blinking faster at the last blast. The game finds
// the statue by its metatile in the room's table (scStatueFindUnderBurst) and
// blinks it (scStatueFlashUnderBurst), every fourth tick while the explosions
// shake the ground (BURST_STAGE_SMALL_BLAST) and every other one at the last
// blast (BURST_STAGE_GREAT_BLAST). The statue then fires
// (scMagmaRockFireStatue) or lights (scMagmaRockIgniteStatue).
static void scMagmaRockTargetStatue(Sint32 stage)
{
    FIELD_EFFECT_STATE *state = RamHeapSlots->fieldEffectState;
    Sint16             *table = MagmaRockEntranceStatues;
    MAIN_ROUTINE_STATE *party = &MainRoutineStateWork;

    if (party->next == SCENE_MAGMA_ROCK_CLIFF)
    {
        if (party->entrance <= CLIFF_HIGH_WEST_LAST_ENTRANCE)
            table = MagmaRockCliffHighWestStatues;
        else if (party->entrance <= CLIFF_HIGH_EAST_LAST_ENTRANCE)
            table = MagmaRockCliffHighEastStatues;
        else if (party->entrance <= CLIFF_LOW_WEST_LAST_ENTRANCE)
            table = MagmaRockCliffLowWestStatues;
        else
            table = MagmaRockCliffLowEastStatues;
    }
    else if (party->next == SCENE_MAGMA_ROCK_SUMMIT)
    {
        table = MagmaRockSummitStatues;
    }
    if (stage == BURST_STAGE_SMALL_BLAST)
    {
        ACTOR *target;

        scStatueFindUnderBurst(table);
        target            = state->target;
        target->flashMask = 4;
        target->update    = (OBJECT_UPDATE)scStatueFlashUnderBurst;
    }
    if (stage == BURST_STAGE_GREAT_BLAST)
    {
        ACTOR *target;

        scStatueFindUnderBurst(table);
        target            = state->target;
        target->flashMask = 2;
        target->update    = (OBJECT_UPDATE)scStatueFlashUnderBurst;
    }
}

// An ember's update: it moves by its velocity, kept in bounce, gravity and
// sceneWord, and slows by an eighth.
static void scMagmaRockDriftAndSlow(ACTOR *actor)
{
    actor->x.fixed   += actor->bounce;
    actor->y.fixed   += actor->gravity;
    actor->z.fixed   += actor->sceneWord;
    actor->bounce    -= actor->bounce >> 3;
    actor->gravity   -= actor->gravity >> 3;
    actor->sceneWord -= actor->sceneWord >> 3;
}

Sint32        scPosFlatDistance(FIXED *a, FIXED *b);
Sint32        scMagmaRockEndScript(void);

// A statue's fireball flies straight ahead, the camera following it, until it
// meets the edge of its ledge, a striped stone pillar or anything else standing
// in its way: at the edge or a stone pillar it bursts into embers, and on
// anything else it explodes as Burst does (scMagmaRockPlayBurst). Then the
// camera goes back to Felix.
static Sint32 scMagmaRockFireFromStatue(ACTOR *source)
{
    FIXED          position[3];
    EFFECT_OPTIONS options;
    ACTOR         *actor;
    ACTOR         *other;
    Sint32         step;
    Sint32         parity;
    Sint32         i;
    Sint32         attributes;

    {
        FIXED x = source->x.fixed;
        FIXED y = source->y.fixed;
        FIXED z = source->z.fixed;

        actor   = scFieldActorCreate(SPRITE_FLAME_PUFF, x, y, z);
    }
    step               = slCos(source->facing) << 1;
    actor->motionFlags = 0;
    fdActorSelectAnimation(actor, 1);
    fdActorSetSpriteFlags(actor, 0);
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    position[0] = actor->x.fixed;
    position[1] = actor->y.fixed;
    position[2] = actor->z.fixed;
    for (;;)
    {
        position[0] += step;
        attributes   = scMapMetatileGetAttributes(
                         MAPGRID_LAYER_OVERHEAD,
                         FIELD_METATILE(position[0]),
                         FIELD_METATILE(position[2] - position[1]))
                  >> 8;
        if (attributes == METATILE_BEHAVIOR_MAGMA_ROCK_FIRE_EDGE
            || attributes == METATILE_BEHAVIOR_MAGMA_ROCK_LAVA_FALL)
            goto stop;
        for (i = ACTOR_FIRST_PLACED; i != FIELD_TREASURE_ACTOR; i++)
        {
            other = FieldStateWork->actors[i];
            if (other->script == NULL)
                continue;
            if (FIELD_METATILE(source->x.fixed)
                    == FIELD_METATILE(other->x.fixed)
                && FIELD_METATILE(source->y.fixed)
                       == FIELD_METATILE(other->y.fixed)
                && FIELD_METATILE(source->z.fixed)
                       == FIELD_METATILE(other->z.fixed))
                continue;
            if (scPosFlatDistance(&other->x.fixed, position) > 8)
                continue;
            if (FIELD_METATILE(other->y.fixed) != FIELD_METATILE(position[1]))
                continue;
            if (((SPR *)other->sprite)->entries[0]->animationId
                == SPRITE_STONE_PILLAR)
                goto stop;
            goto hit;
        }
    }

stop:
    actor->acceleration = toFIXED(2);
    actor->speedLimit   = toFIXED(2);
    actor->update       = scMagmaRockLeaveEmbers;
    scFieldActorSetMoveTargetFX(actor, position[0], position[1], position[2]);
    fdCameraSetSpeed(2);
    fdCameraMoveToFX(position[0], position[1], position[2], 1);
    scFieldActorWaitForMove(actor);
    actor->update = NULL;
    fdActorRelease(actor);
    for (i = 0; i != 16; i++)
    {
        parity = TickCount & 1;

        if (parity == 0)
        {
            Sint32 randomX;
            Sint32 randomY;

            // Each ember flies off at up to 2 pixels a tick across and up or
            // down.
            options.type     = SPRITE_FLAME_PUFF;
            options.priority = 1;
            options.update = (void (*)(FIELD_OBJECT *))scMagmaRockDriftAndSlow;
            options.script = MagmaRockEmberScript;
            randomX        = slRandom() & 31;
            randomY        = slRandom() & 31;
            scFieldEffectSpawn(position[0],
                               position[1],
                               position[2],
                               (randomX - 16) << 13,
                               (randomY - 16) << 13,
                               parity,
                               EFFECT_USE_UPDATE | EFFECT_USE_SCRIPT
                                   | EFFECT_USE_TYPE | EFFECT_USE_PRIORITY,
                               &options);
        }
        slSynch(1);
    }
    slSynch(24);
    scScriptCameraFollowActor(MainRoutineStateWork.leaderActorId, 1);
    fdCameraWaitForArrival();
    slSynch(10);
    return scMagmaRockEndScript();

hit:
    actor->acceleration = toFIXED(2);
    actor->speedLimit   = toFIXED(2);
    actor->update       = scMagmaRockLeaveEmbers;
    scFieldActorSetMoveTargetFX(actor, position[0], position[1], position[2]);
    fdCameraSetSpeed(2);
    fdCameraMoveToFX(position[0], position[1], position[2], 1);
    scFieldActorWaitForMove(actor);
    actor->update = NULL;
    fdActorRelease(actor);
    fdScriptSetFlag(FLAG_FIRE_BURST_PLAYING);
    scMagmaRockPlayBurst(i);
    fdScriptClearFlag(FLAG_FIRE_BURST_PLAYING);
    scScriptCameraFollowActor(MainRoutineStateWork.leaderActorId, 1);
    fdCameraWaitForArrival();
    slSynch(10);
    return scMagmaRockEndScript();
}

// After Felix's Burst, the yellow statue he cast it at flashes white and spits
// a fireball straight ahead: on the entrance's statues' ledge and the high west
// level at the cracked pillar beyond it, which the fireball's blast breaks, and
// on the top at the great fire. The fireball's flight is
// scMagmaRockFireFromStatue's. On the low east level both statues face west:
// the upper one's fireball meets the cracked pillar at metatile (42, 39), and
// the lower one's, from metatile (52, 40), the level's second cracked pillar,
// at (760, 648) on the same level (the placement table's seventh actor), and
// explodes on it as Burst does.
static void scMagmaRockFireStatue(void)
{
    FIELD_EFFECT_STATE *state = RamHeapSlots->fieldEffectState;
    ACTOR              *actor;

    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    scFieldScriptWait(10);
    actor         = state->target;
    actor->update = NULL;
    scFieldActorSetSpriteColor(actor, SPRITE_COLOR_WHITE);
    scFieldScriptWait(3);
    scFieldActorSetSpriteColor(state->target, SPRITE_COLOR_NORMAL);
    scFieldScriptWait(1);
    scMagmaRockFireFromStatue(state->target);
    scMagmaRockEndScript();
}

// After Felix's Burst, a yellow statue with a grey cap blinks red for about ten
// seconds, faster at first; then fire bursts from it and its cap rides up on a
// column of flame for about five seconds, carrying Felix up to the ledge above
// if he is standing on it, before it sinks again. The game only starts the
// statue's countdown (scMagmaRockWarnStatue, then scMagmaRockBurnStatue).
static void scMagmaRockIgniteStatue(void)
{
    FIELD_EFFECT_STATE *state = RamHeapSlots->fieldEffectState;
    ACTOR              *actor;

    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    actor         = state->target;
    actor->timer  = 1024;
    actor->update = scMagmaRockWarnStatue;
    scMagmaRockEndScript();
}

// Burst goes off at a cracked pillar: rocks fly up round it, one a tick while
// the explosions shake the ground and eight at the last blast, the pillar
// crumbles to a stump at PILLAR_CRUMBLE_TICK, and the last blast takes it away.
// It runs for Felix's own Burst at the pillar, and for the blast of a statue's
// fireball that lands on it, as on the cliff's high west level, where the
// statue on metatile (16, 34) breaks the cracked pillar on (22, 34) this way
// and sets no flag for it.
static void scMagmaRockBurstCrackedPillar(Sint32 stage, Sint32 tick)
{
    FIELD_EFFECT_STATE *state = RamHeapSlots->fieldEffectState;

    if (tick == 0)
        scMagmaRockStartFallingRocks();
    if (stage == BURST_STAGE_SMALL_BLAST)
    {
        ACTOR *actor = state->target;

        scMagmaRockDropRocks(
            actor->x.fixed, actor->y.fixed + toFIXED(15), actor->z.fixed, 1);
    }
    if (stage == BURST_STAGE_GREAT_BLAST)
    {
        ACTOR *actor = state->target;
        ACTOR *target;

        scMagmaRockDropRocks(
            actor->x.fixed, actor->y.fixed + toFIXED(15), actor->z.fixed, 8);
        target = state->target;
        SET_ACTOR_POSITION(target, 0, 0, 0);
    }
    if (tick == PSYNERGY_SCRIPT_LAST_TICK)
        scRockEndFalling();
    if (tick == PILLAR_CRUMBLE_TICK)
        fdActorSelectAnimation(state->target, 3);
}

// The update of one of the four parts of a statue's flame column
// (scMagmaRockBurnStatue): it rises and sinks with the statue's burning, and is
// released once sunk.
static void scMagmaRockRaiseFlamePart(ACTOR *part)
{
    ACTOR *owner = &part->watchedActor->actor;

    if (owner->timer > FLAME_RISE_TICK
        && owner->timer < part->flameLevel * 2 + FLAME_RISE_TICK + 1)
    {
        part->y.fixed = owner->y.fixed + toFIXED(32);
        part->y.fixed +=
            owner->timer * FLAME_SPEED - FLAME_RISE_TICK * FLAME_SPEED;
    }
    else if (part->flameLevel * 2 + FLAME_RISE_TICK + 1 < owner->timer
             && owner->timer < FLAME_SINK_TICK)
    {
        part->y.fixed = owner->y.fixed + part->flameLevel * FLAME_LEVEL_HEIGHT
                      + toFIXED(32);
    }
    else if (owner->timer > FLAME_SINK_TICK
             && owner->timer < part->flameLevel * 2 + FLAME_SINK_TICK + 1)
    {
        part->y.fixed = owner->y.fixed + part->flameLevel * FLAME_LEVEL_HEIGHT
                      + toFIXED(32);
        part->y.fixed -=
            owner->timer * FLAME_SPEED - FLAME_SINK_TICK * FLAME_SPEED;
    }
    else if (part->flameLevel * 2 + FLAME_SINK_TICK + 1 < owner->timer)
    {
        fdActorRelease(part);
    }
}

// The update of a statue's cap on top of its flame column: it rises and sinks
// with the column, a tick ahead, throws a flame puff every eighth tick, and
// raises the statue's metatile with it, so that the leader on the cap rides up.
static void scMagmaRockRaiseFlameTop(FIELD_OBJECT *object)
{
    ACTOR         *watched = (ACTOR *)object->effect.countdown;
    EFFECT_OPTIONS options;
    Sint32         step;
    Sint32         mask;

    if (watched->timer >= FLAME_RISE_TICK
        && watched->timer <= FLAME_RISE_TICK + 7)
    {
        object->effect.y = watched->y.fixed + toFIXED(24);
        object->effect.y = object->effect.y + watched->timer * FLAME_SPEED
                         - (FLAME_RISE_TICK - 1) * FLAME_SPEED;
    }
    else
    {
        if (watched->timer >= 9 && watched->timer < FLAME_SINK_TICK)
        {
            object->effect.y = watched->y.fixed
                             + object->effect.sceneCount * FLAME_LEVEL_HEIGHT
                             + toFIXED(24);
        }
        else if (watched->timer > FLAME_SINK_TICK
                 && watched->timer
                        < object->effect.sceneCount * 2 + FLAME_SINK_TICK + 1)
        {
            object->effect.y = watched->y.fixed
                             + object->effect.sceneCount * FLAME_LEVEL_HEIGHT
                             + toFIXED(24);
            object->effect.y -=
                watched->timer * FLAME_SPEED - FLAME_SINK_TICK * FLAME_SPEED;
        }
        else if (object->effect.sceneCount * 2 + FLAME_SINK_TICK + 1
                 < watched->timer)
        {
            object->effect.y      = object->actor.groundHeight;
            object->effect.update = 0;
        }
    }

    mask = 7;
    step = TickCount & mask;
    if (step == 0)
    {
        options.type     = SPRITE_FLAME_PUFF;
        options.palette  = SPRITE_COLOR_RED_TINT;
        options.priority = 2;
        options.update   = (void (*)(FIELD_OBJECT *))scMagmaRockDriftAndSlow;
        options.script   = MagmaRockEmberScript;
        scFieldEffectSpawn(object->effect.x + toFIXED(1),
                           object->effect.y - toFIXED(4),
                           object->effect.z,
                           ((slRandom() & mask) - 3) << 14,
                           -toFIXED(2),
                           step,
                           EFFECT_USE_UPDATE | EFFECT_USE_SCRIPT
                               | EFFECT_USE_TYPE | EFFECT_USE_PRIORITY
                               | EFFECT_USE_PALETTE,
                           &options);
    }
    scMagmaRockInsideSetMetatileShape(watched->layer,
                                      FIELD_METATILE(watched->x.fixed),
                                      FIELD_METATILE(watched->z.fixed),
                                      METATILE_HEIGHT_STEPS(object->effect.y)
                                          + 1);
}

void        fdActorPlaySoundInView(ACTOR *actor, Sint32 a);

// A statue's update once it burns: embers first, then at tick 33 its flame
// column of four parts rises, and the cap on its top with it
// (scMagmaRockRaiseFlameTop).
static void scMagmaRockBurnStatue(ACTOR *actor)
{
    FIELD_STATE *state = RamHeapSlots->fieldState;
    Sint32       type  = SPRITE_STEAM_VENT;

    if ((TickCount & 15) == 0)
        fdActorPlaySoundInView(actor, SE_WHOOSH);
    scFieldActorSetSpriteColor(actor, SPRITE_COLOR_RED_TINT);
    if (actor->timer <= 31)
    {
        Uint32 phase = TickCount & 3;

        if (phase == 0)
        {
            EFFECT_OPTIONS options;
            Sint32         randomX;
            Sint32         randomZ;

            options.type     = SPRITE_FLAME_PUFF;
            options.palette  = SPRITE_COLOR_RED_TINT;
            options.priority = 2;
            options.update = (void (*)(FIELD_OBJECT *))scMagmaRockDriftAndSlow;
            options.script = MagmaRockEmberScript;
            // Each ember flies off at up to 2 pixels a tick across the ground.
            randomX        = slRandom() & 15;
            randomZ        = slRandom() & 15;
            scFieldEffectSpawn(actor->x.fixed + toFIXED(1),
                               actor->y.fixed + toFIXED(24),
                               actor->z.fixed,
                               (randomX - 8) << 14,
                               0,
                               (randomZ - 8) << 14,
                               EFFECT_USE_UPDATE | EFFECT_USE_SCRIPT
                                   | EFFECT_USE_TYPE | EFFECT_USE_PRIORITY
                                   | EFFECT_USE_PALETTE,
                               &options);
        }
    }
    else if (actor->timer == 33)
    {
        ACTOR *parts[4];
        ACTOR *cap;
        Sint32 id;
        Sint32 i;

        fdActorPlaySoundInView(actor, SE_CLATTER);
        parts[0] = (scFieldActorCreate(type,
                                       actor->x.fixed + toFIXED(1),
                                       actor->y.fixed + toFIXED(32),
                                       actor->z.fixed));
        for (i = 1; i != 4; i++)
        {
            SPR   *first = parts[0]->sprite;
            ACTOR *part  = (scFieldActorCreate(type, 0, 0, 0));
            SPR   *sprite;

            parts[i]                 = part;
            sprite                   = part->sprite;
            sprite->slot             = first->slot;
            sprite->retainCacheEntry = 1;
            part->x.fixed            = parts[0]->x.fixed;
            part->y.fixed            = parts[0]->y.fixed;
            part->z.fixed            = parts[0]->z.fixed;
            part->motionFlags        = 0;
            fdActorSetSpriteFlags(part, 0);
            fdActorSelectAnimation(parts[i], 3);
            {
                ACTOR *flame        = parts[i];

                flame->flameLevel   = 3 - i;
                flame->watchedActor = (FIELD_OBJECT *)actor;
                flame->update       = scMagmaRockRaiseFlamePart;
                scFieldActorSetSpriteColor(flame, SPRITE_COLOR_BGR);
            }
        }
        {
            ACTOR *part       = parts[0];

            part->motionFlags = 0;
            fdActorSetSpriteFlags(part, 0);
            fdActorSelectAnimation(parts[0], 3);
            scSetActorSpritePriority(parts[0], 3);
            {
                ACTOR *flame        = parts[0];

                flame->flameLevel   = 3;
                flame->watchedActor = (FIELD_OBJECT *)actor;
                flame->update       = scMagmaRockRaiseFlamePart;
                scFieldActorSetSpriteColor(flame, SPRITE_COLOR_BGR);
            }
        }
        id = 0;
        if (MainRoutineStateWork.next == SCENE_MAGMA_ROCK_ENTRANCE)
        {
            id = scMagmaRockLookUpMetatileStatue(
                actor->x.fixed, actor->z.fixed, MagmaRockEntranceStatues);
        }
        else if (MainRoutineStateWork.next == SCENE_MAGMA_ROCK_CLIFF)
        {
            Sint16 entrance = MainRoutineStateWork.entrance;
            FIXED  x        = actor->x.fixed;
            FIXED  z        = actor->z.fixed;

            if (entrance <= CLIFF_HIGH_WEST_LAST_ENTRANCE)
                id = scMagmaRockLookUpMetatileStatue(
                    x, z, MagmaRockCliffHighWestStatues);
            else if (entrance <= CLIFF_HIGH_EAST_LAST_ENTRANCE)
                id = scMagmaRockLookUpMetatileStatue(
                    x, z, MagmaRockCliffHighEastStatues);
            else if (entrance <= CLIFF_LOW_WEST_LAST_ENTRANCE)
                id = scMagmaRockLookUpMetatileStatue(
                    x, z, MagmaRockCliffLowWestStatues);
            else
                id = scMagmaRockLookUpMetatileStatue(
                    x, z, MagmaRockCliffLowEastStatues);
        }
        cap               = fdActorGet(id);
        cap->flameLevel   = 4;
        cap->watchedActor = (FIELD_OBJECT *)actor;
        cap->update       = scMagmaRockRaiseFlameTop;
        actor->timer++;
    }
    else if (actor->timer > 364)
    {
        scFieldActorSetSpriteColor(actor, SPRITE_COLOR_NORMAL);
        actor->update = NULL;
    }
    if (state->psynergy == 0 && state->fieldMenu == 0 && state->pauseMenu == 0
        && state->item == 0 && (Uint16)state->transitionActive != 0)
        actor->timer++;
}

// Burst at a cracked pillar at the entrance or on the cliff: the pillar breaks
// (scMagmaRockBurstCrackedPillar) and its flag keeps it gone until the party
// leaves.
#define DEFINE_BURST_ENTRANCE_OR_CLIFF_PILLAR(                                 \
    name, entrancePillar, cliffPillar, flag)                                   \
    static void name(Sint32 stage, Sint32 tick)                                \
    {                                                                          \
        FIELD_EFFECT_STATE *state = RamHeapSlots->fieldEffectState;            \
        MAIN_ROUTINE_STATE *party = &MainRoutineStateWork;                     \
        {                                                                      \
            Sint32 scene = party->next;                                        \
            if (scene == SCENE_MAGMA_ROCK_ENTRANCE)                            \
                state->target = fdActorGet(entrancePillar);                    \
            else if (scene == SCENE_MAGMA_ROCK_CLIFF)                          \
                state->target = fdActorGet(cliffPillar);                       \
            scMagmaRockBurstCrackedPillar(stage, tick);                        \
        }                                                                      \
        fdScriptSetFlag(flag);                                                 \
    }

// Burst breaks the north-west one of the four cracked pillars in front of the
// entrance's cave mouth (metatile (15, 31)), or the cracked pillar on the
// cliff's high west level (metatile (22, 34)). Either sets
// FLAG_CRACKED_PILLAR_A_BURST. The high west statue's fireball breaks that
// pillar through the statue's own rows instead (scMagmaRockBurstCrackedPillar),
// not this.
DEFINE_BURST_ENTRANCE_OR_CLIFF_PILLAR(MagmaRockBurstCrackedPillarA,
                                      ACTOR_CRACKED_PILLAR_A,
                                      ACTOR_HIGH_WEST_CRACKED_PILLAR_A,
                                      FLAG_CRACKED_PILLAR_A_BURST)

// Burst breaks the north-east one of the four cracked pillars in front of the
// entrance's cave mouth (metatile (17, 31)), or the cracked pillar on the
// cliff's low east level (metatile (42, 39)) as its statue's fireball lands on
// it. Either sets FLAG_CRACKED_PILLAR_B_BURST.
DEFINE_BURST_ENTRANCE_OR_CLIFF_PILLAR(MagmaRockBurstCrackedPillarB,
                                      ACTOR_CRACKED_PILLAR_B,
                                      ACTOR_LOW_EAST_CRACKED_PILLAR,
                                      FLAG_CRACKED_PILLAR_B_BURST)

// Defines what Burst does to a cracked pillar: it breaks the pillar actor
// (scMagmaRockBurstCrackedPillar) and sets its flag.
#define DEFINE_BURST_CRACKED_PILLAR(name, pillar, flag)                        \
    static void name(Sint32 stage, Sint32 tick)                                \
    {                                                                          \
        FIELD_EFFECT_STATE *state = RamHeapSlots->fieldEffectState;            \
        state->target             = fdActorGet(pillar);                        \
        scMagmaRockBurstCrackedPillar(stage, tick);                            \
        fdScriptSetFlag(flag);                                                 \
    }

// Burst breaks the south-west one of the four cracked pillars in front of the
// entrance's cave mouth (metatile (14, 34)). It sets
// FLAG_CRACKED_PILLAR_C_BURST.
DEFINE_BURST_CRACKED_PILLAR(MagmaRockBurstCrackedPillarC,
                            ACTOR_CRACKED_PILLAR_C,
                            FLAG_CRACKED_PILLAR_C_BURST)

// Burst breaks the south-east one of the four cracked pillars in front of the
// entrance's cave mouth (metatile (18, 34)). It sets
// FLAG_CRACKED_PILLAR_D_BURST.
DEFINE_BURST_CRACKED_PILLAR(MagmaRockBurstCrackedPillarD,
                            ACTOR_CRACKED_PILLAR_D,
                            FLAG_CRACKED_PILLAR_D_BURST)

// The fireball of the statue at the east end of the entrance's upper ledge
// lands on the cracked pillar west of it (metatile (20, 25)), and the blast
// breaks the pillar, opening the climb up to the ledge where it stood. It sets
// FLAG_CRACKED_PILLAR_E_BURST.
DEFINE_BURST_CRACKED_PILLAR(MagmaRockBurstCrackedPillarE,
                            ACTOR_CRACKED_PILLAR_E,
                            FLAG_CRACKED_PILLAR_E_BURST)

// Nothing visible happens when Felix, come out of the Ember Stone's room
// (MAGMA_ROCK_ENTRANCE_MAGMA_ROCK_INSIDE_EMBER_STONE), takes his first
// step of his own in the cave mouth above the entrance's cracked pillars
// (metatile (16, 28)). He arrives standing in the mouth facing out, and the
// game's placing him there only sets FLAG_CAVE_DOOR_USED
// (scMagmaRockEnterCave), so he is not sent straight back in; this step clears
// it, so that walking north into the cave takes him back inside from then on.
static void scMagmaRockResetCaveDoor(void)
{
    MAIN_ROUTINE_STATE *party = &MainRoutineStateWork;

    if (party->movementMode != LEADER_MOVEMENT_KEYS)
        fdScriptClearFlag(FLAG_CAVE_DOOR_USED);
}

// Felix walks north into the dark cave mouth above the entrance's cracked
// pillars (metatile (16, 28)) and goes inside Magma Rock, to the room of the
// Ember Stone. The game walks him a step further in, plays the exit sound and
// leaves; when the game rather than the player moved him onto the metatile, it
// only sets FLAG_CAVE_DOOR_USED.
static void scMagmaRockEnterCave(void)
{
    MAIN_ROUTINE_STATE *party = &MainRoutineStateWork;

    if (party->movementMode != LEADER_MOVEMENT_KEYS)
    {
        fdScriptStart();
        scFieldScriptEndLastingPsynergy(0);
        fdActorGet(party->leaderActorId)->motionFlags = 0;
        fdActorWalkTo(party->leaderActorId, 264, 440);
        scFieldScriptWait(5);
        fdScriptPlaySound(SE_MAP_EXIT);
        scFieldScriptSetExitRequest(
            MAGMA_ROCK_ENTRANCE_MAGMA_ROCK_INSIDE_EMBER_STONE);
        scMagmaRockEndScript();
    }
    fdScriptSetFlag(FLAG_CAVE_DOOR_USED);
}

// Nothing visible happens as Felix begins to cast Burst at one of the yellow
// statues; the game settles whatever the field engine has pending before the
// statue's own scripts run (scMagmaRockTargetStatue).
static void scMagmaRockResolveBeforeBurst(void)
{
    fdScriptEndLastingPsynergy(0);
}

// Felix comes down on one of the two dark pillars on the cliff's high west
// level (metatiles (15,
// 29) and (17, 29)) without hopping straight on: the first time it cracks with
//     a flash and a puff
// of dust, the second time it crumbles under him and he drops with it to the
// ground below (scMagmaRockStepOnCrumblingPillar).
static void scMagmaRockCheckCrumblingPillars(void)
{
    scMagmaRockStepOnCrumblingPillar(MagmaRockCrumblingPillars);
}

// Nothing visible happens when Felix steps onto the metatile just behind the
// yellow statue on the cliff's high west level (metatile (15, 34)); from then
// on Burst cast at the statue wakes it, so that it spits a fireball east at the
// cracked pillar. The game makes the statue's metatile answer Burst as a statue
// that spits fire, and sets FLAG_HIGH_WEST_STATUE_READY.
static void scMagmaRockReadyHighWestStatue(void)
{
    fdSetMetatileBehaviorAt(MAPGRID_LAYER_GROUND,
                            toFIXED(264),
                            toFIXED(552),
                            METATILE_BEHAVIOR_MAGMA_ROCK_FIRING_STATUE);
    fdScriptSetFlag(FLAG_HIGH_WEST_STATUE_READY);
}

// Nothing visible happens when Felix steps a metatile further west from behind
// the high west level's yellow statue (metatile (14, 34)); Burst no longer
// wakes the statue until he steps back behind it. The game makes the statue's
// metatile plain ground again and clears FLAG_HIGH_WEST_STATUE_READY.
static void scMagmaRockResetHighWestStatue(void)
{
    fdSetMetatileBehaviorAt(MAPGRID_LAYER_GROUND,
                            toFIXED(264),
                            toFIXED(552),
                            METATILE_BEHAVIOR_NORMAL);
    fdScriptClearFlag(FLAG_HIGH_WEST_STATUE_READY);
}

// A fireball flying between a pair of yellow statues on the cliff's high east
// wall hits Felix as he climbs: he turns grey among dark puffs, falls to the
// foot of the wall with a thump that shakes the ground, and shakes his head.
static void scMagmaRockKnockLeaderOffWall(void)
{
    ACTOR         *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    EFFECT_OPTIONS options;
    Sint32         pos[3];
    Sint32         i;
    Uint32         phase;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdScriptSetFlag(FLAG_LEADER_KNOCKED_DOWN);
    fdScriptPlaySound(SE_IMPACT);
    scFieldActorSetSpriteColor(
        fdActorGetById(MainRoutineStateWork.leaderActorId), SPRITE_COLOR_GREY);
    fdActorSetAnimation(MainRoutineStateWork.leaderActorId, ANIM_LEADER_CLIMB);
    fdActorSetAnimationSpeedById(MainRoutineStateWork.leaderActorId,
                                 ANIM_STEP_NORMAL * 2);
    options.priority    = 1;
    options.palette     = SPRITE_COLOR_BLACK;
    options.startScaleX = toFIXED(4) / 5;
    options.startScaleY = toFIXED(4) / 5;
    for (i = 0; i != 8; i++)
    {
        pos[0] = toFIXED(slRandom() & 15) - toFIXED(8);
        pos[1] = (slRandom() & 15) << 16;
        scFieldEffectSpawn(leader->x.fixed + pos[0],
                           leader->y.fixed + pos[1],
                           leader->z.fixed,
                           0,
                           toFIXED(6) / 5,
                           0,
                           EFFECT_USE_START_SCALE | EFFECT_USE_PRIORITY
                               | EFFECT_USE_PALETTE,
                           &options);
        slSynch(5);
    }
    fdCameraMoveTo(CAMERA_KEEP, CAMERA_KEEP, CAMERA_KEEP, 0);
    MainRoutineStateWork.movementMode = LEADER_MOVEMENT_WALK;
    leader->motionFlags               = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    leader->gravity                   = toFIXED(4) / 5;
    leader->bounce                    = 0;
    fdScriptWait(1);
    leader->facing = FACING_NORTH;
    // He falls for up to 60 ticks, until he lands, a dark puff rising round him
    // every other tick.
    i              = 60;
    do
    {
        phase = TickCount & 1;
        if (phase == 0)
        {
            pos[0] = toFIXED(slRandom() & 15) - toFIXED(8);
            pos[1] = (slRandom() & 15) << 16;
            scFieldEffectSpawn(leader->x.fixed + pos[0],
                               leader->y.fixed + pos[1],
                               leader->z.fixed,
                               0,
                               toFIXED(6) / 5,
                               phase,
                               EFFECT_USE_START_SCALE | EFFECT_USE_PRIORITY
                                   | EFFECT_USE_PALETTE,
                               &options);
        }
        slSynch(1);
        if (leader->velocityY == 0)
            break;
        i--;
    } while (i != 0);
    fdScriptPlaySound(SE_THUMP);
    fdActorSetSpriteFlags(leader, 1);
    fdActorSetAnimation(MainRoutineStateWork.leaderActorId,
                        ANIM_LEADER_LEAN_BACK);
    fdMapGridSetShake(5, 8, 1);
    fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
    fdMapGridWaitForShakeToSettle();
    fdCameraMoveToActor(MainRoutineStateWork.leaderActorId, 1);
    fdCameraWaitForArrival();
    fdActorSetAnimation(MainRoutineStateWork.leaderActorId, ANIM_SHAKE_HEAD);
    scFieldActorSetSpriteColor(
        fdActorGetById(MainRoutineStateWork.leaderActorId),
        SPRITE_COLOR_NORMAL);
    fdActorWaitForAnimationChange(MainRoutineStateWork.leaderActorId);
    fdScriptClearFlag(FLAG_LEADER_KNOCKED_DOWN);
    leader->gravity = toFIXED(1);
    leader->bounce  = toFIXED(1) / 4;
    scMagmaRockEndScript();
}

static void scMagmaRockInsideClearBlockMetatiles(ACTOR *actor);
static void scMagmaRockInsidePushBlockOnto(void);

// Felix walks east into the striped stone pillar on the cliff's low west level
// from metatile (14,
// 36) and pushes it a metatile east, to metatile (16, 36), where it stays when
//     the party comes
// back. The game takes the pillar out of the map, clears the upper layer's
// walls along its path for the push (scMagmaRockInsidePushBlockOnto), puts them
// back and stands it in the map again.
static void scMagmaRockPushPillarEast(void)
{
    ACTOR *leader = fdActorGet(MainRoutineStateWork.leaderActorId);
    Sint32 pos[3];
    ACTOR *actor;
    Uint8 *terrainId;
    Sint32 x;
    Sint32 z;
    Sint32 height;

    pos[0] = leader->x.fixed + toFIXED(16);
    pos[1] = leader->y.fixed;
    pos[2] = leader->z.fixed;
    actor  = scActorFindInMetatile(pos, leader);
    scMagmaRockInsideClearBlockMetatiles(actor);
    terrainId = &actor->layer;
    x         = FIELD_METATILE(actor->x.fixed);
    z         = FIELD_METATILE(actor->z.fixed);
    height    = METATILE_HEIGHT_STEPS(actor->groundHeight);
    scMagmaRockInsideSetMetatileShape(*terrainId, x, z, height);
    fdMapGridCopyMetatileAttributes(79, 46, 2, 1, 79, 36);
    scMagmaRockInsidePushBlockOnto();
    *terrainId = 0;
    fdMapGridCopyMetatileAttributes(79, 37, 2, 1, 79, 36);
    scMagmaRockInsideSetMetatileShape(*terrainId,
                                      FIELD_METATILE(actor->x.fixed),
                                      FIELD_METATILE(actor->z.fixed),
                                      METATILE_HEIGHT_STEPS(actor->groundHeight)
                                          + 4);
    scBlocksMarkMetatiles(MagmaRockCliffLowWestPillars);
    pos[0] = FIELD_METATILE(actor->x.fixed);
    pos[2] = FIELD_METATILE(actor->z.fixed);
    if (pos[0] == 16 && pos[2] == 36)
        fdScriptSetFlag(FLAG_LOW_WEST_PILLAR_PUSHED);
}

// Felix walks west into the striped stone pillar beside the cracked pillar on
// the cliff's low east level, from any of metatiles (37, 38) to (40, 38), and
// pushes it a metatile west along a grey track; after four pushes it stands on
// the grey square at the track's end, metatile (35, 38), and stays there when
// the party comes back. The game moves the pillar as scMagmaRockPushPillarEast
// does.
static void scMagmaRockPushPillarWest(void)
{
    ACTOR *leader = fdActorGet(MainRoutineStateWork.leaderActorId);
    Sint32 pos[3];
    ACTOR *actor;
    Uint8 *terrainId;
    Sint32 x;
    Sint32 z;
    Sint32 height;

    pos[0] = leader->x.fixed - toFIXED(16);
    pos[1] = leader->y.fixed;
    pos[2] = leader->z.fixed;
    actor  = scActorFindInMetatile(pos, leader);
    scMagmaRockInsideClearBlockMetatiles(actor);
    terrainId = &actor->layer;
    x         = FIELD_METATILE(actor->x.fixed);
    z         = FIELD_METATILE(actor->z.fixed);
    height    = METATILE_HEIGHT_STEPS(actor->groundHeight);
    scMagmaRockInsideSetMetatileShape(*terrainId, x, z, height);
    fdMapGridCopyMetatileAttributes(94, 44, 5, 1, 99, 38);
    scMagmaRockInsidePushBlockOnto();
    *terrainId = 0;
    fdMapGridCopyMetatileAttributes(99, 42, 5, 1, 99, 38);
    scMagmaRockInsideSetMetatileShape(*terrainId,
                                      FIELD_METATILE(actor->x.fixed),
                                      FIELD_METATILE(actor->z.fixed),
                                      METATILE_HEIGHT_STEPS(actor->groundHeight)
                                          + 4);
    scBlocksMarkMetatiles(MagmaRockCliffLowEastPillars);
    pos[0] = FIELD_METATILE(actor->x.fixed);
    pos[2] = FIELD_METATILE(actor->z.fixed);
    if (pos[0] == 35 && pos[2] == 38)
        fdScriptSetFlag(FLAG_LOW_EAST_PILLAR_B_PUSHED);
}

// Growth on the west one of the two sprouts on the north-east ledge of the
// cliff's low east level (metatile (59, 39)) grows a vine up the wall above it.
// The game opens the three metatiles of wall above the sprout for climbing and
// sets FLAG_VINE_A_GROWN.
static void scMagmaRockGrowVineA(void)
{
    fdMapGridCopyMetatileAttributes(121, 48, 1, 3, 123, 48);
    fdScriptSetFlag(FLAG_VINE_A_GROWN);
}

// Growth on the east one of the two sprouts on the north-east ledge of the
// cliff's low east level (metatile (61, 39)) grows a vine up the wall above it.
// The game opens the three metatiles of wall above the sprout for climbing and
// sets FLAG_VINE_B_GROWN.
static void scMagmaRockGrowVineB(void)
{
    fdMapGridCopyMetatileAttributes(121, 48, 1, 3, 125, 48);
    fdScriptSetFlag(FLAG_VINE_B_GROWN);
}

// Growth on the sprout on the path where Felix comes up from the entrance, on
// the cliff's low east level (metatile (45, 41)), grows a vine up the wall
// above it. The game opens the three metatiles of wall above the sprout for
// climbing and sets FLAG_VINE_C_GROWN.
static void scMagmaRockGrowVineC(void)
{
    fdMapGridCopyMetatileAttributes(108, 56, 1, 3, 109, 56);
    fdScriptSetFlag(FLAG_VINE_C_GROWN);
}

// Four large flame puffs scatter round (x, z) in the blast at the great fire,
// and the way in stays open for good.
static void scMagmaRockScatterEmbers(Sint32 x, Sint32 z)
{
    EFFECT_OPTIONS options;
    Sint32         pos[3];
    Sint32         i;
    Sint32         priority;

    options.startScaleX = toFIXED(2);
    options.startScaleY = toFIXED(2);
    options.type        = SPRITE_FLAME_PUFF;
    priority            = 1;
    options.script      = MagmaRockEmberScript;
    options.priority    = priority;
    for (i = 0; i != 4; i++)
    {
        pos[0] = x + toFIXED(slRandom() & 63) - toFIXED(32);
        pos[1] = (slRandom() & 15) << 12;
        pos[2] = z + toFIXED(slRandom() & 63) - toFIXED(32);
        scFieldEffectSpawn(pos[0],
                           0,
                           pos[2],
                           0,
                           pos[1],
                           0,
                           EFFECT_USE_SCRIPT | EFFECT_USE_TYPE
                               | EFFECT_USE_START_SCALE | EFFECT_USE_PRIORITY
                               | 1,
                           &options);
    }
    fdScriptSetFlag(FLAG_WAY_IN_BLASTED);
}

// The great fire's update as Burst plays on it: it blinks white on the ticks
// its mask picks.
static void scMagmaRockFlashTarget(ACTOR *actor)
{
    if (TickCount & actor->flashMask)
        scFieldActorSetSpriteColor(actor, SPRITE_COLOR_WHITE);
    else
        scFieldActorSetSpriteColor(actor, SPRITE_COLOR_NORMAL);
}

// The statue's fireball explodes on the great fire on the top of Magma Rock:
// the fire blinks white as flame puffs scatter and rocks fly while the
// explosions shake the ground, and at the last blast the fire is gone and the
// rocks round it lie scattered, opening the way down into Magma Rock (metatiles
// (42, 17) to (46, 24)). The game copies the open ground and its pictures over
// those metatiles from spare ones below the room.
static void scMagmaRockBlastWayIn(Sint32 stage, Sint32 tick)
{
    FIELD_EFFECT_STATE *state = RamHeapSlots->fieldEffectState;

    if (tick == 0)
    {
        ACTOR *actor;

        scMagmaRockStartFallingRocks();
        actor            = state->target;
        actor->flashMask = 4;
        actor->update    = (void *)scMagmaRockFlashTarget;
    }
    if (stage == BURST_STAGE_SMALL_BLAST)
    {
        scMagmaRockScatterEmbers(state->target->x.fixed,
                                 state->target->z.fixed);
        scMagmaRockDropRocks(state->target->x.fixed,
                             state->target->y.fixed + toFIXED(15),
                             state->target->z.fixed,
                             1);
    }
    if (stage == BURST_STAGE_GREAT_BLAST)
    {
        ACTOR *target;
        Sint32 rows = 8;

        scMagmaRockScatterEmbers(state->target->x.fixed,
                                 state->target->z.fixed);
        scMagmaRockScatterEmbers(state->target->x.fixed,
                                 state->target->z.fixed);
        scMagmaRockScatterEmbers(state->target->x.fixed,
                                 state->target->z.fixed - toFIXED(32));
        scMagmaRockDropRocks(state->target->x.fixed,
                             state->target->y.fixed + toFIXED(15),
                             state->target->z.fixed,
                             16);
        target = state->target;
        SET_ACTOR_POSITION(target, 0, 0, 0);
        fdMapGridCopyMetatileAttributes(0, 32, 5, 8, 42, 17);
        fdMapGridCopyMetatileAttributes(0, 96, 5, 8, 42, 81);
        fdMapGridCopyMetatilesTo(0, 32, 42, 17, 5, rows);
        fdMapGridCopyMetatilesTo(0, 96, 42, 81, 5, rows);
    }
    if (tick == PSYNERGY_SCRIPT_LAST_TICK)
        scRockEndFalling();
}

static CUE MagmaRockCues[];
static CUE MagmaRockCliffHighWestCues[];
static CUE MagmaRockCliffHighEastCues[];
static CUE MagmaRockCliffLowWestCues[];
static CUE MagmaRockCliffLowEastCues[];
static CUE MagmaRockSummitCues[];

const CUE *scGetCues(void)
{
    if (MainRoutineStateWork.next == SCENE_MAGMA_ROCK_CLIFF)
    {
        if (MainRoutineStateWork.entrance <= CLIFF_HIGH_WEST_LAST_ENTRANCE)
            return MagmaRockCliffHighWestCues;
        if (MainRoutineStateWork.entrance <= CLIFF_HIGH_EAST_LAST_ENTRANCE)
            return MagmaRockCliffHighEastCues;
        if (MainRoutineStateWork.entrance <= CLIFF_LOW_WEST_LAST_ENTRANCE)
            return MagmaRockCliffLowWestCues;
        return MagmaRockCliffLowEastCues;
    }
    if (MainRoutineStateWork.next == SCENE_MAGMA_ROCK_SUMMIT)
        return MagmaRockSummitCues;
    return MagmaRockCues;
}

#include "../field/field_effect_advance_motion.c"

#undef DEFINE_BURST_ENTRANCE_OR_CLIFF_PILLAR
#undef DEFINE_BURST_CRACKED_PILLAR
#undef EFFECT_SET_MODE
#undef EFFECT_SET_SCRIPT
#undef EFFECT_SPRITE_PRIORITY

void        fdEffectAdvanceMotion();

// Felix arrives on the cliff's high east level by dropping from the top
// (MAGMA_ROCK_CLIFF_MAGMA_ROCK_SUMMIT_EAST_A): he falls in from 130 pixels
// up, lands with a thump in a ring of dust and leans back.
static void scMagmaRockDropLeaderFromSummit(void)
{
    ACTOR         *leader = fdActorGet(MainRoutineStateWork.leaderActorId);
    EFFECT_OPTIONS options;
    Uint32         i;
    Sint32         angle;
    FIXED          velocity[3];

    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    fdCameraMoveTo(CAMERA_KEEP, CAMERA_KEEP, CAMERA_KEEP, 0);
    fdMapGridCenterOnFollowedPoint();
    slSynch(1);
    leader->y.fixed            += toFIXED(130);
    leader->gravity             = toFIXED(1) / 2;
    leader->bounce              = 0;
    leader->motionFlags         = 0;
    FieldStateWork->transition  = SCENE_TRANSITION(TRANSITION_BACKDROP_FADE, 0);
    fdScriptStartScreenTransition();
    fdScriptWaitTransitionTicks();
    fdScriptPlaySound(SE_DUST_PUFF);
    leader->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    scFieldScriptWait(24);
    options.palette     = SPRITE_COLOR_WHITE;
    options.update      = fdEffectAdvanceMotion;
    options.startScaleX = toFIXED(4) / 5;
    options.startScaleY = toFIXED(4) / 5;
    for (i = 0; i <= DUST_RING_PUFFS; i++)
    {
        angle        = i * (TRIG_TURN / DUST_RING_PUFFS);
        velocity[0]  = slCos(angle);
        velocity[1]  = 0;
        velocity[2]  = slSin(angle);
        velocity[0] += velocity[0] >> 1;
        velocity[0] += slRandomBelow(toFIXED(3) / 4) - toFIXED(3) / 8;
        velocity[2] += slRandomBelow(toFIXED(3) / 8) - toFIXED(3) / 16;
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
    fdScriptPlaySound(SE_THUMP);
    fdActorSetAttachedEffect(MainRoutineStateWork.leaderActorId,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ATTACH);
    fdActorSetAnimation(MainRoutineStateWork.leaderActorId,
                        ANIM_LEADER_LEAN_BACK);
    fdMapGridSetShake(5, 5, 1);
    fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
    scFieldMapGridWaitForShakeToSettle();
    fdActorSetAttachedEffect(MainRoutineStateWork.leaderActorId,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_REMOVE);
    leader->gravity = toFIXED(1);
    leader->bounce  = toFIXED(1) / 4;
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
    scMagmaRockEndScript();
}

#include "shared/leader_lift.c"

Sint32      fdMapGetTerrainHeight(Sint32 terrain, Sint32 x, Sint32 z);

// Arriving with the party's place kept: sets the leader on the ground under it.
static void scMagmaRockLandLeader(void)
{
    ACTOR *actor = fdActorGet(MainRoutineStateWork.leaderActorId);

    if (fdScriptGetFlag(FLAG_KEEP_PARTY_POSITION))
    {
        Sint32 height;

        slSynch(1);
        height =
            fdMapGetTerrainHeight(actor->layer, actor->x.fixed, actor->z.fixed);
        actor->velocityY    = 0;
        actor->groundHeight = height;
        actor->y.fixed      = height;
        actor->targetY      = ACTOR_NO_TARGET;
        scScriptCameraFollowActor(MainRoutineStateWork.leaderActorId, 0);
    }
}

// Hangs a part of a flame column on its statue at the given level
// (scMagmaRockRaiseFlamePart).
static inline void
scMagmaRockAttachFlamePart(ACTOR *part, ACTOR *anchor, Uint8 order)
{
    part->flameLevel   = order;
    part->watchedActor = (FIELD_OBJECT *)anchor;
    part->update       = scMagmaRockRaiseFlamePart;
    scFieldActorSetSpriteColor(part, SPRITE_COLOR_BGR);
}

// Builds the four parts of a statue's flame column on re-entry, as
// scMagmaRockBurnStatue does.
static inline void scMagmaRockBuildFlameColumn(ACTOR *anchor)
{
    ACTOR *parts[4];
    ACTOR *part;
    SPR   *first;
    SPR   *sprite;
    Uint32 i;

    parts[0] = ((ACTOR *)slImportActorCreate(SPRITE_STEAM_VENT,
                                             anchor->x.fixed + toFIXED(1),
                                             anchor->y.fixed + toFIXED(32),
                                             anchor->z.fixed));
    for (i = 1; i != 4; i++)
    {
        first    = parts[0]->sprite;
        part     = ((ACTOR *)slImportActorCreate(SPRITE_STEAM_VENT, 0, 0, 0));
        parts[i] = part;
        sprite   = part->sprite;
        sprite->slot             = first->slot;
        sprite->retainCacheEntry = 1;
        part->x.fixed            = parts[0]->x.fixed;
        part->y.fixed            = parts[0]->y.fixed;
        part->z.fixed            = parts[0]->z.fixed;
        part->motionFlags        = 0;
        fdActorSetSpriteFlags(part, 0);
        fdActorSelectAnimation(parts[i], 3);
        scMagmaRockAttachFlamePart(parts[i], anchor, i - 1);
    }
    part              = parts[0];
    part->motionFlags = 0;
    fdActorSetSpriteFlags(part, 0);
    fdActorSelectAnimation(parts[0], 3);
    scSetActorSpritePriority(parts[0], 3);
    scMagmaRockAttachFlamePart(parts[0], anchor, 3);
}

// On entry: rebuilds the flame column under a statue's cap that was riding one
// when Felix left.
static void scMagmaRockRebuildFlameParts(Uint16 id)
{
    if (fdActorGet(id)->update != scMagmaRockRaiseFlameTop)
        return;
    scMagmaRockBuildFlameColumn(&fdActorGet(id)->watchedActor->actor);
}

static void scMagmaRockSettleBlocks();
// The overlay's import stub to fdRopePlaceStub.
void        scMagmaRockPlaceRope();

// Sets up the map entered: the pushed pillars where they were left, the statues
// and their caps, the fireballs flying between the statue pairs, the tightrope
// and the rope, the grown vines and the blasted way in; then lifts Felix onto
// the wall or ledge he came in by.
Sint32      scInit(void)
{
    MAIN_ROUTINE_STATE *state;
    Sint32              scene;
    Sint32             *cliffLeaderId, *summitLeaderId;
    Sint16             *entrance;
    ACTOR              *actor;
    FIXED               nudge, rise;
    FIXED               offset;
    Sint32              priorityBit, destX, destColumn;
    UNUSED Sint32       width;

    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
    state                  = &MainRoutineStateWork;
    state->retreatScene    = SCENE_MAGMA_ROCK_ENTRANCE;
    state->retreatEntrance = MAGMA_ROCK_ENTRANCE_WORLD_MAP;
    scene                  = state->next;
    if (scene == SCENE_MAGMA_ROCK_ENTRANCE)
    {
        priorityBit = ACTOR_PRIORITY_IGNORES_RISES;
        fdActorGetById(state->leaderActorId)->priorityFlags    |= priorityBit;
        fdActorGetById(ACTOR_ENTRANCE_PILLAR_A)->priorityFlags |= priorityBit;
        fdActorGetById(ACTOR_ENTRANCE_PILLAR_B)->priorityFlags |= priorityBit;
        scMagmaRockInsideRaiseActorMetatiles(MagmaRockEntranceStatues);
        if (fdScriptGetFlag(FLAG_KEEP_PARTY_POSITION) == 0)
            scMagmaRockPlaceFireball(
                ACTOR_ENTRANCE_FIREBALL, ACTOR_ENTRANCE_PAIR_WEST_STATUE, 0);
        if (fdScriptGetFlag(FLAG_ENTRANCE_PILLAR_A_PUSHED))
            fdActorSetPos(ACTOR_ENTRANCE_PILLAR_A, 264, 360);
        if (fdScriptGetFlag(FLAG_ENTRANCE_PILLAR_B_PUSHED))
            fdActorSetPos(ACTOR_ENTRANCE_PILLAR_B, 248, 408);
        destX = 78;
        fdActorPlaceBlocks(MagmaRockEntrancePillars);
        fdMapGridCopyMetatileAttributes(98, 21, 4, 3, destX, 21);
        fdMapGridCopyMetatileAttributes(98, 27, 4, 3, destX, 24);
        scBlocksMarkMetatiles(MagmaRockEntrancePillars);
        if (fdScriptGetFlag(FLAG_KEEP_PARTY_POSITION) == 0)
        {
            actor                  = fdActorGetById(ACTOR_ENTRANCE_STATUE_CAP);
            actor->x.fixed        += toFIXED(1);
            actor->motionFlags     = 0;
            actor->collisionFlags  = 0;
            actor->groundHeight = actor->y.fixed += toFIXED(24);
            fdActorSetSpriteFlags(actor, 0);
        }
        scMagmaRockRebuildFlameParts(ACTOR_ENTRANCE_STATUE_CAP);
        switch (state->entrance)
        {
            case MAGMA_ROCK_ENTRANCE_MAGMA_ROCK_CLIFF_WEST:
            case MAGMA_ROCK_ENTRANCE_MAGMA_ROCK_CLIFF_EAST:
                offset = toFIXED(16);
                goto move;
        }
        goto settle;
    }
    else if (scene == SCENE_MAGMA_ROCK_CLIFF)
    {
        cliffLeaderId = &state->leaderActorId;
        fdActorGetById(*cliffLeaderId)->priorityFlags |=
            ACTOR_PRIORITY_IGNORES_RISES;
        entrance = &state->entrance;
        if (state->entrance <= CLIFF_HIGH_WEST_LAST_ENTRANCE)
        {
            Sint32 id;

            scMagmaRockRestoreCrumblingPillars(MagmaRockCrumblingPillars);
            scMagmaRockInsideRaiseActorMetatiles(MagmaRockCliffHighWestStatues);
            fdTightropeInit();
            scMagmaRockPlaceTightrope(0,
                                      ACTOR_HIGH_WEST_TIGHTROPE_WEST_POST,
                                      ACTOR_HIGH_WEST_TIGHTROPE_EAST_POST);
            if (fdScriptGetFlag(FLAG_HIGH_WEST_PILLAR_B_PUSHED))
                fdActorSetPos(ACTOR_HIGH_WEST_PILLAR_B, 440, 536);
            fdActorPlaceBlocks(MagmaRockCliffHighWestPillars);
            id = *entrance;
            if (id == ENTRANCE_HIGH_WEST_FROM_BELOW_A)
            {
                if (fdScriptGetFlag(FLAG_KEEP_PARTY_POSITION) == 0)
                {
                    actor           = fdActorGetById(*cliffLeaderId);
                    actor->z.fixed += toFIXED(16);
                }
                scLeaderLift(toFIXED(-16));
            }
            else if (id == ENTRANCE_HIGH_WEST_FROM_BELOW_B)
            {
                if (fdScriptGetFlag(FLAG_KEEP_PARTY_POSITION) == 0)
                {
                    actor           = fdActorGetById(*cliffLeaderId);
                    actor->z.fixed += toFIXED(16);
                }
                scLeaderLift(toFIXED(-96));
            }
        }
        else
        {
            if (*entrance <= CLIFF_HIGH_EAST_LAST_ENTRANCE)
            {
                Sint32 id;

                if (fdScriptGetFlag(FLAG_KEEP_PARTY_POSITION) == 0)
                {
                    fdActorGetById(ACTOR_STATUE_PAIR_A_WEST)->motionFlags = 0;
                    rise = toFIXED(80);
                    fdActorGetById(ACTOR_STATUE_PAIR_A_WEST)->y.fixed += rise;
                    fdActorGetById(ACTOR_STATUE_PAIR_A_EAST)->motionFlags = 0;
                    fdActorGetById(ACTOR_STATUE_PAIR_A_EAST)->y.fixed += rise;
                    scMagmaRockPlaceFireball(
                        ACTOR_FIREBALL_A, ACTOR_STATUE_PAIR_A_WEST, 0);
                    fdActorGetById(ACTOR_STATUE_PAIR_B_WEST)->motionFlags = 0;
                    rise = toFIXED(160);
                    fdActorGetById(ACTOR_STATUE_PAIR_B_WEST)->y.fixed += rise;
                    fdActorGetById(ACTOR_STATUE_PAIR_B_EAST)->motionFlags = 0;
                    fdActorGetById(ACTOR_STATUE_PAIR_B_EAST)->y.fixed += rise;
                    scMagmaRockPlaceFireball(
                        ACTOR_FIREBALL_B, ACTOR_STATUE_PAIR_B_WEST, 1);
                    fdActorGetById(ACTOR_STATUE_PAIR_C_WEST)->motionFlags = 0;
                    rise = toFIXED(240);
                    fdActorGetById(ACTOR_STATUE_PAIR_C_WEST)->y.fixed += rise;
                    fdActorGetById(ACTOR_STATUE_PAIR_C_EAST)->motionFlags = 0;
                    fdActorGetById(ACTOR_STATUE_PAIR_C_EAST)->y.fixed += rise;
                    scMagmaRockPlaceFireball(
                        ACTOR_FIREBALL_C, ACTOR_STATUE_PAIR_C_WEST, 0);
                }
                if (fdScriptGetFlag(FLAG_HIGH_EAST_PILLAR_PUSHED))
                    fdActorSetPos(ACTOR_HIGH_EAST_PILLAR, 888, 568);
                fdActorPlaceBlocks(MagmaRockCliffHighEastPillars);
                scMagmaRockInsideRaiseActorMetatiles(
                    MagmaRockCliffHighEastStatues);
                if (fdScriptGetFlag(FLAG_KEEP_PARTY_POSITION) == 0)
                {
                    actor = fdActorGetById(ACTOR_HIGH_EAST_STATUE_CAP_A);
                    nudge = toFIXED(1);
                    actor->x.fixed        += nudge;
                    actor->motionFlags     = 0;
                    actor->collisionFlags  = 0;
                    actor->groundHeight = actor->y.fixed += toFIXED(24);
                    fdActorSetSpriteFlags(actor, 0);
                    actor = fdActorGetById(ACTOR_HIGH_EAST_STATUE_CAP_B);
                    actor->x.fixed        += nudge;
                    actor->motionFlags     = 0;
                    actor->collisionFlags  = 0;
                    actor->groundHeight = actor->y.fixed += toFIXED(24);
                    fdActorSetSpriteFlags(actor, 0);
                }
                scMagmaRockRebuildFlameParts(ACTOR_HIGH_EAST_STATUE_CAP_A);
                scMagmaRockRebuildFlameParts(ACTOR_HIGH_EAST_STATUE_CAP_B);
                id = *entrance;
                if (id == MAGMA_ROCK_CLIFF_MAGMA_ROCK_SUMMIT_WEST)
                {
                    scLeaderLift(toFIXED(288));
                }
                else if (id == MAGMA_ROCK_CLIFF_MAGMA_ROCK_SUMMIT_EAST_A)
                {
                    if (fdScriptGetFlag(FLAG_KEEP_PARTY_POSITION) == 0)
                        scMagmaRockDropLeaderFromSummit();
                }
                else if (id == ENTRANCE_HIGH_EAST_FROM_BELOW)
                {
                    if (fdScriptGetFlag(FLAG_KEEP_PARTY_POSITION) == 0)
                    {
                        actor           = fdActorGetById(*cliffLeaderId);
                        actor->z.fixed += toFIXED(16);
                    }
                    scLeaderLift(toFIXED(-48));
                }
                else if (id == MAGMA_ROCK_CLIFF_MAGMA_ROCK_SUMMIT_EAST_B)
                {
                    offset = toFIXED(104);
                    goto move;
                }
            }
            else if (*entrance <= CLIFF_LOW_WEST_LAST_ENTRANCE)
            {
                if (fdScriptGetFlag(FLAG_LOW_WEST_PILLAR_PUSHED))
                    fdActorSetPos(ACTOR_LOW_WEST_PILLAR, 264, 584);
                fdActorPlaceBlocks(MagmaRockCliffLowWestPillars);
                scBlocksMarkMetatiles(MagmaRockCliffLowWestPillars);
                fdRopeInit();
                Call4((void (*)())scMagmaRockPlaceRope,
                      0,
                      FLAG_LOW_WEST_ROPE_LASHED,
                      ACTOR_LOW_WEST_ROPE_EAST_POST,
                      ACTOR_LOW_WEST_ROPE_WEST_POST);
                scMagmaRockInsideRaiseActorMetatiles(
                    MagmaRockCliffLowWestStatues);
                if (fdScriptGetFlag(FLAG_KEEP_PARTY_POSITION) == 0)
                {
                    actor = fdActorGetById(ACTOR_LOW_WEST_STATUE_CAP_A);
                    nudge = toFIXED(1);
                    actor->x.fixed        += nudge;
                    actor->motionFlags     = 0;
                    actor->collisionFlags  = 0;
                    actor->groundHeight = actor->y.fixed += toFIXED(24);
                    fdActorSetSpriteFlags(actor, 0);
                    actor = fdActorGetById(ACTOR_LOW_WEST_STATUE_CAP_B);
                    actor->x.fixed        += nudge;
                    actor->motionFlags     = 0;
                    actor->collisionFlags  = 0;
                    actor->groundHeight = actor->y.fixed += toFIXED(24);
                    fdActorSetSpriteFlags(actor, 0);
                }
                scMagmaRockRebuildFlameParts(ACTOR_LOW_WEST_STATUE_CAP_A);
                scMagmaRockRebuildFlameParts(ACTOR_LOW_WEST_STATUE_CAP_B);
                if (*entrance == ENTRANCE_LOW_WEST_FROM_ABOVE_A
                    || *entrance == ENTRANCE_LOW_WEST_FROM_ABOVE_B)
                {
                    offset = toFIXED(48);
                    goto move;
                }
            }
            else
            {
                scMagmaRockInsideRaiseActorMetatiles(
                    MagmaRockCliffLowEastStatues);
                if (fdScriptGetFlag(FLAG_KEEP_PARTY_POSITION) == 0)
                {
                    actor           = fdActorGetById(ACTOR_LOW_EAST_STATUE_CAP);
                    actor->x.fixed += toFIXED(1);
                    actor->motionFlags    = 0;
                    actor->collisionFlags = 0;
                    actor->groundHeight = actor->y.fixed += toFIXED(24);
                    fdActorSetSpriteFlags(actor, 0);
                }
                scMagmaRockRebuildFlameParts(ACTOR_LOW_EAST_STATUE_CAP);
                if (fdScriptGetFlag(FLAG_LOW_EAST_PILLAR_A_PUSHED))
                    fdActorSetPos(ACTOR_LOW_EAST_PILLAR_A, 648, 600);
                if (fdScriptGetFlag(FLAG_LOW_EAST_PILLAR_B_PUSHED))
                    fdActorSetPos(ACTOR_LOW_EAST_PILLAR_B, 568, 616);
                scMagmaRockSettleBlocks(MagmaRockCliffLowEastPillars);
                if (fdScriptGetFlag(FLAG_VINE_A_GROWN))
                    fdMapGridCopyMetatileAttributes(121, 48, 1, 3, 123, 48);
                if (fdScriptGetFlag(FLAG_VINE_B_GROWN))
                    fdMapGridCopyMetatileAttributes(121, 48, 1, 3, 125, 48);
                if (fdScriptGetFlag(FLAG_VINE_C_GROWN))
                    fdMapGridCopyMetatileAttributes(108, 56, 1, 3, 109, 56);
                if (*entrance == ENTRANCE_LOW_EAST_FROM_ABOVE)
                {
                    scLeaderLift(toFIXED(48));
                }
                else if (*entrance == MAGMA_ROCK_CLIFF_MAGMA_ROCK_ENTRANCE_WEST
                         || *entrance
                                == MAGMA_ROCK_CLIFF_MAGMA_ROCK_ENTRANCE_EAST)
                {
                    if (fdScriptGetFlag(FLAG_KEEP_PARTY_POSITION) == 0)
                    {
                        actor           = fdActorGetById(state->leaderActorId);
                        actor->z.fixed += toFIXED(16);
                    }
                    offset = -toFIXED(32);
                move:
                    scLeaderLift(offset);
                }
            }
        settle:
            scMagmaRockLandLeader();
        }
    }
    else if (scene == SCENE_MAGMA_ROCK_SUMMIT)
    {
        if (fdScriptGetFlag(FLAG_WAY_IN_BLASTED))
        {
            fdActorSetPos(ACTOR_GREAT_FIRE, 0, 0);
            destColumn = 42;
            fdMapGridCopyMetatileAttributes(0, 32, 5, 8, destColumn, 17);
            fdMapGridCopyMetatileAttributes(0, 96, 5, 8, destColumn, 81);
            fdMapGridCopyMetatilesTo(0, 32, 42, 17, 5, 8);
            fdMapGridCopyMetatilesTo(0, 96, 42, 81, 5, 8);
        }
        summitLeaderId = &state->leaderActorId;
        fdActorGetById(*summitLeaderId)->priorityFlags |=
            ACTOR_PRIORITY_IGNORES_RISES;
        scMagmaRockInsideRaiseActorMetatiles(MagmaRockSummitStatues);
        if (state->entrance <= MAGMA_ROCK_SUMMIT_MAGMA_ROCK_CLIFF_EAST_B)
        {
            if (fdScriptGetFlag(FLAG_KEEP_PARTY_POSITION) == 0)
            {
                actor           = fdActorGetById(*summitLeaderId);
                actor->z.fixed += toFIXED(16);
            }
            scLeaderLift(toFIXED(-32));
        }
    }
    return 0;
}

Sint32 scPrepareMap(void)
{
    return 0;
}

// On entry: sets each listed pillar from its two flags (cracked, then fallen),
// then lifts the leader onto the ground under it.
static void scMagmaRockRestoreCrumblingPillars(const Uint16 *table)
{
    MAP_STATE    *map = RamHeapSlots->mapGrid;
    ACTOR        *actor;
    Sint32        id;
    Sint32        flag;
    Sint32        nextFlag;
    MAP_METATILE *metatiles;
    Uint8        *shapes;
    MAP_METATILE *metatile;
    Sint32        index;
    ACTOR        *leader;
    Sint32        ground;

    for (; *table != ACTOR_LIST_END; table += 2)
    {
        id        = table[0];
        actor     = fdActorGet(id);
        flag      = table[1];
        nextFlag  = flag + 1;
        metatiles = map->layers[actor->layer].metatiles;
        shapes =
            MapShapeGrid + (metatiles - (MAP_METATILE *)RamMapMetatileBuffer);
        if (fdScriptGetFlag(nextFlag))
        {
            fdActorSetPos(id, 0, 0);
        }
        else
        {
            Sint32 shape;
            Uint8 *slot;
            Sint32 height;

            index    = fdActorGetMetatileIndex(actor);
            metatile = &metatiles[index];
            slot     = shapes + index;
            shape    = fdMapGridGetTerrainKind(
                actor->layer, actor->x.fixed, actor->z.fixed);
            height = fdMapGetTerrainHeight(
                actor->layer, actor->x.fixed, actor->z.fixed);
            fdActorDisableById(id);
            metatile->attributeB = MAP_METATILE_JUMP;
            *slot                = fdMapShapeFindOrAdd(
                actor->layer, shape, METATILE_HEIGHT_STEPS(height) + 4);
            if (fdScriptGetFlag(flag))
                fdActorSelectAnimation(actor, 0);
        }
    }
    leader = fdActorGet(MainRoutineStateWork.leaderActorId);
    ground =
        fdMapGetTerrainHeight(leader->layer, leader->x.fixed, leader->z.fixed);
    if (leader->y.fixed < ground)
    {
        leader->groundHeight = ground;
        leader->y.fixed      = ground;
    }
}

static void scMagmaRockSpawnDustRing(void);

// Felix on a crumbling pillar: the first time it cracks with a flash, the
// second time it crumbles and he drops with it, landing with a thump in a ring
// of dust.
static void scMagmaRockStepOnCrumblingPillar(Uint16 *list)
{
    ACTOR *leader;
    ACTOR *target;
    FIXED  pos[3];

    if (fdTryJumpForward() != 0)
        return;
    leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    pos[0] = leader->x.fixed;
    pos[1] = leader->y.fixed;
    pos[2] = leader->z.fixed;
    target = fdActorFindAtMetatile(pos, 0);
    if (target == NULL)
        return;
    while (list[0] != ACTOR_LIST_END)
    {
        Sint32 id = list[0];

        if (fdActorGetById(id) != target)
        {
            list += 2;
            continue;
        }
        {
            Sint32 flag = list[1];

            fdScriptStart();
            if (!fdScriptGetFlag(flag))
            {
                fdScriptPlaySound(SE_CHEST_CLOSE);
                scFieldActorSetSpriteColor(fdActorGetById(id),
                                           SPRITE_COLOR_WHITE);
                slSynch(2);
                fdActorSelectAnimation(target, 0);
                scFieldActorSetSpriteColor(fdActorGetById(id),
                                           SPRITE_COLOR_NORMAL);
                slSynch(2);
                scFieldActorSetSpriteColor(fdActorGetById(id),
                                           SPRITE_COLOR_WHITE);
                slSynch(4);
                scFieldActorSetSpriteColor(fdActorGetById(id),
                                           SPRITE_COLOR_NORMAL);
                scDustScatter(0);
                fdScriptSetFlag(flag);
            }
            else if (!fdScriptGetFlag(flag + 1))
            {
                leader->motionFlags = 0;
                fdScriptPlaySound(SE_PUSH);
                fdMapGridSetShake(1, 4, 1);
                scDustScatter(0);
                slSynch(8);
                fdActorSelectAnimation(target, 2);
                fdLeaderSetMetatileShapeAt(-2, target->layer);
                scDustScatter(1);
                slSynch(16);
                fdLeaderSetMetatileShapeAt(-2, target->layer);
                slSynch(4);
                fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
                slSynch(8);
                leader->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
                slSynch(5);
                fdActorSetPosAndResetMotion(target, 0, 0, 0);
                slSynch(2);
                fdScriptPlaySound(SE_THUMP);
                scMagmaRockSpawnDustRing();
                slSynch(20);
                fdScriptSetFlag(flag + 1);
            }
        }
        scMagmaRockEndScript();
        return;
    }
}

// Unused: a crumbling pillar named in the (actor, flag) table gives way with a
// shake, dust and a thump.
static UNUSED void scMagmaRockCrumblePillar(MAGMA_ROCK_CRUMBLING_PILLAR *entry,
                                            Sint32                       id)
{
    ACTOR *target;
    Sint32 flag;
    Sint32 nextFlag;

    target = fdActorGet(id);
    while (entry->id != ACTOR_LIST_END)
    {
        if (entry->id != id)
        {
            entry++;
            continue;
        }
        flag = entry->flags;
        fdScriptStart();
        nextFlag = flag + 1;
        if (fdScriptGetFlag(nextFlag) == 0)
        {
            fdScriptPlaySound(SE_PUSH);
            fdMapGridSetShake(1, 4, 1);
            scDustScatter(0);
            slSynch(8);
            fdActorSelectAnimation(target, 2);
            fdActorSetMetatileShape(-4, target->layer, id);
            scDustScatter(1);
            slSynch(16);
            fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
            slSynch(8);
            scFieldActorSetPosAndResetMotion(target, 0, 0, 0);
            slSynch(2);
            fdScriptPlaySound(SE_THUMP);
            scMagmaRockSpawnDustRing();
            slSynch(20);
            fdScriptSetFlag(flag);
            fdScriptSetFlag(nextFlag);
        }
        scMagmaRockEndScript();
        return;
    }
}

#include "shared/pillar_take_out_of_play.c"

#include "shared/pillar_restore.c"
#include "shared/actor_take_place_of.c"

// Unused: stepping onto a crumbling floor: the first time it shakes and cracks,
// the second time it gives way with the leader.
static UNUSED void scMagmaRockStepOnTrap(Uint16 *list)
{
    ACTOR *leader;
    ACTOR *firstPlaced;
    ACTOR *target;
    FIXED  pos[3];

    if (fdTryJumpForward() != 0)
        return;
    leader      = fdActorGetById(MainRoutineStateWork.leaderActorId);
    firstPlaced = fdActorGetById(ACTOR_FIRST_PLACED);
    pos[0]      = leader->x.fixed;
    pos[1]      = leader->y.fixed;
    pos[2]      = leader->z.fixed;
    target      = fdActorFindAtMetatile(pos, 0);
    if (target == NULL)
        return;
    while (*list != ACTOR_LIST_END)
    {
        Uint32 id = list[0];

        if (fdActorGetById(id) != target)
        {
            list += 2;
            continue;
        }
        {
            Sint32 flag = list[1];

            fdScriptStart();
            if (!fdScriptGetFlag(flag))
            {
                fdActorSelectAnimation(firstPlaced, 1);
                scActorTakePlaceOf(firstPlaced, target);
                slSynch(1);
                fdScriptPlaySound(SE_CHEST_CLOSE);
                scFieldActorSetSpriteColor(fdActorGetById(ACTOR_FIRST_PLACED),
                                           SPRITE_COLOR_WHITE);
                slSynch(2);
                fdActorSelectAnimation(firstPlaced, 0);
                fdActorCopyGraphics(id, ACTOR_FIRST_PLACED + 1);
                scFieldActorSetSpriteColor(fdActorGetById(ACTOR_FIRST_PLACED),
                                           SPRITE_COLOR_NORMAL);
                slSynch(2);
                scFieldActorSetSpriteColor(fdActorGetById(ACTOR_FIRST_PLACED),
                                           SPRITE_COLOR_WHITE);
                slSynch(4);
                scFieldActorSetSpriteColor(fdActorGetById(ACTOR_FIRST_PLACED),
                                           SPRITE_COLOR_NORMAL);
                scDustScatter(0);
                scActorTakePlaceOf(target, firstPlaced);
                slSynch(1);
                fdScriptSetFlag(flag);
            }
            else if (!fdScriptGetFlag(flag + 1))
            {
                Uint8 *motionFlags;

                fdActorSelectAnimation(firstPlaced, 0);
                scActorTakePlaceOf(firstPlaced, target);
                slSynch(1);
                motionFlags  = &leader->motionFlags;
                *motionFlags = 0;
                fdScriptPlaySound(SE_PUSH);
                fdMapGridSetShake(1, 4, 1);
                scDustScatter(0);
                slSynch(8);
                fdActorSelectAnimation(firstPlaced, 2);
                fdLeaderSetMetatileShapeAt(-2, target->layer);
                scDustScatter(1);
                slSynch(16);
                fdLeaderSetMetatileShapeAt(-2, target->layer);
                slSynch(4);
                fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
                slSynch(8);
                *motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
                slSynch(5);
                fdActorSetPosAndResetMotion(firstPlaced, 0, 0, 0);
                slSynch(2);
                fdScriptPlaySound(SE_THUMP);
                scMagmaRockSpawnDustRing();
                slSynch(20);
                fdScriptSetFlag(flag + 1);
            }
            scMagmaRockEndScript();
            return;
        }
    }
}

#include "shared/field_effect_advance_motion_priority.c"
#include "shared/dust_scatter.c"

// Throws a ring of dust clouds out from Felix as he lands with a crumbled
// pillar.
static void scMagmaRockSpawnDustRing(void)
{
    ACTOR        *leader;
    FIELD_EFFECT *effect;
    void         *state;
    Uint32        i;
    Sint32        angle;

    leader = fdActorGet(MainRoutineStateWork.leaderActorId);
    if (leader == NULL)
        return;
    state = 0;
    for (i = 0; i <= DUST_RING_PUFFS; i++)
    {
        effect = (FIELD_EFFECT *)scFieldActorCreate(SPRITE_DUST_CLOUD,
                                                    leader->x.fixed,
                                                    leader->y.fixed,
                                                    leader->z.fixed);
        if (effect != NULL)
        {
            state = fdSpriteShareVRAMCacheEntry(effect->sprite, state);
            effect->motionFlags    = 0;
            effect->collisionFlags = 0;
            fdActorSetSpriteFlags((ACTOR *)effect, 0);
            fdActorSelectAnimation(effect, 2);
            fdActorStartScript(effect, DustBurstScript);
            angle               = i * (TRIG_TURN / DUST_RING_PUFFS);
            effect->velocity.x  = slCos(angle);
            effect->velocity.y  = 0;
            effect->velocity.z  = slSin(angle);
            effect->velocity.x += effect->velocity.x >> 1;
            effect->velocity.x +=
                (slRandomBelow(toFIXED(3) / 4)) - toFIXED(3) / 8;
            effect->velocity.z +=
                (slRandomBelow(toFIXED(3) / 8)) - toFIXED(3) / 16;
            effect->spin = (slRandomBelow(TRIG_TURN / 16)) - TRIG_TURN / 32;
            effect->scaleRateX = 0;
            effect->scaleRateY = 0;
            effect->update     = scEffectAdvanceMotionAtLeaderPriority;
            effect->sprite->image.priority = leader->sprite->image.priority;
        }
    }
}

Sint32 fdMapGetTerrainHeight(Sint32 layer, Sint32 x, Sint32 z);

#include "shared/actor_set_metatile_shape.c"
#include "shared/leader_set_metatile_shape.c"
#include "shared/particle_update_falling.c"

// Drops count rocks from (x, y, z), each flung out at a random angle.
static void scMagmaRockDropRocks(Sint32 x, Sint32 y, Sint32 z, Sint32 count)
{
    ROCK_STATE *state;
    Sint32      i;

    state = RamHeapSlots->menuState;
    if (count > 0)
    {
        i = count;
        do
        {
            ROCK  *rock;
            Sint32 angle = slRandom();

            rock         = &state->rocks[state->next];
            rock->timer  = 0;
            rock->pos[0] = x;
            rock->pos[1] = y;
            rock->pos[2] = z;
            scFieldVectorAddPolarOffsetFX(
                slRandom() * 8 + toFIXED(8), angle, rock->pos);
            rock->velocity[0] = 0;
            rock->velocity[1] = toFIXED(5);
            rock->velocity[2] = 0;
            scFieldVectorAddPolarOffsetFX(
                slRandom() * 2 + toFIXED(2), angle, rock->velocity);
            {
                Sint32 mask = ROCK_COUNT - 1;

                state->next = (state->next + 1) & mask;
            }
            i--;
        } while (i != 0);
    }
}

// The overlay's import stub to the tagged LZ decompressor.
void        slImportDecompressTaggedLZ(void *entry, void *dest);

// Starts the falling rocks: loads their picture, prepares a small sprite for
// each rock and adds the event that draws them.
static void scMagmaRockStartFallingRocks(void)
{
    ROCK_STATE *state = slHeapSlotAllocate(HEAP_SLOT_MENU, sizeof(ROCK_STATE));
    Sint32      entry;
    Sint32      tile;
    Sint32      i;
    ROCK       *rock;
    EFFECT_SPR *sprite;

    slImportDecompressTaggedLZ(slResourceGetTableEntry(RESOURCE_FALLING_ROCK),
                               state);
    entry           = slVRAMCacheFindFreeEntry();
    tile            = mnVRAMLoad(entry, sizeof(state->tiles), state);
    state->tileBase = tile;
    state->resource = entry;
    rock            = state->rocks;
    for (i = 0; i < ROCK_COUNT; i++)
    {
        sprite = &state->sprites[i];
        fdEffectSpriteInit(sprite, 8, 8, OBJ_SIZE_16X16, tile);
        sprite->oam.fullColor = 1;
        sprite->oam.palette   = SPRITE_COLOR_NORMAL;
        sprite->oam.priority  = 0;
        sprite->depth         = OAM_DEPTH_WINDOW;
        rock->timer           = -1;
        rock++;
    }
    state->next = 0;
    slSetTickEvent(scParticleUpdateFalling, EVENT_PASS_TICK);
}

// clang-format off

// The pillars Move pushes at the entrance, ended by -1.
static Sint16 MagmaRockEntrancePillars[] = {
    ACTOR_ENTRANCE_PILLAR_A, ACTOR_ENTRANCE_PILLAR_B, -1,
};

// The entrance's statues (scStatueFindUnderBurst): each row a statue, the metatile Burst finds it
// by and the cap its flame column raises (-1 for none), ended by -1.
static Sint16 MagmaRockEntranceStatues[] = {
    ACTOR_ENTRANCE_COLUMN_STATUE, METATILE_BEHAVIOR_MAGMA_ROCK_COLUMN_STATUE_A,
        ACTOR_ENTRANCE_STATUE_CAP,
    ACTOR_ENTRANCE_FIRING_STATUE, METATILE_BEHAVIOR_MAGMA_ROCK_FIRING_STATUE, -1,
    -1,
};

// The pillars Move pushes on the cliff's high west level, ended by -1.
static Sint16 MagmaRockCliffHighWestPillars[] = {
    ACTOR_HIGH_WEST_PILLAR_A, ACTOR_HIGH_WEST_PILLAR_B, -1,
};

// The high west level's statues, as MagmaRockEntranceStatues.
static Sint16 MagmaRockCliffHighWestStatues[] = {
    ACTOR_HIGH_WEST_FIRING_STATUE, METATILE_BEHAVIOR_MAGMA_ROCK_FIRING_STATUE, -1,
    -1,
};

// The high west level's crumbling pillars: (actor, flag) rows ended by -1, the flag set once the
// pillar has cracked and the next once it has fallen.
static Sint16 MagmaRockCrumblingPillars[] = {
    ACTOR_CRUMBLING_PILLAR_A, FLAG_CRUMBLING_PILLAR_A_CRACKED,
    ACTOR_CRUMBLING_PILLAR_B, FLAG_CRUMBLING_PILLAR_B_CRACKED,
    -1,
};

// The high east level's statues, as MagmaRockEntranceStatues.
static Sint16 MagmaRockCliffHighEastStatues[] = {
    ACTOR_HIGH_EAST_COLUMN_STATUE_A, METATILE_BEHAVIOR_MAGMA_ROCK_COLUMN_STATUE_A,
        ACTOR_HIGH_EAST_STATUE_CAP_A,
    ACTOR_HIGH_EAST_COLUMN_STATUE_B, METATILE_BEHAVIOR_MAGMA_ROCK_COLUMN_STATUE_B,
        ACTOR_HIGH_EAST_STATUE_CAP_B,
    -1,
};

// The pillars Move pushes on the high east level, ended by -1.
static Sint16 MagmaRockCliffHighEastPillars[] = {
    ACTOR_HIGH_EAST_PILLAR, -1,
};

// The low west level's statues, as MagmaRockEntranceStatues.
static Sint16 MagmaRockCliffLowWestStatues[] = {
    ACTOR_LOW_WEST_COLUMN_STATUE_A, METATILE_BEHAVIOR_MAGMA_ROCK_COLUMN_STATUE_A,
        ACTOR_LOW_WEST_STATUE_CAP_A,
    ACTOR_LOW_WEST_COLUMN_STATUE_B, METATILE_BEHAVIOR_MAGMA_ROCK_COLUMN_STATUE_B,
        ACTOR_LOW_WEST_STATUE_CAP_B,
    -1,
};

// The pillars Move pushes on the low west level, ended by -1.
static Sint16 MagmaRockCliffLowWestPillars[] = {
    ACTOR_LOW_WEST_PILLAR, -1,
};

// The pillars Move pushes on the low east level, ended by -1.
static Sint16 MagmaRockCliffLowEastPillars[] = {
    ACTOR_LOW_EAST_PILLAR_A, ACTOR_LOW_EAST_PILLAR_B, -1,
};

// The low east level's statues, as MagmaRockEntranceStatues.
static Sint16 MagmaRockCliffLowEastStatues[] = {
    ACTOR_LOW_EAST_FIRING_STATUE_A, METATILE_BEHAVIOR_MAGMA_ROCK_FIRING_STATUE, -1,
    ACTOR_LOW_EAST_COLUMN_STATUE, METATILE_BEHAVIOR_MAGMA_ROCK_COLUMN_STATUE_A,
        ACTOR_LOW_EAST_STATUE_CAP,
    ACTOR_LOW_EAST_FIRING_STATUE_B, METATILE_BEHAVIOR_MAGMA_ROCK_FIRING_STATUE_B, -1,
    -1,
};

// The statue on the top, as MagmaRockEntranceStatues.
static Sint16 MagmaRockSummitStatues[] = {
    ACTOR_SUMMIT_STATUE, METATILE_BEHAVIOR_MAGMA_ROCK_SUMMIT_STATUE, -1,
    -1, 0,
};

#include "shared/dust_scatter_script.c"

#include "shared/dust_burst_script.c"

const Sint32 *FieldEffectDurationScripts[] = {
    FieldEffectShortScript,
    FieldEffectMediumScript,
    FieldEffectLongScript,
};

#include "shared/scene_entrances_default.c"

// The exit regions of the entrance.
static SCENE_REGION MagmaRockRegions[] = {
    {240, 328, 352, 256, 344, 368, CONDITION_ALWAYS, MAGMA_ROCK_ENTRANCE_MAGMA_ROCK_CLIFF_WEST},
    {448, 328, 352, 464, 344, 368, CONDITION_ALWAYS, MAGMA_ROCK_ENTRANCE_MAGMA_ROCK_CLIFF_EAST},
    {SCENE_TABLE_END},
};

// The exit regions of the cliff.
static SCENE_REGION MagmaRockCliffRegions[] = {
    {272, 56, 576, 288, 72, 592, CONDITION_ALWAYS, EXIT_HIGH_WEST_DOWN_A},
    {352, 40, 560, 368, 56, 576, CONDITION_ALWAYS, EXIT_HIGH_WEST_DOWN_B},
    {752, 512, 536, 768, 528, 552, CONDITION_ALWAYS, MAGMA_ROCK_CLIFF_MAGMA_ROCK_SUMMIT_WEST},
    {784, 80, 592, 800, 96, 608, CONDITION_ALWAYS, EXIT_HIGH_EAST_DOWN},
    {896, 512, 528, 912, 528, 544, CONDITION_ALWAYS, MAGMA_ROCK_CLIFF_MAGMA_ROCK_SUMMIT_EAST_B},
    {272, 48, 576, 288, 64, 592, CONDITION_ALWAYS, EXIT_LOW_WEST_UP_A},
    {352, 32, 560, 368, 48, 576, CONDITION_ALWAYS, EXIT_LOW_WEST_UP_B},
    {784, 56, 592, 800, 72, 608, CONDITION_ALWAYS, EXIT_LOW_EAST_UP},
    {752, -344, 672, 768, -328, 688,
     CONDITION_ALWAYS, MAGMA_ROCK_CLIFF_MAGMA_ROCK_ENTRANCE_WEST},
    {976, -344, 672, 992, -328, 688,
     CONDITION_ALWAYS, MAGMA_ROCK_CLIFF_MAGMA_ROCK_ENTRANCE_EAST},
    {SCENE_TABLE_END},
};

// The exit regions of the top.
static SCENE_REGION MagmaRockSummitRegions[] = {
    {240, -56, 448, 256, -40, 464, CONDITION_ALWAYS, MAGMA_ROCK_SUMMIT_MAGMA_ROCK_CLIFF_WEST},
    {384, -56, 448, 400, -40, 464, CONDITION_ALWAYS, MAGMA_ROCK_SUMMIT_MAGMA_ROCK_CLIFF_EAST_B},
    {416, -128, 448, 432, -112, 464,
     CONDITION_ALWAYS, MAGMA_ROCK_SUMMIT_TO_MAGMA_ROCK_CLIFF_EAST_A},
    {SCENE_TABLE_END},
};

Uint32 SceneExits[] = {
    SCENE_EXITS(MagmaRockEntrance),
    SCENE_EXIT(MAGMA_ROCK_ENTRANCE_WORLD_MAP, WorldMap, WORLD_MAP_MAGMA_ROCK_ENTRANCE),
    SCENE_EXIT(MAGMA_ROCK_ENTRANCE_MAGMA_ROCK_INSIDE_EMBER_STONE,
               MagmaRockInsideEmberStone,
               MAGMA_ROCK_INSIDE_EMBER_STONE_MAGMA_ROCK_ENTRANCE),
    SCENE_EXIT(MAGMA_ROCK_ENTRANCE_MAGMA_ROCK_CLIFF_WEST,
               MagmaRockCliff,
               MAGMA_ROCK_CLIFF_MAGMA_ROCK_ENTRANCE_WEST),
    SCENE_EXIT(MAGMA_ROCK_ENTRANCE_MAGMA_ROCK_CLIFF_EAST,
               MagmaRockCliff,
               MAGMA_ROCK_CLIFF_MAGMA_ROCK_ENTRANCE_EAST),
    SCENE_EXITS(MagmaRockCliff),
    SCENE_EXIT(EXIT_HIGH_WEST_DOWN_A, MagmaRockCliff, ENTRANCE_LOW_WEST_FROM_ABOVE_A),
    SCENE_EXIT(EXIT_HIGH_WEST_DOWN_B, MagmaRockCliff, ENTRANCE_LOW_WEST_FROM_ABOVE_B),
    SCENE_EXIT(EXIT_HIGH_WEST_TO_HIGH_EAST, MagmaRockCliff, ENTRANCE_HIGH_EAST_FROM_HIGH_WEST),
    SCENE_EXIT(EXIT_HIGH_EAST_TO_HIGH_WEST, MagmaRockCliff, ENTRANCE_HIGH_WEST_FROM_HIGH_EAST),
    SCENE_EXIT(MAGMA_ROCK_CLIFF_MAGMA_ROCK_SUMMIT_WEST,
               MagmaRockSummit,
               MAGMA_ROCK_SUMMIT_MAGMA_ROCK_CLIFF_WEST),
    SCENE_EXIT(MAGMA_ROCK_CLIFF_MAGMA_ROCK_SUMMIT_EAST_A,
               MagmaRockSummit,
               MAGMA_ROCK_SUMMIT_MAGMA_ROCK_CLIFF_EAST_B),
    SCENE_EXIT(EXIT_HIGH_EAST_DOWN, MagmaRockCliff, ENTRANCE_LOW_EAST_FROM_ABOVE),
    SCENE_EXIT(MAGMA_ROCK_CLIFF_MAGMA_ROCK_SUMMIT_EAST_B,
               MagmaRockSummit,
               MAGMA_ROCK_SUMMIT_MAGMA_ROCK_CLIFF_EAST_B),
    SCENE_EXIT(EXIT_LOW_WEST_UP_A, MagmaRockCliff, ENTRANCE_HIGH_WEST_FROM_BELOW_A),
    SCENE_EXIT(EXIT_LOW_WEST_UP_B, MagmaRockCliff, ENTRANCE_HIGH_WEST_FROM_BELOW_B),
    SCENE_EXIT(EXIT_LOW_WEST_TO_LOW_EAST_A, MagmaRockCliff, ENTRANCE_LOW_EAST_FROM_LOW_WEST_A),
    SCENE_EXIT(EXIT_LOW_WEST_TO_LOW_EAST_B, MagmaRockCliff, ENTRANCE_LOW_EAST_FROM_LOW_WEST_B),
    SCENE_EXIT(EXIT_LOW_EAST_TO_LOW_WEST_A, MagmaRockCliff, ENTRANCE_LOW_WEST_FROM_LOW_EAST_A),
    SCENE_EXIT(EXIT_LOW_EAST_UP, MagmaRockCliff, ENTRANCE_HIGH_EAST_FROM_BELOW),
    SCENE_EXIT(EXIT_LOW_EAST_TO_LOW_WEST_B, MagmaRockCliff, ENTRANCE_LOW_WEST_FROM_LOW_EAST_B),
    SCENE_EXIT(MAGMA_ROCK_CLIFF_MAGMA_ROCK_ENTRANCE_WEST,
               MagmaRockEntrance,
               MAGMA_ROCK_ENTRANCE_MAGMA_ROCK_CLIFF_WEST),
    SCENE_EXIT(MAGMA_ROCK_CLIFF_MAGMA_ROCK_ENTRANCE_EAST,
               MagmaRockEntrance,
               MAGMA_ROCK_ENTRANCE_MAGMA_ROCK_CLIFF_EAST),
    SCENE_EXITS(MagmaRockSummit),
    SCENE_EXIT(MAGMA_ROCK_SUMMIT_MAGMA_ROCK_CLIFF_WEST,
               MagmaRockCliff,
               MAGMA_ROCK_CLIFF_MAGMA_ROCK_SUMMIT_WEST),
    SCENE_EXIT(MAGMA_ROCK_SUMMIT_MAGMA_ROCK_CLIFF_EAST_B,
               MagmaRockCliff,
               MAGMA_ROCK_CLIFF_MAGMA_ROCK_SUMMIT_EAST_B),
    SCENE_EXIT(MAGMA_ROCK_SUMMIT_MAGMA_ROCK_INSIDE_ENTRANCE,
               MagmaRockInsideEntrance,
               MAGMA_ROCK_INSIDE_ENTRANCE_MAGMA_ROCK_SUMMIT),
    SCENE_EXIT(MAGMA_ROCK_SUMMIT_TO_MAGMA_ROCK_CLIFF_EAST_A,
               MagmaRockCliff,
               MAGMA_ROCK_CLIFF_MAGMA_ROCK_SUMMIT_EAST_A),
    SCENE_EXITS_END,
};

// The actors placed at the entrance.
static ACTOR_PLACE MagmaRockPlacements[] = {
    {SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     1, 0, 0, FACING_NORTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_WIND_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     2, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     3, 0, 0, FACING_NORTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_BURST_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     4, 0, 0, FACING_NORTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_WIND_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     5, 0, 0, FACING_WEST, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_WIND_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
     6, 0, 0, FACING_EAST, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_WIND_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
     7, 0, 0, FACING_WEST, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_BURST_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     8, 0, 0, FACING_NORTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_BURST_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     9, 0, 0, FACING_NORTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_BURST_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     10, 0, 0, FACING_NORTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_BURST_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     11, 0, 0, FACING_NORTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_ROUND_BOULDER, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     12, 0, 0, FACING_NORTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STATUE_CAP, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     2, 0, 0, FACING_NORTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    ACTOR_PLACEMENT(SPRITE_FLAME_PUFF, CONDITION_ALWAYS, 7,
                    8, 0, 8, FACING_WEST, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

// The actors placed in the cliff's high west level.
static ACTOR_PLACE MagmaRockCliffHighWestPlacements[] = {
    {SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     1, 0, 0, FACING_NORTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_BURST_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     2, 0, 0, FACING_NORTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_BURST_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     3, 0, 0, FACING_NORTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     4, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     5, 0, 0, FACING_SOUTH, TALK_FACING_KEEP,
     ACTOR_PLACEMENT_AT_SCENE_POINT | ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE},
    {SPRITE_WIND_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     6, 0, 0, FACING_EAST, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_BURST_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     7, 0, 0, FACING_NORTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     8, 0, 0, FACING_NORTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SCENE_TABLE_END},
};

// The actors placed in the cliff's high east level.
static ACTOR_PLACE MagmaRockCliffHighEastPlacements[] = {
    {SPRITE_WIND_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
     9, 0, 0, FACING_EAST, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_WIND_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
     10, 0, 0, FACING_WEST, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_WIND_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
     9, 0, 0, FACING_EAST, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_WIND_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
     10, 0, 0, FACING_WEST, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_WIND_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
     9, 0, 0, FACING_EAST, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_WIND_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
     10, 0, 0, FACING_WEST, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_WIND_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     11, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STATUE_CAP, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     11, 0, 0, FACING_NORTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     12, 0, 0, FACING_NORTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_WIND_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     13, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STATUE_CAP, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     13, 0, 0, FACING_NORTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    ACTOR_PLACEMENT(SPRITE_FLAME_PUFF, CONDITION_ALWAYS, 7,
                    8, 0, 8, FACING_WEST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_FLAME_PUFF, CONDITION_ALWAYS, 7,
                    8, 0, 8, FACING_WEST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_FLAME_PUFF, CONDITION_ALWAYS, 7,
                    8, 0, 8, FACING_WEST, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

// The actors placed in the cliff's low west level.
static ACTOR_PLACE MagmaRockCliffLowWestPlacements[] = {
    {SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     14, 0, 0, FACING_NORTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_WIND_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     15, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STATUE_CAP, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     15, 0, 0, FACING_NORTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_WIND_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     16, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STATUE_CAP, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     16, 0, 0, FACING_NORTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     17, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     18, 0, 0, FACING_SOUTH, TALK_FACING_KEEP,
     ACTOR_PLACEMENT_AT_SCENE_POINT | ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE},
    {SCENE_TABLE_END},
};

// The actors placed in the cliff's low east level.
static ACTOR_PLACE MagmaRockCliffLowEastPlacements[] = {
    {SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     19, 0, 0, FACING_NORTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     20, 0, 0, FACING_NORTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_BURST_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     21, 0, 0, FACING_NORTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_WIND_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
     22, 0, 0, FACING_WEST, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_WIND_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     23, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STATUE_CAP, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     23, 0, 0, FACING_NORTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_BURST_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     24, 0, 0, FACING_NORTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_WIND_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
     25, 0, 0, FACING_WEST, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_SPROUT, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
     26, 0, 0, FACING_NORTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_SPROUT, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
     27, 0, 0, FACING_NORTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_SPROUT, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
     28, 0, 0, FACING_NORTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SCENE_TABLE_END},
};

// The actors placed on the top.
static ACTOR_PLACE MagmaRockSummitPlacements[] = {
    {SPRITE_GREAT_FIRE, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
     1, 0, 0, FACING_NORTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_WIND_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
     2, 0, 0, FACING_WEST, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SCENE_TABLE_END},
};
// clang-format on

// The cues of the entrance.
static CUE MagmaRockCues[] = {
    {CUE_EXIT,
     MAGMA_ROCK_ENTRANCE_WORLD_MAP, CONDITION_ALWAYS,
     MAGMA_ROCK_ENTRANCE_WORLD_MAP},
    {STEP_CUE_WALKING | STEP_CUE_FLAG_QUICK | FACING_NORTH,
     METATILE_BEHAVIOR_MAGMA_ROCK_CAVE_DOOR, FLAG_CAVE_DOOR_USED,
     SCRIPT_REF(scMagmaRockEnterCave)},
    {CUE_STEP,
     METATILE_BEHAVIOR_MAGMA_ROCK_CAVE_DOOR, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockResetCaveDoor)},
    {PSYNERGY_ON_ACTOR(ABILITY_LIFT),
     ACTOR_ENTRANCE_BOULDER, CONDITION_ALWAYS,
     0},
    {CUE_PUSH, 0, CONDITION_ALWAYS, SCRIPT_REF(scMagmaRockStartPushingPillar)},
    {CUE_PUSHED,
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_ENTRANCE_PILLAR_A, FLAG_ENTRANCE_PILLAR_A_PUSHED,
     SCRIPT_REF(scMagmaRockStartPushingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_ENTRANCE_PILLAR_A, FLAG_ENTRANCE_PILLAR_A_PUSHED,
     SCRIPT_REF(scMagmaRockFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_ENTRANCE_PILLAR_B, FLAG_ENTRANCE_PILLAR_B_PUSHED,
     SCRIPT_REF(scMagmaRockStartPushingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_ENTRANCE_PILLAR_B, FLAG_ENTRANCE_PILLAR_B_PUSHED,
     SCRIPT_REF(scMagmaRockFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_MAGMA_ROCK_CRACKED_PILLAR_A, FLAG_CRACKED_PILLAR_A_BURST,
     SCRIPT_REF(MagmaRockBurstCrackedPillarA)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_MAGMA_ROCK_CRACKED_PILLAR_B, FLAG_CRACKED_PILLAR_B_BURST,
     SCRIPT_REF(MagmaRockBurstCrackedPillarB)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_MAGMA_ROCK_CRACKED_PILLAR_C, FLAG_CRACKED_PILLAR_C_BURST,
     SCRIPT_REF(MagmaRockBurstCrackedPillarC)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_MAGMA_ROCK_CRACKED_PILLAR_D, FLAG_CRACKED_PILLAR_D_BURST,
     SCRIPT_REF(MagmaRockBurstCrackedPillarD)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_MAGMA_ROCK_CRACKED_PILLAR_E, FLAG_CRACKED_PILLAR_E_BURST,
     SCRIPT_REF(MagmaRockBurstCrackedPillarE)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_FIRST),
     METATILE_BEHAVIOR_MAGMA_ROCK_FIRING_STATUE, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockResolveBeforeBurst)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_MAGMA_ROCK_FIRING_STATUE, FLAG_FIRE_BURST_PLAYING,
     SCRIPT_REF(scMagmaRockTargetStatue)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_MAGMA_ROCK_FIRING_STATUE, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockBurstCrackedPillar)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_AFTER_CAST),
     METATILE_BEHAVIOR_MAGMA_ROCK_FIRING_STATUE, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockFireStatue)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_FIRST),
     METATILE_BEHAVIOR_MAGMA_ROCK_COLUMN_STATUE_A, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockResolveBeforeBurst)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_MAGMA_ROCK_COLUMN_STATUE_A, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockTargetStatue)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_AFTER_CAST),
     METATILE_BEHAVIOR_MAGMA_ROCK_COLUMN_STATUE_A, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockIgniteStatue)},
    {CUE_TABLE_END},
};

// The cues of the cliff's high west level.
static CUE MagmaRockCliffHighWestCues[] = {
    {CUE_EXIT,
     EXIT_HIGH_WEST_TO_HIGH_EAST, CONDITION_ALWAYS,
     EXIT_HIGH_WEST_TO_HIGH_EAST},
    {STEP_CUE_WALKING,
     METATILE_BEHAVIOR_MAGMA_ROCK_CRUMBLING_PILLAR, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockCheckCrumblingPillars)},
    {CUE_PUSH, 0, CONDITION_ALWAYS, SCRIPT_REF(scMagmaRockStartPushingPillar)},
    {CUE_PUSHED,
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_HIGH_WEST_PILLAR_A, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockStartPushingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_HIGH_WEST_PILLAR_A, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_HIGH_WEST_PILLAR_B, FLAG_HIGH_WEST_PILLAR_B_PUSHED,
     SCRIPT_REF(scMagmaRockStartPushingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_HIGH_WEST_PILLAR_B, FLAG_HIGH_WEST_PILLAR_B_PUSHED,
     SCRIPT_REF(scMagmaRockFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_MAGMA_ROCK_CRACKED_PILLAR_A, FLAG_CRACKED_PILLAR_A_BURST,
     SCRIPT_REF(MagmaRockBurstCrackedPillarA)},
    {CUE_STEP,
     METATILE_BEHAVIOR_MAGMA_ROCK_BESIDE_HIGH_WEST_STATUE, FLAG_HIGH_WEST_STATUE_READY,
     SCRIPT_REF(scMagmaRockReadyHighWestStatue)},
    {CUE_STEP,
     METATILE_BEHAVIOR_MAGMA_ROCK_PAST_HIGH_WEST_STATUE, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockResetHighWestStatue)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_FIRST),
     METATILE_BEHAVIOR_MAGMA_ROCK_FIRING_STATUE, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockResolveBeforeBurst)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_MAGMA_ROCK_FIRING_STATUE, FLAG_FIRE_BURST_PLAYING,
     SCRIPT_REF(scMagmaRockTargetStatue)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_MAGMA_ROCK_FIRING_STATUE, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockBurstCrackedPillar)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_AFTER_CAST),
     METATILE_BEHAVIOR_MAGMA_ROCK_FIRING_STATUE, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockFireStatue)},
    {CUE_TABLE_END},
};

// The cues of the cliff's high east level.
static CUE MagmaRockCliffHighEastCues[] = {
    {CUE_EXIT,
     EXIT_HIGH_EAST_TO_HIGH_WEST, CONDITION_ALWAYS,
     EXIT_HIGH_EAST_TO_HIGH_WEST},
    {CUE_PUSH, 0, CONDITION_ALWAYS, SCRIPT_REF(scMagmaRockStartPushingPillar)},
    {CUE_PUSHED,
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_HIGH_EAST_PILLAR, FLAG_HIGH_EAST_PILLAR_PUSHED,
     SCRIPT_REF(scMagmaRockStartPushingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_HIGH_EAST_PILLAR, FLAG_HIGH_EAST_PILLAR_PUSHED,
     SCRIPT_REF(scMagmaRockFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_FIRST),
     METATILE_BEHAVIOR_MAGMA_ROCK_COLUMN_STATUE_A, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockResolveBeforeBurst)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_MAGMA_ROCK_COLUMN_STATUE_A, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockTargetStatue)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_AFTER_CAST),
     METATILE_BEHAVIOR_MAGMA_ROCK_COLUMN_STATUE_A, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockIgniteStatue)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_FIRST),
     METATILE_BEHAVIOR_MAGMA_ROCK_COLUMN_STATUE_B, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockResolveBeforeBurst)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_MAGMA_ROCK_COLUMN_STATUE_B, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockTargetStatue)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_AFTER_CAST),
     METATILE_BEHAVIOR_MAGMA_ROCK_COLUMN_STATUE_B, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockIgniteStatue)},
    {CUE_RAISED,
     CUE_FIREBALL_HITS_LEADER, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockKnockLeaderOffWall)},
    {CUE_TABLE_END},
};

// The cues of the cliff's low west level.
static CUE MagmaRockCliffLowWestCues[] = {
    {CUE_EXIT,
     EXIT_LOW_WEST_TO_LOW_EAST_A, CONDITION_ALWAYS,
     EXIT_LOW_WEST_TO_LOW_EAST_A},
    {CUE_EXIT,
     EXIT_LOW_WEST_TO_LOW_EAST_B, CONDITION_ALWAYS,
     EXIT_LOW_WEST_TO_LOW_EAST_B},
    // Flag 8 comes after the party members' flags and no code sets it, so the
    // push always answers, as the low east level's does.
    {STEP_CUE_WALKING_INTO(FACING_EAST),
     METATILE_BEHAVIOR_MAGMA_ROCK_PILLAR_PUSH, 0x8,
     SCRIPT_REF(scMagmaRockPushPillarEast)},
    {CUE_PUSH, 0, CONDITION_ALWAYS, SCRIPT_REF(scMagmaRockStartPushingPillar)},
    {CUE_PUSHED,
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_LOW_WEST_PILLAR, FLAG_LOW_WEST_PILLAR_PUSHED,
     SCRIPT_REF(scMagmaRockStartPushingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_LOW_WEST_PILLAR, FLAG_LOW_WEST_PILLAR_PUSHED,
     SCRIPT_REF(scMagmaRockFinishPushingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_LASH),
     ACTOR_LOW_WEST_ROPE_EAST_POST, FLAG_LOW_WEST_ROPE_LASHED,
     0},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_FIRST),
     METATILE_BEHAVIOR_MAGMA_ROCK_COLUMN_STATUE_A, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockResolveBeforeBurst)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_MAGMA_ROCK_COLUMN_STATUE_A, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockTargetStatue)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_AFTER_CAST),
     METATILE_BEHAVIOR_MAGMA_ROCK_COLUMN_STATUE_A, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockIgniteStatue)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_FIRST),
     METATILE_BEHAVIOR_MAGMA_ROCK_COLUMN_STATUE_B, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockResolveBeforeBurst)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_MAGMA_ROCK_COLUMN_STATUE_B, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockTargetStatue)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_AFTER_CAST),
     METATILE_BEHAVIOR_MAGMA_ROCK_COLUMN_STATUE_B, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockIgniteStatue)},
    {CUE_TABLE_END},
};

// The cues of the cliff's low east level.
static CUE MagmaRockCliffLowEastCues[] = {
    {CUE_EXIT,
     EXIT_LOW_EAST_TO_LOW_WEST_A, CONDITION_ALWAYS,
     EXIT_LOW_EAST_TO_LOW_WEST_A},
    {CUE_EXIT,
     EXIT_LOW_EAST_TO_LOW_WEST_B, CONDITION_ALWAYS,
     EXIT_LOW_EAST_TO_LOW_WEST_B},
    {STEP_CUE_WALKING_INTO(FACING_WEST),
     METATILE_BEHAVIOR_MAGMA_ROCK_PILLAR_PUSH, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockPushPillarWest)},
    {CUE_PUSH, 0, CONDITION_ALWAYS, SCRIPT_REF(scMagmaRockStartPushingPillar)},
    {CUE_PUSHED,
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_LOW_EAST_PILLAR_A, FLAG_LOW_EAST_PILLAR_A_PUSHED,
     SCRIPT_REF(scMagmaRockStartPushingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_LOW_EAST_PILLAR_A, FLAG_LOW_EAST_PILLAR_A_PUSHED,
     SCRIPT_REF(scMagmaRockFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_LOW_EAST_PILLAR_B, FLAG_LOW_EAST_PILLAR_B_PUSHED,
     SCRIPT_REF(scMagmaRockStartPushingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_LOW_EAST_PILLAR_B, FLAG_LOW_EAST_PILLAR_B_PUSHED,
     SCRIPT_REF(scMagmaRockFinishPushingPillar)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_FIRST),
     METATILE_BEHAVIOR_MAGMA_ROCK_FIRING_STATUE, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockResolveBeforeBurst)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_MAGMA_ROCK_FIRING_STATUE, FLAG_FIRE_BURST_PLAYING,
     SCRIPT_REF(scMagmaRockTargetStatue)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_MAGMA_ROCK_FIRING_STATUE, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockBurstCrackedPillar)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_AFTER_CAST),
     METATILE_BEHAVIOR_MAGMA_ROCK_FIRING_STATUE, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockFireStatue)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_FIRST),
     METATILE_BEHAVIOR_MAGMA_ROCK_FIRING_STATUE_B, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockResolveBeforeBurst)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_MAGMA_ROCK_FIRING_STATUE_B, FLAG_FIRE_BURST_PLAYING,
     SCRIPT_REF(scMagmaRockTargetStatue)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_MAGMA_ROCK_FIRING_STATUE_B, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockBurstCrackedPillar)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_AFTER_CAST),
     METATILE_BEHAVIOR_MAGMA_ROCK_FIRING_STATUE_B, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockFireStatue)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_MAGMA_ROCK_CRACKED_PILLAR_B, FLAG_CRACKED_PILLAR_B_BURST,
     SCRIPT_REF(MagmaRockBurstCrackedPillarB)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_FIRST),
     METATILE_BEHAVIOR_MAGMA_ROCK_COLUMN_STATUE_A, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockResolveBeforeBurst)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_MAGMA_ROCK_COLUMN_STATUE_A, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockTargetStatue)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_AFTER_CAST),
     METATILE_BEHAVIOR_MAGMA_ROCK_COLUMN_STATUE_A, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockIgniteStatue)},
    {PSYNERGY_ON_ACTOR(ABILITY_GROWTH),
     ACTOR_LOW_EAST_SPROUT_A, FLAG_VINE_A_GROWN,
     SCRIPT_REF(scMagmaRockGrowVineA)},
    {PSYNERGY_ON_ACTOR(ABILITY_GROWTH),
     ACTOR_LOW_EAST_SPROUT_B, FLAG_VINE_B_GROWN,
     SCRIPT_REF(scMagmaRockGrowVineB)},
    {PSYNERGY_ON_ACTOR(ABILITY_GROWTH),
     ACTOR_LOW_EAST_SPROUT_C, FLAG_VINE_C_GROWN,
     SCRIPT_REF(scMagmaRockGrowVineC)},
    {CUE_TABLE_END},
};

// The cues of the top.
static CUE MagmaRockSummitCues[] = {
    {CUE_EXIT,
     MAGMA_ROCK_SUMMIT_MAGMA_ROCK_INSIDE_ENTRANCE, CONDITION_ALWAYS,
     MAGMA_ROCK_SUMMIT_MAGMA_ROCK_INSIDE_ENTRANCE},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_FIRST),
     METATILE_BEHAVIOR_MAGMA_ROCK_SUMMIT_STATUE, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockResolveBeforeBurst)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_MAGMA_ROCK_SUMMIT_STATUE, FLAG_FIRE_BURST_PLAYING,
     SCRIPT_REF(scMagmaRockTargetStatue)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_MAGMA_ROCK_SUMMIT_STATUE, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockBlastWayIn)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_AFTER_CAST),
     METATILE_BEHAVIOR_MAGMA_ROCK_SUMMIT_STATUE, CONDITION_ALWAYS,
     SCRIPT_REF(scMagmaRockFireStatue)},
    {CUE_TABLE_END},
};
