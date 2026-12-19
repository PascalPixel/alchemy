// The crumbling and pounded pillars of the Izumo Ruins and Dehkan Plateau:
// lists of (actor, flag) or (actor, kind, flag) entries ended by
// ACTOR_LIST_END, placed from their flags and stepped on, struck or pounded
// until they fall.
#include "pillar_place.c"
#include "pound_sink_target.c"
#include "actor_set_metatile_open.c"
#include "scene/pillar_stand_in.h"

static void fdActorSetMetatileShape(Sint32 level, Sint32 layer, Sint32 id);

// Places each crumbling pillar of an (actor, flag) list: one that has given way
// is moved out of sight; the others stand as their metatile's ground, 32 pixels
// above the floor, which the leader jumps onto (MAP_METATILE_JUMP), and a
// cracked one shows its cracks. A leader below the ground where he stands is
// raised onto it.
UNUSED static void scCrumblingPillarPlace(Uint16 *list)
{
    MAP_STATE *map = RamHeapSlots->mapGrid;
    ACTOR     *leader;
    Sint32     height;

    while (list[0] != ACTOR_LIST_END)
    {
        Uint32        id        = list[0];
        ACTOR        *actor     = fdActorGet(id);
        Sint32        flag      = list[1];
        Sint32        next      = flag + 1;
        MAP_METATILE *metatiles = map->layers[actor->layer].metatiles;
        Uint8        *shapes =
            MapShapeGrid + (metatiles - (MAP_METATILE *)RamMapMetatileBuffer);

        if (fdScriptGetFlag(next))
        {
            fdActorSetPos(id, 0, 0);
        }
        else
        {
            Sint32        index = fdActorGetMetatileIndex(actor);
            MAP_METATILE *metatile;
            Uint8        *slot;
            Sint32        shape, ground;

            metatile = metatiles + index;
            slot     = shapes + index;
            shape    = fdMapGridGetTerrainKind(
                actor->layer, actor->x.fixed, actor->z.fixed);
            ground = fdMapGetTerrainHeight(
                actor->layer, actor->x.fixed, actor->z.fixed);

            fdActorDisableById(id);
            metatile->attributeB = MAP_METATILE_JUMP;
            *slot                = fdMapShapeFindOrAdd(
                actor->layer, shape, METATILE_HEIGHT_STEPS(ground) + 4);
            if (fdScriptGetFlag(flag))
                fdActorSelectAnimation(actor, 0);
        }
        list += 2;
    }
    leader = fdActorGet(MainRoutineStateWork.leaderActorId);
    height =
        fdMapGetTerrainHeight(leader->layer, leader->x.fixed, leader->z.fixed);
    if (leader->y.fixed < height)
    {
        leader->groundHeight = height;
        leader->y.fixed      = height;
    }
}

// Stepping onto a crumbling pillar: the first time it cracks, the second time
// it gives way with the leader.
UNUSED static void scCrumblingPillarStep(Uint16 *list)
{
    ACTOR *leader;
    ACTOR *pillar;
    FIXED  pos[3];

    if (fdTryJumpForward() != 0)
        return;
    leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    pos[0] = leader->x.fixed;
    pos[1] = leader->y.fixed;
    pos[2] = leader->z.fixed;
    pillar = fdActorFindAtMetatile(pos, 0);
    if (pillar == 0)
        return;
    while (list[0] != ACTOR_LIST_END)
    {
        Uint32 id = list[0];

        if (fdActorGetById(id) != pillar)
        {
            list += 2;
            continue;
        }
        {
            Sint32 flag = list[1];

            fdScriptStart();
            if (!slGameFlagGet(flag))
            {
                slSoundPlay(SE_CHEST_CLOSE);
                fdActorSetSpriteColor(fdActorGetById(id), SPRITE_COLOR_WHITE);
                slSynch(2);
                fdActorSelectAnimation(pillar, 0);
                fdActorSetSpriteColor(fdActorGetById(id), SPRITE_COLOR_NORMAL);
                slSynch(2);
                fdActorSetSpriteColor(fdActorGetById(id), SPRITE_COLOR_WHITE);
                slSynch(4);
                fdActorSetSpriteColor(fdActorGetById(id), SPRITE_COLOR_NORMAL);
                scDustScatter(0);
                slGameFlagSet(flag);
            }
            else if (!slGameFlagGet(flag + 1))
            {
                Uint8 *motionFlags = &leader->motionFlags;

                *motionFlags       = 0;
                slSoundPlay(SE_PUSH);
                fdMapGridSetShake(1, 4, 1);
                scDustScatter(0);
                slSynch(8);
                fdActorSelectAnimation(pillar, 2);
                fdLeaderSetMetatileShapeAt(-2, pillar->layer);
                scDustScatter(1);
                slSynch(16);
                fdLeaderSetMetatileShapeAt(-2, pillar->layer);
                slSynch(4);
                fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
                slSynch(8);
                *motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
                slSynch(5);
                fdActorSetPosAndResetMotion(pillar, 0, 0, 0);
                slSynch(2);
                slSoundPlay(SE_THUMP);
                scDustBurst();
                slSynch(20);
                slGameFlagSet(flag + 1);
            }
            fdScriptEnd();
            return;
        }
    }
}

// A crumbling pillar named in an (actor, flag) list gives way with a shake,
// dust and a thump.
UNUSED static void scCrumblingPillarCollapse(const void *data, Sint32 id)
{
    const TRAP_ENTRY *entry = data;
    ACTOR            *actor = fdActorGet(id);
    Sint32            flag;

    while (entry->actor != ACTOR_LIST_END)
    {
        if (entry->actor != id)
        {
            entry++;
            continue;
        }
        {
            flag = entry->flags;
            fdScriptStart();
            if (!fdScriptGetFlag(flag + 1))
            {
                fdScriptPlaySound(SE_PUSH);
                fdMapGridSetShake(1, 4, 1);
                scDustScatter(0);
                slSynch(8);
                fdActorSelectAnimation(actor, 2);
                fdActorSetMetatileShape(-4, actor->layer, id);
                scDustScatter(1);
                slSynch(16);
                fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
                slSynch(8);
                scFieldActorSetPosAndResetMotion(actor, 0, 0, 0);
                slSynch(2);
                fdScriptPlaySound(SE_THUMP);
                scDustBurst();
                slSynch(20);
                fdScriptSetFlag(flag);
                fdScriptSetFlag(flag + 1);
            }
            fdScriptEnd();
            break;
        }
    }
}

// Keeps an actor's sprite picture loaded even out of sight, and stops it
// moving, colliding and showing (fdActorDisableById).
static void scCrumblingPillarPrepare(Sint32 id)
{
    fdActorGet(id)->retainSpriteCache =
        ACTOR_KEEP_SPRITE_VRAM | ACTOR_COMPOSE_OFF_SCREEN;
    fdActorDisableById(id);
}

// As scCrumblingPillarPlace, in a room whose pillars share one sprite: first
// loads the stand-in's and the two pictures' sprites beside the leader, the
// cracked one showing its cracks, then puts them out of sight; a cracked pillar
// takes the cracked picture.
UNUSED static void scCrumblingPillarPlaceWithStandIn(Uint16 *list)
{
    MAP_STATE *map = RamHeapSlots->mapGrid;
    Uint8     *grid;

    fdActorPlaceOnActor(ACTOR_PILLAR_STAND_IN,
                        MainRoutineStateWork.leaderActorId);
    fdActorPlaceOnActor(ACTOR_CRACKED_PILLAR_SPRITE,
                        MainRoutineStateWork.leaderActorId);
    fdActorPlaceOnActor(ACTOR_WHOLE_PILLAR_SPRITE,
                        MainRoutineStateWork.leaderActorId);
    slSynch(1);
    scCrumblingPillarPrepare(ACTOR_PILLAR_STAND_IN);
    scCrumblingPillarPrepare(ACTOR_CRACKED_PILLAR_SPRITE);
    scCrumblingPillarPrepare(ACTOR_WHOLE_PILLAR_SPRITE);
    fdActorSetAnimation(ACTOR_CRACKED_PILLAR_SPRITE, 0);
    slSynch(1);
    fdActorSetPos(ACTOR_PILLAR_STAND_IN, 0, 0);
    fdActorSetPos(ACTOR_CRACKED_PILLAR_SPRITE, 0, 0);
    fdActorSetPos(ACTOR_WHOLE_PILLAR_SPRITE, 0, 0);
    slSynch(1);
    grid = MapShapeGrid;
    while (list[0] != ACTOR_LIST_END)
    {
        Uint32        id        = list[0];
        ACTOR        *actor     = fdActorGet(id);
        Sint32        flag      = list[1];
        Sint32        next      = flag + 1;
        MAP_METATILE *metatiles = map->layers[actor->layer].metatiles;
        Uint8        *shapes =
            grid + (metatiles - (MAP_METATILE *)RamMapMetatileBuffer);

        actor->retainSpriteCache =
            ACTOR_KEEP_SPRITE_VRAM | ACTOR_COMPOSE_OFF_SCREEN;
        if (fdScriptGetFlag(next))
        {
            fdActorSetPos(id, 0, 0);
        }
        else
        {
            Sint32        index    = fdActorGetMetatileIndex(actor);
            MAP_METATILE *metatile = metatiles + index;
            Uint8        *shape    = shapes + index;
            Sint32        kind, ground;

            kind = fdMapGridGetTerrainKind(
                actor->layer, actor->x.fixed, actor->z.fixed);
            ground = fdMapGetTerrainHeight(
                actor->layer, actor->x.fixed, actor->z.fixed);

            fdActorDisableById(id);
            metatile->attributeB = MAP_METATILE_JUMP;
            *shape               = fdMapShapeFindOrAdd(
                actor->layer, kind, METATILE_HEIGHT_STEPS(ground) + 4);
            if (fdScriptGetFlag(flag))
                fdActorCopyGraphics(id, ACTOR_CRACKED_PILLAR_SPRITE);
        }
        list += 2;
    }
    slSynch(10);
}

#include "actor_take_place_of.c"

// As scCrumblingPillarStep, in a room whose pillars share one sprite: the
// stand-in takes the pillar's place to crack or give way, and a cracked pillar
// takes the cracked picture.
UNUSED static void scCrumblingPillarStepWithStandIn(Uint16 *list)
{
    ACTOR *leader;
    ACTOR *standIn;
    ACTOR *pillar;
    FIXED  pos[3];

    if (fdTryJumpForward() != 0)
        return;
    leader  = fdActorGetById(MainRoutineStateWork.leaderActorId);
    standIn = fdActorGetById(ACTOR_PILLAR_STAND_IN);
    pos[0]  = leader->x.fixed;
    pos[1]  = leader->y.fixed;
    pos[2]  = leader->z.fixed;
    pillar  = fdActorFindAtMetatile(pos, 0);
    if (pillar == 0)
        return;
    while (list[0] != ACTOR_LIST_END)
    {
        Uint32 id = list[0];

        if (fdActorGetById(id) != pillar)
        {
            list += 2;
            continue;
        }
        {
            Sint32 flag = list[1];

            fdScriptStart();
            if (!slGameFlagGet(flag))
            {
                fdActorSelectAnimation(standIn, 1);
                scActorTakePlaceOf(standIn, pillar);
                slSynch(1);
                slSoundPlay(SE_CHEST_CLOSE);
                fdActorSetSpriteColor(fdActorGetById(ACTOR_PILLAR_STAND_IN),
                                      SPRITE_COLOR_WHITE);
                slSynch(2);
                fdActorSelectAnimation(standIn, 0);
                fdActorCopyGraphics(id, ACTOR_CRACKED_PILLAR_SPRITE);
                fdActorSetSpriteColor(fdActorGetById(ACTOR_PILLAR_STAND_IN),
                                      SPRITE_COLOR_NORMAL);
                slSynch(2);
                fdActorSetSpriteColor(fdActorGetById(ACTOR_PILLAR_STAND_IN),
                                      SPRITE_COLOR_WHITE);
                slSynch(4);
                fdActorSetSpriteColor(fdActorGetById(ACTOR_PILLAR_STAND_IN),
                                      SPRITE_COLOR_NORMAL);
                scDustScatter(0);
                scActorTakePlaceOf(pillar, standIn);
                slSynch(1);
                slGameFlagSet(flag);
            }
            else if (!slGameFlagGet(flag + 1))
            {
                Uint8 *motionFlags;

                fdActorSelectAnimation(standIn, 0);
                scActorTakePlaceOf(standIn, pillar);
                slSynch(1);
                motionFlags  = &leader->motionFlags;
                *motionFlags = 0;
                slSoundPlay(SE_PUSH);
                fdMapGridSetShake(1, 4, 1);
                scDustScatter(0);
                slSynch(8);
                fdActorSelectAnimation(standIn, 2);
                fdLeaderSetMetatileShapeAt(-2, pillar->layer);
                scDustScatter(1);
                slSynch(16);
                fdLeaderSetMetatileShapeAt(-2, pillar->layer);
                slSynch(4);
                fdMapGridSetShake(SHAKE_KEEP, SHAKE_KEEP, 0.9);
                slSynch(8);
                *motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
                slSynch(5);
                fdActorSetPosAndResetMotion(standIn, 0, 0, 0);
                slSynch(2);
                slSoundPlay(SE_THUMP);
                scDustBurst();
                slSynch(20);
                slGameFlagSet(flag + 1);
            }
            fdScriptEnd();
            return;
        }
    }
}
