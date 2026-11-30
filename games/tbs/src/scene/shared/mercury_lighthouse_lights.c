// Mercury Lighthouse and its entrance: the lights that carry the leader over the pools
// (mercury_lighthouse_pillar.c), made again when the party comes back from a battle.

#include "system.h"

// Sets up the lights for a floor whose pools' water has the metatile behavior poolBehavior, keeping
// their state for the pools' scripts. On an ordinary arrival the leader has no lights. When the
// party returns to where it was, as after a battle, the column of light over the leader and the
// light under them in the water are made again.
void scMercuryLighthouseRestoreLights(Sint32 poolBehavior, MERCURY_LIGHTHOUSE_LIGHTS *lights)
{
    ACTOR             *actor;
    ACTOR             *light;
    SPR               *sprite;
    MAP_GRID_METATILE *metatile;
    FIXED              z;
    Sint32             flag;

    *(MERCURY_LIGHTHOUSE_LIGHTS **)syHeapSlotAllocateEWRAM(HEAP_SLOT_MERCURY_LIGHTHOUSE_LIGHTS,
                                                           sizeof(lights)) = lights;
    flag = gmFlagGet(FLAG_KEEP_PARTY_POSITION);
    if (flag == 0)
    {
        DMA_FILL32(flag, lights, sizeof(*lights));
        lights->poolBehavior = poolBehavior;
        return;
    }
    actor    = fdActorLookup(MainRoutineStateWork.leaderActorId);
    z        = actor->z.fixed;
    metatile = (MAP_GRID_METATILE *)RamMapGridMetatileBuffer + (z / toFIXED(16)) * MAPGRID_SIZE
             + actor->x.fixed / toFIXED(16);
    if (lights->levels != 0 && lights->column != 0)
    {
        light = scFieldActorCreate(
            SPRITE_GOLDEN_RINGS, actor->x.fixed, actor->y.fixed + toFIXED(24), z);
        if (light != NULL)
        {
            light->groundHeight = actor->groundHeight;
            sprite              = light->sprite;
            fdActorStartScript(light, MercuryLighthousePillarScript);
            light->watchedActor  = (ACTOR_OR_EFFECT *)actor;
            light->motionFlags   = ACTOR_FLOATS;
            light->y.fixed      -= toFIXED(1) / 2;
            if (sprite != NULL)
            {
                fdSpriteStartAnimation(sprite, GOLDEN_RINGS_ANIMATION_COLUMN(lights->levels));
                sprite->flags          = 0;
                sprite->image.priority = 1;
            }
            lights->column = light;
        }
    }
    else
    {
        lights->column = 0;
    }
    if (metatile->behavior == poolBehavior && lights->stepEffect != 0)
    {
        light =
            scFieldActorCreate(SPRITE_GOLDEN_RINGS, actor->x.fixed, actor->y.fixed, actor->z.fixed);
        if (light == NULL)
            return;
        light->groundHeight = actor->groundHeight;
        sprite              = light->sprite;
        fdActorStartScript(light, MercuryLighthouseGrowLightScript);
        light->motionFlags     = 0;
        light->scriptParameter = 0;
        light->priorityFlags   = ACTOR_PRIORITY_UNDERFOOT;
        light->speedLimit      = toFIXED(4);
        if (sprite != NULL)
        {
            fdSpriteStartAnimation(sprite, GOLDEN_RINGS_ANIMATION_POOL_LIGHT);
            sprite->flags = 0;
        }
        lights->stepEffect = light;
    }
    else
    {
        lights->stepEffect = 0;
    }
}
