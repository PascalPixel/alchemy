// The grey caves beneath Jupiter Lighthouse, reached by the teleporter in the
// sandy dead end of its grounds (SceneIdJupiterLighthouseBasement). The party
// arrives on the near teleporter in the west. Cyclone scatters the weeds round
// each teleporter and a patch in the lower right corner of the cave, where a
// Mad Plant hides (scJupiterLighthouseUncoverMadPlant). Hover on the purple
// tile crosses to the far teleporter in the east, whose Cyclone takes the party
// up to the ground floor inside the main gates
// (scJupiterLighthouseTeleportToGroundFloor), and the near one back up to the
// grounds. Its side room (SceneIdJupiterLighthouseBasementPsynergyStone) holds
// a Psynergy Stone, and sixteen sparks rise and sway out of the dark in its
// middle.

// This file declares fdMapGridGetMetatileBehavior its own way, below.
#define OWN_fdMapGridGetMetatileBehavior

#include "field/field_engine.h"
#include "game/game.h"
#include "field/field_effect.h"
#include "macros.h"
#include "field/script_inline.h"
#include "scene/scene.h"
#include "scene/jupiter_lighthouse_aerie.h"
#include "field/call.h"
#include "field/actor_script.h"
#include "scene/lighthouse_palettes.h"

// The side room's sparks, which take turns at the particle sprite sheet's two
// swells.
#define JUPITER_LIGHTHOUSE_BASEMENT_SPARK_COUNT 16

// The metatiles Cyclone acts on in the teleporters' cave: the weeds round the
// near teleporter, the five of the Mad Plant's patch that hide nothing, the
// weeds round the far teleporter, the two teleporters (metatiles (5, 26) and
// (46, 32)) and the Mad Plant's own, metatile (26, 30).
enum
{
    METATILE_NEAR_WEEDS = 30,
    METATILE_MAD_PLANT_WEEDS,
    METATILE_FAR_WEEDS,
    METATILE_NEAR_TELEPORTER,
    METATILE_FAR_TELEPORTER,
    METATILE_MAD_PLANT = 38
};

// The passage between the teleporters' cave's west half and its east half, both
// ways: a way's exit, the metatile that takes it and the entrance at its mouth
// share its number, so the way back is the entrance the exit leads to. The west
// half's mouth is entrance 2, (536, 168), at the east end of its northern
// tunnel; the east half's is entrance 3, (664, 280), at its west edge.
enum
{
    WAY_WEST_HALF_TO_EAST_HALF = 2,
    WAY_EAST_HALF_TO_WEST_HALF
};

struct EFFECT_OPTIONS;

void                         scFieldEffectSpawn(Sint32                x,
                                                Sint32                y,
                                                Sint32                z,
                                                Sint32                velocityX,
                                                Sint32                velocityY,
                                                Sint32                velocityZ,
                                                Uint32                flags,
                                                const EFFECT_OPTIONS *options);

// The state of the code every Jupiter Lighthouse room's overlay keeps its own
// copy of: a whirlwind's ride (shared/whirlwind_*.c), the palette cycle
// (shared/palette_cycle_step.c), the lit actors' sprites
// (shared/light_sprites_*.c) and the cracked tiles (shared/cracked_tile_*.c).
// These caves have no whirlwind, lit actor or cracked tile, but their copies of
// that code keep their state here all the same.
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
METATILE_TARGET CrackedTiles BSS_DATA;
// Sets a map metatile's ground height (fdMapGridSetMetatileHeight, through the
// overlay's import).
void                         syImportMapGridSetMetatileHeight(Sint32 x,
                                                              Sint32 z,
                                                              Sint32 layer,
                                                              Sint32 height);

void                         scLeaderCenterInMetatile(void);

void                         scJupiterLighthouseScatterMadPlantWeeds(void);

void                         scJupiterLighthouseScatterFarWeeds(void);

void                         scJupiterLighthouseTeleportToEntrance(void);

extern Uint32                FieldEffectShortScript[];
extern Uint32                FieldEffectMediumScript[];
extern Uint32                FieldEffectLongScript[];

// These rooms read the metatile behavior back as a whole Sint32; the field
// defines it returning a Uint8.
Sint32 fdMapGridGetMetatileBehavior(Sint32 x, Sint32 z, Sint32 layer);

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
    return ActorPlacements;
}

extern CUE JupiterLighthouseBasementCues[];
extern CUE JupiterLighthouseBasementPsynergyStoneCues[];

// Cyclone cast in the weeds round the near teleporter in the west of the cave,
// the one up to the grounds, scatters those within two metatiles of Felix.
void       scJupiterLighthouseScatterNearWeeds(void)
{
    scFieldTileCopiesCopyTouchedMetatiles(69, 0, 4, 4, 67, 24, 1);
}

// Cyclone cast in the patch of weeds in the lower right corner of the cave
// (metatiles (25, 28) to (28, 29)) scatters those within two metatiles of
// Felix; only from the patch's middle, metatile (26, 30), does it uncover the
// Mad Plant.
void scJupiterLighthouseScatterMadPlantWeeds(void)
{
    scFieldTileCopiesCopyTouchedMetatiles(64, 0, 4, 3, 89, 28, 1);
}

// Cyclone cast standing on metatile (26, 30), in the middle of the weeds in the
// cave's lower right corner, scatters them, and until it is beaten a Mad Plant
// leaps out at Felix and a battle with it begins, one the party cannot run
// from.
void scJupiterLighthouseUncoverMadPlant(void)
{
    scFieldTileCopiesCopyTouchedMetatiles(64, 0, 4, 3, 89, 28, 1);
    if (!fdScriptGetFlag(FLAG_MAD_PLANT(3)))
    {
        scFieldMadPlantLeapAtLeader(SPRITE_MAD_PLANT, 424, 488);
        // Its flag is set once the battle is won, and the weeds hide nothing
        // after.
        MainRoutineStateWork.pendingDjinni = IF_FLAG_SET(FLAG_MAD_PLANT(3));
        SET_BATTLE_TYPE(BATTLE_TYPE_NO_ESCAPE);
        fdRequestBattleFromEncounterTable(ENCOUNTER_ZONE_MAD_PLANTS, 3);
    }
}

// Cyclone cast in the weeds round the far teleporter in the east of the cave,
// the one up to the ground floor, scatters those within two metatiles of Felix.
void scJupiterLighthouseScatterFarWeeds(void)
{
    scFieldTileCopiesCopyTouchedMetatiles(69, 1, 4, 3, 108, 31, 1);
}

// Cyclone on the near teleporter, metatile (5, 26), lifts the party back up to
// the grounds before the lighthouse.
void scJupiterLighthouseTeleportToEntrance(void)
{
    syImportScriptSetExitRequest(
        JUPITER_LIGHTHOUSE_BASEMENT_TO_JUPITER_LIGHTHOUSE_ENTRANCE);
}

// Cyclone on the far teleporter, metatile (46, 32), lifts the party up into the
// lighthouse's ground floor, inside its gates.
void scJupiterLighthouseTeleportToGroundFloor(void)
{
    syImportScriptSetExitRequest(
        JUPITER_LIGHTHOUSE_BASEMENT_TO_JUPITER_LIGHTHOUSE_GROUND_FLOOR);
}

const CUE *scGetCues(void)
{
    if (MainRoutineStateWork.next
        == (Sint32)&SceneIdJupiterLighthouseBasementPsynergyStone)
        return JupiterLighthouseBasementPsynergyStoneCues;
    return JupiterLighthouseBasementCues;
}

// Starts a spark's life again, 32 pixels below the floor at a random point 8 to
// 40 pixels from the middle of the dark (one time in 256 it starts from where
// it is), swelling slowly or quickly as its lifetime is long or short.
void scJupiterLighthouseRestartSpark(ACTOR *actor)
{
    if (syRandom() & 0xff)
    {
        FIXED  pos[3];
        Sint32 radius;
        Sint32 angle;

        SET_VECTOR(pos, toFIXED(200), toFIXED(-32), toFIXED(164));
        radius = syRandom();
        angle  = syRandom();
        scFieldVectorAddPolarOffsetFX((radius << 5) + toFIXED(8), angle, pos);
        SET_ACTOR_POSITION(actor, pos[0], pos[1], pos[2]);
    }
    actor->moteTicksLeft = actor->moteLifetime;
    if (actor->moteLifetime == PARTICLE_SLOW_LIFETIME)
        fdActorSelectAnimation(actor, ANIM_PARTICLE_SLOW_SWELL);
    else
        fdActorSelectAnimation(actor, ANIM_PARTICLE_QUICK_SWELL);
}

// A spark's update: it stands still, and the room's tile animations with it,
// while Psynergy or a menu is up; otherwise it waits out its starting delay,
// then rises, swaying east and west, until its life starts again.
void scJupiterLighthouseUpdateSpark(ACTOR *actor)
{
    FIELD_STATE *state = RamHeapSlots->fieldState;

    if (state->psynergy != 0 || state->fieldMenu != 0 || state->pauseMenu != 0
        || state->item != 0)
    {
        fdActorSetAnimationSpeed(actor, 0);
        fdTilesetAnimationSuspendAll();
        return;
    }
    fdActorSetAnimationSpeed(actor, ANIM_STEP_NORMAL);
    fdTilesetAnimationResumeAll();
    if (actor->sceneByte != 0)
    {
        if ((TickCount & 7) == 0)
            actor->sceneByte--;
        return;
    }
    if (actor->moteTicksLeft == 0)
        scJupiterLighthouseRestartSpark(actor);
    actor->moteTicksLeft--;
    actor->x.fixed += syCos((FIXEDtoINT_FOUR_TIMES(actor->z.fixed)
                             + FIXEDtoINT_TWICE(actor->y.fixed))
                            * (TRIG_TURN / 256))
                    / 2;
    actor->y.fixed += actor->speedLimit;
}

// Places the side room's sixteen sparks, each starting 64 ticks after the one
// before and rising a sixteenth of a pixel a tick faster; every second one
// swells slowly.
void scJupiterLighthouseSpawnSparks(void)
{
    Sint32 i;
    ACTOR *actor;

    for (i = 0; i != JUPITER_LIGHTHOUSE_BASEMENT_SPARK_COUNT; i++)
    {
        actor                = scFieldActorCreate(SPRITE_PARTICLE, 0, 0, 0);
        actor->motionFlags   = 0;
        actor->priorityFlags = 0;
        actor->speedLimit    = i * (toFIXED(1) / 16) + toFIXED(1) / 2;
        actor->acceleration  = i * (toFIXED(1) / 16) + toFIXED(1) / 2;
        actor->update        = (OBJECT_UPDATE)scJupiterLighthouseUpdateSpark;
        actor->sceneByte     = i << 3;
        fdActorSetSpriteFlags(actor, 0);
        scFieldActorSetSpriteColor(actor, SPRITE_COLOR_RBG);
        ((FIELD_SPR *)actor->sprite)->priority = 1;
        fdActorSetBlendMode(actor, OBJ_MODE_SEMI_TRANSPARENT);
        if (i & 1)
        {
            actor->moteLifetime  = PARTICLE_SLOW_LIFETIME;
            actor->moteTicksLeft = 0;
        }
        else
        {
            actor->moteLifetime  = PARTICLE_QUICK_LIFETIME;
            actor->moteTicksLeft = 0;
        }
    }
}

// Sets up the basement room being entered: the teleporters' palettes, cycling
// whether or not the lighthouse is lit, and the whirlwind Felix spins down in
// when the party arrives by teleporter, or the Psynergy Stone room's blended
// sparks. Returns 0.
Sint32 scInit(void)
{
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
    if (MainRoutineStateWork.next == (Sint32)&SceneIdJupiterLighthouseBasement)
    {
        scJupiterLighthouseLoadPalettes(LIGHTHOUSE_PALETTES_LIT);
        if (!fdScriptGetFlag(FLAG_KEEP_PARTY_POSITION)
            && MainRoutineStateWork.entrance
                   == JUPITER_LIGHTHOUSE_BASEMENT_FROM_JUPITER_LIGHTHOUSE_ENTRANCE)
            fdActorDescendInWhirlwind(MainRoutineStateWork.leaderActorId);
        if (!fdScriptGetFlag(FLAG_KEEP_PARTY_POSITION)
            && MainRoutineStateWork.entrance
                   == JUPITER_LIGHTHOUSE_BASEMENT_FROM_JUPITER_LIGHTHOUSE_GROUND_FLOOR)
            fdActorDescendInWhirlwind(MainRoutineStateWork.leaderActorId);
    }
    if (MainRoutineStateWork.next
        == (Sint32)&SceneIdJupiterLighthouseBasementPsynergyStone)
    {
        REG_BLDALPHA = BLEND_ALPHA(8, 16);
        REG_BLDCNT   = BLDCNT_TGT1_OBJ | BLDCNT_TGT2_ALL;
        scJupiterLighthouseSpawnSparks();
    }
    return 0;
}

// Sets the scene's arrival flags before the map is built. Returns 0.
Sint32 scPrepareMap(void)
{
    scSetArrivalFlags(0);
    return 0;
}

#include "shared/scene_set_arrival_flags.c"

extern Sint32 PaletteCyclePausesInScripts;

#include "shared/palette_cycle_set_pauses_in_scripts.c"

extern Sint32      PaletteCycleTick;

// Sets how many ticks the palette cycle has run, which picks the place its
// colours stand at (fdPaletteCycleStep); 0 starts it from the first.
static inline void scPaletteCycleSetTick(Sint32 value)
{
    PaletteCycleTick = value;
}

#include "shared/palette_cycle_step.c"
#include "shared/jupiter_lighthouse_load_palettes.c"

// Lifts an actor 32 pixels over its ground as a platform others may stand on,
// and raises the map metatile under it six height steps to match.
void scActorRaiseFromMetatile(Sint32 id)
{
    ACTOR *actor;
    Sint32 height;

    actor                 = fdActorGet(id);
    actor->motionFlags    = ACTOR_FLOATS;
    height                = actor->groundHeight;
    actor->bounce         = 0;
    actor->y.fixed        = height + toFIXED(32);
    actor->priorityFlags |= ACTOR_PRIORITY_PLATFORM;
    height =
        fdMapGetTerrainHeight(actor->layer, actor->x.fixed, actor->z.fixed);
    syImportMapGridSetMetatileHeight(
        actor->x.fixed, actor->z.fixed, 0, METATILE_HEIGHT_STEPS(height) + 6);
    fdMapGridSetMetatileAttributesAt(
        actor->x.fixed, actor->z.fixed, 0, MAP_METATILE_JUMP);
}

#include "shared/whirlwind_carry_leader_lower.c"
#include "shared/position_flat_distance.c"

extern Sint32 WhirlwindEndScript[];

#include "shared/whirlwind_update_lower.c"
#include "shared/whirlwind_spawn.c"
#include "shared/actor_emit_smoke.c"
#include "shared/jupiter_lighthouse_place_raised_actors.c"
#include "shared/light_sprites_draw.c"
#include "shared/light_sprites_init_channel_pieces.c"
#include "shared/light_sprites_init_path_glows.c"
#include "shared/light_sprites_init_energy_block_glow.c"
#include "shared/light_sprites_add.c"

// Sets the priority the lit actors' sprites are drawn at; -1 takes each one's
// own.
void scLightSpritesSetPriority(Sint32 value)
{
    LightSpritePriority = value;
}

#include "shared/actor_set_sprite_priority.c"
#include "../field/field_effect_move.c"

extern const Sint32 *FieldEffectDurationScripts[];

#define EFFECT_SET_MODE   fdActorSelectAnimation
#define EFFECT_SET_SCRIPT fdActorStartScript
#include "shared/field_effect_spawn.c"

#define METATILE_PUSH_SLOT_ENTRY syOAMAddSpriteAtDepthClamped
#include "shared/cracked_tile_mask.c"
#include "shared/cracked_tile_find.c"
#include "shared/leader_center_in_metatile.c"
#include "shared/cracked_tile_crack.c"

struct METATILE_TARGET_ENTRY;

#include "shared/cracked_tile_fall.c"
#include "../field/field_effect_advance_motion.c"

#undef METATILE_PUSH_SLOT_ENTRY
#include "shared/cracked_tile_drop_in.c"

void scCrackedTileCrack();
void scCrackedTileFall();

#include "shared/cracked_tile_step.c"
#include "shared/cracked_tile_place_landing.c"
// clang-format off
#include "shared/field_effect_duration_scripts.c"

#include "shared/scene_entrances_default.c"

Uint32 SceneExits[] = {
    SCENE_EXITS(JupiterLighthouseBasement),
    SCENE_EXIT(JUPITER_LIGHTHOUSE_BASEMENT_TO_JUPITER_LIGHTHOUSE_BASEMENT_PSYNERGY_STONE,
               JupiterLighthouseBasementPsynergyStone,
               JUPITER_LIGHTHOUSE_BASEMENT_PSYNERGY_STONE_FROM_JUPITER_LIGHTHOUSE_BASEMENT),
    SCENE_EXIT(WAY_WEST_HALF_TO_EAST_HALF, JupiterLighthouseBasement, WAY_EAST_HALF_TO_WEST_HALF),
    SCENE_EXIT(WAY_EAST_HALF_TO_WEST_HALF, JupiterLighthouseBasement, WAY_WEST_HALF_TO_EAST_HALF),
    SCENE_EXIT(JUPITER_LIGHTHOUSE_BASEMENT_TO_JUPITER_LIGHTHOUSE_ENTRANCE,
               JupiterLighthouseEntrance,
               JUPITER_LIGHTHOUSE_ENTRANCE_FROM_JUPITER_LIGHTHOUSE_BASEMENT),
    SCENE_EXIT(JUPITER_LIGHTHOUSE_BASEMENT_TO_JUPITER_LIGHTHOUSE_GROUND_FLOOR,
               JupiterLighthouseGroundFloor,
               JUPITER_LIGHTHOUSE_GROUND_FLOOR_FROM_JUPITER_LIGHTHOUSE_BASEMENT),
    SCENE_EXITS(JupiterLighthouseBasementPsynergyStone),
    SCENE_EXIT(JUPITER_LIGHTHOUSE_BASEMENT_PSYNERGY_STONE_TO_JUPITER_LIGHTHOUSE_BASEMENT,
               JupiterLighthouseBasement,
               JUPITER_LIGHTHOUSE_BASEMENT_FROM_JUPITER_LIGHTHOUSE_BASEMENT_PSYNERGY_STONE),
    SCENE_EXITS_END,
};

ACTOR_PLACE ActorPlacements[] = {
    {SCENE_TABLE_END},
};

CUE JupiterLighthouseBasementCues[] = {
    {CUE_EXIT, JUPITER_LIGHTHOUSE_BASEMENT_TO_JUPITER_LIGHTHOUSE_BASEMENT_PSYNERGY_STONE,
     CONDITION_ALWAYS, JUPITER_LIGHTHOUSE_BASEMENT_TO_JUPITER_LIGHTHOUSE_BASEMENT_PSYNERGY_STONE},
    {CUE_EXIT, WAY_WEST_HALF_TO_EAST_HALF, CONDITION_ALWAYS, WAY_WEST_HALF_TO_EAST_HALF},
    {CUE_EXIT, WAY_EAST_HALF_TO_WEST_HALF, CONDITION_ALWAYS, WAY_EAST_HALF_TO_WEST_HALF},
    {CUE_EXIT, JUPITER_LIGHTHOUSE_BASEMENT_TO_JUPITER_LIGHTHOUSE_ENTRANCE, CONDITION_ALWAYS,
     JUPITER_LIGHTHOUSE_BASEMENT_TO_JUPITER_LIGHTHOUSE_ENTRANCE},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_CYCLONE, PSYNERGY_PHASE_ACTS), METATILE_NEAR_WEEDS,
     CONDITION_ALWAYS, SCRIPT_REF(scJupiterLighthouseScatterNearWeeds)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_CYCLONE, PSYNERGY_PHASE_ACTS), METATILE_MAD_PLANT_WEEDS,
     CONDITION_ALWAYS, SCRIPT_REF(scJupiterLighthouseScatterMadPlantWeeds)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_CYCLONE, PSYNERGY_PHASE_ACTS), METATILE_FAR_WEEDS,
     CONDITION_ALWAYS, SCRIPT_REF(scJupiterLighthouseScatterFarWeeds)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_CYCLONE, PSYNERGY_PHASE_ACTS), METATILE_NEAR_TELEPORTER,
     CONDITION_ALWAYS, SCRIPT_REF(scJupiterLighthouseTeleportToEntrance)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_CYCLONE, PSYNERGY_PHASE_ACTS), METATILE_FAR_TELEPORTER,
     CONDITION_ALWAYS, SCRIPT_REF(scJupiterLighthouseTeleportToGroundFloor)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_CYCLONE, PSYNERGY_PHASE_ACTS), METATILE_MAD_PLANT,
     CONDITION_ALWAYS, SCRIPT_REF(scJupiterLighthouseUncoverMadPlant)},
    {CUE_TABLE_END},
};

CUE JupiterLighthouseBasementPsynergyStoneCues[] = {
    {CUE_EXIT, JUPITER_LIGHTHOUSE_BASEMENT_PSYNERGY_STONE_TO_JUPITER_LIGHTHOUSE_BASEMENT,
     CONDITION_ALWAYS, JUPITER_LIGHTHOUSE_BASEMENT_PSYNERGY_STONE_TO_JUPITER_LIGHTHOUSE_BASEMENT},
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
