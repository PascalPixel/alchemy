// The level of Jupiter Lighthouse above its central room, with the red and blue
// locked doors that lead out to the two towers. Felix first comes up here by
// the Cyclone teleporter in front of the red door, at metatile (9, 22), and the
// Red Key opens it (scJupiterLighthouseUseRedKey); the teleporter in front of
// the blue door, at metatile (41, 22), only takes him back down
// (scJupiterLighthouseLeaveByRedDoorCyclone,
// scJupiterLighthouseLeaveByBlueDoorCyclone), and the Blue Key opens that door
// (scJupiterLighthouseUseBlueKey). In the room at the back, Reveal shows the
// hidden floor across to the jumping puzzle room, and once the lighthouse is
// activated a hidden block among six hovering ones, the way to the Psy Crystal
// (scJupiterLighthouseRevealThePassage). Further south, the beam of light from
// the central room rises through the floor, lights circling up it
// (scJupiterLighthouseSendUpBeamLights), and brings Felix up among a row of
// hovering blocks; the grey block in the pit west of them, Moved one metatile
// east, rises into line with the row, the way to the Potion's chest
// (scJupiterLighthouseFinishMovingBlock).

// This file declares fdMapGridGetMetatileBehavior its own way, below.
#define OWN_fdMapGridGetMetatileBehavior

#include "item_ids.h"
#include "field/field_engine.h"
#include "game/game.h"
#include "field/field_effect.h"
#include "field/script_inline.h"
#include "macros.h"
#include "scene/scene.h"
#include "field/call.h"
#include "field/metatile_target.h"
#include "field/actor_script.h"
#include "text/msg_ids.h"
#include "window/window.h"
#include "scene/lighthouse_palettes.h"

// Set as each locked door opens to its key.
#define FLAG_RED_DOOR_OPENED     0xa07
#define FLAG_BLUE_DOOR_OPENED    0xa08
// Set once Move has set the bridge block on its metatile, where it rises to
// bridge the gap.
#define FLAG_BRIDGE_BLOCK_RAISED 0xa06

// The bridge block's metatile, at the west end of the row of hovering blocks
// round the beam, where it rises into line with them.
enum
{
    BRIDGE_BLOCK_METATILE_X = 10,
    BRIDGE_BLOCK_METATILE_Z = 32
};

// The level's own metatile behaviors.
typedef enum JUPITER_LIGHTHOUSE_LOCKED_DOORS_METATILE_BEHAVIOR
{
    METATILE_BEHAVIOR_RED_DOOR            = 20, // metatile (10, 20)
    METATILE_BEHAVIOR_BLUE_DOOR           = 21, // metatile (40, 20)
    METATILE_BEHAVIOR_RED_DOOR_TELEPORTER = 40, // pad in front of the red door,
                                                // metatile (9, 22)
    METATILE_BEHAVIOR_BLUE_DOOR_TELEPORTER      // pad in front of the blue
                                                // door, metatile (41, 22)
} JUPITER_LIGHTHOUSE_LOCKED_DOORS_METATILE_BEHAVIOR;

// The ways between the level's rooms. The room the stairs up from the side
// halls reach has three arched doorways in its north wall: the west one leads
// into the hall of the locked doors south of the red door, the east one south
// of the blue door, and the middle one into the beam's room, at its south-east
// corner. A way's exit, the metatile that takes it and the entrance at its
// mouth share its number, so the way back is the entrance the exit leads to.
typedef enum JUPITER_LIGHTHOUSE_LOCKED_DOORS_WAY
{
    WAY_STAIRS_ROOM_WEST_TO_RED_DOOR = 3,
    WAY_RED_DOOR_TO_STAIRS_ROOM_WEST,
    WAY_STAIRS_ROOM_TO_BEAM_ROOM,
    WAY_BEAM_ROOM_TO_STAIRS_ROOM,
    WAY_STAIRS_ROOM_EAST_TO_BLUE_DOOR,
    WAY_BLUE_DOOR_TO_STAIRS_ROOM_EAST,
    // Unused: onto the top of the beam, where riding it up from the central
    // room lands (its entrance,
    // JUPITER_LIGHTHOUSE_LOCKED_DOORS_FROM_JUPITER_LIGHTHOUSE_CENTRAL_ROOM). No
    // metatile of the map takes this exit and no script asks for it.
    WAY_ONTO_BEAM_TOP = 11
} JUPITER_LIGHTHOUSE_LOCKED_DOORS_WAY;

// The level's blocks, numbering the rows of ActorPlacements.
typedef enum JUPITER_LIGHTHOUSE_LOCKED_DOORS_ACTOR_ID
{
    ACTOR_FIRST_BACK_ROOM_BLOCK = ACTOR_FIRST_PLACED, // The first of the six
                                                      // blocks in the room at
                                                      // the back that rise once
                                                      // the lighthouse is
                                                      // activated.
    ACTOR_HIDDEN_BLOCK = ACTOR_FIRST_PLACED + 6,      // The block Reveal shows
                                                      // on the hidden passage.
    ACTOR_BRIDGE_BLOCK,                               // The block in the pit
                                                      // west of the beam's row,
                                                      // which Move sets on its
                                                      // metatile to bridge the
                                                      // gap.
    ACTOR_FIRST_BEAM_ROW_BLOCK,                       // The first of the three
                                                      // in the row round the
                                                      // beam that rise once the
                                                      // lighthouse is
                                                      // activated.
    // The unseen block at the top of the beam of light, (232, 520), in the row
    // of hovering blocks: once the lighthouse is activated, Felix carried up
    // the beam stands on it, nothing drawn under him.
    ACTOR_BEAM_TOP_BLOCK = ACTOR_FIRST_BEAM_ROW_BLOCK + 3
} JUPITER_LIGHTHOUSE_LOCKED_DOORS_ACTOR_ID;

// The beam of light from the room below: where it stands, and how far below the
// floor its lights, and the party it carries up, start rising.
enum
{
    BEAM_X     = 232,
    BEAM_Z     = 520,
    BEAM_DEPTH = 120
};

// The most steps the beam lifts the party, 3 pixels each; the floor stops it
// first.
#define BEAM_RISE_MAX_STEPS  90
// The step at which a beam light starts to fade, 6 pixels below the floor.
#define BEAM_LIGHT_FADE_STEP 38

void                         scActorRaiseFromMetatile(Sint32 id);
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
void                         scJupiterLighthouseHideThePassage(void);
void                         scJupiterLighthouseLeaveByRedDoorCyclone(void);
void                         scJupiterLighthouseLeaveByBlueDoorCyclone(void);
void                         scJupiterLighthouseTryLockedDoor(void);
void                         scLightSpritesInitChannelPieces(void);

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

// Felix casts Reveal in the room at the back: a hidden stretch of floor shows
// at metatile (19, 10), and he can jump across the gap there. Once the
// lighthouse is activated, Reveal also shows a hidden block hovering at
// metatile (31, 10), in the middle of the six hovering blocks, which he can
// jump across too.
void scJupiterLighthouseRevealThePassage(void)
{
    fdMapGridCopyMetatilesLayered(17, 10, 1, 4, 19, 10);
    fdMapGridCopyMetatileAttributes(17, 10, 1, 1, 19, 10);
    scFieldMapGridSetMetatileBehavior(
        toFIXED(304), toFIXED(160), 0, METATILE_BEHAVIOR_JUMP_FORWARD);
    fdActorSetPos(ACTOR_HIDDEN_BLOCK, 504, 168);
    if (fdScriptGetFlag(FLAG_JUPITER_LIGHTHOUSE_ACTIVATED))
    {
        scActorRaiseFromMetatile(ACTOR_HIDDEN_BLOCK);
        scFieldMapGridSetMetatileBehavior(
            toFIXED(496), toFIXED(160), 0, METATILE_BEHAVIOR_JUMP_FORWARD);
    }
}

// As Reveal wears off, and on entering the level: the hidden floor and the
// hidden block vanish again.
void scJupiterLighthouseHideThePassage(void)
{
    fdMapGridCopyMetatilesLayered(16, 10, 1, 4, 19, 10);
    fdMapGridCopyMetatileAttributes(16, 10, 1, 1, 19, 10);
    fdActorSetPos(ACTOR_HIDDEN_BLOCK, 0, 0);
    fdMapGridCopyMetatileAttributes(30, 10, 1, 1, 31, 10);
}

// Nothing visible happens as Move takes hold of the grey block in the pit west
// of the beam's row; its sprite's drawing order is set
// (`fdActorSetSpritePriority`) for the slide.
void scJupiterLighthouseStartMovingBlock(Sint32 unused, Sint32 id)
{
    fdActorSetSpritePriority(id, 2);
}

// The grey block in the pit west of the beam's row, Moved one metatile east to
// metatile (10, 32), rises out of the pit and hovers there for good in line
// with the others, a step for Felix on the way to the Potion's chest. Moved
// anywhere else, it stays in the pit.
void scJupiterLighthouseFinishMovingBlock(Sint32 unused, Sint32 id)
{
    ACTOR *actor;
    Sint32 i;

    actor = fdActorGet(id);
    if (FIELD_METATILE(actor->x.fixed) == BRIDGE_BLOCK_METATILE_X
        && FIELD_METATILE(actor->z.fixed) == BRIDGE_BLOCK_METATILE_Z)
    {
        actor->motionFlags = 0;
        for (i = 0; i < 16; i++)
        {
            actor->y.fixed += toFIXED(2);
            sySynch(1);
        }
        scActorRaiseFromMetatile(id);
        fdScriptSetFlag(FLAG_BRIDGE_BLOCK_RAISED);
    }
}

// Felix casts Cyclone on the purple teleporter pad in front of the red door,
// metatile (9, 22): the party goes back down to the south hall below, by its
// west side.
void scJupiterLighthouseLeaveByRedDoorCyclone(void)
{
    syImportScriptSetExitRequest(
        JUPITER_LIGHTHOUSE_LOCKED_DOORS_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHWEST);
}

// Felix casts Cyclone on the purple teleporter pad in front of the blue door,
// metatile (41, 22): the party goes back down to the south hall below, by its
// east side.
void scJupiterLighthouseLeaveByBlueDoorCyclone(void)
{
    syImportScriptSetExitRequest(
        JUPITER_LIGHTHOUSE_LOCKED_DOORS_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHEAST);
}

// Shows the red door at metatile (10, 20) open and lets the party through it.
void scJupiterLighthouseOpenRedDoor(void)
{
    fdMapGridCopyMetatilesLayered(73, 18, 1, 4, 74, 18);
    fdMapGridCopyMetatileAttributes(10, 9, 1, 1, 10, 20);
}

// Shows the blue door at metatile (40, 20) open and lets the party through it.
void scJupiterLighthouseOpenBlueDoor(void)
{
    fdMapGridCopyMetatilesLayered(103, 18, 1, 4, 104, 18);
    fdMapGridCopyMetatileAttributes(40, 9, 1, 1, 40, 20);
}

// Felix uses the Red Key at the red door, metatile (10, 20), north of the
// teleporter pad: the door opens with a heavy thud and the key is gone.
void scJupiterLighthouseUseRedKey(Sint32 item)
{
    fdScriptSetFlag(FLAG_RED_DOOR_OPENED);
    fdScriptPlaySound(SE_HEAVY_IMPACT);
    scJupiterLighthouseOpenRedDoor();
    gmPartyInventoryRemove(item);
}

// Felix uses the Blue Key at the blue door, metatile (40, 20), north of the
// teleporter pad: the door opens with a heavy thud and the key is gone.
void scJupiterLighthouseUseBlueKey(Sint32 item)
{
    fdScriptSetFlag(FLAG_BLUE_DOOR_OPENED);
    fdScriptPlaySound(SE_HEAVY_IMPACT);
    scJupiterLighthouseOpenBlueDoor();
    gmPartyInventoryRemove(item);
}

// Felix checks the red or the blue door before it is open: "The door's locked."
void scJupiterLighthouseTryLockedDoor(void)
{
    // As A pressed with nothing ahead does, this asks for the field menu, which
    // the field engine opens once the script is over.
    FieldStateWork->fieldMenu = 1;
    // "The door's locked."
    mnMessageShowCentered(MsgFieldDoorLocked, FIELD_MESSAGE_ZOOM);
}

const CUE *scGetCues(void)
{
    return SceneCues;
}

// A light's step up the beam: it circles the beam at its angle (beamAngle) and
// radius and rises 3 pixels with each step (beamClimb), twinkling from its
// first step and fading near the floor, and starts over once above it; drawn in
// front of the beam while the sine is negative and behind it otherwise.
void scJupiterLighthouseCircleUpTheBeam(ACTOR *actor)
{
    Sint16 angle  = actor->beamAngle;
    Sint16 height = actor->beamClimb;

    SET_ACTOR_POSITION(actor,
                       syMulFX(syCos(angle), actor->speedLimit)
                           + toFIXED(BEAM_X),
                       (height * toFIXED(3)) - toFIXED(BEAM_DEPTH),
                       toFIXED(BEAM_Z));
    if (actor->beamClimb == 1)
        fdActorSelectAnimation(actor, ANIM_PARTICLE_TWINKLE);
    if (actor->beamClimb == BEAM_LIGHT_FADE_STEP)
        fdActorSelectAnimation(actor, ANIM_PARTICLE_FADE);
    if (actor->y.fixed > 0)
        actor->beamClimb = -1;
    if (sySin(angle) < 0)
        ((FIELD_SPR *)actor->sprite)->priority = 1;
    else
        ((FIELD_SPR *)actor->sprite)->priority = 3;
    actor->timer += actor->acceleration;
    actor->beamClimb++;
}

// Sends seven lights circling up the beam, each at its own radius, speed and
// angle and five steps of rise apart.
void scJupiterLighthouseSendUpBeamLights(void)
{
    ACTOR *actor;
    Sint32 i;
    Sint32 phase;

    i = 0;
    for (phase = 0; i != 7; i++)
    {
        actor                = (scFieldActorCreate(SPRITE_PARTICLE, 0, 0, 0));
        actor->motionFlags   = 0;
        actor->priorityFlags = 0;
        actor->speedLimit    = (syRandom() << 2) + toFIXED(6);
        actor->acceleration  = syRandomBelow(2048) + DEGtoANG(45) / 4;
        actor->update    = (OBJECT_UPDATE)scJupiterLighthouseCircleUpTheBeam;
        actor->beamAngle = syRandom();
        actor->beamClimb = phase;
        fdActorSetSpriteFlags(actor, 0);
        scFieldActorSetSpriteColor(actor, SPRITE_COLOR_RBG);
        ((FIELD_SPR *)actor->sprite)->priority  = 1;
        phase                                  += 5;
    }
}

// Sets up the level as the party enters: the hidden floor hidden, each opened
// door open, the lights sent up the beam, and Felix, come from the central
// room, carried spinning up the beam to land among the hovering blocks, or,
// come by Cyclone from the south hall, arriving in a ring. Returns 0.
Sint32 scInit(void)
{
    ACTOR *leader;
    Sint32 flag;
    Sint32 i;

    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
    scJupiterLighthouseHideThePassage();
    if (fdScriptGetFlag(FLAG_RED_DOOR_OPENED))
        scJupiterLighthouseOpenRedDoor();
    if (fdScriptGetFlag(FLAG_BLUE_DOOR_OPENED))
        scJupiterLighthouseOpenBlueDoor();
    scJupiterLighthouseSendUpBeamLights();
    flag = fdScriptGetFlag(FLAG_KEEP_PARTY_POSITION);
    if (flag == 0
        && MainRoutineStateWork.entrance
               == JUPITER_LIGHTHOUSE_LOCKED_DOORS_FROM_JUPITER_LIGHTHOUSE_CENTRAL_ROOM)
    {
        leader                 = fdActorGet(MainRoutineStateWork.leaderActorId);
        leader->priorityFlags &= ~ACTOR_PRIORITY_WALKS_ON_PLATFORMS;
        fdScriptStart();
        scFieldScriptEndLastingPsynergy(0);
        scFieldActorSetSpritePriority(MainRoutineStateWork.leaderActorId, 1);
        fdActorSetAnimation(MainRoutineStateWork.leaderActorId, ANIM_WALK);
        fdActorSetAnimationSpeed(leader, ANIM_STEP_NORMAL * 4);
        leader->motionFlags = flag;
        leader->y.fixed = leader->groundHeight = -toFIXED(BEAM_DEPTH);
        fdScriptStartScreenTransition();
        scFieldScriptWait(10);
        for (i = 0; i < BEAM_RISE_MAX_STEPS && leader->y.fixed < 0; i++)
        {
            leader->groundHeight = leader->y.fixed =
                leader->y.fixed + toFIXED(3);
            leader->facing += TRIG_TURN * 3 / 32;
            sySynch(2);
        }
        leader->groundHeight = leader->y.fixed = 0;
        leader->facing                         = FACING_SOUTH;
        leader->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
        leader->velocityY   = toFIXED(3);
        leader->gravity     = toFIXED(1) / 2;
        fdActorSetAnimation(MainRoutineStateWork.leaderActorId, ANIM_STAND);
        scFieldScriptWait(40);
        leader->gravity        = toFIXED(1);
        leader->priorityFlags |= ACTOR_PRIORITY_WALKS_ON_PLATFORMS;
        fdActorGet(MainRoutineStateWork.leaderActorId)->priorityFlags |=
            ACTOR_PRIORITY_AUTOMATIC;
        fdScriptEnd();
    }
    if (!fdScriptGetFlag(FLAG_KEEP_PARTY_POSITION)
        && MainRoutineStateWork.entrance
               == JUPITER_LIGHTHOUSE_LOCKED_DOORS_FROM_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHWEST)
        fdActorAppearInWhirlwind(MainRoutineStateWork.leaderActorId);
    return 0;
}

// Sets the scene's arrival flags and loads the lighthouse's palettes; lets
// Felix walk onto the blocks, raises them once the lighthouse is activated, and
// puts the bridge block back in line. Returns 0.
Sint32 scPrepareMap(void)
{
    scSetArrivalFlags(0);
    scJupiterLighthouseLoadPalettes(LIGHTHOUSE_PALETTES_BY_FLAG);
    fdActorGet(MainRoutineStateWork.leaderActorId)->priorityFlags |=
        ACTOR_PRIORITY_WALKS_ON_PLATFORMS;
    if (fdScriptGetFlag(FLAG_JUPITER_LIGHTHOUSE_ACTIVATED))
    {
        scActorRaiseFromMetatile(ACTOR_FIRST_BACK_ROOM_BLOCK);
        scActorRaiseFromMetatile(ACTOR_FIRST_BACK_ROOM_BLOCK + 1);
        scActorRaiseFromMetatile(ACTOR_FIRST_BACK_ROOM_BLOCK + 2);
        scActorRaiseFromMetatile(ACTOR_FIRST_BACK_ROOM_BLOCK + 3);
        scActorRaiseFromMetatile(ACTOR_FIRST_BACK_ROOM_BLOCK + 4);
        scActorRaiseFromMetatile(ACTOR_FIRST_BACK_ROOM_BLOCK + 5);
        scActorRaiseFromMetatile(ACTOR_FIRST_BEAM_ROW_BLOCK);
        scActorRaiseFromMetatile(ACTOR_FIRST_BEAM_ROW_BLOCK + 1);
        scActorRaiseFromMetatile(ACTOR_FIRST_BEAM_ROW_BLOCK + 2);
        scActorRaiseFromMetatile(ACTOR_BEAM_TOP_BLOCK);
        fdActorGet(ACTOR_BEAM_TOP_BLOCK)->gravity = toFIXED(3);
    }
    fdActorSetSpriteFlags(fdActorGet(ACTOR_BEAM_TOP_BLOCK), 0);
    if (fdScriptGetFlag(FLAG_BRIDGE_BLOCK_RAISED))
    {
        fdActorSetPos(ACTOR_BRIDGE_BLOCK, 168, 520);
        scActorRaiseFromMetatile(ACTOR_BRIDGE_BLOCK);
    }
    return 0;
}

#include "shared/scene_set_arrival_flags.c"

void          syGameFlagSetByte(Sint32 flag, Sint32 value);

extern Sint32 PaletteCyclePausesInScripts;

#include "shared/palette_cycle_set_pauses_in_scripts.c"

extern Sint32      PaletteCycleTick;

// Restarts the palette cycle at the given tick.
static inline void scPaletteCycleSetTick(Sint32 value)
{
    PaletteCycleTick = value;
}

#include "shared/palette_cycle_step.c"
#include "shared/jupiter_lighthouse_load_palettes.c"
#include "shared/actor_raise_from_metatile.c"
#include "shared/whirlwind_carry_leader.c"
#include "shared/position_flat_distance.c"

extern Sint32 WhirlwindEndScript[];
// These rooms read the metatile behavior back as a whole Sint32; the field
// defines it returning a Uint8.
Sint32        fdMapGridGetMetatileBehavior(Sint32 x, Sint32 z, Sint32 layer);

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

// Unused here: nothing in the room sets it as an actor's update.
#include "shared/actor_emit_smoke.c"

// Unused here: the aerie's angels and lid are not in this room.
#include "shared/jupiter_lighthouse_place_raised_actors.c"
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

extern Uint32 FieldEffectShortScript[];
extern Uint32 FieldEffectMediumScript[];

// clang-format off
#include "shared/field_effect_duration_scripts.c"

#include "shared/scene_entrances_default.c"

Uint32 SceneExits[] = {
    SCENE_EXITS(JupiterLighthouseLockedDoors),
    SCENE_EXIT(JUPITER_LIGHTHOUSE_LOCKED_DOORS_TO_JUPITER_LIGHTHOUSE_UPPER_HALL,
               JupiterLighthouseUpperHall,
               JUPITER_LIGHTHOUSE_UPPER_HALL_FROM_JUPITER_LIGHTHOUSE_LOCKED_DOORS),
    SCENE_EXIT(JUPITER_LIGHTHOUSE_LOCKED_DOORS_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_NORTH,
               JupiterLighthouseSideHalls,
               JUPITER_LIGHTHOUSE_SIDE_HALLS_FROM_JUPITER_LIGHTHOUSE_LOCKED_DOORS_NORTH),
    SCENE_EXIT(WAY_STAIRS_ROOM_WEST_TO_RED_DOOR, JupiterLighthouseLockedDoors,
               WAY_RED_DOOR_TO_STAIRS_ROOM_WEST),
    SCENE_EXIT(WAY_RED_DOOR_TO_STAIRS_ROOM_WEST, JupiterLighthouseLockedDoors,
               WAY_STAIRS_ROOM_WEST_TO_RED_DOOR),
    SCENE_EXIT(WAY_STAIRS_ROOM_TO_BEAM_ROOM, JupiterLighthouseLockedDoors,
               WAY_BEAM_ROOM_TO_STAIRS_ROOM),
    SCENE_EXIT(WAY_BEAM_ROOM_TO_STAIRS_ROOM, JupiterLighthouseLockedDoors,
               WAY_STAIRS_ROOM_TO_BEAM_ROOM),
    SCENE_EXIT(WAY_STAIRS_ROOM_EAST_TO_BLUE_DOOR, JupiterLighthouseLockedDoors,
               WAY_BLUE_DOOR_TO_STAIRS_ROOM_EAST),
    SCENE_EXIT(WAY_BLUE_DOOR_TO_STAIRS_ROOM_EAST, JupiterLighthouseLockedDoors,
               WAY_STAIRS_ROOM_EAST_TO_BLUE_DOOR),
    SCENE_EXIT(JUPITER_LIGHTHOUSE_LOCKED_DOORS_TO_JUPITER_LIGHTHOUSE_TERRACES_WEST,
               JupiterLighthouseTerraces,
               JUPITER_LIGHTHOUSE_TERRACES_FROM_JUPITER_LIGHTHOUSE_LOCKED_DOORS_WEST),
    SCENE_EXIT(JUPITER_LIGHTHOUSE_LOCKED_DOORS_TO_JUPITER_LIGHTHOUSE_TERRACES_EAST,
               JupiterLighthouseTerraces,
               JUPITER_LIGHTHOUSE_TERRACES_FROM_JUPITER_LIGHTHOUSE_LOCKED_DOORS_EAST),
    SCENE_EXIT(WAY_ONTO_BEAM_TOP,
               JupiterLighthouseLockedDoors,
               JUPITER_LIGHTHOUSE_LOCKED_DOORS_FROM_JUPITER_LIGHTHOUSE_CENTRAL_ROOM),
    SCENE_EXIT(JUPITER_LIGHTHOUSE_LOCKED_DOORS_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHWEST,
               JupiterLighthouseSideHalls,
               JUPITER_LIGHTHOUSE_SIDE_HALLS_FROM_JUPITER_LIGHTHOUSE_LOCKED_DOORS_SOUTHWEST),
    SCENE_EXIT(JUPITER_LIGHTHOUSE_LOCKED_DOORS_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHEAST,
               JupiterLighthouseSideHalls,
               JUPITER_LIGHTHOUSE_SIDE_HALLS_FROM_JUPITER_LIGHTHOUSE_LOCKED_DOORS_SOUTHEAST),
    SCENE_EXITS_END,
};

ACTOR_PLACE ActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_BALANCE_PLATFORM, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    488, 0, 136, FACING_SOUTHEAST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_BALANCE_PLATFORM, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    520, 0, 136, FACING_EAST,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_BALANCE_PLATFORM, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    472, 0, 168, FACING_EAST,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_BALANCE_PLATFORM, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    536, 0, 168, FACING_EAST,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_BALANCE_PLATFORM, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    488, 0, 200, FACING_EAST,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_BALANCE_PLATFORM, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    520, 0, 200, FACING_EAST,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_BALANCE_PLATFORM, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    -8, 0, -8, FACING_EAST,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_BALANCE_PLATFORM, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    152, 0, 520, FACING_EAST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_BALANCE_PLATFORM, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    200, 0, 520, FACING_SOUTHEAST,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_BALANCE_PLATFORM, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    264, 0, 520, FACING_EAST,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_BALANCE_PLATFORM, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    296, 0, 520, FACING_EAST,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_UNSEEN_MARKER, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    BEAM_X, 0, BEAM_Z, FACING_EAST, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

CUE SceneCues[] = {
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     JUPITER_LIGHTHOUSE_LOCKED_DOORS_TO_JUPITER_LIGHTHOUSE_UPPER_HALL, CONDITION_ALWAYS,
     JUPITER_LIGHTHOUSE_LOCKED_DOORS_TO_JUPITER_LIGHTHOUSE_UPPER_HALL},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     JUPITER_LIGHTHOUSE_LOCKED_DOORS_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_NORTH, CONDITION_ALWAYS,
     JUPITER_LIGHTHOUSE_LOCKED_DOORS_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_NORTH},
    {CUE_EXIT, WAY_STAIRS_ROOM_WEST_TO_RED_DOOR,
     CONDITION_ALWAYS, WAY_STAIRS_ROOM_WEST_TO_RED_DOOR},
    {CUE_EXIT, WAY_RED_DOOR_TO_STAIRS_ROOM_WEST,
     CONDITION_ALWAYS, WAY_RED_DOOR_TO_STAIRS_ROOM_WEST},
    {CUE_EXIT, WAY_STAIRS_ROOM_TO_BEAM_ROOM,
     CONDITION_ALWAYS, WAY_STAIRS_ROOM_TO_BEAM_ROOM},
    {CUE_EXIT, WAY_BEAM_ROOM_TO_STAIRS_ROOM,
     CONDITION_ALWAYS, WAY_BEAM_ROOM_TO_STAIRS_ROOM},
    {CUE_EXIT, WAY_STAIRS_ROOM_EAST_TO_BLUE_DOOR,
     CONDITION_ALWAYS, WAY_STAIRS_ROOM_EAST_TO_BLUE_DOOR},
    {CUE_EXIT, WAY_BLUE_DOOR_TO_STAIRS_ROOM_EAST,
     CONDITION_ALWAYS, WAY_BLUE_DOOR_TO_STAIRS_ROOM_EAST},
    {CUE_EXIT,
     JUPITER_LIGHTHOUSE_LOCKED_DOORS_TO_JUPITER_LIGHTHOUSE_TERRACES_WEST, CONDITION_ALWAYS,
     JUPITER_LIGHTHOUSE_LOCKED_DOORS_TO_JUPITER_LIGHTHOUSE_TERRACES_WEST},
    {CUE_EXIT,
     JUPITER_LIGHTHOUSE_LOCKED_DOORS_TO_JUPITER_LIGHTHOUSE_TERRACES_EAST, CONDITION_ALWAYS,
     JUPITER_LIGHTHOUSE_LOCKED_DOORS_TO_JUPITER_LIGHTHOUSE_TERRACES_EAST},
    {CUE_EXIT, WAY_ONTO_BEAM_TOP, CONDITION_ALWAYS, WAY_ONTO_BEAM_TOP},
    {CUE_EXIT,
     JUPITER_LIGHTHOUSE_LOCKED_DOORS_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHWEST, CONDITION_ALWAYS,
     JUPITER_LIGHTHOUSE_LOCKED_DOORS_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHWEST},
    {CUE_EXAMINE,
     METATILE_BEHAVIOR_RED_DOOR, FLAG_RED_DOOR_OPENED,
     SCRIPT_REF(scJupiterLighthouseTryLockedDoor)},
    {CUE_EXAMINE,
     METATILE_BEHAVIOR_BLUE_DOOR, FLAG_BLUE_DOOR_OPENED,
     SCRIPT_REF(scJupiterLighthouseTryLockedDoor)},
    {USE_ITEM(ITEM_RED_KEY),
     METATILE_BEHAVIOR_RED_DOOR, FLAG_RED_DOOR_OPENED,
     SCRIPT_REF(scJupiterLighthouseUseRedKey)},
    {USE_ITEM(ITEM_BLUE_KEY),
     METATILE_BEHAVIOR_BLUE_DOOR, FLAG_BLUE_DOOR_OPENED,
     SCRIPT_REF(scJupiterLighthouseUseBlueKey)},
    {PSYNERGY_ANYWHERE(ABILITY_REVEAL, PSYNERGY_PHASE_ACTS),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scJupiterLighthouseRevealThePassage)},
    {PSYNERGY_ANYWHERE(ABILITY_REVEAL, PSYNERGY_PHASE_FADES),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scJupiterLighthouseHideThePassage)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_BRIDGE_BLOCK, CONDITION_ALWAYS,
     SCRIPT_REF(scJupiterLighthouseStartMovingBlock)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_BRIDGE_BLOCK, CONDITION_ALWAYS,
     SCRIPT_REF(scJupiterLighthouseFinishMovingBlock)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_CYCLONE, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_RED_DOOR_TELEPORTER, CONDITION_ALWAYS,
     SCRIPT_REF(scJupiterLighthouseLeaveByRedDoorCyclone)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_CYCLONE, PSYNERGY_PHASE_ACTS),
     METATILE_BEHAVIOR_BLUE_DOOR_TELEPORTER, CONDITION_ALWAYS,
     SCRIPT_REF(scJupiterLighthouseLeaveByBlueDoorCyclone)},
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

#undef FLAG_RED_DOOR_OPENED
#undef FLAG_BLUE_DOOR_OPENED
#undef FLAG_BRIDGE_BLOCK_RAISED

void scLeaderCenterInMetatile(void);
void scCrackedTileCrack(METATILE_TARGET *table, METATILE_TARGET_ENTRY *entry);

extern const Sint32 *FieldEffectDurationScripts[];

#define EFFECT_SET_MODE   fdActorSelectAnimation
#define EFFECT_SET_SCRIPT fdActorStartScript
#include "shared/field_effect_spawn.c"

#define METATILE_PUSH_SLOT_ENTRY syOAMAddSpriteAtDepthClamped
#include "shared/cracked_tile_mask.c"
#include "shared/cracked_tile_find.c"
#include "shared/leader_center_in_metatile.c"
#include "shared/cracked_tile_crack.c"
#include "shared/cracked_tile_fall.c"
#include "../field/field_effect_advance_motion.c"

#undef METATILE_PUSH_SLOT_ENTRY

#include "shared/cracked_tile_drop_in.c"

void syGameFlagSetByte(Sint32 flag, Sint32 value);

#include "shared/cracked_tile_step.c"
#include "shared/cracked_tile_place_landing.c"
