#include "../field_psynergy_internal.h"
#include "battle/battle.h"
#include "field/script.h"
#include "field/stubs.h"

// Field effect sprite callback (OUT_AND_BACK_STATE): the particle heads for a
// point 40 to 70 pixels from where it appeared, then for a point 4 pixels round
// 8 pixels above the Psynergy's position on screen, and is freed on arrival.
void fdEffectUpdateHaltParticle(FIELD_PARTICLE *effect)
{
    FIELD_EFFECT_STATE *effectState;
    VECTOR3             pos;
    Sint16              angle;
    Sint32              state;

    effectState = RamHeapSlots->fieldEffectState;
top:
    state = effect->state;
    if (state == OUT_AND_BACK_AIM_OUT)
    {
        pos.x = effect->originX;
        pos.z = effect->originZ;
        angle = slRandom();
        slVectorAddPolarOffset(
            slRandom() * 30 + toFIXED(40), (Uint16)angle, &pos);
        effect->targetX         = pos.x;
        effect->targetZ         = pos.z;
        effect->acceleration    = toFIXED(4);
        effect->speedMax        = toFIXED(4);
        effect->turnStepLimited = state;
        effect->state++;
        return;
    }
    if (state == OUT_AND_BACK_FLYING_OUT)
    {
        if (fdParticleHasPendingTarget(effect) != 0)
            return;
        effect->state++;
        goto top;
    }
    if (state == OUT_AND_BACK_AIM_BACK)
    {
        pos.x = effectState->x;
        pos.y = effectState->y + toFIXED(8);
        pos.z = effectState->z;
        fdCameraWorldToScreen(&pos);
        slVectorAddPolarOffset(toFIXED(4), slRandom(), &pos);
        effect->targetX         = pos.x;
        effect->targetZ         = pos.z;
        effect->turnStepMax     = TRIG_TURN / 16;
        effect->turnStepLimited = 1;
        effect->state++;
        return;
    }
    if (state == OUT_AND_BACK_FLYING_BACK
        && fdParticleHasPendingTarget(effect) == 0)
        fdParticleFree(effect);
}

// Pauses the target (effectState->child) and runs fdPsynergyHalt.
void fdPsynergyHaltOnTarget(Sint32 unused)
{
    ACTOR *target =
        ((FIELD_EFFECT_STATE *)RamHeapSlots->fieldEffectState)->target;

    target->paused = 1;
    fdPsynergyHalt();
}

// The particles Halt scatters from the stopwatch.
#define HALT_PARTICLES 16

// Halt: throws a stopwatch (SPRITE_STOPWATCH) from the caster to the Psynergy's
// position over CAST_THROW_STEPS ticks, ticks three low tones and a high one,
// and scatters it into HALT_PARTICLES particles.
void fdPsynergyHalt(void)
{
    FIELD_EFFECT_STATE *effectState = RamHeapSlots->fieldEffectState;
    ACTOR              *caster      = effectState->caster;
    ACTOR              *orb;
    FIELD_PARTICLE     *effect;
    VECTOR3             pos;
    VECTOR3             from;
    VECTOR3             to;
    Sint32              step;
    Sint32              i;

    effectState->y = caster->y.fixed;
    orb            = fdActorSpawn(SPRITE_STOPWATCH, 0, 0, 0);
    step           = 0;
    fdActorSelectAnimationStub(orb, 0);
    if (orb == 0)
        return;

    // From 16 pixels above the caster to 8 pixels above the Psynergy's
    // position.
    fdPsynergyFadeToCastColor();
    from.x = caster->x.fixed;
    from.y = caster->y.fixed + toFIXED(16);
    from.z = caster->z.fixed;
    to.x   = effectState->x;
    to.y   = effectState->y + toFIXED(8);
    to.z   = effectState->z;
    // Grown to full size as it arrives.
    for (;;)
    {
        Sint32 steps = CAST_THROW_STEPS + 1;
        Sint32 scale;

        SET_ACTOR_POSITION(orb,
                           from.x + (to.x - from.x) * step / CAST_THROW_STEPS,
                           from.y + (to.y - from.y) * step / CAST_THROW_STEPS,
                           from.z + (to.z - from.z) * step / CAST_THROW_STEPS);
        // from 0.25 to full
        scale       = fdEffectInterpolate(toFIXED(1), toFIXED(1) / 4, step);
        orb->scaleX = scale;
        orb->scaleY = scale;
        slSynch(1);
        step++;
        if (step >= steps)
            break;
    }

    // Three low tones and a high one, 10 ticks apart, as the orb changes to its
    // second animation.
    slSynch(5);
    fdActorSelectAnimationStub(orb, 1);
    slSoundPlayStub(SE_TRIPLE_TONE_LOW);
    slSynch(10);
    slSoundPlayStub(SE_TRIPLE_TONE_LOW);
    slSynch(10);
    slSoundPlayStub(SE_TRIPLE_TONE_LOW);
    slSynch(10);
    slSoundPlayStub(SE_TRIPLE_TONE_HIGH);

    // Particles 4 pixels round it fly out, then come back to the Psynergy's
    // position.
    effect = &effectState->particles[0];
    for (i = 0; i < HALT_PARTICLES; i++)
    {
        pos.x = orb->x.fixed;
        pos.y = orb->y.fixed + toFIXED(8);
        pos.z = orb->z.fixed;
        fdCameraWorldToScreen((VECTOR3 *)&pos.x);
        slVectorAddPolarOffset(toFIXED(4), slRandom(), &pos.x);
        fdParticleInit(effect, SPRITE_SPARKLE, pos.x, pos.z);
        fdParticleSetCallback(effect, fdEffectUpdateHaltParticle);
        fdSpriteSetAnimationColorModesStub(effect->sprite, SPRITE_COLOR_WHITE);
        effect++;
    }

    pos.x = orb->x.fixed;
    pos.y = orb->y.fixed + toFIXED(8);
    pos.z = orb->z.fixed;
    slSynch(8);
    fdActorReleaseStub(orb);
    slSynch(4);
    slSynch(30);
    fdPsynergyFadeFromCastColor();
}

// Per-tick update of an actor held by Halt: its sprite flickers through the
// colour modes of HaltFlickerColorModes at random.
void fdPsynergyUpdateHaltedActor(ACTOR *actor)
{
    const Sint8 *table  = HaltFlickerColorModes;
    Sint32       random = slRandom();
    fdActorSetSpriteColorModeStub(actor, table[(Uint32)(random * 8) >> 16]);
}

// Holds an actor still under Halt, keeping its per-tick update and its first
// animation's colour mode in MainRoutineStateWork for
// fdPsynergyResumeHaltedActor.
void fdPsynergyHaltActor(Sint32 actorId)
{
    ACTOR         *actor;
    SPR_ANIMATION *entry;

    actor = fdActorLookup(actorId);
    if (actor != NULL)
    {
        MainRoutineStateWork.pausedUpdate    = actor->update;
        MainRoutineStateWork.pausedColorMode = 0;
        if (actor->spriteStorageKind == ACTOR_SPRITE_ONE)
        {
            entry = ((SPR *)actor->sprite)->entries[0];
            if (entry != NULL)
            {
                MainRoutineStateWork.pausedColorMode = entry->colorMode;
            }
        }
        actor->update = (OBJECT_UPDATE)fdPsynergyUpdateHaltedActor;
        actor->paused = 1;
        fdActorSetAnimationSpeedStub(actor, 0);
    }
}

// Lets a halted actor move again, with the update and colour mode kept by
// fdPsynergyHaltActor.
void fdPsynergyResumeHaltedActor(Sint32 actorId)
{
    ACTOR *actor = fdActorLookup(actorId);

    if (actor != NULL)
    {
        if (actor->update == (OBJECT_UPDATE)fdPsynergyUpdateHaltedActor)
        {
            actor->update = MainRoutineStateWork.pausedUpdate;
            MainRoutineStateWork.pausedUpdate = NULL;
            fdActorSetSpriteColorModeStub(
                actor, (Sint8)MainRoutineStateWork.pausedColorMode);
        }
        actor->paused = 0;
        fdActorSetAnimationSpeedStub(actor, ANIM_STEP_NORMAL);
    }
}

Sint32 fdSpeakerGetHaltedLines(Sint32 id);

// Returns no target (-1) when Halt passes actor id over (its sprite has no
// halted lines, SPEAKER_HALTED_LINES_NONE), else id.
Sint32 fdPsynergyFilterHaltTarget(Sint32 id)
{
    if (fdSpeakerGetHaltedLines(id) == SPEAKER_HALTED_LINES_NONE)
        return -1;
    return id;
}
