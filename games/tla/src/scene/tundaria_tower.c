// Tundaria Tower, the frozen tower that holds the Center Prong, in seven maps
// that share this overlay (SceneIdTundariaTowerEntrance to
// SceneIdTundariaTowerBurstBrooch).
//
// In the first hall the middle way leads to an ice crystal with something
// frozen inside, and Parch dries the pools left and right of it, uncovering a
// door in each. The right door leads to fields of black ice to slide across and
// up to a hall with three ways: Pound flattens the ice columns on the left way
// for its chests, a black ice slide on the lower way drops to the sliding
// puzzle where the Mars Djinni Reflux appears, and the right way leads to a
// room where Pound and Move set two pillars against a ledge to climb. Beyond it
// Reveal opens a way through an icy wall, and outside Felix finds the Burst
// Brooch; Burst on the brown part of the outer wall brings its rocks down for a
// shortcut. With Burst the crystal breaks to free the Center Prong, and the icy
// wall at the end of the left door's way breaks to reach four more chests.
#include "item_ids.h"
#include "macros.h"
#include "edition.h"
#include "field/actor_script.h"
#include "field/script_inline.h"
#include "field/field_engine.h"
#include "field/field_engine_script.h"
#include "scene_ids.h"
#include "flags.h"
#include "scene/falling_rocks.h"
#include "scene/exits/tundaria_tower.h"
#include "scene/exits/world_map.h"
#include "field/field_psynergy_state.h"
#include "text/msg_ids.h"

struct FIELD_EFFECT;

static void fdLeaderSlideOnIce(void);
static void fdActorSetMetatileShape(Sint32 level, Sint32 layer, Sint32 owner);

// fdActorStartScript, through the stub this overlay's import table names for
// it.
void        scTundariaTowerStartEffectScript(struct FIELD_EFFECT *effect,
                                             const Sint32        *script);

// The Center Prong frozen in the crystal (SceneIdTundariaTowerCenterProng), an
// item icon (ITEM_CENTER_PRONG) until the crystal breaks.
#define ACTOR_FROZEN_CENTER_PRONG   ACTOR_FIRST_PLACED
// The Center Prong where it falls when the crystal breaks, glinting
// (scTundariaTowerSparkleCenterProng).
#define ACTOR_FALLEN_CENTER_PRONG   (FIELD_TREASURE_ACTOR + 4)
// Reflux, the Mars Djinni (SceneIdTundariaTowerReflux).
#define ACTOR_REFLUX                ACTOR_FIRST_PLACED
// The two stone pillars on the ledge in the room of pillars
// (SceneIdTundariaTowerPillars), which Move pulls down and a push sets against
// the ledge as steps; the second is first in the table. The two that slide over
// the ice there, and the ice columns before them.
#define ACTOR_SECOND_LEDGE_PILLAR   (ACTOR_FIRST_PLACED + 4)
#define ACTOR_FIRST_LEDGE_PILLAR    (ACTOR_FIRST_PLACED + 5)
#define ACTOR_FIRST_SLIDING_PILLAR  (ACTOR_FIRST_PLACED + 3)
#define ACTOR_SECOND_SLIDING_PILLAR (ACTOR_FIRST_PLACED + 6)
#define ACTOR_FIRST_ICE_COLUMN      ACTOR_FIRST_PLACED
// The stone pillar in the Burst Brooch's room.
#define ACTOR_BROOCH_ROOM_PILLAR    ACTOR_FIRST_PLACED

// The ways between two parts of one map: each leads to its partner's entrance
// and back.
typedef enum TUNDARIA_TOWER_WAY
{
    // The Center Prong's first hall: its north doorway to the crystal's
    // chamber, and the doors behind its left and right pools
    // (scTundariaTowerOpenDoor), to the ends of the west and east rooms.
    CENTER_PRONG_HALL_NORTH_DOORWAY      = 2,
    CENTER_PRONG_LEFT_POOL_DOOR          = 3,
    CENTER_PRONG_RIGHT_POOL_DOOR         = 4,
    CENTER_PRONG_WEST_ROOM_NORTH_DOORWAY = 6,
    CENTER_PRONG_WEST_ROOM_EAST_END      = 7,
    CENTER_PRONG_EAST_ROOM_WEST_END      = 8,
    CENTER_PRONG_EAST_ROOM_NORTH_DOORWAY = 9,
    CENTER_PRONG_CRYSTAL_CHAMBER         = 11,
    // The north corridor's two passages south, into the back of the two chest
    // rooms, whose front halves the west and east rooms' doorways reach.
    CENTER_PRONG_CORRIDOR_MIDDLE_PASSAGE = 13,
    CENTER_PRONG_CORRIDOR_EAST_PASSAGE   = 14,
    CENTER_PRONG_WEST_CHESTS_BACK        = 15,
    CENTER_PRONG_WEST_CHESTS_FRONT       = 16,
    CENTER_PRONG_EAST_CHESTS_BACK        = 17,
    CENTER_PRONG_EAST_CHESTS_FRONT       = 18,
    // The black ice: the feet of the icy hall west and east, to the north
    // doorways of the rooms below, whose feet lead up the three ladders of the
    // ice floor at the bottom.
    BLACK_ICE_HALL_WEST_FOOT             = 1,
    BLACK_ICE_HALL_EAST_FOOT             = 2,
    BLACK_ICE_WEST_ROOM_DOORWAY          = 3,
    BLACK_ICE_WEST_ROOM_FOOT             = 4,
    BLACK_ICE_STAIR_ROOM_FOOT            = 6,
    BLACK_ICE_EAST_ROOM_DOORWAY          = 7,
    BLACK_ICE_EAST_ROOM_FOOT             = 8,
    BLACK_ICE_ICE_FLOOR_WEST_LADDER      = 10,
    BLACK_ICE_ICE_FLOOR_MIDDLE_LADDER    = 11,
    BLACK_ICE_ICE_FLOOR_EAST_LADDER      = 12,
    REFLUX_HALL_SOUTHWEST_FOOT           = 5, // Reflux's floor: the south-west
                                              // foot of the hall of stairs, to
                                              // the north doorway of the
                                              // sliding puzzle's room, where
                                              // Reflux waits.
    REFLUX_PUZZLE_ROOM_DOORWAY           = 6,
    REFLUX_FROM_SLIDE =
        7,                                    // Where the party lands in the
                                              // sliding puzzle's room from the
                                              // slide.
           // The ice columns' floor: the foot of the room of chests and ice
           // columns, to the north room's east doorway; the great hall's west
           // doorway, to the corridor's south one.
    ICE_COLUMNS_CHEST_ROOM_FOOT         = 1,
    ICE_COLUMNS_NORTH_ROOM_EAST_DOORWAY = 3,
    ICE_COLUMNS_HALL_WEST_DOORWAY       = 4,
    ICE_COLUMNS_CORRIDOR_SOUTH_DOORWAY  = 8,
    // The room of pillars' floor: the foot of the room whose ice floor reflects
    // Felix, to the lower corridor's middle doorway; and the hole in the floor
    // of the room by the Burst Brooch's south door, metatile (29, 7), down a
    // black ice slide to the lower corridor's west end.
    PILLARS_MIRROR_ROOM_FOOT            = 7,
    PILLARS_CORRIDOR_DOORWAY            = 8,
    PILLARS_FROM_SLIDE                  = 10,
    PILLARS_SLIDE_HOLE                  = 30
} TUNDARIA_TOWER_WAY;

#define EFFECT_SET_MODE   fdActorSelectAnimation
#define EFFECT_SET_SCRIPT scTundariaTowerStartEffectScript
#include "shared/field_effect_spawn.c"

#undef EFFECT_SET_SCRIPT

#include "scene/script_check_spheres_overlap.h"

Sint32
     scMapMetatileSetAttributes(Uint32 layer, Sint32 x, Sint32 z, Sint32 value);
// Stops the leader where it stands (fdLeaderStopMoving, through the overlay's
// own import row).
void slImportLeaderStopMoving(void);
static void        scRockSpawn(Sint32 x, Sint32 y, Sint32 z, Sint32 ticks);

// fdPaletteFadeSetSource, under the name the tower's fades call it by.
static inline void scTundariaTowerFadeFrom(Sint32 color, Sint32 mode)
{
    fdPaletteFadeSetSource(color, mode);
}

// Parch dried the pool left of the middle way.
#define FLAG_LEFT_WATER_PARCHED      0x942
// Parch dried the pool right of the middle way.
#define FLAG_RIGHT_WATER_PARCHED     0x943
// Burst broke the crystal round the Center Prong.
#define FLAG_CRYSTAL_BROKEN          0x944
// The second ledge pillar dropped beside the first: the steps are made.
#define FLAG_SECOND_LEDGE_PILLAR_SET 0x946
// A ledge pillar dropped to the ledge's foot.
#define FLAG_FIRST_LEDGE_PILLAR_SET  0x947
// Burst opened the brown wall outside, in the Burst Brooch's room.
#define FLAG_BROWN_WALL_BURST        0x948
// Burst broke the icy wall at the end of the left door's way, in the room whose
// ice floor reflects Felix.
#define FLAG_MIRROR_WALL_BURST       0x94b
#define FLAG_REFLUX_APPEARED         FLAG_SCENE_TEMP(0x00)
#define FLAG_FIGHTING_REFLUX         FLAG_SCENE_TEMP(0x01)
// The first of four: Pound flattened ice column n.
#define FLAG_ICE_COLUMN_POUNDED      FLAG_SCENE_TEMP(0x00)
// Reveal shows the hidden way through the icy wall at the dead end beyond the
// room of pillars.
#define FLAG_HIDDEN_WAY_REVEALED     FLAG_SCENE_TEMP(0x12)

// How far a standing ice column's top rises over the ground under it, in height
// steps of 8 pixels.
#define ICE_COLUMN_HEIGHT_STEPS      4

// A pillar's starting metatile, kept in its startMetatile while it slides: its
// column over its row's byte.
#define START_METATILE_ROW_MASK      0xff

// The tower's own metatile behaviors, the metatiles its step and Psynergy cues
// name; a metatile's attributes hold its behavior in their high byte
// (scMapMetatileSetAttributes).
typedef enum TUNDARIA_TOWER_METATILE_BEHAVIOR
{
    METATILE_BEHAVIOR_TUNDARIA_TOWER_PAST_HIDDEN_WAY =
        31, // While Reveal shows the hidden way through the icy wall, the
            // metatile just past it on the far side, where stepping ends Reveal
            // (scTundariaTowerLeaveHiddenWay).
    METATILE_BEHAVIOR_TUNDARIA_TOWER_ICE        = 50, // Black ice, slid across
                                               // (scTundariaTowerSlideOnIce).
    METATILE_BEHAVIOR_TUNDARIA_TOWER_BROWN_WALL = 50, // In the Burst Brooch's
                                                      // room, the metatile
                                                      // where Burst opens the
                                                      // brown wall
    // (scTundariaTowerBurstBrownWall).
    METATILE_BEHAVIOR_TUNDARIA_TOWER_REFLUX_APPEARS =
        51,                          // The step on which
                                     // Reflux appears
                                     // (scTundariaTowerRefluxAppears).
    METATILE_BEHAVIOR_TUNDARIA_TOWER_LEFT_DOOR =
        CENTER_PRONG_LEFT_POOL_DOOR, // The
                                     // first
                                     // hall's
                                     // doors
                                     // behind
                                     // the
                                     // left
                                     // and
                                     // right
                                     // pools,
                                     // each
                                     // the
                                     // number
                                     // of
                                     // the
                                     // exit
                                     // it
                                     // leads
                                     // through
                                     // (scTundariaTowerOpenDoor).
    METATILE_BEHAVIOR_TUNDARIA_TOWER_RIGHT_DOOR = CENTER_PRONG_RIGHT_POOL_DOOR,
    METATILE_BEHAVIOR_TUNDARIA_TOWER_LEFT_POOL  = 50, // The first hall's left
                                                      // and right pools, which
                                                      // Parch dries.
    METATILE_BEHAVIOR_TUNDARIA_TOWER_RIGHT_POOL = 51,
    METATILE_BEHAVIOR_TUNDARIA_TOWER_CRYSTAL    = 52, // The crystal holding the
                                                      // Center Prong, and the
                                                      // icy wall Burst breaks
                                                      // at the end of the left
                                                      // door's way.
    METATILE_BEHAVIOR_TUNDARIA_TOWER_ICY_WALL   = 52,
    // The top of the black ice slide down to Reflux's sliding puzzle
    // (scTundariaTowerJumpDownSlide).
    METATILE_BEHAVIOR_TUNDARIA_TOWER_SLIDE_TOP  = 11
} TUNDARIA_TOWER_METATILE_BEHAVIOR;

static void scTundariaTowerAdvanceIceChip(FIELD_OBJECT *object);
static void
     scTundariaTowerScatterIceChips(VECTOR3 *pos, Sint32 count, FIXED scale);
void scParticleUpdateFalling(void);
static void   scTundariaTowerStartFallingRocks(void);
static void   scTundariaTowerEndFallingRocks(void);
static void   scTundariaTowerUpdateBrownWallMetatile(void);
static void   scTundariaTowerSparkleCenterProng(ACTOR *actor);
static Sint16 TundariaTowerPillarsBlocks[];
static Sint16 TundariaTowerBurstBroochPillar[];
static CUE    TundariaTowerEntranceCues[];
static CUE    TundariaTowerCenterProngCues[];
static CUE    TundariaTowerBlackIceCues[];
static CUE    TundariaTowerRefluxCues[];
static CUE    TundariaTowerIceColumnsCues[];
static CUE    TundariaTowerPillarsCues[];
static CUE    TundariaTowerBurstBroochCues[];

// Talking to Reflux, once he has hopped down before the party, starts his
// battle.
static void   scTundariaTowerFightReflux(void)
{
    slGameFlagSet(FLAG_FIGHTING_REFLUX);
    fdScriptRequestDjinnBattle(ACTOR_REFLUX, DJINNI_REFLUX);
}

#include "shared/actor_wait_until_landed.c"
#include "shared/map_metatile_get.c"
#include "shared/map_metatile_set.c"

// Makes the ground under an ice column match it, by its Pound flag
// (ACTOR.flag): a standing column blocks the way and Felix can jump onto its
// top, ICE_COLUMN_HEIGHT_STEPS up; one pounded flat is walked over and drawn
// beneath him.
static void scTundariaTowerSetColumnMetatile(ACTOR *actor)
{
    Sint32 x = FIELD_METATILE(actor->x.fixed);
    Sint32 z = FIELD_METATILE(actor->z.fixed);
    Sint32 groundAttributes =
        scMapMetatileGetAttributes(MAPGRID_LAYER_GROUND, x, z);
    Sint32 overheadAttributes =
        scMapMetatileGetAttributes(MAPGRID_LAYER_OVERHEAD, x, z);
    Sint32 height = METATILE_HEIGHT_STEPS(
        fdMapGetTerrainHeight(actor->layer, actor->x.fixed, actor->z.fixed));

    if (slGameFlagGet(actor->flag))
    {
        overheadAttributes &= ~METATILE_ATTRIBUTES(METATILE_BEHAVIOR_WALL, 0);
        groundAttributes   &= ~MAP_METATILE_JUMP;
        if (METATILE_HEIGHT_STEPS(actor->groundHeight) != height)
            height -= ICE_COLUMN_HEIGHT_STEPS;
        scSetActorSpritePriority(actor, 3);
    }
    else
    {
        overheadAttributes =
            METATILE_ATTRIBUTES(METATILE_BEHAVIOR_WALL,
                                overheadAttributes & METATILE_ATTRIBUTE_BITS);
        groundAttributes |= MAP_METATILE_JUMP;
        height           += ICE_COLUMN_HEIGHT_STEPS;
        scSetActorSpritePriority(actor, 2);
    }
    scMapMetatileSetAttributes(MAPGRID_LAYER_GROUND, x, z, groundAttributes);
    scMapMetatileSetAttributes(
        MAPGRID_LAYER_OVERHEAD, x, z, overheadAttributes);
    fdMapGridSetMetatileHeight(FIELD_METATILE_ORIGIN(x),
                               FIELD_METATILE_ORIGIN(z),
                               actor->layer,
                               height);
}

// Sets each listed ice column, by its row of (actor, animation, flag), standing
// or pounded flat as its flag says (scTundariaTowerSetColumnMetatile).
static void scTundariaTowerSetUpIceColumns(Uint16 *table)
{
    Uint16      *row;
    FIELD_ACTOR *object;
    Sint16       flag;
    Sint16       animation;

    if (table[0] == ACTOR_LIST_END)
        return;
    for (row = table; row[0] != ACTOR_LIST_END; row += 3)
    {
        object    = ((FIELD_ACTOR *)fdActorGetById(row[0]));
        animation = row[1];
        flag      = row[2];

        fdActorSetSpriteFlags(object, 0);
        fdActorSelectAnimation(object,
                               (Uint16)animation + slGameFlagGet((Uint16)flag));
        object->motionFlags     = 0;
        object->collisionFlags &= ~ACTOR_SOLID;
        object->timer           = flag;
        scTundariaTowerSetColumnMetatile((ACTOR *)object);
    }
}

const SCENE_ENTRANCE *scGetEntrances(void)
{
    return SceneEntrances;
}

static SCENE_REGION TundariaTowerPillarsExitRegions[];
static SCENE_REGION TundariaTowerBurstBroochExitRegions[];

const SCENE_REGION *scGetExitRegions(void)
{
    if (MainRoutineStateWork.next == SCENE_TUNDARIA_TOWER_PILLARS)
        return TundariaTowerPillarsExitRegions;
    if (MainRoutineStateWork.next == SCENE_TUNDARIA_TOWER_BURST_BROOCH)
        return TundariaTowerBurstBroochExitRegions;
    return 0;
}

const Uint32 *scGetExits(void)
{
    return SceneExits;
}

static ACTOR_PLACE TundariaTowerCenterProngActorPlacements[];
static ACTOR_PLACE TundariaTowerBlackIceActorPlacements[];
static ACTOR_PLACE TundariaTowerRefluxActorPlacements[];
static ACTOR_PLACE TundariaTowerIceColumnsActorPlacements[];
static ACTOR_PLACE TundariaTowerPillarsActorPlacements[];
static ACTOR_PLACE TundariaTowerBurstBroochActorPlacements[];

const ACTOR_PLACE *scGetActorPlacements(void)
{
    if (MainRoutineStateWork.next == SCENE_TUNDARIA_TOWER_CENTER_PRONG)
        return TundariaTowerCenterProngActorPlacements;
    if (MainRoutineStateWork.next == SCENE_TUNDARIA_TOWER_BLACK_ICE)
        return TundariaTowerBlackIceActorPlacements;
    if (MainRoutineStateWork.next == SCENE_TUNDARIA_TOWER_REFLUX)
        return TundariaTowerRefluxActorPlacements;
    if (MainRoutineStateWork.next == SCENE_TUNDARIA_TOWER_ICE_COLUMNS)
        return TundariaTowerIceColumnsActorPlacements;
    if (MainRoutineStateWork.next == SCENE_TUNDARIA_TOWER_PILLARS)
        return TundariaTowerPillarsActorPlacements;
    if (MainRoutineStateWork.next == SCENE_TUNDARIA_TOWER_BURST_BROOCH)
        return TundariaTowerBurstBroochActorPlacements;
    return TundariaTowerCenterProngActorPlacements;
}

// Parch on the pool left of the first hall's middle way dries it, uncovering a
// green door in the wall behind it.
static void scTundariaTowerParchLeftWater(void)
{
    fdScriptStart();
    fdMapGridCopyMetatileAttributes(19, 55, 7, 8, 24, 46);
    fdMapGridCopyMetatilesTo(24, 102, 24, 110, 7, 8);
    slGameFlagSet(FLAG_LEFT_WATER_PARCHED);
    fdScriptEnd();
}

// Parch on the pool right of the first hall's middle way dries it, uncovering a
// door in the wall behind it.
static void scTundariaTowerParchRightWater(void)
{
    fdScriptStart();
    fdMapGridCopyMetatileAttributes(37, 55, 7, 8, 32, 46);
    fdMapGridCopyMetatilesTo(32, 102, 32, 110, 7, 8);
    slGameFlagSet(FLAG_RIGHT_WATER_PARCHED);
    fdScriptEnd();
}

// Walking north into the door behind one of the first hall's dried pools opens
// it, and Felix walks through: the left door leads to the way that ends at an
// icy wall, the right one to the black ice fields.
static void scTundariaTowerOpenDoor(void)
{
    FIELD_STATE        *fieldState = RamHeapSlots->fieldState;
    Sint16             *door;
    Sint32              doorColumn = 37;
    MAIN_ROUTINE_STATE *state;

    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    door = &fieldState->stepCue;
    if (*door == METATILE_BEHAVIOR_TUNDARIA_TOWER_LEFT_DOOR)
        doorColumn = 25;
    fdScriptPlaySound(SE_DOOR_OPEN);
    fdMapGridCopyMetatilesTo(30, 38, doorColumn, 49, 1, 2);
    scFieldScriptWait(10);
    fdMapGridCopyMetatilesTo(32, 38, doorColumn, 49, 1, 2);
    scFieldScriptWait(10);
    state = &MainRoutineStateWork;
    fdActorSetSpeed(state->leaderActorId, 0.5);
    fdActorGetById(state->leaderActorId)->motionFlags = 0;
    fdActorWalkToAndWait(
        state->leaderActorId,
        (FIELD_HALF_METATILE(fdActorGetById(state->leaderActorId)->x.fixed) | 1)
            << 3,
        FIXEDtoINT(fdActorGetById(state->leaderActorId)->z.fixed) | 1);
    fdScriptPlaySound(SE_MAP_EXIT);
    fdActorWalkTo(
        state->leaderActorId,
        FIELD_HALF_METATILE(fdActorGetById(state->leaderActorId)->x.fixed) << 3,
        (FIXEDtoINT(fdActorGetById(state->leaderActorId)->z.fixed) | 1) - 16);
    scFieldScriptWait(5);
    fdScriptFinishScreenTransition();
    fdScriptWaitTransitionTicks();
    fdActorWaitForMoveById(state->leaderActorId);
    slImportScriptSetExitRequest(*door);
    fdScriptEnd();
}

// Each tick of a chip of ice: it moves and scales by its rates and falls.
static void scTundariaTowerAdvanceIceChip(FIELD_OBJECT *object)
{
    object->effect.x          += object->effect.velocity.x;
    object->effect.y          += object->effect.velocity.y;
    object->effect.z          += object->effect.velocity.z;
    object->effect.scaleX     += object->effect.scaleRateX;
    object->effect.scaleY     += object->effect.scaleRateY;
    object->effect.velocity.y -= toFIXED(3) / 10;
}

// Throws chips of ice (SPRITE_BLUE_CRYSTAL) off a point, each turned at random,
// to fall under scTundariaTowerAdvanceIceChip.
static void
scTundariaTowerScatterIceChips(VECTOR3 *pos, Sint32 count, FIXED scale)
{
    EFFECT_OPTIONS options;
    Sint32         i;
    Sint32         velocityX;
    Sint32         velocityY;
    FIXED          x;

    options.priority     = 1;
    options.type         = SPRITE_BLUE_CRYSTAL;
    options.targetScaleY = toFIXED(8) / 10;
    options.targetScaleX = toFIXED(8) / 10;
    options.startScaleY  = scale;
    options.startScaleX  = scale;
    options.update       = scTundariaTowerAdvanceIceChip;
    for (i = 0; i != count; i++)
    {
        options.rotation  = (slRandom() & 15) << 12;
        velocityX         = slRandom() & 15;
        velocityX        -= 8;
        velocityX        *= toFIXED(1) / 4;
        velocityY         = slRandom() & 15;
        velocityY        += 8;
        velocityY        *= toFIXED(1) / 4;
        x                 = pos->x - toFIXED(slRandom() & 31) + toFIXED(15);
        scFieldEffectSpawn(x,
                           pos->y + toFIXED(slRandom() & 15),
                           pos->z,
                           velocityX,
                           velocityY,
                           0,
                           EFFECT_USE_UPDATE | EFFECT_USE_ROTATION
                               | EFFECT_USE_TYPE | EFFECT_USE_START_SCALE
                               | EFFECT_SCALE_TO_TARGET | EFFECT_USE_PRIORITY,
                           &options);
    }
}

// Burst on the ice crystal in the Center Prong's chamber, metatile (21, 23): a
// chip of ice flies at each small blast, and at the great blast it cracks open
// in a shower of them.
static void scTundariaTowerBurstCrystal(Sint32 stage)
{
    VECTOR3 pos;

    switch (stage)
    {
        case BURST_STAGE_DYING_DOWN: break;
        case BURST_STAGE_SMALL_BLAST:
            pos.x = toFIXED(347);
            pos.y = 0;
            pos.z = toFIXED(376);
            scTundariaTowerScatterIceChips(&pos, 1, toFIXED(8) / 10);
            break;
        case BURST_STAGE_GREAT_BLAST:
            fdMapGridCopyMetatileTilesIndicesRect(31, 85, 20, 85, 3, 4);
            pos.x = toFIXED(347);
            pos.y = 0;
            pos.z = toFIXED(376);
            scTundariaTowerScatterIceChips(&pos, 8, toFIXED(3) / 2);
            break;
    }
}

// The fallen Center Prong's update: a sparkle near it every eighth tick.
static void scTundariaTowerSparkleCenterProng(ACTOR *actor)
{
    EFFECT_OPTIONS options;
    Uint32         phase = TickCount & 7;
    Sint32         dx;
    Sint32         dy;

    if (phase == 0)
    {
        dx           = (slRandom() & 15) - 8;
        dy           = slRandom() & 7;
        options.type = SPRITE_SPARKLE;
        scFieldEffectSpawn(actor->x.fixed + (toFIXED(dx)),
                           actor->y.fixed + (INTtoFIXED(dy - 8)),
                           actor->z.fixed,
                           0,
                           toFIXED(1) / 2,
                           0,
                           EFFECT_USE_TYPE,
                           &options);
    }
}

// As Burst ends, the crystal is broken and the Center Prong drops from it to
// the floor, where it glints until Felix picks it up.
static void scTundariaTowerFreeCenterProng(void)
{
    ACTOR *actor = fdActorGetById(ACTOR_FROZEN_CENTER_PRONG);

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    slGameFlagSet(FLAG_CRYSTAL_BROKEN);
    fdMapGridCopyMetatileAttributes(11, 22, 3, 2, 20, 22);
    actor->gravity     = toFIXED(1) / 2;
    actor->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    scActorWaitUntilLanded(actor);
    fdActorSetPos(ACTOR_FROZEN_CENTER_PRONG, 0, 0);
    fdActorSetPos(ACTOR_FALLEN_CENTER_PRONG, 344, 372);
    fdActorGetById(ACTOR_FALLEN_CENTER_PRONG)->update =
        (OBJECT_UPDATE)scTundariaTowerSparkleCenterProng;
    fdScriptEnd();
}

// Searching the ice crystal in the Center Prong's chamber, metatile (21, 23),
// says "There's something inside the cracked ice...". Once
// FLAG_TUNDARIA_TOWER_BURST_BROOCH is set, the ordinary field menu opens by
// itself as the message closes (`fieldMenu`): the party's HP and PP at the top
// right and the command icons at the bottom, Psynergy picked, waiting for the
// player.
static void scTundariaTowerExamineCrystal(void)
{
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    mnFieldMessageShow(MsgThereSSomething, 1);
    if (slGameFlagGet(FLAG_TUNDARIA_TOWER_BURST_BROOCH))
    {
        FIELD_STATE *state = RamHeapSlots->fieldState;

        state->fieldMenu   = 1;
    }
    fdScriptEnd();
}

// Stepping onto black ice sets Felix sliding straight on until something stops
// him.
static void scTundariaTowerSlideOnIce(void)
{
    fdLeaderSlideOnIce();
}

static Sint32 TundariaTowerRefluxSpinScript[];

// Sliding onto metatile (21, 33) in Reflux's sliding puzzle: the screen flashes
// white with a splash and a shake, and Reflux hops down before the party and
// waits to be talked to.
static void   scTundariaTowerRefluxAppears(void)
{
    ACTOR *actor = fdActorGetById(ACTOR_REFLUX);

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    scTundariaTowerFadeFrom(toFIXED(1), 0);
    fdPaletteFadeSetTarget(RGB_WHITE, 0);
    fdPaletteFadeStartInterpolation(2);
    slSoundPlay(SE_WATER);
    fdMapGridSetShake(5, 7, 1);
    fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
    fdScriptWait(2);
    fdPaletteFadeSetTarget(toFIXED(1), 0);
    fdPaletteFadeStartInterpolation(2);
    actor->steeringFlags = 0;
    actor->update        = 0;
    fdActorSetDestination(ACTOR_REFLUX, 424, 536);
    scTundariaTowerStartEffectScript((FIELD_EFFECT *)actor,
                                     TundariaTowerRefluxSpinScript);
    fdActorWaitForMoveById(ACTOR_REFLUX);
    slGameFlagSet(FLAG_REFLUX_APPEARED);
    fdActorWatchAndSetScript(ACTOR_REFLUX, MainRoutineStateWork.leaderActorId);
    scMapMetatileSetAttributes(
        MAPGRID_LAYER_GROUND,
        21,
        33,
        METATILE_ATTRIBUTES(METATILE_BEHAVIOR_TUNDARIA_TOWER_ICE, 0));
    scMapMetatileSetAttributes(
        MAPGRID_LAYER_GROUND,
        22,
        33,
        METATILE_ATTRIBUTES(METATILE_BEHAVIOR_TUNDARIA_TOWER_ICE, 0));
    scMapMetatileSetAttributes(MAPGRID_LAYER_GROUND,
                               26,
                               33,
                               METATILE_ATTRIBUTES(METATILE_BEHAVIOR_WALL, 0));
    fdScriptEnd();
}

// Each tick of Pound on an ice column: for the eight ticks the fist falls, a
// chip of ice flies off, lower each time, as the column is squashed; once the
// fist lands it is flat in the floor, to be walked over.
static void scTundariaTowerShrinkIceColumn(Sint32 stage, Sint32 tick)
{
    EFFECT_OPTIONS      options;
    FIELD_EFFECT_STATE *effectState = RamHeapSlots->fieldEffectState;
    ACTOR              *actor       = fdActorGetById(effectState->targetId);
    Sint32              velocityX;

    if (tick < 8)
    {
        options.type         = SPRITE_BLUE_CRYSTAL;
        options.startScaleY  = toFIXED(1);
        options.startScaleX  = toFIXED(1);
        options.priority     = 0;
        options.targetScaleY = toFIXED(1) / 2;
        options.targetScaleX = toFIXED(1) / 2;
        options.rotation     = (slRandom() & 15) << 12;
        velocityX            = ((slRandom() & 15) - 8) << 13;
        scFieldEffectSpawn(actor->x.fixed,
                           actor->y.fixed - toFIXED(tick * 3) + toFIXED(16),
                           actor->z.fixed,
                           velocityX,
                           0,
                           0,
                           EFFECT_USE_ROTATION | EFFECT_USE_TYPE
                               | EFFECT_USE_START_SCALE | EFFECT_USE_PRIORITY,
                           &options);
        actor->scaleY -= toFIXED(31) / 256;
    }
    if (stage == POUND_STAGE_LANDED)
    {
        actor->scaleY = toFIXED(1);
        slGameFlagSet(actor->flag);
        scTundariaTowerSetColumnMetatile(fdActorGetById(effectState->targetId));
        fdMapGridCopyMetatileTilesIndicesRect(67,
                                              23,
                                              (FIELD_METATILE(actor->x.fixed))
                                                  + 64,
                                              FIELD_METATILE(actor->z.fixed),
                                              1,
                                              1);
        actor->z.fixed = 0;
        actor->y.fixed = 0;
        actor->x.fixed = 0;
    }
}

// Pound on one of the ice columns, on the hall's left way or in the room of
// pillars, flattens it into the floor.
static void scTundariaTowerPoundIceColumn(Sint32 stage, Sint32 tick)
{
    scTundariaTowerShrinkIceColumn(stage, tick);
}

// Stepping onto the top of the black ice slide on the lower way from the hall
// of three ways, metatile (19, 57): Felix leans back, then runs and goes down
// the slide to Reflux's sliding puzzle.
static void scTundariaTowerJumpDownSlide(void)
{
    ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdCameraMoveTo(CAMERA_KEEP, CAMERA_KEEP, CAMERA_KEEP, 0);
    fdActorSetSpriteFlags(fdActorGetById(MainRoutineStateWork.leaderActorId),
                          0);
    leader->facing = FACING_SOUTH;
    fdScriptWait(10);
    fdActorSetAnimationById(MainRoutineStateWork.leaderActorId,
                            ANIM_LEADER_LEAN_BACK);
    fdScriptWait(30);
    fdEffectSetAttached(MainRoutineStateWork.leaderActorId,
                        ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    fdActorRunRepeatedMotion(MainRoutineStateWork.leaderActorId, 2);
    fdScriptWait(20);
    leader->facing = FACING_NORTH;
    fdActorSetAnimationById(MainRoutineStateWork.leaderActorId,
                            ANIM_LEADER_RUN);
    fdActorSetAnimationSpeedById(MainRoutineStateWork.leaderActorId,
                                 ANIM_STEP_NORMAL * 3 / 2);
    fdScriptWait(40);
    fdMapGridSetMetatileHeight(
        FIELD_METATILE_ORIGIN(19), FIELD_METATILE_ORIGIN(57), 0, -12);
    fdActorGetById(MainRoutineStateWork.leaderActorId)->bounce = 0;
    slImportScriptSetExitRequest(
        TUNDARIA_TOWER_ICE_COLUMNS_TO_TUNDARIA_TOWER_REFLUX_SOUTH);
    fdScriptEnd();
}

// As Felix starts to push or Move a stone pillar in the room of pillars or the
// Burst Brooch's room, it is taken off the map grid; in the room of pillars the
// metatile it started from is kept, so that Move can send it on sliding the
// same way.
static void scTundariaTowerStartPillarMove(void)
{
    FIELD_STATE        *state = RamHeapSlots->fieldState;
    MAIN_ROUTINE_STATE *party = &MainRoutineStateWork;

    if (party->next == SCENE_TUNDARIA_TOWER_PILLARS)
    {
        ACTOR *actor;

        fdActorLiftTargetBlock(TundariaTowerPillarsBlocks);
        actor = state->movedBlock;
        actor->startMetatile =
            ((FIELD_METATILE(actor->x.fixed)) << 8)
            | ((FIELD_METATILE(actor->z.fixed)) & START_METATILE_ROW_MASK);
    }
    else if (party->next == SCENE_TUNDARIA_TOWER_BURST_BROOCH)
    {
        fdActorLiftTargetBlock(TundariaTowerBurstBroochPillar);
    }
}

// Move on one of the two stone pillars on the ice in the room of pillars sends
// it sliding on, a metatile at a time, until the ice ends or a wall stops it,
// the camera following.
static void scTundariaTowerSlidePillar(Sint32 casterId, Sint32 targetId)
{
    FIELD_STATE *state = RamHeapSlots->fieldState;
    ACTOR       *actor;
    Uint16       actorId;
    Sint32       dx;
    Sint32       dz;

    actorId = targetId;
    actor   = state->movedBlock;
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    dx = (FIELD_METATILE(actor->x.fixed)) - (actor->startMetatile >> 8);
    dz = (FIELD_METATILE(actor->z.fixed))
       - (actor->startMetatile & START_METATILE_ROW_MASK);
    actor->speedLimit = toFIXED(1) / 2;
    while ((scMapMetatileGetAttributes(MAPGRID_LAYER_MIDDLE,
                                       (FIELD_METATILE(actor->x.fixed)) + dx,
                                       (FIELD_METATILE(actor->z.fixed)) + dz)
            >> 8)
               == METATILE_BEHAVIOR_TUNDARIA_TOWER_ICE
           && (scMapMetatileGetAttributes(MAPGRID_LAYER_OVERHEAD,
                                          (FIELD_METATILE(actor->x.fixed)) + dx,
                                          (FIELD_METATILE(actor->z.fixed)) + dz)
               >> 8)
                  != METATILE_BEHAVIOR_WALL)
    {
        fdActorSetMoveTarget(actor,
                             toFIXED(dx * 16) + actor->x.fixed,
                             actor->y.fixed,
                             toFIXED(dz * 16) + actor->z.fixed);
        fdCameraFollowActor(actorId, 1);
        fdActorWaitForMove(actor);
        slSynch(1);
    }
    actor->x.fixed =
        FIELD_HALF_METATILE_ORIGIN(FIELD_HALF_METATILE(actor->x.fixed) | 1);
    actor->z.fixed =
        FIELD_HALF_METATILE_ORIGIN(FIELD_HALF_METATILE(actor->z.fixed) | 1);
    fdActorPlaceMovedBlock();
    fdScriptEnd();
}

// A pillar pushed or Moved off the edge of a ledge drops to the floor below
// with a thump. In the room of pillars the two pillars from the ledge, set one
// beside the other at its foot, make the steps up it.
static void scTundariaTowerSetDownPillar(void)
{
    FIELD_STATE *state = RamHeapSlots->fieldState;
    ACTOR       *actor;

    actor = state->movedBlock;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    if (fdMapGetTerrainHeight(
            MAPGRID_LAYER_OVERHEAD, actor->x.fixed, actor->z.fixed)
        != actor->y.fixed)
    {
        actor->layer       = MAPGRID_LAYER_OVERHEAD;
        actor->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
        scActorWaitUntilLanded(actor);
        slSoundPlay(SE_THUMP);
        scActorWaitUntilLanded(actor);
        actor->motionFlags = 0;
        actor->layer       = MAPGRID_LAYER_GROUND;
    }
    fdActorPlaceMovedBlock();
    if (MainRoutineStateWork.next == SCENE_TUNDARIA_TOWER_PILLARS)
    {
        if (FIELD_HALF_METATILE(actor->x.fixed) == 27)
            slGameFlagSet(FLAG_FIRST_LEDGE_PILLAR_SET);
        if (FIELD_HALF_METATILE(actor->x.fixed) == 25
            && slGameFlagGet(FLAG_FIRST_LEDGE_PILLAR_SET))
            slGameFlagSet(FLAG_SECOND_LEDGE_PILLAR_SET);
    }
    fdScriptEnd();
}

// When Reveal wears off, the way through the icy wall at the dead end beyond
// the room of pillars closes again; Felix, if he stands in it, is put out on
// the side he faces.
static void scTundariaTowerEndRevealHiddenWay(void)
{
    fdBlendScriptResume();
    slGameFlagClear(FLAG_HIDDEN_WAY_REVEALED);
    if (MainRoutineStateWork.entrance
            >= TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_BURST_BROOCH_NORTH
        && MainRoutineStateWork.entrance <= PILLARS_MIRROR_ROOM_FOOT)
    {
        fdMapGridCopyMetatileTilesIndicesRect(39, 100, 53, 100, 3, 3);
        fdMapGridCopyMetatileAttributes(43, 41, 3, 3, 53, 37);
        if (FIELD_METATILE(
                fdActorGetById(MainRoutineStateWork.leaderActorId)->z.fixed)
            == 38)
        {
            Sint16 facing =
                fdActorGetById(MainRoutineStateWork.leaderActorId)->facing;
            Sint32 leaderId = MainRoutineStateWork.leaderActorId;

            if (facing < 0)
                fdActorSetPos(leaderId, 872, 600);
            else
                fdActorSetPos(leaderId, 872, 632);
        }
    }
}

// Reveal at the icy wall at the dead end beyond the room of pillars shows a way
// through it, metatiles (53, 37) to (55, 39), and marks the metatile just past
// it on the side away from Felix.
static void scTundariaTowerRevealHiddenWay(void)
{
    fdBlendScriptSuspend();
    slGameFlagSet(FLAG_HIDDEN_WAY_REVEALED);
    if (MainRoutineStateWork.entrance
            >= TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_BURST_BROOCH_NORTH
        && MainRoutineStateWork.entrance <= PILLARS_MIRROR_ROOM_FOOT)
    {
        fdMapGridCopyMetatileTilesIndicesRect(43, 100, 53, 100, 3, 3);
        fdMapGridCopyMetatileAttributes(43, 37, 3, 3, 53, 37);
        if (FIELD_METATILE(
                fdActorGetById(MainRoutineStateWork.leaderActorId)->z.fixed)
            > 38)
            scMapMetatileSetAttributes(
                MAPGRID_LAYER_GROUND,
                54,
                37,
                METATILE_ATTRIBUTES(
                    METATILE_BEHAVIOR_TUNDARIA_TOWER_PAST_HIDDEN_WAY, 0));
        else
            scMapMetatileSetAttributes(
                MAPGRID_LAYER_GROUND,
                54,
                39,
                METATILE_ATTRIBUTES(
                    METATILE_BEHAVIOR_TUNDARIA_TOWER_PAST_HIDDEN_WAY, 0));
    }
}

// Stepping out on the far side of the hidden way ends Reveal, and the way
// closes behind Felix (scTundariaTowerEndRevealHiddenWay).
static void scTundariaTowerLeaveHiddenWay(void)
{
    fdScriptEndLastingPsynergy(0);
}

// Burst on the icy wall at the end of the left door's way, metatile (7, 35), in
// the room whose ice floor reflects Felix: chips of ice fly at the blasts and
// it breaks open onto the rooms of chests beyond as they die down.
static void scTundariaTowerBurstMirrorWall(Sint32 stage)
{
    VECTOR3 pos;

    switch (stage)
    {
        case BURST_STAGE_DYING_DOWN:
            fdMapGridCopyMetatileTilesIndicesRect(18, 97, 6, 97, 3, 4);
            fdMapGridCopyMetatileTilesIndicesRect(82, 34, 70, 34, 3, 2);
            fdMapGridCopyMetatileAttributes(7, 36, 1, 1, 7, 35);
            slGameFlagSet(FLAG_MIRROR_WALL_BURST);
            break;
        case BURST_STAGE_SMALL_BLAST:
            pos.x = toFIXED(120);
            pos.y = 0;
            pos.z = toFIXED(568);
            scTundariaTowerScatterIceChips(&pos, 1, toFIXED(8) / 10);
            break;
        case BURST_STAGE_GREAT_BLAST:
            pos.x = toFIXED(120);
            pos.y = 0;
            pos.z = toFIXED(568);
            scTundariaTowerScatterIceChips(&pos, 8, toFIXED(3) / 2);
            break;
    }
}

// As Felix starts to cast Move on a sliding pillar or Burst on the icy wall, a
// lasting Psynergy still on, such as Reveal, ends first.
static void scTundariaTowerEndLastingPsynergy(void)
{
    fdScriptEndLastingPsynergy(0);
}

// Burst on the brown part of the outer wall in the Burst Brooch's room, from
// the ground below it: rocks fall at the blasts, two at each small one and
// thirty at the great one, and the wall breaks open into a shortcut as they die
// down.
static void scTundariaTowerBurstBrownWall(Sint32 stage, Sint32 tick)
{
    if (tick == 0)
    {
        scTundariaTowerStartFallingRocks();
        slCloseEvent(scTundariaTowerUpdateBrownWallMetatile);
    }
    if (stage == BURST_STAGE_DYING_DOWN)
    {
        fdMapGridCopyMetatileTilesIndicesRect(13, 26, 13, 16, 3, 3);
        fdMapGridCopyMetatileAttributes(13, 26, 3, 3, 13, 16);
        slGameFlagSet(FLAG_BROWN_WALL_BURST);
    }
    if (stage == BURST_STAGE_SMALL_BLAST)
        scRockSpawn(toFIXED(232), toFIXED(16), toFIXED(280), 2);
    if (stage == BURST_STAGE_GREAT_BLAST)
        scRockSpawn(toFIXED(232), toFIXED(16), toFIXED(280), 30);
    if (tick == FIELD_PSYNERGY_FINISHED)
        scTundariaTowerEndFallingRocks();
}

const CUE *scGetCues(void)
{
    if (MainRoutineStateWork.next == SCENE_TUNDARIA_TOWER_ENTRANCE)
        return TundariaTowerEntranceCues;
    if (MainRoutineStateWork.next == SCENE_TUNDARIA_TOWER_CENTER_PRONG)
        return TundariaTowerCenterProngCues;
    if (MainRoutineStateWork.next == SCENE_TUNDARIA_TOWER_BLACK_ICE)
        return TundariaTowerBlackIceCues;
    if (MainRoutineStateWork.next == SCENE_TUNDARIA_TOWER_REFLUX)
        return TundariaTowerRefluxCues;
    if (MainRoutineStateWork.next == SCENE_TUNDARIA_TOWER_ICE_COLUMNS)
        return TundariaTowerIceColumnsCues;
    if (MainRoutineStateWork.next == SCENE_TUNDARIA_TOWER_PILLARS)
        return TundariaTowerPillarsCues;
    if (MainRoutineStateWork.next == SCENE_TUNDARIA_TOWER_BURST_BROOCH)
        return TundariaTowerBurstBroochCues;
    return TundariaTowerCenterProngCues;
}

// Felix's reflection in the ice floor of two rooms, the one before the icy wall
// Burst breaks and the one before the icy wall Reveal opens, mirrored across
// the floor's edge.
static void scTundariaTowerReflectLeader(ACTOR *actor)
{
    ACTOR *leader       = fdActorGetById(MainRoutineStateWork.leaderActorId);
    SPR   *leaderSprite = leader->sprite;
    SPR   *reflection   = actor->sprite;

    if (leader->z.fixed <= actor->sceneWord)
    {
        actor->z.fixed  = 0;
        actor->x.fixed  = 0;
        REG_BG2CNT     &= (Uint16)~BGCNT_PRIORITY(3);
        REG_BG2CNT     |= BGCNT_PRIORITY(1);
    }
    else
    {
        REG_BG2CNT &= (Uint16)~BGCNT_PRIORITY(3);
        REG_BG2CNT |= BGCNT_PRIORITY(2);
        if (slGameFlagGet(FLAG_HIDDEN_WAY_REVEALED))
        {
            actor->z.fixed = 0;
            actor->x.fixed = 0;
        }
        else
        {
            SPR_ANIMATION *spriteAnimation = reflection->entries[0];
            SPR_ANIMATION *src;

            actor->x.fixed = leader->x.fixed;
            actor->y.fixed = leader->y.fixed;
            actor->z.fixed =
                actor->sceneWord - (leader->z.fixed - actor->sceneWord);
            actor->facing                 = ~leader->facing;
            src                           = leaderSprite->entries[0];
            spriteAnimation->script       = src->script;
            spriteAnimation->timer        = src->timer;
            spriteAnimation->scriptOffset = src->scriptOffset;
        }
    }
}

#include "../field/field_effect_advance_motion.c"

static void fdLeaderStopIfPending(void);
void fdActorSetMetatileOpen(Sint32 id, Uint32 kind, Sint32 flag, Sint32 layer);
static void scDustScatter(Sint32 spread);
static void fdLeaderSetMetatileShapeAt(Sint32 level, Sint32 layer);
static void scDustBurst(void);

// Felix's reflection in the ice floor (scTundariaTowerReflectLeader).
ACTOR *TundariaTowerReflection    BSS_DATA;
volatile Sint16 SlideOnIceStopped BSS_DATA;

extern Sint16                     SlideOnIceSteerAngles[];
extern Sint16                     SlideOnIceAnglesByKey[];
extern Uint32                     DustScatterScript[];
extern Uint32                     DustBurstScript[];

void                              scFieldEffectSpawn(Sint32                x,
                                                     Sint32                y,
                                                     Sint32                z,
                                                     Sint32                velocityX,
                                                     Sint32                velocityY,
                                                     Sint32                velocityZ,
                                                     Uint32                flags,
                                                     const EFFECT_OPTIONS *options);

// At the foot of a black ice slide, Felix drops in from above and lands in a
// puff of dust with a thump that shakes the screen.
static void                       scTundariaTowerLandFromSlide(void)
{
    ACTOR         *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    EFFECT_OPTIONS options;
    Sint32         angle;
    Uint32         i;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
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
    slSoundPlay(SE_DUST_PUFF);
    leader->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    fdScriptWait(24);
    options.palette     = 7;
    options.update      = (void *)fdEffectAdvanceMotion;
    options.startScaleX = toFIXED(8) / 10;
    options.startScaleY = toFIXED(8) / 10;
    i                   = 0;
    do
    {
        FIXED velocity[3];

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
                               | EFFECT_USE_PALETTE | EFFECT_SCRIPT_MEDIUM,
                           &options);
        i++;
    } while (i <= DUST_RING_PUFFS);
    slSoundPlay(SE_THUMP);
    fdEffectSetAttached(MainRoutineStateWork.leaderActorId,
                        ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ATTACH);
    fdActorSetAnimationById(MainRoutineStateWork.leaderActorId,
                            ANIM_LEADER_LEAN_BACK);
    fdMapGridSetShake(5, 5, 1);
    fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
    fdMapGridWaitForShakeToSettle();
    fdEffectSetAttached(MainRoutineStateWork.leaderActorId,
                        ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_REMOVE);
    leader->gravity = toFIXED(1);
    leader->bounce  = toFIXED(1) / 4;
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
    fdScriptEnd();
}

// Each tick in the Burst Brooch's room, the metatile before the brown wall
// answers Burst only while Felix stands on the ground below it, not on the
// ladders above.
static void scTundariaTowerUpdateBrownWallMetatile(void)
{
    if (FIELD_HALF_METATILE(
            fdActorGetById(MainRoutineStateWork.leaderActorId)->y.fixed)
        != 0)
        scMapMetatileSetAttributes(MAPGRID_LAYER_GROUND, 14, 17, 0);
    else
        scMapMetatileSetAttributes(
            MAPGRID_LAYER_GROUND,
            14,
            17,
            METATILE_ATTRIBUTES(METATILE_BEHAVIOR_TUNDARIA_TOWER_BROWN_WALL,
                                0));
}

static Sint16 TundariaTowerIceColumnsColumns[];
static Sint16 TundariaTowerPillarsColumns[];

Sint32        scInit(void)
{
    ACTOR *actor;
    Sint32 scene;
    Sint32 flag;

    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
    scene = MainRoutineStateWork.next;
    if (scene == SCENE_TUNDARIA_TOWER_ENTRANCE)
    {
    }
    else if (scene == SCENE_TUNDARIA_TOWER_CENTER_PRONG)
    {
        switch (MainRoutineStateWork.entrance)
        {
            // The first hall, by its four ways in.
            case TUNDARIA_TOWER_CENTER_PRONG_TUNDARIA_TOWER_ENTRANCE:
            case CENTER_PRONG_HALL_NORTH_DOORWAY:
            case CENTER_PRONG_LEFT_POOL_DOOR:
            case CENTER_PRONG_RIGHT_POOL_DOOR:
                if (slGameFlagGet(FLAG_LEFT_WATER_PARCHED))
                    scTundariaTowerParchLeftWater();
                if (slGameFlagGet(FLAG_RIGHT_WATER_PARCHED))
                    scTundariaTowerParchRightWater();
                break;
            case CENTER_PRONG_CRYSTAL_CHAMBER:
                flag = slGameFlagGet(FLAG_CENTER_PRONG_TAKEN);
                if (flag == 0)
                {
                    actor = fdActorGetById(ACTOR_FROZEN_CENTER_PRONG);
                    fdActorSetSpriteFlags(
                        fdActorGetById(ACTOR_FROZEN_CENTER_PRONG), 0);
                    actor->collisionFlags = 0;
                    actor->motionFlags    = 0;
                    actor->groundHeight   = toFIXED(8);
                    actor->y.fixed        = toFIXED(8);
                    fdActorSetItemIcon(actor, ITEM_CENTER_PRONG);
                    if (slGameFlagGet(FLAG_CRYSTAL_BROKEN))
                    {
                        fdMapGridCopyMetatilesTo(31, 85, 20, 85, 3, 4);
                        fdMapGridCopyMetatileAttributes(11, 22, 3, 2, 20, 22);
                        fdActorSetPos(ACTOR_FALLEN_CENTER_PRONG, 344, 372);
                        fdActorGetById(ACTOR_FALLEN_CENTER_PRONG)->update =
                            (OBJECT_UPDATE)scTundariaTowerSparkleCenterProng;
                        fdActorSetPos(ACTOR_FROZEN_CENTER_PRONG, 0, 0);
                    }
                }
                else if (slGameFlagGet(FLAG_CRYSTAL_BROKEN))
                {
                    fdMapGridCopyMetatilesTo(31, 85, 20, 85, 3, 4);
                    fdMapGridCopyMetatileAttributes(11, 22, 3, 2, 20, 22);
                    fdActorSetPos(ACTOR_FROZEN_CENTER_PRONG, 0, 0);
                }
                break;
        }
    }
    else if (scene == SCENE_TUNDARIA_TOWER_REFLUX)
    {
        switch (MainRoutineStateWork.entrance)
        {
            // The sliding puzzle's part of the map.
            case REFLUX_PUZZLE_ROOM_DOORWAY:
            case REFLUX_FROM_SLIDE:
                if (!slGameFlagGet(FLAG_DJINNI(DJINNI_REFLUX)))
                {
                    if (!slGameFlagGet(FLAG_REFLUX_APPEARED))
                    {
                        fdActorSetPos(ACTOR_REFLUX, 344, 536);
                        scMapMetatileSetAttributes(
                            MAPGRID_LAYER_GROUND,
                            21,
                            33,
                            METATILE_ATTRIBUTES(
                                METATILE_BEHAVIOR_TUNDARIA_TOWER_REFLUX_APPEARS,
                                0));
                        scMapMetatileSetAttributes(
                            MAPGRID_LAYER_GROUND,
                            22,
                            33,
                            METATILE_ATTRIBUTES(METATILE_BEHAVIOR_WALL, 0));
                    }
                    else if (!slGameFlagGet(FLAG_FIGHTING_REFLUX))
                    {
                        scMapMetatileSetAttributes(
                            MAPGRID_LAYER_GROUND,
                            26,
                            33,
                            METATILE_ATTRIBUTES(METATILE_BEHAVIOR_WALL, 0));
                    }
                    fdActorWatchAndSetScript(
                        ACTOR_REFLUX, MainRoutineStateWork.leaderActorId);
                }
                if (!slGameFlagGet(FLAG_KEEP_PARTY_POSITION)
                    && MainRoutineStateWork.entrance == REFLUX_FROM_SLIDE)
                    scTundariaTowerLandFromSlide();
                break;
        }
    }
    else if (scene == SCENE_TUNDARIA_TOWER_ICE_COLUMNS)
    {
        scTundariaTowerSetUpIceColumns(TundariaTowerIceColumnsColumns);
    }
    else if (scene == SCENE_TUNDARIA_TOWER_PILLARS)
    {
        switch (MainRoutineStateWork.entrance)
        {
            case TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_BURST_BROOCH_SOUTH:
                // A crate drawn black and translucent at (472, 200). It stands
                // in the darkness south of the room's west opening, so nothing
                // visible shows it: drawn in its own colours, it is a plain
                // crate out in the black.
                actor = scFieldActorCreate(
                    SPRITE_CRATE, toFIXED(472), 0, toFIXED(200));
                if (actor != NULL)
                {
                    scSetActorSpritePriority(actor, 1);
                    actor->motionFlags = 0;
                    fdActorSetSpriteFlags(actor, 0);
                    fdActorSetSpriteColor(actor, SPRITE_COLOR_BLACK);
                    fdActorSetBlendMode(actor, OBJ_MODE_SEMI_TRANSPARENT);
                }
                break;
            case TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_ICE_COLUMNS_NORTH:
            case TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_ICE_COLUMNS_SOUTHWEST:
                scTundariaTowerSetUpIceColumns(TundariaTowerPillarsColumns);
                if (slGameFlagGet(FLAG_FIRST_LEDGE_PILLAR_SET))
                {
                    fdActorSetPos(ACTOR_FIRST_LEDGE_PILLAR, 216, 136);
                    if (slGameFlagGet(FLAG_SECOND_LEDGE_PILLAR_SET))
                        fdActorSetPos(ACTOR_SECOND_LEDGE_PILLAR, 200, 136);
                }
                fdActorPlaceBlocks(TundariaTowerPillarsBlocks);
                fdActorSetSpritePriority(ACTOR_SECOND_LEDGE_PILLAR, 2);
                break;
            case TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_CENTER_PRONG_NORTH:
            case TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_CENTER_PRONG_SOUTH:
                if (slGameFlagGet(FLAG_MIRROR_WALL_BURST))
                {
                    fdMapGridCopyMetatilesTo(18, 97, 6, 97, 3, 4);
                    fdMapGridCopyMetatilesTo(82, 34, 70, 34, 3, 2);
                    fdMapGridCopyMetatileAttributes(7, 36, 1, 1, 7, 35);
                }
                {
                    ACTOR *reflection;

                    TundariaTowerReflection = reflection =
                        scFieldActorCreate(SPRITE_FELIX, 0, 0, 0);
                    reflection->sceneWord   = toFIXED(576);
                    reflection->update      = scTundariaTowerReflectLeader;
                    reflection->motionFlags = 0;
                    scSetActorSpritePriority(reflection, 3);
                }
                break;
            case TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_BURST_BROOCH_NORTH:
            case PILLARS_MIRROR_ROOM_FOOT:
            {
                ACTOR *reflection;

                TundariaTowerReflection = reflection =
                    scFieldActorCreate(SPRITE_FELIX, 0, 0, 0);
                reflection->sceneWord   = toFIXED(624);
                reflection->update      = scTundariaTowerReflectLeader;
                reflection->motionFlags = 0;
                scSetActorSpritePriority(reflection, 3);
            }
            break;
            case PILLARS_FROM_SLIDE:
                if (!slGameFlagGet(FLAG_KEEP_PARTY_POSITION))
                    scTundariaTowerLandFromSlide();
                break;
        }
    }
    else if (scene == SCENE_TUNDARIA_TOWER_BURST_BROOCH)
    {
        slGameFlagSet(FLAG_RETREAT_BLOCKED);
        if (slGameFlagGet(FLAG_BROWN_WALL_BURST))
        {
            fdMapGridCopyMetatilesTo(13, 26, 13, 16, 3, 3);
            fdMapGridCopyMetatileAttributes(13, 26, 3, 3, 13, 16);
        }
        else
        {
            slSetEvent(scTundariaTowerUpdateBrownWallMetatile, EVENT_PASS_TICK);
        }
        fdActorPlaceBlocks(TundariaTowerBurstBroochPillar);
    }
    return 0;
}

Sint32 scPrepareMap(void)
{
    return 0;
}

#include "shared/actor_steer_by_pad.c"
#include "shared/leader_stop_if_pending.c"
#include "shared/leader_slide_on_ice.c"

static void fdActorSteerByPad(ACTOR *actor);

#include "shared/slide_on_ice_from_edge.c"

// Stops the leader's slide on the ice where it is (nonzero), or lets it run.
UNUSED static void scLeaderSetSlideStopped(Sint32 stopped)
{
    SlideOnIceStopped = stopped;
}

#include "shared/leader_slide_on_ice_ahead.c"

// The crumbling pillars of other dungeons, which nothing in the tower uses.
#include "shared/crumbling_pillar.c"

#include "shared/field_effect_advance_motion_priority.c"

// Eight clouds of dust rise in a row across the leader, 2 pixels apart, and fly
// out from him in eight directions when `spread` is set.
static void scDustScatter(Sint32 spread)
{
    ACTOR        *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    FIELD_EFFECT *effect;
    void         *sharedSprite = NULL;
    Uint32        i;

    for (i = 0; i <= 7; i++)
    {
        {
            // Each piece starts 0 to 13 pixels lower than the leader.
            FIXED y = leader->y.fixed - ((slRandomBelow(14)) << 16);

            effect  = (FIELD_EFFECT *)slImportActorCreate(
                SPRITE_DUST_CLOUD,
                i * toFIXED(2) + leader->x.fixed - toFIXED(8),
                y - toFIXED(2),
                leader->z.fixed);
        }
        if (effect != 0)
        {
            sharedSprite =
                fdSpriteShareVRAMCacheEntry(effect->sprite, sharedSprite);
            effect->motionFlags    = 0;
            effect->collisionFlags = 0;
            fdActorSetSpriteFlags(effect, 0);
            fdActorSelectAnimation(effect, 2);
            scTundariaTowerStartEffectScript(effect, DustScatterScript);
            effect->scaleY = effect->scaleX = toFIXED(7) / 10;
            effect->sprite->image.priority  = 1;
            if (spread != 0)
            {
                effect->velocity.x =
                    slMulFX(slCos(i * DEGtoANG(45)), toFIXED(6) / 5);
                effect->velocity.z = slSin(i * DEGtoANG(45));
            }
            else
            {
                effect->velocity.x = spread;
                effect->velocity.z = spread;
            }
            effect->velocity.y =
                -(slRandomBelow(toFIXED(1) / 4) + (toFIXED(3) / 8));
            effect->spin = slRandomBelow(TRIG_TURN / 128) - (TRIG_TURN / 256);
            effect->scaleRateX = -(toFIXED(1) / 32);
            effect->scaleRateY = -(toFIXED(3) / 128);
            effect->update     = scEffectAdvanceMotionAtLeaderPriority;
        }
    }
}

// Throws a ring of dust clouds out from the leader as something lands.
static void scDustBurst(void)
{
    ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    void  *sharedSprite;
    Uint32 i;

    if (leader != NULL)
    {
        sharedSprite = NULL;
        for (i = 0; i <= DUST_RING_PUFFS; i++)
        {
            FIELD_EFFECT *effect =
                ((FIELD_EFFECT *)slImportActorCreate(SPRITE_DUST_CLOUD,
                                                     leader->x.fixed,
                                                     leader->y.fixed,
                                                     leader->z.fixed));

            if (effect != NULL)
            {
                Sint32 angle;

                sharedSprite =
                    fdSpriteShareVRAMCacheEntry(effect->sprite, sharedSprite);
                effect->motionFlags    = 0;
                effect->collisionFlags = 0;
                fdActorSetSpriteFlags(effect, 0);
                fdActorSelectAnimation(effect, 2);
                scTundariaTowerStartEffectScript(effect, DustBurstScript);
                angle               = i * (TRIG_TURN / DUST_RING_PUFFS);
                effect->velocity.x  = slCos(angle);
                effect->velocity.y  = 0;
                effect->velocity.z  = slSin(angle);
                effect->velocity.x += effect->velocity.x >> 1;
                effect->velocity.x +=
                    slRandomBelow(toFIXED(3) / 4) - toFIXED(3) / 8;
                effect->velocity.z +=
                    slRandomBelow(toFIXED(3) / 8) - toFIXED(3) / 16;
                effect->spin = slRandomBelow(TRIG_TURN / 16) - (TRIG_TURN / 32);
                effect->scaleRateX = 0;
                effect->scaleRateY = 0;
                effect->update     = scEffectAdvanceMotionAtLeaderPriority;
                effect->sprite->image.priority = leader->sprite->image.priority;
            }
        }
    }
}

#include "shared/actor_set_metatile_shape.c"
#include "shared/leader_set_metatile_shape.c"
#include "shared/particle_update_falling.c"

// Spawns count rocks around (x, y, z), each pushed out at a random angle and
// thrown up and out along it.
#include "shared/rock_spawn.c"

// The falling rocks' setup: loads their picture, sets up ROCK_COUNT small
// sprites, marks each rock idle and starts the event that spawns them.
static void scTundariaTowerStartFallingRocks(void)
{
    ROCK_STATE *state = slHeapSlotAllocate(HEAP_SLOT_MENU, sizeof(ROCK_STATE));
    Sint32      resource;
    Sint32      tile;
    ROCK       *rock;
    EFFECT_SPR *sprite;
    Sint32      i;

    slDecompressTaggedLZ(slResourceGetTableEntry(RESOURCE_FALLING_ROCK), state);
    resource        = slVRAMCacheFindFreeEntry();
    tile            = mnVRAMLoad(resource, sizeof(state->tiles), state);
    state->tileBase = tile;
    state->resource = resource;
    rock            = state->rocks;
    for (i = 0; i < ROCK_COUNT; i++)
    {
        sprite = &state->sprites[i];
        fdEffectSpriteInit(sprite, 8, 8, OBJ_SIZE_16X16, tile);
        sprite->oam.fullColor = 1;
        sprite->oam.palette   = 0;
        sprite->oam.priority  = 0;
        sprite->depth         = OAM_DEPTH_WINDOW;
        rock->timer           = -1;
        rock++;
    }
    state->next = 0;
    slSetTickEvent(scParticleUpdateFalling, EVENT_PASS_TICK);
}

// Stops the falling rocks and frees their pictures and state.
static void scTundariaTowerEndFallingRocks(void)
{
    ROCK_STATE *state = RamHeapSlots->menuState;

    slCloseEvent(scParticleUpdateFalling);
    slVRAMCacheFreeEntry(state->resource);
    slHeapSlotRelease(HEAP_SLOT_MENU);
}

// clang-format off

// The blocks Move pushes, ended by -1: the room of pillars' four, and the one in the Burst Brooch's
// room.
static Sint16 TundariaTowerPillarsBlocks[] = {
    ACTOR_FIRST_SLIDING_PILLAR, ACTOR_SECOND_LEDGE_PILLAR,
    ACTOR_FIRST_LEDGE_PILLAR, ACTOR_SECOND_SLIDING_PILLAR, -1,
};
static Sint16 TundariaTowerBurstBroochPillar[] = {
    ACTOR_BROOCH_ROOM_PILLAR, -1,
};

#include "shared/slide_on_ice_angles.c"

#include "shared/dust_scatter_script.c"

#include "shared/dust_burst_script.c"

const Sint32 *FieldEffectDurationScripts[] = {
    FieldEffectShortScript,
    FieldEffectMediumScript,
    FieldEffectLongScript,
};

// The ice columns of the room of ice columns: each one's actor, its standing column's animation
// (7, the ice pillar of stake.tsv) and its Pound flag, ending -1. A pounded column takes the
// animation after it, 8, which the sheet does not have; its flag is a scene flag, cleared as the
// party walks in, but entered with it set the column stands there as a wooden stake.
static Sint16 TundariaTowerIceColumnsColumns[] = {
    ACTOR_FIRST_ICE_COLUMN, 7, FLAG_ICE_COLUMN_POUNDED,
    ACTOR_FIRST_ICE_COLUMN + 1, 7, FLAG_ICE_COLUMN_POUNDED + 1,
    ACTOR_FIRST_ICE_COLUMN + 2, 7, FLAG_ICE_COLUMN_POUNDED + 2,
    ACTOR_FIRST_ICE_COLUMN + 3, 7, FLAG_ICE_COLUMN_POUNDED + 3,
    -1,
};

// The ice columns of the room of pillars, as TundariaTowerIceColumnsColumns.
static Sint16 TundariaTowerPillarsColumns[] = {
    ACTOR_FIRST_ICE_COLUMN, 7, FLAG_ICE_COLUMN_POUNDED,
    ACTOR_FIRST_ICE_COLUMN + 1, 7, FLAG_ICE_COLUMN_POUNDED + 1,
    ACTOR_FIRST_ICE_COLUMN + 2, 7, FLAG_ICE_COLUMN_POUNDED + 2,
    -1, 0,
};

// Reflux turning round a sixteenth of a turn each tick as he comes down.
static Sint32 TundariaTowerRefluxSpinScript[] = {
    SC_SET(SW_FACING, 0),
    SC_LABEL(1),
    SC_WAIT(1),
    SC_ADD(SW_FACING, TRIG_TURN / 16),
    SC_LOOP(SC_FOREVER, SC_LABEL(1)),
};

#include "shared/scene_entrances_default.c"

static SCENE_REGION TundariaTowerPillarsExitRegions[] = {
    {816, 80, 528, 832, 96, 544, CONDITION_ALWAYS,
     TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_BURST_BROOCH_NORTH},
    {SCENE_TABLE_END},
};

static SCENE_REGION TundariaTowerBurstBroochExitRegions[] = {
    {176, 15, 192, 192, 33, 208, CONDITION_ALWAYS,
     TUNDARIA_TOWER_BURST_BROOCH_TUNDARIA_TOWER_PILLARS_NORTH},
    {SCENE_TABLE_END},
};

Uint32 SceneExits[] = {
    SCENE_EXITS(TundariaTowerEntrance),
    SCENE_EXIT_UNLESS(TUNDARIA_TOWER_ENTRANCE_WORLD_MAP, WorldMap,
                      WORLD_MAP_TUNDARIA_TOWER_ENTRANCE, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(TUNDARIA_TOWER_ENTRANCE_TUNDARIA_TOWER_CENTER_PRONG,
                      TundariaTowerCenterProng,
                      TUNDARIA_TOWER_CENTER_PRONG_TUNDARIA_TOWER_ENTRANCE, EXIT_FLAG_NONE),
    SCENE_EXITS(TundariaTowerCenterProng),
    SCENE_EXIT_UNLESS(TUNDARIA_TOWER_CENTER_PRONG_TUNDARIA_TOWER_ENTRANCE, TundariaTowerEntrance,
                      TUNDARIA_TOWER_ENTRANCE_TUNDARIA_TOWER_CENTER_PRONG, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(CENTER_PRONG_HALL_NORTH_DOORWAY, TundariaTowerCenterProng,
                      CENTER_PRONG_CRYSTAL_CHAMBER, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(CENTER_PRONG_LEFT_POOL_DOOR, TundariaTowerCenterProng,
                      CENTER_PRONG_WEST_ROOM_EAST_END, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(CENTER_PRONG_RIGHT_POOL_DOOR, TundariaTowerCenterProng,
                      CENTER_PRONG_EAST_ROOM_WEST_END, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(TUNDARIA_TOWER_CENTER_PRONG_TUNDARIA_TOWER_PILLARS_SOUTH,
                      TundariaTowerPillars,
                      TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_CENTER_PRONG_SOUTH,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(CENTER_PRONG_WEST_ROOM_NORTH_DOORWAY, TundariaTowerCenterProng,
                      CENTER_PRONG_WEST_CHESTS_FRONT, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(CENTER_PRONG_WEST_ROOM_EAST_END, TundariaTowerCenterProng,
                      CENTER_PRONG_LEFT_POOL_DOOR, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(CENTER_PRONG_EAST_ROOM_WEST_END, TundariaTowerCenterProng,
                      CENTER_PRONG_RIGHT_POOL_DOOR, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(CENTER_PRONG_EAST_ROOM_NORTH_DOORWAY, TundariaTowerCenterProng,
                      CENTER_PRONG_EAST_CHESTS_FRONT, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(TUNDARIA_TOWER_CENTER_PRONG_TUNDARIA_TOWER_BLACK_ICE,
                      TundariaTowerBlackIce,
                      TUNDARIA_TOWER_BLACK_ICE_TUNDARIA_TOWER_CENTER_PRONG, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(CENTER_PRONG_CRYSTAL_CHAMBER, TundariaTowerCenterProng,
                      CENTER_PRONG_HALL_NORTH_DOORWAY, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(TUNDARIA_TOWER_CENTER_PRONG_TUNDARIA_TOWER_PILLARS_NORTH,
                      TundariaTowerPillars,
                      TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_CENTER_PRONG_NORTH,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(CENTER_PRONG_CORRIDOR_MIDDLE_PASSAGE, TundariaTowerCenterProng,
                      CENTER_PRONG_WEST_CHESTS_BACK, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(CENTER_PRONG_CORRIDOR_EAST_PASSAGE, TundariaTowerCenterProng,
                      CENTER_PRONG_EAST_CHESTS_BACK, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(CENTER_PRONG_WEST_CHESTS_BACK, TundariaTowerCenterProng,
                      CENTER_PRONG_CORRIDOR_MIDDLE_PASSAGE, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(CENTER_PRONG_WEST_CHESTS_FRONT, TundariaTowerCenterProng,
                      CENTER_PRONG_WEST_ROOM_NORTH_DOORWAY, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(CENTER_PRONG_EAST_CHESTS_BACK, TundariaTowerCenterProng,
                      CENTER_PRONG_CORRIDOR_EAST_PASSAGE, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(CENTER_PRONG_EAST_CHESTS_FRONT, TundariaTowerCenterProng,
                      CENTER_PRONG_EAST_ROOM_NORTH_DOORWAY, EXIT_FLAG_NONE),
    SCENE_EXITS(TundariaTowerBlackIce),
    SCENE_EXIT_UNLESS(BLACK_ICE_HALL_WEST_FOOT, TundariaTowerBlackIce, BLACK_ICE_WEST_ROOM_DOORWAY,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(BLACK_ICE_HALL_EAST_FOOT, TundariaTowerBlackIce, BLACK_ICE_EAST_ROOM_DOORWAY,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(BLACK_ICE_WEST_ROOM_DOORWAY, TundariaTowerBlackIce, BLACK_ICE_HALL_WEST_FOOT,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(BLACK_ICE_WEST_ROOM_FOOT, TundariaTowerBlackIce,
                      BLACK_ICE_ICE_FLOOR_WEST_LADDER, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(TUNDARIA_TOWER_BLACK_ICE_TUNDARIA_TOWER_REFLUX, TundariaTowerReflux,
                      TUNDARIA_TOWER_REFLUX_TUNDARIA_TOWER_BLACK_ICE, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(BLACK_ICE_STAIR_ROOM_FOOT, TundariaTowerBlackIce,
                      BLACK_ICE_ICE_FLOOR_MIDDLE_LADDER, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(BLACK_ICE_EAST_ROOM_DOORWAY, TundariaTowerBlackIce, BLACK_ICE_HALL_EAST_FOOT,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(BLACK_ICE_EAST_ROOM_FOOT, TundariaTowerBlackIce,
                      BLACK_ICE_ICE_FLOOR_EAST_LADDER, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(TUNDARIA_TOWER_BLACK_ICE_TUNDARIA_TOWER_CENTER_PRONG,
                      TundariaTowerCenterProng,
                      TUNDARIA_TOWER_CENTER_PRONG_TUNDARIA_TOWER_BLACK_ICE, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(BLACK_ICE_ICE_FLOOR_WEST_LADDER, TundariaTowerBlackIce,
                      BLACK_ICE_WEST_ROOM_FOOT, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(BLACK_ICE_ICE_FLOOR_MIDDLE_LADDER, TundariaTowerBlackIce,
                      BLACK_ICE_STAIR_ROOM_FOOT, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(BLACK_ICE_ICE_FLOOR_EAST_LADDER, TundariaTowerBlackIce,
                      BLACK_ICE_EAST_ROOM_FOOT, EXIT_FLAG_NONE),
    SCENE_EXITS(TundariaTowerReflux),
    SCENE_EXIT_UNLESS(TUNDARIA_TOWER_REFLUX_TUNDARIA_TOWER_ICE_COLUMNS_NORTHWEST,
                      TundariaTowerIceColumns,
                      TUNDARIA_TOWER_ICE_COLUMNS_TUNDARIA_TOWER_REFLUX_NORTHWEST,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(TUNDARIA_TOWER_REFLUX_TUNDARIA_TOWER_BLACK_ICE, TundariaTowerBlackIce,
                      TUNDARIA_TOWER_BLACK_ICE_TUNDARIA_TOWER_REFLUX, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(TUNDARIA_TOWER_REFLUX_TUNDARIA_TOWER_ICE_COLUMNS_NORTHEAST,
                      TundariaTowerIceColumns,
                      TUNDARIA_TOWER_ICE_COLUMNS_TUNDARIA_TOWER_REFLUX_NORTHEAST,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(TUNDARIA_TOWER_REFLUX_TUNDARIA_TOWER_ICE_COLUMNS_NORTH,
                      TundariaTowerIceColumns,
                      TUNDARIA_TOWER_ICE_COLUMNS_TUNDARIA_TOWER_REFLUX_NORTH, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(REFLUX_HALL_SOUTHWEST_FOOT, TundariaTowerReflux, REFLUX_PUZZLE_ROOM_DOORWAY,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(REFLUX_PUZZLE_ROOM_DOORWAY, TundariaTowerReflux, REFLUX_HALL_SOUTHWEST_FOOT,
                      EXIT_FLAG_NONE),
    SCENE_EXITS(TundariaTowerIceColumns),
    SCENE_EXIT_UNLESS(ICE_COLUMNS_CHEST_ROOM_FOOT, TundariaTowerIceColumns,
                      ICE_COLUMNS_NORTH_ROOM_EAST_DOORWAY, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(TUNDARIA_TOWER_ICE_COLUMNS_TUNDARIA_TOWER_REFLUX_NORTHWEST,
                      TundariaTowerReflux,
                      TUNDARIA_TOWER_REFLUX_TUNDARIA_TOWER_ICE_COLUMNS_NORTHWEST,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(ICE_COLUMNS_NORTH_ROOM_EAST_DOORWAY, TundariaTowerIceColumns,
                      ICE_COLUMNS_CHEST_ROOM_FOOT, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(ICE_COLUMNS_HALL_WEST_DOORWAY, TundariaTowerIceColumns,
                      ICE_COLUMNS_CORRIDOR_SOUTH_DOORWAY, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(TUNDARIA_TOWER_ICE_COLUMNS_TUNDARIA_TOWER_REFLUX_NORTH,
                      TundariaTowerReflux,
                      TUNDARIA_TOWER_REFLUX_TUNDARIA_TOWER_ICE_COLUMNS_NORTH, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(TUNDARIA_TOWER_ICE_COLUMNS_TUNDARIA_TOWER_REFLUX_NORTHEAST,
                      TundariaTowerReflux,
                      TUNDARIA_TOWER_REFLUX_TUNDARIA_TOWER_ICE_COLUMNS_NORTHEAST,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(TUNDARIA_TOWER_ICE_COLUMNS_TUNDARIA_TOWER_PILLARS_NORTH,
                      TundariaTowerPillars,
                      TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_ICE_COLUMNS_NORTH, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(ICE_COLUMNS_CORRIDOR_SOUTH_DOORWAY, TundariaTowerIceColumns,
                      ICE_COLUMNS_HALL_WEST_DOORWAY, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(TUNDARIA_TOWER_ICE_COLUMNS_TUNDARIA_TOWER_PILLARS_SOUTHWEST,
                      TundariaTowerPillars,
                      TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_ICE_COLUMNS_SOUTHWEST,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(TUNDARIA_TOWER_ICE_COLUMNS_TUNDARIA_TOWER_PILLARS_SOUTH,
                      TundariaTowerPillars,
                      TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_ICE_COLUMNS_SOUTH, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(TUNDARIA_TOWER_ICE_COLUMNS_TO_TUNDARIA_TOWER_REFLUX_SOUTH,
                      TundariaTowerReflux,
                      TUNDARIA_TOWER_REFLUX_FROM_TUNDARIA_TOWER_ICE_COLUMNS_SOUTH, EXIT_FLAG_NONE),
    SCENE_EXITS(TundariaTowerPillars),
    SCENE_EXIT_UNLESS(TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_ICE_COLUMNS_NORTH,
                      TundariaTowerIceColumns,
                      TUNDARIA_TOWER_ICE_COLUMNS_TUNDARIA_TOWER_PILLARS_NORTH, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_ICE_COLUMNS_SOUTHWEST,
                      TundariaTowerIceColumns,
                      TUNDARIA_TOWER_ICE_COLUMNS_TUNDARIA_TOWER_PILLARS_SOUTHWEST,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_BURST_BROOCH_SOUTH,
                      TundariaTowerBurstBrooch,
                      TUNDARIA_TOWER_BURST_BROOCH_TUNDARIA_TOWER_PILLARS_SOUTH,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_CENTER_PRONG_NORTH,
                      TundariaTowerCenterProng,
                      TUNDARIA_TOWER_CENTER_PRONG_TUNDARIA_TOWER_PILLARS_NORTH,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_CENTER_PRONG_SOUTH,
                      TundariaTowerCenterProng,
                      TUNDARIA_TOWER_CENTER_PRONG_TUNDARIA_TOWER_PILLARS_SOUTH,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_BURST_BROOCH_NORTH,
                      TundariaTowerBurstBrooch,
                      TUNDARIA_TOWER_BURST_BROOCH_TUNDARIA_TOWER_PILLARS_NORTH,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(PILLARS_MIRROR_ROOM_FOOT, TundariaTowerPillars, PILLARS_CORRIDOR_DOORWAY,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(PILLARS_CORRIDOR_DOORWAY, TundariaTowerPillars, PILLARS_MIRROR_ROOM_FOOT,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_ICE_COLUMNS_SOUTH,
                      TundariaTowerIceColumns,
                      TUNDARIA_TOWER_ICE_COLUMNS_TUNDARIA_TOWER_PILLARS_SOUTH, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(PILLARS_FROM_SLIDE, TundariaTowerPillars, PILLARS_FROM_SLIDE, EXIT_FLAG_NONE),
    SCENE_EXITS(TundariaTowerBurstBrooch),
    SCENE_EXIT_UNLESS(TUNDARIA_TOWER_BURST_BROOCH_TUNDARIA_TOWER_PILLARS_NORTH,
                      TundariaTowerPillars,
                      TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_BURST_BROOCH_NORTH,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(TUNDARIA_TOWER_BURST_BROOCH_TUNDARIA_TOWER_PILLARS_SOUTH,
                      TundariaTowerPillars,
                      TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_BURST_BROOCH_SOUTH,
                      EXIT_FLAG_NONE),
    SCENE_EXITS_END,
};

static ACTOR_PLACE TundariaTowerCenterProngActorPlacements[] = {
    {SPRITE_UNSEEN_MARKER, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     1, 0, 0, FACING_EAST, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SCENE_TABLE_END},
};

static ACTOR_PLACE TundariaTowerBlackIceActorPlacements[] = {
    {SCENE_TABLE_END},
};

static ACTOR_PLACE TundariaTowerRefluxActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_MARS_DJINNI, FLAG_DJINNI(DJINNI_REFLUX), MOVEMENT_TYPE_CLEAR_COLLISION,
                    424, 0, 536, FACING_WEST, TALK_FACING_PARTY, 0),
    {SCENE_TABLE_END},
};

// The ice columns wear the sheet of stakes and pillars (SPRITE_STAKE), whose last animation is the
// ice pillar; scTundariaTowerSetUpIceColumns picks it.
static ACTOR_PLACE TundariaTowerIceColumnsActorPlacements[] = {
    {SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     1, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     2, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     3, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     4, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SCENE_TABLE_END},
};

static ACTOR_PLACE TundariaTowerPillarsActorPlacements[] = {
    {SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     1, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     2, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STAKE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     3, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     4, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     5, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     6, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     7, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SCENE_TABLE_END},
};

static ACTOR_PLACE TundariaTowerBurstBroochActorPlacements[] = {
    {SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
     2, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_AT_SCENE_POINT},
    {SCENE_TABLE_END},
};

static CUE TundariaTowerEntranceCues[] = {
    {CUE_EXIT, 1, CONDITION_ALWAYS, TUNDARIA_TOWER_ENTRANCE_WORLD_MAP},
    {CUE_EXIT, 2, CONDITION_ALWAYS, TUNDARIA_TOWER_ENTRANCE_TUNDARIA_TOWER_CENTER_PRONG},
    {CUE_TABLE_END},
};
// clang-format on

static CUE TundariaTowerCenterProngCues[] = {
    {CUE_EXIT,
     1, CONDITION_ALWAYS,
     TUNDARIA_TOWER_CENTER_PRONG_TUNDARIA_TOWER_ENTRANCE},
    {CUE_EXIT,
     CENTER_PRONG_HALL_NORTH_DOORWAY, CONDITION_ALWAYS,
     CENTER_PRONG_HALL_NORTH_DOORWAY},
    {STEP_CUE_WALKING_INTO(FACING_NORTH),
     METATILE_BEHAVIOR_TUNDARIA_TOWER_LEFT_DOOR, CONDITION_ALWAYS,
     SCRIPT_REF(scTundariaTowerOpenDoor)},
    {STEP_CUE_WALKING_INTO(FACING_NORTH),
     METATILE_BEHAVIOR_TUNDARIA_TOWER_RIGHT_DOOR, CONDITION_ALWAYS,
     SCRIPT_REF(scTundariaTowerOpenDoor)},
    {CUE_EXIT,
     5, CONDITION_ALWAYS,
     TUNDARIA_TOWER_CENTER_PRONG_TUNDARIA_TOWER_PILLARS_SOUTH},
    {CUE_EXIT,
     CENTER_PRONG_WEST_ROOM_NORTH_DOORWAY, CONDITION_ALWAYS,
     CENTER_PRONG_WEST_ROOM_NORTH_DOORWAY},
    {CUE_EXIT,
     CENTER_PRONG_WEST_ROOM_EAST_END, CONDITION_ALWAYS,
     CENTER_PRONG_WEST_ROOM_EAST_END},
    {CUE_EXIT,
     CENTER_PRONG_EAST_ROOM_WEST_END, CONDITION_ALWAYS,
     CENTER_PRONG_EAST_ROOM_WEST_END},
    {CUE_EXIT,
     CENTER_PRONG_EAST_ROOM_NORTH_DOORWAY, CONDITION_ALWAYS,
     CENTER_PRONG_EAST_ROOM_NORTH_DOORWAY},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     10, CONDITION_ALWAYS,
     TUNDARIA_TOWER_CENTER_PRONG_TUNDARIA_TOWER_BLACK_ICE},
    {CUE_EXIT,
     CENTER_PRONG_CRYSTAL_CHAMBER, CONDITION_ALWAYS,
     CENTER_PRONG_CRYSTAL_CHAMBER},
    {CUE_EXIT,
     12, CONDITION_ALWAYS,
     TUNDARIA_TOWER_CENTER_PRONG_TUNDARIA_TOWER_PILLARS_NORTH},
    {CUE_EXIT,
     CENTER_PRONG_CORRIDOR_MIDDLE_PASSAGE, CONDITION_ALWAYS,
     CENTER_PRONG_CORRIDOR_MIDDLE_PASSAGE},
    {CUE_EXIT,
     CENTER_PRONG_CORRIDOR_EAST_PASSAGE, CONDITION_ALWAYS,
     CENTER_PRONG_CORRIDOR_EAST_PASSAGE},
    {CUE_EXIT,
     CENTER_PRONG_WEST_CHESTS_BACK, CONDITION_ALWAYS,
     CENTER_PRONG_WEST_CHESTS_BACK},
    {CUE_EXIT,
     CENTER_PRONG_WEST_CHESTS_FRONT, CONDITION_ALWAYS,
     CENTER_PRONG_WEST_CHESTS_FRONT},
    {CUE_EXIT,
     CENTER_PRONG_EAST_CHESTS_BACK, CONDITION_ALWAYS,
     CENTER_PRONG_EAST_CHESTS_BACK},
    {CUE_EXIT,
     CENTER_PRONG_EAST_CHESTS_FRONT, CONDITION_ALWAYS,
     CENTER_PRONG_EAST_CHESTS_FRONT},
    {CUE_EXAMINE,
     METATILE_BEHAVIOR_TUNDARIA_TOWER_CRYSTAL, CONDITION_ALWAYS,
     SCRIPT_REF(scTundariaTowerExamineCrystal)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_PARCH, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_TUNDARIA_TOWER_LEFT_POOL, FLAG_LEFT_WATER_PARCHED,
     SCRIPT_REF(scTundariaTowerParchLeftWater)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_PARCH, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_TUNDARIA_TOWER_RIGHT_POOL, FLAG_RIGHT_WATER_PARCHED,
     SCRIPT_REF(scTundariaTowerParchRightWater)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_TUNDARIA_TOWER_CRYSTAL, FLAG_CRYSTAL_BROKEN,
     SCRIPT_REF(scTundariaTowerBurstCrystal)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_AFTER_CAST),
     METATILE_BEHAVIOR_TUNDARIA_TOWER_CRYSTAL, FLAG_CRYSTAL_BROKEN,
     SCRIPT_REF(scTundariaTowerFreeCenterProng)},
    {CUE_TABLE_END},
};

static CUE TundariaTowerBlackIceCues[] = {
    {CUE_EXIT,
     BLACK_ICE_HALL_WEST_FOOT, CONDITION_ALWAYS,
     BLACK_ICE_HALL_WEST_FOOT},
    {CUE_EXIT,
     BLACK_ICE_HALL_EAST_FOOT, CONDITION_ALWAYS,
     BLACK_ICE_HALL_EAST_FOOT},
    {CUE_EXIT,
     BLACK_ICE_WEST_ROOM_DOORWAY, CONDITION_ALWAYS,
     BLACK_ICE_WEST_ROOM_DOORWAY},
    {CUE_EXIT,
     BLACK_ICE_WEST_ROOM_FOOT, CONDITION_ALWAYS,
     BLACK_ICE_WEST_ROOM_FOOT},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     5, CONDITION_ALWAYS,
     TUNDARIA_TOWER_BLACK_ICE_TUNDARIA_TOWER_REFLUX},
    {CUE_EXIT,
     BLACK_ICE_STAIR_ROOM_FOOT, CONDITION_ALWAYS,
     BLACK_ICE_STAIR_ROOM_FOOT},
    {CUE_EXIT,
     BLACK_ICE_EAST_ROOM_DOORWAY, CONDITION_ALWAYS,
     BLACK_ICE_EAST_ROOM_DOORWAY},
    {CUE_EXIT,
     BLACK_ICE_EAST_ROOM_FOOT, CONDITION_ALWAYS,
     BLACK_ICE_EAST_ROOM_FOOT},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     9, CONDITION_ALWAYS,
     TUNDARIA_TOWER_BLACK_ICE_TUNDARIA_TOWER_CENTER_PRONG},
    {CUE_EXIT,
     BLACK_ICE_ICE_FLOOR_WEST_LADDER, CONDITION_ALWAYS,
     BLACK_ICE_ICE_FLOOR_WEST_LADDER},
    {CUE_EXIT,
     BLACK_ICE_ICE_FLOOR_MIDDLE_LADDER, CONDITION_ALWAYS,
     BLACK_ICE_ICE_FLOOR_MIDDLE_LADDER},
    {CUE_EXIT,
     BLACK_ICE_ICE_FLOOR_EAST_LADDER, CONDITION_ALWAYS,
     BLACK_ICE_ICE_FLOOR_EAST_LADDER},
    {CUE_STEP,
     METATILE_BEHAVIOR_TUNDARIA_TOWER_ICE, CONDITION_ALWAYS,
     SCRIPT_REF(scTundariaTowerSlideOnIce)},
    {CUE_TABLE_END},
};

static CUE TundariaTowerRefluxCues[] = {
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     1, CONDITION_ALWAYS,
     TUNDARIA_TOWER_REFLUX_TUNDARIA_TOWER_ICE_COLUMNS_NORTHWEST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     2, CONDITION_ALWAYS,
     TUNDARIA_TOWER_REFLUX_TUNDARIA_TOWER_BLACK_ICE},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     3, CONDITION_ALWAYS,
     TUNDARIA_TOWER_REFLUX_TUNDARIA_TOWER_ICE_COLUMNS_NORTHEAST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     4, CONDITION_ALWAYS,
     TUNDARIA_TOWER_REFLUX_TUNDARIA_TOWER_ICE_COLUMNS_NORTH},
    {CUE_EXIT,
     REFLUX_HALL_SOUTHWEST_FOOT, CONDITION_ALWAYS,
     REFLUX_HALL_SOUTHWEST_FOOT},
    {CUE_EXIT,
     REFLUX_PUZZLE_ROOM_DOORWAY, CONDITION_ALWAYS,
     REFLUX_PUZZLE_ROOM_DOORWAY},
    {CUE_STEP,
     METATILE_BEHAVIOR_TUNDARIA_TOWER_ICE, CONDITION_ALWAYS,
     SCRIPT_REF(scTundariaTowerSlideOnIce)},
    {CUE_STEP,
     METATILE_BEHAVIOR_TUNDARIA_TOWER_REFLUX_APPEARS, FLAG_REFLUX_APPEARED,
     SCRIPT_REF(scTundariaTowerRefluxAppears)},
    {CUE_TALK,
     ACTOR_REFLUX, CONDITION_ALWAYS,
     SCRIPT_REF(scTundariaTowerFightReflux)},
    {CUE_TABLE_END},
};

static CUE TundariaTowerIceColumnsCues[] = {
    {CUE_EXIT,
     ICE_COLUMNS_CHEST_ROOM_FOOT, CONDITION_ALWAYS,
     ICE_COLUMNS_CHEST_ROOM_FOOT},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     2, CONDITION_ALWAYS,
     TUNDARIA_TOWER_ICE_COLUMNS_TUNDARIA_TOWER_REFLUX_NORTHWEST},
    {CUE_EXIT,
     ICE_COLUMNS_NORTH_ROOM_EAST_DOORWAY, CONDITION_ALWAYS,
     ICE_COLUMNS_NORTH_ROOM_EAST_DOORWAY},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     ICE_COLUMNS_HALL_WEST_DOORWAY, CONDITION_ALWAYS,
     ICE_COLUMNS_HALL_WEST_DOORWAY},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     5, CONDITION_ALWAYS,
     TUNDARIA_TOWER_ICE_COLUMNS_TUNDARIA_TOWER_REFLUX_NORTH},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     6, CONDITION_ALWAYS,
     TUNDARIA_TOWER_ICE_COLUMNS_TUNDARIA_TOWER_REFLUX_NORTHEAST},
    {CUE_EXIT,
     7, CONDITION_ALWAYS,
     TUNDARIA_TOWER_ICE_COLUMNS_TUNDARIA_TOWER_PILLARS_NORTH},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     ICE_COLUMNS_CORRIDOR_SOUTH_DOORWAY, CONDITION_ALWAYS,
     ICE_COLUMNS_CORRIDOR_SOUTH_DOORWAY},
    {CUE_EXIT,
     9, CONDITION_ALWAYS,
     TUNDARIA_TOWER_ICE_COLUMNS_TUNDARIA_TOWER_PILLARS_SOUTHWEST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     10, CONDITION_ALWAYS,
     TUNDARIA_TOWER_ICE_COLUMNS_TUNDARIA_TOWER_PILLARS_SOUTH},
    {CUE_STEP,
     METATILE_BEHAVIOR_TUNDARIA_TOWER_SLIDE_TOP, CONDITION_ALWAYS,
     SCRIPT_REF(scTundariaTowerJumpDownSlide)},
    {CUE_STEP,
     METATILE_BEHAVIOR_TUNDARIA_TOWER_ICE, CONDITION_ALWAYS,
     SCRIPT_REF(scTundariaTowerSlideOnIce)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     ACTOR_FIRST_ICE_COLUMN, FLAG_ICE_COLUMN_POUNDED,
     SCRIPT_REF(scTundariaTowerPoundIceColumn)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     ACTOR_FIRST_ICE_COLUMN + 1,
     FLAG_ICE_COLUMN_POUNDED + 1,
     SCRIPT_REF(scTundariaTowerPoundIceColumn)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     ACTOR_FIRST_ICE_COLUMN + 2,
     FLAG_ICE_COLUMN_POUNDED + 2,
     SCRIPT_REF(scTundariaTowerPoundIceColumn)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     ACTOR_FIRST_ICE_COLUMN + 3,
     FLAG_ICE_COLUMN_POUNDED + 3,
     SCRIPT_REF(scTundariaTowerPoundIceColumn)},
    {CUE_TABLE_END},
};

static CUE TundariaTowerPillarsCues[] = {
    {CUE_EXIT,
     1, CONDITION_ALWAYS,
     TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_ICE_COLUMNS_NORTH},
    {CUE_EXIT,
     2, CONDITION_ALWAYS,
     TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_ICE_COLUMNS_SOUTHWEST},
    {CUE_EXIT,
     3, CONDITION_ALWAYS,
     TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_BURST_BROOCH_SOUTH},
    {CUE_EXIT,
     4, CONDITION_ALWAYS,
     TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_CENTER_PRONG_NORTH},
    {CUE_EXIT,
     5, CONDITION_ALWAYS,
     TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_CENTER_PRONG_SOUTH},
    {CUE_EXIT,
     PILLARS_MIRROR_ROOM_FOOT, CONDITION_ALWAYS,
     PILLARS_MIRROR_ROOM_FOOT},
    {CUE_EXIT,
     PILLARS_CORRIDOR_DOORWAY, CONDITION_ALWAYS,
     PILLARS_CORRIDOR_DOORWAY},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     9, CONDITION_ALWAYS,
     TUNDARIA_TOWER_PILLARS_TUNDARIA_TOWER_ICE_COLUMNS_SOUTH},
    {CUE_EXIT, PILLARS_SLIDE_HOLE, CONDITION_ALWAYS, PILLARS_FROM_SLIDE},
    {CUE_STEP,
     METATILE_BEHAVIOR_TUNDARIA_TOWER_PAST_HIDDEN_WAY, CONDITION_ALWAYS,
     SCRIPT_REF(scTundariaTowerLeaveHiddenWay)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     ACTOR_FIRST_ICE_COLUMN, FLAG_ICE_COLUMN_POUNDED,
     SCRIPT_REF(scTundariaTowerPoundIceColumn)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     ACTOR_FIRST_ICE_COLUMN + 1,
     FLAG_ICE_COLUMN_POUNDED + 1,
     SCRIPT_REF(scTundariaTowerPoundIceColumn)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_POUND, PSYNERGY_PHASE_ACTS),
     ACTOR_FIRST_ICE_COLUMN + 2,
     FLAG_ICE_COLUMN_POUNDED + 2,
     SCRIPT_REF(scTundariaTowerPoundIceColumn)},
    {CUE_PUSH, 0, CONDITION_ALWAYS, SCRIPT_REF(scTundariaTowerStartPillarMove)},
    {CUE_PUSHED, 0, CONDITION_ALWAYS, SCRIPT_REF(scTundariaTowerSetDownPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_FIRST),
     ACTOR_FIRST_SLIDING_PILLAR, CONDITION_ALWAYS,
     SCRIPT_REF(scTundariaTowerEndLastingPsynergy)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_FIRST_SLIDING_PILLAR, CONDITION_ALWAYS,
     SCRIPT_REF(scTundariaTowerStartPillarMove)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_ACTS),
     ACTOR_FIRST_SLIDING_PILLAR, CONDITION_ALWAYS,
     SCRIPT_REF(scTundariaTowerSlidePillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_SECOND_LEDGE_PILLAR, FLAG_SECOND_LEDGE_PILLAR_SET,
     SCRIPT_REF(scTundariaTowerStartPillarMove)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_SECOND_LEDGE_PILLAR, FLAG_SECOND_LEDGE_PILLAR_SET,
     SCRIPT_REF(scTundariaTowerSetDownPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_FIRST_LEDGE_PILLAR, FLAG_FIRST_LEDGE_PILLAR_SET,
     SCRIPT_REF(scTundariaTowerStartPillarMove)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_FIRST_LEDGE_PILLAR, FLAG_FIRST_LEDGE_PILLAR_SET,
     SCRIPT_REF(scTundariaTowerSetDownPillar)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_FIRST),
     ACTOR_SECOND_SLIDING_PILLAR, CONDITION_ALWAYS,
     SCRIPT_REF(scTundariaTowerEndLastingPsynergy)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_SECOND_SLIDING_PILLAR, CONDITION_ALWAYS,
     SCRIPT_REF(scTundariaTowerStartPillarMove)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_ACTS),
     ACTOR_SECOND_SLIDING_PILLAR, CONDITION_ALWAYS,
     SCRIPT_REF(scTundariaTowerSlidePillar)},
    {PSYNERGY_ANYWHERE(ABILITY_REVEAL, PSYNERGY_PHASE_ACTS),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scTundariaTowerRevealHiddenWay)},
    {PSYNERGY_ANYWHERE(ABILITY_REVEAL, PSYNERGY_PHASE_FADES),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scTundariaTowerEndRevealHiddenWay)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_FIRST),
     METATILE_BEHAVIOR_TUNDARIA_TOWER_ICY_WALL, CONDITION_ALWAYS,
     SCRIPT_REF(scTundariaTowerEndLastingPsynergy)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_TUNDARIA_TOWER_ICY_WALL, FLAG_MIRROR_WALL_BURST,
     SCRIPT_REF(scTundariaTowerBurstMirrorWall)},
    {CUE_TABLE_END},
};

static CUE TundariaTowerBurstBroochCues[] = {
    {CUE_EXIT,
     2, CONDITION_ALWAYS,
     TUNDARIA_TOWER_BURST_BROOCH_TUNDARIA_TOWER_PILLARS_SOUTH},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_BROOCH_ROOM_PILLAR, CONDITION_ALWAYS,
     SCRIPT_REF(scTundariaTowerStartPillarMove)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_BROOCH_ROOM_PILLAR, CONDITION_ALWAYS,
     SCRIPT_REF(scTundariaTowerSetDownPillar)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_BURST, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_TUNDARIA_TOWER_BROWN_WALL, FLAG_BROWN_WALL_BURST,
     SCRIPT_REF(scTundariaTowerBurstBrownWall)},
    {CUE_TABLE_END},
};
#undef EFFECT_SET_MODE
