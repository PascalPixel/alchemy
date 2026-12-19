// Jupiter Lighthouse's aerie, the open top of the tower between its two archer
// statues, with the lid over the well guarded by two angels. A block Move
// pushes into the gap at the end of each archer's path lights the path
// (scJupiterLighthousePlacePathBlock), the archer shoots a golden trident at
// its angel (scJupiterLighthouseStartBeam), and the angel rises and tilts the
// lid (scJupiterLighthouseRaiseAngels); with both, the lid is lifted off the
// well (FLAG_JUPITER_LIGHTHOUSE_LID_LIFTED).

#include "fixes.h"
#if !FIX_FUNCTION_SIGNATURES
// This unit declares its own form of fdMapGridGetMetatileBehavior, below.
#    define OWN_fdMapGridGetMetatileBehavior
#endif

#include "field/field_engine.h"
#include "flags.h"
#include "field/field_effect.h"
#include "macros.h"
#include "field/script_inline.h"
#include "scene/jupiter_lighthouse_aerie.h"
#include "scene/exits/jupiter_lighthouse.h"
#include "scene/scene_effects.h"
#include "field/actor_script.h"
#include "scene/lighthouse_palettes.h"
#include "shop/shop.h"

// A spark of the aerie's beam: where it is, how fast it drifts up and its age
// in ticks.
typedef struct BEAM_SPARK
{
    Sint32 pos[3];
    Sint32 unusedBeforeDrift; // no code names it
    Sint32 drift;             // taken off its height each tick
    Sint32 unusedAfterDrift;  // no code names it
    Uint32 age;
} BEAM_SPARK;

// The placed actors between the archers and the lid (ACTOR_RIGHT_ARCHER and
// ACTOR_LID, scene/jupiter_lighthouse_aerie.h).
typedef enum JUPITER_LIGHTHOUSE_AERIE_ACTOR_ID
{
    ACTOR_LEFT_PATH_BLOCK = ACTOR_RIGHT_ARCHER + 1, // The blocks Move pushes
                                                    // into the gaps at the ends
                                                    // of the archers' paths.
    ACTOR_RIGHT_PATH_BLOCK,
    ACTOR_WEST_CHAIN,                               // The chains hanging down
                                                    // the wall below the well
                                                    // (fdHangingVinePlace).
    ACTOR_EAST_CHAIN,
    // The six platforms floating over the shafts either side of the well, west
    // to east.
    ACTOR_FLOATING_PLATFORM_A,
    ACTOR_FLOATING_PLATFORM_B,
    ACTOR_FLOATING_PLATFORM_C,
    ACTOR_FLOATING_PLATFORM_D,
    ACTOR_FLOATING_PLATFORM_E,
    ACTOR_FLOATING_PLATFORM_F
} JUPITER_LIGHTHOUSE_AERIE_ACTOR_ID;

// What scJupiterLighthouseRaiseAngels raises: one angel, or the second of the
// two and then the lid with both angels.
typedef enum ANGEL_RISE
{
    RISE_LEFT_ANGEL,
    RISE_RIGHT_ANGEL,
    RISE_LEFT_ANGEL_AND_LID,
    RISE_RIGHT_ANGEL_AND_LID
} ANGEL_RISE;

// The archer an archer's beam comes from (scJupiterLighthouseStartBeam).
typedef enum BEAM_SIDE
{
    BEAM_LEFT,
    BEAM_RIGHT
} BEAM_SIDE;

// The path blocks' glows, pictures of FieldPathGlowTiles: the lit channel of
// the path piece each block carries, from east round to south on the left block
// and from west round to south on the right.
enum
{
    GLOW_PATH_EAST_SOUTH = 3,
    GLOW_PATH_WEST_SOUTH = 5
};

// The metatiles of the gaps at the ends of the archers' paths, which a path
// block fills.
#define LEFT_GAP_METATILE_X      6
#define RIGHT_GAP_METATILE_X     57
#define GAP_METATILE_Z           12

// A path block's metatile heights, in 8-pixel steps: the ledge it stands on,
// and its top, 16 pixels higher, which keeps the leader from walking through
// it.
#define LEDGE_HEIGHT             (32 / 8)
#define PATH_BLOCK_TOP_HEIGHT    (48 / 8)
// The ticks a path block set down in its gap is given to land.
#define PATH_BLOCK_LANDING_TICKS 30

// A path block dropped into its gap: the gap's metatiles become the path's, in
// their pictures and as floor Felix can walk on.
#define scJupiterLighthouseFillLeftGap()                                       \
    (fdMapGridCopyMetatilesLayered(66, 39, 1, 1, 70, 10),                      \
     fdMapGridCopyMetatilesLayered(5, 75, 1, 1, 6, 75),                        \
     fdMapGridCopyMetatileAttributes(5, 12, 1, 1, 6, 12))
#define scJupiterLighthouseFillRightGap()                                      \
    (fdMapGridCopyMetatilesLayered(68, 39, 1, 1, 121, 10),                     \
     fdMapGridCopyMetatilesLayered(58, 75, 1, 1, 57, 75),                      \
     fdMapGridCopyMetatileAttributes(58, 12, 1, 1, 57, 12))
// The path to an archer lit, once its gap is filled.
#define scJupiterLighthouseLightLeftPath()                                     \
    fdMapGridCopyMetatilesLayered(70, 39, 1, 1, 71, 10)
#define scJupiterLighthouseLightRightPath()                                    \
    fdMapGridCopyMetatilesLayered(72, 39, 1, 1, 120, 10)

extern Sint32      PaletteCycleTick;

// Sets the palette cycle's tick (PaletteCycleTick).
static inline void scPaletteCycleSetTick(Sint32 value)
{
    PaletteCycleTick = value;
}

extern Sint32                PaletteCyclePausesInScripts;
Sint32 WhirlwindRiding       BSS_DATA;
// A copy of the room's cycling palette, BG palette CYCLE_PALETTE, which the
// cycle takes its colours from (scJupiterLighthouseLoadPalettes).
Uint16                       PaletteCycleColors[16] BSS_DATA;
// Palette 13's first two colours; it is copied whole, with the unlit colours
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

struct EFFECT_OPTIONS;
struct EFFECT_SPR;
struct LIGHT_OAM;

void scLightSpritesSetPriority(Sint32 value);

void scJupiterLighthouseStartBeamFlicker(ACTOR *actor);
void scJupiterLighthouseStopBeamFlicker(ACTOR *actor);

void scJupiterLighthouseStartBeam(Sint32 archerId, Sint32 angelId, Sint32 side);
void scLightSpritesInitPathGlows(void);
void scLightSpritesAdd(Sint32 id, Sint32 value);

void scFieldEffectSpawn(Sint32                x,
                        Sint32                y,
                        Sint32                z,
                        Sint32                velocityX,
                        Sint32                velocityY,
                        Sint32                velocityZ,
                        Uint32                flags,
                        const EFFECT_OPTIONS *options);

void scJupiterLighthouseUpdateBeam(void);

extern Uint32 FieldEffectMediumScript[];
extern Uint32 FieldEffectLongScript[];

struct METATILE_TARGET;
struct METATILE_TARGET_ENTRY;

void scJupiterLighthousePlaceRaisedActors(void);

void scLeaderCenterInMetatile(void);

void scCrackedTileCrack(METATILE_TARGET *state, METATILE_TARGET_ENTRY *entry);

void scCrackedTileFall(METATILE_TARGET *state, METATILE_TARGET_ENTRY *entry);

void scCrackedTileDropIn(void);

struct BEAM_SPARK;
struct FIELD_EFFECT;

// Draws an effect sprite (fdEffectSpriteDraw, through the overlay's import).
void                  slImportEffectSpriteDraw(EFFECT_SPR *sprite);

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

// A shot angel rises and tilts the lid away from its side; the second of the
// two then lifts both angels and the lid off the well, to the puzzle's jingle.
void scJupiterLighthouseRaiseAngels(Sint32 mode)
{
    ACTOR     *left   = fdActorGet(ACTOR_LEFT_ANGEL);
    ACTOR     *right  = fdActorGet(ACTOR_RIGHT_ANGEL);
    ACTOR     *lid    = fdActorGet(ACTOR_LID);
    FIELD_SPR *sprite = lid->sprite;
    Sint32     i;

    scFieldActorSetPosAndResetMotion(
        lid, lid->x.fixed, lid->y.fixed, lid->z.fixed);
    if (mode == RISE_LEFT_ANGEL || mode == RISE_LEFT_ANGEL_AND_LID)
    {
        fdScriptPlaySound(SE_RISE_WITH_SPARKS_HIGH);
        for (i = 0; i < ANGEL_RISE_TICKS; i++)
        {
            left->y.fixed    += toFIXED(1) / 10;
            lid->y.fixed     += toFIXED(3) / 100;
            lid->x.fixed     -= toFIXED(1) / 25;
            sprite->rotation += TRIG_TURN / 32 / ANGEL_RISE_TICKS;
            slSynch(1);
        }
    }
    else
    {
        fdScriptPlaySound(SE_RISE_WITH_SPARKS_HIGH);
        for (i = 0; i < ANGEL_RISE_TICKS; i++)
        {
            right->y.fixed   += toFIXED(1) / 10;
            lid->y.fixed     += toFIXED(3) / 100;
            lid->x.fixed     += toFIXED(1) / 25;
            sprite->rotation -= TRIG_TURN / 32 / ANGEL_RISE_TICKS;
            slSynch(1);
        }
    }
    if (mode != RISE_LEFT_ANGEL_AND_LID && mode != RISE_RIGHT_ANGEL_AND_LID)
        return;
    scFieldScriptWait(30);
    scJupiterLighthouseStartBeamFlicker(left);
    scJupiterLighthouseStartBeamFlicker(right);
    fdScriptPlaySound(SE_JUPITER_LIGHTHOUSE_BEAMS);
    for (i = 0; i < LID_LIFT_TICKS; i++)
    {
        fdActorGet(ACTOR_LEFT_ANGEL)->y.fixed  += toFIXED(1) / 10;
        fdActorGet(ACTOR_RIGHT_ANGEL)->y.fixed += toFIXED(1) / 10;
        lid->y.fixed                           += toFIXED(1) / 10;
        slSynch(1);
    }
    fdScriptPlaySound(SOUND_FADE_OUT_ACTION_SE);
    scFieldScriptWait(40);
    fdScriptPlaySound(MUS_PUZZLE_SOLVED);
    scFieldScriptWait(10);
    mnSoundWaitForJingle();
    left->motionFlags  = ACTOR_FLOATS;
    right->motionFlags = ACTOR_FLOATS;
    lid->motionFlags   = ACTOR_FLOATS;
}

// The left archer shoots its beam at the left angel, which rises; the second
// angel of the two lifts the lid off.
void scJupiterLighthouseShootAtLeftAngel(void)
{
    fdScriptSetFlag(FLAG_JUPITER_LIGHTHOUSE_LEFT_ANGEL_SHOT);
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    fdActorSetAnimation(MainRoutineStateWork.leaderActorId, ANIM_STAND);
    fdActorFaceDirection(MainRoutineStateWork.leaderActorId, FACING_EAST, 0);
    scJupiterLighthouseStartBeam(
        ACTOR_LEFT_ARCHER, ACTOR_LEFT_ANGEL, BEAM_LEFT);
    scFieldScriptWait(40);
    if (fdScriptGetFlag(FLAG_JUPITER_LIGHTHOUSE_RIGHT_ANGEL_SHOT) == 0)
    {
        scJupiterLighthouseRaiseAngels(RISE_LEFT_ANGEL);
        scFieldScriptWait(40);
    }
    else
    {
        scJupiterLighthouseRaiseAngels(RISE_LEFT_ANGEL_AND_LID);
    }
    scScriptCameraFollowActor(MainRoutineStateWork.leaderActorId, 1);
    scFieldScriptWait(40);
    scJupiterLighthouseStopBeamFlicker(fdActorGet(ACTOR_LEFT_ANGEL));
    scJupiterLighthouseStopBeamFlicker(fdActorGet(ACTOR_RIGHT_ANGEL));
    scJupiterLighthouseStopBeamFlicker(fdActorGet(ACTOR_LEFT_ARCHER));
    scJupiterLighthouseStopBeamFlicker(fdActorGet(ACTOR_RIGHT_ARCHER));
    fdCameraWaitForArrival();
    fdScriptEnd();
}

// The right archer shoots its beam at the right angel, which rises; the second
// angel of the two lifts the lid off.
void scJupiterLighthouseShootAtRightAngel(void)
{
    fdScriptSetFlag(FLAG_JUPITER_LIGHTHOUSE_RIGHT_ANGEL_SHOT);
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    fdActorSetAnimation(MainRoutineStateWork.leaderActorId, ANIM_STAND);
    fdActorFaceDirection(MainRoutineStateWork.leaderActorId, FACING_WEST, 0);
    scJupiterLighthouseStartBeam(
        ACTOR_RIGHT_ARCHER, ACTOR_RIGHT_ANGEL, BEAM_RIGHT);
    scFieldScriptWait(40);
    if (fdScriptGetFlag(FLAG_JUPITER_LIGHTHOUSE_LEFT_ANGEL_SHOT) == 0)
    {
        scJupiterLighthouseRaiseAngels(RISE_RIGHT_ANGEL);
        scFieldScriptWait(40);
    }
    else
    {
        scJupiterLighthouseRaiseAngels(RISE_RIGHT_ANGEL_AND_LID);
    }
    scScriptCameraFollowActor(MainRoutineStateWork.leaderActorId, 1);
    scFieldScriptWait(40);
    scJupiterLighthouseStopBeamFlicker(fdActorGet(ACTOR_LEFT_ANGEL));
    scJupiterLighthouseStopBeamFlicker(fdActorGet(ACTOR_RIGHT_ANGEL));
    scJupiterLighthouseStopBeamFlicker(fdActorGet(ACTOR_LEFT_ARCHER));
    scJupiterLighthouseStopBeamFlicker(fdActorGet(ACTOR_RIGHT_ARCHER));
    fdCameraWaitForArrival();
    fdScriptEnd();
}

// Move (or a push) takes hold of the block on the ledge by an archer statue:
// the metatile it leaves drops back to the ledge's height.
void scJupiterLighthouseLiftPathBlock(Sint32 unused, Sint32 actorId)
{
    ACTOR *actor = fdActorGet(actorId);

    fdMapGridSetMetatileHeight(actor->x.fixed, actor->z.fixed, 0, LEDGE_HEIGHT);
}

// Move sets down the block on the ledge by the archer statue at the west or
// east end of the aerie. Pushed into the gap at the end of the archer's path
// (metatile (6, 12) in the west, (57, 12) in the east), it drops in with a
// heavy thud, the path lights up, and the archer shoots at the angel on its
// side of the well, which rises and lifts its half of the lid; once both angels
// have risen the lid is off the well. Set down anywhere else, the block stands
// in Felix's way.
void scJupiterLighthousePlacePathBlock(Sint32 unused, Sint32 id)
{
    ACTOR *actor = fdActorGet(id);
    Sint32 i;

    if (id == ACTOR_LEFT_PATH_BLOCK)
    {
        if (FIELD_METATILE(actor->x.fixed) == LEFT_GAP_METATILE_X
            && FIELD_METATILE(actor->z.fixed) == GAP_METATILE_Z)
        {
            fdScriptSetFlag(FLAG_JUPITER_LIGHTHOUSE_LEFT_ANGEL_SHOT);
            actor->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
            slSynch(2);
            i = 0;
            if (actor->y.fixed > actor->groundHeight || actor->velocityY != 0)
            {
                do
                {
                    slSynch(1);
                    i++;
                    if (i > PATH_BLOCK_LANDING_TICKS - 1)
                        break;
                } while (actor->y.fixed > actor->groundHeight
                         || actor->velocityY != 0);
            }
            actor->motionFlags = 0;
            scFieldActorStop(MainRoutineStateWork.leaderActorId);
            fdActorSetPos(id, 0, 0);
            fdScriptPlaySound(SE_HEAVY_IMPACT);
            scJupiterLighthouseFillLeftGap();
            scFieldScriptWait(30);
            fdScriptPlaySound(SE_MAP_TRANSITION);
            scJupiterLighthouseLightLeftPath();
            scFieldScriptWait(20);
            scJupiterLighthouseShootAtLeftAngel();
        }
        else
        {
            fdMapGridSetMetatileHeight(
                actor->x.fixed, actor->z.fixed, 0, PATH_BLOCK_TOP_HEIGHT);
        }
    }
    if (id == ACTOR_RIGHT_PATH_BLOCK)
    {
        if (FIELD_METATILE(actor->x.fixed) == RIGHT_GAP_METATILE_X
            && FIELD_METATILE(actor->z.fixed) == GAP_METATILE_Z)
        {
            fdScriptSetFlag(FLAG_JUPITER_LIGHTHOUSE_RIGHT_ANGEL_SHOT);
            actor->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
            slSynch(2);
            i = 0;
            if (actor->y.fixed > actor->groundHeight || actor->velocityY != 0)
            {
                do
                {
                    slSynch(1);
                    i++;
                    if (i > PATH_BLOCK_LANDING_TICKS - 1)
                        break;
                } while (actor->y.fixed > actor->groundHeight
                         || actor->velocityY != 0);
            }
            actor->motionFlags = 0;
            scFieldActorStop(MainRoutineStateWork.leaderActorId);
            fdActorSetPos(id, 0, 0);
            fdScriptPlaySound(SE_HEAVY_IMPACT);
            scJupiterLighthouseFillRightGap();
            scFieldScriptWait(30);
            fdScriptPlaySound(SE_MAP_TRANSITION);
            scJupiterLighthouseLightRightPath();
            scFieldScriptWait(20);
            scJupiterLighthouseShootAtRightAngel();
        }
        else
        {
            fdMapGridSetMetatileHeight(
                actor->x.fixed, actor->z.fixed, 0, PATH_BLOCK_TOP_HEIGHT);
        }
    }
    if (fdScriptGetFlag(FLAG_JUPITER_LIGHTHOUSE_LEFT_ANGEL_SHOT)
        && fdScriptGetFlag(FLAG_JUPITER_LIGHTHOUSE_RIGHT_ANGEL_SHOT))
        fdScriptSetFlag(FLAG_JUPITER_LIGHTHOUSE_LID_LIFTED);
}

const CUE *scGetCues(void)
{
    return SceneCues;
}

// Sets up the aerie as the party enters: the window in, the palettes, the
// chains, the floating platforms the leader may step onto, and the angels and
// the lid as far as they have risen. Returns 0.
Sint32 scInit(void)
{
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_SHAPE);
    if (MainRoutineStateWork.entrance
            == JUPITER_LIGHTHOUSE_AERIE_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_WEST
        || MainRoutineStateWork.entrance
               == JUPITER_LIGHTHOUSE_AERIE_JUPITER_LIGHTHOUSE_RIGHT_TOWER_UPPER)
        fdActorGet(MainRoutineStateWork.leaderActorId)->priorityFlags |=
            ACTOR_PRIORITY_IGNORES_RISES;
    scJupiterLighthouseLoadPalettes(LIGHTHOUSE_PALETTES_BY_FLAG);
    slImportHangingVinePlace(ACTOR_WEST_CHAIN, 1);
    slImportHangingVinePlace(ACTOR_EAST_CHAIN, 1);
    fdActorGet(MainRoutineStateWork.leaderActorId)->priorityFlags |=
        ACTOR_PRIORITY_WALKS_ON_PLATFORMS;
    fdActorGet(ACTOR_FLOATING_PLATFORM_A)->priorityFlags |=
        ACTOR_PRIORITY_PLATFORM;
    fdActorGet(ACTOR_FLOATING_PLATFORM_B)->priorityFlags |=
        ACTOR_PRIORITY_PLATFORM;
    fdActorGet(ACTOR_FLOATING_PLATFORM_C)->priorityFlags |=
        ACTOR_PRIORITY_PLATFORM;
    fdActorGet(ACTOR_FLOATING_PLATFORM_D)->priorityFlags |=
        ACTOR_PRIORITY_PLATFORM;
    fdActorGet(ACTOR_FLOATING_PLATFORM_E)->priorityFlags |=
        ACTOR_PRIORITY_PLATFORM;
    fdActorGet(ACTOR_FLOATING_PLATFORM_F)->priorityFlags |=
        ACTOR_PRIORITY_PLATFORM;
    scJupiterLighthousePlaceRaisedActors();
    return 0;
}

// Lays out the path blocks: gone into their gaps, their paths lit, for each
// angel already shot, and glowing where they stand otherwise. Returns 0.
Sint32 scPrepareMap(void)
{
    ACTOR *actor;

    scSetArrivalFlags(0);
    scLightSpritesInitPathGlows();
    if (fdScriptGetFlag(FLAG_JUPITER_LIGHTHOUSE_LEFT_ANGEL_SHOT))
    {
        fdActorSetPos(ACTOR_LEFT_PATH_BLOCK, 0, 0);
        scJupiterLighthouseFillLeftGap();
        scJupiterLighthouseLightLeftPath();
    }
    else
    {
        scLightSpritesAdd(ACTOR_LEFT_PATH_BLOCK, GLOW_PATH_EAST_SOUTH);
        fdActorGet(ACTOR_LEFT_PATH_BLOCK)->priorityFlags |=
            ACTOR_PRIORITY_IGNORES_RISES;
    }
    actor              = fdActorGet(ACTOR_LEFT_PATH_BLOCK);
    actor->motionFlags = 0;
    fdMapGridSetMetatileHeight(
        actor->x.fixed, actor->z.fixed, 0, PATH_BLOCK_TOP_HEIGHT);
    if (fdScriptGetFlag(FLAG_JUPITER_LIGHTHOUSE_RIGHT_ANGEL_SHOT))
    {
        fdActorSetPos(ACTOR_RIGHT_PATH_BLOCK, 0, 0);
        scJupiterLighthouseFillRightGap();
        scJupiterLighthouseLightRightPath();
    }
    else
    {
        scLightSpritesAdd(ACTOR_RIGHT_PATH_BLOCK, GLOW_PATH_WEST_SOUTH);
        fdActorGet(ACTOR_RIGHT_PATH_BLOCK)->priorityFlags |=
            ACTOR_PRIORITY_IGNORES_RISES;
    }
    actor              = fdActorGet(ACTOR_RIGHT_PATH_BLOCK);
    actor->motionFlags = 0;
    fdMapGridSetMetatileHeight(
        actor->x.fixed, actor->z.fixed, 0, PATH_BLOCK_TOP_HEIGHT);
    // The archer statues cannot be pushed (fdLeaderCanPushObjectAhead refuses
    // an actor whose sceneCount is set).
    fdActorGet(ACTOR_LEFT_ARCHER)->sceneCount  = 1;
    fdActorGet(ACTOR_RIGHT_ARCHER)->sceneCount = 1;
    return 0;
}

#include "shared/scene_set_arrival_flags.c"

#include "shared/palette_cycle_set_pauses_in_scripts.c"
#include "shared/palette_cycle_step.c"
#include "shared/jupiter_lighthouse_load_palettes.c"
#include "shared/actor_raise_from_metatile.c"
#include "shared/whirlwind_carry_leader.c"
#include "shared/position_flat_distance.c"

extern Sint32 WhirlwindEndScript[];

#if !FIX_FUNCTION_SIGNATURES
// The ROM's callers here are compiled against this form, which returns an
// Sint32 where the definition returns a Uint8.
Sint32 fdMapGridGetMetatileBehavior(Sint32 x, Sint32 z, Sint32 layer);
#endif
#include "shared/whirlwind_update.c"
#include "shared/whirlwind_spawn.c"
#include "shared/actor_emit_smoke.c"
#include "shared/jupiter_lighthouse_place_raised_actors.c"

// An actor's update: flickers its sprite between filled and its beam's colours,
// a step a tick.
void scJupiterLighthouseFlickerBeam(ACTOR *actor)
{
    Uint8 *fill  = &DecodeFillByte;
    Uint8 *step  = &actor->sceneByte;
    Sint32 phase = *step & 3;

    *fill        = 2;
    switch (phase)
    {
        case 1: fdActorSetSpriteColorMode(actor, SPRITE_COLOR_FILL); break;
        case 0:
        case 2: fdActorSetSpriteColorMode(actor, SPRITE_COLOR_GBR); break;
        case 3: fdActorSetSpriteColorMode(actor, SPRITE_COLOR_GBR); break;
    }
    (*step)++;
}

// Starts an actor's flicker (scJupiterLighthouseFlickerBeam).
void scJupiterLighthouseStartBeamFlicker(ACTOR *actor)
{
    actor->sceneByte = 0;
    actor->update    = (OBJECT_UPDATE)scJupiterLighthouseFlickerBeam;
}

// Stops an actor's flicker and leaves it in its beam's colours.
void scJupiterLighthouseStopBeamFlicker(ACTOR *actor)
{
    actor->update = 0;
    fdActorSetSpriteColorMode(actor, SPRITE_COLOR_GBR);
}

// The beam's pictures, at a byte a pixel: four 8 by 8 sparkles, and the 32 by
// 16 golden trident.
#define SPARKLE_BYTES (4 * 8 * 8)
#define TRIDENT_BYTES (32 * 16)

// An archer's beam (scJupiterLighthouseStartBeam), in the menu's heap slot: the
// sparks' and the trident's pictures and sprites, the beam's path, and where
// its steps have reached.
typedef struct BEAM_STATE
{
    Uint8      tiles[TRIDENT_BYTES];
    EFFECT_SPR sprites[32];
    BEAM_SPARK sparks[32];
    EFFECT_SPR large;
    Uint8      unusedAfterLarge[28];
    Sint32     from[3];
    Sint32     to[3];
    Sint32     carried[3];
    Sint32     pointA[3];
    Sint32     pointB[3];
    Sint16     step;
    Sint16     frame;
    Uint16     largeTile;
    Uint16     smallTile;
    Sint8      duration;
    Sint8      loop;
    Sint8      still;
    Sint8      side;
    ACTOR     *archer;
    ACTOR     *angel;
} BEAM_STATE;

// The value t of n steps of the way from from to to.
#define LERP(from, to, t, n) ((from) + ((to) - (from)) * (t) / (n))

// The steps of an archer's beam (BEAM_STATE.step).
typedef enum BEAM_STEP
{
    BEAM_GATHER, // the sparks close in on the archer
    BEAM_GROW,   // the trident grows there
    BEAM_SPREAD, // the sparks spread out round it
    BEAM_CARRY,  // the trident flies to the angel, the camera with it
    BEAM_SHRINK, // it shrinks into the angel, which starts to flicker
    BEAM_FADE,   // the last sparks die out
    BEAM_DONE = 999
} BEAM_STEP;

// The ticks the trident takes to fly from the archer to the angel.
#define BEAM_CARRY_TICKS 96
// The ticks a spark lives, as it fades through its four pictures.
#define BEAM_SPARK_TICKS 16

// An event: one tick of an archer's beam, step by step: its sparks gather, the
// golden trident grows and is carried to the angel, and shrinks there as the
// angel starts to flicker.
void scJupiterLighthouseUpdateBeam(void)
{
    BEAM_STATE *state   = RamHeapSlots->menuState;
    ACTOR      *carrier = FieldStateWork->camera;
    Sint32      t       = state->frame;
    Sint32      position[3];
    FIXED       a[3];
    FIXED       b[3];
    FIXED       aside;
    Sint32      scale;
    Sint32     *pos;
    BEAM_SPARK *spark;
    EFFECT_SPR *sprite;
    EFFECT_SPR *large;
    Sint32      i;

    switch (state->step)
    {
        case BEAM_GATHER:
            state->duration = 30;
            aside = state->side == BEAM_LEFT ? toFIXED(10) : -toFIXED(10);
            a[0]  = state->from[0] - aside;
            a[1]  = state->from[1] + toFIXED(24);
            a[2]  = state->from[2];
            b[0]  = state->from[0];
            b[1]  = state->from[1];
            b[2]  = state->from[2];
            state->pointA[0] = LERP(a[0], b[0], t, state->duration);
            state->pointA[1] = LERP(a[1], b[1], t, state->duration);
            state->pointA[2] = LERP(a[2], b[2], t, state->duration);
            a[1]             = state->from[1] - toFIXED(24);
            state->pointB[0] = LERP(a[0], b[0], t, state->duration);
            state->pointB[1] = LERP(a[1], b[1], t, state->duration);
            state->pointB[2] = LERP(a[2], b[2], t, state->duration);
            if (state->frame == state->duration)
            {
                state->step++;
                state->frame = -1;
            }
            break;
        case BEAM_GROW:
            state->duration = 60;
            aside = state->side == BEAM_LEFT ? toFIXED(30) : -toFIXED(30);
            a[0]  = state->from[0];
            a[1]  = state->from[1];
            a[2]  = state->from[2];
            b[0]  = state->from[0] - aside;
            b[1]  = state->from[1];
            b[2]  = state->from[2];
            state->pointA[0] = LERP(a[0], b[0], t, state->duration);
            state->pointA[1] = LERP(a[1], b[1], t, state->duration);
            state->pointA[2] = LERP(a[2], b[2], t, state->duration);
            state->pointB[0] = state->pointA[0];
            state->pointB[1] = state->pointA[1];
            state->pointB[2] = state->pointA[2];
            large            = &state->large;
            large->scaleY = large->scaleX = toFIXED(1) * state->frame / 60;
            if (state->frame == state->duration)
            {
                state->step++;
                state->frame = -1;
            }
            break;
        case BEAM_SPREAD:
            if (state->frame == 0)
                state->still = 1;
            aside = state->side == BEAM_LEFT ? toFIXED(1) / 2 : -toFIXED(1) / 2;
            state->pointA[0] += aside;
            state->pointB[0] += aside;
            if (state->frame == 14)
            {
                state->step++;
                state->frame = -1;
            }
            break;
        case BEAM_CARRY:
            if (t == 0)
                slSoundPlay(SE_PSYNERGY_SPARKLE);
            state->carried[0] = ((state->from[0] >> 2)
                                 + ((state->to[0] >> 2) - (state->from[0] >> 2))
                                       * t / BEAM_CARRY_TICKS)
                             << 2;
            state->carried[1] =
                LERP(state->from[1], state->to[1], t, BEAM_CARRY_TICKS);
            state->carried[2] =
                LERP(state->from[2], state->to[2], t, BEAM_CARRY_TICKS);
            fdActorSetPosAndResetMotion(carrier,
                                        state->carried[0],
                                        state->carried[1],
                                        state->carried[2]);
            aside = state->side == BEAM_LEFT ? toFIXED(16) : -toFIXED(16);
            state->pointA[0] = state->carried[0] - aside;
            state->pointA[1] = state->carried[1];
            state->pointA[2] = state->carried[2];
            state->pointB[0] = state->pointA[0];
            state->pointB[1] = state->pointA[1];
            state->pointB[2] = state->pointA[2];
            if (state->frame == BEAM_CARRY_TICKS)
            {
                state->step++;
                state->frame = -1;
            }
            break;
        case BEAM_SHRINK:
            if (state->frame == 0)
            {
                slSoundPlay(SE_SHIMMER);
                scJupiterLighthouseStartBeamFlicker(state->angel);
            }
            large         = &state->large;
            large->scaleY = large->scaleX = large->scaleX - toFIXED(1) / 32;
            if (large->scaleX < toFIXED(1) / 5)
            {
                large->scaleX = 0;
                state->step++;
                state->frame = -1;
            }
            break;
        case BEAM_FADE:
            if (state->frame == 0)
                state->loop = 0;
            if (state->frame == BEAM_SPARK_TICKS)
                state->step = BEAM_DONE;
            break;
    }
    large = &state->large;
    scale = large->scaleX;
    pos   = position;
    if (state->side == BEAM_LEFT)
        large->scaleX = scale < 0 ? -scale : scale;
    else
        large->scaleX = -(scale < 0 ? -scale : scale);
    pos[0] = state->carried[0];
    pos[1] = state->carried[1];
    pos[2] = state->carried[2];
    fdCameraWorldToScreen(pos);
    large->x = pos[0];
    large->y = pos[2];
    slImportEffectSpriteDraw(large);
    for (i = 0, spark = state->sparks, sprite = state->sprites; i <= 7;
         i++, sprite++, spark++)
    {
        if (spark->age == 0)
        {
            if (i & 1)
            {
                spark->pos[0] = state->pointA[0];
                spark->pos[1] = state->pointA[1];
                spark->pos[2] = state->pointA[2];
            }
            else
            {
                spark->pos[0] = state->pointB[0];
                spark->pos[1] = state->pointB[1];
                spark->pos[2] = state->pointB[2];
            }
            if (state->still == 0)
            {
                spark->pos[1] += slSin(slRandom()) << 3;
                spark->drift   = toFIXED(3) / 10;
            }
            else
            {
                spark->pos[1] += slSin(slRandom()) << 1;
                spark->pos[0] += slCos(slRandom()) * 10;
                spark->drift   = (slRandom() - 32768) << 1;
            }
        }
        if (spark->age < BEAM_SPARK_TICKS)
        {
            sprite->oam.index = state->smallTile + (spark->age & 3) * 2;
            fdEffectSpriteDrawAtWorldPos(sprite, spark);
            spark->pos[1] -= spark->drift;
        }
        spark->age++;
        if (state->loop != 0 && spark->age == BEAM_SPARK_TICKS)
            spark->age = 0;
    }
    state->frame++;
}

#undef LERP

// An archer shoots its beam at an angel: loads the sparks and the trident into
// VRAM and holds the script until the beam's event has finished.
void scJupiterLighthouseStartBeam(Sint32 archerId, Sint32 angelId, Sint32 side)
{
    BEAM_STATE *state = slHeapSlotAllocate(HEAP_SLOT_MENU, sizeof(BEAM_STATE));
    ACTOR      *carrier = FieldStateWork->camera;
    EFFECT_SPR *sprite;
    BEAM_SPARK *spark;
    Sint32      smallEntry;
    Sint32      largeEntry;
    Sint32      smallTile;
    Sint32      largeTile;
    Sint32      i;
    Sint32      age;

    state->archer = fdActorGet(archerId);
    state->angel  = fdActorGet(angelId);
    slDecompressTaggedLZ(slResourceGetTableEntry(RESOURCE_STAR_SPARKLE_FADE),
                         state);
    smallEntry       = slVRAMCacheFindFreeEntry();
    smallTile        = mnVRAMLoad(smallEntry, SPARKLE_BYTES, state);
    state->smallTile = smallTile;
    spark            = state->sparks;
    age              = 0;
    for (i = 0; i < 32; age -= 2, i++, spark++)
    {
        sprite = &state->sprites[i];
        fdEffectSpriteInit(sprite, 4, 4, OBJ_SIZE_8X8, smallTile);
        sprite->oam.fullColor = 1;
        sprite->oam.palette   = 0;
        sprite->oam.priority  = 0;
        sprite->depth         = OAM_DEPTH_WINDOW;
        spark->age            = age;
    }
    slDecompressTaggedLZ(slResourceGetTableEntry(RESOURCE_GOLDEN_TRIDENT),
                         state);
    largeEntry       = slVRAMCacheFindFreeEntry();
    largeTile        = mnVRAMLoad(largeEntry, TRIDENT_BYTES, state);
    state->largeTile = largeTile;
    sprite           = &state->large;
    scFieldEffectSpriteInit(sprite, 30, 7, OBJ_SIZE_32X16, largeTile);
    sprite->depth         = OAM_DEPTH_WINDOW;
    sprite->oam.priority  = 1;
    sprite->oam.fullColor = 1;
    sprite->oam.palette   = 0;
    sprite->scaleX        = 0;
    sprite->scaleY        = 0;
    if (side == BEAM_LEFT)
    {
        state->from[0] = toFIXED(152);
        state->from[1] = toFIXED(32);
        state->from[2] = toFIXED(164);
        state->to[0]   = toFIXED(470);
        state->to[1]   = toFIXED(32);
        state->to[2]   = toFIXED(164);
    }
    else
    {
        state->from[0] = toFIXED(872);
        state->from[1] = toFIXED(32);
        state->from[2] = toFIXED(164);
        state->to[0]   = toFIXED(550);
        state->to[1]   = toFIXED(32);
        state->to[2]   = toFIXED(164);
    }
    state->carried[0]     = state->from[0];
    state->carried[1]     = state->from[1];
    state->carried[2]     = state->from[2];
    carrier->speedLimit   = toFIXED(1) / 2;
    carrier->acceleration = toFIXED(1) / 2;
    fdActorStartIdle(carrier);
    scFieldActorSetMoveTargetFX(
        carrier, state->carried[0], state->carried[1], state->carried[2]);
    fdScriptPlaySound(SE_SWIRL);
    scJupiterLighthouseStartBeamFlicker(state->archer);
    scFieldScriptWait(40);
    state->side  = side;
    state->step  = BEAM_GATHER;
    state->frame = 0;
    state->loop  = 1;
    state->still = 0;
    slSetTickEvent(scJupiterLighthouseUpdateBeam, EVENT_PASS_TICK);
    while (state->step != BEAM_DONE)
        slSynch(1);
    scFieldCloseEvent(scJupiterLighthouseUpdateBeam);
    slVRAMCacheFreeEntry(largeEntry);
    slVRAMCacheFreeEntry(smallEntry);
    slHeapSlotRelease(HEAP_SLOT_MENU);
}

#include "shared/light_sprites_draw.c"
#include "shared/light_sprites_init_channel_pieces.c"
#include "shared/light_sprites_init_path_glows.c"
#include "shared/light_sprites_init_energy_block_glow.c"
#include "shared/light_sprites_add.c"

// Sets the priority the lit actors' sprites are drawn at.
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

#define METATILE_PUSH_SLOT_ENTRY slOAMAddSpriteAtDepthClamped
#include "shared/cracked_tile_mask.c"
#include "shared/cracked_tile_find.c"
#include "shared/leader_center_in_metatile.c"
#include "shared/cracked_tile_crack.c"
#include "shared/cracked_tile_fall.c"
#include "../field/field_effect_advance_motion.c"

#undef METATILE_PUSH_SLOT_ENTRY

#include "shared/cracked_tile_drop_in.c"
#include "shared/cracked_tile_step.c"

// Unused here, where there is no cracked floor to fall through: in the rooms
// with one, it puts the leader who has fallen through on the metatile the flag
// bytes saved, offset by (dx, dz), and starts the screen transition.
UNUSED void scCrackedTilePlaceLanding(Sint32 dx, Sint32 dz, Sint32 transition)
{
    ACTOR           *actor = fdActorGet(MainRoutineStateWork.leaderActorId);
    FIELD_STATE     *field = RamHeapSlots->fieldState;
    METATILE_TARGET *state = &CrackedTiles;
    Sint32           x     = scFieldGameFlagGetByte(state->flagByte);
    Sint32           z     = scFieldGameFlagGetByte(state->flagByte + 8);

    if (x != 0 || z != 0)
    {
        ACTOR *camera;

        slGameFlagSetByte(state->flagByte, 0);
        slGameFlagSetByte(state->flagByte + 8, 0);
        actor->x.fixed  = FIELD_METATILE_CENTER(x + dx);
        actor->z.fixed  = FIELD_METATILE_CENTER(z + dz);
        camera          = field->camera;
        camera->x.fixed = actor->x.fixed;
        camera->z.fixed = actor->z.fixed;
        fdMapGridCenterOnFollowedPoint();
        scCrackedTileDropIn();
        FieldStateWork->transition = transition;
    }
}

extern Uint32 FieldEffectShortScript[];

// clang-format off

SCENE_ENTRANCE SceneEntrances[] = {
    {0, CONDITION_ALWAYS, 560, 96, 264, FACING_SOUTH, 0, -1, -1, -1, -1, 0},
    {SCENE_TABLE_END},
};

Uint32 SceneExits[] = {
    SCENE_EXITS(JupiterLighthouseAerie),
    SCENE_EXIT(JUPITER_LIGHTHOUSE_AERIE_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_SOUTHEAST,
               JupiterLighthouseCrackedFloor,
               JUPITER_LIGHTHOUSE_CRACKED_FLOOR_JUPITER_LIGHTHOUSE_AERIE_SOUTHEAST),
    SCENE_EXIT(JUPITER_LIGHTHOUSE_AERIE_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_EAST,
               JupiterLighthouseCrackedFloor,
               JUPITER_LIGHTHOUSE_CRACKED_FLOOR_JUPITER_LIGHTHOUSE_AERIE_EAST),
    SCENE_EXIT(JUPITER_LIGHTHOUSE_AERIE_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_WEST,
               JupiterLighthouseCrackedFloor,
               JUPITER_LIGHTHOUSE_CRACKED_FLOOR_JUPITER_LIGHTHOUSE_AERIE_WEST),
    SCENE_EXIT(JUPITER_LIGHTHOUSE_AERIE_JUPITER_LIGHTHOUSE_RIGHT_TOWER_UPPER,
               JupiterLighthouseRightTowerUpper,
               JUPITER_LIGHTHOUSE_RIGHT_TOWER_UPPER_JUPITER_LIGHTHOUSE_AERIE),
    SCENE_EXITS_END,
};

ACTOR_PLACE ActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_UNSEEN_MARKER, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        0, 0, 0, FACING_EAST, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_ANGEL_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        472, 0, 256, FACING_WEST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_ANGEL_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        552, 0, 256, FACING_EAST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_ARCHER_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        136, 0, 200, FACING_EAST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_ARCHER_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        888, 0, 200, FACING_WEST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STONE_BLOCK, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        120, 0, 168, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STONE_BLOCK, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        904, 0, 168, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_SEEDLING, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        456, 0, 424, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_SEEDLING, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        568, 0, 424, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_FLOATING_PLATFORM, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
        312, 16, 312, FACING_SOUTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_FLOATING_PLATFORM, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
        344, 16, 312, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_FLOATING_PLATFORM, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
        376, 16, 312, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_FLOATING_PLATFORM, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
        648, 16, 312, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_FLOATING_PLATFORM, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
        680, 16, 312, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_FLOATING_PLATFORM, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
        712, 16, 312, FACING_SOUTH, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_STONE_BASIN, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_SPRITE_FLAGS,
        512, 0, 248, FACING_EAST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STONE_BASIN, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_SPRITE_FLAGS,
        512, 0, 248, FACING_EAST, TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    {SCENE_TABLE_END},
};

CUE SceneCues[] = {
    {CUE_EXIT, JUPITER_LIGHTHOUSE_AERIE_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_SOUTHEAST,
     CONDITION_ALWAYS, JUPITER_LIGHTHOUSE_AERIE_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_SOUTHEAST},
    {CUE_EXIT, JUPITER_LIGHTHOUSE_AERIE_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_EAST, CONDITION_ALWAYS,
     JUPITER_LIGHTHOUSE_AERIE_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_EAST},
    {CUE_EXIT, JUPITER_LIGHTHOUSE_AERIE_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_WEST, CONDITION_ALWAYS,
     JUPITER_LIGHTHOUSE_AERIE_JUPITER_LIGHTHOUSE_CRACKED_FLOOR_WEST},
    {CUE_EXIT, JUPITER_LIGHTHOUSE_AERIE_JUPITER_LIGHTHOUSE_RIGHT_TOWER_UPPER, CONDITION_ALWAYS,
     JUPITER_LIGHTHOUSE_AERIE_JUPITER_LIGHTHOUSE_RIGHT_TOWER_UPPER},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST), ACTOR_LEFT_PATH_BLOCK,
     CONDITION_ALWAYS, SCRIPT_REF(scJupiterLighthouseLiftPathBlock)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_LEFT_PATH_BLOCK, CONDITION_ALWAYS,
     SCRIPT_REF(scJupiterLighthousePlacePathBlock)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST), ACTOR_RIGHT_PATH_BLOCK,
     CONDITION_ALWAYS, SCRIPT_REF(scJupiterLighthouseLiftPathBlock)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_RIGHT_PATH_BLOCK, CONDITION_ALWAYS,
     SCRIPT_REF(scJupiterLighthousePlacePathBlock)},
    {CUE_PUSH, -1, CONDITION_ALWAYS, SCRIPT_REF(scJupiterLighthouseLiftPathBlock)},
    {CUE_PUSHED, -1, CONDITION_ALWAYS, SCRIPT_REF(scJupiterLighthousePlacePathBlock)},
    {CUE_TABLE_END},
};

// The palette cycle's tick, -1 before it starts, and whether scripts hold it (fdPaletteCycleStep).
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
