// The Venus Lighthouse, as the prologue opens on it: Felix moves a statue onto
// the floor switch with Psynergy and goes on alone, and Jenna and Kraden,
// doubting they should leave, meet Alex and set off for Idejima
// (SceneIdVenusLighthouse).
#include "edition.h"
#include "field/actor_script.h"
#include "field/script_inline.h"
#include "field/field_engine.h"
#include "game/game.h"
#include "scene/exits/prologue.h"
#include "field/field_psynergy_state.h"
#include "field/map_grid.h"
#include "text/msg_ids.h"

// Set once the statue Felix moved onto the floor switch has sunk into it and
// holds it down; the barrier no longer throws the leader back.
#define FLAG_VENUS_LIGHTHOUSE_SWITCH_HELD            FLAG_SCENE_TEMP(0x00)
// Set while the leader stands on the floor switch, pressed down.
#define FLAG_VENUS_LIGHTHOUSE_ON_GROUND_FLOOR_SWITCH FLAG_SCENE_TEMP(0x01)

// The metatile behaviors the scene's scripts answer, as The Broken Seal numbers
// them on this floor.
typedef enum VENUS_LIGHTHOUSE_METATILE_BEHAVIOR
{
    METATILE_BEHAVIOR_VENUS_LIGHTHOUSE_FIRST_RELIEF =
        35, // The first of the
            // five reliefs
            // scVenusLighthouseReadRelief
            // shows the words of.
    METATILE_BEHAVIOR_VENUS_LIGHTHOUSE_TRUE_HEART_RELIEF =
        40, // The relief by
            // the stairs
            // down from the
            // floor switch's
            // room
            // (scVenusLighthouseReadTrueHeart).
    METATILE_BEHAVIOR_VENUS_LIGHTHOUSE_BARRIER =
        45, // The floor of yellow
            // lightning south of the
            // floor switch, which
            // throws the leader back
            // until the switch is held
            // (scVenusLighthouseRepelLeader).
    METATILE_BEHAVIOR_VENUS_LIGHTHOUSE_FLOOR_SWITCH = 46
} VENUS_LIGHTHOUSE_METATILE_BEHAVIOR;

// The ways between the rooms of this floor, The Broken Seal's ground floor, by
// its names: each exit leads to the entrance of the same rooms the other way
// round. The stairs down at the south of the floor switch's room, where the
// prologue opens, lead to the room of the spiral pillars: Jenna, Kraden and
// Alex leave by VENUS_LIGHTHOUSE_FLOOR_SWITCH_TO_PILLARS, and in every edition
// but the Japanese the game restarts at
// VENUS_LIGHTHOUSE_FLOOR_SWITCH_FROM_PILLARS.
typedef enum VENUS_LIGHTHOUSE_WAY
{
    VENUS_LIGHTHOUSE_FRONT_ROOM_TO_RELIEFS          = 2,
    VENUS_LIGHTHOUSE_RELIEFS_TO_FRONT_ROOM          = 3,
    VENUS_LIGHTHOUSE_RELIEFS_TO_CARRY_STONE_EAST    = 4,
    VENUS_LIGHTHOUSE_RELIEFS_TO_CARRY_STONE_WEST    = 5,
    VENUS_LIGHTHOUSE_RELIEFS_TO_PILLARS             = 6,
    VENUS_LIGHTHOUSE_PILLARS_TO_RELIEFS             = 7,
    VENUS_LIGHTHOUSE_PILLARS_TO_CARRY_STONE         = 8,
    VENUS_LIGHTHOUSE_PILLARS_TO_FLOOR_SWITCH        = 9,
    VENUS_LIGHTHOUSE_PILLARS_TO_STATUE_ROW_NORTH    = 10,
    VENUS_LIGHTHOUSE_PILLARS_TO_STATUE_ROW_WEST     = 11,
    VENUS_LIGHTHOUSE_STATUE_ROW_TO_PILLARS_NORTH    = 12,
    VENUS_LIGHTHOUSE_STATUE_ROW_TO_PILLARS_WEST     = 13,
    VENUS_LIGHTHOUSE_STATUE_ROW_TO_SMALL_ROOM       = 14,
    VENUS_LIGHTHOUSE_GREAT_STATUE_TO_FLOOR_SWITCH   = 20,
    VENUS_LIGHTHOUSE_GREAT_STATUE_TO_SMALL_ROOM     = 21,
    VENUS_LIGHTHOUSE_FLOOR_SWITCH_TO_PILLARS        = 22,
    VENUS_LIGHTHOUSE_SMALL_ROOM_TO_STATUE_ROW       = 24,
    VENUS_LIGHTHOUSE_SMALL_ROOM_TO_GREAT_STATUE     = 25,
    VENUS_LIGHTHOUSE_FLOOR_SWITCH_TO_GREAT_STATUE   = 26,
    VENUS_LIGHTHOUSE_CARRY_STONE_TO_RELIEFS_WEST    = 30,
    VENUS_LIGHTHOUSE_CARRY_STONE_TO_RELIEFS_EAST    = 31,
    VENUS_LIGHTHOUSE_CARRY_STONE_TO_PILLARS         = 32,
    // The floor switch room's other stairs, The Broken Seal's way on to its
    // first floor; with no row in SceneExits, gmTakeExit sends the party to
    // ENTRANCE_DEFAULT.
    VENUS_LIGHTHOUSE_FLOOR_SWITCH_STAIRS            = 23,
    VENUS_LIGHTHOUSE_FRONT_ROOM_FROM_RELIEFS        = 2,
    VENUS_LIGHTHOUSE_RELIEFS_FROM_FRONT_ROOM        = 3,
    VENUS_LIGHTHOUSE_RELIEFS_FROM_CARRY_STONE_EAST  = 4,
    VENUS_LIGHTHOUSE_RELIEFS_FROM_CARRY_STONE_WEST  = 5,
    VENUS_LIGHTHOUSE_RELIEFS_FROM_PILLARS           = 6,
    VENUS_LIGHTHOUSE_PILLARS_FROM_RELIEFS           = 7,
    VENUS_LIGHTHOUSE_PILLARS_FROM_CARRY_STONE       = 8,
    VENUS_LIGHTHOUSE_PILLARS_FROM_FLOOR_SWITCH      = 9,
    VENUS_LIGHTHOUSE_PILLARS_FROM_STATUE_ROW_NORTH  = 10,
    VENUS_LIGHTHOUSE_PILLARS_FROM_STATUE_ROW_WEST   = 11,
    VENUS_LIGHTHOUSE_STATUE_ROW_FROM_PILLARS_NORTH  = 12,
    VENUS_LIGHTHOUSE_STATUE_ROW_FROM_PILLARS_WEST   = 13,
    VENUS_LIGHTHOUSE_STATUE_ROW_FROM_SMALL_ROOM     = 14,
    VENUS_LIGHTHOUSE_GREAT_STATUE_FROM_FLOOR_SWITCH = 20,
    VENUS_LIGHTHOUSE_GREAT_STATUE_FROM_SMALL_ROOM   = 21,
    VENUS_LIGHTHOUSE_FLOOR_SWITCH_FROM_PILLARS      = 22,
    VENUS_LIGHTHOUSE_SMALL_ROOM_FROM_STATUE_ROW     = 24,
    VENUS_LIGHTHOUSE_SMALL_ROOM_FROM_GREAT_STATUE   = 25,
    VENUS_LIGHTHOUSE_FLOOR_SWITCH_FROM_GREAT_STATUE = 26,
    VENUS_LIGHTHOUSE_CARRY_STONE_FROM_RELIEFS_WEST  = 30,
    VENUS_LIGHTHOUSE_CARRY_STONE_FROM_RELIEFS_EAST  = 31,
    VENUS_LIGHTHOUSE_CARRY_STONE_FROM_PILLARS       = 32
} VENUS_LIGHTHOUSE_WAY;

// The scene's actors, numbering the rows of ActorPlacements: The Broken Seal's
// ground floor's, with Kraden and Alex in place of Garet and its three scholars
// set aside in the corner. At VENUS_LIGHTHOUSE_FROM_TITLE Felix and Jenna are
// placed as the first two rows of VenusLighthouseOpeningActorPlacements and
// keep their own ids.
typedef enum VENUS_LIGHTHOUSE_ACTOR_ID
{
    ACTOR_KRADEN = ACTOR_FIRST_PLACED,
    ACTOR_ALEX,
    ACTOR_FLOOR_SWITCH_STATUE, // The lady statue Felix moves onto the floor
                               // switch with Move; it sinks in and holds the
                               // switch down.
    // The Broken Seal's three scholars of this floor
    // (SPRITE_OLD_MAN_IN_BLUE_CAP and SPRITE_MAN_WITH_GLASSES), under its
    // names, kept at (8, 8) out of sight; they never speak here.
    ACTOR_SCHOLAR_ATTACKED_ANYWAY,
    ACTOR_SCHOLAR_NOT_THE_ENTRANCE,
    ACTOR_DOOR_SCHOLAR,
    ACTOR_EAST_SPIRAL_PILLAR,   // The two spiral pillars below the stairs of
                                // VENUS_LIGHTHOUSE_PILLARS_FROM_FLOOR_SWITCH.
    ACTOR_WEST_SPIRAL_PILLAR,
    ACTOR_MINIATURE_LIGHTHOUSE, // The small model of the lighthouse
                                // (VenusMiniatureLighthouseScript).
    ACTOR_FIRST_GREY_STATUE     // The first of the nine lady statues drawn grey
                                // (VenusGreyStatueScript), in the two rooms by
                                // the entrance.
} VENUS_LIGHTHOUSE_ACTOR_ID;

// An actor's timer as VenusGreyStatueScript sets it. It holds a tag in the
// upper bits and a colour mode (SPR_COL_MODE) in the low four.
#define VENUS_COLOR_MARK(mode) (VENUS_COLOR_MARK_TAG << 4 | (mode))

// The tag that marks the timer.
enum
{
    VENUS_COLOR_MARK_TAG = 0x212
};

// Alex's own animations (alex.tsv), past a person's ANIM_SHAKE_HEAD.
enum
{
    ANIM_ALEX_NOD_SLOWLY = 6, // Three slow nods, each held a third of a second.
    // His head bowed for a second.
    ANIM_ALEX_BOW        = 7
};

// The scene's name for the byte Actor keeps for scene code. A statue with
// SW_VENUS_IMMOVABLE set cannot be pushed.
enum
{
    SW_VENUS_IMMOVABLE = SW_SCENE_COUNTER
};

// Sets up a passage effect's motion, collision and colour mode.
static void scVenusLighthouseConfigurePassageEffect(ACTOR *actor,
                                                    Sint32 colorMode)
{
    actor->motionFlags    = 0;
    actor->collisionFlags = ACTOR_NOT_TARGETED;
    fdActorSetSpriteFlags(actor, 0);
    scFieldActorSetSpriteColor(actor, colorMode);
}

// Unused: creates a mask over a hole, an actor of sprite type drawn solid black
// and translucent, as The Broken Seal's Venus Lighthouse drops the leader or a
// pillar through its floor; nothing here calls it.
static UNUSED ACTOR *scVenusLighthouseCreateBlendedPassageEffect(Sint32 x,
                                                                 Sint32 y,
                                                                 Sint32 z,
                                                                 Sint32 type)
{
    ACTOR *effect = scFieldActorCreate(type, x, y, z);

    if (effect != 0)
    {
        scSetActorSpritePriority(effect, 0);
        scVenusLighthouseConfigurePassageEffect(effect, SPRITE_COLOR_BLACK);
        fdActorSetBlendMode(effect, OBJ_MODE_SEMI_TRANSPARENT);
        return effect;
    }
    return 0;
}

// Unused: creates an actor drawn hidden that keeps the leader on screen while a
// pillar sinks by him, as The Broken Seal's Venus Lighthouse does; nothing here
// calls it.
static UNUSED ACTOR *scVenusLighthouseCreateOccludingPassageEffect(Sint32 x,
                                                                   Sint32 y,
                                                                   Sint32 z,
                                                                   Sint32 type)
{
    ACTOR *actor = scFieldActorCreate(type, x, y, z);

    if (actor != 0)
    {
        scSetActorSpritePriority(actor, 1);
        scVenusLighthouseConfigurePassageEffect(actor, SPRITE_COLOR_HIDDEN);
        actor->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;
        return actor;
    }
    return 0;
}

#include "../field/field_effect_move.c"

extern const Sint32 *FieldEffectDurationScripts[];

// Puts a short-lived effect sprite, dust unless `options` names another, at a
// point, moving off at the velocity given and drawn at the leader's priority:
// this overlay's own copy of field_effect_spawn.c.
void                 scFieldEffectSpawn(Sint32                x,
                                        Sint32                y,
                                        Sint32                z,
                                        Sint32                velocityX,
                                        Sint32                velocityY,
                                        Sint32                velocityZ,
                                        Uint32                flags,
                                        const EFFECT_OPTIONS *options)
{
    FIELD_EFFECT *leader =
        (FIELD_EFFECT *)fdActorGetById(MainRoutineStateWork.leaderActorId);
    FIELD_EFFECT *effect;
    SPR          *sprite;
    const Sint32 *script;
    Uint32        start;

    if ((flags & EFFECT_USE_TYPE) != 0 && options != 0)
        effect = (FIELD_EFFECT *)slImportActorCreate(options->type, x, y, z);
    else
        effect =
            (FIELD_EFFECT *)slImportActorCreate(SPRITE_DUST_CLOUD, x, y, z);
    if (effect == 0)
        return;

    sprite = effect->sprite;
    fdActorSelectAnimation((void *)effect, (flags + 1) & EFFECT_SCRIPT_MASK);
    fdActorStartScript(effect,
                       FieldEffectDurationScripts[flags & EFFECT_SCRIPT_MASK]);
    effect->motionFlags = 0;
    sprite->flags       = 0;
    effect->update      = fdEffectUpdateMotionScaleAndSpin;
    effect->velocity.x  = velocityX;
    effect->velocity.y  = velocityY;
    effect->velocity.z  = velocityZ;
    scSetActorSpritePriority(effect, leader->sprite->image.priority);
    effect->scaleRateX = 0;
    effect->scaleRateY = 0;
    effect->spin       = 0;

    if ((flags & EFFECT_OPTION_MASK) == 0 || options == 0)
        return;
    if ((flags & EFFECT_USE_PALETTE) != 0)
        scFieldActorSetSpriteColor(effect, options->palette);
    if ((flags & EFFECT_USE_PRIORITY) != 0)
    {
        effect->priorityFlags &= ~ACTOR_PRIORITY_AUTOMATIC;
        scSetActorSpritePriority(effect, options->priority);
    }
    start = flags & EFFECT_USE_START_SCALE;
    if (start != 0)
    {
        effect->scaleX = options->startScaleX;
        effect->scaleY = options->startScaleY;
    }
    if ((flags & EFFECT_SCALE_TO_TARGET) != 0)
    {
        FIXED  targetX;
        Sint32 count;

        script  = FieldEffectDurationScripts[flags & EFFECT_SCRIPT_MASK];
        targetX = options->targetScaleX;
        count   = script[3];
        if (start != 0)
        {
            effect->scaleRateX = (targetX - effect->scaleX) / count;
            effect->scaleRateY =
                (options->targetScaleY - effect->scaleY) / script[3];
        }
        else
        {
            effect->scaleRateX = (targetX - toFIXED(1)) / count;
            effect->scaleRateY =
                (options->targetScaleY - toFIXED(1)) / script[3];
        }
    }
    if ((flags & EFFECT_USE_SCRIPT) != 0)
    {
        fdActorSelectAnimation((void *)effect, 1);
        fdActorStartScript(effect, options->script);
    }
    if ((flags & EFFECT_USE_ROTATION) != 0)
        sprite->rotation = options->rotation;
    if ((flags & EFFECT_USE_SPIN) != 0)
        effect->spin = options->spin;
    if ((flags & EFFECT_USE_UPDATE) != 0)
        effect->update = options->update;
}

#include "shared/position_distance.c"
#include "shared/actor_find_at_metatile.c"

extern Sint32      PushLeaderSteps[];

// Unused: the leader pushes what stands in front of him a metatile on, unless
// something solid is beyond it or on top of it, the ground beyond refuses it or
// it is still moving, as The Broken Seal's pushing scenes do; nothing here
// calls it.
static UNUSED void scPushedActorAdvancePair(void)
{
    POS    targetPos;
    ACTOR *leader;
    ACTOR *pillar;
    ACTOR *blockingActor;
    Sint32 directionIndex;
    Uint32 step;
    FIXED  moveRate;

    leader         = fdActorGetById(MainRoutineStateWork.leaderActorId);
    directionIndex = FACING_INDEX(leader->facing);
    step           = PushLeaderSteps[directionIndex];
    targetPos.x    = leader->x.fixed + (step & FIELD_PIXEL_MASK);
    targetPos.y    = leader->y.fixed;
    step           = toFIXED(step);
    targetPos.z    = leader->z.fixed + step;
    pillar         = scActorFindInMetatile((Sint32 *)&targetPos, leader);
    if (pillar == 0)
        return;

    step          = PushLeaderSteps[directionIndex];
    targetPos.x   = pillar->x.fixed + (step & FIELD_PIXEL_MASK);
    targetPos.y   = pillar->y.fixed;
    step          = toFIXED(step);
    targetPos.z   = pillar->z.fixed + step;
    blockingActor = scActorFindInMetatile((Sint32 *)&targetPos, pillar);
    if (blockingActor != 0
        && (blockingActor->collisionFlags & ACTOR_SOLID) != 0)
        return;

    targetPos.x   = pillar->x.fixed;
    targetPos.y   = pillar->y.fixed + toFIXED(16);
    targetPos.z   = pillar->z.fixed;
    blockingActor = scActorFindInMetatile((Sint32 *)&targetPos, pillar);
    if (blockingActor != 0
        && (blockingActor->collisionFlags & ACTOR_SOLID) != 0)
        return;

    pillar->layer = MAPGRID_LAYER_OVERHEAD;
    step          = PushLeaderSteps[directionIndex];
    targetPos.x   = pillar->x.fixed + (step & FIELD_PIXEL_MASK);
    targetPos.y   = pillar->y.fixed;
    step          = toFIXED(step);
    targetPos.z   = pillar->z.fixed + step;
    if (fdMapGridCheckCollision(pillar, &targetPos) > 0)
        return;

    if (pillar->sceneCount != 0)
        return;

    fdActorSelectAnimation(leader, ANIM_PUSH);
    moveRate = toFIXED(1) / 5;
    slSynch(15);
    fdScriptPlaySound(SE_PUSH);
    pillar->speedLimit   = moveRate;
    pillar->acceleration = moveRate;
    scFieldActorSetMoveTargetFX(pillar, targetPos.x, targetPos.y, targetPos.z);
    leader->speedLimit   = moveRate;
    leader->acceleration = moveRate;
    scFieldActorSetMoveTargetFX(leader, targetPos.x, targetPos.y, targetPos.z);
    scFieldActorWaitForMove(pillar);
    fdScriptNoOperation();
    pillar->x.fixed   = targetPos.x;
    pillar->z.fixed   = targetPos.z;
    pillar->velocityX = 0;
    pillar->velocityZ = 0;
    leader->targetX   = ACTOR_NO_TARGET;
    leader->targetZ   = ACTOR_NO_TARGET;
    leader->velocityX = 0;
    leader->velocityZ = 0;
    leader->x.fixed   = toFIXED(leader->x.part[0].integer);
    leader->z.fixed   = toFIXED(leader->z.part[0].integer);
    fdActorSelectAnimation(leader, ANIM_STAND);
}

#include "shared/map_metatile_fill_byte.c"

// Unused: does nothing; nothing calls it.
static UNUSED void scVenusLighthouseNoOperation(void)
{
}

// Flashes the leader white every fourth tick, with the sound of a breaking item
// every eighth.
static Sint32 scVenusLighthouseFlashStruckLeader(void *actor)
{
    if ((TickCount & 3) == 0)
        scFieldActorSetSpriteColor(actor, SPRITE_COLOR_WHITE);
    else
        scFieldActorSetSpriteColor(actor, SPRITE_COLOR_NORMAL);

    if ((TickCount & 7) == 0)
        fdScriptPlaySound(SE_ITEM_BREAK);
    return 0;
}

// The update of the leader the barrier threw back: every eighth tick a small
// black puff of dust rises from somewhere on him.
static Sint32 scVenusLighthouseEmitRisingParticles(ACTOR *actor)
{
    EFFECT_OPTIONS options;
    Sint32         phase;
    FIXED          particleX, particleY, riseSpeed;

    phase = TickCount & 7;
    if (phase == 0)
    {
        options.priority    = 3 - (Sint32)(slRandomBelow(2));
        options.startScaleX = toFIXED(2) / 5;
        options.startScaleY = toFIXED(2) / 5;
        options.palette     = SPRITE_COLOR_BLACK;
        particleX = actor->x.fixed + INTtoFIXED((Sint32)(slRandomBelow(9)) - 4);
        particleY = actor->y.fixed + toFIXED(32 - (Sint32)(slRandomBelow(32)));
        riseSpeed = (toFIXED((Sint32)(slRandomBelow(5))) + toFIXED(5)) / 10;
        scFieldEffectSpawn(particleX,
                           particleY,
                           actor->z.fixed,
                           0,
                           riseSpeed,
                           0,
                           EFFECT_USE_PALETTE | EFFECT_USE_PRIORITY
                               | EFFECT_USE_START_SCALE,
                           &options);
    }
    return 0;
}

static ACTOR_PLACE    VenusLighthouseOpeningActorPlacements[];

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

// Draws the actor in the colour mode of its VENUS_COLOR_MARK.
static Sint32 scVenusLighthouseApplyMarkedColor(ACTOR *actor)
{
    scFieldActorSetSpriteColor(actor, actor->timer & 15);
    return 0;
}

// Clears the scripted actor's sprite flags and advances its script.
static Sint32 scVenusLighthouseClearScriptedSpriteFlags(void *actor)
{
    fdActorSetSpriteFlags(actor, 0);
    return 0;
}

const ACTOR_PLACE *scGetActorPlacements(void)
{
    if (MainRoutineStateWork.entrance == VENUS_LIGHTHOUSE_FROM_TITLE)
        return VenusLighthouseOpeningActorPlacements;
    return ActorPlacements;
}

static void   scVenusLighthouseFelixLeaves(void);
static void   scVenusLighthouseDoubtLeaving(void);

extern Uint32 FieldEffectShortScript[];
extern Uint32 FieldEffectMediumScript[];
static Sint32 VenusGreyStatueScript[];
static Sint32 VenusMiniatureLighthouseScript[];
static Sint32 VenusLeaderDazedScript[];

// Until the statue holds the floor switch down, stepping onto the barrier
// throws the leader back, dazed and flashing.
static void   scVenusLighthouseRepelLeader(void)
{
    Sint32 leader = fdPartyGetLeaderActor();
    ACTOR *actor  = fdActorGetById(leader);
    Sint32 z;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdActorSetMovementTypeById(leader, VenusLeaderDazedScript);
    fdActorWaitForScriptEndById(leader);
    fdActorSetSpriteColor(fdActorGetById(leader), SPRITE_COLOR_GREY);
    actor->velocityY = toFIXED(4);
    fdActorSetSpeed(leader, 4);
    // Thrown back off the barrier the way he came, north to z 840 or south to z
    // 952.
    if (FIELD_METATILE(actor->z.fixed) <= 54)
    {
        fdActorGetById(leader)->steeringFlags &= ~ACTOR_FACES_MOTION;
        z                                      = 210;
    }
    else
    {
        fdActorGetById(leader)->steeringFlags &= ~ACTOR_FACES_MOTION;
        z                                      = 238;
    }
    fdActorWalkToAndWaitById(leader, actor->x.part[0].integer, z * 4);
    fdScriptWait(1);
    fdActorFlagsSet(&fdActorGetById(leader)->steeringFlags, ACTOR_FACES_MOTION);
    fdScriptWait(20);
    fdActorSetSpriteColor(actor, SPRITE_COLOR_NORMAL);
    actor->update = scVenusLighthouseEmitRisingParticles;
    scFieldActorShowEmote(leader, EMOTE_IN_FRONT | EMOTE_WINCE, 60);
    fdActorSetAnimationAndWait(leader, ANIM_SHAKE_HEAD);
    fdActorSetSpriteColor(fdActorGetById(leader), SPRITE_COLOR_NORMAL);
    fdActorSetAnimationAndWait(leader, ANIM_SHAKE_HEAD);

    actor->update = 0;
    fdScriptEnd();
}

// Standing on the floor switch presses it
// (FLAG_VENUS_LIGHTHOUSE_ON_GROUND_FLOOR_SWITCH) and lowers the leader into it;
// stepping off releases it.
static void scVenusLighthouseStepOnFloorSwitch(void)
{
    ACTOR *leader = fdActorGetById(fdPartyGetLeaderActor());
    Sint32 z      = leader->z.part[0].integer;

    // Off the switch's middle, 8 pixels square from (676, 788).
    if ((Uint32)(leader->x.part[0].integer - 676) > 7 || z < 788 || z >= 796)
    {
        fdMapGridCopyMetatileTilesIndicesRect(53, 50, 42, 49, 1, 1);
        fdMapGridCopyMetatilesTo(55, 117, 41, 117, 3, 5);
        slGameFlagClear(FLAG_VENUS_LIGHTHOUSE_ON_GROUND_FLOOR_SWITCH);
        leader->motionFlags  |= ACTOR_FOLLOWS_TERRAIN;
        leader->groundHeight  = 0;
        leader->y.fixed       = 0;
    }
    else if (!fdScriptGetFlag(FLAG_VENUS_LIGHTHOUSE_ON_GROUND_FLOOR_SWITCH))
    {
        fdScriptStart();
        fdScriptEndLastingPsynergy(0);
        fdScriptWait(5);
        fdMapGridCopyMetatileTilesIndicesRect(52, 50, 42, 49, 1, 1);
        fdMapGridCopyMetatilesTo(52, 117, 41, 117, 3, 5);
        slGameFlagSet(FLAG_VENUS_LIGHTHOUSE_ON_GROUND_FLOOR_SWITCH);
        slSoundPlay(SE_RATTLE);
        leader->motionFlags  &= ~ACTOR_FOLLOWS_TERRAIN;
        leader->groundHeight  = -toFIXED(2);
        leader->y.fixed       = -toFIXED(2);
        fdScriptEnd();
    }
}

// The statue Felix moved onto the floor switch, in column 42, sinks in and
// holds it down, and the barrier lets the leader by.
static void scVenusLighthouseSinkStatue(void)
{
    ACTOR *statue;

    statue = fdActorGet(ACTOR_FLOOR_SWITCH_STATUE);
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    if (FIELD_METATILE(statue->x.fixed) == 42)
    {
        scFieldScriptWait(30);
        fdScriptPlaySound(SE_THUMP);
        statue->motionFlags  = 0;
        statue->groundHeight = -toFIXED(2);
        statue->y.fixed      = -toFIXED(2);
        fdScriptSetFlag(FLAG_VENUS_LIGHTHOUSE_SWITCH_HELD);
        fdMapGridCopyMetatilesTo(44, 117, 41, 117, 3, 5);
    }
    fdScriptEnd();
}

// Searching the relief shows its words.
static void scVenusLighthouseReadRelief(void)
{
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    fdActorSetAnimation(scFieldPartyGetLeaderActor(), ANIM_STAND);
    // "There are words carved into the relief... If ye seek to climb Venus..."
    mnMessageShowCentered((Sint32)MsgVenusLighthouseReliefWords, 1);
    fdScriptEnd();
}

// Searching the other relief shows that only a true heart knows the road.
static void scVenusLighthouseReadTrueHeart(void)
{
    fdScriptStart();
    scFieldScriptEndLastingPsynergy(0);
    fdActorSetAnimation(scFieldPartyGetLeaderActor(), ANIM_STAND);
    // "The true road can only be known by he who bears a true heart."
    mnMessageShowCentered((Sint32)MsgVenusLighthouseTrueHeart, 1);
    fdScriptEnd();
}

// Reveal fades: the two ways it opened are reliefs again
// (scVenusLighthouseRevealPaths).
static void scVenusLighthouseHidePaths(void)
{
    fdMapGridCopyMetatileAttributes(35, 8, 1, 3, 23, 8);
    fdMapGridCopyMetatilesTo(35, 8, 23, 8, 1, 3);
    fdMapGridCopyMetatilesTo(99, 8, 87, 8, 1, 3);
    fdMapGridCopyMetatileAttributes(57, 55, 3, 3, 46, 55);
    fdMapGridCopyMetatilesTo(57, 55, 46, 55, 3, 3);
    fdMapGridCopyMetatilesTo(121, 55, 110, 55, 3, 3);
}

// Reveal shows two hidden ways, each from metatiles kept beside the map: the
// fifth relief in the room of reliefs, metatile (23, 10), becomes an archway,
// VENUS_LIGHTHOUSE_RELIEFS_TO_CARRY_STONE_WEST, and the True Heart relief by
// the stairs in the floor switch's room, (47, 57), becomes
// VENUS_LIGHTHOUSE_FLOOR_SWITCH_TO_GREAT_STATUE.
static void scVenusLighthouseRevealPaths(void)
{
    fdMapGridCopyMetatileAttributes(36, 8, 1, 3, 23, 8);
    fdMapGridCopyMetatilesTo(36, 8, 23, 8, 1, 3);
    fdMapGridCopyMetatilesTo(100, 8, 87, 8, 1, 3);
    fdMapGridCopyMetatileAttributes(53, 55, 3, 3, 46, 55);
    fdMapGridCopyMetatilesTo(53, 55, 46, 55, 3, 3);
    fdMapGridCopyMetatilesTo(117, 55, 110, 55, 3, 3);
}

const CUE *scGetCues(void)
{
    return SceneCues;
}

// Does nothing: the end of Felix's Move, which leaves the rest to the script.
static Sint32 scVenusLighthouseIdle(void)
{
    return 0;
}

// Felix casts Move on the statue, which slides onto the floor switch.
static void scVenusLighthouseFelixMovesStatue(void)
{
    fdPsynergyLoadResources(ABILITY_MOVE, 1);
    fdPsynergySetupActorPair(ACTOR_FELIX, ACTOR_FLOOR_SWITCH_STATUE);
    ((FIELD_EFFECT_STATE *)RamHeapSlots->fieldEffectState)->finishCallback =
        (void (*)(void))scVenusLighthouseIdle;
    fdPsynergyStartCast();
    scFieldScriptWait(10);
    fdPsynergyRunHandler(FIELD_PSYNERGY_HANDLER_ON_TARGET);
    fdBattleEffectStopMainActor();
    fdPsynergyEnd();
}

// Draws the lady statues grey: the floor switch's, and the nine of the two
// rooms by the entrance.
static inline void scVenusLighthouseGreyStatues(void)
{
    scFieldActorSetSpriteColor(fdActorGet(ACTOR_FLOOR_SWITCH_STATUE),
                               SPRITE_COLOR_GREY);
    scFieldActorSetSpriteColor(fdActorGet(ACTOR_FIRST_GREY_STATUE),
                               SPRITE_COLOR_GREY);
    scFieldActorSetSpriteColor(fdActorGet(ACTOR_FIRST_GREY_STATUE + 1),
                               SPRITE_COLOR_GREY);
    scFieldActorSetSpriteColor(fdActorGet(ACTOR_FIRST_GREY_STATUE + 2),
                               SPRITE_COLOR_GREY);
    scFieldActorSetSpriteColor(fdActorGet(ACTOR_FIRST_GREY_STATUE + 3),
                               SPRITE_COLOR_GREY);
    scFieldActorSetSpriteColor(fdActorGet(ACTOR_FIRST_GREY_STATUE + 4),
                               SPRITE_COLOR_GREY);
    scFieldActorSetSpriteColor(fdActorGet(ACTOR_FIRST_GREY_STATUE + 5),
                               SPRITE_COLOR_GREY);
    scFieldActorSetSpriteColor(fdActorGet(ACTOR_FIRST_GREY_STATUE + 6),
                               SPRITE_COLOR_GREY);
    scFieldActorSetSpriteColor(fdActorGet(ACTOR_FIRST_GREY_STATUE + 7),
                               SPRITE_COLOR_GREY);
    scFieldActorSetSpriteColor(fdActorGet(ACTOR_FIRST_GREY_STATUE + 8),
                               SPRITE_COLOR_GREY);
}

// The Japanese form; in every edition but the Japanese, the form below also
// saves this scene and VENUS_LIGHTHOUSE_FLOOR_SWITCH_FROM_PILLARS as where the
// game restarts.
#if !NEW_GAME_SETS_RESTART_POINT
Sint32 scInit(void)
{
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
    if (MainRoutineStateWork.entrance == VENUS_LIGHTHOUSE_FROM_TITLE)
    {
        fdScriptStart();
        scFieldScriptEndLastingPsynergy(0);
        scVenusLighthouseFelixLeaves();
        scVenusLighthouseDoubtLeaving();
        fdScriptEnd();
    }
    else
    {
        scVenusLighthouseGreyStatues();
    }
    return 0;
}
#endif

// The Japanese edition has no form of this function here.
#if NEW_GAME_SETS_RESTART_POINT
Sint32 scInit(void)
{
    MAIN_ROUTINE_STATE *state;

    state = &MainRoutineStateWork;
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
    if (state->entrance == VENUS_LIGHTHOUSE_FROM_TITLE)
    {
        state->restartScene    = SCENE_VENUS_LIGHTHOUSE;
        state->restartEntrance = VENUS_LIGHTHOUSE_FLOOR_SWITCH_FROM_PILLARS;
        fdScriptStart();
        scFieldScriptEndLastingPsynergy(0);
        scVenusLighthouseFelixLeaves();
        scVenusLighthouseDoubtLeaving();
        fdScriptEnd();
    }
    else
    {
        scVenusLighthouseGreyStatues();
    }
    return 0;
}
#endif

Sint32 scPrepareMap(void)
{
    return 0;
}

// Has the actor go down the stairs (fdExitPrepareActorAnimation).
static inline void scVenusLighthouseGoDownStairs(Sint32 actor, Sint32 side)
{
    fdExitPrepareActorAnimation(actor, side);
}

// The prologue's opening: Felix nods to Jenna and Kraden, moves the statue onto
// the floor switch with Psynergy, nods again and goes off alone by the room's
// other stairs, beyond the switch.
static void scVenusLighthouseFelixLeaves(void)
{
    FIELD_STATE *state;

    fdActorSetPos(ACTOR_FELIX, 712, 816);
    fdActorSetPos(ACTOR_JENNA, 696, 840);
    fdActorSetPos(ACTOR_KRADEN, 728, 840);
    fdActorFaceDirection(ACTOR_FELIX, FACING_SOUTH, 0);
    fdActorFaceDirection(ACTOR_JENNA, FACING_NORTH, 0);
    fdActorFaceDirection(ACTOR_KRADEN, FACING_NORTH, 0);
    fdActorSetSpeed(ACTOR_FELIX, 1);
    fdActorSetSpeed(ACTOR_JENNA, 1);
    fdActorSetSpeed(ACTOR_KRADEN, 1);
    fdActorSetSpeed(ACTOR_ALEX, 1);
    fdCameraMoveTo(664, CAMERA_KEEP, 824, 0);
    state                  = RamHeapSlots->fieldState;
    state->transition      = SCENE_TRANSITION(TRANSITION_BACKDROP_FADE, 0);
    state->transitionFrame = 60;
    fdScriptStartScreenTransition();
    fdScriptWaitTransitionTicks();
    scFieldScriptWait(20);
    fdActorSetAnimationAndWait(ACTOR_FELIX, ANIM_NOD);
    scFieldScriptWait(20);
    fdActorSetAnimation(ACTOR_JENNA, ANIM_NOD);
    fdActorSetAnimationAndWait(ACTOR_KRADEN, ANIM_NOD);
    scFieldScriptWait(10);
    fdActorWalkToAndWait(ACTOR_FELIX, 664, 824);
    fdActorFaceDirection(ACTOR_FELIX, FACING_NORTH, 0);
    scFieldScriptWait(10);
    fdActorWalkToAndWait(ACTOR_KRADEN, 712, 824);
    fdActorFaceDirection(ACTOR_JENNA, FACING_NORTHWEST, 0);
    scFieldScriptWait(20);
    scVenusLighthouseFelixMovesStatue();
    scVenusLighthouseSinkStatue();
    scFieldScriptWait(20);
    fdActorWalkToAndWait(ACTOR_KRADEN, 728, 840);
    fdActorFaceDirection(ACTOR_KRADEN, FACING_NORTH, 0);
    fdActorFaceDirection(ACTOR_JENNA, FACING_NORTH, 0);
    fdActorWalkToAndWait(ACTOR_FELIX, 712, 816);
    fdActorFaceDirection(ACTOR_FELIX, FACING_SOUTH, 0);
    scFieldScriptWait(30);
    fdActorSetAnimationAndWait(ACTOR_FELIX, ANIM_NOD);
    scFieldScriptWait(20);
    fdActorSetAnimation(ACTOR_JENNA, ANIM_NOD);
    fdActorSetAnimationAndWait(ACTOR_KRADEN, ANIM_NOD);
    scFieldScriptWait(10);
    scFieldActorWatchAndSetScript(ACTOR_JENNA, ACTOR_FELIX);
    scFieldActorWatchAndSetScript(ACTOR_KRADEN, ACTOR_FELIX);
    fdActorWalkToAndWait(ACTOR_FELIX, 744, 816);
    fdActorWalkToAndWait(ACTOR_FELIX, 744, 780);
    fdScriptPlaySound(SE_STAIRS_DOWN);
    fdExitPrepareActorAnimation(ACTOR_FELIX, -1);
    scFieldScriptWait(50);
    fdActorFaceDirection(ACTOR_JENNA, FACING_NORTH, 0);
    fdActorFaceDirection(ACTOR_KRADEN, FACING_NORTH, 0);
    fdActorSetPos(ACTOR_FELIX, 0, 0);
}

// Jenna doubts they should have left Felix; Alex appears in sparks and asks
// after him, and the three go down the stairs to leave the lighthouse.
static void scVenusLighthouseDoubtLeaving(void)
{
    ACTOR       *actor;
    FIELD_STATE *state;

    scFieldScriptSetMessageId(
        (Sint32)MsgVenusLighthouseAreYouSureWeShouldBeLeaving);
    scScriptCameraFollowActor(ACTOR_KRADEN, 1);
    fdCameraWaitForArrival();
    scFieldScriptWait(30);
    fdActorWalkToAndWait(ACTOR_JENNA, 664, 840);
    fdActorFaceDirection(ACTOR_JENNA, FACING_EAST, 0);
    fdActorWalkToAndWait(ACTOR_KRADEN, 696, 840);
    scFieldScriptWait(20);
    fdActorSetAnimationAndWait(ACTOR_KRADEN, ANIM_NOD);
    scFieldScriptWait(10);
    fdActorSetAnimationAndWait(ACTOR_JENNA, ANIM_NOD);
    scFieldScriptWait(10);
    fdActorWalkTo(ACTOR_KRADEN, 696, 920);
    scFieldScriptWait(10);
    fdActorWalkToAndWait(ACTOR_JENNA, 664, 888);
    scFieldActorWaitForMoveById(ACTOR_KRADEN);
    scFieldActorShowEmote(ACTOR_KRADEN, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 30);
    fdActorFaceDirection(ACTOR_KRADEN, FACING_NORTHWEST, 0);
    scFieldScriptWait(20);
    fdActorWalkToAndWait(ACTOR_KRADEN, 696, 888);
    fdActorFaceDirection(ACTOR_JENNA, FACING_EAST, 0);
    fdActorFaceDirection(ACTOR_KRADEN, FACING_WEST, 0);
    scFieldScriptWait(20);
    fdCameraMoveTo(696, CAMERA_KEEP, 920, 1);
    fdCameraWaitForArrival();
    scFieldScriptWait(20);
    fdActorRunRepeatedMotion(ACTOR_JENNA, 2);
    scFieldScriptWait(10);
    // "Are you sure we should be leaving like this?"
    fdScriptShowMessage(ACTOR_JENNA, 0);
    scFieldScriptWait(10);
    scFieldActorShowEmote(ACTOR_KRADEN, EMOTE_IN_FRONT | EMOTE_QUESTION, 50);
    // "Once we go down those stairs, we can't get back into the lighthouse."
    fdScriptShowMessage(ACTOR_JENNA, 0);
    scFieldScriptWait(10);
    fdActorSetAnimationAndWait(ACTOR_KRADEN, ANIM_NOD);
    scFieldScriptWait(20);
    fdActorRunRepeatedMotion(ACTOR_JENNA, 2);
    scFieldScriptWait(10);
    // "Maybe I should have stopped my brother..."
    fdScriptShowMessage(ACTOR_JENNA, 0);
    scFieldScriptWait(10);
    scFieldActorShowEmote(ACTOR_KRADEN, EMOTE_IN_FRONT | EMOTE_QUESTION, 30);
    // "Jenna, is something troubling you?"
    fdScriptShowMessage(SPEAKER_PORTRAIT_RIGHT | ACTOR_KRADEN, 0);
    scFieldScriptWait(10);
    fdActorFaceDirection(ACTOR_JENNA, FACING_NORTHEAST, 0);
    scFieldScriptWait(30);
    // "I just..."
    fdScriptShowMessage(ACTOR_JENNA, 0);
    scFieldScriptWait(10);
    scFieldActorShowEmote(ACTOR_KRADEN, EMOTE_IN_FRONT | EMOTE_WINCE, 40);
    // "What is it? What's wrong?"
    fdScriptShowMessage(SPEAKER_PORTRAIT_RIGHT | ACTOR_KRADEN, 0);
    scFieldScriptWait(10);
    fdActorSetAnimationAndWait(ACTOR_JENNA, ANIM_NOD);
    scFieldScriptWait(10);
    // "I have a bad feeling... Like something terrible is going to happen."
    fdScriptShowMessage(ACTOR_JENNA, 0);
    scFieldScriptWait(30);
    fdScriptPlaySound(SE_KOLIMA_BRIDGE_POST);
    fdActorSetPos(ACTOR_ALEX, 680, 920);
    fdActorFaceDirection(ACTOR_ALEX, FACING_NORTH_NORTHWEST, 0);
    fdActorAppearInSparks(ACTOR_ALEX);
    fdActorFaceDirection(ACTOR_ALEX, FACING_NORTH_NORTHWEST, 0);
    scFieldScriptWait(20);
    fdActorFaceDirection(ACTOR_JENNA, FACING_SOUTH, 0);
    fdActorFaceDirection(ACTOR_KRADEN, FACING_SOUTH, 0);
    scFieldScriptWait(10);
    scFieldScriptWait(20);
    fdActorSetAnimationAndWait(ACTOR_ALEX, ANIM_SHAKE_HEAD);
    // "How unlike you, Jenna."
    fdScriptShowMessage(ACTOR_ALEX, 0);
    scFieldScriptWait(10);
    scFieldActorStartRepeatedMotion(ACTOR_JENNA, 2);
    fdActorRunRepeatedMotion(ACTOR_KRADEN, 2);
    scFieldScriptWait(20);
    fdActorFaceEachOther(ACTOR_JENNA, ACTOR_KRADEN, 40);
    scFieldActorShowEmote(ACTOR_ALEX, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 30);
    // "Surprised to see me?"
    fdScriptShowMessage(ACTOR_ALEX, 0);
    scFieldScriptWait(10);
    fdActorFaceDirection(ACTOR_JENNA, FACING_SOUTH, 0);
    fdActorFaceDirection(ACTOR_KRADEN, FACING_SOUTH, 0);
    scFieldScriptWait(20);
    scFieldActorShowEmote(ACTOR_KRADEN, EMOTE_IN_FRONT | EMOTE_WINCE, 40);
    // "A-Alex... Were you listening?"
    fdScriptShowMessage(SPEAKER_PORTRAIT_RIGHT | ACTOR_KRADEN, 0);
    scFieldScriptWait(10);
    scFieldActorShowEmote(ACTOR_ALEX, EMOTE_IN_FRONT | EMOTE_QUESTION, 30);
    scFieldScriptWait(10);
    fdActorFaceDirection(ACTOR_ALEX, FACING_EAST, 0);
    scFieldScriptWait(30);
    fdActorFaceDirection(ACTOR_ALEX, FACING_WEST, 0);
    scFieldScriptWait(30);
    fdActorFaceDirection(ACTOR_ALEX, FACING_NORTH, 0);
    scFieldScriptWait(30);
    // "Where's Felix? Why isn't he here with you?"
    fdScriptShowMessage(ACTOR_ALEX, 0);
    scFieldScriptWait(10);
    fdActorRunRepeatedMotion(ACTOR_JENNA, 2);
    scFieldScriptWait(20);
    fdActorSetSpeed(ACTOR_JENNA, 0.5);
    scFieldActorWatchAndSetScript(ACTOR_KRADEN, ACTOR_JENNA);
    fdActorWalkByAndWait(ACTOR_JENNA, 0, -32);
    scFieldScriptWait(10);
    // "My brother? He left us."
    fdScriptShowMessage(ACTOR_JENNA, 0);
    scFieldScriptWait(10);
    scFieldActorShowEmote(ACTOR_ALEX, EMOTE_IN_FRONT | EMOTE_ELLIPSIS, 30);
    fdActorWalkByAndWait(ACTOR_ALEX, -8, -8);
    // "What can Felix possibly be thinking?"
    fdScriptShowMessage(ACTOR_ALEX, 0);
    scFieldScriptWait(10);
    fdActorRunRepeatedMotion(ACTOR_KRADEN, 2);
    scFieldScriptWait(10);
    fdActorFaceDirection(ACTOR_KRADEN, FACING_SOUTH_SOUTHWEST, 0);
    scFieldScriptWait(20);
    // "He was worried about Sheba. He went to check on her."
    fdScriptShowMessage(SPEAKER_PORTRAIT_RIGHT | ACTOR_KRADEN, 0);
    scFieldScriptWait(10);
    scFieldActorShowEmote(ACTOR_ALEX, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 30);
    fdActorFaceDirection(ACTOR_ALEX, FACING_NORTHEAST, 0);
    scFieldScriptWait(30);
    // "He was supposed to be leading you out of here! I thought you would..."
    fdScriptShowMessage(ACTOR_ALEX, 0);
    scFieldScriptWait(10);
    scFieldActorShowEmote(ACTOR_ALEX, EMOTE_IN_FRONT | EMOTE_QUESTION, 30);
    // "Why are you still here?"
    fdScriptShowMessage(ACTOR_ALEX, 0);
    scFieldScriptWait(10);
    scFieldActorShowEmote(ACTOR_KRADEN, EMOTE_IN_FRONT | EMOTE_WINCE, 0);
    scFieldActorShowEmote(ACTOR_JENNA, EMOTE_IN_FRONT | EMOTE_WINCE, 40);
    // "We tried to stop Felix from going back up to the aerie."
    fdScriptShowMessage(SPEAKER_PORTRAIT_RIGHT | ACTOR_KRADEN, 0);
    scFieldScriptWait(10);
    scFieldActorShowEmote(ACTOR_ALEX, EMOTE_IN_FRONT | EMOTE_SMILE, 30);
    fdActorFaceDirection(ACTOR_ALEX, FACING_EAST_NORTHEAST, 0);
    scFieldScriptWait(30);
    // "How like him. Once Felix gets an idea into his head, he rarely..."
    fdScriptShowMessage(ACTOR_ALEX, 0);
    scFieldScriptWait(20);
    scFieldActorShowEmote(ACTOR_JENNA, EMOTE_IN_FRONT | EMOTE_LIGHT_BULB, 40);
    // "Alex, what were you talking about just now?"
    fdScriptShowMessage(ACTOR_JENNA, 0);
    scFieldScriptWait(10);
    fdActorFaceDirection(ACTOR_ALEX, FACING_NORTH_NORTHWEST, 0);
    scFieldScriptWait(20);
    fdActorFaceDirection(ACTOR_JENNA, FACING_SOUTH_SOUTHEAST, 0);
    scFieldScriptWait(30);
    // "What did you mean when you said... "How unlike you"?"
    fdScriptShowMessage(ACTOR_JENNA, 0);
    scFieldScriptWait(10);
    scFieldActorShowEmote(ACTOR_ALEX, EMOTE_IN_FRONT | EMOTE_SWEAT_DROP, 30);
    scFieldScriptWait(20);
    fdActorRunRepeatedMotion(ACTOR_ALEX, 2);
    scFieldScriptWait(10);
    // "I was merely surprised to hear you expressing such concern, Jenna."
    fdScriptShowMessage(ACTOR_ALEX, 0);
    scFieldScriptWait(10);
    fdActorSetAnimationAndWait(ACTOR_ALEX, ANIM_SHAKE_HEAD);
    // "Nevertheless, I'm impressed Felix went back..."
    fdScriptShowMessage(ACTOR_ALEX, 0);
    scFieldScriptWait(10);
    fdActorSetAnimationAndWait(ACTOR_JENNA, ANIM_SHAKE_HEAD);
    scFieldScriptWait(10);
    fdActorSetSpeed(ACTOR_JENNA, 1);
    fdActorWalkByAndWait(ACTOR_JENNA, 0, 16);
    fdActorFaceDirection(ACTOR_JENNA, FACING_SOUTH_SOUTHEAST, 0);
    scFieldScriptWait(10);
    // "Don't change the subject, Alex! What did you mean!?"
    fdScriptShowMessage(ACTOR_JENNA, 0);
    scFieldScriptWait(10);
    scFieldActorShowEmote(ACTOR_JENNA, EMOTE_IN_FRONT | EMOTE_SCOWL, 30);
    // "Are you saying that I'm insensitive!?"
    fdScriptShowMessage(ACTOR_JENNA, 0);
    scFieldScriptWait(10);
    fdActorRunRepeatedMotion(ACTOR_ALEX, 2);
    scFieldScriptWait(10);
    // "If that's what you heard, then I must have misspoken. Accept my..."
    fdScriptShowMessage(ACTOR_ALEX, 0);
    scFieldScriptWait(10);
    fdActorSetAnimationAndWait(ACTOR_ALEX, ANIM_ALEX_BOW);
    scFieldScriptWait(30);
    fdActorFaceDirection(ACTOR_KRADEN, FACING_WEST_NORTHWEST, 0);
    scFieldScriptWait(20);
    scFieldActorShowEmote(ACTOR_KRADEN, EMOTE_IN_FRONT | EMOTE_WINCE, 40);
    // "Well, Jenna, I think Alex has said his piece on the matter..."
    fdScriptShowMessage(SPEAKER_PORTRAIT_RIGHT | ACTOR_KRADEN, 0);
    scFieldScriptWait(10);
    fdActorFaceDirection(ACTOR_JENNA, FACING_EAST_SOUTHEAST, 0);
    scFieldScriptWait(20);
    fdActorSetAnimationAndWait(ACTOR_JENNA, ANIM_SHAKE_HEAD);
    // "I'm not sure he has, Kraden."
    fdScriptShowMessage(ACTOR_JENNA, 0);
    scFieldScriptWait(10);
    fdActorFaceDirection(ACTOR_JENNA, FACING_SOUTH, 0);
    scFieldScriptWait(20);
    fdActorWalkByAndWait(ACTOR_JENNA, 0, 16);
    fdActorFaceDirection(ACTOR_JENNA, FACING_SOUTH_SOUTHEAST, 0);
    scFieldScriptWait(10);
    // "Who do you think you are, talking to me like that!?"
    fdScriptShowMessage(ACTOR_JENNA, 0);
    scFieldScriptWait(10);
    fdActorSetAnimationAndWait(ACTOR_ALEX, ANIM_SHAKE_HEAD);
    // "I retract my statement, my dear. Forget all about it, Jenna."
    fdScriptShowMessage(ACTOR_ALEX, 0);
    scFieldScriptWait(10);
    scFieldActorShowEmote(ACTOR_JENNA, EMOTE_IN_FRONT | EMOTE_ELLIPSIS, 50);
    fdActorRunRepeatedMotion(ACTOR_ALEX, 2);
    scFieldScriptWait(10);
    // "So tell me about this "feeling," Jenna..."
    fdScriptShowMessage(ACTOR_ALEX, 0);
    scFieldScriptWait(10);
    fdActorSetAnimationAndWait(ACTOR_JENNA, ANIM_NOD);
    scFieldScriptWait(10);
    // "I'm just... I'm not sure we should be leaving Venus Lighthouse yet..."
    fdScriptShowMessage(ACTOR_JENNA, 0);
    scFieldScriptWait(10);
    fdActorRunRepeatedMotion(ACTOR_KRADEN, 2);
    scFieldScriptWait(10);
    // "What are you saying?"
    fdScriptShowMessage(SPEAKER_PORTRAIT_RIGHT | ACTOR_KRADEN, 0);
    scFieldScriptWait(10);
    fdActorFaceDirection(ACTOR_JENNA, FACING_EAST, 0);
    scFieldScriptWait(20);
    fdActorSetAnimationAndWait(ACTOR_JENNA, ANIM_NOD);
    scFieldScriptWait(20);
    fdActorRunRepeatedMotion(ACTOR_ALEX, 2);
    scFieldScriptWait(10);
    // "You can't really mean to remain here..."
    fdScriptShowMessage(ACTOR_ALEX, 0);
    scFieldScriptWait(10);
    fdActorFaceDirection(ACTOR_JENNA, FACING_SOUTH_SOUTHEAST, 0);
    scFieldScriptWait(20);
    fdActorSetAnimationAndWait(ACTOR_JENNA, ANIM_NOD);
    scFieldScriptWait(30);
    scFieldActorShowEmote(ACTOR_KRADEN, EMOTE_IN_FRONT | EMOTE_WINCE, 40);
    // "Alex is right. It's far too dangerous, Jenna. We would only hinder..."
    fdScriptShowMessage(SPEAKER_PORTRAIT_RIGHT | ACTOR_KRADEN, 0);
    scFieldScriptWait(10);
    fdActorFaceDirection(ACTOR_JENNA, FACING_EAST, 0);
    scFieldScriptWait(20);
    // "The others? Did Isaac follow us to the lighthouse?"
    fdScriptShowMessage(ACTOR_JENNA, 0);
    scFieldScriptWait(10);
    scFieldActorShowEmote(ACTOR_KRADEN, EMOTE_IN_FRONT | EMOTE_SWEAT_DROP, 30);
    // "It would seem so."
    fdScriptShowMessage(SPEAKER_PORTRAIT_RIGHT | ACTOR_KRADEN, 0);
    scFieldScriptWait(10);
    fdActorRunRepeatedMotion(ACTOR_JENNA, 2);
    scFieldScriptWait(10);
    // "He must be trying to stop Saturos and Menardi!"
    fdScriptShowMessage(ACTOR_JENNA, 0);
    scFieldScriptWait(10);
    scFieldActorShowEmote(ACTOR_JENNA, EMOTE_IN_FRONT | EMOTE_WINCE, 40);
    // "If my brother goes back and finds Isaac, they're going to end up..."
    fdScriptShowMessage(ACTOR_JENNA, 0);
    scFieldScriptWait(10);
    fdActorSetAnimationAndWait(ACTOR_ALEX, ANIM_SHAKE_HEAD);
    // "If the Venus Lighthouse has not yet been lit, yes. They will fight."
    fdScriptShowMessage(ACTOR_ALEX, 0);
    scFieldScriptWait(10);
    scFieldActorShowEmote(ACTOR_KRADEN, EMOTE_IN_FRONT | EMOTE_ELLIPSIS, 30);
    // "Felix is a terribly rash young man, is he not?"
    fdScriptShowMessage(SPEAKER_PORTRAIT_RIGHT | ACTOR_KRADEN, 0);
    scFieldScriptWait(10);
    scFieldActorShowEmote(ACTOR_JENNA, EMOTE_IN_FRONT | EMOTE_SCOWL, 30);
    // "Why are boys such fools?"
    fdScriptShowMessage(ACTOR_JENNA, 0);
    scFieldScriptWait(10);
    fdActorFaceDirection(ACTOR_KRADEN, FACING_NORTHEAST, 0);
    scFieldScriptWait(30);
    fdActorSetAnimationAndWait(ACTOR_KRADEN, ANIM_NOD);
    scFieldScriptWait(10);
    // "He may be rash, but Felix is no fool. His good qualities outweigh..."
    fdScriptShowMessage(SPEAKER_PORTRAIT_RIGHT | ACTOR_KRADEN, 0);
    scFieldScriptWait(10);
    fdActorRunRepeatedMotion(ACTOR_JENNA, 2);
    scFieldScriptWait(10);
    // "That's why I think Isaac would understand if we just talked to him."
    fdScriptShowMessage(ACTOR_JENNA, 0);
    scFieldScriptWait(10);
    fdActorFaceDirection(ACTOR_KRADEN, FACING_WEST, 0);
    scFieldScriptWait(30);
    fdActorWalkByAndWait(ACTOR_JENNA, 0, -16);
    scFieldScriptWait(10);
    fdActorFaceDirection(ACTOR_JENNA, FACING_NORTHEAST, 0);
    scFieldScriptWait(30);
    fdActorSetAnimationAndWait(ACTOR_JENNA, ANIM_NOD);
    scFieldScriptWait(20);
    // "Why didn't I think of this before now?"
    fdScriptShowMessage(ACTOR_JENNA, 0);
    scFieldScriptWait(10);
    fdActorFaceDirection(ACTOR_ALEX, FACING_NORTHEAST, 0);
    fdActorFaceDirection(ACTOR_KRADEN, FACING_SOUTH_SOUTHWEST, 0);
    scFieldScriptWait(50);
    fdActorFaceDirection(ACTOR_KRADEN, FACING_WEST_NORTHWEST, 0);
    fdActorFaceDirection(ACTOR_ALEX, FACING_NORTH_NORTHEAST, 0);
    scFieldScriptWait(20);
    fdActorFaceDirection(ACTOR_JENNA, FACING_EAST_SOUTHEAST, 0);
    scFieldScriptWait(30);
    // "Please... Can't we go back up and talk to Isaac?"
    fdScriptShowMessage(ACTOR_JENNA, 0);
    scFieldScriptWait(10);
    fdActorFaceDirection(ACTOR_ALEX, FACING_NORTH_NORTHWEST, 0);
    scFieldScriptWait(20);
    fdActorSetAnimationAndWait(ACTOR_ALEX, ANIM_SHAKE_HEAD);
    // "I'm afraid that's not possible."
    fdScriptShowMessage(ACTOR_ALEX, 0);
    scFieldScriptWait(10);
    scFieldActorShowEmote(ACTOR_JENNA, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 30);
    fdActorFaceDirection(ACTOR_JENNA, FACING_SOUTH_SOUTHEAST, 0);
    scFieldScriptWait(20);
    // "Alex, why?"
    fdScriptShowMessage(ACTOR_JENNA, 0);
    scFieldScriptWait(10);
    fdActorSetAnimationAndWait(ACTOR_ALEX, ANIM_SHAKE_HEAD);
    // "He is an enemy."
    fdScriptShowMessage(ACTOR_ALEX, 0);
    fdActorRunRepeatedMotion(ACTOR_JENNA, 2);
    scFieldScriptWait(20);
    // "Isaac? An enemy?"
    fdScriptShowMessage(ACTOR_JENNA, 0);
    scFieldScriptWait(10);
    fdActorFaceDirection(ACTOR_ALEX, FACING_EAST_NORTHEAST, 0);
    scFieldScriptWait(25);
    // "Our methods may differ, but you and I ultimately want the same thing..."
    fdScriptShowMessage(ACTOR_ALEX, 0);
    scFieldScriptWait(10);
    fdActorFaceDirection(ACTOR_KRADEN, FACING_SOUTH, 0);
    scFieldScriptWait(20);
    fdActorSetAnimationAndWait(ACTOR_KRADEN, ANIM_NOD);
    scFieldScriptWait(10);
    // "To light the elemental lighthouses..."
    fdScriptShowMessage(SPEAKER_PORTRAIT_RIGHT | ACTOR_KRADEN, 0);
    scFieldScriptWait(10);
    fdActorRunRepeatedMotion(ACTOR_ALEX, 2);
    scFieldScriptWait(10);
    // "Isaac and his friends would prevent this from happening."
    fdScriptShowMessage(ACTOR_ALEX, 0);
    scFieldScriptWait(10);
    scFieldActorShowEmote(ACTOR_JENNA, EMOTE_IN_FRONT | EMOTE_WINCE, 40);
    // "So that makes them enemies?"
    fdScriptShowMessage(ACTOR_JENNA, 0);
    scFieldScriptWait(10);
    fdActorFaceDirection(ACTOR_ALEX, FACING_NORTHWEST, 0);
    scFieldScriptWait(20);
    fdActorSetAnimationAndWait(ACTOR_ALEX, ANIM_NOD);
    scFieldScriptWait(10);
    // "But fear not... They won't be able to defeat Saturos and Menardi."
    fdScriptShowMessage(ACTOR_ALEX, 0);
    scFieldScriptWait(10);
    fdActorFaceEachOther(ACTOR_JENNA, ACTOR_KRADEN, 50);
    fdActorFaceDirection(ACTOR_ALEX, FACING_SOUTH, 0);
    scFieldScriptWait(30);
    scFieldActorShowEmote(ACTOR_ALEX, EMOTE_IN_FRONT | EMOTE_SMILE, 30);
    // "So... Felix went back to the top of the lighthouse?"
    fdScriptShowMessage(ACTOR_ALEX, 0);
    scFieldScriptWait(10);
    fdActorSetAnimationAndWait(ACTOR_ALEX, ANIM_ALEX_NOD_SLOWLY);
    scFieldScriptWait(30);
    scFieldActorShowEmote(ACTOR_KRADEN, EMOTE_IN_FRONT | EMOTE_QUESTION, 30);
    scFieldScriptWait(10);
    fdActorFaceDirection(ACTOR_KRADEN, FACING_SOUTH_SOUTHWEST, 0);
    scFieldScriptWait(20);
    // "Why do you seem so pleased, Alex?"
    fdScriptShowMessage(SPEAKER_PORTRAIT_RIGHT | ACTOR_KRADEN, 0);
    scFieldScriptWait(10);
    scFieldActorShowEmote(ACTOR_ALEX, EMOTE_IN_FRONT | EMOTE_EXCLAMATION, 30);
    fdActorFaceDirection(ACTOR_ALEX, FACING_EAST_NORTHEAST, 0);
    scFieldScriptWait(20);
    // "Why shouldn't I be? After all, the lighthouse will soon shine..."
    fdScriptShowMessage(ACTOR_ALEX, 0);
    scFieldScriptWait(10);
    scFieldActorShowEmote(ACTOR_JENNA, EMOTE_IN_FRONT | EMOTE_QUESTION, 30);
    fdActorFaceDirection(ACTOR_JENNA, FACING_SOUTH, 0);
    scFieldScriptWait(20);
    // "Alex, why do you want to see the beacon lit so badly?"
    fdScriptShowMessage(ACTOR_JENNA, 0);
    scFieldScriptWait(10);
    scFieldActorShowEmote(ACTOR_ALEX, EMOTE_IN_FRONT | EMOTE_WINCE, 40);
    fdActorFaceDirection(ACTOR_ALEX, FACING_NORTH_NORTHWEST, 0);
    scFieldScriptWait(30);
    // "Oh, so it's my turn to answer questions, is it?"
    fdScriptShowMessage(ACTOR_ALEX, 0);
    scFieldScriptWait(10);
    fdActorRunRepeatedMotion(ACTOR_ALEX, 2);
    scFieldScriptWait(10);
    // "Once, Alchemy was commonplace throughout this world..."
    fdScriptShowMessage(ACTOR_ALEX, 0);
    scFieldScriptWait(10);
    fdActorFaceDirection(ACTOR_ALEX, FACING_EAST_NORTHEAST, 0);
    scFieldScriptWait(10);
    // "With its power, mankind worked wonders across the land..."
    fdScriptShowMessage(ACTOR_ALEX, 0);
    scFieldScriptWait(10);
    fdActorSetAnimationAndWait(ACTOR_KRADEN, ANIM_NOD);
    scFieldScriptWait(10);
    // "The lost age of man..."
    fdScriptShowMessage(SPEAKER_PORTRAIT_RIGHT | ACTOR_KRADEN, 0);
    scFieldScriptWait(10);
    fdActorFaceDirection(ACTOR_ALEX, FACING_NORTH_NORTHWEST, 0);
    scFieldScriptWait(20);
    // "I want to see that world restored once again, and..."
    fdScriptShowMessage(ACTOR_ALEX, 0);
    scFieldScriptWait(10);
    fdActorSetAnimationAndWait(ACTOR_JENNA, ANIM_NOD);
    scFieldScriptWait(10);
    // "And what, Alex?"
    fdScriptShowMessage(ACTOR_JENNA, 0);
    scFieldScriptWait(20);
    fdActorSetAnimationAndWait(ACTOR_ALEX, ANIM_SHAKE_HEAD);
    // "We've spoken long enough already. Let us continue this another time."
    fdScriptShowMessage(ACTOR_ALEX, 0);
    scFieldScriptWait(10);
    fdActorRunRepeatedMotion(ACTOR_ALEX, 2);
    scFieldScriptWait(10);
    // "We should leave the lighthouse now, before the beacon is fired..."
    fdScriptShowMessage(ACTOR_ALEX, 0);
    scFieldScriptWait(10);
    fdActorSetAnimationAndWait(ACTOR_KRADEN, ANIM_NOD);
    scFieldScriptWait(20);
    fdActorFaceDirection(ACTOR_KRADEN, FACING_WEST, 0);
    scFieldScriptWait(20);
    // "I concur... Let's meet at the location we agreed on and wait for Felix."
    fdScriptShowMessage(SPEAKER_PORTRAIT_RIGHT | ACTOR_KRADEN, 0);
    scFieldScriptWait(10);
    fdActorRunRepeatedMotion(ACTOR_JENNA, 2);
    scFieldScriptWait(10);
    fdActorFaceDirection(ACTOR_JENNA, FACING_EAST_SOUTHEAST, 0);
    scFieldScriptWait(30);
    scFieldActorShowEmote(ACTOR_JENNA, EMOTE_IN_FRONT | EMOTE_ELLIPSIS, 30);
    // "All right, Kraden, let's go."
    fdScriptShowMessage(ACTOR_JENNA, 0);
    scFieldScriptWait(10);
    fdActorSetAnimationAndWait(ACTOR_JENNA, ANIM_NOD);
    scFieldScriptWait(20);
    fdActorSetAnimation(ACTOR_ALEX, ANIM_NOD);
    fdActorSetAnimationAndWait(ACTOR_KRADEN, ANIM_NOD);
    scFieldScriptWait(20);
    fdActorSetSpeed(ACTOR_KRADEN, 1.2);
    fdActorSetAnimation(ACTOR_KRADEN, ANIM_WALK);
    actor = (ACTOR *)fdActorGet(ACTOR_JENNA);
    if (actor != NULL)
        fdActorSetDestination(
            ACTOR_KRADEN, actor->x.part[0].integer, actor->z.part[0].integer);
    scFieldActorWaitForMoveById(ACTOR_KRADEN);
    fdActorSetPos(ACTOR_KRADEN, 0, 0);
    fdActorSetSpeed(ACTOR_ALEX, 1.2);
    fdActorSetAnimation(ACTOR_ALEX, ANIM_WALK);
    actor = (ACTOR *)fdActorGet(ACTOR_JENNA);
    if (actor != NULL)
        fdActorSetDestination(
            ACTOR_ALEX, actor->x.part[0].integer, actor->z.part[0].integer);
    scFieldActorWaitForMoveById(ACTOR_ALEX);
    fdActorSetPos(ACTOR_ALEX, 0, 0);
    scFieldScriptWait(10);
    fdActorWalkByAndWait(ACTOR_JENNA, 16, 0);
    fdActorWalkToAndWait(ACTOR_JENNA, 680, 944);
    scFieldScriptWait(15);
    fdActorFaceDirection(ACTOR_JENNA, FACING_NORTH_NORTHEAST, 0);
    scFieldScriptWait(50);
    fdActorFaceDirection(ACTOR_JENNA, FACING_EAST, 0);
    scFieldScriptWait(15);
    fdActorWalkToAndWait(ACTOR_JENNA, 728, 944);
    fdActorWalkToAndWait(ACTOR_JENNA, 728, 928);
    fdActorSetPos(ACTOR_JENNA, 728, 912);
    fdScriptPlaySound(SE_STAIRS_DOWN);
    scVenusLighthouseGoDownStairs(ACTOR_JENNA, -1);
    scFieldScriptWait(40);
    // Behind them the floor switch springs back up and the statue stands where
    // it was.
    fdMapGridCopyMetatilesTo(53, 50, 42, 49, 1, 1);
    fdMapGridCopyMetatilesTo(55, 117, 41, 117, 3, 5);
    fdScriptClearFlag(FLAG_VENUS_LIGHTHOUSE_ON_GROUND_FLOOR_SWITCH);
    fdActorSetPos(ACTOR_FLOOR_SWITCH_STATUE, 664, 792);
    fdCameraMoveTo(CAMERA_KEEP, CAMERA_KEEP, CAMERA_KEEP, 0);
    MainRoutineStateWork.leaderActorId = ACTOR_JENNA;
    gmPartyRemoveMember(FELIX);
    scFieldScriptWait(50);
    state                  = RamHeapSlots->fieldState;
    state->transitionFrame = 60;
    state->transition      = SCENE_TRANSITION(TRANSITION_BACKDROP_FADE, 0);
    fdScriptFinishScreenTransition();
    fdScriptWaitTransitionTicks();
    scFieldScriptSetExitRequest(VENUS_LIGHTHOUSE_FLOOR_SWITCH_TO_PILLARS);
}

extern Uint32 FieldEffectLongScript[];

// clang-format off
Uint32 FieldEffectShortScript[] = {
    SC_WAIT(1),
    SC_LOOP(22, SC_TOP),
    SC_WAIT(1),
    SC_POSITION(0, 0, 0),
    SC_WAIT(1),
    SC_RELEASE,
};

Uint32 FieldEffectMediumScript[] = {
    SC_WAIT(1),
    SC_LOOP(44, SC_TOP),
    SC_WAIT(1),
    SC_POSITION(0, 0, 0),
    SC_WAIT(1),
    SC_RELEASE,
};

Uint32 FieldEffectLongScript[] = {
    SC_WAIT(1),
    SC_LOOP(126, SC_TOP),
    SC_WAIT(1),
    SC_POSITION(0, 0, 0),
    SC_WAIT(1),
    SC_RELEASE,
};

#include "shared/push_leader_steps.c"
// clang-format on

const Sint32 *FieldEffectDurationScripts[] = {
    FieldEffectShortScript,
    FieldEffectMediumScript,
    FieldEffectLongScript,
};

// The leader's actor script as the barrier throws him back
// (scVenusLighthouseRepelLeader). He stands stiff with his back to us, as
// clinging to a wall, and swells and shrinks ten times, flashing
// (scVenusLighthouseFlashStruckLeader).
static Sint32 VenusLeaderDazedScript[] = {
    SC_ANIMATION(ANIM_LEADER_CLING),
    SC_SET(SW_HOOK, (Sint32)scVenusLighthouseFlashStruckLeader),
    SC_LABEL(1),
    SC_SET(SW_SCALE_X, toFIXED(11) / 10),
    SC_SET(SW_SCALE_Y, toFIXED(11) / 10),
    SC_WAIT(2),
    SC_SET(SW_SCALE_X, toFIXED(9) / 10),
    SC_SET(SW_SCALE_Y, toFIXED(9) / 10),
    SC_WAIT(2),
    SC_LOOP(10, SC_TO(1)),
    SC_SET(SW_SCALE_X, toFIXED(1)),
    SC_SET(SW_SCALE_Y, toFIXED(1)),
    SC_END,
};

SCENE_ENTRANCE SceneEntrances[] = {
    {0, CONDITION_ALWAYS, 172, 0, 149, FACING_SOUTH, 0, -1, -1, -1, -1, 0},
    {1, CONDITION_ALWAYS, 120, 0, 200, FACING_NORTH, 0, 0, 56, 240, 216, 0},
    {2, CONDITION_ALWAYS, 120, 0, 104, FACING_SOUTH, 0, 0, 56, 240, 216, 0},
    {3, CONDITION_ALWAYS, 344, 0, 232, FACING_NORTH, 0, 256, 48, 512, 248, 0},
    {4, CONDITION_ALWAYS, 472, 0, 184, FACING_SOUTH, 0, 256, 48, 512, 248, 0},
    {5, CONDITION_ALWAYS, 376, 0, 184, FACING_SOUTH, 0, 256, 48, 512, 248, 0},
    {6, CONDITION_ALWAYS, 344, 0, 104, FACING_SOUTH, 0, 256, 48, 512, 248, 0},
    {7, CONDITION_ALWAYS, 840, 0, 248, FACING_NORTH, 0, 672, 32, 1008, 256, 0},
    {8, CONDITION_ALWAYS, 968, 0, 168, FACING_SOUTH, 0, 672, 32, 1008, 256, 0},
    {9, CONDITION_ALWAYS, 856, 0, 88, FACING_SOUTH, 0, 672, 32, 1008, 256, 0},
    {10, CONDITION_ALWAYS, 808, 0, 88, FACING_SOUTH, 0, 672, 32, 1008, 256, 0},
    {11, CONDITION_ALWAYS, 712, 0, 168, FACING_SOUTH, 0, 672, 32, 1008, 256, 0},
    {12, CONDITION_ALWAYS, 200, 0, 408, FACING_NORTH, 0, 16, 288, 256, 520, 0},
    {13, CONDITION_ALWAYS, 104, 0, 504, FACING_NORTH, 0, 16, 288, 256, 520, 0},
    {14, CONDITION_ALWAYS, 104, 0, 472, FACING_SOUTH, 0, 16, 288, 256, 520, 0},
    {20, CONDITION_ALWAYS, 520, 0, 696, FACING_SOUTH, 0, 304, 344, 576, 728, 0},
    {21, CONDITION_ALWAYS, 344, 0, 568, FACING_SOUTH, 0, 304, 344, 576, 728, 0},
    {22, CONDITION_ALWAYS, 728, 0, 936, FACING_SOUTH, 0, 600, 736, 840, 952, 0},
    {23, CONDITION_ALWAYS, 744, 0, 792, FACING_SOUTH, 0, 600, 736, 840, 952, 0},
    {24, CONDITION_ALWAYS, 392, 0, 952, FACING_SOUTH, 0, 272, 808, 512, 984, 0},
    {25, CONDITION_ALWAYS, 392, 0, 856, FACING_SOUTH, 0, 272, 808, 512, 984, 0},
    {26, CONDITION_ALWAYS, 760, 0, 936, FACING_SOUTH, 0, 600, 736, 840, 952, 0},
    {30, CONDITION_ALWAYS, 88, 0, 872, FACING_SOUTH, 0, 16, 600, 256, 920, 0},
    {31, CONDITION_ALWAYS, 184, 0, 872, FACING_SOUTH, 0, 16, 600, 256, 920, 0},
    {32, CONDITION_ALWAYS, 184, 0, 648, FACING_SOUTH, 0, 16, 600, 256, 920, 0},
    {98, CONDITION_ALWAYS, 744, 0, 792, FACING_SOUTH, 0, 600, 736, 840, 952, 0},
    {99, CONDITION_ALWAYS, 744, 0, 792, FACING_SOUTH, 0, 576, 736, -1, 968, 0},
    {SCENE_TABLE_END},
};

Uint32 SceneExits[] = {
    SCENE_EXITS(VenusLighthouse),
    SCENE_EXIT(VENUS_LIGHTHOUSE_VENUS_LIGHTHOUSE_ENTRANCE,
               VenusLighthouseEntrance,
               VENUS_LIGHTHOUSE_ENTRANCE_FROM_VENUS_LIGHTHOUSE),
    SCENE_EXIT(VENUS_LIGHTHOUSE_FRONT_ROOM_TO_RELIEFS,
               VenusLighthouse,
               VENUS_LIGHTHOUSE_RELIEFS_FROM_FRONT_ROOM),
    SCENE_EXIT(VENUS_LIGHTHOUSE_RELIEFS_TO_FRONT_ROOM,
               VenusLighthouse,
               VENUS_LIGHTHOUSE_FRONT_ROOM_FROM_RELIEFS),
    SCENE_EXIT(VENUS_LIGHTHOUSE_RELIEFS_TO_CARRY_STONE_EAST,
               VenusLighthouse,
               VENUS_LIGHTHOUSE_CARRY_STONE_FROM_RELIEFS_EAST),
    SCENE_EXIT(VENUS_LIGHTHOUSE_RELIEFS_TO_CARRY_STONE_WEST,
               VenusLighthouse,
               VENUS_LIGHTHOUSE_CARRY_STONE_FROM_RELIEFS_WEST),
    SCENE_EXIT(VENUS_LIGHTHOUSE_RELIEFS_TO_PILLARS,
               VenusLighthouse,
               VENUS_LIGHTHOUSE_PILLARS_FROM_RELIEFS),
    SCENE_EXIT(VENUS_LIGHTHOUSE_PILLARS_TO_RELIEFS,
               VenusLighthouse,
               VENUS_LIGHTHOUSE_RELIEFS_FROM_PILLARS),
    SCENE_EXIT(VENUS_LIGHTHOUSE_PILLARS_TO_CARRY_STONE,
               VenusLighthouse,
               VENUS_LIGHTHOUSE_CARRY_STONE_FROM_PILLARS),
    SCENE_EXIT(VENUS_LIGHTHOUSE_PILLARS_TO_FLOOR_SWITCH,
               VenusLighthouse,
               VENUS_LIGHTHOUSE_FLOOR_SWITCH_FROM_PILLARS),
    SCENE_EXIT(VENUS_LIGHTHOUSE_PILLARS_TO_STATUE_ROW_NORTH,
               VenusLighthouse,
               VENUS_LIGHTHOUSE_STATUE_ROW_FROM_PILLARS_NORTH),
    SCENE_EXIT(VENUS_LIGHTHOUSE_PILLARS_TO_STATUE_ROW_WEST,
               VenusLighthouse,
               VENUS_LIGHTHOUSE_STATUE_ROW_FROM_PILLARS_WEST),
    SCENE_EXIT(VENUS_LIGHTHOUSE_STATUE_ROW_TO_PILLARS_NORTH,
               VenusLighthouse,
               VENUS_LIGHTHOUSE_PILLARS_FROM_STATUE_ROW_NORTH),
    SCENE_EXIT(VENUS_LIGHTHOUSE_STATUE_ROW_TO_PILLARS_WEST,
               VenusLighthouse,
               VENUS_LIGHTHOUSE_PILLARS_FROM_STATUE_ROW_WEST),
    SCENE_EXIT(VENUS_LIGHTHOUSE_STATUE_ROW_TO_SMALL_ROOM,
               VenusLighthouse,
               VENUS_LIGHTHOUSE_SMALL_ROOM_FROM_STATUE_ROW),
    SCENE_EXIT(VENUS_LIGHTHOUSE_GREAT_STATUE_TO_FLOOR_SWITCH,
               VenusLighthouse,
               VENUS_LIGHTHOUSE_FLOOR_SWITCH_FROM_GREAT_STATUE),
    SCENE_EXIT(VENUS_LIGHTHOUSE_GREAT_STATUE_TO_SMALL_ROOM,
               VenusLighthouse,
               VENUS_LIGHTHOUSE_SMALL_ROOM_FROM_GREAT_STATUE),
    SCENE_EXIT(VENUS_LIGHTHOUSE_FLOOR_SWITCH_TO_PILLARS,
               VenusLighthouse,
               VENUS_LIGHTHOUSE_PILLARS_FROM_FLOOR_SWITCH),
    SCENE_EXIT(VENUS_LIGHTHOUSE_SMALL_ROOM_TO_STATUE_ROW,
               VenusLighthouse,
               VENUS_LIGHTHOUSE_STATUE_ROW_FROM_SMALL_ROOM),
    SCENE_EXIT(VENUS_LIGHTHOUSE_SMALL_ROOM_TO_GREAT_STATUE,
               VenusLighthouse,
               VENUS_LIGHTHOUSE_GREAT_STATUE_FROM_SMALL_ROOM),
    SCENE_EXIT(VENUS_LIGHTHOUSE_FLOOR_SWITCH_TO_GREAT_STATUE,
               VenusLighthouse,
               VENUS_LIGHTHOUSE_GREAT_STATUE_FROM_FLOOR_SWITCH),
    SCENE_EXIT(VENUS_LIGHTHOUSE_CARRY_STONE_TO_RELIEFS_WEST,
               VenusLighthouse,
               VENUS_LIGHTHOUSE_RELIEFS_FROM_CARRY_STONE_WEST),
    SCENE_EXIT(VENUS_LIGHTHOUSE_CARRY_STONE_TO_RELIEFS_EAST,
               VenusLighthouse,
               VENUS_LIGHTHOUSE_RELIEFS_FROM_CARRY_STONE_EAST),
    SCENE_EXIT(VENUS_LIGHTHOUSE_CARRY_STONE_TO_PILLARS,
               VenusLighthouse,
               VENUS_LIGHTHOUSE_PILLARS_FROM_CARRY_STONE),
    SCENE_EXITS_END,
};

// The statues' actor script. They are drawn grey (VENUS_COLOR_MARK), and never
// pushed (SW_VENUS_IMMOVABLE).
static Sint32 VenusGreyStatueScript[] = {
    SC_SET(SW_TIMER, VENUS_COLOR_MARK(SPRITE_COLOR_GREY)),
    SC_SET(SW_VENUS_IMMOVABLE, 1),
    SC_CALL(scVenusLighthouseApplyMarkedColor),
    SC_END,
};

// The actor script of the World Map's picture of Venus Lighthouse, placed at
// three fifths of its size, with no collision.
static Sint32 VenusMiniatureLighthouseScript[] = {
    SC_SET(SW_SCALE_X, toFIXED(3) / 5),
    SC_SET(SW_SCALE_Y, toFIXED(3) / 5),
    SC_SET(SW_COLLISION, 0),
    SC_CALL(scVenusLighthouseClearScriptedSpriteFlags),
    SC_END,
};

ACTOR_PLACE ActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_KRADEN,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    8,
                    0,
                    8,
                    FACING_NORTH,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_ALEX,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    8,
                    0,
                    8,
                    FACING_NORTH,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_LADY_STATUE,
                    CONDITION_ALWAYS,
                    (Sint32)VenusGreyStatueScript,
                    664,
                    0,
                    792,
                    FACING_SOUTH,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_OLD_MAN_IN_BLUE_CAP,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    8,
                    0,
                    12,
                    FACING_SOUTH,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_MAN_WITH_GLASSES,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    8,
                    0,
                    12,
                    FACING_SOUTH,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_OLD_MAN_IN_BLUE_CAP,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    8,
                    0,
                    8,
                    FACING_EAST,
                    TALK_FACING_PARTY,
                    0),
    ACTOR_PLACEMENT(SPRITE_SPIRAL_PILLAR,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    872,
                    0,
                    120,
                    FACING_NORTH,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_SPIRAL_PILLAR,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    840,
                    0,
                    104,
                    FACING_NORTH,
                    TALK_FACING_KEEP,
                    1),
    ACTOR_PLACEMENT(SPRITE_WORLD_MAP_VENUS_LIGHTHOUSE,
                    CONDITION_ALWAYS,
                    (Sint32)VenusMiniatureLighthouseScript,
                    488,
                    0,
                    536,
                    FACING_SOUTH,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_LADY_STATUE,
                    CONDITION_ALWAYS,
                    (Sint32)VenusGreyStatueScript,
                    72,
                    0,
                    104,
                    FACING_SOUTH,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_LADY_STATUE,
                    CONDITION_ALWAYS,
                    (Sint32)VenusGreyStatueScript,
                    72,
                    0,
                    168,
                    FACING_SOUTH,
                    TALK_FACING_KEEP,
                    1),
    ACTOR_PLACEMENT(SPRITE_LADY_STATUE,
                    CONDITION_ALWAYS,
                    (Sint32)VenusGreyStatueScript,
                    168,
                    0,
                    104,
                    FACING_SOUTH,
                    TALK_FACING_KEEP,
                    1),
    ACTOR_PLACEMENT(SPRITE_LADY_STATUE,
                    CONDITION_ALWAYS,
                    (Sint32)VenusGreyStatueScript,
                    168,
                    0,
                    168,
                    FACING_SOUTH,
                    TALK_FACING_KEEP,
                    1),
    ACTOR_PLACEMENT(SPRITE_LADY_STATUE,
                    CONDITION_ALWAYS,
                    (Sint32)VenusGreyStatueScript,
                    72,
                    0,
                    344,
                    FACING_SOUTH,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_LADY_STATUE,
                    CONDITION_ALWAYS,
                    (Sint32)VenusGreyStatueScript,
                    104,
                    0,
                    344,
                    FACING_SOUTH,
                    TALK_FACING_KEEP,
                    1),
    ACTOR_PLACEMENT(SPRITE_LADY_STATUE,
                    CONDITION_ALWAYS,
                    (Sint32)VenusGreyStatueScript,
                    136,
                    0,
                    344,
                    FACING_SOUTH,
                    TALK_FACING_KEEP,
                    1),
    ACTOR_PLACEMENT(SPRITE_LADY_STATUE,
                    CONDITION_ALWAYS,
                    (Sint32)VenusGreyStatueScript,
                    168,
                    0,
                    344,
                    FACING_SOUTH,
                    TALK_FACING_KEEP,
                    1),
    ACTOR_PLACEMENT(SPRITE_LADY_STATUE,
                    CONDITION_ALWAYS,
                    (Sint32)VenusGreyStatueScript,
                    200,
                    0,
                    344,
                    FACING_SOUTH,
                    TALK_FACING_KEEP,
                    1),
    {SCENE_TABLE_END},
};

static ACTOR_PLACE VenusLighthouseOpeningActorPlacements[] = {
    ACTOR_PLACEMENT(ACTOR_FELIX,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    8,
                    0,
                    8,
                    FACING_NORTH,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(ACTOR_JENNA,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    8,
                    0,
                    8,
                    FACING_NORTH,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_KRADEN,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    8,
                    0,
                    8,
                    FACING_NORTH,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_ALEX,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    8,
                    0,
                    8,
                    FACING_NORTH,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_LADY_STATUE,
                    CONDITION_ALWAYS,
                    (Sint32)VenusGreyStatueScript,
                    664,
                    0,
                    792,
                    FACING_SOUTH,
                    TALK_FACING_KEEP,
                    0),
    {SCENE_TABLE_END},
};

CUE SceneCues[] = {
    {CUE_EXIT,
     VENUS_LIGHTHOUSE_VENUS_LIGHTHOUSE_ENTRANCE, CONDITION_ALWAYS,
     VENUS_LIGHTHOUSE_VENUS_LIGHTHOUSE_ENTRANCE},
    {CUE_EXIT,
     VENUS_LIGHTHOUSE_FRONT_ROOM_TO_RELIEFS, CONDITION_ALWAYS,
     VENUS_LIGHTHOUSE_FRONT_ROOM_TO_RELIEFS},
    {CUE_EXIT,
     VENUS_LIGHTHOUSE_RELIEFS_TO_FRONT_ROOM, CONDITION_ALWAYS,
     VENUS_LIGHTHOUSE_RELIEFS_TO_FRONT_ROOM},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     VENUS_LIGHTHOUSE_RELIEFS_TO_CARRY_STONE_EAST, CONDITION_ALWAYS,
     VENUS_LIGHTHOUSE_RELIEFS_TO_CARRY_STONE_EAST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     VENUS_LIGHTHOUSE_RELIEFS_TO_CARRY_STONE_WEST, CONDITION_ALWAYS,
     VENUS_LIGHTHOUSE_RELIEFS_TO_CARRY_STONE_WEST},
    {CUE_EXIT,
     VENUS_LIGHTHOUSE_RELIEFS_TO_PILLARS, CONDITION_ALWAYS,
     VENUS_LIGHTHOUSE_RELIEFS_TO_PILLARS},
    {CUE_EXIT,
     VENUS_LIGHTHOUSE_PILLARS_TO_RELIEFS, CONDITION_ALWAYS,
     VENUS_LIGHTHOUSE_PILLARS_TO_RELIEFS},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     VENUS_LIGHTHOUSE_PILLARS_TO_CARRY_STONE, CONDITION_ALWAYS,
     VENUS_LIGHTHOUSE_PILLARS_TO_CARRY_STONE},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     VENUS_LIGHTHOUSE_PILLARS_TO_FLOOR_SWITCH, CONDITION_ALWAYS,
     VENUS_LIGHTHOUSE_PILLARS_TO_FLOOR_SWITCH},
    {CUE_EXIT,
     VENUS_LIGHTHOUSE_PILLARS_TO_STATUE_ROW_NORTH, CONDITION_ALWAYS,
     VENUS_LIGHTHOUSE_PILLARS_TO_STATUE_ROW_NORTH},
    {CUE_EXIT,
     VENUS_LIGHTHOUSE_PILLARS_TO_STATUE_ROW_WEST, CONDITION_ALWAYS,
     VENUS_LIGHTHOUSE_PILLARS_TO_STATUE_ROW_WEST},
    {CUE_EXIT,
     VENUS_LIGHTHOUSE_STATUE_ROW_TO_PILLARS_NORTH, CONDITION_ALWAYS,
     VENUS_LIGHTHOUSE_STATUE_ROW_TO_PILLARS_NORTH},
    {CUE_EXIT,
     VENUS_LIGHTHOUSE_STATUE_ROW_TO_PILLARS_WEST, CONDITION_ALWAYS,
     VENUS_LIGHTHOUSE_STATUE_ROW_TO_PILLARS_WEST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     VENUS_LIGHTHOUSE_STATUE_ROW_TO_SMALL_ROOM, CONDITION_ALWAYS,
     VENUS_LIGHTHOUSE_STATUE_ROW_TO_SMALL_ROOM},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     VENUS_LIGHTHOUSE_GREAT_STATUE_TO_FLOOR_SWITCH, CONDITION_ALWAYS,
     VENUS_LIGHTHOUSE_GREAT_STATUE_TO_FLOOR_SWITCH},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     VENUS_LIGHTHOUSE_GREAT_STATUE_TO_SMALL_ROOM, CONDITION_ALWAYS,
     VENUS_LIGHTHOUSE_GREAT_STATUE_TO_SMALL_ROOM},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     VENUS_LIGHTHOUSE_FLOOR_SWITCH_TO_PILLARS, CONDITION_ALWAYS,
     VENUS_LIGHTHOUSE_FLOOR_SWITCH_TO_PILLARS},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     VENUS_LIGHTHOUSE_FLOOR_SWITCH_STAIRS, CONDITION_ALWAYS,
     VENUS_LIGHTHOUSE_FLOOR_SWITCH_STAIRS},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN,
     VENUS_LIGHTHOUSE_SMALL_ROOM_TO_STATUE_ROW, CONDITION_ALWAYS,
     VENUS_LIGHTHOUSE_SMALL_ROOM_TO_STATUE_ROW},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     VENUS_LIGHTHOUSE_SMALL_ROOM_TO_GREAT_STATUE, CONDITION_ALWAYS,
     VENUS_LIGHTHOUSE_SMALL_ROOM_TO_GREAT_STATUE},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     VENUS_LIGHTHOUSE_FLOOR_SWITCH_TO_GREAT_STATUE, CONDITION_ALWAYS,
     VENUS_LIGHTHOUSE_FLOOR_SWITCH_TO_GREAT_STATUE},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     VENUS_LIGHTHOUSE_CARRY_STONE_TO_RELIEFS_WEST, CONDITION_ALWAYS,
     VENUS_LIGHTHOUSE_CARRY_STONE_TO_RELIEFS_WEST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     VENUS_LIGHTHOUSE_CARRY_STONE_TO_RELIEFS_EAST, CONDITION_ALWAYS,
     VENUS_LIGHTHOUSE_CARRY_STONE_TO_RELIEFS_EAST},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP,
     VENUS_LIGHTHOUSE_CARRY_STONE_TO_PILLARS, CONDITION_ALWAYS,
     VENUS_LIGHTHOUSE_CARRY_STONE_TO_PILLARS},
    {CUE_STEP,
     METATILE_BEHAVIOR_VENUS_LIGHTHOUSE_BARRIER, FLAG_VENUS_LIGHTHOUSE_SWITCH_HELD,
     SCRIPT_REF(scVenusLighthouseRepelLeader)},
    {CUE_STEP,
     METATILE_BEHAVIOR_VENUS_LIGHTHOUSE_FLOOR_SWITCH, CONDITION_ALWAYS,
     SCRIPT_REF(scVenusLighthouseStepOnFloorSwitch)},
    {CUE_EXAMINE,
     METATILE_BEHAVIOR_VENUS_LIGHTHOUSE_FIRST_RELIEF, CONDITION_ALWAYS,
     SCRIPT_REF(scVenusLighthouseReadRelief)},
    {CUE_EXAMINE,
     METATILE_BEHAVIOR_VENUS_LIGHTHOUSE_FIRST_RELIEF + 1,
     CONDITION_ALWAYS, SCRIPT_REF(scVenusLighthouseReadRelief)},
    {CUE_EXAMINE,
     METATILE_BEHAVIOR_VENUS_LIGHTHOUSE_FIRST_RELIEF + 2,
     CONDITION_ALWAYS, SCRIPT_REF(scVenusLighthouseReadRelief)},
    {CUE_EXAMINE,
     METATILE_BEHAVIOR_VENUS_LIGHTHOUSE_FIRST_RELIEF + 3,
     CONDITION_ALWAYS, SCRIPT_REF(scVenusLighthouseReadRelief)},
    {CUE_EXAMINE,
     METATILE_BEHAVIOR_VENUS_LIGHTHOUSE_FIRST_RELIEF + 4,
     CONDITION_ALWAYS, SCRIPT_REF(scVenusLighthouseReadRelief)},
    {CUE_EXAMINE,
     METATILE_BEHAVIOR_VENUS_LIGHTHOUSE_TRUE_HEART_RELIEF, CONDITION_ALWAYS,
     SCRIPT_REF(scVenusLighthouseReadTrueHeart)},
    {PSYNERGY_ANYWHERE(ABILITY_REVEAL, PSYNERGY_PHASE_ACTS),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scVenusLighthouseRevealPaths)},
    {PSYNERGY_ANYWHERE(ABILITY_REVEAL, PSYNERGY_PHASE_FADES),
     0, CONDITION_ALWAYS,
     SCRIPT_REF(scVenusLighthouseHidePaths)},
    {CUE_TABLE_END},
};
