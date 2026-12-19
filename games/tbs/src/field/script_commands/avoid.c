// Avoid: the caster spins among falling arcs and flashes, and monsters attack
// less often until it wears off.

#include "../script_commands_internal.h"
#include "ability_ids.h"
#include "field/field.h"
#include "field/field_psynergy_state.h"
#include "field/sprite.h"
#include "flags.h"
#include "game/main_routine_state.h"
#include "game/stubs.h"
#include "item_ids.h"
#include "scene_ids.h"
#include "text/msg_ids.h"
#include "window/stubs.h"
#include "window/window.h"

// End of the Psynergy: switches the caster's sprite between SPRITE_FLAG_SHADOW
// | SPRITE_FLAG_OUTLINED and SPRITE_FLAG_SHADOW on a 5-tick cycle, so it
// flashes as a dark outline.
void fdEffectBlinkAvoidCaster(void)
{
    ACTOR         *caster;
    SPR           *sprite;
    SPR_ANIMATION *entry;
    Sint32         phase;

    caster = fdActorLookup(MainRoutineStateWork.leaderActorId);
    sprite = caster->sprite;
    entry  = sprite->entries[0];
    phase  = TickCount % 5;
    if (phase == 0)
    {
        sprite->dirty = 1;
        sprite->flags = SPRITE_FLAG_SHADOW | SPRITE_FLAG_OUTLINED;
    }
    else if (phase == 2)
    {
        entry->colorMode = SPRITE_COLOR_NORMAL; // restore its colours
        sprite->dirty    = 1;
        sprite->flags    = SPRITE_FLAG_SHADOW;
    }
}

// The caster during the Psynergy: sheds a pair of falling arcs every 5 ticks (7
// on the World Map), and spins in phase 1, 3/64 turn a tick.
void fdEffectUpdateAvoidCaster(ACTOR *caster)
{
    Sint16 phase;
    Sint32 elapsedTicks;

    phase        = caster->arcPhase;
    elapsedTicks = caster->arcTicks++;

    if (MainRoutineStateWork.mapId == MAP_INDEX_WORLD)
    {
        if (elapsedTicks % 7 == 0)
            fdEffectSpawnDescendingArcParticles(caster);
    }
    else if (elapsedTicks % 5 == 0)
    {
        fdEffectSpawnDescendingArcParticles(caster);
    }

    if (phase == 1)
        caster->facing += TRIG_TURN * 3 / 64;
}

// Says that Avoid, or the Sacred Feather, has worn off: "Avoid's effects wore
// off." Clears MainRoutineStateWork.avoidDistance. Reached through
// fdPsynergyRunEnd when the Psynergy request the leader's walking raises as
// Avoid runs out (field_engine_walking.c) is handled.
void fdPsynergyShowAvoidWoreOff(void)
{
    MainRoutineStateWork.avoidDistance = 0;
    if (MainRoutineStateWork.avoidByItem == 0)
    {
        mnMessageArgumentPushStub(ABILITY_AVOID, MESSAGE_ARGUMENT_ABILITY);
        mnFieldMessageShowStub(MsgAbilityWoreOff, FIELD_MESSAGE_ZOOM);
        return;
    }
    mnMessageArgumentPushStub(ITEM_SACRED_FEATHER, MESSAGE_ARGUMENT_ITEM);
    mnFieldMessageShowStub(MsgItemWoreOff, FIELD_MESSAGE_ZOOM);
}

#define AVOID_FLASHES     20 // white flashes, 5 ticks each
#define AVOID_BLINK_TICKS 70 // the outline flashes
#define AVOID_NOTE_TICK   15 // SE_NOTE_MID, into the outline's flashing

// The caster spins among falling arcs and flashes white, then flashes as an
// outline, and encounters are kept away until Avoid wears off.
void fdPsynergyAvoid(void)
{
    FIELD_EFFECT_STATE *effectState;
    ACTOR              *actor;
    SPR                *sprite;
    SPR_ANIMATION      *entry;
    Uint32              angle;
    Sint32              slot;
    Sint32              count;

    effectState              = FieldEffectStateWork;
    actor                    = effectState->caster;
    sprite                   = actor->sprite;
    entry                    = sprite->entries[0];
    angle                    = actor->facing;
    slot                     = slVRAMCacheFindFreeEntry();
    // The arcs' tiles (256 bytes) stay loaded until the Psynergy's end; the
    // distance is 2,400 pixels in 16.16.
    effectState->arcTileSlot = slot;
    slVRAMCacheLoad((Sint16)slot, 256, FieldEffectArcSparkTiles);
    MainRoutineStateWork.avoidDistance = toFIXED(2400);
    MainRoutineStateWork.avoidByItem   = gmFlagGetStub(FLAG_PSYNERGY_FROM_ITEM);
    fdActorSetSpriteColorModeStub(actor, SPRITE_COLOR_NORMAL);
    actor->update   = fdEffectUpdateAvoidCaster;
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
        sprite->dirty    = 1;
        slSynch(2);
        sprite->dirty    = 1;
        entry->colorMode = SPRITE_COLOR_NORMAL;
        sprite->flags    = SPRITE_FLAG_SHADOW;
        slSynch(3);
    }
    actor->update = NULL;
    actor->facing = angle;
    slSetEvent(fdEffectBlinkAvoidCaster, EVENT_PASS_TICK);
    slSynch(AVOID_NOTE_TICK);
    slSoundPlayStub(SE_NOTE_MID);
    slSynch(AVOID_BLINK_TICKS - AVOID_NOTE_TICK);
    slCloseEvent(fdEffectBlinkAvoidCaster);
    // Back to the caster's own look: outlined while Cloak is on, else with its
    // shadow.
    if (MainRoutineStateWork.cloaked != 0)
        fdActorSetSpriteFlagsStub(actor, SPRITE_FLAG_OUTLINED);
    else
        fdActorSetSpriteFlagsStub(actor, SPRITE_FLAG_SHADOW);
    fdActorSetSpriteColorModeStub(actor, SPRITE_COLOR_NORMAL);
    slVRAMCacheFreeEntry(effectState->arcTileSlot);
    // "Monsters won't attack so often now."
    mnFieldMessageShowStub(MsgMonstersAttackLess, FIELD_MESSAGE_ZOOM);
}
