// The Ankohl Ruins, where Felix, once Gaia Rock has given him Sand, climbs
// through the old ruins to the Left Prong of the Trident of Ankohl lying on
// their top. Past the forest at the doorway, the first floor comes first:
// Whirlwind clears its weeds, some of which hide the way on, and Move pushes
// each of the seven stone faces in the north wall off its ledge to open the
// doorway behind it. On the second floor Move pushes the left half of a stone
// face against its right half and sand pours down into a slope. Move also
// pushes pillars aside, one by the Nut's chest, one on the third floor, three
// on the fourth floor and one on the fifth floor. In each of the two sand rooms
// a switch makes the great stone face in the north wall pour sand until the
// room is full, and a button on the far ledge, reached on the sand, opens the
// way on. On the fourth floor flowing sand carries Felix down a slide. On the
// third floor Move pushes the right half of the great face into place, its eyes
// glow, and stepping into its corridor sets it sliding down at Felix, who hides
// from it under the Sand. On the fifth floor Reveal shows a gap that Move
// pushes a half face into; it lands on the fourth floor, where Move pushes it
// against the other half and sand pours into a slope. From the fifth floor a
// way leads out onto the top of the ruins.
#include "fixes.h"
#if !FIX_FUNCTION_SIGNATURES
// Retail scInit passes an unused parameter through to scAnkohlRuinsInitSand.
#    define OWN_scInit
#endif

#include "field/actor_script.h"
#include "field/script.h"
#include "macros.h"

// One of the eight sprites the sand draws: where it starts, how the level moves
// it, and its OAM entry as slOAMAddSpriteAtDepthClamped takes it.
typedef struct ANKOHL_RUINS_SPR
{
    Sint32 x;
    Sint32 z;
    Sint32 y;
    Uint32 kind; // which way the level moves it
    Uint32 oam[3];
} ANKOHL_RUINS_SPR;

// Ankohl Ruins' sand (AnkohlRuinsSand): its sprites' VRAM cache entry, its
// level, map layer 1's offset before it rose, and its eight sprites.
typedef struct ANKOHL_RUINS_SPR_STATE
{
    Sint16           unused; // No code names it as the sand's; the entrance
                             // tests read through the type so that their load
                             // stays behind a store to the sand.
    Sint16           tile;   // The VRAM cache entry of the sprites' tiles.
    Sint32           level;  // 16.16 pixels the sand has risen.
    // Map layer 1's offset when the sand started, which the level is added to.
    FIXED            baseOffsetX;
    FIXED            baseOffsetY;
    ANKOHL_RUINS_SPR sprites[8];
} ANKOHL_RUINS_SPR_STATE;

// A block of metatiles the sand fills in Ankohl Ruins once its level reaches
// `level`: `width` by `height` metatiles from (`x`, `z`).
typedef struct ANKOHL_RUINS_SAND_ROW
{
    Uint8 level;
    Uint8 width;
    Uint8 height;
    Uint8 x;
    Uint8 z;
    Uint8 unused[3];
} ANKOHL_RUINS_SAND_ROW;

#include "flags.h"
#include "field/field_engine.h"
#include "scene/exits/ankohl_ruins.h"
#include "scene/exits/world_map.h"
#include "field/map_grid.h"
#include "edition.h"
#include "field/script_inline.h"

// The seven stone faces Move pushes off their ledge on the first floor, one
// flag a face; the macro takes the face's actor.
#define FLAG_STONE_FACE_A_MOVED 0x9d2
#define FLAG_STONE_FACE_MOVED(face)                                            \
    (FLAG_STONE_FACE_A_MOVED - ACTOR_STONE_FACE_A + (face))
// The ruins' weeds Whirlwind scatters, one flag a clump: the fourteen of the
// first floor from FLAG_FIRST_FLOOR_WEEDS_A_SCATTERED, the second floor's
// three, then the fourth floor's seven; the macros take the clump's actor.
#define FLAG_FIRST_FLOOR_WEEDS_A_SCATTERED  0x990
#define FLAG_SECOND_FLOOR_WEEDS_A_SCATTERED 0x99e
#define FLAG_FOURTH_FLOOR_WEEDS_A_SCATTERED 0x9a1
#define FLAG_FIRST_FLOOR_WEEDS_SCATTERED(weeds)                                \
    (FLAG_FIRST_FLOOR_WEEDS_A_SCATTERED - ACTOR_FIRST_FLOOR_WEEDS_A + (weeds))
#define FLAG_SECOND_FLOOR_WEEDS_SCATTERED(weeds)                               \
    (FLAG_SECOND_FLOOR_WEEDS_A_SCATTERED - ACTOR_SECOND_FLOOR_WEEDS_A + (weeds))
#define FLAG_FOURTH_FLOOR_WEEDS_SCATTERED(weeds)                               \
    (FLAG_FOURTH_FLOOR_WEEDS_A_SCATTERED - ACTOR_FOURTH_FLOOR_WEEDS_A + (weeds))
// The pillars Move has pushed to the end of their tracks: the one by the Nut's
// chest, the third floor's one, the fourth floor's three and the fifth floor's
// one.
#define FLAG_NUT_CHEST_PILLAR_MOVED           0x9c6
#define FLAG_THIRD_FLOOR_PILLAR_MOVED         0x9c7
#define FLAG_FOURTH_FLOOR_PILLAR_MOVED        0x9c8
#define FLAG_FOURTH_FLOOR_SECOND_PILLAR_MOVED 0x9c9
#define FLAG_FOURTH_FLOOR_THIRD_PILLAR_MOVED  0x9ca
#define FLAG_FIFTH_FLOOR_PILLAR_MOVED         0x9cb
// The halves of stone faces pushed into place: the fourth floor's two, the half
// pushed into the fifth floor's gap, the second floor's half, and the great
// face's right half.
#define FLAG_LEFT_FACE_HALF_PLACED            0x9d9
#define FLAG_RIGHT_FACE_HALF_PLACED           0x9da
#define FLAG_FACE_HALF_PUSHED_INTO_GAP        0x9db
#define FLAG_SECOND_FLOOR_FACE_HALF_PLACED    0x9dc
#define FLAG_GREAT_FACE_HALF_PLACED           0x9dd
// The doors the buttons on the sand rooms' far ledges open, the first room's
// and the second's.
#define FLAG_FIRST_SAND_DOOR_OPENED           0x9e2
#define FLAG_SECOND_SAND_DOOR_OPENED          0x9e3
// The sand rooms' switches pressed, for this visit: the sand is rising or has
// risen in each.
#define FLAG_FIRST_SAND_SWITCH_PRESSED        FLAG_SCENE_TEMP(0x02)
#define FLAG_SECOND_SAND_SWITCH_PRESSED       FLAG_SCENE_TEMP(0x03)
// Set while Reveal is up: the sand rooms stop trimming the sand's edge, and in
// every edition but the Japanese the fifth floor's gap lies open to a pushed
// half face.
#define FLAG_ANKOHL_RUINS_REVEAL_SHOWN        FLAG_SCENE_TEMP(0x05)
// Set once the great face has slid to the foot of its corridor, for this visit:
// the corridor stays closed behind it.
#define FLAG_GREAT_FACE_AT_REST               FLAG_SCENE_TEMP(0x01)
// Set once a sand room's sand has risen to the top, for this visit.
#define FLAG_SAND_ROOM_FULL                   FLAG_SCENE_TEMP(0x04)

// The metatile behaviours the rooms' cue tables answer: the foot of the great
// face's corridor and the metatile right in front of the face at its top; the
// sand rooms' switches and their far ledges' buttons; and the pit on the fifth
// floor Felix jumps down to the fourth floor.
enum
{
    METATILE_BEHAVIOR_GREAT_FACE_CORRIDOR_FOOT = 40,
    METATILE_BEHAVIOR_BEFORE_GREAT_FACE        = 41,
    METATILE_BEHAVIOR_FIRST_SAND_SWITCH        = 40,
    METATILE_BEHAVIOR_FIRST_SAND_DOOR_BUTTON   = 41,
    METATILE_BEHAVIOR_SECOND_SAND_SWITCH       = 42,
    METATILE_BEHAVIOR_SECOND_SAND_DOOR_BUTTON  = 43,
    METATILE_BEHAVIOR_PIT_TO_FOURTH_FLOOR      = 13
};

// The cues the rooms' code raises: the flowing sand carrying Felix off a ledge,
// and each sand room's next rise.
enum
{
    CUE_CARRIED_OFF_LEDGE = 66,
    CUE_RAISE_FIRST_SAND  = 68,
    CUE_RAISE_SECOND_SAND = 69
};

// The attribute bit that marks the metatiles whose sand flows south here
// (scAnkohlRuinsFlowWithSand); the field engine reads it elsewhere as
// MAP_METATILE_SECOND_ZONE.
#define MAP_METATILE_FLOWING_SAND MAP_METATILE_SECOND_ZONE

// The metatile column each pillar Move pushes stands in at its track's end,
// where its flag is set and the set-up places it again.
enum
{
    NUT_CHEST_PILLAR_END_COLUMN           = 4,
    THIRD_FLOOR_PILLAR_END_COLUMN         = 32,
    FOURTH_FLOOR_PILLAR_END_COLUMN        = 2,
    FOURTH_FLOOR_SECOND_PILLAR_END_COLUMN = 39,
    FOURTH_FLOOR_THIRD_PILLAR_END_COLUMN  = 38,
    FIFTH_FLOOR_PILLAR_END_COLUMN         = 17
};

// The row below the stone faces' ledge: a face pushed into it falls.
#define STONE_FACE_DROP_ROW 31

// The metatile of the fifth floor's gap the half face drops into.
#define GAP_COLUMN          26
#define GAP_ROW             35

// The ways between the rooms of each floor, named by the room a way leaves and
// the room it leads to; a way's exit, the step trigger that takes it and the
// entrance at its foot share its number, so the way back is the entrance the
// exit leads to.
//
// The first floor's: the entry hall the forest leads into, the hall of the
// seven stone faces north of it, the rooms south-west and east of that hall,
// the two rooms of three chests south-east and north-east of the entry hall,
// the rooms behind the first, second, third, fifth and sixth faces, and the lit
// hall in the north-west corner. The fourth face's way leads to the sand rooms
// and the seventh's up to the fifth floor.
typedef enum ANKOHL_RUINS_FIRST_FLOOR_WAY
{
    WAY_FIRST_FLOOR_ENTRY_HALL_TO_STONE_FACES = 2,
    WAY_FIRST_FLOOR_ENTRY_HALL_TO_SOUTHEAST_CHESTS,
    WAY_FIRST_FLOOR_ENTRY_HALL_TO_NORTHEAST_CHESTS,
    WAY_FIRST_FLOOR_SOUTHEAST_CHESTS_TO_ENTRY_HALL,
    WAY_FIRST_FLOOR_NORTHEAST_CHESTS_TO_ENTRY_HALL,
    WAY_FIRST_FLOOR_EAST_TO_STONE_FACES = 8,
    WAY_FIRST_FLOOR_SOUTHWEST_TO_STONE_FACES,
    WAY_FIRST_FLOOR_STONE_FACES_TO_SOUTHWEST,
    WAY_FIRST_FLOOR_STONE_FACES_TO_ENTRY_HALL,
    WAY_FIRST_FLOOR_STONE_FACES_TO_EAST,
    WAY_FIRST_FLOOR_STONE_FACES_TO_BEHIND_FIRST_FACE,
    WAY_FIRST_FLOOR_STONE_FACES_TO_BEHIND_SECOND_FACE,
    WAY_FIRST_FLOOR_STONE_FACES_TO_BEHIND_THIRD_FACE,
    WAY_FIRST_FLOOR_STONE_FACES_TO_BEHIND_FIFTH_FACE = 17,
    WAY_FIRST_FLOOR_STONE_FACES_TO_BEHIND_SIXTH_FACE,
    WAY_FIRST_FLOOR_BEHIND_FIRST_FACE_TO_STONE_FACES = 20,
    WAY_FIRST_FLOOR_BEHIND_SECOND_FACE_TO_STONE_FACES,
    WAY_FIRST_FLOOR_BEHIND_THIRD_FACE_TO_STONE_FACES,
    WAY_FIRST_FLOOR_BEHIND_FIFTH_FACE_TO_STONE_FACES = 24,
    WAY_FIRST_FLOOR_BEHIND_SIXTH_FACE_TO_STONE_FACES,
    WAY_FIRST_FLOOR_BEHIND_FIRST_FACE_TO_NORTH_HALL = 27,
    WAY_FIRST_FLOOR_BEHIND_SIXTH_FACE_TO_NORTH_HALL = 29,
    WAY_FIRST_FLOOR_NORTH_HALL_TO_BEHIND_FIRST_FACE,
    WAY_FIRST_FLOOR_NORTH_HALL_TO_BEHIND_SIXTH_FACE
} ANKOHL_RUINS_FIRST_FLOOR_WAY;

// The second floor's: the south hall the stairs from the first floor reach, the
// hall of the face half north of it, up two ways of stairs, east and west, and
// the room of three weeds and the room of a chest south-east of them.
typedef enum ANKOHL_RUINS_SECOND_FLOOR_WAY
{
    WAY_SECOND_FLOOR_WEEDS_TO_CHEST = 11,
    WAY_SECOND_FLOOR_CHEST_TO_WEEDS,
    WAY_SECOND_FLOOR_SOUTH_HALL_TO_FACE_HALL_EAST = 14,
    WAY_SECOND_FLOOR_FACE_HALL_TO_SOUTH_HALL_EAST,
    WAY_SECOND_FLOOR_SOUTH_HALL_TO_FACE_HALL_WEST,
    WAY_SECOND_FLOOR_FACE_HALL_TO_SOUTH_HALL_WEST
} ANKOHL_RUINS_SECOND_FLOOR_WAY;

// The third floor's: the lit hall in the north-east, with the pillar, and the
// room south of it whose corridor runs round in a loop, each with a way at its
// west and east end.
typedef enum ANKOHL_RUINS_THIRD_FLOOR_WAY
{
    WAY_THIRD_FLOOR_NORTH_HALL_TO_SOUTH_LOOP_WEST = 5,
    WAY_THIRD_FLOOR_NORTH_HALL_TO_SOUTH_LOOP_EAST,
    WAY_THIRD_FLOOR_SOUTH_LOOP_TO_NORTH_HALL_WEST = 8,
    WAY_THIRD_FLOOR_SOUTH_LOOP_TO_NORTH_HALL_EAST = 10
} ANKOHL_RUINS_THIRD_FLOOR_WAY;

// The fourth floor's: the hall along its north side, the hall of the face
// halves in the south-west, and the corridor of weeds in the south-east.
typedef enum ANKOHL_RUINS_FOURTH_FLOOR_WAY
{
    WAY_FOURTH_FLOOR_NORTH_HALL_TO_FACE_HALVES = 3,
    WAY_FOURTH_FLOOR_NORTH_HALL_TO_SOUTHEAST   = 8,
    WAY_FOURTH_FLOOR_SOUTHEAST_TO_NORTH_HALL   = 11,
    WAY_FOURTH_FLOOR_FACE_HALVES_TO_NORTH_HALL = 14
} ANKOHL_RUINS_FOURTH_FLOOR_WAY;

// The fifth floor's: the room where the stone face pours sand in the south-east
// and the room south-west of it, the room of brown and red blocks and the
// pillar's room north of it, and the lit hall in the north-west and the small
// room of the pit below it.
typedef enum ANKOHL_RUINS_FIFTH_FLOOR_WAY
{
    WAY_FIFTH_FLOOR_SAND_FACE_TO_SOUTHWEST = 1,
    WAY_FIFTH_FLOOR_SOUTHWEST_TO_SAND_FACE,
    WAY_FIFTH_FLOOR_BLOCKS_TO_PILLAR = 5,
    WAY_FIFTH_FLOOR_PILLAR_TO_BLOCKS,
    WAY_FIFTH_FLOOR_NORTHWEST_TO_PIT = 10,
    WAY_FIFTH_FLOOR_PIT_TO_NORTHWEST
} ANKOHL_RUINS_FIFTH_FLOOR_WAY;

// The fourth floor's first entrance into the hall of the face halves, where the
// sand flows; the hall's entrances are numbered on from it.
#define FOURTH_FLOOR_HALL_FIRST_ENTRANCE                                       \
    ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_WEST
// The hall's last entrance where the placed halves sound as the party arrives:
// in every edition but the Japanese the way down from the fifth floor's pit
// too.
#if FACE_HALVES_CHIME_ON_PIT_ARRIVAL
#    define FOURTH_FLOOR_HALL_SOUND_LAST_ENTRANCE                              \
        ANKOHL_RUINS_FOURTH_FLOOR_FROM_ANKOHL_RUINS_FIFTH_FLOOR_SOUTHWEST
#else
#    define FOURTH_FLOOR_HALL_SOUND_LAST_ENTRANCE                              \
        ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_FIFTH_FLOOR_SOUTH_B
#endif

// The moves a rise of the sand takes, and the sand rows' end marker.
#define SAND_RISE_MOVES 16
#define SAND_ROWS_END   99

// The sprite the sand's edge masks the screen with: 16 by 16 pixels, four tiles
// of colour 1.
#define SAND_MASK_BYTES (4 * TILE_SIZE_4BPP)

// How each of a sand room's masks moves as the sand rises
// (scAnkohlRuinsDrawSand): out west or east along a ledge's edge, up and out of
// the way once the sand is 16 pixels deep, or straight up until then.
typedef enum ANKOHL_RUINS_SAND_MASK
{
    SAND_MASK_WEST_SHALLOW,
    SAND_MASK_WEST,
    SAND_MASK_EAST,
    SAND_MASK_EAST_SHALLOW,
    SAND_MASK_UP_SHALLOW
} ANKOHL_RUINS_SAND_MASK;

// The first floor (AnkohlRuinsFirstFloorPlacements).
typedef enum ANKOHL_RUINS_FIRST_FLOOR_ACTOR_ID
{
    ACTOR_NUT_CHEST_PILLAR = ACTOR_FIRST_PLACED, // The pillar beside the Nut's
                                                 // chest, in the room behind
                                                 // the westmost face.
    // The seven stone faces in the north wall, west to east.
    ACTOR_STONE_FACE_A     = ACTOR_FIRST_PLACED + 2,
    ACTOR_STONE_FACE_B,
    ACTOR_STONE_FACE_C,
    // Unused: placed at (0, 0), off the room; at its place in the row the
    // wall's own face stands split open on a doorway.
    ACTOR_STONE_FACE_D,
    ACTOR_STONE_FACE_E,
    ACTOR_STONE_FACE_F,
    ACTOR_STONE_FACE_G,
    // The fourteen clumps of weeds.
    ACTOR_FIRST_FLOOR_WEEDS_A,
    ACTOR_FIRST_FLOOR_WEEDS_B,
    ACTOR_FIRST_FLOOR_WEEDS_C,
    ACTOR_FIRST_FLOOR_WEEDS_D,
    ACTOR_FIRST_FLOOR_WEEDS_E,
    ACTOR_FIRST_FLOOR_WEEDS_F,
    ACTOR_FIRST_FLOOR_WEEDS_G,
    ACTOR_FIRST_FLOOR_WEEDS_H,
    ACTOR_FIRST_FLOOR_WEEDS_I,
    ACTOR_FIRST_FLOOR_WEEDS_J,
    ACTOR_FIRST_FLOOR_WEEDS_K,
    ACTOR_FIRST_FLOOR_WEEDS_L,
    ACTOR_FIRST_FLOOR_WEEDS_M,
    ACTOR_FIRST_FLOOR_WEEDS_N,
} ANKOHL_RUINS_FIRST_FLOOR_ACTOR_ID;

// The second floor (AnkohlRuinsSecondFloorPlacements).
typedef enum ANKOHL_RUINS_SECOND_FLOOR_ACTOR_ID
{
    ACTOR_SECOND_FLOOR_FACE_HALF = ACTOR_FIRST_PLACED, // The left half of a
                                                       // stone face, pushed
                                                       // into place.
    // Its three clumps of weeds.
    ACTOR_SECOND_FLOOR_WEEDS_A,
    ACTOR_SECOND_FLOOR_WEEDS_B,
    ACTOR_SECOND_FLOOR_WEEDS_C
} ANKOHL_RUINS_SECOND_FLOOR_ACTOR_ID;

// The third floor (AnkohlRuinsThirdFloorPlacements).
typedef enum ANKOHL_RUINS_THIRD_FLOOR_ACTOR_ID
{
    ACTOR_THIRD_FLOOR_PILLAR = ACTOR_FIRST_PLACED,
    ACTOR_GREAT_FACE,     // The great stone face, which slides down its
                          // corridor once its right half is in place.
    ACTOR_GREAT_FACE_HALF // Its right half, which Move pushes against it.
} ANKOHL_RUINS_THIRD_FLOOR_ACTOR_ID;

// The fourth floor (AnkohlRuinsFourthFloorPlacements).
typedef enum ANKOHL_RUINS_FOURTH_FLOOR_ACTOR_ID
{
    ACTOR_FOURTH_FLOOR_PILLAR = ACTOR_FIRST_PLACED,
    ACTOR_LEFT_FACE_HALF, // The two halves of a stone face: the left one stands
                          // in the room, the right one falls in through the
                          // fifth floor's gap.
    ACTOR_RIGHT_FACE_HALF,
    // Its seven clumps of weeds.
    ACTOR_FOURTH_FLOOR_WEEDS_A,
    ACTOR_FOURTH_FLOOR_WEEDS_B,
    ACTOR_FOURTH_FLOOR_WEEDS_C,
    ACTOR_FOURTH_FLOOR_WEEDS_D,
    ACTOR_FOURTH_FLOOR_WEEDS_E,
    ACTOR_FOURTH_FLOOR_WEEDS_F,
    ACTOR_FOURTH_FLOOR_WEEDS_G,
    ACTOR_FOURTH_FLOOR_SECOND_PILLAR,
    ACTOR_FOURTH_FLOOR_THIRD_PILLAR
} ANKOHL_RUINS_FOURTH_FLOOR_ACTOR_ID;

// The fifth floor (AnkohlRuinsFifthFloorPlacements).
typedef enum ANKOHL_RUINS_FIFTH_FLOOR_ACTOR_ID
{
    ACTOR_FIFTH_FLOOR_PILLAR = ACTOR_FIRST_PLACED,
    ACTOR_FACE_HALF_FOR_THE_GAP // The half face pushed into the gap Reveal
                                // shows.
} ANKOHL_RUINS_FIFTH_FLOOR_ACTOR_ID;

// The Left Prong, lying on the top of the ruins.
#define ACTOR_LEFT_PRONG_CHEST 64

static inline Sint32 scAnkohlRuinsFlagCheck(Sint32 flag)
{
    return slGameFlagGet(flag);
}

#define EFFECT_SET_MODE   fdActorSelectAnimation
#define EFFECT_SET_SCRIPT fdActorStartScript
#define EFFECT_SPRITE_PRIORITY
#include "shared/field_effect_spawn.c"

// The sand rooms' rising sand: its level, and the masks that trim its edge.
ANKOHL_RUINS_SPR_STATE AnkohlRuinsSand BSS_DATA ALIGNED(16);

const SCENE_ENTRANCE                           *scGetEntrances(void)
{
    return SceneEntrances;
}

static Sint16       AnkohlRuinsSandStepDelay;
static Sint16       AnkohlRuinsSandTimer;
static Sint16       AnkohlRuinsSandRiseDelay;
static Sint32       AnkohlRuinsSandStep;
static Sint32       AnkohlRuinsSandRoom;

static SCENE_REGION AnkohlRuinsFifthFloorExitRegions[];
static SCENE_REGION AnkohlRuinsLeftProngExitRegions[];

const SCENE_REGION *scGetExitRegions(void)
{
    if (MainRoutineStateWork.next == SCENE_ANKOHL_RUINS_FIFTH_FLOOR)
        return AnkohlRuinsFifthFloorExitRegions;
    if (MainRoutineStateWork.next == SCENE_ANKOHL_RUINS_LEFT_PRONG)
        return AnkohlRuinsLeftProngExitRegions;
    return 0;
}

const Uint32 *scGetExits(void)
{
    return SceneExits;
}

// Jumps actor `id` down a ledge (fdActorJumpDownLedge).
static __inline__ void
scAnkohlRuinsJumpActorDownLedge(Sint32 id, Sint32 pose, Sint32 flags)
{
    fdActorJumpDownLedge(id, pose, flags);
}

// Felix walks south into the pit in the middle of a small room on the fifth
// floor and jumps down it; the screen fades and he drops onto the fourth floor
// beside the left half of the stone face, landing in a ring of dust
// (scAnkohlRuinsLandFromFall).
static void scAnkohlRuinsJumpDownPit(void)
{
    scFieldActorSetSpritePriority(MainRoutineStateWork.leaderActorId, 2);
    scAnkohlRuinsJumpActorDownLedge(MainRoutineStateWork.leaderActorId,
                                    ANIM_LEADER_SPRING,
                                    LEDGE_JUMP_NO_LANDING_WAIT);
    fdScriptPlaySound(SE_FALL);
    fdScriptSetFlag(FLAG_ARRIVE_FALLING);
    scFieldScriptSetExitRequest(
        ANKOHL_RUINS_FIFTH_FLOOR_TO_ANKOHL_RUINS_FOURTH_FLOOR_SOUTHWEST);
}

// The Japanese edition has no landing in a ring of dust, nor the effect update
// it uses.
#if PIT_FALL_DUST_LANDING
#    include "../field/field_effect_advance_motion.c"
#endif

#if PIT_FALL_DUST_LANDING

// Felix drops onto the fourth floor from the pit above, lands sitting in a ring
// of dust and shakes the ground, then stands up. In every edition but the
// Japanese.
static void scAnkohlRuinsLandFromFall(void)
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
    leader->y.fixed            = toFIXED(130);
    leader->gravity            = toFIXED(1) / 2;
    leader->bounce             = 0;
    leader->motionFlags        = 0;
    FieldStateWork->transition = SCENE_TRANSITION(TRANSITION_BACKDROP_FADE, 0);
    fdScriptStartScreenTransition();
    fdScriptWaitTransitionTicks();
    fdScriptPlaySound(SE_DUST_PUFF);
    leader->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    scFieldScriptWait(24);
    options.palette     = SPRITE_COLOR_WHITE;
    options.update      = fdEffectAdvanceMotion;
    options.startScaleX = toFIXED(16) / 25;
    options.startScaleY = toFIXED(16) / 25;
    i                   = 0;
    do
    {
        angle        = i * (TRIG_TURN / DUST_RING_PUFFS);
        velocity[0]  = slCos(angle);
        velocity[1]  = 0;
        velocity[2]  = slSin(angle);
        velocity[0] += velocity[0] >> 1;
        velocity[0] += slRandomBelow(toFIXED(3) / 4) - (toFIXED(3) / 8);
        velocity[2] += slRandomBelow(toFIXED(3) / 8) - (toFIXED(3) / 16);
        scFieldEffectSpawn(leader->x.fixed,
                           leader->y.fixed,
                           leader->z.fixed,
                           velocity[0],
                           velocity[1],
                           velocity[2],
                           EFFECT_USE_UPDATE | EFFECT_USE_START_SCALE
                               | EFFECT_USE_PALETTE | EFFECT_SCRIPT_MEDIUM,
                           &options);
        i++;
    } while (i <= DUST_RING_PUFFS);
    fdScriptPlaySound(SE_THUMP);
    fdActorSetAttachedEffect(MainRoutineStateWork.leaderActorId,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ATTACH);
    fdActorSetAnimation(MainRoutineStateWork.leaderActorId, ANIM_LEADER_SIT);
    fdMapGridSetShake(5, 5, 1);
    fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
    scFieldMapGridWaitForShakeToSettle();
    fdActorSetAttachedEffect(MainRoutineStateWork.leaderActorId,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_REMOVE);
    leader->gravity = toFIXED(1);
    leader->bounce  = toFIXED(1) / 4;
    scFieldScriptWait(10);
    fdActorSetAnimation(MainRoutineStateWork.leaderActorId, ANIM_STAND);
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
    fdScriptEnd();
}

#endif

// The call AnkohlRuinsWeedsScript makes: clears the clump's sprite flags, draws
// it at priority 2 and stands it four pixels lower.
static Sint32 scAnkohlRuinsSetUpWeeds(ACTOR *actor)
{
    fdActorSetSpriteFlags(actor, 0);
    actor->sprite->image.priority  = 2;
    actor->priorityFlags          &= ~ACTOR_PRIORITY_AUTOMATIC;
    actor->motionFlags             = 0;
    actor->y.fixed                -= toFIXED(4);
    return 0;
}

static ACTOR_PLACE AnkohlRuinsPlacements[];
static ACTOR_PLACE AnkohlRuinsFirstFloorPlacements[];
static ACTOR_PLACE AnkohlRuinsSecondFloorPlacements[];
static ACTOR_PLACE AnkohlRuinsThirdFloorPlacements[];
static ACTOR_PLACE AnkohlRuinsFourthFloorPlacements[];
static ACTOR_PLACE AnkohlRuinsFifthFloorPlacements[];
static ACTOR_PLACE AnkohlRuinsSandRoomsPlacements[];
static ACTOR_PLACE AnkohlRuinsLeftProngPlacements[];

const ACTOR_PLACE *scGetActorPlacements(void)
{
    if (MainRoutineStateWork.next == SCENE_ANKOHL_RUINS_FIRST_FLOOR)
        return AnkohlRuinsFirstFloorPlacements;
    if (MainRoutineStateWork.next == SCENE_ANKOHL_RUINS_SECOND_FLOOR)
        return AnkohlRuinsSecondFloorPlacements;
    if (MainRoutineStateWork.next == SCENE_ANKOHL_RUINS_THIRD_FLOOR)
        return AnkohlRuinsThirdFloorPlacements;
    if (MainRoutineStateWork.next == SCENE_ANKOHL_RUINS_FOURTH_FLOOR)
        return AnkohlRuinsFourthFloorPlacements;
    if (MainRoutineStateWork.next == SCENE_ANKOHL_RUINS_FIFTH_FLOOR)
        return AnkohlRuinsFifthFloorPlacements;
    if (MainRoutineStateWork.next == SCENE_ANKOHL_RUINS_SAND_ROOMS)
        return AnkohlRuinsSandRoomsPlacements;
    if (MainRoutineStateWork.next == SCENE_ANKOHL_RUINS_LEFT_PRONG)
        return AnkohlRuinsLeftProngPlacements;
    return AnkohlRuinsPlacements;
}

// Felix sinks into the ground with Sand and moves on the sand layer, under the
// ruins' blocks and pillars.
static void scAnkohlRuinsSinkIntoSand(void)
{
    fdActorGet(MainRoutineStateWork.leaderActorId)->layer =
        MAPGRID_LAYER_OVERHEAD;
}

// Felix comes up out of the Sand and walks on the ground again.
static void scAnkohlRuinsRiseFromSand(void)
{
    fdActorGet(MainRoutineStateWork.leaderActorId)->layer =
        MAPGRID_LAYER_GROUND;
}

// Nothing visible happens as Felix starts to cast Move on one of the ruins'
// pillars; the game rewrites the floor metatiles around the pillar for the
// push. It rewrites the metatiles beside the pillar by the Nut's chest, the
// third floor's pillar, the fourth floor's three and the fifth floor's one. For
// the half face beside the fifth floor's gap it copies in the gap's metatiles,
// in every edition but the Japanese only while Reveal shows the gap.
static void scAnkohlRuinsStartMovingPillar(Sint32 unused, Sint32 id)
{
    if (MainRoutineStateWork.next == SCENE_ANKOHL_RUINS_FIRST_FLOOR)
    {
        if (id == ACTOR_NUT_CHEST_PILLAR)
        {
            fdMapGridCopyMetatileAttributes(4, 68, 1, 1, 4, 69);
            fdMapGridCopyMetatileAttributes(3, 68, 1, 1, 3, 70);
        }
    }
    if (MainRoutineStateWork.next == SCENE_ANKOHL_RUINS_FOURTH_FLOOR)
    {
        if (id == ACTOR_FOURTH_FLOOR_THIRD_PILLAR)
        {
            fdMapGridCopyMetatileAttributes(35, 72, 1, 1, 38, 72);
            fdMapGridCopyMetatileAttributes(36, 72, 1, 1, 37, 73);
        }
        if (id == ACTOR_FOURTH_FLOOR_PILLAR)
            fdMapGridCopyMetatileAttributes(2, 113, 1, 1, 3, 113);
        if (id == ACTOR_FOURTH_FLOOR_SECOND_PILLAR)
            fdMapGridCopyMetatileAttributes(39, 93, 1, 1, 40, 93);
    }
    if (MainRoutineStateWork.next == SCENE_ANKOHL_RUINS_THIRD_FLOOR)
    {
        if (id == ACTOR_THIRD_FLOOR_PILLAR)
        {
            fdMapGridCopyMetatileAttributes(32, 69, 1, 1, 32, 70);
            fdMapGridCopyMetatileAttributes(33, 69, 1, 1, 33, 71);
        }
    }
    if (MainRoutineStateWork.next == SCENE_ANKOHL_RUINS_FIFTH_FLOOR)
    {
        if (id == ACTOR_FIFTH_FLOOR_PILLAR)
        {
            fdMapGridCopyMetatileAttributes(17, 85, 1, 1, 17, 83);
            fdMapGridCopyMetatileAttributes(19, 84, 1, 1, 18, 82);
            fdMapGridCopyMetatileAttributes(19, 84, 1, 1, 19, 83);
        }
#if !ANKOHL_GAP_OPENS_FOR_MOVE_ONLY_WHILE_REVEALED
        if (id == ACTOR_FACE_HALF_FOR_THE_GAP)
#else
        if (id == ACTOR_FACE_HALF_FOR_THE_GAP
            && fdScriptGetFlag(FLAG_ANKOHL_RUINS_REVEAL_SHOWN))
#endif
            fdMapGridCopyMetatiles(35, 98, 3, 5, 25, 98);
    }
}

// Felix pushes one of the ruins' pillars a metatile along with Move, and pushed
// to the end of its short track it stays there for good: the one beside the
// Nut's chest slides east into its groove. The game fixes the metatiles the
// pillar has left and entered, and at the track's end sets the pillar's flag,
// so that the set-up puts it there again.
static void scAnkohlRuinsFinishMovingPillar(Sint32 unused, Sint32 id)
{
    ACTOR *actor = fdActorGet(id);

    if (id == ACTOR_NUT_CHEST_PILLAR
        && MainRoutineStateWork.next == SCENE_ANKOHL_RUINS_FIRST_FLOOR)
    {
        if (FIELD_METATILE(actor->x.fixed) == NUT_CHEST_PILLAR_END_COLUMN)
        {
            fdMapGridCopyMetatileAttributes(4, 68, 1, 1, 2, 69);
            fdScriptSetFlag(FLAG_NUT_CHEST_PILLAR_MOVED);
        }
        fdMapGridCopyMetatileAttributes(3, 68, 1, 1, 4, 69);
        fdMapGridCopyMetatileAttributes(3, 69, 1, 1, 3, 70);
    }
    if (id == ACTOR_THIRD_FLOOR_PILLAR
        && MainRoutineStateWork.next == SCENE_ANKOHL_RUINS_THIRD_FLOOR)
    {
        fdMapGridCopyMetatileAttributes(32, 71, 1, 1, 33, 71);
        fdMapGridCopyMetatileAttributes(31, 70, 1, 1, 32, 70);
        if (FIELD_METATILE(actor->x.fixed) == THIRD_FLOOR_PILLAR_END_COLUMN)
        {
            fdMapGridCopyMetatileAttributes(32, 69, 1, 1, 33, 69);
            fdScriptSetFlag(FLAG_THIRD_FLOOR_PILLAR_MOVED);
        }
    }
    if (MainRoutineStateWork.next == SCENE_ANKOHL_RUINS_FOURTH_FLOOR)
    {
        if (id == ACTOR_FOURTH_FLOOR_PILLAR)
        {
            fdMapGridCopyMetatileAttributes(3, 114, 1, 1, 3, 113);
            if (FIELD_METATILE(actor->x.fixed)
                == FOURTH_FLOOR_PILLAR_END_COLUMN)
                fdScriptSetFlag(FLAG_FOURTH_FLOOR_PILLAR_MOVED);
        }
        if (id == ACTOR_FOURTH_FLOOR_SECOND_PILLAR)
        {
            fdMapGridCopyMetatileAttributes(40, 94, 1, 1, 40, 93);
            if (FIELD_METATILE(actor->x.fixed)
                == FOURTH_FLOOR_SECOND_PILLAR_END_COLUMN)
                fdScriptSetFlag(FLAG_FOURTH_FLOOR_SECOND_PILLAR_MOVED);
        }
        if (id == ACTOR_FOURTH_FLOOR_THIRD_PILLAR)
        {
            fdMapGridCopyMetatileAttributes(36, 72, 1, 1, 38, 72);
            fdMapGridCopyMetatileAttributes(37, 74, 1, 1, 37, 73);
            if (FIELD_METATILE(actor->x.fixed)
                == FOURTH_FLOOR_THIRD_PILLAR_END_COLUMN)
            {
                fdMapGridCopyMetatileAttributes(37, 70, 1, 1, 37, 71);
                fdScriptSetFlag(FLAG_FOURTH_FLOOR_THIRD_PILLAR_MOVED);
            }
        }
    }
    if (id == ACTOR_FIFTH_FLOOR_PILLAR
        && MainRoutineStateWork.next == SCENE_ANKOHL_RUINS_FIFTH_FLOOR)
    {
        fdMapGridCopyMetatileAttributes(16, 83, 1, 1, 17, 83);
        fdMapGridCopyMetatileAttributes(19, 82, 1, 1, 18, 82);
        fdMapGridCopyMetatileAttributes(19, 82, 1, 1, 19, 83);
        if (FIELD_METATILE(actor->x.fixed) == FIFTH_FLOOR_PILLAR_END_COLUMN)
        {
            fdMapGridCopyMetatileAttributes(16, 84, 1, 1, 18, 84);
            fdScriptSetFlag(FLAG_FIFTH_FLOOR_PILLAR_MOVED);
        }
    }
}

// Felix pushes one of the seven stone faces in the north wall of the first
// floor south off its ledge with Move; it falls with a puff of dust and is gone
// for good, leaving open the doorway it stood in front of.
static void scAnkohlRuinsPushStoneFaceOffLedge(Sint32 unused, Sint32 face)
{
    Sint32 id    = face;
    ACTOR *actor = fdActorGet(id);
    Sint16 ticks = 60;

    if (FIELD_METATILE(actor->z.fixed) == STONE_FACE_DROP_ROW)
    {
        actor->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
        fdActorSetSpritePriorityDirect(actor, 3);
        fdScriptPlaySound(SE_DUST_PUFF);
        while (ticks != 0)
        {
            slSynch(1);
            if (actor->velocityY == 0)
                break;
            ticks--;
        }
        fdActorSetPos(id, 0, 0);
        if (id == ACTOR_STONE_FACE_A)
            fdScriptSetFlag(FLAG_STONE_FACE_MOVED(ACTOR_STONE_FACE_A));
        if (id == ACTOR_STONE_FACE_B)
            fdScriptSetFlag(FLAG_STONE_FACE_MOVED(ACTOR_STONE_FACE_B));
        if (id == ACTOR_STONE_FACE_C)
            fdScriptSetFlag(FLAG_STONE_FACE_MOVED(ACTOR_STONE_FACE_C));
        if (id == ACTOR_STONE_FACE_D)
            fdScriptSetFlag(FLAG_STONE_FACE_MOVED(ACTOR_STONE_FACE_D));
        if (id == ACTOR_STONE_FACE_E)
            fdScriptSetFlag(FLAG_STONE_FACE_MOVED(ACTOR_STONE_FACE_E));
        if (id == ACTOR_STONE_FACE_F)
            fdScriptSetFlag(FLAG_STONE_FACE_MOVED(ACTOR_STONE_FACE_F));
        if (id == ACTOR_STONE_FACE_G)
            fdScriptSetFlag(FLAG_STONE_FACE_MOVED(ACTOR_STONE_FACE_G));
    }
}

#include "shared/actor_wait_to_land_with_snd.c"

// Sand pours down from above: `rows` rows of `count` grains a metatile apart,
// each row two pixels further south, `ticks` apart.
static void scAnkohlRuinsPourSand(
    Sint32 rows, Sint32 ticks, Sint32 x, Sint32 y, Sint32 startZ, Sint32 count)
{
    EFFECT_OPTIONS options;
    Sint32         row;
    Sint32         grain;
    Sint32         dx;
    Sint32         dy;
    Sint32         z;

    options.palette     = SPRITE_COLOR_GRB;
    options.startScaleX = toFIXED(3) / 4;
    options.startScaleY = toFIXED(3) / 4;
    row                 = 0;
    if (row < rows)
    {
        z = startZ;
        do
        {
            for (grain = 0; grain < count; grain++)
            {
                {
                    Sint32 r  = slRandom();
                    dx        = 15;
                    dx       &= r;
                }
                dy = slRandom() & 31;
                scFieldEffectSpawn(toFIXED(x + grain * MAPGRID_METATILE_PIXELS)
                                       + INTtoFIXED(dx - 8),
                                   toFIXED(y + dy),
                                   toFIXED(z),
                                   0,
                                   0,
                                   toFIXED(1) / 256,
                                   EFFECT_USE_START_SCALE
                                       | EFFECT_SCRIPT_MEDIUM,
                                   &options);
            }
            scFieldScriptWait(ticks);
            z += 2;
            row++;
        } while (row < rows);
    }
}

// Felix pushes a half of the stone face on the fourth floor with Move, and once
// it reaches its place, the left half at metatile (12, 45) and the right half
// beside it at (14, 45), it settles with a boom. When both halves are in place
// the ground shakes, the camera looks at the face, and sand pours down below
// it, row by row, into a slope. The slope is the face's metatiles copied in
// from beside the room, a row at a time, as in
// scAnkohlRuinsPlaceSecondFloorFaceHalf.
static void scAnkohlRuinsPlaceFaceHalves(Sint32 unused, Sint32 id)
{
    ACTOR *actor  = fdActorGetById(id);
    Sint32 column = FIELD_METATILE(actor->x.fixed);
    Sint32 row    = FIELD_METATILE(actor->z.fixed);
    Sint32 toColumn;
    Sint32 lowRow;
    Sint32 highRow;
    Sint32 height;
    Sint32 count;

    if (id == ACTOR_LEFT_FACE_HALF && column == 12 && row == 45)
    {
        fdScriptSetFlag(FLAG_LEFT_FACE_HALF_PLACED);
        scActorWaitToLandWithSound(ACTOR_LEFT_FACE_HALF, SE_BOOM);
    }
    if (id == ACTOR_RIGHT_FACE_HALF && column == 14 && row == 45)
    {
        fdScriptSetFlag(FLAG_RIGHT_FACE_HALF_PLACED);
        scActorWaitToLandWithSound(ACTOR_RIGHT_FACE_HALF, SE_BOOM);
    }
    if (!slGameFlagGet(FLAG_RIGHT_FACE_HALF_PLACED)
        || !slGameFlagGet(FLAG_LEFT_FACE_HALF_PLACED))
        return;
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    fdMapGridSetShake(2, 2, 1);
    fdCameraMoveTo(216, CAMERA_KEEP, 770, 1);
    scFieldScriptWait(15);
    fdScriptPlaySound(SE_FLAME_FLARE);
    toColumn = 12;
    highRow  = 111;
    fdMapGridCopyMetatilesLayered(12, 91, 3, 1, toColumn, highRow);
    scFieldScriptWait(60);
    fdScriptPlaySound(SE_ANKOHL_RUINS_PIECE);
    lowRow = 47;
    fdMapGridCopyMetatiles(16, 27, 3, 2, toColumn, lowRow);
    fdMapGridCopyMetatiles(16, 91, 3, 2, toColumn, highRow);
    height = -40;
    scAnkohlRuinsPourSand(3, 15, 200, height, 744, count = 3);
    fdMapGridCopyMetatiles(16, 27, 3, 3, toColumn, lowRow);
    fdMapGridCopyMetatiles(16, 91, 3, 3, toColumn, highRow);
    scAnkohlRuinsPourSand(3, 10, 200, height, 760, count);
    fdMapGridCopyMetatiles(16, 27, 3, 4, toColumn, lowRow);
    fdMapGridCopyMetatiles(16, 91, 3, 4, toColumn, highRow);
    scAnkohlRuinsPourSand(3, 10, 200, height, 776, count);
    fdMapGridCopyMetatiles(16, 27, 3, 5, toColumn, lowRow);
    fdMapGridCopyMetatiles(16, 91, 3, 5, toColumn, highRow);
    scAnkohlRuinsPourSand(3, 10, 200, height, 792, count);
    fdMapGridCopyMetatiles(16, 27, 3, 6, toColumn, lowRow);
    fdMapGridCopyMetatiles(16, 91, 3, 6, toColumn, highRow);
    fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
    scAnkohlRuinsPourSand(3, 10, 200, height, 808, count);
    fdMapGridCopyMetatiles(16, 27, 3, 13, toColumn, lowRow);
    fdMapGridCopyMetatiles(16, 91, 3, 13, toColumn, highRow);
    fdScriptEnd();
}

// Felix pushes the left half of the stone face in the back room of the second
// floor east with Move, and when it meets the right half in the wall, at
// metatile (12, 5), it settles with a boom: the ground shakes, the camera looks
// at the face, and sand pours down from it, row by row, and fills the hall
// below it.
static void scAnkohlRuinsPlaceSecondFloorFaceHalf(Sint32 unused, Sint32 id)
{
    ACTOR *half   = fdActorGetById(id);
    Sint32 column = FIELD_METATILE(half->x.fixed);
    Sint32 row    = FIELD_METATILE(half->z.fixed);

    if (id != ACTOR_SECOND_FLOOR_FACE_HALF || column != 12 || row != 5)
        return;
    fdScriptSetFlag(FLAG_SECOND_FLOOR_FACE_HALF_PLACED);
    scActorWaitToLandWithSound(ACTOR_SECOND_FLOOR_FACE_HALF, SE_BOOM);
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    scFieldScriptWait(15);
    fdScriptPlaySound(SE_FLAME_FLARE);
    fdMapGridCopyMetatiles(29, 70, 3, 1, 12, 71);
    fdCameraMoveTo(216, CAMERA_KEEP, 120, 1);
    fdMapGridSetShake(2, 2, 1);
    scFieldScriptWait(60);
    fdScriptPlaySound(SE_ANKOHL_RUINS_PIECE);
    fdMapGridCopyMetatiles(35, 6, 7, 2, 10, 7);
    fdMapGridCopyMetatiles(35, 70, 7, 2, 10, 71);
    scAnkohlRuinsPourSand(6, 10, 200, -40, 124, 3);
    fdMapGridCopyMetatiles(35, 6, 7, 3, 10, 7);
    fdMapGridCopyMetatiles(35, 70, 7, 3, 10, 71);
    scAnkohlRuinsPourSand(3, 10, 184, -40, 140, 5);
    fdMapGridCopyMetatiles(35, 6, 7, 4, 10, 7);
    fdMapGridCopyMetatiles(35, 70, 7, 4, 10, 71);
    scAnkohlRuinsPourSand(3, 10, 184, -40, 156, 5);
    fdMapGridCopyMetatiles(35, 6, 7, 5, 10, 7);
    fdMapGridCopyMetatiles(35, 70, 7, 5, 10, 71);
    scAnkohlRuinsPourSand(3, 10, 184, -40, 172, 5);
    fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
    fdMapGridCopyMetatiles(35, 6, 7, 6, 10, 7);
    fdMapGridCopyMetatiles(35, 70, 7, 6, 10, 71);
    scFieldScriptWait(15);
    fdMapGridCopyMetatiles(35, 6, 7, 16, 10, 7);
    fdMapGridCopyMetatiles(35, 70, 7, 16, 10, 71);
    fdScriptEnd();
}

// Felix pushes the right half of the great stone face west with Move, and when
// it meets the face, at metatile (15, 24), it sinks into place with a thump,
// the face is whole, and its eyes glow green. Now stepping into the face's
// corridor sets it sliding (scAnkohlRuinsStartGreatFaceSliding).
static void scAnkohlRuinsPlaceGreatFaceHalf(Sint32 unused, Sint32 id)
{
    ACTOR *actor = fdActorGetById(id);
    Sint32 x     = FIELD_METATILE(actor->x.fixed);
    Sint32 z     = FIELD_METATILE(actor->z.fixed);

    if (id == ACTOR_GREAT_FACE_HALF && x == 15 && z == 24)
    {
        fdActorSetSpriteFlags(fdActorGetById(ACTOR_GREAT_FACE_HALF), 0);
        actor->y.fixed -= toFIXED(2);
        scFieldScriptWait(1);
        actor->y.fixed -= toFIXED(2);
        scFieldScriptWait(1);
        actor->y.fixed -= toFIXED(4);
        scFieldScriptWait(1);
        actor->y.fixed -= toFIXED(8);
        scFieldScriptWait(1);
        fdActorSetAnimation(ACTOR_GREAT_FACE, 3);
        fdActorSetPos(ACTOR_GREAT_FACE_HALF, 0, 0);
        fdScriptPlaySound(SE_THUMP);
        scFieldScriptWait(45);
        fdActorSetAnimation(ACTOR_GREAT_FACE, 4);
        fdScriptPlaySound(SE_EYES_GLOW);
        fdScriptSetFlag(FLAG_GREAT_FACE_HALF_PLACED);
    }
}

// Felix, standing on the sand that flows down the fourth floor's slide or the
// fifth floor's sand, drifts south with it, and where it runs over a drop it
// carries him off (scAnkohlRuinsCarriedOffLedge). It runs every tick from the
// room's set-up, and moves him and the camera half a pixel south on metatiles
// marked MAP_METATILE_FLOWING_SAND, unless he is under the Sand.
static void scAnkohlRuinsFlowWithSand(void)
{
    ACTOR        *leader = fdActorGet(MainRoutineStateWork.leaderActorId);
    FIELD_STATE  *state  = (FIELD_STATE *)RamHeapSlots->fieldState;
    MAP_STATE    *map    = (MAP_STATE *)RamHeapSlots->mapGrid;
    ACTOR        *camera = state->camera;
    MAP_METATILE *ground;
    MAP_METATILE *upper;
    Sint32        index;
    FIXED         pos[3];

    if (fdScriptGetFlag(FLAG_FIELD_HANDLING_REQUESTS))
        return;
    if (map == NULL)
    {
        upper  = (MAP_METATILE *)MapGridMetatileBuffer;
        ground = (MAP_METATILE *)MapGridMetatileBuffer;
    }
    else
    {
        ground = map->layers[MAPGRID_LAYER_GROUND].metatiles;
        upper  = map->layers[MAPGRID_LAYER_OVERHEAD].metatiles;
    }
    index = FIELD_METATILE(leader->x.fixed)
          + (FIELD_METATILE(leader->z.fixed) << 7);
    ground += index;
    upper  += index;
    if (((ground->attributeB & MAP_METATILE_FLOWING_SAND)
         | (upper->collisionCode & METATILE_BEHAVIOR_SAND))
        != (MAP_METATILE_FLOWING_SAND | METATILE_BEHAVIOR_SAND))
        return;
    if (MainRoutineStateWork.movementMode == LEADER_MOVEMENT_SAND)
        return;
    pos[0] = leader->x.fixed;
    pos[1] = leader->y.fixed;
    pos[2] = leader->z.fixed + toFIXED(8);
    if (fdMapGridCheckCollision(leader, pos) < 0)
        state->stepCue = CUE_CARRIED_OFF_LEDGE;
    leader->z.fixed += toFIXED(1) / 2;
    camera->z.fixed += toFIXED(1) / 2;
}

// Felix, carried by the flowing sand to the edge of a drop on the fifth floor,
// slides over it, starts with a "!" and falls to the floor below with a thump.
static void scAnkohlRuinsCarriedOffLedge(void)
{
    ACTOR *actor = fdActorGet(MainRoutineStateWork.leaderActorId);

    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    fdActorSetAnimation(MainRoutineStateWork.leaderActorId, ANIM_STILL);
    fdActorSetAttachedEffect(MainRoutineStateWork.leaderActorId,
                             ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    actor->motionFlags   = 0;
    actor->steeringFlags = 0;
    fdActorSetDestinationOffset(MainRoutineStateWork.leaderActorId, 0, 8);
    scFieldActorWaitForMoveById(MainRoutineStateWork.leaderActorId);
    fdActorShowEmoteById(MainRoutineStateWork.leaderActorId,
                         EMOTE_IN_FRONT | EMOTE_EXCLAMATION,
                         0);
    scFieldScriptWait(10);
    fdCameraMoveTo(CAMERA_KEEP, CAMERA_KEEP, CAMERA_KEEP, 0);
    fdScriptPlaySound(SE_DUST_PUFF);
    scActorWaitToLandWithSound(MainRoutineStateWork.leaderActorId, SE_THUMP);
    actor->steeringFlags = ACTOR_FACES_MOTION;
    fdScriptEnd();
}

// Felix pushes a face half or a pillar on the fourth floor by walking into it:
// once he has leant on it a moment where the floor lets him push, the field
// engine shoves it a metatile ahead (fdRunPushMetatile) and then this runs, the
// halves going on as scAnkohlRuinsPlaceFaceHalves and the pillars as
// scAnkohlRuinsFinishMovingPillar, as after Move. A push by Move does not come
// here: its own rows run those two directly.
static void scAnkohlRuinsFinishPushing(Sint32 unused, Sint32 id)
{
    if (id == ACTOR_LEFT_FACE_HALF || id == ACTOR_RIGHT_FACE_HALF)
        scAnkohlRuinsPlaceFaceHalves(unused, id);
    else
        scAnkohlRuinsFinishMovingPillar(unused, id);
}

// Felix casts Whirlwind ("Conjure wind to scatter weeds.") on a clump of weeds
// on the first, second or fourth floor: the leaves blow away and the clump is
// gone for good. Most hide nothing; a few hide the way on, such as the one in
// the middle of the entrance hall and the one at the upper left of the first
// floor, over a stairway. Whirlwind itself blows the clump away; this only sets
// its flag, so that the set-up leaves it out next time.
static void scAnkohlRuinsScatterWeeds(Sint32 unused, Sint32 id)
{
    if (MainRoutineStateWork.next == SCENE_ANKOHL_RUINS_FIRST_FLOOR)
        fdScriptSetFlag(FLAG_FIRST_FLOOR_WEEDS_SCATTERED(id));
    if (MainRoutineStateWork.next == SCENE_ANKOHL_RUINS_SECOND_FLOOR)
        fdScriptSetFlag(FLAG_SECOND_FLOOR_WEEDS_SCATTERED(id));
    if (MainRoutineStateWork.next == SCENE_ANKOHL_RUINS_FOURTH_FLOOR)
        fdScriptSetFlag(FLAG_FOURTH_FLOOR_WEEDS_SCATTERED(id));
}

// The rising sand of the sand rooms, drawn each tick: the sand's picture is
// raised to its level, and its edges against the ledges are trimmed. Until the
// sand is 32 pixels deep, and while Reveal is not up, eight sprites drawn into
// the object window mask its edge, each moved by the level as its kind says;
// map layer 1, the sand, is scrolled by the level over its base.
static void scAnkohlRuinsDrawSand(void)
{
    MAP_STATE              *map    = RamHeapSlots->mapGrid;
    Sint32                  viewX  = fdMapStateView(map)[0] & FIELD_PIXEL_MASK;
    Sint32                  viewZ  = fdMapStateView(map)[1] & FIELD_PIXEL_MASK;
    ANKOHL_RUINS_SPR_STATE *state  = &AnkohlRuinsSand;
    // DEAD: viewY, subtracted from both y and z, cancels in screenY; the ROM
    // keeps its load and its store to the stack.
    Sint32                  viewY  = map->origin[1];
    Sint32                  tile   = VramCacheEntries[state->tile].offset >> 5;
    ANKOHL_RUINS_SPR       *sprite = state->sprites;
    Sint32                  i;

    if (fdScriptGetFlag(FLAG_ANKOHL_RUINS_REVEAL_SHOWN) == 0
        && state->level < toFIXED(32))
    {
        for (i = 0; i <= 7; i++)
        {
            Uint32 kind = sprite->kind;
            FIXED  x    = sprite->x;
            Sint32 y    = sprite->y;
            Sint32 z    = sprite->z;
            Sint32 screenX, screenY;

            switch (kind)
            {
                case SAND_MASK_WEST_SHALLOW:
                    x -= state->level;
                    y += state->level;
                    if (state->level > toFIXED(16))
                        x = -toFIXED(16);
                    break;
                case SAND_MASK_WEST:
                    x -= state->level;
                    y += state->level;
                    break;
                case SAND_MASK_EAST:
                    x += state->level;
                    y += state->level;
                    break;
                case SAND_MASK_EAST_SHALLOW:
                    x += state->level;
                    y += state->level;
                    if (state->level > toFIXED(16))
                        x = -toFIXED(16);
                    break;
                case SAND_MASK_UP_SHALLOW:
                    if (state->level < toFIXED(16))
                        y += state->level;
                    else
                        x = -toFIXED(16);
                    break;
            }
            x       -= viewX;
            y       -= viewY;
            z        = z - viewZ - viewY;
            screenY  = z - y;
            screenX  = FIXEDtoINT(x) - 8;
            screenY  = FIXEDtoINT(screenY) - 8;
            if (screenX >= -15 && screenX <= 319 && screenY >= -15
                && screenY <= 239)
            {
                screenX        &= 511;
                screenY        &= 255;
                sprite->oam[0]  = 0;
                sprite->oam[1]  = screenY | OBJ_X(screenX) | OBJ_SIZE_16X16
                               | OBJ_MODE(OBJ_MODE_WINDOW);
                sprite->oam[2] = tile | OBJ_PRIORITY(1);
                slOAMAddSpriteAtDepthClamped(sprite->oam, OAM_DEPTH_FRONT);
            }
            sprite++;
        }
    }
    {
        MAP_LAYER *layer = &map->layers[MAPGRID_LAYER_MIDDLE];

        layer->offsetY   = state->baseOffsetY + state->level;
    }
}

// Sets up the sand rooms' rising sand on entering one: the tile of the masks
// that trim its edge, the window they draw into, the event that draws it, and
// the masks for the room the entrance leads into.
static void scAnkohlRuinsInitSand(Sint32 unused)
{
    ANKOHL_RUINS_SPR_STATE *state = &AnkohlRuinsSand;
    Uint32                 *tiles = slHeapAllocate(SAND_MASK_BYTES);
    Uint32                 *pixel = tiles;
    MAP_LAYER              *layer =
        &((MAP_STATE *)RamHeapSlots->mapGrid)->layers[MAPGRID_LAYER_MIDDLE];
    ANKOHL_RUINS_SPR *sprite = state->sprites;
    Sint32            i;

    if (fdScriptGetFlag(FLAG_KEEP_PARTY_POSITION) == 0)
        slWordsClearEntry(state, sizeof(*state));
    for (i = 0; i < SAND_MASK_BYTES / 4; i++)
    {
        *pixel++ = PIXELS_4BPP(1);
    }
    *(Sint16 *)&state->tile = slVRAMCacheFindFreeEntry();
    mnVRAMLoad(state->tile, SAND_MASK_BYTES, tiles);
    slHeapRelease(tiles);
    state->baseOffsetX = layer->offsetX;
    state->baseOffsetY = layer->offsetY;
    IO_WRITE16(WINOUT_WIN01_BG0 | WINOUT_WIN01_BG1 | WINOUT_WIN01_BG2
                   | WINOUT_WIN01_BG3 | WINOUT_WIN01_OBJ | WINOUT_WINOBJ_BG0
                   | WINOUT_WINOBJ_BG1 | WINOUT_WINOBJ_BG3 | WINOUT_WINOBJ_OBJ,
               &REG_WINOUT);
    REG_DISPCNT |= DISPCNT_OBJWIN_ON;
    slSetTickEvent(scAnkohlRuinsDrawSand, EVENT_PASS_TICK);
    if (MainRoutineStateWork.entrance
            == ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_THIRD_FLOOR
        || MainRoutineStateWork.entrance
               == ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_FIFTH_FLOOR)
    {
        sprite->x    = toFIXED(40);
        sprite->kind = SAND_MASK_WEST;
        sprite->y    = 0;
        sprite->z    = toFIXED(120);
        sprite++;
        sprite->x    = toFIXED(56);
        sprite->kind = SAND_MASK_WEST;
        sprite->y    = 0;
        sprite->z    = toFIXED(120);
        sprite++;
        sprite->x    = toFIXED(216);
        sprite->y    = 0;
        sprite->z    = toFIXED(120);
        sprite->kind = SAND_MASK_EAST;
        sprite++;
        sprite->x    = toFIXED(232);
        sprite->y    = 0;
        sprite->z    = toFIXED(120);
        sprite->kind = SAND_MASK_EAST;
        sprite++;
        sprite->x    = toFIXED(184);
        sprite->z    = toFIXED(88);
        sprite->y    = 0;
        sprite->kind = SAND_MASK_UP_SHALLOW;
        sprite++;
    }
    if (*(Sint16 *)&MainRoutineStateWork.entrance
            == ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH
        || *(Sint16 *)&MainRoutineStateWork.entrance
               == ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_FOURTH_FLOOR_NORTH)
    {
        sprite->x    = toFIXED(40);
        sprite->z    = toFIXED(440);
        sprite->y    = 0;
        sprite->kind = SAND_MASK_WEST;
        sprite++;
        sprite->x    = toFIXED(56);
        sprite->z    = toFIXED(440);
        sprite->y    = 0;
        sprite->kind = SAND_MASK_WEST;
        sprite++;
        sprite->x    = toFIXED(216);
        sprite->y    = 0;
        sprite->z    = toFIXED(408);
        sprite->kind = SAND_MASK_WEST_SHALLOW;
        sprite++;
        sprite->x    = toFIXED(232);
        sprite->y    = 0;
        sprite->z    = toFIXED(408);
        sprite->kind = SAND_MASK_WEST;
        sprite++;
        sprite->x    = toFIXED(72);
        sprite->z    = toFIXED(376);
        sprite->y    = 0;
        sprite->kind = SAND_MASK_UP_SHALLOW;
    }
}

// Counts the time to the sand's next rise after the switch; when it runs out,
// the room's sand rises again (CUE_RAISE_FIRST_SAND or CUE_RAISE_SECOND_SAND).
static void scAnkohlRuinsCountSandTime(void)
{
    FIELD_STATE *state = (FIELD_STATE *)RamHeapSlots->fieldState;

    if (fdScriptGetFlag(FLAG_FIELD_HANDLING_REQUESTS) == 0)
    {
        if (++AnkohlRuinsSandTimer >= AnkohlRuinsSandRiseDelay)
        {
            scFieldCloseEvent(scAnkohlRuinsCountSandTime);
            if (AnkohlRuinsSandRoom == 1)
                state->raisedCue = CUE_RAISE_FIRST_SAND;
            else
                state->raisedCue = CUE_RAISE_SECOND_SAND;
        }
    }
}

static ANKOHL_RUINS_SAND_ROW AnkohlRuinsFirstSandRows[];

// The sand in the first sand room rises a step as the ground shakes and the
// great stone face in the north wall pours, lifting Felix if he stands on it,
// until the room is full and the door button on the far ledge can be reached. A
// step takes SAND_RISE_MOVES moves; after it the room's metatiles, read from
// AnkohlRuinsFirstSandRows, follow the new level, and while the sand is below
// 32 pixels the next rise is timed (scAnkohlRuinsCountSandTime).
static void                  scAnkohlRuinsRaiseFirstSand(void)
{
    ACTOR     *leader = fdActorGet(MainRoutineStateWork.leaderActorId);
    MAP_STATE *map    = (MAP_STATE *)RamHeapSlots->mapGrid;
    ANKOHL_RUINS_SPR_STATE *state = &AnkohlRuinsSand;
    Sint16                  level;
    Sint16                  i;
    Sint16                  j;
    Sint16                  dz;
    Sint32                  row;
    Sint16                  dx;

    fdActorSetAnimation(MainRoutineStateWork.leaderActorId, ANIM_STILL);
    level               = METATILE_HEIGHT_STEPS(state->level);
    leader->motionFlags = 0;
    fdMapGridSetShake(4, 4, 1);
    scFieldScriptWait(30);
    fdScriptPlaySound(SE_RISE_WITH_SPARKS_HIGH);
    fdMapGridCopyMetatiles(22, 66, 3, 1, 7, 66);
    fdMapGridCopyMetatiles(22, 1, 3, 5, 7, 1);
    for (i = 0; i < SAND_RISE_MOVES; i++)
    {
        MAP_METATILE *metatiles;

        for (j = 0; j < AnkohlRuinsSandStepDelay; j++)
            scFieldScriptWait(1);
        state->level += AnkohlRuinsSandStep;
        metatiles     = map->layers[MAPGRID_LAYER_OVERHEAD].metatiles;
        metatiles    += leader->x.fixed / toFIXED(16)
                   + ((leader->z.fixed / toFIXED(16)) << 7);
        if (metatiles->collisionCode == METATILE_BEHAVIOR_SAND)
        {
            leader->y.fixed      += AnkohlRuinsSandStep;
            leader->groundHeight  = leader->y.fixed;
        }
        scFieldScriptWait(1);
        if (level == 2 && i == 0)
        {
            fdMapGridCopyMetatiles(11, 70, 1, 1, 11, 69);
            fdMapGridCopyMetatilesLayered(10, 68, 1, 1, 11, 68);
            fdMapGridCopyMetatileAttributes(10, 5, 1, 1, 11, 5);
        }
        if (level == 1 && i == SAND_RISE_MOVES - 1)
            fdMapGridCopyMetatilesLayered(18, 73, 1, 1, 11, 68);
    }
    fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
    scFieldScriptWait(5);
    leader->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    if (state->level < toFIXED(32))
    {
        AnkohlRuinsSandTimer = 0;
        slSetTickEvent(scAnkohlRuinsCountSandTime, EVENT_PASS_TICK);
    }
    else
    {
        fdMapGridCopyMetatilesLayered(69, 6, 1, 2, 68, 5);
        fdScriptSetFlag(FLAG_SAND_ROOM_FULL);
        fdScriptClearFlag(FLAG_NO_PLACE_TO_SAVE);
    }
    fdMapGridCopyMetatiles(18, 66, 3, 1, 7, 66);
    fdMapGridCopyMetatiles(18, 1, 3, 5, 7, 1);
    i = METATILE_HEIGHT_STEPS(state->level);
    for (row = 0; AnkohlRuinsFirstSandRows[row].level != SAND_ROWS_END; row++)
    {
        if (i >= AnkohlRuinsFirstSandRows[row].level)
        {
            for (dz = 0; dz < AnkohlRuinsFirstSandRows[row].height; dz++)
            {
                for (dx = 0; dx < AnkohlRuinsFirstSandRows[row].width; dx++)
                {
                    fdMapGridCopyMetatileAttributes(
                        21,
                        14 - i,
                        1,
                        1,
                        AnkohlRuinsFirstSandRows[row].x + dx,
                        AnkohlRuinsFirstSandRows[row].z + dz);
                    fdMapGridCopyMetatileAttributes(
                        25,
                        14 - i,
                        1,
                        1,
                        AnkohlRuinsFirstSandRows[row].x + dx,
                        AnkohlRuinsFirstSandRows[row].z + dz + 64);
                }
            }
        }
    }
    fdMapGridCopyMetatileAttributes(19, 14 - i, 2, 1, 2, 7);
    fdMapGridCopyMetatileAttributes(22, 14 - i, 2, 1, 13, 7);
    fdMapGridCopyMetatileAttributes(18, 14 - i, 1, 1, 7, 5);
    fdMapGridCopyMetatileAttributes(24, 14 - i, 1, 1, 9, 5);
    fdMapGridCopyMetatileAttributes(19, 14 - i, 2, 1, 2, 71);
    fdMapGridCopyMetatileAttributes(22, 14 - i, 2, 1, 13, 71);
    fdMapGridCopyMetatileAttributes(26, 14 - i, 1, 1, 7, 69);
    fdMapGridCopyMetatileAttributes(27, 14 - i, 1, 1, 9, 69);
    if (i == 2)
        fdMapGridCopyMetatileAttributes(18, 8, 1, 1, 11, 5);
}

static ANKOHL_RUINS_SAND_ROW AnkohlRuinsSecondSandRows[];

// The sand in the second sand room rises a step, as in the first
// (scAnkohlRuinsRaiseFirstSand), the shaking harder.
static void                  scAnkohlRuinsRaiseSecondSand(void)
{
    ACTOR     *leader = fdActorGet(MainRoutineStateWork.leaderActorId);
    MAP_STATE *map    = (MAP_STATE *)RamHeapSlots->mapGrid;
    ANKOHL_RUINS_SPR_STATE *state = &AnkohlRuinsSand;
    Sint32                  level;
    Sint16                  i;
    Sint16                  j;
    Sint32                  row;
    Sint16                  dz;
    Sint16                  dx;

    fdActorSetAnimation(MainRoutineStateWork.leaderActorId, ANIM_STILL);
    level               = METATILE_HEIGHT_STEPS(state->level);
    leader->motionFlags = 0;
    fdMapGridSetShake(5, 5, 1);
    scFieldScriptWait(30);
    fdScriptPlaySound(SE_RISE_WITH_SPARKS_HIGH);
    fdMapGridCopyMetatiles(22, 66, 3, 1, 7, 84);
    fdMapGridCopyMetatiles(22, 1, 3, 5, 7, 19);
    for (i = 0; i < SAND_RISE_MOVES; i++)
    {
        MAP_METATILE *metatiles;

        for (j = 0; j < AnkohlRuinsSandStepDelay; j++)
            scFieldScriptWait(1);
        state->level += AnkohlRuinsSandStep;
        metatiles     = map->layers[MAPGRID_LAYER_OVERHEAD].metatiles;
        metatiles    += leader->x.fixed / toFIXED(16)
                   + ((leader->z.fixed / toFIXED(16)) << 7);
        if (metatiles->collisionCode == METATILE_BEHAVIOR_SAND)
        {
            leader->y.fixed      += AnkohlRuinsSandStep;
            leader->groundHeight  = leader->y.fixed;
        }
        scFieldScriptWait(1);
        if (level == 2 && i == 0)
        {
            fdMapGridCopyMetatiles(11, 70, 1, 1, 11, 69);
            fdMapGridCopyMetatilesLayered(10, 68, 1, 1, 4, 86);
            fdMapGridCopyMetatileAttributes(4, 24, 1, 1, 4, 23);
        }
        if (level == 1 && i == SAND_RISE_MOVES - 1)
            fdMapGridCopyMetatilesLayered(18, 73, 1, 1, 4, 86);
    }
    fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
    scFieldScriptWait(5);
    leader->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    if (state->level < toFIXED(32))
    {
        AnkohlRuinsSandTimer = 0;
        slSetTickEvent(scAnkohlRuinsCountSandTime, EVENT_PASS_TICK);
    }
    else
    {
        fdMapGridCopyMetatilesLayered(69, 24, 1, 4, 68, 23);
        fdScriptSetFlag(FLAG_SAND_ROOM_FULL);
        fdScriptClearFlag(FLAG_NO_PLACE_TO_SAVE);
    }
    fdMapGridCopyMetatiles(18, 66, 3, 1, 7, 84);
    fdMapGridCopyMetatiles(18, 1, 3, 5, 7, 19);
    i = METATILE_HEIGHT_STEPS(state->level);
    for (row = 0; AnkohlRuinsSecondSandRows[row].level != SAND_ROWS_END; row++)
    {
        if (i >= AnkohlRuinsSecondSandRows[row].level)
        {
            for (dz = 0; dz < AnkohlRuinsSecondSandRows[row].height; dz++)
            {
                for (dx = 0; dx < AnkohlRuinsSecondSandRows[row].width; dx++)
                {
                    fdMapGridCopyMetatileAttributes(
                        21,
                        14 - i,
                        1,
                        1,
                        AnkohlRuinsSecondSandRows[row].x + dx,
                        AnkohlRuinsSecondSandRows[row].z + dz);
                    fdMapGridCopyMetatileAttributes(
                        25,
                        14 - i,
                        1,
                        1,
                        AnkohlRuinsSecondSandRows[row].x + dx,
                        AnkohlRuinsSecondSandRows[row].z + dz + 64);
                }
            }
        }
    }
    fdMapGridCopyMetatileAttributes(19, 14 - i, 2, 1, 2, 27);
    fdMapGridCopyMetatileAttributes(19, 14 - i, 2, 1, 13, 25);
    fdMapGridCopyMetatileAttributes(18, 14 - i, 1, 1, 7, 23);
    fdMapGridCopyMetatileAttributes(24, 14 - i, 1, 1, 9, 23);
    fdMapGridCopyMetatileAttributes(19, 14 - i, 2, 1, 2, 91);
    fdMapGridCopyMetatileAttributes(19, 14 - i, 2, 1, 13, 89);
    fdMapGridCopyMetatileAttributes(26, 14 - i, 1, 1, 7, 87);
    fdMapGridCopyMetatileAttributes(27, 14 - i, 1, 1, 9, 87);
    if (i == 2)
        fdMapGridCopyMetatileAttributes(18, 7, 1, 1, 4, 23);
}

// Felix steps onto the grey switch on the west ledge of the first sand room
// (metatile (1, 7)): the great stone face in the north wall opens its mouth and
// pours sand, which rises a step, then slowly another and another until the
// room is full. Saving is barred while it rises.
static void scAnkohlRuinsPressFirstSandSwitch(void)
{
    Sint32 done = scAnkohlRuinsFlagCheck(FLAG_FIRST_SAND_SWITCH_PRESSED);

    if (done == 0)
    {
        scFieldScriptEndLastingPsynergy(0);
        fdScriptPlaySound(SE_BUTTON_PRESS);
        scFieldScriptWait(15);
        fdScriptPlaySound(SE_FLAME_FLARE);
        fdMapGridCopyMetatiles(18, 66, 3, 1, 7, 66);
        fdMapGridSetShake(2, 2, 1);
        scFieldScriptWait(15);
        AnkohlRuinsSandStepDelay = 7;
        AnkohlRuinsSandTimer     = done;
        AnkohlRuinsSandRiseDelay = 200;
        AnkohlRuinsSandStep      = toFIXED(1) / 2;
        AnkohlRuinsSandRoom      = 1;
        fdScriptSetFlag(FLAG_NO_PLACE_TO_SAVE);
        scAnkohlRuinsRaiseFirstSand();
        fdScriptSetFlag(FLAG_FIRST_SAND_SWITCH_PRESSED);
    }
}

// Defines a sand room's door button: the first time it is stepped on, under
// `flag`, it clicks and the door at column `column` slides open with a boom,
// its three metatiles drawn open from row `pictureRow` down, and the door's
// metatile on `row` takes the attributes of (`openColumn`, `row`) so the party
// can walk through.
#define DEFINE_SAND_DOOR_BUTTON(                                               \
    name, flag, column, pictureRow, openColumn, row)                           \
    static void name(void)                                                     \
    {                                                                          \
        if (scAnkohlRuinsFlagCheck(flag) == 0)                                 \
        {                                                                      \
            fdScriptSetFlag(flag);                                             \
            fdScriptPlaySound(SE_BUTTON_PRESS);                                \
            fdScriptStart();                                                   \
            scFieldScriptEndLastingPsynergy(0);                                \
            fdMapGridCopyMetatiles(26, 70, 1, 3, column, pictureRow);          \
            scFieldScriptWait(20);                                             \
            fdScriptPlaySound(SE_BOOM);                                        \
            fdMapGridCopyMetatiles(26, 67, 1, 3, column, pictureRow);          \
            fdMapGridCopyMetatileAttributes(                                   \
                openColumn, row, 1, 1, column, row);                           \
            fdScriptEnd();                                                     \
        }                                                                      \
    }

// Felix steps on the first sand room's door button and the door in its
// north-east wall, metatile (14, 5), slides open. The button is the block 16
// pixels high at metatile (11, 5), east of the great stone face: once the sand
// has risen two steps, to 16 pixels, scAnkohlRuinsRaiseFirstSand gives that
// metatile the button's behaviour from metatile (18, 8), which the map keeps
// east of the rooms where no camera shows it, and the next rise takes it away
// again.
DEFINE_SAND_DOOR_BUTTON(
    scAnkohlRuinsOpenFirstSandDoor, FLAG_FIRST_SAND_DOOR_OPENED, 14, 65, 15, 5)

// Felix steps onto the grey switch on the east ledge of the second sand room
// (metatile (12, 25)): the great stone face in the north wall pours sand, which
// rises as in the first sand room but faster.
static void scAnkohlRuinsPressSecondSandSwitch(void)
{
    Sint32 done = scAnkohlRuinsFlagCheck(FLAG_SECOND_SAND_SWITCH_PRESSED);

    if (done == 0)
    {
        scFieldScriptEndLastingPsynergy(0);
        fdScriptPlaySound(SE_BUTTON_PRESS);
        scFieldScriptWait(15);
        fdScriptPlaySound(SE_FLAME_FLARE);
        fdMapGridCopyMetatiles(18, 66, 3, 1, 7, 84);
        fdMapGridSetShake(2, 2, 1);
        scFieldScriptWait(15);
        AnkohlRuinsSandStepDelay = 3;
        AnkohlRuinsSandTimer     = done;
        AnkohlRuinsSandRiseDelay = 100;
        AnkohlRuinsSandStep      = toFIXED(1) / 2;
        AnkohlRuinsSandRoom      = 2;
        fdScriptSetFlag(FLAG_NO_PLACE_TO_SAVE);
        scAnkohlRuinsRaiseSecondSand();
        fdScriptSetFlag(FLAG_SECOND_SAND_SWITCH_PRESSED);
    }
}

// Felix steps on the second sand room's door button and the door in its
// north-west wall, metatile (2, 23), slides open. The button is the block 16
// pixels high at metatile (4, 23), two metatiles east of the door: once the
// sand has risen two steps, to 16 pixels, scAnkohlRuinsRaiseSecondSand gives
// that metatile the button's behaviour from metatile (18, 7), which the map
// keeps east of the rooms where no camera shows it, and the next rise takes it
// away again.
DEFINE_SAND_DOOR_BUTTON(
    scAnkohlRuinsOpenSecondSandDoor, FLAG_SECOND_SAND_DOOR_OPENED, 2, 83, 1, 23)

// The great stone face slides south down its corridor, shoving Felix ahead of
// it if he stands in its way and carrying him along if he stands right behind
// it, unless he is under the Sand; it stops at the corridor's foot. It moves
// four fifths of a pixel a tick. While it passes the sand patch midway, from
// row 31 until it reaches row 37, Sand cannot end (FLAG_SAND_CANNOT_END). Past
// row 41 it stops, the shaking dies away with a sound, and the six metatiles at
// the corridor's foot where it comes to rest, (13, 41) to (15, 42), where the
// corridor opens onto the hall below, become wall: Felix cannot walk through
// the face there, and the metatiles that set the slide off are gone with them.
// FLAG_GREAT_FACE_AT_REST keeps them so for this visit.
static void scAnkohlRuinsSlideGreatFace(void)
{
    ACTOR       *camera = FieldStateWork->camera;
    ACTOR       *face   = fdActorGetById(ACTOR_GREAT_FACE);
    ACTOR       *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    FIELD_STATE *state  = (FIELD_STATE *)RamHeapSlots->fieldState;
    Sint32       column;
    Sint32       row;

    if (slGameFlagGet(FLAG_FIELD_HANDLING_REQUESTS)
        && state->stepCue != METATILE_BEHAVIOR_GREAT_FACE_CORRIDOR_FOOT)
        return;
    face->z.fixed += toFIXED(4) / 5;
    column         = FIELD_METATILE(leader->x.fixed);
    if (MainRoutineStateWork.movementMode != LEADER_MOVEMENT_SAND && column > 12
        && column <= 15)
    {
        if (face->z.fixed + toFIXED(24) >= leader->z.fixed
            && leader->z.fixed >= face->z.fixed)
        {
            leader->z.fixed = face->z.fixed + toFIXED(24);
            camera->z.fixed = face->z.fixed + toFIXED(24);
        }
        if (face->z.fixed >= leader->z.fixed
            && leader->z.fixed >= face->z.fixed - toFIXED(16))
        {
            leader->z.fixed = face->z.fixed - toFIXED(16);
            camera->z.fixed = face->z.fixed - toFIXED(16);
        }
    }
    row = FIELD_METATILE(face->z.fixed);
    if ((Uint16)(row - 31) <= 4
        && !scAnkohlRuinsFlagCheck(FLAG_SAND_CANNOT_END))
    {
        fdMapGridCopyMetatileAttributes(35, 83, 5, 4, 12, 96);
        fdScriptSetFlag(FLAG_SAND_CANNOT_END);
    }
    if (row == 37 && scAnkohlRuinsFlagCheck(FLAG_SAND_CANNOT_END))
    {
        fdMapGridCopyMetatileAttributes(40, 83, 5, 4, 12, 96);
        fdScriptClearFlag(FLAG_SAND_CANNOT_END);
    }
    if (row > 41)
    {
        scFieldCloseEvent(scAnkohlRuinsSlideGreatFace);
        fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
        fdMapGridCopyMetatileAttributes(41, 48, 3, 2, 13, 41);
        fdScriptSetFlag(FLAG_GREAT_FACE_AT_REST);
        fdScriptClearFlag(FLAG_NO_PLACE_TO_SAVE);
        fdScriptClearFlag(FLAG_NO_ENCOUNTERS_IN_AREA);
        fdScriptPlaySound(SE_BANE_ESCAPE);
    }
}

// Once the great face is whole, Felix stepping into the foot of its corridor
// (metatiles (13, 42) to (15, 42)) sets it moving: there is a rush, the ground
// shakes, the camera looks up the corridor at the face as it starts to slide
// down towards him, and then follows Felix again. Saving and battles are barred
// while it slides.
static void scAnkohlRuinsStartGreatFaceSliding(void)
{
    Sint32 z = FIELD_METATILE(fdActorGet(ACTOR_GREAT_FACE)->z.fixed);

    if (fdScriptGetFlag(FLAG_GREAT_FACE_HALF_PLACED) != 0 && z == 24)
    {
        Sint32 found = slFindEvent(scAnkohlRuinsSlideGreatFace);

        if (found == -1)
        {
            fdScriptStart();
            scFieldScriptEndLastingPsynergy(0);
            fdScriptPlaySound(SE_RUSH);
            fdMapGridSetShake(2, 2, 1);
            scFieldScriptWait(10);
            fdCameraMoveTo(232, CAMERA_KEEP, 392, 1);
            fdCameraWaitForArrival();
            slSetTickEvent(scAnkohlRuinsSlideGreatFace, EVENT_PASS_TICK);
            scFieldScriptWait(40);
            scScriptCameraFollowActor(MainRoutineStateWork.leaderActorId, 1);
            fdCameraWaitForArrival();
            fdMapGridCopyMetatileAttributes(13, 30, 3, 2, 13, z);
            fdMapGridCopyMetatileAttributes(14, 87, 1, 1, 14, 88);
            fdScriptSetFlag(FLAG_NO_PLACE_TO_SAVE);
            fdScriptSetFlag(FLAG_NO_ENCOUNTERS_IN_AREA);
            fdScriptEnd();
        }
    }
}

// Once the great face is whole, Felix stepping right in front of it at the top
// of its corridor (metatile (13, 26)) sets it sliding at once, the ground
// shaking, with no look up the corridor.
static void scAnkohlRuinsStartGreatFaceSlidingUpClose(void)
{
    Sint32 z = FIELD_METATILE(fdActorGet(ACTOR_GREAT_FACE)->z.fixed);

    if (fdScriptGetFlag(FLAG_GREAT_FACE_HALF_PLACED) != 0 && z == 24)
    {
        void (*callback)(void) = scAnkohlRuinsSlideGreatFace;

        if (slFindEvent(callback) == -1)
        {
            fdMapGridSetShake(2, 2, 1);
            slSetTickEvent(callback, EVENT_PASS_TICK);
            fdMapGridCopyMetatileAttributes(13, 30, 3, 2, 13, z);
            fdMapGridCopyMetatileAttributes(14, 87, 1, 1, 14, 88);
            fdScriptSetFlag(FLAG_NO_PLACE_TO_SAVE);
            fdScriptSetFlag(FLAG_NO_ENCOUNTERS_IN_AREA);
            fdScriptEnd();
        }
    }
}

static CUE  AnkohlRuinsCues[];
static CUE  AnkohlRuinsFirstFloorCues[];
static CUE  AnkohlRuinsSecondFloorCues[];
static CUE  AnkohlRuinsThirdFloorCues[];
static CUE  AnkohlRuinsFourthFloorCues[];
static CUE  AnkohlRuinsFifthFloorCues[];
static CUE  AnkohlRuinsSandRoomsCues[];
static CUE  AnkohlRuinsLeftProngCues[];

// Felix pushes the half face in the room of brown and red blocks on the fifth
// floor into the gap Reveal shows (metatile (26, 35)): it falls in, and the
// screen fades to the fourth floor below, where it drops in from above with a
// thump, then back to Felix.
static void scAnkohlRuinsPushFaceHalfIntoGap(void)
{
    ACTOR *actor = fdActorGet(ACTOR_FACE_HALF_FOR_THE_GAP);

    if (FIELD_METATILE(actor->x.fixed) == GAP_COLUMN
        && FIELD_METATILE(actor->z.fixed) == GAP_ROW)
    {
        fdScriptSetFlag(FLAG_FACE_HALF_PUSHED_INTO_GAP);
        fdScriptPlaySound(SE_DUST_PUFF);
        scActorWaitToLandWithSound(ACTOR_FACE_HALF_FOR_THE_GAP, 0);
        fdActorSetPos(ACTOR_FACE_HALF_FOR_THE_GAP, 0, 0);
        fdActorTableSnapshot();
        scFieldScriptSetExitRequest(
            ANKOHL_RUINS_FIFTH_FLOOR_TO_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH_C);
    }
// The Japanese edition copies metatiles here.
#if !ANKOHL_GAP_OPENS_FOR_MOVE_ONLY_WHILE_REVEALED
    fdMapGridCopyMetatiles(40, 98, 3, 5, 25, 98);
#endif
}

// Reveal on the fifth floor shows a gap in the floor of the room of brown and
// red blocks, beside the half face (metatiles (25, 34) to (27, 38)).
static void scAnkohlRuinsRevealGap(void)
{
// The Japanese edition leaves the flag alone.
#if ANKOHL_GAP_OPENS_FOR_MOVE_ONLY_WHILE_REVEALED
    fdScriptSetFlag(FLAG_ANKOHL_RUINS_REVEAL_SHOWN);
#endif
    fdMapGridCopyMetatiles(35, 34, 3, 5, 25, 34);
    fdMapGridCopyMetatiles(35, 98, 3, 3, 25, 98);
}

// As Reveal fades, the gap in the room of brown and red blocks is hidden again.
static void scAnkohlRuinsHideGap(void)
{
#if ANKOHL_GAP_OPENS_FOR_MOVE_ONLY_WHILE_REVEALED
    fdScriptClearFlag(FLAG_ANKOHL_RUINS_REVEAL_SHOWN);
#endif
    fdMapGridCopyMetatiles(40, 34, 3, 5, 25, 34);
    fdMapGridCopyMetatiles(40, 98, 3, 3, 25, 98);
}

// Nothing visible happens to the sand when Felix casts Reveal in the sand
// rooms; the game stops trimming the sand's edge while Reveal is up.
static void scAnkohlRuinsStartReveal(void)
{
    slGameFlagSet(FLAG_ANKOHL_RUINS_REVEAL_SHOWN);
}

// As Reveal fades in the sand rooms the sand's edge is trimmed again.
static void scAnkohlRuinsEndReveal(void)
{
    slGameFlagClear(FLAG_ANKOHL_RUINS_REVEAL_SHOWN);
}

const CUE *scGetCues(void)
{
    if (MainRoutineStateWork.next == SCENE_ANKOHL_RUINS_FIRST_FLOOR)
        return AnkohlRuinsFirstFloorCues;
    if (MainRoutineStateWork.next == SCENE_ANKOHL_RUINS_SECOND_FLOOR)
        return AnkohlRuinsSecondFloorCues;
    if (MainRoutineStateWork.next == SCENE_ANKOHL_RUINS_THIRD_FLOOR)
        return AnkohlRuinsThirdFloorCues;
    if (MainRoutineStateWork.next == SCENE_ANKOHL_RUINS_FOURTH_FLOOR)
        return AnkohlRuinsFourthFloorCues;
    if (MainRoutineStateWork.next == SCENE_ANKOHL_RUINS_FIFTH_FLOOR)
        return AnkohlRuinsFifthFloorCues;
    if (MainRoutineStateWork.next == SCENE_ANKOHL_RUINS_SAND_ROOMS)
        return AnkohlRuinsSandRoomsCues;
    if (MainRoutineStateWork.next == SCENE_ANKOHL_RUINS_LEFT_PRONG)
        return AnkohlRuinsLeftProngCues;
    return AnkohlRuinsCues;
}

#include "shared/prong_sparkle.c"

// Sets up the room the party comes into: what Move and Whirlwind have done
// stays done, the great face rests where it slid, the fourth floor's sand slope
// stands and the half pushed through the gap drops in, the sand flows, the sand
// rooms' sand stands at its level, and the Left Prong sparkles.
#if FIX_FUNCTION_SIGNATURES
Sint32 scInit(void)
#else
Sint32 scInit(Sint32 unused)
#endif
{
    MAIN_ROUTINE_STATE *state = &MainRoutineStateWork;
    Sint32              scene = state->next;
    ACTOR              *actor;

    if (scene == SCENE_ANKOHL_RUINS_FIRST_FLOOR)
    {
        fdEffectStartBlankOverlay(0);
        if (slGameFlagGet(FLAG_STONE_FACE_MOVED(ACTOR_STONE_FACE_A)))
            fdActorSetPos(ACTOR_STONE_FACE_A, 0, 0);
        if (slGameFlagGet(FLAG_STONE_FACE_MOVED(ACTOR_STONE_FACE_B)))
            fdActorSetPos(ACTOR_STONE_FACE_B, 0, 0);
        if (slGameFlagGet(FLAG_STONE_FACE_MOVED(ACTOR_STONE_FACE_C)))
            fdActorSetPos(ACTOR_STONE_FACE_C, 0, 0);
        if (slGameFlagGet(FLAG_STONE_FACE_MOVED(ACTOR_STONE_FACE_D)))
            fdActorSetPos(ACTOR_STONE_FACE_D, 0, 0);
        if (slGameFlagGet(FLAG_STONE_FACE_MOVED(ACTOR_STONE_FACE_E)))
            fdActorSetPos(ACTOR_STONE_FACE_E, 0, 0);
        if (slGameFlagGet(FLAG_STONE_FACE_MOVED(ACTOR_STONE_FACE_F)))
            fdActorSetPos(ACTOR_STONE_FACE_F, 0, 0);
        if (slGameFlagGet(FLAG_STONE_FACE_MOVED(ACTOR_STONE_FACE_G)))
            fdActorSetPos(ACTOR_STONE_FACE_G, 0, 0);
        if (slGameFlagGet(
                FLAG_FIRST_FLOOR_WEEDS_SCATTERED(ACTOR_FIRST_FLOOR_WEEDS_A)))
            fdActorSetPos(ACTOR_FIRST_FLOOR_WEEDS_A, 0, 0);
        if (slGameFlagGet(
                FLAG_FIRST_FLOOR_WEEDS_SCATTERED(ACTOR_FIRST_FLOOR_WEEDS_B)))
            fdActorSetPos(ACTOR_FIRST_FLOOR_WEEDS_B, 0, 0);
        if (slGameFlagGet(
                FLAG_FIRST_FLOOR_WEEDS_SCATTERED(ACTOR_FIRST_FLOOR_WEEDS_C)))
            fdActorSetPos(ACTOR_FIRST_FLOOR_WEEDS_C, 0, 0);
        if (slGameFlagGet(
                FLAG_FIRST_FLOOR_WEEDS_SCATTERED(ACTOR_FIRST_FLOOR_WEEDS_D)))
            fdActorSetPos(ACTOR_FIRST_FLOOR_WEEDS_D, 0, 0);
        if (slGameFlagGet(
                FLAG_FIRST_FLOOR_WEEDS_SCATTERED(ACTOR_FIRST_FLOOR_WEEDS_E)))
            fdActorSetPos(ACTOR_FIRST_FLOOR_WEEDS_E, 0, 0);
        if (slGameFlagGet(
                FLAG_FIRST_FLOOR_WEEDS_SCATTERED(ACTOR_FIRST_FLOOR_WEEDS_F)))
            fdActorSetPos(ACTOR_FIRST_FLOOR_WEEDS_F, 0, 0);
        if (slGameFlagGet(
                FLAG_FIRST_FLOOR_WEEDS_SCATTERED(ACTOR_FIRST_FLOOR_WEEDS_G)))
            fdActorSetPos(ACTOR_FIRST_FLOOR_WEEDS_G, 0, 0);
        if (slGameFlagGet(
                FLAG_FIRST_FLOOR_WEEDS_SCATTERED(ACTOR_FIRST_FLOOR_WEEDS_H)))
            fdActorSetPos(ACTOR_FIRST_FLOOR_WEEDS_H, 0, 0);
        if (slGameFlagGet(
                FLAG_FIRST_FLOOR_WEEDS_SCATTERED(ACTOR_FIRST_FLOOR_WEEDS_I)))
            fdActorSetPos(ACTOR_FIRST_FLOOR_WEEDS_I, 0, 0);
        if (slGameFlagGet(
                FLAG_FIRST_FLOOR_WEEDS_SCATTERED(ACTOR_FIRST_FLOOR_WEEDS_J)))
            fdActorSetPos(ACTOR_FIRST_FLOOR_WEEDS_J, 0, 0);
        if (slGameFlagGet(
                FLAG_FIRST_FLOOR_WEEDS_SCATTERED(ACTOR_FIRST_FLOOR_WEEDS_K)))
            fdActorSetPos(ACTOR_FIRST_FLOOR_WEEDS_K, 0, 0);
        if (slGameFlagGet(
                FLAG_FIRST_FLOOR_WEEDS_SCATTERED(ACTOR_FIRST_FLOOR_WEEDS_L)))
            fdActorSetPos(ACTOR_FIRST_FLOOR_WEEDS_L, 0, 0);
        if (slGameFlagGet(
                FLAG_FIRST_FLOOR_WEEDS_SCATTERED(ACTOR_FIRST_FLOOR_WEEDS_M)))
            fdActorSetPos(ACTOR_FIRST_FLOOR_WEEDS_M, 0, 0);
        if (slGameFlagGet(
                FLAG_FIRST_FLOOR_WEEDS_SCATTERED(ACTOR_FIRST_FLOOR_WEEDS_N)))
            fdActorSetPos(ACTOR_FIRST_FLOOR_WEEDS_N, 0, 0);
        if (slGameFlagGet(FLAG_NUT_CHEST_PILLAR_MOVED))
        {
            fdActorSetPos(ACTOR_NUT_CHEST_PILLAR, 72, 88);
            fdMapGridCopyMetatileAttributes(4, 68, 1, 1, 2, 69);
        }
    }
    else if (scene == SCENE_ANKOHL_RUINS_SECOND_FLOOR)
    {
        if (slGameFlagGet(
                FLAG_SECOND_FLOOR_WEEDS_SCATTERED(ACTOR_SECOND_FLOOR_WEEDS_A)))
            fdActorSetPos(ACTOR_SECOND_FLOOR_WEEDS_A, 0, 0);
        if (slGameFlagGet(
                FLAG_SECOND_FLOOR_WEEDS_SCATTERED(ACTOR_SECOND_FLOOR_WEEDS_B)))
            fdActorSetPos(ACTOR_SECOND_FLOOR_WEEDS_B, 0, 0);
        if (slGameFlagGet(
                FLAG_SECOND_FLOOR_WEEDS_SCATTERED(ACTOR_SECOND_FLOOR_WEEDS_C)))
            fdActorSetPos(ACTOR_SECOND_FLOOR_WEEDS_C, 0, 0);
        if (slGameFlagGet(FLAG_SECOND_FLOOR_FACE_HALF_PLACED))
        {
            Sint32 column;

            actor              = fdActorGetById(ACTOR_SECOND_FLOOR_FACE_HALF);
            actor->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
            fdActorSetPos(ACTOR_SECOND_FLOOR_FACE_HALF, 200, 88);
            column = 10;
            fdMapGridCopyMetatiles(35, 6, 7, 16, column, 7);
            fdMapGridCopyMetatiles(35, 70, 7, 16, column, 71);
            if (state->entrance
                    == ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_EAST
                || state->entrance
                       == WAY_SECOND_FLOOR_FACE_HALL_TO_SOUTH_HALL_WEST
                || state->entrance
                       == WAY_SECOND_FLOOR_FACE_HALL_TO_SOUTH_HALL_EAST)
                fdScriptPlaySound(SE_ANKOHL_RUINS_PIECE);
        }
    }
    else if (scene == SCENE_ANKOHL_RUINS_THIRD_FLOOR)
    {
        if (slGameFlagGet(FLAG_THIRD_FLOOR_PILLAR_MOVED))
        {
            fdActorSetPos(ACTOR_THIRD_FLOOR_PILLAR, 520, 104);
            fdMapGridCopyMetatileAttributes(32, 69, 1, 1, 33, 69);
        }
        if (slGameFlagGet(FLAG_GREAT_FACE_HALF_PLACED))
        {
            fdActorSetPos(ACTOR_GREAT_FACE_HALF, 0, 0);
            fdActorSetAnimation(ACTOR_GREAT_FACE, 4);
        }
        if (slGameFlagGet(FLAG_GREAT_FACE_AT_REST))
        {
            Sint32 column = 13;

            fdMapGridCopyMetatileAttributes(13, 30, 3, 2, column, 24);
            fdMapGridCopyMetatileAttributes(14, 87, 1, 1, 14, 88);
            fdMapGridCopyMetatileAttributes(41, 48, 3, 2, column, 41);
        }
    }
    else if (scene == SCENE_ANKOHL_RUINS_FOURTH_FLOOR)
    {
        if (slGameFlagGet(
                FLAG_FOURTH_FLOOR_WEEDS_SCATTERED(ACTOR_FOURTH_FLOOR_WEEDS_A)))
            fdActorSetPos(ACTOR_FOURTH_FLOOR_WEEDS_A, 0, 0);
        if (slGameFlagGet(
                FLAG_FOURTH_FLOOR_WEEDS_SCATTERED(ACTOR_FOURTH_FLOOR_WEEDS_B)))
            fdActorSetPos(ACTOR_FOURTH_FLOOR_WEEDS_B, 0, 0);
        if (slGameFlagGet(
                FLAG_FOURTH_FLOOR_WEEDS_SCATTERED(ACTOR_FOURTH_FLOOR_WEEDS_C)))
            fdActorSetPos(ACTOR_FOURTH_FLOOR_WEEDS_C, 0, 0);
        if (slGameFlagGet(
                FLAG_FOURTH_FLOOR_WEEDS_SCATTERED(ACTOR_FOURTH_FLOOR_WEEDS_D)))
            fdActorSetPos(ACTOR_FOURTH_FLOOR_WEEDS_D, 0, 0);
        if (slGameFlagGet(
                FLAG_FOURTH_FLOOR_WEEDS_SCATTERED(ACTOR_FOURTH_FLOOR_WEEDS_E)))
            fdActorSetPos(ACTOR_FOURTH_FLOOR_WEEDS_E, 0, 0);
        if (slGameFlagGet(
                FLAG_FOURTH_FLOOR_WEEDS_SCATTERED(ACTOR_FOURTH_FLOOR_WEEDS_F)))
            fdActorSetPos(ACTOR_FOURTH_FLOOR_WEEDS_F, 0, 0);
        if (slGameFlagGet(
                FLAG_FOURTH_FLOOR_WEEDS_SCATTERED(ACTOR_FOURTH_FLOOR_WEEDS_G)))
            fdActorSetPos(ACTOR_FOURTH_FLOOR_WEEDS_G, 0, 0);
        if (slGameFlagGet(FLAG_FOURTH_FLOOR_PILLAR_MOVED))
            fdActorSetPos(ACTOR_FOURTH_FLOOR_PILLAR, 40, 776);
        if (slGameFlagGet(FLAG_FOURTH_FLOOR_SECOND_PILLAR_MOVED))
            fdActorSetPos(ACTOR_FOURTH_FLOOR_SECOND_PILLAR, 632, 456);
        if (slGameFlagGet(FLAG_FOURTH_FLOOR_THIRD_PILLAR_MOVED))
        {
            fdActorSetPos(ACTOR_FOURTH_FLOOR_THIRD_PILLAR, 616, 136);
            fdMapGridCopyMetatiles(37, 70, 1, 1, 37, 71);
        }
        if (slGameFlagGet(FLAG_LEFT_FACE_HALF_PLACED))
        {
            actor              = fdActorGetById(ACTOR_LEFT_FACE_HALF);
            actor->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
            fdActorSetPos(ACTOR_LEFT_FACE_HALF, 200, 728);
        }
        if (slGameFlagGet(FLAG_RIGHT_FACE_HALF_PLACED))
        {
            actor = fdActorGetById(ACTOR_RIGHT_FACE_HALF);
            fdActorSetPos(ACTOR_RIGHT_FACE_HALF, 232, 728);
            actor->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
        }
        else if (slGameFlagGet(FLAG_FACE_HALF_PUSHED_INTO_GAP)
                 && !slGameFlagGet(FLAG_KEEP_PARTY_POSITION))
        {
            fdActorSetPos(ACTOR_RIGHT_FACE_HALF, 328, 760);
        }
        if (slGameFlagGet(FLAG_RIGHT_FACE_HALF_PLACED)
            && slGameFlagGet(FLAG_LEFT_FACE_HALF_PLACED))
        {
            Sint32 column;

            if (MainRoutineStateWork.entrance
                    >= FOURTH_FLOOR_HALL_FIRST_ENTRANCE
                && MainRoutineStateWork.entrance
                       <= FOURTH_FLOOR_HALL_SOUND_LAST_ENTRANCE)
                fdScriptPlaySound(SE_ANKOHL_RUINS_PIECE);
            column = 12;
            fdMapGridCopyMetatiles(16, 27, 3, 13, column, 47);
            fdMapGridCopyMetatiles(16, 91, 3, 13, column, 111);
        }
#if PIT_FALL_DUST_LANDING
        if (!slGameFlagGet(FLAG_KEEP_PARTY_POSITION)
            && MainRoutineStateWork.entrance
                   == ANKOHL_RUINS_FOURTH_FLOOR_FROM_ANKOHL_RUINS_FIFTH_FLOOR_SOUTHWEST)
        {
            scAnkohlRuinsLandFromFall();
#    if ANKOHL_PIT_FALL_DOES_NOT_REPEAT
            fdScriptClearFlag(FLAG_ARRIVE_FALLING);
#    endif
        }
#endif
        {
            MAIN_ROUTINE_STATE *state = &MainRoutineStateWork;

            if (state->entrance
                == ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_FIFTH_FLOOR_SOUTH_C)
            {
                Sint32 ticks;

                fdScriptStart();
                scFieldScriptEndLastingPsynergy(0);
                fdCameraMoveTo(CAMERA_KEEP, CAMERA_KEEP, CAMERA_KEEP, 0);
                fdActorSetPos(state->leaderActorId, 0, 0);
                fdActorSetPos(ACTOR_RIGHT_FACE_HALF, 0, 0);
                fdScriptStartScreenTransition();
                scFieldScriptWait(15);
                actor = fdActorGetById(ACTOR_RIGHT_FACE_HALF);
                fdActorSetPos(ACTOR_RIGHT_FACE_HALF, 328, 760);
                actor->y.fixed     += toFIXED(128);
                ticks               = 60;
                actor->motionFlags  = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
                for (; ticks != 0; ticks--)
                {
                    slSynch(1);
                    if (actor->velocityY > -1)
                        break;
                }
                fdScriptPlaySound(SE_THUMP);
                scFieldScriptWait(60);
                fdScriptSetFlag(FLAG_KEEP_PARTY_POSITION);
                scFieldScriptSetExitRequest(
                    ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_FIFTH_FLOOR_SOUTH_C);
            }
        }
        if (MainRoutineStateWork.entrance >= FOURTH_FLOOR_HALL_FIRST_ENTRANCE
            && MainRoutineStateWork.entrance
                   <= ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_FIFTH_FLOOR_SOUTH_B)
            slSetTickEvent(scAnkohlRuinsFlowWithSand, EVENT_PASS_TICK);
    }
    else if (scene == SCENE_ANKOHL_RUINS_FIFTH_FLOOR)
    {
        if (slGameFlagGet(FLAG_FACE_HALF_PUSHED_INTO_GAP))
            fdActorSetPos(ACTOR_FACE_HALF_FOR_THE_GAP, 0, 0);
        if (slGameFlagGet(FLAG_FIFTH_FLOOR_PILLAR_MOVED))
        {
            fdActorSetPos(ACTOR_FIFTH_FLOOR_PILLAR, 280, 312);
            fdMapGridCopyMetatileAttributes(16, 84, 1, 1, 18, 84);
        }
        // Coming into the room where the face pours sand, from the south-west
        // room or down from the Left Prong.
        if (state->entrance == WAY_FIFTH_FLOOR_SAND_FACE_TO_SOUTHWEST
            || state->entrance
                   == ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_LEFT_PRONG)
        {
            fdScriptPlaySound(SE_ANKOHL_RUINS_PIECE);
            slSetTickEvent(scAnkohlRuinsFlowWithSand, EVENT_PASS_TICK);
        }
    }
    else if (scene == SCENE_ANKOHL_RUINS_SAND_ROOMS)
    {
        // Coming into either sand room from outside.
        if (state->entrance
            <= ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_FOURTH_FLOOR_NORTH)
#if FIX_FUNCTION_SIGNATURES
            scAnkohlRuinsInitSand(0);
#else
            scAnkohlRuinsInitSand(unused);
#endif
        if (slGameFlagGet(FLAG_FIRST_SAND_DOOR_OPENED))
        {
            Sint32 x = 14;

            fdMapGridCopyMetatiles(26, 67, 1, 3, x, 65);
            fdMapGridCopyMetatileAttributes(15, 5, 1, 1, x, 5);
        }
        if (slGameFlagGet(FLAG_SECOND_SAND_DOOR_OPENED))
        {
            Sint32 x = 2;

            fdMapGridCopyMetatiles(26, 67, 1, 3, x, 83);
            fdMapGridCopyMetatileAttributes(1, 23, 1, 1, x, 23);
        }
        if (slGameFlagGet(FLAG_KEEP_PARTY_POSITION)
            && slGameFlagGet(FLAG_SAND_ROOM_FULL))
        {
            FIXED level           = toFIXED(32);

            AnkohlRuinsSand.level = level;
            // The first sand room's two entrances.
            if (state->entrance
                    >= ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_THIRD_FLOOR
                && state->entrance
                       <= ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_FIFTH_FLOOR)
            {
                Sint32 z;
                Sint32 x;

                x = 4;
                z = 5;
                fdMapGridCopyMetatileAttributes(25, 22, 9, 2, x, z);
                fdMapGridCopyMetatileAttributes(25, 86, 9, 2, x, 69);
                {
                    Sint32 x = 1;

                    fdMapGridCopyMetatileAttributes(22, 24, 15, 7, x, 7);
                    fdMapGridCopyMetatileAttributes(22, 88, 15, 7, x, 71);
                }
                fdMapGridCopyMetatilesLayered(69, 6, 1, 2, 68, z);
            }
            // The second sand room's two entrances.
            if (state->entrance
                    >= ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH
                && state->entrance
                       <= ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_FOURTH_FLOOR_NORTH)
            {
                Sint32 z;
                Sint32 x;

                x = 4;
                z = 23;
                fdMapGridCopyMetatileAttributes(25, 22, 9, 2, x, z);
                fdMapGridCopyMetatileAttributes(25, 86, 9, 2, x, 87);
                {
                    Sint32 x = 1;

                    fdMapGridCopyMetatileAttributes(22, 24, 15, 7, x, 25);
                    fdMapGridCopyMetatileAttributes(22, 88, 15, 7, x, 89);
                }
                fdMapGridCopyMetatilesLayered(69, 24, 1, 4, 68, z);
            }
            actor               = fdActorGetById(state->leaderActorId);
            actor->groundHeight = level;
            actor->y.fixed      = level;
            scFieldScriptWait(1);
            fdMapGridCenterOnFollowedPoint();
        }
    }
    else if (scene == SCENE_ANKOHL_RUINS_LEFT_PRONG)
    {
        actor = fdActorGetById(ACTOR_LEFT_PRONG_CHEST);
        if (actor != NULL)
        {
            actor->motionFlags  = 0;
            actor->groundHeight = toFIXED(72);
            actor->y.fixed      = toFIXED(72);
            actor->update       = (OBJECT_UPDATE)scProngSparkle;
        }
    }
    return 0;
}

Sint32 scPrepareMap(void)
{
    return 0;
}

// clang-format off

// The first sand room's metatile blocks, each with the sand level that covers it, ended by
// SAND_ROWS_END.
static ANKOHL_RUINS_SAND_ROW AnkohlRuinsFirstSandRows[] = {
    {0, 15, 4, 1, 8},  {0, 3, 3, 4, 5},   {0, 6, 2, 7, 6},
    {0, 1, 1, 10, 5},  {0, 1, 1, 12, 5},  {2, 1, 1, 11, 5},
    {2, 15, 1, 1, 12}, {4, 15, 1, 1, 13}, {SAND_ROWS_END},
};

// The second sand room's metatile blocks, each with the sand level that covers it, ended by
// SAND_ROWS_END.
static ANKOHL_RUINS_SAND_ROW AnkohlRuinsSecondSandRows[] = {
    {0, 15, 2, 1, 28}, {0, 12, 2, 4, 26}, {0, 8, 2, 4, 24},
    {0, 2, 1, 5, 23},  {0, 2, 1, 10, 23}, {0, 1, 1, 15, 25},
    {2, 1, 1, 4, 23},  {2, 15, 1, 1, 30}, {4, 15, 1, 1, 31},
    {SAND_ROWS_END},
};

const Sint32 *FieldEffectDurationScripts[] = {
    FieldEffectShortScript,
    FieldEffectMediumScript,
    FieldEffectLongScript,
};

SCENE_ENTRANCE SceneEntrances[] = {
    {0, CONDITION_ALWAYS, 136, 0, 120, FACING_WEST, 0, -1, -1, -1, -1, 0},
    {SCENE_TABLE_END},
};

// The fifth floor's way out onto the top of the ruins.
static SCENE_REGION AnkohlRuinsFifthFloorExitRegions[] = {
    {819, 238, 852, 827, 246, 860, CONDITION_ALWAYS,
     ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_LEFT_PRONG},
    {SCENE_TABLE_END},
};

// The way back down from the top of the ruins to the fifth floor.
static SCENE_REGION AnkohlRuinsLeftProngExitRegions[] = {
    {180, -26, 164, 188, -18, 172, CONDITION_ALWAYS,
     ANKOHL_RUINS_LEFT_PRONG_ANKOHL_RUINS_FIFTH_FLOOR},
    {SCENE_TABLE_END},
};

Uint32 SceneExits[] = {
    SCENE_EXITS(AnkohlRuinsEntrance),
    SCENE_EXIT(ANKOHL_RUINS_ENTRANCE_WORLD_MAP, WorldMap, WORLD_MAP_ANKOHL_RUINS_ENTRANCE),
    SCENE_EXIT(ANKOHL_RUINS_ENTRANCE_ANKOHL_RUINS_FIRST_FLOOR, AnkohlRuinsFirstFloor,
               ANKOHL_RUINS_FIRST_FLOOR_ANKOHL_RUINS_ENTRANCE),
    SCENE_EXITS(AnkohlRuinsFirstFloor),
    SCENE_EXIT(ANKOHL_RUINS_FIRST_FLOOR_ANKOHL_RUINS_ENTRANCE, AnkohlRuinsEntrance,
               ANKOHL_RUINS_ENTRANCE_ANKOHL_RUINS_FIRST_FLOOR),
    SCENE_EXIT(WAY_FIRST_FLOOR_ENTRY_HALL_TO_STONE_FACES, AnkohlRuinsFirstFloor,
               WAY_FIRST_FLOOR_STONE_FACES_TO_ENTRY_HALL),
    SCENE_EXIT(WAY_FIRST_FLOOR_ENTRY_HALL_TO_SOUTHEAST_CHESTS, AnkohlRuinsFirstFloor,
               WAY_FIRST_FLOOR_SOUTHEAST_CHESTS_TO_ENTRY_HALL),
    SCENE_EXIT(WAY_FIRST_FLOOR_ENTRY_HALL_TO_NORTHEAST_CHESTS, AnkohlRuinsFirstFloor,
               WAY_FIRST_FLOOR_NORTHEAST_CHESTS_TO_ENTRY_HALL),
    SCENE_EXIT(WAY_FIRST_FLOOR_SOUTHEAST_CHESTS_TO_ENTRY_HALL, AnkohlRuinsFirstFloor,
               WAY_FIRST_FLOOR_ENTRY_HALL_TO_SOUTHEAST_CHESTS),
    SCENE_EXIT(WAY_FIRST_FLOOR_NORTHEAST_CHESTS_TO_ENTRY_HALL, AnkohlRuinsFirstFloor,
               WAY_FIRST_FLOOR_ENTRY_HALL_TO_NORTHEAST_CHESTS),
    SCENE_EXIT(ANKOHL_RUINS_FIRST_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_SOUTHWEST,
               AnkohlRuinsSecondFloor,
               ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_FIRST_FLOOR_SOUTHWEST),
    SCENE_EXIT(WAY_FIRST_FLOOR_EAST_TO_STONE_FACES, AnkohlRuinsFirstFloor,
               WAY_FIRST_FLOOR_STONE_FACES_TO_EAST),
    SCENE_EXIT(WAY_FIRST_FLOOR_SOUTHWEST_TO_STONE_FACES, AnkohlRuinsFirstFloor,
               WAY_FIRST_FLOOR_STONE_FACES_TO_SOUTHWEST),
    SCENE_EXIT(WAY_FIRST_FLOOR_STONE_FACES_TO_SOUTHWEST, AnkohlRuinsFirstFloor,
               WAY_FIRST_FLOOR_SOUTHWEST_TO_STONE_FACES),
    SCENE_EXIT(WAY_FIRST_FLOOR_STONE_FACES_TO_ENTRY_HALL, AnkohlRuinsFirstFloor,
               WAY_FIRST_FLOOR_ENTRY_HALL_TO_STONE_FACES),
    SCENE_EXIT(WAY_FIRST_FLOOR_STONE_FACES_TO_EAST, AnkohlRuinsFirstFloor,
               WAY_FIRST_FLOOR_EAST_TO_STONE_FACES),
    SCENE_EXIT(WAY_FIRST_FLOOR_STONE_FACES_TO_BEHIND_FIRST_FACE, AnkohlRuinsFirstFloor,
               WAY_FIRST_FLOOR_BEHIND_FIRST_FACE_TO_STONE_FACES),
    SCENE_EXIT(WAY_FIRST_FLOOR_STONE_FACES_TO_BEHIND_SECOND_FACE, AnkohlRuinsFirstFloor,
               WAY_FIRST_FLOOR_BEHIND_SECOND_FACE_TO_STONE_FACES),
    SCENE_EXIT(WAY_FIRST_FLOOR_STONE_FACES_TO_BEHIND_THIRD_FACE, AnkohlRuinsFirstFloor,
               WAY_FIRST_FLOOR_BEHIND_THIRD_FACE_TO_STONE_FACES),
    SCENE_EXIT(ANKOHL_RUINS_FIRST_FLOOR_ANKOHL_RUINS_SAND_ROOMS, AnkohlRuinsSandRooms,
               ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_FIRST_FLOOR),
    SCENE_EXIT(WAY_FIRST_FLOOR_STONE_FACES_TO_BEHIND_FIFTH_FACE, AnkohlRuinsFirstFloor,
               WAY_FIRST_FLOOR_BEHIND_FIFTH_FACE_TO_STONE_FACES),
    SCENE_EXIT(WAY_FIRST_FLOOR_STONE_FACES_TO_BEHIND_SIXTH_FACE, AnkohlRuinsFirstFloor,
               WAY_FIRST_FLOOR_BEHIND_SIXTH_FACE_TO_STONE_FACES),
    SCENE_EXIT(ANKOHL_RUINS_FIRST_FLOOR_ANKOHL_RUINS_FIFTH_FLOOR, AnkohlRuinsFifthFloor,
               ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_FIRST_FLOOR),
    SCENE_EXIT(WAY_FIRST_FLOOR_BEHIND_FIRST_FACE_TO_STONE_FACES, AnkohlRuinsFirstFloor,
               WAY_FIRST_FLOOR_STONE_FACES_TO_BEHIND_FIRST_FACE),
    SCENE_EXIT(WAY_FIRST_FLOOR_BEHIND_SECOND_FACE_TO_STONE_FACES, AnkohlRuinsFirstFloor,
               WAY_FIRST_FLOOR_STONE_FACES_TO_BEHIND_SECOND_FACE),
    SCENE_EXIT(WAY_FIRST_FLOOR_BEHIND_THIRD_FACE_TO_STONE_FACES, AnkohlRuinsFirstFloor,
               WAY_FIRST_FLOOR_STONE_FACES_TO_BEHIND_THIRD_FACE),
    SCENE_EXIT(WAY_FIRST_FLOOR_BEHIND_FIFTH_FACE_TO_STONE_FACES, AnkohlRuinsFirstFloor,
               WAY_FIRST_FLOOR_STONE_FACES_TO_BEHIND_FIFTH_FACE),
    SCENE_EXIT(WAY_FIRST_FLOOR_BEHIND_SIXTH_FACE_TO_STONE_FACES, AnkohlRuinsFirstFloor,
               WAY_FIRST_FLOOR_STONE_FACES_TO_BEHIND_SIXTH_FACE),
    SCENE_EXIT(WAY_FIRST_FLOOR_BEHIND_FIRST_FACE_TO_NORTH_HALL, AnkohlRuinsFirstFloor,
               WAY_FIRST_FLOOR_NORTH_HALL_TO_BEHIND_FIRST_FACE),
    SCENE_EXIT(WAY_FIRST_FLOOR_BEHIND_SIXTH_FACE_TO_NORTH_HALL, AnkohlRuinsFirstFloor,
               WAY_FIRST_FLOOR_NORTH_HALL_TO_BEHIND_SIXTH_FACE),
    SCENE_EXIT(WAY_FIRST_FLOOR_NORTH_HALL_TO_BEHIND_FIRST_FACE, AnkohlRuinsFirstFloor,
               WAY_FIRST_FLOOR_BEHIND_FIRST_FACE_TO_NORTH_HALL),
    SCENE_EXIT(WAY_FIRST_FLOOR_NORTH_HALL_TO_BEHIND_SIXTH_FACE, AnkohlRuinsFirstFloor,
               WAY_FIRST_FLOOR_BEHIND_SIXTH_FACE_TO_NORTH_HALL),
    SCENE_EXIT(ANKOHL_RUINS_FIRST_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_EAST, AnkohlRuinsSecondFloor,
               ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_FIRST_FLOOR_EAST),
    SCENE_EXIT(ANKOHL_RUINS_FIRST_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_WEST, AnkohlRuinsSecondFloor,
               ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_FIRST_FLOOR_WEST),
    SCENE_EXITS(AnkohlRuinsSecondFloor),
    SCENE_EXIT(ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_FIRST_FLOOR_SOUTHWEST,
               AnkohlRuinsFirstFloor,
               ANKOHL_RUINS_FIRST_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_SOUTHWEST),
    SCENE_EXIT(ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_FIRST_FLOOR_WEST, AnkohlRuinsFirstFloor,
               ANKOHL_RUINS_FIRST_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_WEST),
    SCENE_EXIT(ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_FIRST_FLOOR_EAST, AnkohlRuinsFirstFloor,
               ANKOHL_RUINS_FIRST_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_EAST),
    SCENE_EXIT(ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_SAND_ROOMS, AnkohlRuinsSandRooms,
               ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_SECOND_FLOOR),
    SCENE_EXIT(ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_EAST, AnkohlRuinsThirdFloor,
               ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_EAST),
    SCENE_EXIT(ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_SOUTHWEST,
               AnkohlRuinsThirdFloor,
               ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_SOUTHWEST),
    SCENE_EXIT(ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_WEST, AnkohlRuinsThirdFloor,
               ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_WEST),
    SCENE_EXIT(WAY_SECOND_FLOOR_WEEDS_TO_CHEST, AnkohlRuinsSecondFloor,
               WAY_SECOND_FLOOR_CHEST_TO_WEEDS),
    SCENE_EXIT(WAY_SECOND_FLOOR_CHEST_TO_WEEDS, AnkohlRuinsSecondFloor,
               WAY_SECOND_FLOOR_WEEDS_TO_CHEST),
    SCENE_EXIT(WAY_SECOND_FLOOR_SOUTH_HALL_TO_FACE_HALL_EAST, AnkohlRuinsSecondFloor,
               WAY_SECOND_FLOOR_FACE_HALL_TO_SOUTH_HALL_EAST),
    SCENE_EXIT(WAY_SECOND_FLOOR_FACE_HALL_TO_SOUTH_HALL_EAST, AnkohlRuinsSecondFloor,
               WAY_SECOND_FLOOR_SOUTH_HALL_TO_FACE_HALL_EAST),
    SCENE_EXIT(WAY_SECOND_FLOOR_SOUTH_HALL_TO_FACE_HALL_WEST, AnkohlRuinsSecondFloor,
               WAY_SECOND_FLOOR_FACE_HALL_TO_SOUTH_HALL_WEST),
    SCENE_EXIT(WAY_SECOND_FLOOR_FACE_HALL_TO_SOUTH_HALL_WEST, AnkohlRuinsSecondFloor,
               WAY_SECOND_FLOOR_SOUTH_HALL_TO_FACE_HALL_WEST),
    SCENE_EXIT(ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_WEST, AnkohlRuinsFourthFloor,
               ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_WEST),
    SCENE_EXIT(ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_EAST, AnkohlRuinsFourthFloor,
               ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_EAST),
    SCENE_EXITS(AnkohlRuinsThirdFloor),
    SCENE_EXIT(ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_NORTH, AnkohlRuinsFourthFloor,
               ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_NORTH),
    SCENE_EXIT(ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH, AnkohlRuinsFourthFloor,
               ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_SOUTH),
    SCENE_EXIT(ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_WEST, AnkohlRuinsSecondFloor,
               ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_WEST),
    SCENE_EXIT(ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_SOUTHWEST,
               AnkohlRuinsSecondFloor,
               ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_SOUTHWEST),
    SCENE_EXIT(WAY_THIRD_FLOOR_NORTH_HALL_TO_SOUTH_LOOP_WEST, AnkohlRuinsThirdFloor,
               WAY_THIRD_FLOOR_SOUTH_LOOP_TO_NORTH_HALL_WEST),
    SCENE_EXIT(WAY_THIRD_FLOOR_NORTH_HALL_TO_SOUTH_LOOP_EAST, AnkohlRuinsThirdFloor,
               WAY_THIRD_FLOOR_SOUTH_LOOP_TO_NORTH_HALL_EAST),
    SCENE_EXIT(ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_SAND_ROOMS, AnkohlRuinsSandRooms,
               ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_THIRD_FLOOR),
    SCENE_EXIT(WAY_THIRD_FLOOR_SOUTH_LOOP_TO_NORTH_HALL_WEST, AnkohlRuinsThirdFloor,
               WAY_THIRD_FLOOR_NORTH_HALL_TO_SOUTH_LOOP_WEST),
    SCENE_EXIT(ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_EAST, AnkohlRuinsSecondFloor,
               ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_EAST),
    SCENE_EXIT(WAY_THIRD_FLOOR_SOUTH_LOOP_TO_NORTH_HALL_EAST, AnkohlRuinsThirdFloor,
               WAY_THIRD_FLOOR_NORTH_HALL_TO_SOUTH_LOOP_EAST),
    SCENE_EXIT(ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_WEST, AnkohlRuinsFourthFloor,
               ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_WEST),
    SCENE_EXIT(ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_EAST, AnkohlRuinsFourthFloor,
               ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_EAST),
    SCENE_EXITS(AnkohlRuinsFourthFloor),
    SCENE_EXIT(ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_NORTH, AnkohlRuinsThirdFloor,
               ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_NORTH),
    SCENE_EXIT(ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_FIFTH_FLOOR_NORTH_A, AnkohlRuinsFifthFloor,
               ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_NORTH_A),
    SCENE_EXIT(WAY_FOURTH_FLOOR_NORTH_HALL_TO_FACE_HALVES, AnkohlRuinsFourthFloor,
               WAY_FOURTH_FLOOR_FACE_HALVES_TO_NORTH_HALL),
    SCENE_EXIT(ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_FIFTH_FLOOR_NORTH_B, AnkohlRuinsFifthFloor,
               ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_NORTH_B),
    SCENE_EXIT(ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_WEST, AnkohlRuinsThirdFloor,
               ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_WEST),
    SCENE_EXIT(ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_EAST, AnkohlRuinsThirdFloor,
               ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_EAST),
    SCENE_EXIT(ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_SAND_ROOMS_NORTH, AnkohlRuinsSandRooms,
               ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_FOURTH_FLOOR_NORTH),
    SCENE_EXIT(WAY_FOURTH_FLOOR_NORTH_HALL_TO_SOUTHEAST, AnkohlRuinsFourthFloor,
               WAY_FOURTH_FLOOR_SOUTHEAST_TO_NORTH_HALL),
    SCENE_EXIT(ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_SOUTH, AnkohlRuinsThirdFloor,
               ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH),
    SCENE_EXIT(ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_EAST, AnkohlRuinsSecondFloor,
               ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_EAST),
    SCENE_EXIT(WAY_FOURTH_FLOOR_SOUTHEAST_TO_NORTH_HALL, AnkohlRuinsFourthFloor,
               WAY_FOURTH_FLOOR_NORTH_HALL_TO_SOUTHEAST),
    SCENE_EXIT(ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_SAND_ROOMS_SOUTH, AnkohlRuinsSandRooms,
               ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH),
    SCENE_EXIT(ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_WEST, AnkohlRuinsSecondFloor,
               ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_WEST),
    SCENE_EXIT(WAY_FOURTH_FLOOR_FACE_HALVES_TO_NORTH_HALL, AnkohlRuinsFourthFloor,
               WAY_FOURTH_FLOOR_NORTH_HALL_TO_FACE_HALVES),
    SCENE_EXIT(ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_FIFTH_FLOOR_SOUTH_A, AnkohlRuinsFifthFloor,
               ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH_A),
    SCENE_EXIT(ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_FIFTH_FLOOR_SOUTH_B, AnkohlRuinsFifthFloor,
               ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH_B),
    SCENE_EXIT(ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_FIFTH_FLOOR_SOUTH_C, AnkohlRuinsFifthFloor,
               ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH_A),
    SCENE_EXITS(AnkohlRuinsFifthFloor),
    SCENE_EXIT(WAY_FIFTH_FLOOR_SAND_FACE_TO_SOUTHWEST, AnkohlRuinsFifthFloor,
               WAY_FIFTH_FLOOR_SOUTHWEST_TO_SAND_FACE),
    SCENE_EXIT(WAY_FIFTH_FLOOR_SOUTHWEST_TO_SAND_FACE, AnkohlRuinsFifthFloor,
               WAY_FIFTH_FLOOR_SAND_FACE_TO_SOUTHWEST),
    SCENE_EXIT(ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH_B,
               AnkohlRuinsFourthFloor,
               ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_FIFTH_FLOOR_SOUTH_B),
    SCENE_EXIT(ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH_A,
               AnkohlRuinsFourthFloor,
               ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_FIFTH_FLOOR_SOUTH_A),
    SCENE_EXIT(WAY_FIFTH_FLOOR_BLOCKS_TO_PILLAR, AnkohlRuinsFifthFloor,
               WAY_FIFTH_FLOOR_PILLAR_TO_BLOCKS),
    SCENE_EXIT(WAY_FIFTH_FLOOR_PILLAR_TO_BLOCKS, AnkohlRuinsFifthFloor,
               WAY_FIFTH_FLOOR_BLOCKS_TO_PILLAR),
    SCENE_EXIT(ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_NORTH_B,
               AnkohlRuinsFourthFloor,
               ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_FIFTH_FLOOR_NORTH_B),
    SCENE_EXIT(ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_NORTH_A,
               AnkohlRuinsFourthFloor,
               ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_FIFTH_FLOOR_NORTH_A),
    SCENE_EXIT(ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_SAND_ROOMS, AnkohlRuinsSandRooms,
               ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_FIFTH_FLOOR),
    SCENE_EXIT(WAY_FIFTH_FLOOR_NORTHWEST_TO_PIT, AnkohlRuinsFifthFloor,
               WAY_FIFTH_FLOOR_PIT_TO_NORTHWEST),
    SCENE_EXIT(WAY_FIFTH_FLOOR_PIT_TO_NORTHWEST, AnkohlRuinsFifthFloor,
               WAY_FIFTH_FLOOR_NORTHWEST_TO_PIT),
    SCENE_EXIT(ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_LEFT_PRONG, AnkohlRuinsLeftProng,
               ANKOHL_RUINS_LEFT_PRONG_ANKOHL_RUINS_FIFTH_FLOOR),
    SCENE_EXIT(ANKOHL_RUINS_FIFTH_FLOOR_TO_ANKOHL_RUINS_FOURTH_FLOOR_SOUTHWEST,
               AnkohlRuinsFourthFloor,
               ANKOHL_RUINS_FOURTH_FLOOR_FROM_ANKOHL_RUINS_FIFTH_FLOOR_SOUTHWEST),
    SCENE_EXIT(ANKOHL_RUINS_FIFTH_FLOOR_TO_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH_C,
               AnkohlRuinsFourthFloor,
               ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_FIFTH_FLOOR_SOUTH_C),
    SCENE_EXIT(ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_FIRST_FLOOR, AnkohlRuinsFirstFloor,
               ANKOHL_RUINS_FIRST_FLOOR_ANKOHL_RUINS_FIFTH_FLOOR),
    SCENE_EXITS(AnkohlRuinsSandRooms),
    SCENE_EXIT(ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_THIRD_FLOOR, AnkohlRuinsThirdFloor,
               ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_SAND_ROOMS),
    SCENE_EXIT(ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_FIFTH_FLOOR, AnkohlRuinsFifthFloor,
               ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_SAND_ROOMS),
    SCENE_EXIT(ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH, AnkohlRuinsFourthFloor,
               ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_SAND_ROOMS_SOUTH),
    SCENE_EXIT(ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_FOURTH_FLOOR_NORTH, AnkohlRuinsFourthFloor,
               ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_SAND_ROOMS_NORTH),
    SCENE_EXIT(ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_FIRST_FLOOR, AnkohlRuinsFirstFloor,
               ANKOHL_RUINS_FIRST_FLOOR_ANKOHL_RUINS_SAND_ROOMS),
    SCENE_EXIT(ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_SECOND_FLOOR, AnkohlRuinsSecondFloor,
               ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_SAND_ROOMS),
    SCENE_EXITS(AnkohlRuinsLeftProng),
    SCENE_EXIT(ANKOHL_RUINS_LEFT_PRONG_ANKOHL_RUINS_FIFTH_FLOOR, AnkohlRuinsFifthFloor,
               ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_LEFT_PRONG),
    SCENE_EXITS_END,
};

// The weeds' script: each clump is drawn half as tall again, then set up by
// scAnkohlRuinsSetUpWeeds.
Sint32 AnkohlRuinsWeedsScript[] = {
    SC_SET(SW_SCALE_Y_DUPLICATE, toFIXED(3) / 2),
    SC_CALL(scAnkohlRuinsSetUpWeeds),
    SC_END,
};

// The face halves' script: each stands still until pushed.
Uint32 AnkohlRuinsFaceHalfScript[] = {
    SC_SET(SW_MOTION, 0),
    SC_END,
};

// The great face's script: it does not collide.
Uint32 AnkohlRuinsGreatFaceScript[] = {
    SC_SET(SW_COLLISION, 0),
    SC_END,
};

// The forest at the ruins' doorway: no actors.
static ACTOR_PLACE AnkohlRuinsPlacements[] = {
    {SCENE_TABLE_END},
};

// The first floor's actors, in ANKOHL_RUINS_FIRST_FLOOR_ACTOR_ID's order.
static ACTOR_PLACE AnkohlRuinsFirstFloorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_STONE_PILLAR,      CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    56,  0, 88,  FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_MARKER,     CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    8,   0, 8,   FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STONE_FACE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    56,  0, 488, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STONE_FACE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    120, 0, 488, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STONE_FACE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    184, 0, 488, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STONE_FACE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    0,   0, 0,   FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STONE_FACE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    312, 0, 488, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STONE_FACE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    376, 0, 488, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STONE_FACE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    440, 0, 488, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WEEDS,             CONDITION_ALWAYS, (Sint32)AnkohlRuinsWeedsScript,
                    456, 0, 840, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WEEDS,             CONDITION_ALWAYS, (Sint32)AnkohlRuinsWeedsScript,
                    696, 0, 840, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WEEDS,             CONDITION_ALWAYS, (Sint32)AnkohlRuinsWeedsScript,
                    536, 0, 728, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WEEDS,             CONDITION_ALWAYS, (Sint32)AnkohlRuinsWeedsScript,
                    568, 0, 728, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WEEDS,             CONDITION_ALWAYS, (Sint32)AnkohlRuinsWeedsScript,
                    600, 0, 728, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WEEDS,             CONDITION_ALWAYS, (Sint32)AnkohlRuinsWeedsScript,
                    648, 0, 248, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WEEDS,             CONDITION_ALWAYS, (Sint32)AnkohlRuinsWeedsScript,
                    584, 0, 56,  FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WEEDS,             CONDITION_ALWAYS, (Sint32)AnkohlRuinsWeedsScript,
                    168, 0, 920, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WEEDS,             CONDITION_ALWAYS, (Sint32)AnkohlRuinsWeedsScript,
                    264, 0, 920, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WEEDS,             CONDITION_ALWAYS, (Sint32)AnkohlRuinsWeedsScript,
                    296, 0, 744, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WEEDS,             CONDITION_ALWAYS, (Sint32)AnkohlRuinsWeedsScript,
                    184, 0, 744, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WEEDS,             CONDITION_ALWAYS, (Sint32)AnkohlRuinsWeedsScript,
                    840, 0, 424, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WEEDS,             CONDITION_ALWAYS, (Sint32)AnkohlRuinsWeedsScript,
                    936, 0, 424, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WEEDS,             CONDITION_ALWAYS, (Sint32)AnkohlRuinsWeedsScript,
                    856, 0, 616, FACING_SOUTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

// The second floor's actors, in ANKOHL_RUINS_SECOND_FLOOR_ACTOR_ID's order.
static ACTOR_PLACE AnkohlRuinsSecondFloorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_STONE_FACE_PILLAR_LEFT_HALF,
                    CONDITION_ALWAYS, (Sint32)AnkohlRuinsFaceHalfScript,
                    120, 0, 88, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WEEDS, CONDITION_ALWAYS, (Sint32)AnkohlRuinsWeedsScript,
                    472, 0, 776, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WEEDS, CONDITION_ALWAYS, (Sint32)AnkohlRuinsWeedsScript,
                    520, 0, 776, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WEEDS, CONDITION_ALWAYS, (Sint32)AnkohlRuinsWeedsScript,
                    600, 0, 776, FACING_SOUTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

// The third floor's actors, in ANKOHL_RUINS_THIRD_FLOOR_ACTOR_ID's order.
static ACTOR_PLACE AnkohlRuinsThirdFloorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    536, 0, 104, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STONE_FACE,   CONDITION_ALWAYS, (Sint32)AnkohlRuinsGreatFaceScript,
                    232, 0, 392, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STONE_FACE_PILLAR_RIGHT_HALF,
                    CONDITION_ALWAYS, (Sint32)AnkohlRuinsFaceHalfScript,
                    296, 0, 392, FACING_SOUTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

// The fourth floor's actors, in ANKOHL_RUINS_FOURTH_FLOOR_ACTOR_ID's order.
static ACTOR_PLACE AnkohlRuinsFourthFloorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    56, 0, 776, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STONE_FACE_PILLAR_LEFT_HALF,
                    CONDITION_ALWAYS, (Sint32)AnkohlRuinsFaceHalfScript,
                    104, 0, 760, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STONE_FACE_PILLAR_RIGHT_HALF, CONDITION_ALWAYS,
                    (Sint32)AnkohlRuinsFaceHalfScript, 0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WEEDS,        CONDITION_ALWAYS, (Sint32)AnkohlRuinsWeedsScript,
                    424, 0, 120, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WEEDS,        CONDITION_ALWAYS, (Sint32)AnkohlRuinsWeedsScript,
                    504, 0, 120, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WEEDS,        CONDITION_ALWAYS, (Sint32)AnkohlRuinsWeedsScript,
                    712, 0, 120, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WEEDS,        CONDITION_ALWAYS, (Sint32)AnkohlRuinsWeedsScript,
                    792, 0, 120, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WEEDS,        CONDITION_ALWAYS, (Sint32)AnkohlRuinsWeedsScript,
                    648, 0, 920, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WEEDS,        CONDITION_ALWAYS, (Sint32)AnkohlRuinsWeedsScript,
                    728, 0, 920, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WEEDS,        CONDITION_ALWAYS, (Sint32)AnkohlRuinsWeedsScript,
                    808, 0, 920, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    648, 0, 456, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    600, 0, 136, FACING_SOUTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

// The fifth floor's actors, in ANKOHL_RUINS_FIFTH_FLOOR_ACTOR_ID's order.
static ACTOR_PLACE AnkohlRuinsFifthFloorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    296, 0, 312, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STONE_FACE_PILLAR_RIGHT_HALF,
                    CONDITION_ALWAYS, (Sint32)AnkohlRuinsFaceHalfScript,
                    440, 0, 584, FACING_SOUTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

// The sand rooms' actors: none.
static ACTOR_PLACE AnkohlRuinsSandRoomsPlacements[] = {
    {SCENE_TABLE_END},
};

// The top of the ruins' actors: none.
static ACTOR_PLACE AnkohlRuinsLeftProngPlacements[] = {
    {SCENE_TABLE_END},
};

// Ticks between the sand's moves as it rises.
static Sint16 AnkohlRuinsSandStepDelay = 10;

// Ticks since the sand last rose.
static Sint16 AnkohlRuinsSandTimer = 0;

// Ticks between the sand's rises.
static Sint16 AnkohlRuinsSandRiseDelay = 0;

// How far the sand rises each move, in 16.16 pixels.
static Sint32 AnkohlRuinsSandStep = toFIXED(1) / 2;

// Which sand room's switch was pressed: 1 or 2.
static Sint32 AnkohlRuinsSandRoom = 0;

// The forest at the ruins' doorway: its two exits.
static CUE AnkohlRuinsCues[] = {
    {CUE_EXIT, ANKOHL_RUINS_ENTRANCE_WORLD_MAP, CONDITION_ALWAYS,
     ANKOHL_RUINS_ENTRANCE_WORLD_MAP},
    {CUE_EXIT, ANKOHL_RUINS_ENTRANCE_ANKOHL_RUINS_FIRST_FLOOR, CONDITION_ALWAYS,
     ANKOHL_RUINS_ENTRANCE_ANKOHL_RUINS_FIRST_FLOOR},
    {CUE_TABLE_END},
};

// The first floor's exits and stairs, Sand, Move on the stone faces and the pillar, and Whirlwind
// on the weeds.
static CUE AnkohlRuinsFirstFloorCues[] = {
    {CUE_EXIT, ANKOHL_RUINS_FIRST_FLOOR_ANKOHL_RUINS_ENTRANCE, CONDITION_ALWAYS,
     ANKOHL_RUINS_FIRST_FLOOR_ANKOHL_RUINS_ENTRANCE},
    {CUE_EXIT, WAY_FIRST_FLOOR_ENTRY_HALL_TO_STONE_FACES, CONDITION_ALWAYS,
     WAY_FIRST_FLOOR_ENTRY_HALL_TO_STONE_FACES},
    {CUE_EXIT, WAY_FIRST_FLOOR_ENTRY_HALL_TO_SOUTHEAST_CHESTS, CONDITION_ALWAYS,
     WAY_FIRST_FLOOR_ENTRY_HALL_TO_SOUTHEAST_CHESTS},
    {CUE_EXIT, WAY_FIRST_FLOOR_ENTRY_HALL_TO_NORTHEAST_CHESTS, CONDITION_ALWAYS,
     WAY_FIRST_FLOOR_ENTRY_HALL_TO_NORTHEAST_CHESTS},
    {CUE_EXIT, WAY_FIRST_FLOOR_SOUTHEAST_CHESTS_TO_ENTRY_HALL, CONDITION_ALWAYS,
     WAY_FIRST_FLOOR_SOUTHEAST_CHESTS_TO_ENTRY_HALL},
    {CUE_EXIT, WAY_FIRST_FLOOR_NORTHEAST_CHESTS_TO_ENTRY_HALL, CONDITION_ALWAYS,
     WAY_FIRST_FLOOR_NORTHEAST_CHESTS_TO_ENTRY_HALL},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     ANKOHL_RUINS_FIRST_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_SOUTHWEST,
     CONDITION_ALWAYS,
     ANKOHL_RUINS_FIRST_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_SOUTHWEST},
    {CUE_EXIT, WAY_FIRST_FLOOR_EAST_TO_STONE_FACES, CONDITION_ALWAYS,
     WAY_FIRST_FLOOR_EAST_TO_STONE_FACES},
    {CUE_EXIT, WAY_FIRST_FLOOR_SOUTHWEST_TO_STONE_FACES, CONDITION_ALWAYS,
     WAY_FIRST_FLOOR_SOUTHWEST_TO_STONE_FACES},
    {CUE_EXIT, WAY_FIRST_FLOOR_STONE_FACES_TO_SOUTHWEST, CONDITION_ALWAYS,
     WAY_FIRST_FLOOR_STONE_FACES_TO_SOUTHWEST},
    {CUE_EXIT, WAY_FIRST_FLOOR_STONE_FACES_TO_ENTRY_HALL, CONDITION_ALWAYS,
     WAY_FIRST_FLOOR_STONE_FACES_TO_ENTRY_HALL},
    {CUE_EXIT, WAY_FIRST_FLOOR_STONE_FACES_TO_EAST, CONDITION_ALWAYS,
     WAY_FIRST_FLOOR_STONE_FACES_TO_EAST},
    {CUE_EXIT, WAY_FIRST_FLOOR_STONE_FACES_TO_BEHIND_FIRST_FACE, CONDITION_ALWAYS,
     WAY_FIRST_FLOOR_STONE_FACES_TO_BEHIND_FIRST_FACE},
    {CUE_EXIT, WAY_FIRST_FLOOR_STONE_FACES_TO_BEHIND_SECOND_FACE, CONDITION_ALWAYS,
     WAY_FIRST_FLOOR_STONE_FACES_TO_BEHIND_SECOND_FACE},
    {CUE_EXIT, WAY_FIRST_FLOOR_STONE_FACES_TO_BEHIND_THIRD_FACE, CONDITION_ALWAYS,
     WAY_FIRST_FLOOR_STONE_FACES_TO_BEHIND_THIRD_FACE},
    {CUE_EXIT, ANKOHL_RUINS_FIRST_FLOOR_ANKOHL_RUINS_SAND_ROOMS, CONDITION_ALWAYS,
     ANKOHL_RUINS_FIRST_FLOOR_ANKOHL_RUINS_SAND_ROOMS},
    {CUE_EXIT, WAY_FIRST_FLOOR_STONE_FACES_TO_BEHIND_FIFTH_FACE, CONDITION_ALWAYS,
     WAY_FIRST_FLOOR_STONE_FACES_TO_BEHIND_FIFTH_FACE},
    {CUE_EXIT, WAY_FIRST_FLOOR_STONE_FACES_TO_BEHIND_SIXTH_FACE, CONDITION_ALWAYS,
     WAY_FIRST_FLOOR_STONE_FACES_TO_BEHIND_SIXTH_FACE},
    {CUE_EXIT, ANKOHL_RUINS_FIRST_FLOOR_ANKOHL_RUINS_FIFTH_FLOOR, CONDITION_ALWAYS,
     ANKOHL_RUINS_FIRST_FLOOR_ANKOHL_RUINS_FIFTH_FLOOR},
    {CUE_EXIT, WAY_FIRST_FLOOR_BEHIND_FIRST_FACE_TO_STONE_FACES, CONDITION_ALWAYS,
     WAY_FIRST_FLOOR_BEHIND_FIRST_FACE_TO_STONE_FACES},
    {CUE_EXIT, WAY_FIRST_FLOOR_BEHIND_SECOND_FACE_TO_STONE_FACES, CONDITION_ALWAYS,
     WAY_FIRST_FLOOR_BEHIND_SECOND_FACE_TO_STONE_FACES},
    {CUE_EXIT, WAY_FIRST_FLOOR_BEHIND_THIRD_FACE_TO_STONE_FACES, CONDITION_ALWAYS,
     WAY_FIRST_FLOOR_BEHIND_THIRD_FACE_TO_STONE_FACES},
    // Exits 23, 26 and 28 have no row in SceneExits, and the floor has no entrance of their
    // numbers.
    {CUE_EXIT, 23, CONDITION_ALWAYS, 23},
    {CUE_EXIT, WAY_FIRST_FLOOR_BEHIND_FIFTH_FACE_TO_STONE_FACES, CONDITION_ALWAYS,
     WAY_FIRST_FLOOR_BEHIND_FIFTH_FACE_TO_STONE_FACES},
    {CUE_EXIT, WAY_FIRST_FLOOR_BEHIND_SIXTH_FACE_TO_STONE_FACES, CONDITION_ALWAYS,
     WAY_FIRST_FLOOR_BEHIND_SIXTH_FACE_TO_STONE_FACES},
    {CUE_EXIT, 26, CONDITION_ALWAYS, 26},
    {CUE_EXIT, WAY_FIRST_FLOOR_BEHIND_FIRST_FACE_TO_NORTH_HALL, CONDITION_ALWAYS,
     WAY_FIRST_FLOOR_BEHIND_FIRST_FACE_TO_NORTH_HALL},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP, 28, CONDITION_ALWAYS, 28},
    {CUE_EXIT, WAY_FIRST_FLOOR_BEHIND_SIXTH_FACE_TO_NORTH_HALL, CONDITION_ALWAYS,
     WAY_FIRST_FLOOR_BEHIND_SIXTH_FACE_TO_NORTH_HALL},
    {CUE_EXIT, WAY_FIRST_FLOOR_NORTH_HALL_TO_BEHIND_FIRST_FACE, CONDITION_ALWAYS,
     WAY_FIRST_FLOOR_NORTH_HALL_TO_BEHIND_FIRST_FACE},
    {CUE_EXIT, WAY_FIRST_FLOOR_NORTH_HALL_TO_BEHIND_SIXTH_FACE, CONDITION_ALWAYS,
     WAY_FIRST_FLOOR_NORTH_HALL_TO_BEHIND_SIXTH_FACE},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     ANKOHL_RUINS_FIRST_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_EAST,
     CONDITION_ALWAYS,
     ANKOHL_RUINS_FIRST_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_EAST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     ANKOHL_RUINS_FIRST_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_WEST,
     CONDITION_ALWAYS,
     ANKOHL_RUINS_FIRST_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_WEST},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_NUT_CHEST_PILLAR, FLAG_NUT_CHEST_PILLAR_MOVED,
     SCRIPT_REF(scAnkohlRuinsFinishMovingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST), ACTOR_NUT_CHEST_PILLAR,
     FLAG_NUT_CHEST_PILLAR_MOVED, SCRIPT_REF(scAnkohlRuinsStartMovingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_STONE_FACE_A, FLAG_STONE_FACE_MOVED(ACTOR_STONE_FACE_A),
     SCRIPT_REF(scAnkohlRuinsPushStoneFaceOffLedge)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_STONE_FACE_B, FLAG_STONE_FACE_MOVED(ACTOR_STONE_FACE_B),
     SCRIPT_REF(scAnkohlRuinsPushStoneFaceOffLedge)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_STONE_FACE_C, FLAG_STONE_FACE_MOVED(ACTOR_STONE_FACE_C),
     SCRIPT_REF(scAnkohlRuinsPushStoneFaceOffLedge)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_STONE_FACE_D, FLAG_STONE_FACE_MOVED(ACTOR_STONE_FACE_D),
     SCRIPT_REF(scAnkohlRuinsPushStoneFaceOffLedge)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_STONE_FACE_E, FLAG_STONE_FACE_MOVED(ACTOR_STONE_FACE_E),
     SCRIPT_REF(scAnkohlRuinsPushStoneFaceOffLedge)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_STONE_FACE_F, FLAG_STONE_FACE_MOVED(ACTOR_STONE_FACE_F),
     SCRIPT_REF(scAnkohlRuinsPushStoneFaceOffLedge)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_STONE_FACE_G, FLAG_STONE_FACE_MOVED(ACTOR_STONE_FACE_G),
     SCRIPT_REF(scAnkohlRuinsPushStoneFaceOffLedge)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND), ACTOR_FIRST_FLOOR_WEEDS_A, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsScatterWeeds)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND), ACTOR_FIRST_FLOOR_WEEDS_B, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsScatterWeeds)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND), ACTOR_FIRST_FLOOR_WEEDS_C, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsScatterWeeds)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND), ACTOR_FIRST_FLOOR_WEEDS_D, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsScatterWeeds)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND), ACTOR_FIRST_FLOOR_WEEDS_E, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsScatterWeeds)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND), ACTOR_FIRST_FLOOR_WEEDS_F, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsScatterWeeds)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND), ACTOR_FIRST_FLOOR_WEEDS_G, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsScatterWeeds)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND), ACTOR_FIRST_FLOOR_WEEDS_H, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsScatterWeeds)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND), ACTOR_FIRST_FLOOR_WEEDS_I, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsScatterWeeds)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND), ACTOR_FIRST_FLOOR_WEEDS_J, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsScatterWeeds)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND), ACTOR_FIRST_FLOOR_WEEDS_K, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsScatterWeeds)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND), ACTOR_FIRST_FLOOR_WEEDS_L, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsScatterWeeds)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND), ACTOR_FIRST_FLOOR_WEEDS_M, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsScatterWeeds)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND), ACTOR_FIRST_FLOOR_WEEDS_N, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsScatterWeeds)},
    {PSYNERGY_ANYWHERE(ABILITY_SAND, PSYNERGY_PHASE_AFTER_CAST), 0, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsSinkIntoSand)},
    {PSYNERGY_ANYWHERE(ABILITY_SAND, PSYNERGY_PHASE_FADES), 0, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsRiseFromSand)},
    {CUE_TABLE_END},
};

// The second floor's exits and stairs, Sand, Move on the face half and Whirlwind on the weeds.
static CUE AnkohlRuinsSecondFloorCues[] = {
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_FIRST_FLOOR_SOUTHWEST,
     CONDITION_ALWAYS,
     ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_FIRST_FLOOR_SOUTHWEST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_FIRST_FLOOR_WEST,
     CONDITION_ALWAYS,
     ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_FIRST_FLOOR_WEST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_FIRST_FLOOR_EAST,
     CONDITION_ALWAYS,
     ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_FIRST_FLOOR_EAST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_SAND_ROOMS,
     CONDITION_ALWAYS,
     ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_SAND_ROOMS},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_EAST,
     CONDITION_ALWAYS,
     ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_EAST},
    {CUE_EXIT, ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_SOUTHWEST, CONDITION_ALWAYS,
     ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_SOUTHWEST},
    {CUE_EXIT, ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_WEST, CONDITION_ALWAYS,
     ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_WEST},
    {CUE_EXIT, WAY_SECOND_FLOOR_WEEDS_TO_CHEST, CONDITION_ALWAYS, WAY_SECOND_FLOOR_WEEDS_TO_CHEST},
    {CUE_EXIT, WAY_SECOND_FLOOR_CHEST_TO_WEEDS, CONDITION_ALWAYS, WAY_SECOND_FLOOR_CHEST_TO_WEEDS},
    // Exit 13 has no row in SceneExits, and the floor has no entrance 13.
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP, 13, CONDITION_ALWAYS, 13},
    {CUE_EXIT, WAY_SECOND_FLOOR_SOUTH_HALL_TO_FACE_HALL_EAST, CONDITION_ALWAYS,
     WAY_SECOND_FLOOR_SOUTH_HALL_TO_FACE_HALL_EAST},
    {CUE_EXIT, WAY_SECOND_FLOOR_FACE_HALL_TO_SOUTH_HALL_EAST, CONDITION_ALWAYS,
     WAY_SECOND_FLOOR_FACE_HALL_TO_SOUTH_HALL_EAST},
    {CUE_EXIT, WAY_SECOND_FLOOR_SOUTH_HALL_TO_FACE_HALL_WEST, CONDITION_ALWAYS,
     WAY_SECOND_FLOOR_SOUTH_HALL_TO_FACE_HALL_WEST},
    {CUE_EXIT, WAY_SECOND_FLOOR_FACE_HALL_TO_SOUTH_HALL_WEST, CONDITION_ALWAYS,
     WAY_SECOND_FLOOR_FACE_HALL_TO_SOUTH_HALL_WEST},
    {CUE_EXIT, ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_WEST, CONDITION_ALWAYS,
     ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_WEST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_EAST,
     CONDITION_ALWAYS,
     ANKOHL_RUINS_SECOND_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_EAST},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_SECOND_FLOOR_FACE_HALF,
     FLAG_SECOND_FLOOR_FACE_HALF_PLACED, SCRIPT_REF(scAnkohlRuinsPlaceSecondFloorFaceHalf)},
    {CUE_PUSHED, ACTOR_SECOND_FLOOR_FACE_HALF, FLAG_SECOND_FLOOR_FACE_HALF_PLACED,
     SCRIPT_REF(scAnkohlRuinsPlaceSecondFloorFaceHalf)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND), ACTOR_SECOND_FLOOR_WEEDS_A, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsScatterWeeds)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND), ACTOR_SECOND_FLOOR_WEEDS_B, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsScatterWeeds)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND), ACTOR_SECOND_FLOOR_WEEDS_C, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsScatterWeeds)},
    {PSYNERGY_ANYWHERE(ABILITY_SAND, PSYNERGY_PHASE_AFTER_CAST), 0, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsSinkIntoSand)},
    {PSYNERGY_ANYWHERE(ABILITY_SAND, PSYNERGY_PHASE_FADES), 0, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsRiseFromSand)},
    {CUE_TABLE_END},
};

// The third floor's exits and stairs, Sand, Move on the pillar and the great face's right half, and
// the steps that set the face sliding.
static CUE AnkohlRuinsThirdFloorCues[] = {
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_NORTH,
     CONDITION_ALWAYS,
     ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_NORTH},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH,
     CONDITION_ALWAYS,
     ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH},
    {CUE_EXIT, ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_WEST, CONDITION_ALWAYS,
     ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_WEST},
    {CUE_EXIT, ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_SOUTHWEST, CONDITION_ALWAYS,
     ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_SOUTHWEST},
    {CUE_EXIT, WAY_THIRD_FLOOR_NORTH_HALL_TO_SOUTH_LOOP_WEST, CONDITION_ALWAYS,
     WAY_THIRD_FLOOR_NORTH_HALL_TO_SOUTH_LOOP_WEST},
    {CUE_EXIT, WAY_THIRD_FLOOR_NORTH_HALL_TO_SOUTH_LOOP_EAST, CONDITION_ALWAYS,
     WAY_THIRD_FLOOR_NORTH_HALL_TO_SOUTH_LOOP_EAST},
    {CUE_EXIT, ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_SAND_ROOMS, CONDITION_ALWAYS,
     ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_SAND_ROOMS},
    {CUE_EXIT, WAY_THIRD_FLOOR_SOUTH_LOOP_TO_NORTH_HALL_WEST, CONDITION_ALWAYS,
     WAY_THIRD_FLOOR_SOUTH_LOOP_TO_NORTH_HALL_WEST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_EAST,
     CONDITION_ALWAYS,
     ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_EAST},
    {CUE_EXIT, WAY_THIRD_FLOOR_SOUTH_LOOP_TO_NORTH_HALL_EAST, CONDITION_ALWAYS,
     WAY_THIRD_FLOOR_SOUTH_LOOP_TO_NORTH_HALL_EAST},
    {CUE_EXIT, ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_WEST, CONDITION_ALWAYS,
     ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_WEST},
    {CUE_EXIT, ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_EAST, CONDITION_ALWAYS,
     ANKOHL_RUINS_THIRD_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_EAST},
    {CUE_STEP, METATILE_BEHAVIOR_GREAT_FACE_CORRIDOR_FOOT, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsStartGreatFaceSliding)},
    {CUE_STEP, METATILE_BEHAVIOR_BEFORE_GREAT_FACE, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsStartGreatFaceSlidingUpClose)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST), ACTOR_THIRD_FLOOR_PILLAR,
     FLAG_THIRD_FLOOR_PILLAR_MOVED, SCRIPT_REF(scAnkohlRuinsStartMovingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_THIRD_FLOOR_PILLAR, FLAG_THIRD_FLOOR_PILLAR_MOVED,
     SCRIPT_REF(scAnkohlRuinsFinishMovingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_GREAT_FACE_HALF, FLAG_GREAT_FACE_HALF_PLACED,
     SCRIPT_REF(scAnkohlRuinsPlaceGreatFaceHalf)},
    {CUE_PUSHED, ACTOR_GREAT_FACE_HALF, FLAG_GREAT_FACE_HALF_PLACED,
     SCRIPT_REF(scAnkohlRuinsPlaceGreatFaceHalf)},
    {PSYNERGY_ANYWHERE(ABILITY_SAND, PSYNERGY_PHASE_AFTER_CAST), 0, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsSinkIntoSand)},
    {PSYNERGY_ANYWHERE(ABILITY_SAND, PSYNERGY_PHASE_FADES), 0, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsRiseFromSand)},
    {CUE_TABLE_END},
};

// The fourth floor's exits and stairs, Sand, Move on the face halves and the pillars, and Whirlwind
// on the weeds.
static CUE AnkohlRuinsFourthFloorCues[] = {
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_NORTH,
     CONDITION_ALWAYS,
     ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_NORTH},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_FIFTH_FLOOR_NORTH_A,
     CONDITION_ALWAYS,
     ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_FIFTH_FLOOR_NORTH_A},
    {CUE_EXIT, WAY_FOURTH_FLOOR_NORTH_HALL_TO_FACE_HALVES, CONDITION_ALWAYS,
     WAY_FOURTH_FLOOR_NORTH_HALL_TO_FACE_HALVES},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_FIFTH_FLOOR_NORTH_B,
     CONDITION_ALWAYS,
     ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_FIFTH_FLOOR_NORTH_B},
    {CUE_EXIT, ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_WEST, CONDITION_ALWAYS,
     ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_WEST},
    {CUE_EXIT, ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_EAST, CONDITION_ALWAYS,
     ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_EAST},
    {CUE_EXIT, ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_SAND_ROOMS_NORTH, CONDITION_ALWAYS,
     ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_SAND_ROOMS_NORTH},
    {CUE_EXIT, WAY_FOURTH_FLOOR_NORTH_HALL_TO_SOUTHEAST, CONDITION_ALWAYS,
     WAY_FOURTH_FLOOR_NORTH_HALL_TO_SOUTHEAST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_SOUTH,
     CONDITION_ALWAYS,
     ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_THIRD_FLOOR_SOUTH},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_EAST,
     CONDITION_ALWAYS,
     ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_EAST},
    {CUE_EXIT, WAY_FOURTH_FLOOR_SOUTHEAST_TO_NORTH_HALL, CONDITION_ALWAYS,
     WAY_FOURTH_FLOOR_SOUTHEAST_TO_NORTH_HALL},
    {CUE_EXIT, ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_SAND_ROOMS_SOUTH, CONDITION_ALWAYS,
     ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_SAND_ROOMS_SOUTH},
    {CUE_EXIT, ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_WEST, CONDITION_ALWAYS,
     ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_SECOND_FLOOR_WEST},
    {CUE_EXIT, WAY_FOURTH_FLOOR_FACE_HALVES_TO_NORTH_HALL, CONDITION_ALWAYS,
     WAY_FOURTH_FLOOR_FACE_HALVES_TO_NORTH_HALL},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_FIFTH_FLOOR_SOUTH_A,
     CONDITION_ALWAYS,
     ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_FIFTH_FLOOR_SOUTH_A},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_FIFTH_FLOOR_SOUTH_B,
     CONDITION_ALWAYS,
     ANKOHL_RUINS_FOURTH_FLOOR_ANKOHL_RUINS_FIFTH_FLOOR_SOUTH_B},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND), ACTOR_FOURTH_FLOOR_WEEDS_A, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsScatterWeeds)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND), ACTOR_FOURTH_FLOOR_WEEDS_B, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsScatterWeeds)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND), ACTOR_FOURTH_FLOOR_WEEDS_C, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsScatterWeeds)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND), ACTOR_FOURTH_FLOOR_WEEDS_D, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsScatterWeeds)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND), ACTOR_FOURTH_FLOOR_WEEDS_E, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsScatterWeeds)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND), ACTOR_FOURTH_FLOOR_WEEDS_F, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsScatterWeeds)},
    {PSYNERGY_ON_ACTOR(ABILITY_WHIRLWIND), ACTOR_FOURTH_FLOOR_WEEDS_G, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsScatterWeeds)},
    {CUE_PUSHED, 0, CONDITION_ALWAYS, SCRIPT_REF(scAnkohlRuinsFinishPushing)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_LEFT_FACE_HALF, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsPlaceFaceHalves)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_RIGHT_FACE_HALF, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsPlaceFaceHalves)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST), ACTOR_FOURTH_FLOOR_PILLAR,
     FLAG_FOURTH_FLOOR_PILLAR_MOVED, SCRIPT_REF(scAnkohlRuinsStartMovingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_FOURTH_FLOOR_PILLAR, FLAG_FOURTH_FLOOR_PILLAR_MOVED,
     SCRIPT_REF(scAnkohlRuinsFinishMovingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_FOURTH_FLOOR_SECOND_PILLAR,
     FLAG_FOURTH_FLOOR_SECOND_PILLAR_MOVED,
     SCRIPT_REF(scAnkohlRuinsStartMovingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_FOURTH_FLOOR_SECOND_PILLAR,
     FLAG_FOURTH_FLOOR_SECOND_PILLAR_MOVED, SCRIPT_REF(scAnkohlRuinsFinishMovingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_FOURTH_FLOOR_THIRD_PILLAR,
     FLAG_FOURTH_FLOOR_THIRD_PILLAR_MOVED,
     SCRIPT_REF(scAnkohlRuinsStartMovingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_FOURTH_FLOOR_THIRD_PILLAR,
     FLAG_FOURTH_FLOOR_THIRD_PILLAR_MOVED, SCRIPT_REF(scAnkohlRuinsFinishMovingPillar)},
    {PSYNERGY_ANYWHERE(ABILITY_SAND, PSYNERGY_PHASE_AFTER_CAST), 0, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsSinkIntoSand)},
    {PSYNERGY_ANYWHERE(ABILITY_SAND, PSYNERGY_PHASE_FADES), 0, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsRiseFromSand)},
    {CUE_TABLE_END},
};

// The fifth floor's exits and stairs, the pit, the flowing sand's drop, Sand, Move on the pillar
// and the half face, and Reveal on the gap.
static CUE AnkohlRuinsFifthFloorCues[] = {
    {CUE_EXIT, WAY_FIFTH_FLOOR_SAND_FACE_TO_SOUTHWEST, CONDITION_ALWAYS,
     WAY_FIFTH_FLOOR_SAND_FACE_TO_SOUTHWEST},
    {CUE_EXIT, WAY_FIFTH_FLOOR_SOUTHWEST_TO_SAND_FACE, CONDITION_ALWAYS,
     WAY_FIFTH_FLOOR_SOUTHWEST_TO_SAND_FACE},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH_B,
     CONDITION_ALWAYS,
     ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH_B},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH_A,
     CONDITION_ALWAYS,
     ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH_A},
    {CUE_EXIT, WAY_FIFTH_FLOOR_BLOCKS_TO_PILLAR, CONDITION_ALWAYS,
     WAY_FIFTH_FLOOR_BLOCKS_TO_PILLAR},
    {CUE_EXIT, WAY_FIFTH_FLOOR_PILLAR_TO_BLOCKS, CONDITION_ALWAYS,
     WAY_FIFTH_FLOOR_PILLAR_TO_BLOCKS},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_NORTH_B,
     CONDITION_ALWAYS,
     ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_NORTH_B},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_NORTH_A,
     CONDITION_ALWAYS,
     ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_FOURTH_FLOOR_NORTH_A},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_SAND_ROOMS,
     CONDITION_ALWAYS,
     ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_SAND_ROOMS},
    {CUE_EXIT, WAY_FIFTH_FLOOR_NORTHWEST_TO_PIT, CONDITION_ALWAYS,
     WAY_FIFTH_FLOOR_NORTHWEST_TO_PIT},
    {CUE_EXIT, WAY_FIFTH_FLOOR_PIT_TO_NORTHWEST, CONDITION_ALWAYS,
     WAY_FIFTH_FLOOR_PIT_TO_NORTHWEST},
    {STEP_CUE_WALKING_INTO(FACING_SOUTH), METATILE_BEHAVIOR_PIT_TO_FOURTH_FLOOR, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsJumpDownPit)},
    {CUE_EXIT, ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_FIRST_FLOOR, CONDITION_ALWAYS,
     ANKOHL_RUINS_FIFTH_FLOOR_ANKOHL_RUINS_FIRST_FLOOR},
    {CUE_STEP, CUE_CARRIED_OFF_LEDGE, CONDITION_ALWAYS, SCRIPT_REF(scAnkohlRuinsCarriedOffLedge)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST), ACTOR_FIFTH_FLOOR_PILLAR,
     FLAG_FIFTH_FLOOR_PILLAR_MOVED, SCRIPT_REF(scAnkohlRuinsStartMovingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_FIFTH_FLOOR_PILLAR, FLAG_FIFTH_FLOOR_PILLAR_MOVED,
     SCRIPT_REF(scAnkohlRuinsFinishMovingPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST), ACTOR_FACE_HALF_FOR_THE_GAP,
     FLAG_FACE_HALF_PUSHED_INTO_GAP, SCRIPT_REF(scAnkohlRuinsStartMovingPillar)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_FACE_HALF_FOR_THE_GAP, FLAG_FACE_HALF_PUSHED_INTO_GAP,
     SCRIPT_REF(scAnkohlRuinsPushFaceHalfIntoGap)},
    {PSYNERGY_ANYWHERE(ABILITY_REVEAL, PSYNERGY_PHASE_ACTS), 0, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsRevealGap)},
    {PSYNERGY_ANYWHERE(ABILITY_REVEAL, PSYNERGY_PHASE_FADES), 0, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsHideGap)},
    {PSYNERGY_ANYWHERE(ABILITY_SAND, PSYNERGY_PHASE_AFTER_CAST), 0, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsSinkIntoSand)},
    {PSYNERGY_ANYWHERE(ABILITY_SAND, PSYNERGY_PHASE_FADES), 0, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsRiseFromSand)},
    {CUE_TABLE_END},
};

// The sand rooms' exits and stairs, Sand, Reveal, the switches, the door buttons and the rising
// sand.
static CUE AnkohlRuinsSandRoomsCues[] = {
    {CUE_EXIT, ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_THIRD_FLOOR, CONDITION_ALWAYS,
     ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_THIRD_FLOOR},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_FIFTH_FLOOR,
     CONDITION_ALWAYS,
     ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_FIFTH_FLOOR},
    {CUE_EXIT, ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH, CONDITION_ALWAYS,
     ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_FOURTH_FLOOR_SOUTH},
    {CUE_EXIT, ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_FOURTH_FLOOR_NORTH, CONDITION_ALWAYS,
     ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_FOURTH_FLOOR_NORTH},
    {CUE_EXIT, ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_FIRST_FLOOR, CONDITION_ALWAYS,
     ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_FIRST_FLOOR},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_SECOND_FLOOR,
     CONDITION_ALWAYS,
     ANKOHL_RUINS_SAND_ROOMS_ANKOHL_RUINS_SECOND_FLOOR},
    {CUE_STEP, METATILE_BEHAVIOR_FIRST_SAND_SWITCH, FLAG_FIRST_SAND_SWITCH_PRESSED,
     SCRIPT_REF(scAnkohlRuinsPressFirstSandSwitch)},
    {CUE_STEP, METATILE_BEHAVIOR_FIRST_SAND_DOOR_BUTTON, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsOpenFirstSandDoor)},
    {CUE_STEP, METATILE_BEHAVIOR_SECOND_SAND_SWITCH, FLAG_SECOND_SAND_SWITCH_PRESSED,
     SCRIPT_REF(scAnkohlRuinsPressSecondSandSwitch)},
    {CUE_STEP, METATILE_BEHAVIOR_SECOND_SAND_DOOR_BUTTON, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsOpenSecondSandDoor)},
    {CUE_RAISED, CUE_RAISE_FIRST_SAND, CONDITION_ALWAYS, SCRIPT_REF(scAnkohlRuinsRaiseFirstSand)},
    {CUE_RAISED, CUE_RAISE_SECOND_SAND, CONDITION_ALWAYS, SCRIPT_REF(scAnkohlRuinsRaiseSecondSand)},
    {PSYNERGY_ANYWHERE(ABILITY_SAND, PSYNERGY_PHASE_AFTER_CAST), 0, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsSinkIntoSand)},
    {PSYNERGY_ANYWHERE(ABILITY_SAND, PSYNERGY_PHASE_FADES), 0, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsRiseFromSand)},
    {PSYNERGY_ANYWHERE(ABILITY_REVEAL, PSYNERGY_PHASE_ACTS), 0, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsStartReveal)},
    {PSYNERGY_ANYWHERE(ABILITY_REVEAL, PSYNERGY_PHASE_FADES), 0, CONDITION_ALWAYS,
     SCRIPT_REF(scAnkohlRuinsEndReveal)},
    {CUE_TABLE_END},
};

// The top of the ruins' cues: none.
static CUE AnkohlRuinsLeftProngCues[] = {
    {CUE_TABLE_END},
};
#undef EFFECT_SET_MODE
#undef EFFECT_SET_SCRIPT
#undef EFFECT_SPRITE_PRIORITY
#undef DEFINE_SAND_DOOR_BUTTON
