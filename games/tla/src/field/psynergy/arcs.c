// Swelling arcs around a caster or target.

#include "../field_psynergy_internal.h"
#include "battle/battle.h"
#include "field/arc_effect.h"
#include "field/field_engine_functions.h"
#include "field/stubs.h"

#define ARC_GROUPS_WAIT_TICKS 90

// Waits, at most ARC_GROUPS_WAIT_TICKS, until both pairs of swelling arcs have
// run their 32 ticks.
void fdBattleEffectWaitForArcGroups(void)
{
    ARC_EFFECT_STATE *state = RamHeapSlots->arcEffect;
    Sint32            i     = 0;

    while (state->age[0] < ARC_GROUP_TICKS || state->age[1] < ARC_GROUP_TICKS)
    {
        slSynch(1);
        i++;
        if (i >= ARC_GROUPS_WAIT_TICKS)
            return;
    }
}

// Per-tick update: flashes an actor white for 2 ticks in every 4 and spawns the
// swelling arcs on it every 16.
void fdEffectFlickerActorAndSpawnArcs(ACTOR *actor)
{
    if ((TickCount & 2) != 0)
    {
        fdActorSetSpriteColorModeStub(actor, SPRITE_COLOR_WHITE);
    }
    else
    {
        fdActorSetSpriteColorModeStub(actor, SPRITE_COLOR_NORMAL);
    }
    if ((TickCount & 15) == 0)
    {
        fdBattleEffectSpawnScaledArcObjects(actor);
    }
}

// Per-tick update: cycles an actor through colour modes 0 to 5, one step every
// 2 ticks, and spawns the swelling arcs on it every 16.
void fdEffectCycleActorAndSpawnArcs(ACTOR *actor)
{
    if (TickCount & 1)
        fdActorSetSpriteColorModeStub(actor, (TickCount >> 1) % 6);
    if ((TickCount & 15) == 0)
        fdBattleEffectSpawnScaledArcObjects(actor);
}

// Gives the caster its look while it casts (CASTER_LOOK).
void fdBattleEffectSetObjectUpdateMode(ACTOR *actor, Sint32 mode)
{
    if (mode == CASTER_LOOK_NORMAL)
    {
        actor->update = 0;
        fdActorSetSpriteColorModeStub(actor, SPRITE_COLOR_NORMAL);
    }
    else if (mode == CASTER_LOOK_FLASHING_WHITE)
    {
        actor->update = (OBJECT_UPDATE)fdEffectFlickerActorAndSpawnArcs;
    }
    else
    {
        actor->update = (OBJECT_UPDATE)fdEffectCycleActorAndSpawnArcs;
    }
}

// Sets up the current group's two arc sprites from the effect's tiles, at the
// target's priority, then restarts that group's age, records the target and
// switches to the other group.
void fdBattleEffectSpawnScaledArcObjects(ACTOR *target)
{
    ARC_EFFECT_STATE *state = RamHeapSlots->arcEffect;
    Sint32            tiles = VramCacheEntries[state->resource].offset >> 5;
    Sint32            group = state->group;
    EFFECT_SPR       *sprite;
    Sint32            i;

    for (i = 0; i < 2; i++)
    {
        sprite = &state->sprites[group][i];
        fdEffectSpriteInit(sprite, 16, 16, OBJ_SIZE_32X16, tiles);
        sprite->oam.fullColor = 0;
        sprite->oam.palette   = 0;
        sprite->oam.priority  = fdActorGetSpritePriority(target);
    }
    state->age[group]  = 0;
    state->target      = target;
    state->group      ^= 1;
}

// Each tick: draws the two pairs of swelling arcs on their actor: each pair
// swells and shrinks over 32 ticks (scale sin(age / 64 turn)) as it rises a
// pixel a tick, the second arc of a pair upside down, one in front of the actor
// and one behind.
void fdBattleEffectUpdateArcEffect(void)
{
    ARC_EFFECT_STATE *state  = RamHeapSlots->arcEffect;
    ACTOR            *target = state->target;
    Sint32            group;
    FIXED             pos[3];
    Sint32            i;

    for (group = 0; group < 2; group++)
    {
        FIXED scale = slSin(state->age[group] * (TRIG_TURN / 64));

        if (state->age[group] < 0)
            continue;
        if (state->age[group] < ARC_GROUP_TICKS)
        {
            EFFECT_SPR *sprite;
            FIXED       x, y;

            pos[0] = target->x.fixed;
            pos[1] = target->y.fixed + toFIXED(state->age[group]);
            pos[2] = target->z.fixed;
            fdCameraWorldToScreen(pos);
            x = pos[0];
            y = pos[2];
            for (i = 0; i < 2; i++)
            {
                sprite         = &state->sprites[group][i];
                sprite->x      = x;
                sprite->y      = y;
                sprite->scaleX = scale;
                sprite->scaleY = scale;
                if (i == 0)
                {
                    sprite->depth = fdActorGetSpriteDepth(state->target) - 1;
                }
                else
                {
                    sprite->depth   = fdActorGetSpriteDepth(state->target) + 1;
                    sprite->y      -= toFIXED(1);
                    sprite->scaleY  = -sprite->scaleY;
                }
                fdEffectSpriteDraw(sprite);
            }
            state->age[group]++;
        }
    }
}

// Starts the swelling arcs over a caster: loads their tiles and starts
// fdBattleEffectUpdateArcEffect with no pair showing.
void fdBattleEffectStartArcEffect(void)
{
    ARC_EFFECT_STATE *state =
        slHeapSlotAllocate(HEAP_SLOT_ARC_EFFECT, sizeof(*state));

    state->resource = slVRAMCacheFindFreeEntry();
    slVRAMCacheLoad(state->resource, 256, FieldEffectSparkTiles);
    state->group  = 0;
    state->age[0] = ARC_GROUP_UNSPAWNED;
    state->age[1] = ARC_GROUP_UNSPAWNED;
    state->target = 0;
    slSetEvent(fdBattleEffectUpdateArcEffect, EVENT_PASS_TICK);
}

// Ends the swelling arcs: frees their tiles and their state, and stops their
// event.
void fdBattleEffectEndArcEffect(void)
{
    ARC_EFFECT_STATE *state = RamHeapSlots->arcEffect;

    slVRAMCacheFreeEntry(state->resource);
    slCloseEvent(fdBattleEffectUpdateArcEffect);
    slHeapSlotRelease(HEAP_SLOT_ARC_EFFECT);
}
