// Ply: swaying particles, shrinking orbits and sparks.

#include "../script_commands_internal.h"
#include "../psynergy_effects.h"
#include "battle/battle.h"
#include "field/field_effect_scripts.h"
#include "field/field_psynergy_state.h"
#include "field/sprite.h"

// Per-tick update: sways 4 pixels either side of targetX, once every 128 ticks.
void fdEffectSwayParticle(ACTOR *actor)
{
    FIXED amplitude = toFIXED(4);

    actor->x.fixed =
        actor->targetX
        + slMulFX(amplitude, slSin(actor->timer * (TRIG_TURN / 128)));
    actor->timer++;
    actor->timer = (actor->timer + 128) % 128;
}

// The particle circles 10 pixels above the scene's position, its radius in
// pixels the ticks it has left; at 0 it runs the shared particle script.
void fdEffectUpdateShrinkingOrbitActor(ACTOR *particle)
{
    FIELD_EFFECT_STATE *effectState = RamHeapSlots->fieldEffectState;
    VECTOR3             pos;
    Sint16              remainingTicks;
    Sint32              decrementedTimer;

    if (particle != NULL)
    {
        decrementedTimer     = (Uint16)particle->orbitTicks - 1;
        particle->orbitTicks = decrementedTimer;
        remainingTicks       = decrementedTimer;
        if (remainingTicks != 0)
        {
            // The angle is 1/32 turn further round for each tick left.
            pos.x = effectState->x;
            pos.y = effectState->y + toFIXED(10);
            pos.z = effectState->z;
            slVectorAddPolarOffset(toFIXED(remainingTicks),
                                   particle->orbitAngle
                                       + remainingTicks * (TRIG_TURN / 32),
                                   &pos);
            particle->x.fixed = pos.x;
            particle->y.fixed = pos.y;
            particle->z.fixed = pos.z;
        }
        else
        {
            fdActorStartScriptStub(particle, FieldEffectReleaseScript);
        }
    }
}

// Per-tick update: sways 6 pixels either side (a 64-tick cycle) 16 pixels above
// the Psynergy's position, and every 3 ticks sheds a spark that sways as it
// slowly falls.
void fdEffectRunSparkEmitter(ACTOR *emitter)
{
    FIELD_EFFECT_STATE *effectState;
    ACTOR              *spark;
    FIXED               pos[3];

    effectState = RamHeapSlots->fieldEffectState;
    if (emitter->timer != -1)
    {
        FIXED amplitude = toFIXED(6);

        SET_ACTOR_POSITION(
            emitter,
            effectState->x
                + slMulFX(amplitude, slSin(emitter->timer * (TRIG_TURN / 64))),
            effectState->y + toFIXED(16),
            effectState->z);
        emitter->timer++;
        emitter->timer = (emitter->timer + 64) % 64;
    }
    if (TickCount % 3 == 0)
    {
        // From 2 pixels up, 0 to 6 pixels in a random direction.
        pos[0] = emitter->x.fixed;
        pos[1] = emitter->y.fixed + toFIXED(2);
        pos[2] = emitter->z.fixed;
        slVectorAddPolarOffset(slRandom() * 6, slRandom(), pos);
        spark = fdActorSpawn(SPRITE_SPARKLE, pos[0], pos[1], pos[2]);
        // Each is released after 72 ticks, its script's wait.
        if (spark != 0)
        {
            spark->update = (OBJECT_UPDATE)fdEffectSwayParticle;
            spark->scaleX = spark->scaleY = toFIXED(3) / 5;
            spark->motionFlags            = ACTOR_FALLS;
            spark->gravity                = toFIXED(0.007);
            spark->timer                  = slRandom() >> 9;
            spark->targetX                = spark->x.fixed;
            fdActorSetSpriteColorModeStub(spark, SPRITE_COLOR_BLUE_TINT);
            spark->wait = 72;
            fdActorStartScriptStub(spark, FieldEffectReleaseScript);
        }
    }
}

// Ply cast on a target: runs Ply, then stops the caster's hook.
void fdPsynergyPlyOnTarget(Sint32 targetId)
{
    fdPsynergyPly();
    fdBattleEffectStopMainActor();
}

// Ply's flashing figure: its steps, of 2 ticks each.
#define PLY_FLASH_STEPS 30

// Ply: eight winged figures spiral in on the Psynergy's position, one a tick;
// then one in the centre flashes for 60 ticks, sheds sparks and flies off.
void fdPsynergyPly(void)
{
    FIELD_EFFECT_STATE *effectState = RamHeapSlots->fieldEffectState;
    ACTOR              *target      = effectState->caster;
    ACTOR              *actor;
    SPR                *last;
    Uint8               resourceSlot;
    Sint32              i;

    fdPsynergyFadeToCastColor();

    // The spiralling particles: one a tick, each 1/8 turn on from the last.
    last = 0;
    for (i = 0; i < 8; i++)
    {
        actor = fdActorSpawn(SPRITE_WINGED_FIGURE,
                             target->x.fixed,
                             target->y.fixed + toFIXED(32),
                             target->z.fixed);
        if (actor != 0)
        {
            actor->scaleY = toFIXED(7) / 10;
            actor->scaleX = toFIXED(7) / 10;
            actor->update = (OBJECT_UPDATE)fdEffectUpdateShrinkingOrbitActor;
            actor->orbitTicks  = 120;
            actor->orbitAngle  = i * (TRIG_TURN / 8);
            actor->motionFlags = ACTOR_FLOATS;
            last = fdSpriteShareVRAMCacheEntry(actor->sprite, last);
        }
        slSynch(1);
    }

    // The particles share one sprite cache; keep its slot to free at the end.
    // last is read with no check that any particle spawned.
    resourceSlot = last->slot;
    slSoundPlayStub(SE_PSYNERGY_START);
    // The last particle spawned 7 ticks ago with 120 ticks to live: wait until
    // the spiral is nearly closed.
    slSynch(110);

    // The one in the centre.
    target = fdActorSpawn(SPRITE_WINGED_FIGURE, 0, 0, 0);
    // FAKEMATCH(temporary): actor, a copy of target, the figure read by both
    // * names; as target alone.
    // * Likely real: identical in both TBS and TLA: adds r6, r0, #0; adds r5,
    // * r6, #0 right after fdActorSpawn, pushing r9, testing r6 before the
    // * flash loop, passing r5 to fdActorSetSpriteColorModeStub inside and
    // * after it, and mixing cmp r5, #0 with str r3, [r6, #108] before testing
    // * r6 again. No GCC 2.96 pass invents a second callee-saved pointer copy
    // * across seven calls and four branches; one pointer drops r9 (-6..-8).
    actor  = target;
    if (target != 0)
    {
        target->scaleY      = toFIXED(7) / 10;
        target->scaleX      = toFIXED(7) / 10;
        target->x.fixed     = effectState->x;
        target->y.fixed     = effectState->y + toFIXED(16);
        target->z.fixed     = effectState->z;
        target->motionFlags = ACTOR_FLOATS;
        fdActorSetSpriteColorModeStub(target, SPRITE_COLOR_WHITE);
    }

    slSoundPlayStub(SE_PSYNERGY_SPARKLE);
    slSynch(12);
    if (target != 0)
    {
        // Red one step in four, else blue, a step each 2 ticks.
        for (i = 0; i < PLY_FLASH_STEPS; i++)
        {
            // FAKEMATCH(dead): target set again to actor at each step; as the
            // * loop without it.
            // * Without it copy propagation folds actor into target's register.
            // * Moving actor = target inside if (target != 0) stops 07.gcse
            // * cprop (d=2, op=2, +0), moving adds r5, r6, #0 past beq.
            target = actor;
            if (i & 3)
                fdActorSetSpriteColorModeStub(actor, SPRITE_COLOR_BLUE_TINT);
            else
                fdActorSetSpriteColorModeStub(actor, SPRITE_COLOR_RED_TINT);
            slSynch(2);
        }
    }

    // Sparks.
    fdActorSetSpriteColorModeStub(actor, SPRITE_COLOR_NORMAL);
    slSoundPlayStub(MUS_POISON_CURED);
    if (actor != 0)
    {
        target->update = (OBJECT_UPDATE)fdEffectRunSparkEmitter;
        target->timer  = 0;
        // Cast on a target (enabled cleared by fdPsynergyDispatch), the sparks
        // fall for 192 ticks instead of 128.
        if (effectState->aimAhead != 0)
            slSynch(128);
        else
            slSynch(192);
    }

    // Fly away: 192 pixels at angle TRIG_TURN * 29 / 32, and release it once it
    // arrives.
    if (target != 0)
    {
        target->timer         = -1;
        target->speedLimit    = toFIXED(5);
        target->acceleration  = toFIXED(2) / 5;
        target->steeringFlags = 0;
        fdActorSetTargetPosFromMagnitudeAngle(
            target, toFIXED(192), TRIG_TURN * 29 / 32);
        fdActorWaitForMoveStub(target);
        fdActorReleaseStub(target);
    }
    // slVRAMCacheFindFreeEntry returns VRAM_CACHE_ENTRY_COUNT for no entry.
    if (resourceSlot != VRAM_CACHE_ENTRY_COUNT)
        slVRAMCacheFreeEntry(resourceSlot);
    if (effectState->finishCallback != 0)
        effectState->finishCallback();
    fdPsynergyFadeFromCastColor();
}
