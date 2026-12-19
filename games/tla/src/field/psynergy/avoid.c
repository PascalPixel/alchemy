#include "../field_psynergy_internal.h"
#include "flags.h"
#include "item_ids.h"
#include "battle/battle.h"
#include "field/field_effect.h"
#include "field/script.h"
#include "field/stubs.h"
#include "text/msg_ids.h"
#include "window/stubs.h"
#include "window/window.h"

// The back half of one of Avoid's falling rings, a golden arc
// (FieldEffectArcSparkTiles) behind the caster: it grows to full size by 3/64 a
// tick as it falls 2 pixels a tick around the caster, 9 pixels south of them
// and up to 5 more while small, and is gone 10 pixels above the ground (4 on
// the World Map).
void fdAvoidUpdateRingBackHalf(ACTOR *particle)
{
    ACTOR *src;
    FIXED  y;
    FIXED  limit;
    FIXED  scale;

    limit = particle->groundHeight + toFIXED(10);
    src   = &particle->watchedActor->actor;
    if (MainRoutineStateWork.mapId == SCENE_CLEAR)
        limit = particle->groundHeight + toFIXED(4);

    y = particle->y.fixed;
    if (y <= limit)
    {
        fdActorReleaseStub(particle);
        return;
    }

    scale = particle->scaleX + toFIXED(3) / 64;
    if (scale > toFIXED(1))
        scale = toFIXED(1);
    particle->scaleX  = scale;
    particle->scaleY  = scale;
    particle->x.fixed = src->x.fixed;
    particle->y.fixed = y - toFIXED(2);
    particle->z.fixed = src->z.fixed + ((toFIXED(1) - scale) * 5) + toFIXED(9);
}

// The ring's front half: the same arc drawn upside down in front of the caster,
// 16 pixels south and up to 5 nearer while small.
void fdAvoidUpdateRingFrontHalf(ACTOR *particle)
{
    ACTOR *src;
    FIXED  y;
    FIXED  limit;
    FIXED  scale;

    limit = particle->groundHeight + toFIXED(10);
    src   = &particle->watchedActor->actor;
    if (MainRoutineStateWork.mapId == SCENE_CLEAR)
        limit = particle->groundHeight + toFIXED(4);

    y = particle->y.fixed;
    if (y <= limit)
    {
        fdActorReleaseStub(particle);
        return;
    }

    scale = particle->scaleX + toFIXED(3) / 64;
    if (scale > toFIXED(1))
        scale = toFIXED(1);
    particle->scaleX  = scale;
    particle->scaleY  = -scale;
    particle->x.fixed = src->x.fixed;
    particle->y.fixed = y - toFIXED(2);
    particle->z.fixed = src->z.fixed - ((toFIXED(1) - scale) * 5) + toFIXED(16);
}

// Drops one of Avoid's rings onto source: its two halves start 64 pixels above
// it at 0.4 of full size, drawn with the arc's tiles
// (FIELD_EFFECT_STATE.arcTileSlot), the front half over every sprite.
void fdAvoidDropRing(ACTOR *src)
{
    FIELD_EFFECT_STATE *effectState = RamHeapSlots->fieldEffectState;
    ACTOR              *leader      = effectState->caster;
    ACTOR              *actors[2];
    ACTOR              *actor;
    DESCENDING_ARC_SPR *sprite;
    Sint32              arcIndex;

    for (arcIndex = 0; arcIndex <= 1; arcIndex++)
    {
        actor            = fdActorCreateStub(SPRITE_GOLDEN_RINGS,
                                  src->x.fixed,
                                  src->y.fixed + toFIXED(64),
                                  src->z.fixed);
        actors[arcIndex] = actor;
        if (actor == NULL)
            continue;
        actor->groundHeight = src->groundHeight;
        sprite              = (DESCENDING_ARC_SPR *)actor->sprite;
        actor->motionFlags  = 0;
        actor->timer        = 0;
        actor->watchedActor = (FIELD_OBJECT *)src;
        actor->scaleY       = toFIXED(2) / 5;
        actor->scaleX       = toFIXED(2) / 5;
        if (sprite == NULL)
            continue;
        fdSpriteStartAnimationStub((SPR *)sprite, 0);
        sprite->flags = 0;
        slVRAMCacheFreeEntry(sprite->slot);
        sprite->slot             = effectState->arcTileSlot;
        sprite->retainCacheEntry = 1;
        sprite->attribute.half.tile =
            VramCacheEntries[sprite->slot].offset >> 5;
        sprite->fullColor           = 0;
        sprite->shape               = 1;
        sprite->size                = 2;
        sprite->firstEntry->picture = 0;
    }
    // BUG: failed allocations above leave a missing arc or sprite here.
    actors[0]->update = (OBJECT_UPDATE)fdAvoidUpdateRingFrontHalf;
    ((DESCENDING_ARC_SPR *)actors[0]->sprite)->attribute.byte.priority = 0;
    actors[1]->update = (OBJECT_UPDATE)fdAvoidUpdateRingBackHalf;
    ((DESCENDING_ARC_SPR *)actors[1]->sprite)->attribute.byte.priority =
        ((DESCENDING_ARC_SPR *)leader->sprite)->attribute.byte.priority;
}

// The caster during Avoid (fdPsynergyAvoid): drops a ring onto itself every 5
// ticks (7 on the World Map), and spins in phase 1, 3/64 turn a tick.
void fdEffectUpdateAvoidCaster(ACTOR *caster)
{
    Sint16 phase;
    Sint32 elapsedTicks;

    phase        = caster->arcPhase;
    elapsedTicks = caster->arcTicks++;

    if (MainRoutineStateWork.mapId == SCENE_CLEAR)
    {
        if (elapsedTicks % 7 == 0)
            fdAvoidDropRing(caster);
    }
    else if (elapsedTicks % 5 == 0)
    {
        fdAvoidDropRing(caster);
    }

    if (phase == 1)
        caster->facing += TRIG_TURN * 3 / 64;
}

// Avoid (or the Sacred Feather) has worn off, and the game says so. "Avoid's
// effects wore off." (or "Sacred Feather's ...").
//
// Clears MainRoutineStateWork.avoidDistance. Reached through fdPsynergyRunEnd
// when the Psynergy request the leader's walking raises as Avoid runs out
// (field_engine_walking.c) is handled.
void fdPsynergyShowAvoidWoreOff(void)
{
    MainRoutineStateWork.avoidDistance = 0;
    fdWorldMapFreeze();
    if (MainRoutineStateWork.avoidByItem == 0)
    {
        mnMessageArgumentPushStub(ABILITY_AVOID, MESSAGE_ARGUMENT_ABILITY);
        mnFieldMessageShowStub((Sint32)MsgAbilityWoreOff, FIELD_MESSAGE_ZOOM);
    }
    else
    {
        mnMessageArgumentPushStub(ITEM_SACRED_FEATHER, MESSAGE_ARGUMENT_ITEM);
        mnFieldMessageShowStub((Sint32)MsgItemWoreOff, FIELD_MESSAGE_ZOOM);
    }
    fdWorldMapReloadPendingAreaGraphics();
}

// Avoid's flashes, 5 ticks each; then the ticks its outline blinks, the chime
// coming on the 15th.
#define AVOID_FLASHES     20
#define AVOID_BLINK_TICKS 70
#define AVOID_CHIME_TICK  15

// Avoid: the caster spins and flashes, then blinks, and encounters are kept
// away until Avoid wears off.
void fdPsynergyAvoid(void)
{
    FIELD_EFFECT_STATE *effectState;
    ACTOR              *actor;
    SPR                *group;
    SPR_ANIMATION      *entry;
    const Uint8        *tiles;
    Uint32              angle;
    Sint32              flags;
    Sint32              slot;
    Sint32              count;
    Sint32              phase;

    effectState              = RamHeapSlots->fieldEffectState;
    actor                    = effectState->caster;
    group                    = actor->sprite;
    entry                    = group->entries[0];
    angle                    = actor->facing;
    flags                    = group->flags;
    slot                     = slVRAMCacheFindFreeEntry();
    // The arcs' tiles (256 bytes) stay loaded until the Psynergy's end, and
    // monsters stay away for the next 2,400 pixels the leader walks.
    effectState->arcTileSlot = slot;
    tiles                    = FieldEffectArcSparkTiles;
    slVRAMCacheLoad((Sint16)slot, 256, tiles);
    MainRoutineStateWork.avoidDistance = toFIXED(2400);
    MainRoutineStateWork.avoidByItem   = slGameFlagGet(FLAG_PSYNERGY_FROM_ITEM);
    fdActorSetSpriteColorModeStub(actor, SPRITE_COLOR_NORMAL);
    actor->update   = (OBJECT_UPDATE)fdEffectUpdateAvoidCaster;
    actor->arcPhase = 0;
    actor->arcTicks = 0;
    slSoundPlayStub(SE_SPIN);
    slSynch(15);
    actor->arcPhase = 1;
    slSynch(10);
    // Flash white for 2 ticks in every 5.
    for (count = 0; count < AVOID_FLASHES; count++)
    {
        entry->colorMode = SPRITE_COLOR_WHITE;
        group->dirty     = 1;
        slSynch(2);
        entry->colorMode = SPRITE_COLOR_NORMAL;
        group->dirty     = 1;
        group->flags     = SPRITE_FLAG_SHADOW;
        slSynch(3);
    }
    actor->update = NULL;
    actor->facing = angle;

    // Blink its outline beside its own flags on a five-tick cycle.
    for (count = 0; count < AVOID_BLINK_TICKS; count++)
    {
        phase = count % 5;
        if (phase == 0)
        {
            group->dirty = 1;
            group->flags = flags | SPRITE_FLAG_OUTLINED;
        }
        else if (phase == 2)
        {
            group->dirty     = 1;
            group->flags     = flags;
            entry->colorMode = SPRITE_COLOR_NORMAL;
        }
        if (count == AVOID_CHIME_TICK)
            slSoundPlayStub(SE_NOTE_MID);
        slSynch(1);
    }
    group->flags = flags;
    group->dirty = 1;
    {
        Uint32 cleared   = SPRITE_COLOR_NORMAL;

        entry->colorMode = cleared;
    }
    slSynch(1);

    slVRAMCacheFreeEntry(effectState->arcTileSlot);
    mnFieldMessageShowStub((Sint32)MsgMonstersAttackLess, FIELD_MESSAGE_ZOOM);
}
