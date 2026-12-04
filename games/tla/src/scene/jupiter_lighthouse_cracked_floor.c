// Rooms of Jupiter Lighthouse just below its aerie, on one map. Their stairs
// lead up to the aerie (later to the beacon's floor) and down to the left
// tower's lower rooms and the upper hall. Standing on the button in the room of
// cracked tiles holds a stone door open; the pillar beside it, moved onto it
// (scJupiterLighthouseCheckPillarOnButton), keeps it open, a shortcut through
// the tower. The room's cracked tiles give way under a second step
// (scJupiterLighthouseStepOnCrackedTile), dropping the party into the hall of
// the four winged statues below, where a single cracked tile in a ring of studs
// (scJupiterLighthouseStepOnSingleCrackedTile) drops it into the left tower's
// lower rooms.

// This file declares fdMapGridGetMetatileBehavior its own way, below.
#define OWN_fdMapGridGetMetatileBehavior

#include "field/field_engine.h"
#include "game/game.h"
#include "field/field_effect.h"
#include "macros.h"
#include "field/script_inline.h"
#include "scene/scene.h"
#include "field/call.h"
#include "field/actor_script.h"
#include "field/metatile_target.h"
#include "scene/lighthouse_palettes.h"

Sint32 scCrackedTileFind(
    Uint32 kind, Sint32 flag, Sint32 flagByte, Sint32 x, Sint32 z);
#if FIX_FUNCTION_SIGNATURES
Bool scCrackedTileStep(void);
#else
Bool scCrackedTileStep();
#endif

// Declared without its parameters, and read back as a whole Sint32, as these
// rooms call it; the field defines it taking three Sint32 values and returning
// a Uint8.
Sint32 fdMapGridGetMetatileBehavior();

// Set while the leader stands on the button by the door, which holds it open.
#define FLAG_DOOR_BUTTON_HELD FLAG_SCENE_TEMP(0x00)

// The pillar the party pushes onto the button by the door, after the four
// winged statues in ActorPlacements.
enum
{
    ACTOR_SHORTCUT_PILLAR = ACTOR_FIRST_PLACED + 4
};

// The button's metatile, which the pillar is moved onto.
enum
{
    DOOR_BUTTON_METATILE_X = 4,
    DOOR_BUTTON_METATILE_Z = 37
};

// The step cues of the button: its metatile, and the three metatiles round it
// that the leader steps off it onto.
enum
{
    CUE_DOOR_BUTTON     = 20,
    CUE_OFF_DOOR_BUTTON = 21
};

// The metatile behavior of the single cracked tile in the hall below, which
// takes the next one up as it cracks; the room's own are
// METATILE_BEHAVIOR_CRACKED_TILE.
enum
{
    METATILE_BEHAVIOR_SINGLE_CRACKED_TILE = 43
};

// The ways between rooms of this map: stairs up from the hall of the four
// winged statues, where the cracked tiles drop the party, to the room of
// cracked tiles above it, and stairs up again from that room's west corridor,
// by the stone door, to the room whose south passage leads to the aerie's west;
// and a doorway from the statue hall's south passage into the room of the
// stairs down to the left tower. A way's exit, the metatile that takes it and
// the entrance at its mouth share its number, so the way back is the entrance
// the exit leads to.
typedef enum JUPITER_LIGHTHOUSE_CRACKED_FLOOR_WAY
{
    WAY_STATUE_HALL_UP_TO_CRACKED_TILES = 4,
    WAY_CRACKED_TILES_DOWN_TO_STATUE_HALL,
    WAY_CRACKED_TILES_UP_TO_AERIE_WEST_ROOM,
    WAY_AERIE_WEST_ROOM_DOWN_TO_CRACKED_TILES,
    WAY_STATUE_HALL_TO_LEFT_TOWER_STAIRS = 11,
    WAY_LEFT_TOWER_STAIRS_TO_STATUE_HALL
} JUPITER_LIGHTHOUSE_CRACKED_FLOOR_WAY;

// How scJupiterLighthouseOpenDoor opens the door: at once, as the room is set
// up, or grinding open with a sound.
enum
{
    DOOR_OPEN_AT_ONCE,
    DOOR_GRINDS_OPEN
};

void scJupiterLighthouseOpenDoor(Sint32 how);
void scJupiterLighthouseCheckPillarOnButton(void);
void scCrackedTilePlaceLanding(Sint32 x, Sint32 z, Sint32 effect);
Sint32 WhirlwindRiding       BSS_DATA;
Uint16                       PaletteCycleColors[16] BSS_DATA;
// Palette 13's first two colors; it is copied whole, with the unlit colors
// after them.
Uint16                       PaletteCycleUnlitPalette[2] BSS_DATA;
Uint16                       PaletteCycleUnlitColors[14] BSS_DATA;
Sint16 LightSpriteTile       BSS_DATA;
Sint16 LightSpriteCount      BSS_DATA;
ACTOR                       *LightSpriteActors[16] BSS_DATA;
LIGHT_OAM                    LightSpriteOams[16] BSS_DATA;
Sint16 LightSpritesLarge     BSS_DATA;
Sint16 LightSpritePriority   BSS_DATA;
// The metatiles scCrackedTileStep watches, and the metatile it copies over the
// one the leader steps on.
METATILE_TARGET CrackedTiles BSS_DATA;
void                         scJupiterLighthouseStepOffButton(void);
void                         scJupiterLighthouseFinishMovingBlock(void);

const SCENE_ENTRANCE        *scGetEntrances(void)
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
    return ActorPlacements;
}

extern Sint32 PaletteCyclePausesInScripts;
void          scJupiterLighthouseCloseDoor(void);

// The step handlers below pass on the metatile behavior their cue hands them;
// scCrackedTileStep finds the leader's metatile itself and never reads it.

// A cracked tile of the room under a grounded leader: as it gives way the party
// falls to the hall below.
void          scJupiterLighthouseStepOnCrackedTile(Sint32 metatileBehavior)
{
    if (fdActorGet(MainRoutineStateWork.leaderActorId)->y.fixed == 0
#if FIX_FUNCTION_SIGNATURES
        && scCrackedTileStep()
#else
        && scCrackedTileStep(metatileBehavior)
#endif
    )
        scFieldScriptSetExitRequest(THROUGH_CRACKED_TILE);
}

// The single cracked tile of the hall below under a grounded leader: as it
// gives way the party falls into the left tower's lower rooms.
void scJupiterLighthouseStepOnSingleCrackedTile(Sint32 metatileBehavior)
{
    if (fdActorGet(MainRoutineStateWork.leaderActorId)->y.fixed == 0
#if FIX_FUNCTION_SIGNATURES
        && scCrackedTileStep()
#else
        && scCrackedTileStep(metatileBehavior)
#endif
    )
        scFieldScriptSetExitRequest(
            JUPITER_LIGHTHOUSE_CRACKED_FLOOR_TO_JUPITER_LIGHTHOUSE_LEFT_TOWER_LOWER_NORTH);
}

// Opens the door, at once or grinding open through a tick between shut and
// open.
void scJupiterLighthouseOpenDoor(Sint32 how)
{
    if (how == DOOR_GRINDS_OPEN)
    {
        fdScriptPlaySound(SE_IMPACT);
        fdMapGridCopyMetatilesLayered(84, 36, 2, 3, 78, 40);
        slSynch(6);
    }
    fdMapGridCopyMetatilesLayered(84, 39, 2, 3, 78, 40);
    fdMapGridCopyMetatileAttributes(20, 38, 2, 1, 14, 42);
}

// Closes the door with a thud.
void scJupiterLighthouseCloseDoor(void)
{
    fdScriptPlaySound(SE_HEAVY_IMPACT);
    fdMapGridCopyMetatilesLayered(84, 36, 2, 3, 78, 40);
    slSynch(6);
    fdMapGridCopyMetatilesLayered(84, 42, 2, 3, 78, 40);
    fdMapGridCopyMetatileAttributes(20, 44, 2, 1, 14, 42);
}

// The shortcut pillar moved onto the button holds the door open for good.
void scJupiterLighthouseCheckPillarOnButton(void)
{
    ACTOR *actor = fdActorGet(ACTOR_SHORTCUT_PILLAR);

    if (!fdScriptGetFlag(FLAG_JUPITER_LIGHTHOUSE_SHORTCUT_PILLAR_PLACED)
        && FIELD_METATILE(actor->x.fixed) == DOOR_BUTTON_METATILE_X
        && FIELD_METATILE(actor->z.fixed) == DOOR_BUTTON_METATILE_Z)
    {
        fdScriptSetFlag(FLAG_JUPITER_LIGHTHOUSE_SHORTCUT_PILLAR_PLACED);
        scJupiterLighthouseOpenDoor(DOOR_GRINDS_OPEN);
    }
}

// Stepping on the button opens the door.
void scJupiterLighthouseStepOnButton(void)
{
    if (!fdScriptGetFlag(FLAG_DOOR_BUTTON_HELD))
    {
        fdScriptSetFlag(FLAG_DOOR_BUTTON_HELD);
        scJupiterLighthouseOpenDoor(DOOR_GRINDS_OPEN);
    }
}

// Stepping off the button closes the door, unless the shortcut pillar now holds
// it.
void scJupiterLighthouseStepOffButton(void)
{
    if (fdScriptGetFlag(FLAG_DOOR_BUTTON_HELD) == 1)
    {
        fdScriptClearFlag(FLAG_DOOR_BUTTON_HELD);
        scJupiterLighthouseCloseDoor();
    }
    scJupiterLighthouseCheckPillarOnButton();
}

#include "shared/jupiter_lighthouse_finish_moving_block.c"

const CUE *scGetCues(void)
{
    return SceneCues;
}

extern Sint32      PaletteCycleTick;

// Restarts the palette cycle at the given tick.
static inline void scPaletteCycleSetTick(Sint32 value)
{
    PaletteCycleTick = value;
}

// Sets up the rooms as the party enters: the window in, the door as the pillar
// or the button leaves it, and the cracked tiles of the room entered: the room
// of cracked tiles by its stairs, or else the hall below, with the landing of a
// fall from above. Returns 0.
Sint32 scInit(void)
{
    FIELD_STATE *state = RamHeapSlots->fieldState;

    state->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
    if (fdScriptGetFlag(FLAG_JUPITER_LIGHTHOUSE_SHORTCUT_PILLAR_PLACED))
    {
        fdActorSetPos(ACTOR_SHORTCUT_PILLAR, 72, 600);
        scJupiterLighthouseOpenDoor(DOOR_OPEN_AT_ONCE);
    }
    if (fdScriptGetFlag(FLAG_DOOR_BUTTON_HELD))
        scJupiterLighthouseOpenDoor(DOOR_OPEN_AT_ONCE);
    // Arriving in the room of cracked tiles by either of its stairs: its tiles'
    // cracked and broken pictures are kept below metatile (20, 31). Anywhere
    // else, the single tile's are below (21, 31), and a fall from the room
    // above lands 21 metatiles east and 3 north of the tile fallen through.
    if (MainRoutineStateWork.entrance >= WAY_CRACKED_TILES_DOWN_TO_STATUE_HALL
        && MainRoutineStateWork.entrance
               <= WAY_CRACKED_TILES_UP_TO_AERIE_WEST_ROOM)
    {
        scCrackedTileFind(METATILE_BEHAVIOR_CRACKED_TILE,
                          FLAG_SCENE_TEMP(0x80),
                          FLAG_AREA_TEMP(0x80),
                          20,
                          31);
    }
    else
    {
        scCrackedTileFind(METATILE_BEHAVIOR_SINGLE_CRACKED_TILE,
                          FLAG_SCENE_TEMP(0x80),
                          FLAG_AREA_TEMP(0x80),
                          21,
                          31);
        scCrackedTilePlaceLanding(
            21,
            -3,
            SCENE_TRANSITION(TRANSITION_WINDOW,
                             WINDOW_TRANSITION_INTERLACED_WIPE));
    }
    return 0;
}

// Sets the scene's arrival flags and loads the lighthouse's palettes; the
// pillar goes back unless the party stays in place. Returns 0.
Sint32 scPrepareMap(void)
{
    scSetArrivalFlags(0);
    scJupiterLighthouseLoadPalettes(LIGHTHOUSE_PALETTES_BY_FLAG);
    if (!fdScriptGetFlag(FLAG_KEEP_PARTY_POSITION))
        fdScriptClearFlag(FLAG_JUPITER_LIGHTHOUSE_SHORTCUT_PILLAR_PLACED);
    return 0;
}

#include "shared/scene_set_arrival_flags.c"


#include "shared/palette_cycle_set_pauses_in_scripts.c"
#include "shared/palette_cycle_step.c"
#include "shared/jupiter_lighthouse_load_palettes.c"

// Unused here: no actor in these rooms rises to hover.
#include "shared/actor_raise_from_metatile.c"

#include "shared/whirlwind_carry_leader.c"
#include "shared/position_flat_distance.c"

extern Sint32 WhirlwindEndScript[];

#include "shared/whirlwind_update.c"

void scFieldEffectSpawn(Sint32                x,
                        Sint32                y,
                        Sint32                z,
                        Sint32                velocityX,
                        Sint32                velocityY,
                        Sint32                velocityZ,
                        Uint32                flags,
                        const EFFECT_OPTIONS *options);

#include "shared/whirlwind_spawn.c"
#include "shared/actor_emit_smoke.c"
#include "shared/jupiter_lighthouse_place_raised_actors.c"
#include "shared/light_sprites_draw.c"
#include "shared/light_sprites_init_channel_pieces.c"
#include "shared/light_sprites_init_path_glows.c"
#include "shared/light_sprites_init_energy_block_glow.c"
#include "shared/light_sprites_add_counted.c"

// Sets the priority the lit actors' sprites are drawn at.
void scLightSpritesSetPriority(Uint16 value)
{
    LightSpritePriority = value;
}

#include "shared/actor_set_sprite_priority.c"
// clang-format off
#include "shared/field_effect_duration_scripts.c"

#include "shared/scene_entrances_default.c"

Uint32 SceneExits[] = {
    SCENE_EXITS(JupiterLighthouseCrackedFloor),
    SCENE_EXIT(JUPITER_LIGHTHOUSE_CRACKED_FLOOR_JUPITER_LIGHTHOUSE_AERIE_SOUTHEAST,
               JupiterLighthouseAerie,
               JUPITER_LIGHTHOUSE_AERIE_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_SOUTHEAST),
    SCENE_EXIT(JUPITER_LIGHTHOUSE_CRACKED_FLOOR_JUPITER_LIGHTHOUSE_AERIE_EAST,
               JupiterLighthouseAerie,
               JUPITER_LIGHTHOUSE_AERIE_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_EAST),
    SCENE_EXIT(JUPITER_LIGHTHOUSE_CRACKED_FLOOR_JUPITER_LIGHTHOUSE_AERIE_WEST,
               JupiterLighthouseAerie,
               JUPITER_LIGHTHOUSE_AERIE_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_WEST),
    SCENE_EXIT(WAY_STATUE_HALL_UP_TO_CRACKED_TILES, JupiterLighthouseCrackedFloor,
               WAY_CRACKED_TILES_DOWN_TO_STATUE_HALL),
    SCENE_EXIT(WAY_CRACKED_TILES_DOWN_TO_STATUE_HALL, JupiterLighthouseCrackedFloor,
               WAY_STATUE_HALL_UP_TO_CRACKED_TILES),
    SCENE_EXIT(WAY_CRACKED_TILES_UP_TO_AERIE_WEST_ROOM, JupiterLighthouseCrackedFloor,
               WAY_AERIE_WEST_ROOM_DOWN_TO_CRACKED_TILES),
    SCENE_EXIT(WAY_AERIE_WEST_ROOM_DOWN_TO_CRACKED_TILES, JupiterLighthouseCrackedFloor,
               WAY_CRACKED_TILES_UP_TO_AERIE_WEST_ROOM),
    SCENE_EXIT(JUPITER_LIGHTHOUSE_CRACKED_FLOOR_JUPITER_LIGHTHOUSE_LEFT_TOWER_LOWER_SOUTH,
               JupiterLighthouseLeftTowerLower,
               JUPITER_LIGHTHOUSE_LEFT_TOWER_LOWER_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_SOUTH),
    SCENE_EXIT(JUPITER_LIGHTHOUSE_CRACKED_FLOOR_JUPITER_LIGHTHOUSE_UPPER_HALL_WEST,
               JupiterLighthouseUpperHall,
               JUPITER_LIGHTHOUSE_UPPER_HALL_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_WEST),
    SCENE_EXIT(JUPITER_LIGHTHOUSE_CRACKED_FLOOR_JUPITER_LIGHTHOUSE_UPPER_HALL_EAST,
               JupiterLighthouseUpperHall,
               JUPITER_LIGHTHOUSE_UPPER_HALL_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_EAST),
    SCENE_EXIT(WAY_STATUE_HALL_TO_LEFT_TOWER_STAIRS, JupiterLighthouseCrackedFloor,
               WAY_LEFT_TOWER_STAIRS_TO_STATUE_HALL),
    SCENE_EXIT(WAY_LEFT_TOWER_STAIRS_TO_STATUE_HALL, JupiterLighthouseCrackedFloor,
               WAY_STATUE_HALL_TO_LEFT_TOWER_STAIRS),
    SCENE_EXIT(THROUGH_CRACKED_TILE, JupiterLighthouseCrackedFloor, THROUGH_CRACKED_TILE),
    SCENE_EXIT(JUPITER_LIGHTHOUSE_CRACKED_FLOOR_TO_JUPITER_LIGHTHOUSE_LEFT_TOWER_LOWER_NORTH,
               JupiterLighthouseLeftTowerLower,
               JUPITER_LIGHTHOUSE_LEFT_TOWER_LOWER_FROM_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_NORTH),
    SCENE_EXIT(JUPITER_LIGHTHOUSE_CRACKED_FLOOR_TO_JUPITER_LIGHTHOUSE_AERIE_BEACON_A,
               JupiterLighthouseAerieBeacon,
               JUPITER_LIGHTHOUSE_AERIE_BEACON_FROM_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_A),
    SCENE_EXIT(JUPITER_LIGHTHOUSE_CRACKED_FLOOR_TO_JUPITER_LIGHTHOUSE_AERIE_BEACON_B,
               JupiterLighthouseAerieBeacon,
               JUPITER_LIGHTHOUSE_AERIE_BEACON_FROM_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_B),
    SCENE_EXITS_END,
};

ACTOR_PLACE ActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_WHITE_WINGS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        440, 0, 456, FACING_SOUTHWEST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WHITE_WINGS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        568, 0, 456, FACING_SOUTHEAST, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_WHITE_WINGS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        392, 0, 632, FACING_SOUTHWEST, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_WHITE_WINGS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        424, 0, 632, FACING_SOUTHEAST, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_YELLOW_BLOCK, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        56, 0, 600, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_MARKER, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WHITE_WINGS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        248, 0, 184, FACING_SOUTHWEST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WHITE_WINGS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        296, 0, 184, FACING_SOUTHEAST, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_WHITE_WINGS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        248, 0, 264, FACING_SOUTHWEST, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_WHITE_WINGS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        296, 0, 264, FACING_SOUTHEAST, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    {SCENE_TABLE_END},
};

CUE SceneCues[] = {
    // Once Isaac and Ivan have fallen, the stairs up lead to the beacon's floor.
    {CUE_EXIT, JUPITER_LIGHTHOUSE_CRACKED_FLOOR_JUPITER_LIGHTHOUSE_AERIE_SOUTHEAST,
     IF_FLAG_SET(FLAG_ISAAC_AND_IVAN_FELL),
     JUPITER_LIGHTHOUSE_CRACKED_FLOOR_TO_JUPITER_LIGHTHOUSE_AERIE_BEACON_A},
    {CUE_EXIT, JUPITER_LIGHTHOUSE_CRACKED_FLOOR_JUPITER_LIGHTHOUSE_AERIE_EAST,
     IF_FLAG_SET(FLAG_ISAAC_AND_IVAN_FELL),
     JUPITER_LIGHTHOUSE_CRACKED_FLOOR_TO_JUPITER_LIGHTHOUSE_AERIE_BEACON_B},
    {CUE_EXIT, JUPITER_LIGHTHOUSE_CRACKED_FLOOR_JUPITER_LIGHTHOUSE_AERIE_SOUTHEAST,
     CONDITION_ALWAYS, JUPITER_LIGHTHOUSE_CRACKED_FLOOR_JUPITER_LIGHTHOUSE_AERIE_SOUTHEAST},
    {CUE_EXIT, JUPITER_LIGHTHOUSE_CRACKED_FLOOR_JUPITER_LIGHTHOUSE_AERIE_EAST,
     CONDITION_ALWAYS, JUPITER_LIGHTHOUSE_CRACKED_FLOOR_JUPITER_LIGHTHOUSE_AERIE_EAST},
    {CUE_EXIT, JUPITER_LIGHTHOUSE_CRACKED_FLOOR_JUPITER_LIGHTHOUSE_AERIE_WEST,
     CONDITION_ALWAYS, JUPITER_LIGHTHOUSE_CRACKED_FLOOR_JUPITER_LIGHTHOUSE_AERIE_WEST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP, WAY_STATUE_HALL_UP_TO_CRACKED_TILES,
     CONDITION_ALWAYS, WAY_STATUE_HALL_UP_TO_CRACKED_TILES},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN, WAY_CRACKED_TILES_DOWN_TO_STATUE_HALL,
     CONDITION_ALWAYS, WAY_CRACKED_TILES_DOWN_TO_STATUE_HALL},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP, WAY_CRACKED_TILES_UP_TO_AERIE_WEST_ROOM,
     CONDITION_ALWAYS, WAY_CRACKED_TILES_UP_TO_AERIE_WEST_ROOM},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN, WAY_AERIE_WEST_ROOM_DOWN_TO_CRACKED_TILES,
     CONDITION_ALWAYS, WAY_AERIE_WEST_ROOM_DOWN_TO_CRACKED_TILES},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     JUPITER_LIGHTHOUSE_CRACKED_FLOOR_JUPITER_LIGHTHOUSE_LEFT_TOWER_LOWER_SOUTH,
     CONDITION_ALWAYS,
     JUPITER_LIGHTHOUSE_CRACKED_FLOOR_JUPITER_LIGHTHOUSE_LEFT_TOWER_LOWER_SOUTH},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     JUPITER_LIGHTHOUSE_CRACKED_FLOOR_JUPITER_LIGHTHOUSE_UPPER_HALL_WEST,
     CONDITION_ALWAYS, JUPITER_LIGHTHOUSE_CRACKED_FLOOR_JUPITER_LIGHTHOUSE_UPPER_HALL_WEST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     JUPITER_LIGHTHOUSE_CRACKED_FLOOR_JUPITER_LIGHTHOUSE_UPPER_HALL_EAST,
     CONDITION_ALWAYS, JUPITER_LIGHTHOUSE_CRACKED_FLOOR_JUPITER_LIGHTHOUSE_UPPER_HALL_EAST},
    {CUE_EXIT, WAY_STATUE_HALL_TO_LEFT_TOWER_STAIRS,
     CONDITION_ALWAYS, WAY_STATUE_HALL_TO_LEFT_TOWER_STAIRS},
    {CUE_EXIT, WAY_LEFT_TOWER_STAIRS_TO_STATUE_HALL,
     CONDITION_ALWAYS, WAY_LEFT_TOWER_STAIRS_TO_STATUE_HALL},
    {CUE_STEP, CUE_DOOR_BUTTON,
     FLAG_JUPITER_LIGHTHOUSE_SHORTCUT_PILLAR_PLACED, SCRIPT_REF(scJupiterLighthouseStepOnButton)},
    {CUE_STEP, CUE_OFF_DOOR_BUTTON,
     FLAG_JUPITER_LIGHTHOUSE_SHORTCUT_PILLAR_PLACED, SCRIPT_REF(scJupiterLighthouseStepOffButton)},
    {CUE_STEP, METATILE_BEHAVIOR_CRACKED_TILE,
     CONDITION_ALWAYS, SCRIPT_REF(scJupiterLighthouseStepOnCrackedTile)},
    {CUE_STEP, METATILE_BEHAVIOR_CRACKED_TILE + 1,
     CONDITION_ALWAYS, SCRIPT_REF(scJupiterLighthouseStepOnCrackedTile)},
    {CUE_STEP, METATILE_BEHAVIOR_CRACKED_TILE + 2,
     CONDITION_ALWAYS, SCRIPT_REF(scJupiterLighthouseStepOnCrackedTile)},
    {CUE_STEP, METATILE_BEHAVIOR_SINGLE_CRACKED_TILE,
     CONDITION_ALWAYS, SCRIPT_REF(scJupiterLighthouseStepOnSingleCrackedTile)},
    {CUE_STEP, METATILE_BEHAVIOR_SINGLE_CRACKED_TILE + 1,
     CONDITION_ALWAYS, SCRIPT_REF(scJupiterLighthouseStepOnSingleCrackedTile)},
    {CUE_STEP, METATILE_BEHAVIOR_SINGLE_CRACKED_TILE + 2,
     CONDITION_ALWAYS, SCRIPT_REF(scJupiterLighthouseStepOnSingleCrackedTile)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_SHORTCUT_PILLAR,
     FLAG_JUPITER_LIGHTHOUSE_SHORTCUT_PILLAR_PLACED,
     SCRIPT_REF(scJupiterLighthouseFinishMovingBlock)},
    {CUE_TABLE_END},
};

Sint32 PaletteCycleTick = -1;

Sint32 PaletteCyclePausesInScripts = 1;

Sint32 WhirlwindEndScript[] = {
    SC_ANIMATION(5),
    SC_WAIT(12),
    SC_RELEASE,
};
// clang-format on

const Sint32 *FieldEffectDurationScripts[] = {
    FieldEffectShortScript,
    FieldEffectMediumScript,
    FieldEffectLongScript,
};

#include "../field/field_effect_move.c"

#undef FLAG_DOOR_BUTTON_HELD

extern const Sint32 *FieldEffectDurationScripts[];

#define EFFECT_SET_MODE   fdActorSelectAnimation
#define EFFECT_SET_SCRIPT fdActorStartScript
#include "shared/field_effect_spawn.c"

#define METATILE_PUSH_SLOT_ENTRY slOAMAddSpriteAtDepthClamped
#include "shared/cracked_tile_mask.c"
#include "shared/cracked_tile_find.c"
#include "shared/leader_center_in_metatile.c"
#include "shared/cracked_tile_crack.c"

struct METATILE_TARGET_ENTRY;

#include "shared/cracked_tile_fall.c"
#include "../field/field_effect_advance_motion.c"

#undef METATILE_PUSH_SLOT_ENTRY

#include "shared/cracked_tile_drop_in.c"

void scCrackedTileCrack(METATILE_TARGET *state, METATILE_TARGET_ENTRY *entry);

#include "shared/cracked_tile_step.c"
#include "shared/cracked_tile_place_landing.c"
