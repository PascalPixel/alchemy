// Jupiter Lighthouse's central room, and north of it the room of the five grey
// blocks. In the middle of the central room a beam of light rises from a purple
// pedestal between four winged statues, pink sparks circling it. Felix comes
// back here from the east ledge: he pushes the energy block off the ledge,
// drops after it and pushes it into the gap at the head of the path at metatile
// (20, 39), and the path lights up to a purple Hover pad
// (scJupiterLighthouseDropEnergyBlock). Hovering from there, he floats west
// into the beam, which carries him up to the room of the locked doors
// (scJupiterLighthouseRideTheBeam). Two purple Cyclone pads by the doorway
// north of the beam whirl him up onto the high ledge, towards the stairs, or
// back down (scJupiterLighthouseCycloneLiftsLeader,
// scJupiterLighthouseCycloneDropsLeader). In the north room, once the
// lighthouse is activated, four of the five grey blocks hover over their
// sockets, and the rightmost, Moved one metatile west onto the empty socket,
// rises to join them as a bridge to the room's east side
// (scJupiterLighthouseRaiseSocketBlock).

// This file declares fdMapGridGetMetatileBehavior its own way, below.
#define OWN_fdMapGridGetMetatileBehavior

#include "field/field_engine.h"
#include "game/game.h"
#include "field/field_effect.h"
#include "scene/scene.h"
#include "field/script_inline.h"
#include "macros.h"
#include "field/call.h"
#include "scene/jupiter_lighthouse_aerie.h"
#include "field/actor_script.h"
#include "scene/lighthouse_palettes.h"

// The energy block lies in its gap, lighting the path.
#define FLAG_CENTRAL_ROOM_ENERGY_BLOCK_IN_GAP 0xa02
// The fifth grey block, Moved onto the empty socket, has risen to hover over
// it.
#define FLAG_CENTRAL_ROOM_SOCKET_BLOCK_RAISED 0xa03

// The room's actors, numbering the rows of ActorPlacements.
typedef enum JUPITER_LIGHTHOUSE_CENTRAL_ROOM_ACTOR_ID
{
    ACTOR_FIRST_HOVERING_BLOCK = ACTOR_FIRST_PLACED, // The four grey blocks
                                                     // that hover over their
                                                     // sockets once the
                                                     // lighthouse is activated,
                                                     // west to east.
    ACTOR_LAST_HOVERING_BLOCK  = ACTOR_FIRST_HOVERING_BLOCK + 3,
    ACTOR_SOCKET_BLOCK,                              // The fifth, east of the
                                                     // row's empty socket.
    // The four winged statues round the beam.
    ACTOR_NORTHWEST_STATUE,
    ACTOR_NORTHEAST_STATUE,
    ACTOR_SOUTHWEST_STATUE,
    ACTOR_SOUTHEAST_STATUE,
    ACTOR_ENERGY_BLOCK // The block on the east ledge, which lights the path
                       // from the gap below.
} JUPITER_LIGHTHOUSE_CENTRAL_ROOM_ACTOR_ID;

// The gap at the head of the path below the east ledge, which the energy block
// fills.
#define CENTRAL_ROOM_GAP_METATILE_X 20
#define CENTRAL_ROOM_GAP_METATILE_Z 39

// The energy block's glow, a picture of FieldPathGlowTiles: the lit channel of
// a straight north-south path piece.
enum
{
    GLOW_PATH_NORTH_SOUTH = 0
};

// The empty socket at the east end of the grey blocks' row.
#define CENTRAL_ROOM_EMPTY_SOCKET_METATILE_X 18
#define CENTRAL_ROOM_EMPTY_SOCKET_METATILE_Z 6

// The ways between the central room and the room of the grey blocks north of
// it, by the arched doorways at the central room's west and east ends,
// metatiles (5, 37) and (21, 37), and the passages up into the north room's
// south-west and south-east corners, metatiles (6, 17) and (22, 17). A way's
// exit, the metatile that takes it and the entrance at its mouth share its
// number, so the way back is the entrance the exit leads to.
typedef enum JUPITER_LIGHTHOUSE_CENTRAL_ROOM_WAY
{
    WAY_CENTRAL_ROOM_WEST_TO_NORTH_ROOM = 2,
    WAY_NORTH_ROOM_TO_CENTRAL_ROOM_WEST,
    WAY_CENTRAL_ROOM_EAST_TO_NORTH_ROOM,
    WAY_NORTH_ROOM_TO_CENTRAL_ROOM_EAST
} JUPITER_LIGHTHOUSE_CENTRAL_ROOM_WAY;

// The room's own metatile behaviors.
typedef enum JUPITER_LIGHTHOUSE_CENTRAL_ROOM_METATILE_BEHAVIOR
{
    // The beam's floor, metatiles (12, 40) to (14, 42).
    METATILE_BEHAVIOR_BEAM = 20
} JUPITER_LIGHTHOUSE_CENTRAL_ROOM_METATILE_BEHAVIOR;

// The pink sparks that circle the beam.
#define BEAM_PARTICLES  22
// The steps the beam lifts a leader, 3 pixels every other tick, before the room
// of locked doors takes over.
#define BEAM_RIDE_STEPS 110

void scActorRaiseFromMetatile(Sint32 id);

void scLightSpritesInitPathGlows(void);

void scLightSpritesAdd(Sint32 id, Sint32 value);

EFFECT_SPR JupiterLighthouseGlowSprite BSS_DATA ALIGNED(16);
// Where the glow over the Cyclone pad in use stands.
Sint32                       JupiterLighthouseGlowPosition[3] BSS_DATA;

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

// These rooms read the metatile behavior back as a whole Sint32; the field
// defines it returning a Uint8.
Sint32 fdMapGridGetMetatileBehavior(Sint32 x, Sint32 z, Sint32 layer);
Sint32 scPosFlatDistance(FIXED *a, FIXED *b);

void   scLeaderCenterInMetatile(void);

// The Cyclone pads' metatiles, which are also the cues their Psynergy raises
// (FIELD_STATE.raisedCue): the west pad at metatile (9, 36) and the east one at
// metatile (16, 35), with Felix below the ledge or (as copied in for the
// ledge's layer) on it.
enum
{
    CUE_CYCLONE_UP_WEST = 30,
    CUE_CYCLONE_UP_EAST,
    CUE_CYCLONE_DOWN_WEST,
    CUE_CYCLONE_DOWN_EAST
};

void          scJupiterLighthouseCycloneUpOnWestPad(void);
void          scJupiterLighthouseCycloneUpOnEastPad(void);

void          scJupiterLighthouseCycloneDownOnEastPad(void);

void          scJupiterLighthouseRideTheBeam(void);

void          scJupiterLighthouseStartHover(void);

void          scJupiterLighthouseEndHover(void);

extern Uint32 FieldEffectShortScript[];
extern Uint32 FieldEffectMediumScript[];
extern Uint32 FieldEffectLongScript[];

void          fdEffectSpriteInitWithFadeOverlayBlended(EFFECT_SPR *sprite,
                                                       Sint32      pivotX,
                                                       Sint32      pivotY,
                                                       Uint32      attributes);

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

// Lets Cyclone on either pad take Felix the other way from where he stands: on
// the high ledge it carries him down, below it lifts him up.
void scJupiterLighthouseSetCyclonePadsForLeader(void)
{
    ACTOR *actor;

    actor = fdActorGet(MainRoutineStateWork.leaderActorId);
    if (actor->layer == MAPGRID_LAYER_MIDDLE)
    {
        scFieldMapGridSetMetatileBehavior(toFIXED(144),
                                          toFIXED(576),
                                          MAPGRID_LAYER_OVERHEAD,
                                          METATILE_BEHAVIOR_CYCLONE_CARRY);
        scFieldMapGridSetMetatileBehavior(toFIXED(256),
                                          toFIXED(560),
                                          MAPGRID_LAYER_OVERHEAD,
                                          METATILE_BEHAVIOR_CYCLONE_CARRY);
    }
    else
    {
        scFieldMapGridSetMetatileBehavior(toFIXED(144),
                                          toFIXED(576),
                                          MAPGRID_LAYER_OVERHEAD,
                                          METATILE_BEHAVIOR_CYCLONE_LIFT);
        scFieldMapGridSetMetatileBehavior(toFIXED(256),
                                          toFIXED(560),
                                          MAPGRID_LAYER_OVERHEAD,
                                          METATILE_BEHAVIOR_CYCLONE_LIFT);
    }
}

// An event: draws the glow over the Cyclone pad in use.
void scJupiterLighthouseDrawGlow(void)
{
    fdEffectSpriteDrawAtWorldXYZ((Sint32)&JupiterLighthouseGlowSprite,
                                 JupiterLighthouseGlowPosition[0],
                                 JupiterLighthouseGlowPosition[1],
                                 JupiterLighthouseGlowPosition[2]);
}

// Felix casts Cyclone standing on a purple pad up on the high ledge north of
// the beam (`kind` says the west or east pad): he sinks, and a whirlwind spins
// him down to the pad on the floor below.
void scJupiterLighthouseCycloneDropsLeader(Sint32 kind)
{
    Sint32  owner  = MainRoutineStateWork.leaderActorId;
    ACTOR  *leader = fdActorGet(owner);
    ACTOR  *effect;
    Sint32  frame;
    Sint32 *target;

    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    target = JupiterLighthouseGlowPosition;
    if (kind == CUE_CYCLONE_DOWN_WEST)
    {
        target[0] = toFIXED(136);
        target[1] = toFIXED(144);
        target[2] = toFIXED(592);
    }
    else
    {
        target[0] = toFIXED(248);
        target[1] = toFIXED(144);
        target[2] = toFIXED(576);
    }
    sySetTickEvent(scJupiterLighthouseDrawGlow, EVENT_PASS_TICK);
    scScriptCameraFollowActor(owner, 1);
    for (frame = 0; frame < 36; frame++)
    {
        leader->y.fixed += -toFIXED(1);
        sySynch(1);
    }
    leader->scaleX = toFIXED(1);
    leader->scaleY = toFIXED(1);
    effect         = fdActorSpawn(
        SPRITE_WHIRLWIND, leader->x.fixed, leader->y.fixed, leader->z.fixed);
    fdActorSelectAnimation(effect, 2);
    effect->scaleX                          = toFIXED(3) / 2;
    effect->scaleY                          = toFIXED(1);
    ((FIELD_SPR *)effect->sprite)->priority = 1;
    while (leader->y.fixed > toFIXED(32))
    {
        leader->y.fixed += -toFIXED(1);
        leader->facing  += DEGtoANG(45);
        effect->x.fixed  = leader->x.fixed;
        effect->y.fixed  = leader->y.fixed + -toFIXED(6);
        effect->z.fixed  = leader->z.fixed;
        sySynch(1);
    }
    fdActorSelectAnimation(effect, 6);
    for (frame = 0; frame < 15; frame++)
    {
        leader->facing += DEGtoANG(45);
        sySynch(1);
    }
    fdActorRelease(effect);
    fdActorSetSpriteFlags(fdActorGet(owner), SPRITE_FLAG_SHADOW);
    leader->facing      = FACING_SOUTH;
    leader->layer       = MAPGRID_LAYER_GROUND;
    leader->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    scFieldCloseEvent(scJupiterLighthouseDrawGlow);
    scJupiterLighthouseSetCyclonePadsForLeader();
    fdScriptEnd();
}

// Felix casts Cyclone standing on a purple pad north of the beam's winged
// statues, the west one at metatile (9, 36) or the east one at metatile (16,
// 35) (`kind` says which): a whirlwind spins him up the wall, the camera rising
// with him, and he vanishes into it and reappears small on the pad on the high
// ledge 144 pixels above, growing back to his size.
void scJupiterLighthouseCycloneLiftsLeader(Sint32 kind)
{
    Sint32  owner  = MainRoutineStateWork.leaderActorId;
    ACTOR  *leader = fdActorGet(owner);
    ACTOR  *effect;
    Sint32 *target;
    Sint32  frame;

    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    target = JupiterLighthouseGlowPosition;
    if (kind == CUE_CYCLONE_UP_WEST)
    {
        target[0] = toFIXED(136);
        target[1] = toFIXED(144);
        target[2] = toFIXED(592);
    }
    else
    {
        target[0] = toFIXED(248);
        target[1] = toFIXED(144);
        target[2] = toFIXED(576);
    }
    sySetTickEvent(scJupiterLighthouseDrawGlow, EVENT_PASS_TICK);
    scScriptCameraFollowActor(owner, 1);
    leader->scaleX = toFIXED(1);
    leader->scaleY = toFIXED(1);
    effect         = fdActorSpawn(
        SPRITE_WHIRLWIND, leader->x.fixed, leader->y.fixed, leader->z.fixed);
    fdActorSelectAnimation(effect, 2);
    effect->scaleX                          = toFIXED(3) / 2;
    effect->scaleY                          = toFIXED(1);
    ((FIELD_SPR *)effect->sprite)->priority = 1;
    while (leader->y.fixed < toFIXED(108))
    {
        leader->y.fixed += toFIXED(1);
        leader->facing  += DEGtoANG(45);
        effect->x.fixed  = leader->x.fixed;
        effect->y.fixed  = leader->y.fixed + -toFIXED(6);
        effect->z.fixed  = leader->z.fixed;
        sySynch(1);
    }
    leader->scaleX = 0;
    effect->scaleX = 0;
    while (leader->y.fixed < toFIXED(144))
    {
        leader->y.fixed += toFIXED(1);
        effect->y.fixed += toFIXED(1);
        sySynch(1);
    }
    effect->scaleX = toFIXED(1) / 2;
    effect->scaleY = toFIXED(3) / 4;
    for (frame = 0; frame < 32; frame++)
    {
        effect->scaleX += toFIXED(1) / 32;
        effect->scaleY += toFIXED(1) / 128;
        sySynch(1);
    }
    effect->scaleX = toFIXED(3) / 2;
    effect->scaleY = toFIXED(1);
    fdActorSelectAnimation(effect, 6);
    leader->scaleX = toFIXED(3) / 8;
    leader->scaleY = toFIXED(3) / 8;
    for (frame = 0; frame < 20; frame++)
    {
        leader->facing += DEGtoANG(45);
        leader->scaleX += toFIXED(1) / 32;
        leader->scaleY  = leader->scaleX;
        sySynch(1);
    }
    fdActorRelease(effect);
    fdActorSetSpriteFlags(fdActorGet(owner), SPRITE_FLAG_SHADOW);
    leader->facing       = FACING_SOUTH;
    leader->layer        = MAPGRID_LAYER_MIDDLE;
    leader->motionFlags  = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    leader->y.fixed      = toFIXED(144);
    leader->groundHeight = toFIXED(144);
    scFieldCloseEvent(scJupiterLighthouseDrawGlow);
    scJupiterLighthouseSetCyclonePadsForLeader();
    fdScriptEnd();
}

// Felix casts Cyclone on the west pad below the ledge, metatile (9, 36).
// Nothing is seen yet: Cyclone is told to leave him on the pad (sceneVariant 1)
// rather than sweep him up itself, and the room's own whirlwind lifts him to
// the ledge (scJupiterLighthouseCycloneLiftsLeader).
void scJupiterLighthouseCycloneUpOnWestPad(void)
{
    FIELD_STATE        *event  = RamHeapSlots->fieldState;
    FIELD_EFFECT_STATE *effect = RamHeapSlots->fieldEffectState;

    event->raisedCue           = CUE_CYCLONE_UP_WEST;
    effect->sceneVariant       = 1;
}

// Felix casts Cyclone on the east pad below the ledge, metatile (16, 35); as on
// the west pad, the room's own whirlwind lifts him.
void scJupiterLighthouseCycloneUpOnEastPad(void)
{
    FIELD_STATE        *event  = RamHeapSlots->fieldState;
    FIELD_EFFECT_STATE *effect = RamHeapSlots->fieldEffectState;

    event->raisedCue           = CUE_CYCLONE_UP_EAST;
    effect->sceneVariant       = 1;
}

// Felix casts Cyclone on the west pad up on the ledge. Nothing is seen yet; the
// whirlwind that takes him down follows
// (scJupiterLighthouseCycloneDropsLeader).
void scJupiterLighthouseCycloneDownOnWestPad(void)
{
    FieldStateWork->raisedCue = CUE_CYCLONE_DOWN_WEST;
}

// Felix casts Cyclone on the east pad up on the ledge. Nothing is seen yet; the
// whirlwind that takes him down follows.
void scJupiterLighthouseCycloneDownOnEastPad(void)
{
    FieldStateWork->raisedCue = CUE_CYCLONE_DOWN_EAST;
}

// Felix floats into the beam of light in the middle of the room while Hovering,
// over metatiles (12,
// 40) to (14, 42): he is drawn to its center and rises up it, spinning, to the
//     room of the locked
// doors. Walking onto the beam's floor without Hover (less than 32 pixels up)
// does nothing.
void scJupiterLighthouseRideTheBeam(void)
{
    ACTOR *actor = fdActorGet(MainRoutineStateWork.leaderActorId);
    Sint32 i;
    Sint32 angle;
    FIXED  y;

    y = actor->y.fixed;
    if (y >= toFIXED(32))
    {
        fdActorSetSpeed(MainRoutineStateWork.leaderActorId, 2);
        scFieldActorSetSpritePriority(MainRoutineStateWork.leaderActorId, 1);
        fdActorWalkTo(MainRoutineStateWork.leaderActorId, 216, 680);
        fdActorSetAnimationSpeed(actor, ANIM_STEP_NORMAL * 4);
        actor->motionFlags = 0;
        for (i = 0; i < BEAM_RIDE_STEPS; i++)
        {
            actor->y.fixed += toFIXED(3);
            angle           = actor->facing;
            angle          += TRIG_TURN * 3 / 32;
            actor->facing   = angle;
            sySynch(2);
        }
        scFieldScriptSetExitRequest(
            JUPITER_LIGHTHOUSE_CENTRAL_ROOM_TO_JUPITER_LIGHTHOUSE_LOCKED_DOORS);
    }
}

// Nothing visible happens as Felix starts to push the energy block on the east
// ledge, by walking into it or with Move. The block stops following the ground
// while it slides, and it and Felix are raised a step in the sprites' drawing
// order (`scFieldActorSetSpritePriority`) for the push.
void scJupiterLighthousePushEnergyBlock(Sint32 unused, Sint32 id)
{
    fdActorGet(id)->motionFlags = 0;
    scFieldActorSetSpritePriority(id, 1);
    scFieldActorSetSpritePriority(MainRoutineStateWork.leaderActorId, 1);
}

// The energy block lands with a thump when Felix pushes it off the east ledge.
// Pushed on into the gap at the head of the path below, metatile (20, 39), it
// fills the gap and the path lights up a stretch at a time, with a sound each,
// down to the purple Hover pad at its end, metatile (21, 41).
void scJupiterLighthouseDropEnergyBlock(Sint32 unused, Sint32 id)
{
    ACTOR              *actor = fdActorGet(id);
    MAIN_ROUTINE_STATE *party;
    Sint32              frame;

    actor->motionFlags             = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    fdActorGet(id)->priorityFlags |= ACTOR_PRIORITY_AUTOMATIC;
    party                          = &MainRoutineStateWork;
    fdActorGet(party->leaderActorId)->priorityFlags |= ACTOR_PRIORITY_AUTOMATIC;
    if (FIELD_METATILE(actor->x.fixed) == CENTRAL_ROOM_GAP_METATILE_X
        && FIELD_METATILE(actor->z.fixed) == CENTRAL_ROOM_GAP_METATILE_Z)
        scFieldActorSetSpritePriority(id, 3);
    if (actor->groundHeight
        != fdMapGetTerrainHeight(actor->layer, actor->x.fixed, actor->z.fixed))
    {
        sySynch(2);
        for (frame = 0;
             frame <= 29
             && (actor->y.fixed > actor->groundHeight || actor->velocityY != 0);
             frame++)
            sySynch(1);
        fdScriptPlaySound(SE_THUMP);
    }
    if (FIELD_METATILE(actor->x.fixed) == CENTRAL_ROOM_GAP_METATILE_X
        && FIELD_METATILE(actor->z.fixed) == CENTRAL_ROOM_GAP_METATILE_Z)
    {
        fdScriptSetFlag(FLAG_CENTRAL_ROOM_ENERGY_BLOCK_IN_GAP);
        fdActorSetSpriteFlags(fdActorGet(id), 0);
        scFieldActorSetSpritePriority(id, 3);
        fdActorSetPos(id, 0, 0);
        // The filled gap, its picture kept at metatile (28, 39) just past the
        // room's east edge; then the path lit a stretch at a time from the gap
        // down to the Hover pad, on the middle layer, whose metatiles the map
        // keeps from column 64 on (column 84 is the gap's column 20).
        fdMapGridCopyMetatileAttributes(28,
                                        39,
                                        1,
                                        1,
                                        CENTRAL_ROOM_GAP_METATILE_X,
                                        CENTRAL_ROOM_GAP_METATILE_Z);
        fdMapGridCopyMetatilesLayered(28,
                                      39,
                                      1,
                                      1,
                                      CENTRAL_ROOM_GAP_METATILE_X,
                                      CENTRAL_ROOM_GAP_METATILE_Z);
        fdMapGridCopyMetatilesLayered(92, 39, 1, 1, 84, 39);
        scFieldScriptWait(30);
        fdScriptPlaySound(SE_MAP_TRANSITION);
        fdMapGridCopyMetatilesLayered(92, 40, 1, 1, 84, 40);
        scFieldScriptWait(20);
        fdScriptPlaySound(SE_MAP_TRANSITION);
        fdMapGridCopyMetatilesLayered(92, 41, 1, 1, 84, 41);
        scFieldScriptWait(20);
        fdScriptPlaySound(SE_MAP_TRANSITION);
        fdMapGridCopyMetatilesLayered(93, 41, 1, 1, 85, 41);
        scFieldMapGridSetMetatileBehavior(toFIXED(336),
                                          toFIXED(656),
                                          MAPGRID_LAYER_OVERHEAD,
                                          METATILE_BEHAVIOR_HOVER);
    }
}

// Nothing visible happens as Move takes hold of the rightmost of the five grey
// blocks in the north room; its sprite's drawing order is set
// (`fdActorSetSpritePriority`) for the slide onto the empty socket.
void scJupiterLighthouseMoveSocketBlock(Sint32 unused, Sint32 id)
{
    fdActorSetSpritePriority(id, 2);
}

// The rightmost grey block in the north room, Moved one metatile west onto the
// empty socket at metatile (18, 6) once the lighthouse is activated, rises to
// hover in line with the other four, a bridge to the room's east side.
void scJupiterLighthouseRaiseSocketBlock(Sint32 unused, Sint32 id)
{
    ACTOR *actor = fdActorGet(id);
    Sint32 frame;

    if (fdScriptGetFlag(FLAG_JUPITER_LIGHTHOUSE_ACTIVATED)
        && FIELD_METATILE(actor->x.fixed)
               == CENTRAL_ROOM_EMPTY_SOCKET_METATILE_X
        && FIELD_METATILE(actor->z.fixed)
               == CENTRAL_ROOM_EMPTY_SOCKET_METATILE_Z)
    {
        actor->motionFlags = 0;
        for (frame = 0; frame < 16; frame++)
        {
            actor->y.fixed += toFIXED(2);
            sySynch(1);
        }
        scActorRaiseFromMetatile(id);
        fdScriptSetFlag(FLAG_CENTRAL_ROOM_SOCKET_BLOCK_RAISED);
    }
}

// Nothing visible happens when Felix starts to Hover anywhere in the room; the
// central room's east doorway, metatile (21, 37), is walled off while he
// floats, so that he cannot drift out through it.
void scJupiterLighthouseStartHover(void)
{
    MAIN_ROUTINE_STATE *party = &MainRoutineStateWork;

    if (party->movementMode == LEADER_MOVEMENT_HOVER)
        scFieldMapGridSetMetatileBehavior(toFIXED(336),
                                          toFIXED(592),
                                          MAPGRID_LAYER_GROUND,
                                          METATILE_BEHAVIOR_WALL);
}

// Nothing visible happens when Felix's Hover ends; the central room's east
// doorway leads out again.
void scJupiterLighthouseEndHover(void)
{
    fdMapGridSetMetatileBehavior(toFIXED(336),
                                 toFIXED(592),
                                 MAPGRID_LAYER_GROUND,
                                 WAY_CENTRAL_ROOM_EAST_TO_NORTH_ROOM);
}

const CUE *scGetCues(void)
{
    return SceneCues;
}

// A spark's update: it circles the beam at its own speed, rising until it
// reaches the top and starts again from the floor, in front of the beam on the
// near half of the circle and behind it on the far half.
void scJupiterLighthouseCircleTheBeam(ACTOR *actor)
{
    Sint16 angle  = actor->beamAngle;
    Sint16 height = actor->beamClimb;

    SET_ACTOR_POSITION(actor,
                       syMulFX(syCos(angle), actor->speedLimit) + toFIXED(214),
                       (height * toFIXED(3)) + toFIXED(8),
                       toFIXED(680));
    // Back at the floor, the spark's animation starts over; past 340 pixels up
    // it goes back down.
    if (actor->beamClimb == 0)
        fdActorSelectAnimation(actor, 7);
    if (actor->y.fixed > toFIXED(340))
        actor->beamClimb = -1;
    if (sySin(angle) < 0)
        ((FIELD_SPR *)actor->sprite)->priority = 1;
    else
        ((FIELD_SPR *)actor->sprite)->priority = 2;
    actor->timer += actor->acceleration;
    actor->beamClimb++;
}

// Places the pink sparks round the beam, each circling it at a random speed and
// radius, each risen five ticks' climb above the one before.
void scJupiterLighthouseSpawnBeamParticles(void)
{
    Sint32 i;
    Sint32 phase;
    ACTOR *actor;

    for (i = 0, phase = 0; i != BEAM_PARTICLES; i++, phase += 5)
    {
        actor                = (scFieldActorCreate(SPRITE_PARTICLE, 0, 0, 0));
        actor->motionFlags   = 0;
        actor->priorityFlags = 0;
        actor->speedLimit    = (syRandom() << 2) + toFIXED(6);
        actor->acceleration  = syRandomBelow(2048) + DEGtoANG(45) / 4;
        actor->update        = scJupiterLighthouseCircleTheBeam;
        actor->beamAngle     = syRandom();
        actor->beamClimb     = phase;
        fdActorSetSpriteFlags(actor, 0);
        scFieldActorSetSpriteColor(actor, SPRITE_COLOR_RBG);
        ((FIELD_SPR *)actor->sprite)->priority = 1;
    }
}

// Sets up the room: the beam and its sparks, the energy block (glowing until it
// lies in its gap, then gone into it with the path lit) and the grey blocks,
// hovering once the lighthouse is activated.
Sint32 scInit(void)
{
    FIELD_STATE *state = RamHeapSlots->fieldState;

    state->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
    scFieldActorSetSpritePriority(ACTOR_NORTHWEST_STATUE, 3);
    scFieldActorSetSpritePriority(ACTOR_NORTHEAST_STATUE, 3);
    IO_WRITE16(BLDCNT_TGT1_BG1 | BLDCNT_TGT1_BG2 | BLDCNT_TGT2_ALL,
               &REG_BLDCNT);
    IO_WRITE16(BLEND_ALPHA(0, 16), &REG_BLDALPHA);
    fdFadeOverlayFillTiles(0);
    Call4((void (*)())fdEffectSpriteInitWithFadeOverlayBlended,
          (Sint32)&JupiterLighthouseGlowSprite,
          0,
          0,
          OBJ_SIZE_32X32);
    scJupiterLighthouseSetCyclonePadsForLeader();
    scJupiterLighthouseSpawnBeamParticles();
    if (fdScriptGetFlag(FLAG_CENTRAL_ROOM_ENERGY_BLOCK_IN_GAP))
    {
        fdActorSetPos(ACTOR_ENERGY_BLOCK, 0, 0);
        fdMapGridCopyMetatileAttributes(28,
                                        39,
                                        1,
                                        1,
                                        CENTRAL_ROOM_GAP_METATILE_X,
                                        CENTRAL_ROOM_GAP_METATILE_Z);
        fdMapGridCopyMetatilesLayered(28,
                                      39,
                                      1,
                                      1,
                                      CENTRAL_ROOM_GAP_METATILE_X,
                                      CENTRAL_ROOM_GAP_METATILE_Z);
        fdMapGridCopyMetatilesLayered(92, 39, 2, 3, 84, 39);
        scFieldMapGridSetMetatileBehavior(toFIXED(336),
                                          toFIXED(656),
                                          MAPGRID_LAYER_OVERHEAD,
                                          METATILE_BEHAVIOR_HOVER);
    }
    else
    {
        scLightSpritesInitPathGlows();
        scLightSpritesAdd(ACTOR_ENERGY_BLOCK, GLOW_PATH_NORTH_SOUTH);
    }
    // Arriving in the north room, the leader may walk onto the hovering blocks.
    if (MainRoutineStateWork.entrance == WAY_NORTH_ROOM_TO_CENTRAL_ROOM_WEST
        || MainRoutineStateWork.entrance
               == JUPITER_LIGHTHOUSE_CENTRAL_ROOM_FROM_JUPITER_LIGHTHOUSE_SIDE_HALLS_NORTH_A
        || MainRoutineStateWork.entrance
               == JUPITER_LIGHTHOUSE_CENTRAL_ROOM_FROM_JUPITER_LIGHTHOUSE_SIDE_HALLS_NORTH_B)
        fdActorGet(MainRoutineStateWork.leaderActorId)->priorityFlags |=
            ACTOR_PRIORITY_WALKS_ON_PLATFORMS;
    if (fdScriptGetFlag(FLAG_JUPITER_LIGHTHOUSE_ACTIVATED))
    {
        scActorRaiseFromMetatile(ACTOR_FIRST_HOVERING_BLOCK);
        scActorRaiseFromMetatile(ACTOR_FIRST_HOVERING_BLOCK + 1);
        scActorRaiseFromMetatile(ACTOR_FIRST_HOVERING_BLOCK + 2);
        scActorRaiseFromMetatile(ACTOR_LAST_HOVERING_BLOCK);
    }
    if (fdScriptGetFlag(FLAG_CENTRAL_ROOM_SOCKET_BLOCK_RAISED))
    {
        fdActorSetPos(ACTOR_SOCKET_BLOCK, 296, 104);
        scActorRaiseFromMetatile(ACTOR_SOCKET_BLOCK);
    }
    return 0;
}

// Sets the scene's arrival flags and loads the lighthouse's palettes before the
// map is built. Returns 0.
Sint32 scPrepareMap(void)
{
    scSetArrivalFlags(0);
    scJupiterLighthouseLoadPalettes(LIGHTHOUSE_PALETTES_BY_FLAG);
    return 0;
}

#include "shared/scene_set_arrival_flags.c"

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
#include "shared/whirlwind_carry_leader_lower.c"
#include "shared/position_flat_distance.c"

extern Sint32 WhirlwindEndScript[];

#include "shared/whirlwind_update_lower.c"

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
#include "shared/light_sprites_add.c"

// Unused: sets the priority the lit actors' sprites are drawn at.
UNUSED void scLightSpritesSetPriority(Sint32 priority)
{
    LightSpritePriority = priority;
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
    SCENE_EXITS(JupiterLighthouseCentralRoom),
    SCENE_EXIT(JUPITER_LIGHTHOUSE_CENTRAL_ROOM_TO_JUPITER_LIGHTHOUSE_GROUND_FLOOR,
               JupiterLighthouseGroundFloor,
               JUPITER_LIGHTHOUSE_GROUND_FLOOR_FROM_JUPITER_LIGHTHOUSE_CENTRAL_ROOM),
    SCENE_EXIT(WAY_CENTRAL_ROOM_WEST_TO_NORTH_ROOM, JupiterLighthouseCentralRoom,
               WAY_NORTH_ROOM_TO_CENTRAL_ROOM_WEST),
    SCENE_EXIT(WAY_NORTH_ROOM_TO_CENTRAL_ROOM_WEST, JupiterLighthouseCentralRoom,
               WAY_CENTRAL_ROOM_WEST_TO_NORTH_ROOM),
    SCENE_EXIT(WAY_CENTRAL_ROOM_EAST_TO_NORTH_ROOM, JupiterLighthouseCentralRoom,
               WAY_NORTH_ROOM_TO_CENTRAL_ROOM_EAST),
    SCENE_EXIT(WAY_NORTH_ROOM_TO_CENTRAL_ROOM_EAST, JupiterLighthouseCentralRoom,
               WAY_CENTRAL_ROOM_EAST_TO_NORTH_ROOM),
    SCENE_EXIT(JUPITER_LIGHTHOUSE_CENTRAL_ROOM_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_NORTH_A,
               JupiterLighthouseSideHalls,
               JUPITER_LIGHTHOUSE_SIDE_HALLS_FROM_JUPITER_LIGHTHOUSE_CENTRAL_ROOM_NORTH_A),
    SCENE_EXIT(JUPITER_LIGHTHOUSE_CENTRAL_ROOM_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_NORTH_B,
               JupiterLighthouseSideHalls,
               JUPITER_LIGHTHOUSE_SIDE_HALLS_FROM_JUPITER_LIGHTHOUSE_CENTRAL_ROOM_NORTH_B),
    SCENE_EXIT(JUPITER_LIGHTHOUSE_CENTRAL_ROOM_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHWEST,
               JupiterLighthouseSideHalls,
               JUPITER_LIGHTHOUSE_SIDE_HALLS_FROM_JUPITER_LIGHTHOUSE_CENTRAL_ROOM_SOUTHWEST),
    SCENE_EXIT(JUPITER_LIGHTHOUSE_CENTRAL_ROOM_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHEAST_A,
               JupiterLighthouseSideHalls,
               JUPITER_LIGHTHOUSE_SIDE_HALLS_FROM_JUPITER_LIGHTHOUSE_CENTRAL_ROOM_SOUTHEAST_A),
    SCENE_EXIT(JUPITER_LIGHTHOUSE_CENTRAL_ROOM_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHEAST_B,
               JupiterLighthouseSideHalls,
               JUPITER_LIGHTHOUSE_SIDE_HALLS_FROM_JUPITER_LIGHTHOUSE_CENTRAL_ROOM_SOUTHEAST_B),
    SCENE_EXIT(JUPITER_LIGHTHOUSE_CENTRAL_ROOM_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTH,
               JupiterLighthouseSideHalls,
               JUPITER_LIGHTHOUSE_SIDE_HALLS_FROM_JUPITER_LIGHTHOUSE_CENTRAL_ROOM_SOUTH),
    SCENE_EXIT(JUPITER_LIGHTHOUSE_CENTRAL_ROOM_TO_JUPITER_LIGHTHOUSE_LOCKED_DOORS,
               JupiterLighthouseLockedDoors,
               JUPITER_LIGHTHOUSE_LOCKED_DOORS_FROM_JUPITER_LIGHTHOUSE_CENTRAL_ROOM),
    SCENE_EXITS_END,
};

ACTOR_PLACE ActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_BALANCE_PLATFORM, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    168, 0, 104, FACING_EAST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_BALANCE_PLATFORM, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    200, 0, 104, FACING_EAST,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_BALANCE_PLATFORM, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    232, 0, 104, FACING_EAST,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_BALANCE_PLATFORM, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    264, 0, 104, FACING_EAST,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_BALANCE_PLATFORM, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    312, 0, 104, FACING_EAST,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_WHITE_WINGS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    184, 0, 600, FACING_SOUTHWEST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_WHITE_WINGS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    248, 0, 600, FACING_SOUTHEAST,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_WHITE_WINGS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    184, 0, 728, FACING_SOUTHWEST,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_WHITE_WINGS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    248, 0, 728, FACING_SOUTHEAST,
                    TALK_FACING_KEEP, ACTOR_PLACEMENT_SHARE_PREVIOUS_SPRITE),
    ACTOR_PLACEMENT(SPRITE_STONE_BLOCK, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    376, 0, 648, FACING_SOUTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

CUE SceneCues[] = {
    {CUE_EXIT,
     JUPITER_LIGHTHOUSE_CENTRAL_ROOM_TO_JUPITER_LIGHTHOUSE_GROUND_FLOOR, CONDITION_ALWAYS,
     JUPITER_LIGHTHOUSE_CENTRAL_ROOM_TO_JUPITER_LIGHTHOUSE_GROUND_FLOOR},
    {CUE_EXIT,
     WAY_CENTRAL_ROOM_WEST_TO_NORTH_ROOM, CONDITION_ALWAYS,
     WAY_CENTRAL_ROOM_WEST_TO_NORTH_ROOM},
    {CUE_EXIT,
     WAY_NORTH_ROOM_TO_CENTRAL_ROOM_WEST, CONDITION_ALWAYS,
     WAY_NORTH_ROOM_TO_CENTRAL_ROOM_WEST},
    {CUE_EXIT,
     WAY_CENTRAL_ROOM_EAST_TO_NORTH_ROOM, CONDITION_ALWAYS,
     WAY_CENTRAL_ROOM_EAST_TO_NORTH_ROOM},
    {CUE_EXIT,
     WAY_NORTH_ROOM_TO_CENTRAL_ROOM_EAST, CONDITION_ALWAYS,
     WAY_NORTH_ROOM_TO_CENTRAL_ROOM_EAST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     JUPITER_LIGHTHOUSE_CENTRAL_ROOM_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_NORTH_A, CONDITION_ALWAYS,
     JUPITER_LIGHTHOUSE_CENTRAL_ROOM_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_NORTH_A},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     JUPITER_LIGHTHOUSE_CENTRAL_ROOM_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_NORTH_B, CONDITION_ALWAYS,
     JUPITER_LIGHTHOUSE_CENTRAL_ROOM_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_NORTH_B},
    {CUE_EXIT,
     JUPITER_LIGHTHOUSE_CENTRAL_ROOM_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHWEST, CONDITION_ALWAYS,
     JUPITER_LIGHTHOUSE_CENTRAL_ROOM_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHWEST},
    {CUE_EXIT,
     JUPITER_LIGHTHOUSE_CENTRAL_ROOM_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHEAST_A, CONDITION_ALWAYS,
     JUPITER_LIGHTHOUSE_CENTRAL_ROOM_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHEAST_A},
    {CUE_EXIT,
     JUPITER_LIGHTHOUSE_CENTRAL_ROOM_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHEAST_B, CONDITION_ALWAYS,
     JUPITER_LIGHTHOUSE_CENTRAL_ROOM_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTHEAST_B},
    {CUE_EXIT,
     JUPITER_LIGHTHOUSE_CENTRAL_ROOM_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTH, CONDITION_ALWAYS,
     JUPITER_LIGHTHOUSE_CENTRAL_ROOM_TO_JUPITER_LIGHTHOUSE_SIDE_HALLS_SOUTH},
    {CUE_EXIT,
     JUPITER_LIGHTHOUSE_CENTRAL_ROOM_TO_JUPITER_LIGHTHOUSE_LOCKED_DOORS, CONDITION_ALWAYS,
     JUPITER_LIGHTHOUSE_CENTRAL_ROOM_TO_JUPITER_LIGHTHOUSE_LOCKED_DOORS},
    {CUE_STEP,
     METATILE_BEHAVIOR_BEAM, CONDITION_ALWAYS,
     SCRIPT_REF(scJupiterLighthouseRideTheBeam)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_CYCLONE, PSYNERGY_PHASE_ACTS),
     CUE_CYCLONE_UP_WEST, CONDITION_ALWAYS,
     SCRIPT_REF(scJupiterLighthouseCycloneUpOnWestPad)},
    {CUE_RAISED,
     CUE_CYCLONE_UP_WEST, CONDITION_ALWAYS,
     SCRIPT_REF(scJupiterLighthouseCycloneLiftsLeader)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_CYCLONE, PSYNERGY_PHASE_ACTS),
     CUE_CYCLONE_UP_EAST, CONDITION_ALWAYS,
     SCRIPT_REF(scJupiterLighthouseCycloneUpOnEastPad)},
    {CUE_RAISED,
     CUE_CYCLONE_UP_EAST, CONDITION_ALWAYS,
     SCRIPT_REF(scJupiterLighthouseCycloneLiftsLeader)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_CYCLONE, PSYNERGY_PHASE_ACTS),
     CUE_CYCLONE_DOWN_WEST, CONDITION_ALWAYS,
     SCRIPT_REF(scJupiterLighthouseCycloneDownOnWestPad)},
    {CUE_RAISED,
     CUE_CYCLONE_DOWN_WEST, CONDITION_ALWAYS,
     SCRIPT_REF(scJupiterLighthouseCycloneDropsLeader)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_CYCLONE, PSYNERGY_PHASE_ACTS),
     CUE_CYCLONE_DOWN_EAST, CONDITION_ALWAYS,
     SCRIPT_REF(scJupiterLighthouseCycloneDownOnEastPad)},
    {CUE_RAISED,
     CUE_CYCLONE_DOWN_EAST, CONDITION_ALWAYS,
     SCRIPT_REF(scJupiterLighthouseCycloneDropsLeader)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_ENERGY_BLOCK, CONDITION_ALWAYS,
     SCRIPT_REF(scJupiterLighthousePushEnergyBlock)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_ENERGY_BLOCK, CONDITION_ALWAYS,
     SCRIPT_REF(scJupiterLighthouseDropEnergyBlock)},
    // A push cue answers a push on any actor; its subject is not read.
    {CUE_PUSH, 35, CONDITION_ALWAYS, SCRIPT_REF(scJupiterLighthousePushEnergyBlock)},
    {CUE_PUSHED, 35, CONDITION_ALWAYS, SCRIPT_REF(scJupiterLighthouseDropEnergyBlock)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_SOCKET_BLOCK, CONDITION_ALWAYS,
     SCRIPT_REF(scJupiterLighthouseMoveSocketBlock)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE),
     ACTOR_SOCKET_BLOCK, CONDITION_ALWAYS,
     SCRIPT_REF(scJupiterLighthouseRaiseSocketBlock)},
    {PSYNERGY_ANYWHERE(ABILITY_HOVER, PSYNERGY_PHASE_AFTER_CAST),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scJupiterLighthouseStartHover)},
    {PSYNERGY_ANYWHERE(ABILITY_HOVER, PSYNERGY_PHASE_AFTER_END),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scJupiterLighthouseEndHover)},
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
