// The four small caves that each keep a Summon's stone tablet, in four scenes
// that share this overlay. In Indra Cavern, west of where the Lemurian ship
// lands on Indra (SceneIdIndraCavern), Lash ties a rope up to a ledge and Move
// pushes a stone pillar across a gap, so that Felix can leap to Zagan's tablet
// (scCavernsJumpEastAcrossGap). In Osenia Cavern, far north of Mikasalla
// (OseniaCavern), a maze of rocks walls Megaera's tablet in: Felix climbs down
// a hole into a tunnel, and Scoop digs the hole at its other end
// (scCavernsScoopOseniaPassage). In Atteka Cavern, which only the flying ship
// reaches (AttekaCavern), Parch dries the pool before Coatlicue's tablet
// (scCavernsParchAttekaWater). In Angara Cavern, north of Loho (AngaraCavern),
// a stone door leads down to Haurus's chamber (scCavernsOpenAngaraDoor), where
// two grey spiral blocks are pushed, Moved and Carried until one stands on the
// other as a step up to the tablet (scCavernsFinishMovingAngaraBlock).

#include "field/script_inline.h"
#include "flags.h"
#include "macros.h"
#include "field/field_engine.h"
#include "field/map_grid.h"
#include "field/field_psynergy_state.h"
#include "scene/exits/caverns.h"
#include "scene/exits/world_map.h"

// Story flags: Osenia Cavern's passage dug open by Scoop, Atteka Cavern's water
// dried by Parch.
#define FLAG_OSENIA_CAVERN_SCOOPED   0x9af
#define FLAG_ATTEKA_CAVERN_PARCHED   0x917
// Angara Cavern: one block carried on top of the other, and the metatiles about
// the block's path raised while it moves.
#define FLAG_ANGARA_BLOCK_ON_TOP     FLAG_SCENE_TEMP(0x12)
#define FLAG_ANGARA_METATILES_RAISED FLAG_SCENE_TEMP(0x13)
// Indra Cavern: set once Lash has tied the rope between its posts.
#define FLAG_INDRA_ROPE_TIED         FLAG_SCENE_TEMP(0x00)

// The map metatiles the caves' step, examine and Psynergy cues answer.
typedef enum CAVERNS_METATILE_BEHAVIOR
{
    METATILE_BEHAVIOR_WEST_HOLE    = 2,  // Osenia Cavern's two holes down to
                                         // the tunnel: the west one, and the
                                         // one Scoop digs. Each takes the
                                         // number of the exit it leads down by.
    METATILE_BEHAVIOR_SCOOPED_HOLE = 3,
    METATILE_BEHAVIOR_SCOOP_SAND   = 10, // The sand in the pocket of rocks
                                         // where Scoop digs the second hole.
    METATILE_BEHAVIOR_GAP_EDGE     = 10, // Indra Cavern's ledge edge by Zagan's
                                         // tablet, over the gap.
    METATILE_BEHAVIOR_GREEN_POOL   = 60, // Atteka Cavern's green pool before
                                         // Coatlicue's tablet.
    // Angara Cavern's stone door to Haurus's chamber, which takes the number of
    // the exit it leads through.
    METATILE_BEHAVIOR_HAURUS_DOOR  = 8
} CAVERNS_METATILE_BEHAVIOR;

static Sint16       AngaraCavernBlocks[];
static SCENE_REGION OseniaCavernRegions[];
static ACTOR_PLACE  CavernsPlacements[];
static ACTOR_PLACE  IndraCavernPlacements[];
static ACTOR_PLACE  AngaraCavernPlacements[];
static CUE          OseniaCavernCues[];
static CUE          IndraCavernCues[];
static CUE          AttekaCavernCues[];
static CUE          AngaraCavernCues[];

static void         scCavernsPlaceAngaraBlocks(const Sint16 *data);
static void         scCavernsPrepareOsenia(void);
static void         scCavernsPrepareAtteka(void);
static void         scCavernsInitIndra(void);
static void         scCavernsPrepareAngara(void);
static void         scCavernsInitAngara(void);
// Jumps the leader across to the position given when nothing is in the way.
static Bool         scCavernsJumpAcross(ACTOR *actor, FIELD_COORDINATE *pos);

#define EFFECT_SET_MODE   fdActorSelectAnimation
#define EFFECT_SET_SCRIPT fdActorStartScript
#define EFFECT_SPRITE_PRIORITY
#include "shared/field_effect_spawn.c"

struct ACTOR;

extern Uint32         FieldEffectShortScript[];

extern Uint32         FieldEffectMediumScript[];
extern Uint32         FieldEffectLongScript[];

const SCENE_ENTRANCE *scGetEntrances(void)
{
    return SceneEntrances;
}

const SCENE_REGION *scGetExitRegions(void)
{
    const SCENE_REGION *result = NULL;

    if (MainRoutineStateWork.next == SCENE_OSENIA_CAVERN)
        result = OseniaCavernRegions;
    return result;
}

const Uint32 *scGetExits(void)
{
    return SceneExits;
}

const ACTOR_PLACE *scGetActorPlacements(void)
{
    Sint32 scene = MainRoutineStateWork.next;

    if (scene == SCENE_INDRA_CAVERN)
        return IndraCavernPlacements;
    if (scene == SCENE_ANGARA_CAVERN)
        return AngaraCavernPlacements;
    return CavernsPlacements;
}

#include "shared/map_metatile_get.c"
#include "shared/map_metatile_set.c"

#include "shared/actor_wait_until_landed.c"

// Nothing visible happens: Angara Cavern's two spiral blocks are made solid
// where they stand. The ground under each is raised by a block's height, two
// steps, and its metatile marked as one the leader jumps onto, so that Felix
// can climb onto a block and stand on it.
static void scCavernsPlaceAngaraBlocks(const Sint16 *data)
{
    const Uint16 *ids    = (const Uint16 *)data;
    ACTOR        *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    ACTOR        *actor;
    Sint32        height;
    Sint32        metatile;

    for (; *ids != ACTOR_LIST_END; ids++)
    {
        actor                 = fdActorGetById(*ids);
        actor->motionFlags    = 0;
        actor->collisionFlags = 0;
        actor->bounce         = 0;
        fdActorSetSpriteFlags((ACTOR *)actor, 0);
        height = METATILE_HEIGHT_STEPS(
                     fdMapGetTerrainHeight(0, actor->x.fixed, actor->z.fixed))
               + 2;
        fdMapGridSetMetatileHeight(actor->x.fixed, actor->z.fixed, 0, height);
        fdMapGridSetMetatileHeight(actor->x.fixed, actor->z.fixed, 2, height);
        metatile = scMapMetatileGetAttributes(
            0, FIELD_METATILE(actor->x.fixed), FIELD_METATILE(actor->z.fixed));
        actor->sceneWord = metatile;
        scMapMetatileSetAttributes(0,
                                   FIELD_METATILE(actor->x.fixed),
                                   FIELD_METATILE(actor->z.fixed),
                                   metatile | MAP_METATILE_JUMP);
    }
    if (slGameFlagGet(FLAG_KEEP_PARTY_POSITION))
    {
        slSynch(1);
        leader->y.fixed = leader->groundHeight = fdMapGetTerrainHeight(
            leader->layer, leader->x.fixed, leader->z.fixed);
        leader->velocityY = 0;
        leader->targetY   = ACTOR_NO_TARGET;
        fdCameraFollowActor(MainRoutineStateWork.leaderActorId, 0);
    }
}

// The terrain height of layer 2 at a point.
static __inline__ Sint32 scCavernsGetLayer2Height(Sint32 x, Sint32 z)
{
    return fdMapGetTerrainHeight(2, x, z);
}

// The whole pixels of an actor's z coordinate.
static __inline__ Sint32 scActorGetPixelZ(ACTOR *actor)
{
    return actor->z.part[0].integer;
}

// Sets the layer 2 metatile at (x, z), 16.16 pixels, to the ground height there
// plus offset, in height steps, with `height` keeping it.
#define SET_METATILE_HEIGHT(x, z)                                              \
    height = METATILE_HEIGHT_STEPS(scCavernsGetLayer2Height(x, z)) + offset;   \
    scFieldMapGridSetMetatileHeight(x, z, 2, height)

// The z of Angara Cavern's two rows of metatiles the blocks start in: the
// second block's, and the first's south of it.
#define ANGARA_NORTH_ROW_Z 536
#define ANGARA_SOUTH_ROW_Z 552

// Nothing visible happens: while a spiral block moves, the floor around its
// path in Angara's chamber is raised out of its way (`offset` 1) and lowered
// back afterwards (-1), by eight steps: the two metatiles by the ledge while
// the block is up on it, else the three metatiles of whichever of the two rows
// the block is not in.
static void scCavernsShiftAngaraMetatileHeights(Sint32 offset)
{
    ACTOR *block = FieldStateWork->movedBlock;
    Sint32 height;

    offset <<= 3;
    if (block->y.part[0].integer > 31
        || fdScriptGetFlag(FLAG_ANGARA_METATILES_RAISED))
    {
        SET_METATILE_HEIGHT(toFIXED(568), toFIXED(ANGARA_NORTH_ROW_Z));
        SET_METATILE_HEIGHT(toFIXED(584), toFIXED(ANGARA_SOUTH_ROW_Z));
        if (offset == 8)
            fdScriptSetFlag(FLAG_ANGARA_METATILES_RAISED);
        else
            fdScriptClearFlag(FLAG_ANGARA_METATILES_RAISED);
    }
    else if (scActorGetPixelZ(block) == ANGARA_NORTH_ROW_Z
             || fdScriptGetFlag(FLAG_ANGARA_METATILES_RAISED))
    {
        SET_METATILE_HEIGHT(toFIXED(536), toFIXED(ANGARA_SOUTH_ROW_Z));
        SET_METATILE_HEIGHT(toFIXED(552), toFIXED(ANGARA_SOUTH_ROW_Z));
        SET_METATILE_HEIGHT(toFIXED(568), toFIXED(ANGARA_SOUTH_ROW_Z));
        // DEAD: offset is 8 or -8, never 6, so this branch only clears the
        // flag; the ROM keeps the compare and the set.
        if (offset == 6)
            fdScriptSetFlag(FLAG_ANGARA_METATILES_RAISED);
        else
            fdScriptClearFlag(FLAG_ANGARA_METATILES_RAISED);
    }
    else
    {
        SET_METATILE_HEIGHT(toFIXED(536), toFIXED(ANGARA_NORTH_ROW_Z));
        SET_METATILE_HEIGHT(toFIXED(552), toFIXED(ANGARA_NORTH_ROW_Z));
        SET_METATILE_HEIGHT(toFIXED(568), toFIXED(ANGARA_NORTH_ROW_Z));
    }
}

// Nothing visible happens as Felix starts to push, Move or Carry one of the two
// spiral blocks in Angara Cavern's chamber: the game finds the block (the one
// ahead of him, or the one the Psynergy's hand holds) and lowers the ground
// under it back to the floor, so that the block can leave its metatile.
static void scCavernsStartMovingAngaraBlock(void)
{
    FIXED               pos[3];
    FIELD_STATE        *state   = RamHeapSlots->fieldState;
    FIELD_EFFECT_STATE *current = RamHeapSlots->fieldEffectState;
    const Uint16       *ids     = (const Uint16 *)AngaraCavernBlocks;
    ACTOR              *actor   = NULL;
    ACTOR              *leader;
    Sint32              height;
    Sint32              angle;

    state->movedBlock = NULL;
    if (current != NULL && state->psynergy != 0)
    {
        actor = state->movedBlock = current->target;
        if (current->ability != ABILITY_CARRY)
            scCavernsShiftAngaraMetatileHeights(1);
    }
    else
    {
        leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
        angle  = FACING_QUARTER(leader->facing + DEGtoANG(45));
        pos[0] = leader->x.fixed;
        pos[1] = leader->y.fixed;
        pos[2] = leader->z.fixed;
        slVectorAddPolarOffset(toFIXED(16), angle, pos);
        while (*ids != ACTOR_LIST_END)
        {
            actor = fdActorGetById(*ids);
            if (FIELD_METATILE(pos[0]) == FIELD_METATILE(actor->x.fixed)
                && pos[1] / toFIXED(1) == actor->y.fixed / toFIXED(1)
                && FIELD_METATILE(pos[2]) == FIELD_METATILE(actor->z.fixed))
                break;
            ids++;
            actor = NULL;
        }
        if (actor == NULL)
            return;
        state->movedBlock = actor;
        scCavernsShiftAngaraMetatileHeights(1);
    }
    height = METATILE_HEIGHT_STEPS(
                 fdMapGetTerrainHeight(0, actor->x.fixed, actor->z.fixed))
           - 2;
    fdMapGridSetMetatileHeight(actor->x.fixed, actor->z.fixed, 0, height);
    fdMapGridSetMetatileHeight(actor->x.fixed, actor->z.fixed, 2, height);
    scMapMetatileSetAttributes(0,
                               FIELD_METATILE(actor->x.fixed),
                               FIELD_METATILE(actor->z.fixed),
                               actor->sceneWord);
}

// A dust puff loses a DUST_DRAG_X-th of its speed east or west each tick, and a
// DUST_DRAG_Z-th of its speed north or south.
enum
{
    DUST_DRAG_X = 12,
    DUST_DRAG_Z = 10
};

// One puff of the ring of dust a fallen block throws up: each tick it drifts
// outwards, slows, grows and spins.
static void scCavernsDriftDust(FIELD_OBJECT *object)
{
    FIELD_EFFECT *effect      = &object->effect;

    effect->x                += effect->velocity.x;
    effect->y                += effect->velocity.y;
    effect->z                += effect->velocity.z;
    effect->velocity.x       -= effect->velocity.x / DUST_DRAG_X;
    effect->velocity.z       -= effect->velocity.z / DUST_DRAG_Z;
    effect->scaleX           += effect->scaleRateX;
    effect->scaleY           += effect->scaleRateY;
    effect->sprite->rotation += effect->spin;
}

// The block stacked on top of the other, each tick: Felix is drawn in front of
// it while he stands south of it, and behind it otherwise.
static void scCavernsLayerLeaderByTopBlock(ACTOR *actor)
{
    ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);

    if (leader->z.fixed > actor->z.fixed)
    {
        leader->priorityFlags |= ACTOR_PRIORITY_OVERHEAD;
    }
    else
    {
        leader->priorityFlags &=
            ~(ACTOR_PRIORITY_UNDERFOOT | ACTOR_PRIORITY_OVERHEAD);
    }
}

// When a push, Move or Carry has finished moving one of the spiral blocks in
// Angara Cavern's chamber, a block left with no ground under it drops: onto the
// floor below with a thump and a ring of dust, or onto the other block, where
// it stays, the two stacked into a step up to Haurus's tablet. Then the ground
// under the block rises again so that it stands solid where it is. A block
// dropping onto a metatile that has a behaviour sinks out of sight instead, as
// a yellow block, and is gone.
static void scCavernsFinishMovingAngaraBlock(void)
{
    FIXED               velocity[3];
    EFFECT_OPTIONS      options;
    FIELD_STATE        *state;
    FIELD_EFFECT_STATE *current;
    ACTOR              *actor;
    ACTOR              *other;
    Sint32              height;
    Sint32              value;

    state   = RamHeapSlots->fieldState;
    current = RamHeapSlots->fieldEffectState;
    actor   = state->movedBlock;
    if (current != NULL && state->psynergy != 0)
    {
        if (current->ability != ABILITY_CARRY)
            scCavernsShiftAngaraMetatileHeights(-1);
    }
    else
    {
        scCavernsShiftAngaraMetatileHeights(-1);
    }
    if (fdMapGetTerrainHeight(0, actor->x.fixed, actor->z.fixed)
        != actor->y.fixed)
    {
        Sint32 kind;
        // Default: no offset until the landing tile gives the block one.
        Sint32 zOffsetMetatiles = 0;

        actor->layer            = 2;
        actor->motionFlags      = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
        actor->bounce           = 0;
        slSynch(1);
        kind =
            fdMapGridGetMetatileBehaviorAt(2, actor->x.fixed, actor->z.fixed);
        if (kind != 0)
        {
            ACTOR *spawned;

            zOffsetMetatiles      = kind + 2;
            actor->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;
            REG_BLDALPHA          = BLEND_ALPHA(0, 16);
            REG_BLDCNT            = BLDCNT_TGT1_OBJ | BLDCNT_TGT2_ALL;
            spawned               = scPlaceTranslucentBlackActorFX(
                actor->x.fixed,
                0,
                actor->z.fixed + FIELD_METATILE_ORIGIN(zOffsetMetatiles),
                SPRITE_YELLOW_BLOCK);
            slSoundPlay(SE_DUST_PUFF);
            scActorWaitUntilLanded(actor);
            scActorWaitUntilLanded(actor);
            actor->x.fixed = actor->y.fixed = actor->z.fixed = 0;
            fdActorRelease(spawned);
            slSynch(1);
            REG_BLDCNT = 0;
        }
        else
        {
            Sint32 angle;
            Uint32 i;

            scActorWaitUntilLanded(actor);
            scActorWaitUntilLanded(actor);
            slSoundPlay(SE_THUMP);
            options.palette     = SPRITE_COLOR_WHITE;
            options.priority    = 2;
            options.update      = scCavernsDriftDust;
            options.startScaleX = toFIXED(4) / 5;
            options.startScaleY = toFIXED(4) / 5;
            i                   = 0;
            do
            {
                angle        = i * (TRIG_TURN / DUST_RING_PUFFS);
                velocity[0]  = slCos(angle) * 2;
                velocity[1]  = 0;
                velocity[2]  = slSin(angle) * 2;
                velocity[0] += velocity[0] >> 1;
                velocity[0] += (Uint16)(slRandom() * 3 >> 2) - (toFIXED(3) / 8);
                velocity[2] +=
                    (Uint16)(slRandom() * 3 >> 3) - (toFIXED(3) / 16);
                scFieldEffectSpawn(actor->x.fixed,
                                   actor->y.fixed,
                                   actor->z.fixed,
                                   velocity[0],
                                   velocity[1],
                                   velocity[2],
                                   EFFECT_USE_UPDATE | EFFECT_USE_START_SCALE
                                       | EFFECT_USE_PRIORITY
                                       | EFFECT_USE_PALETTE,
                                   &options);
                i++;
            } while (i <= DUST_RING_PUFFS);
        }
        actor->motionFlags = 0;
        actor->layer       = 0;
        // The velocity array is reused for the position under the actor.
        velocity[0]        = actor->x.fixed;
        velocity[1]        = actor->y.fixed - toFIXED(16);
        velocity[2]        = actor->z.fixed;
        other              = fdActorFindAtMetatile(velocity, 1);
        if (other != NULL)
        {
            actor->update     = (OBJECT_UPDATE)scCavernsLayerLeaderByTopBlock;
            actor->sceneCount = 1;
            other->sceneCount = 1;
            slGameFlagSet(FLAG_ANGARA_BLOCK_ON_TOP);
        }
    }
    height = METATILE_HEIGHT_STEPS(
                 fdMapGetTerrainHeight(0, actor->x.fixed, actor->z.fixed))
           + 2;
    fdMapGridSetMetatileHeight(actor->x.fixed, actor->z.fixed, 0, height);
    fdMapGridSetMetatileHeight(actor->x.fixed, actor->z.fixed, 2, height);
    value = scMapMetatileGetAttributes(
        0, FIELD_METATILE(actor->x.fixed), FIELD_METATILE(actor->z.fixed));
    actor->sceneWord = value;
    scMapMetatileSetAttributes(0,
                               FIELD_METATILE(actor->x.fixed),
                               FIELD_METATILE(actor->z.fixed),
                               value | MAP_METATILE_JUMP);
}

const CUE *scGetCues(void)
{
    Sint32 scene = MainRoutineStateWork.next;

    if (scene == SCENE_INDRA_CAVERN)
        return IndraCavernCues;
    if (scene == SCENE_ATTEKA_CAVERN)
        return AttekaCavernCues;
    if (scene == SCENE_ANGARA_CAVERN)
        return AngaraCavernCues;
    return OseniaCavernCues;
}

Sint32 scInit(void)
{
    FieldStateWork->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
    if (MainRoutineStateWork.next == SCENE_INDRA_CAVERN)
        scCavernsInitIndra();
    if (MainRoutineStateWork.next == SCENE_ANGARA_CAVERN)
        scCavernsInitAngara();
    return 0;
}

Sint32 scPrepareMap(void)
{
    Sint32 scene = MainRoutineStateWork.next;

    if (scene == SCENE_OSENIA_CAVERN)
        scCavernsPrepareOsenia();
    else if (scene == SCENE_ATTEKA_CAVERN)
        scCavernsPrepareAtteka();
    else if (scene == SCENE_ANGARA_CAVERN)
        scCavernsPrepareAngara();
    return 0;
}

// Indra Cavern's row of metatiles the pillar stands and moves in (z 168), and
// the column of its metatile marked as a gap to jump onto, which is copied
// under the pillar.
#define INDRA_PILLAR_ROW 10
#define INDRA_GAP_COLUMN 16

// Indra Cavern's things: the post on the floor with the rope Lash throws, the
// post up on the east ledge it is tied to, and the stone pillar Move pushes
// across the gap between the ledges.
typedef enum INDRA_CAVERN_ACTOR_ID
{
    ACTOR_LOWER_ROPE_POST = ACTOR_FIRST_PLACED,
    ACTOR_UPPER_ROPE_POST,
    ACTOR_PILLAR
} INDRA_CAVERN_ACTOR_ID;

// Indra Cavern on entry: the rope lies by its post, or runs up to the ledge
// once Lash has tied it (FLAG_INDRA_ROPE_TIED); the stone pillar stands still,
// and its metatile is one the leader jumps onto.
static void scCavernsInitIndra(void)
{
    ACTOR *actor;

    fdActorGetById(ACTOR_FELIX)->priorityFlags |= ACTOR_PRIORITY_IGNORES_RISES;
    fdRopeInit();
    fdRopePlace(
        0, FLAG_INDRA_ROPE_TIED, ACTOR_LOWER_ROPE_POST, ACTOR_UPPER_ROPE_POST);
    actor              = fdActorGetById(ACTOR_PILLAR);
    actor->motionFlags = 0;
    {
        Sint32 row = INDRA_PILLAR_ROW;

        fdMapCopyMetatileAttributeRect(
            INDRA_GAP_COLUMN, row, 1, 1, FIELD_METATILE(actor->x.fixed), row);
    }
}

// Move on the stone pillar at the edge of the ledge by Zagan's tablet pushes it
// one metatile east into the gap; afterwards its new metatile is the one the
// leader jumps onto, and the metatiles it left are plain floor again.
static void scCavernsMoveIndraPillar(Sint32 unused, Sint32 id)
{
    ACTOR *actor       = fdActorGetById(id);

    actor->motionFlags = 0;
    fdMapCopyMetatileAttributeRect(13, 12, 2, 1, 13, INDRA_PILLAR_ROW);
    fdMapCopyMetatileAttributeRect(INDRA_GAP_COLUMN,
                                   INDRA_PILLAR_ROW,
                                   1,
                                   1,
                                   FIELD_METATILE(actor->x.fixed),
                                   INDRA_PILLAR_ROW);
}

static Bool scCavernsJumpAcross(ACTOR *actor, FIELD_COORDINATE *pos)
{
    Sint32 saved   = actor->motionFlags;
    Sint32 blocked = fdMapGridCheckCollision(actor, pos);

    if (blocked == 0)
    {
        fdScriptStart();
        fdScriptEndLastingPsynergy(0);
        fdActorSelectAnimation(actor, ANIM_LEADER_SPRING);
        slSynch(6);
        slSoundPlay(SE_JUMP);
        fdActorSelectAnimation(actor, ANIM_LEADER_LEAP);
        actor->speedLimit    = toFIXED(3);
        actor->acceleration  = toFIXED(2);
        actor->velocityY     = toFIXED(4);
        actor->motionFlags  &= ACTOR_JUMP_KEEPS_MOTION;
        fdActorSetSpriteFlags(actor, 0);
        {
            MAIN_ROUTINE_STATE *party = &MainRoutineStateWork;
            Sint32              x     = pos[0].part[0].integer;
            Sint32              z     = pos[2].part[0].integer;
            Sint32              owner = party->leaderActorId;

            fdActorMoveToAndWaitById(owner, x, z);
        }
        fdActorSelectAnimation(actor, ANIM_LEADER_SPRING);
        fdActorSetSpriteFlags(actor, 1);
        actor->motionFlags = saved;
        fdScriptEnd();
        return TRUE;
    }
    return FALSE;
}

// Walking east off the ledge by Zagan's tablet in Indra Cavern (metatile (12,
// 10)) makes Felix spring and leap two metatiles east over the gap, when
// nothing blocks where he would land.
static void scCavernsJumpEastAcrossGap(void)
{
    ACTOR *leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    Sint32 position[3];
    FIXED  x;

    // Once Move has pushed the stone pillar east into the gap, Felix does not
    // leap: walking east from the ledge he steps onto the pillar's top, level
    // with the ledges, and on onto the far ledge by the rope's post.
    x  = leader->x.fixed;
    x += toFIXED(32);
    SET_VECTOR(position, x, leader->y.fixed, leader->z.fixed);
    scCavernsJumpAcross(leader, (FIELD_COORDINATE *)position);
}

// Osenia Cavern's one actor, the row of CavernsPlacements: an unseen marker
// scCavernsWalkIntoPassage sets down by the hole as Felix climbs into it.
typedef enum OSENIA_CAVERN_ACTOR_ID
{
    ACTOR_PASSAGE_MARKER = ACTOR_FIRST_PLACED
} OSENIA_CAVERN_ACTOR_ID;

static void scCavernsOpenOseniaPassage(void);

// Osenia Cavern's map: once Scoop has dug it, the second hole stays open.
static void scCavernsPrepareOsenia(void)
{
    Sint32 scooped;

    scooped = fdScriptGetFlag(FLAG_OSENIA_CAVERN_SCOOPED);
    if (scooped != 0)
    {
        scCavernsOpenOseniaPassage();
    }
    return;
}

// Digs Osenia Cavern's second hole into the map: a hole and the metatiles
// around it, copied with their behaviours from a spare one beside the cave,
// over the sand in the pocket of rocks (metatiles (18, 12) to (20, 14)).
static void scCavernsOpenOseniaPassage(void)
{
    fdMapGridCopyMetatileTilesIndicesRect(35, 12, 18, 12, 3, 3);
    fdMapGridCopyMetatileAttributes(35, 12, 3, 3, 18, 12);
    fdMapGridCopyMetatileTilesIndicesRect(84, 13, 83, 13, 1, 1);
    return;
}

// Felix, over one of Osenia Cavern's two holes, turns his back and climbs down
// into it, and the screen leaves for the tunnel below: from the west hole to
// its west end, from the hole Scoop dug to its east end.
static void scCavernsWalkIntoPassage(void)
{
    Sint32 value = ((FIELD_STATE *)RamHeapSlots->fieldState)->stepCue;

    if (value == METATILE_BEHAVIOR_WEST_HOLE)
        fdActorSetPos(ACTOR_PASSAGE_MARKER, 144, 224);
    else
        fdActorSetPos(ACTOR_PASSAGE_MARKER, 224, 224);
    fdActorFaceDirectionById(ACTOR_FELIX, FACING_NORTH, 0);
    fdScriptWait(10);
    fdActorGetById(ACTOR_FELIX)->steeringFlags &= ~ACTOR_FACES_MOTION;
    fdMapGridCopyMetatilesTo(96, 14, 72, 14, 2, 1);
    fdActorSetDestinationOffsetById(ACTOR_FELIX, 0, 4);
    fdActorWaitForMoveById(ACTOR_FELIX);
    fdActorSetSpriteFlags(fdActorGetById(ACTOR_FELIX), 0);
    fdActorSetDestinationOffsetById(ACTOR_FELIX, 0, 16);
    fdActorWaitForMoveById(ACTOR_FELIX);
    fdActorSetAnimationById(ACTOR_FELIX, ANIM_LEADER_CLIMB_DOWN_FROM_TOP);
    slSoundPlay(SE_MAP_EXIT);
    fdScriptWait(14);
    slImportScriptSetExitRequest(value);
}

// Walking east into one of Osenia Cavern's holes in the floor (metatile (8,
// 13), or (18, 13) once Scoop has dug the second) brings Felix round over the
// hole, and he climbs down into it to the tunnel below.
static void scCavernsWalkEastIntoPassage(void)
{
    fdActorWalkByAndWait(ACTOR_FELIX, 0, -14);
    fdActorWalkByAndWaitById(ACTOR_FELIX, 16, 0);
    fdScriptWait(10);
    scCavernsWalkIntoPassage();
    return;
}

// Walking west into one of Osenia Cavern's holes in the floor (metatile (10,
// 13), or (20, 13) once Scoop has dug the second) brings Felix round over the
// hole, and he climbs down into it to the tunnel below.
static void scCavernsWalkWestIntoPassage(void)
{
    fdActorWalkByAndWait(ACTOR_FELIX, 0, -14);
    fdActorWalkByAndWaitById(ACTOR_FELIX, -16, 0);
    fdScriptWait(10);
    scCavernsWalkIntoPassage();
    return;
}

// Walking south into one of Osenia Cavern's holes in the floor (metatile (9,
// 12), or (19, 12) once Scoop has dug the second) has Felix turn his back, as
// on a ladder, and climb down into it to the tunnel below.
static void scCavernsWalkSouthIntoPassage(void)
{
    fdActorFaceDirectionById(ACTOR_FELIX, FACING_NORTH, 0);
    fdScriptWait(10);
    scCavernsWalkIntoPassage();
    return;
}

// Scoop on the sand in the pocket of rocks east of Osenia Cavern's middle
// (metatile (19, 13)) digs a second hole there for good, the tunnel's way up to
// Megaera's side of the rocks.
static void scCavernsScoopOseniaPassage(Sint32 mode)
{
    if (mode == SCOOP_STAGE_DUG)
    {
        scCavernsOpenOseniaPassage();
        slGameFlagSet(FLAG_OSENIA_CAVERN_SCOOPED);
    }
    return;
}

// Atteka Cavern's map: once Parch has dried the pool, it stays dry.
static void scCavernsPrepareAtteka(void)
{
    Sint32 parched;

    parched = fdScriptGetFlag(FLAG_ATTEKA_CAVERN_PARCHED);
    if (parched != 0)
    {
        fdMapGridCopyMetatileAttributes(31, 43, 9, 12, 48, 47);
        fdMapGridCopyMetatilesTo(30, 110, 48, 110, 9, 13);
        fdMapGridCopyMetatileAttributes(52, 110, 1, 1, 52, 111);
    }
    return;
}

// Parch on the green pool before Coatlicue's tablet in Atteka Cavern dries it
// up for good in a burst of heat and a white flash, opening the way to the
// tablet.
static void scCavernsParchAttekaWater(void)
{
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdMapGridCopyMetatileAttributes(31, 43, 9, 11, 48, 47);
    fdMapGridCopyMetatilesTo(30, 110, 48, 110, 9, 13);
    fdMapGridCopyMetatileAttributes(52, 110, 1, 1, 52, 111);
    slGameFlagSet(FLAG_ATTEKA_CAVERN_PARCHED);
    fdScriptEnd();
    return;
}

// Angara Cavern's map: when the party arrives by entrance 5 or 6, the two
// staircases at metatiles (28, 5) and (36, 5) lead on by the exits of metatiles
// (28, 0) and (36, 0) instead of their own.
static void scCavernsPrepareAngara(void)
{
    if (MainRoutineStateWork.entrance >= 5
        && MainRoutineStateWork.entrance <= 6)
    {
        fdMapGridCopyMetatileAttributes(28, 0, 1, 1, 28, 5);
        fdMapCopyMetatileAttributeRect(36, 0, 1, 1, 36, 5);
    }
}

// Angara Cavern's things in Haurus's chamber, numbering AngaraCavernPlacements.
typedef enum ANGARA_CAVERN_ACTOR_ID
{
    ACTOR_FIRST_BLOCK = ACTOR_FIRST_PLACED, // The two grey blocks carved with a
                                            // spiral, one on the floor and one
                                            // up on the ledge, carried until
                                            // one stands on top of the other.
    ACTOR_SECOND_BLOCK,
    ACTOR_WEST_CANDLESTICK,                 // The lit candlesticks on either
                                            // side of Haurus's tablet, which
                                            // the searches for a block skip.
    ACTOR_EAST_CANDLESTICK
} ANGARA_CAVERN_ACTOR_ID;

// Angara Cavern on entry: the two spiral blocks stand solid where they were
// left, are drawn over the ground's rises, and the tablet's candlesticks are
// left out of the search for a block to push.
static void scCavernsInitAngara(void)
{
    scCavernsPlaceAngaraBlocks(AngaraCavernBlocks);
    fdActorGetById(ACTOR_FIRST_BLOCK)->priorityFlags |=
        ACTOR_PRIORITY_IGNORES_RISES;
    fdActorGetById(ACTOR_SECOND_BLOCK)->priorityFlags |=
        ACTOR_PRIORITY_IGNORES_RISES;
    fdActorGetById(ACTOR_WEST_CANDLESTICK)->collisionFlags |=
        ACTOR_NOT_TARGETED;
    fdActorGetById(ACTOR_EAST_CANDLESTICK)->collisionFlags |=
        ACTOR_NOT_TARGETED;
}

// Walking north into the grey stone door at the west end of the small cave room
// in Angara Cavern (metatile (6, 32)) opens it, and the screen wipes to
// Haurus's chamber beyond.
static void scCavernsOpenAngaraDoor(void)
{
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    slSoundPlay(SE_DOOR_OPEN);
    fdScriptWait(10);
    fdMapGridCopyMetatilesTo(7, 94, 6, 94, 1, 2);
    fdScriptWait(16);
    slSoundPlay(SE_MAP_EXIT);
    slImportScriptSetExitRequest(METATILE_BEHAVIOR_HAURUS_DOOR);
    fdScriptEnd();
}

// clang-format off

// The spiral blocks of Angara Cavern's chamber, by actor id, ended by -1.
static Sint16 AngaraCavernBlocks[] = {
    ACTOR_FIRST_BLOCK, ACTOR_SECOND_BLOCK, -1, 0,
};

const Sint32 *FieldEffectDurationScripts[] = {
    FieldEffectShortScript,
    FieldEffectMediumScript,
    FieldEffectLongScript,
};

SCENE_ENTRANCE SceneEntrances[] = {
    {0, CONDITION_ALWAYS, 467, 0, 153, FACING_SOUTH, 0, -1, -1, -1, -1, 0},
    {SCENE_TABLE_END},
};

// Osenia Cavern's exit regions: the tunnel's two ends, climbed up to the west hole (exit 4) and to
// the one Scoop digs (exit 5).
static SCENE_REGION OseniaCavernRegions[] = {
    {132, 28, 692, 140, 36, 700, CONDITION_ALWAYS, 4},
    {292, 28, 692, 300, 36, 700, CONDITION_ALWAYS, 5},
    {SCENE_TABLE_END},
};

Uint32 SceneExits[] = {
    SCENE_EXITS(OseniaCavern),
    SCENE_EXIT_UNLESS(OSENIA_CAVERN_WORLD_MAP,
                      WorldMap,
                      WORLD_MAP_OSENIA_CAVERN,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(2, OseniaCavern, 4, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(3, OseniaCavern, 5, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(4, OseniaCavern, 2, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(5, OseniaCavern, 3, EXIT_FLAG_NONE),
    SCENE_EXITS(IndraCavern),
    SCENE_EXIT_UNLESS(INDRA_CAVERN_WORLD_MAP,
                      WorldMap,
                      WORLD_MAP_INDRA_CAVERN,
                      EXIT_FLAG_NONE),
    SCENE_EXITS(AttekaCavern),
    SCENE_EXIT_UNLESS(ATTEKA_CAVERN_WORLD_MAP,
                      WorldMap,
                      WORLD_MAP_ATTEKA_CAVERN,
                      EXIT_FLAG_NONE),
    SCENE_EXITS(AngaraCavern),
    SCENE_EXIT_UNLESS(ANGARA_CAVERN_WORLD_MAP,
                      WorldMap,
                      WORLD_MAP_ANGARA_CAVERN,
                      EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(2, AngaraCavern, 3, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(3, AngaraCavern, 2, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(4, AngaraCavern, 5, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(5, AngaraCavern, 4, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(6, AngaraCavern, 7, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(7, AngaraCavern, 6, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(8, AngaraCavern, 9, EXIT_FLAG_NONE),
    SCENE_EXIT_UNLESS(9, AngaraCavern, 8, EXIT_FLAG_NONE),
    SCENE_EXITS_END,
};

// Osenia and Atteka Caverns' actors: the passage marker.
static ACTOR_PLACE CavernsPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_UNSEEN_MARKER, CONDITION_ALWAYS, MOVEMENT_TYPE_CLEAR_COLLISION,
                    0, 0, 0, FACING_NORTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

// Indra Cavern's actors, in INDRA_CAVERN_ACTOR_ID's order.
static ACTOR_PLACE IndraCavernPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    328, 0, 168, FACING_NORTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_TIGHTROPE_POST, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    280, 0, 168, FACING_NORTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_STONE_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    216, 0, 168, FACING_NORTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

// Angara Cavern's actors, in ANGARA_CAVERN_ACTOR_ID's order.
static ACTOR_PLACE AngaraCavernPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_SPIRAL_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    536, 0, 552, FACING_NORTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_SPIRAL_PILLAR, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    600, 0, 536, FACING_NORTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_LIT_CANDLESTICK, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    488, 0, 512, FACING_NORTH, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_LIT_CANDLESTICK, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
                    520, 0, 512, FACING_NORTH, TALK_FACING_KEEP, 0),
    {SCENE_TABLE_END},
};

// Osenia Cavern's exit, its two holes walked into from three sides, and

// Scoop on the sand where the second is dug.
static CUE OseniaCavernCues[] = {
    {CUE_EXIT, 1, CONDITION_ALWAYS, OSENIA_CAVERN_WORLD_MAP},
    {STEP_CUE_WALKING_INTO(FACING_SOUTH), METATILE_BEHAVIOR_WEST_HOLE, CONDITION_ALWAYS,
     SCRIPT_REF(scCavernsWalkSouthIntoPassage)},
    {STEP_CUE_WALKING_INTO(FACING_WEST), METATILE_BEHAVIOR_WEST_HOLE, CONDITION_ALWAYS,
     SCRIPT_REF(scCavernsWalkWestIntoPassage)},
    {STEP_CUE_WALKING_INTO(FACING_EAST), METATILE_BEHAVIOR_WEST_HOLE, CONDITION_ALWAYS,
     SCRIPT_REF(scCavernsWalkEastIntoPassage)},
    {STEP_CUE_WALKING_INTO(FACING_SOUTH), METATILE_BEHAVIOR_SCOOPED_HOLE, CONDITION_ALWAYS,
     SCRIPT_REF(scCavernsWalkSouthIntoPassage)},
    {STEP_CUE_WALKING_INTO(FACING_WEST), METATILE_BEHAVIOR_SCOOPED_HOLE, CONDITION_ALWAYS,
     SCRIPT_REF(scCavernsWalkWestIntoPassage)},
    {STEP_CUE_WALKING_INTO(FACING_EAST), METATILE_BEHAVIOR_SCOOPED_HOLE, CONDITION_ALWAYS,
     SCRIPT_REF(scCavernsWalkEastIntoPassage)},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_SCOOP, PSYNERGY_PHASE_ACTS), METATILE_BEHAVIOR_SCOOP_SAND,
     FLAG_OSENIA_CAVERN_SCOOPED, SCRIPT_REF(scCavernsScoopOseniaPassage)},
    {CUE_TABLE_END},
};

// Indra Cavern's exit, the ledge's edge by the gap, Lash on the rope post and Move on the pillar.
static CUE IndraCavernCues[] = {
    {CUE_EXIT, 1, CONDITION_ALWAYS, INDRA_CAVERN_WORLD_MAP},
    {STEP_CUE_WALKING_INTO(FACING_EAST), METATILE_BEHAVIOR_GAP_EDGE, CONDITION_ALWAYS,
     SCRIPT_REF(scCavernsJumpEastAcrossGap)},
    {PSYNERGY_ON_ACTOR(ABILITY_LASH), ACTOR_LOWER_ROPE_POST, FLAG_INDRA_ROPE_TIED, 0},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_PILLAR, CONDITION_ALWAYS,
     SCRIPT_REF(scCavernsMoveIndraPillar)},
    {CUE_TABLE_END},
};

// Atteka Cavern's exit and Parch on its pool.
static CUE AttekaCavernCues[] = {
    {CUE_EXIT, 5, CONDITION_ALWAYS, ATTEKA_CAVERN_WORLD_MAP},
    {PSYNERGY_PHASE_ON_METATILE(ABILITY_PARCH, PSYNERGY_PHASE_ACTS), METATILE_BEHAVIOR_GREEN_POOL,
     CONDITION_ALWAYS, SCRIPT_REF(scCavernsParchAttekaWater)},
    {CUE_TABLE_END},
};

// Angara Cavern's exits and stairs, its stone door, and pushing, Move and Carry on either spiral
// block until they are stacked.
static CUE AngaraCavernCues[] = {
    {CUE_EXIT, 1, CONDITION_ALWAYS, ANGARA_CAVERN_WORLD_MAP},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN, 2, CONDITION_ALWAYS, 2},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP, 3, CONDITION_ALWAYS, 3},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN, 4, CONDITION_ALWAYS, 4},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP, 5, CONDITION_ALWAYS, 5},
    {CUE_EXIT | EXIT_STYLE_STAIRS_DOWN, 6, CONDITION_ALWAYS, 6},
    {CUE_EXIT | EXIT_STYLE_STAIRS_UP, 7, CONDITION_ALWAYS, 7},
    {STEP_CUE_WALKING_INTO(FACING_NORTH), METATILE_BEHAVIOR_HAURUS_DOOR, CONDITION_ALWAYS,
     SCRIPT_REF(scCavernsOpenAngaraDoor)},
    {CUE_EXIT, 9, CONDITION_ALWAYS, 9},
    {CUE_PUSH, 0, FLAG_ANGARA_BLOCK_ON_TOP, SCRIPT_REF(scCavernsStartMovingAngaraBlock)},
    {CUE_PUSHED, 0, FLAG_ANGARA_BLOCK_ON_TOP, SCRIPT_REF(scCavernsFinishMovingAngaraBlock)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST), ACTOR_FIRST_BLOCK,
     FLAG_ANGARA_BLOCK_ON_TOP, SCRIPT_REF(scCavernsStartMovingAngaraBlock)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_FIRST_BLOCK, FLAG_ANGARA_BLOCK_ON_TOP,
     SCRIPT_REF(scCavernsFinishMovingAngaraBlock)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_MOVE, PSYNERGY_PHASE_BEFORE_CAST), ACTOR_SECOND_BLOCK,
     FLAG_ANGARA_BLOCK_ON_TOP, SCRIPT_REF(scCavernsStartMovingAngaraBlock)},
    {PSYNERGY_ON_ACTOR(ABILITY_MOVE), ACTOR_SECOND_BLOCK, FLAG_ANGARA_BLOCK_ON_TOP,
     SCRIPT_REF(scCavernsFinishMovingAngaraBlock)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_CARRY, PSYNERGY_PHASE_BEFORE_CAST), ACTOR_FIRST_BLOCK,
     FLAG_ANGARA_BLOCK_ON_TOP, SCRIPT_REF(scCavernsStartMovingAngaraBlock)},
    {PSYNERGY_ON_ACTOR(ABILITY_CARRY), ACTOR_FIRST_BLOCK, FLAG_ANGARA_BLOCK_ON_TOP,
     SCRIPT_REF(scCavernsFinishMovingAngaraBlock)},
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_CARRY, PSYNERGY_PHASE_BEFORE_CAST), ACTOR_SECOND_BLOCK,
     FLAG_ANGARA_BLOCK_ON_TOP, SCRIPT_REF(scCavernsStartMovingAngaraBlock)},
    {PSYNERGY_ON_ACTOR(ABILITY_CARRY), ACTOR_SECOND_BLOCK, FLAG_ANGARA_BLOCK_ON_TOP,
     SCRIPT_REF(scCavernsFinishMovingAngaraBlock)},
    {CUE_TABLE_END},
};
