// A Venus Djinni joining the party, and a Mercury Djinni's droplets.

#include "../script_commands_internal.h"
#include "../djinni_effects.h"
#include "field/field.h"
#include "field/field_effect_scripts.h"
#include "field/field_psynergy_state.h"
#include "field/scene_tables.h"
#include "field/sprite.h"
#include "graphics/palette_buffers.h"
#include "macros.h"
#include "shop/stubs.h"

struct FIELD_EFFECT_STATE;

// The motes that circle down onto the leader as a Venus Djinni joins.
enum
{
    VENUS_JOIN_MOTES = 24
};

// A Venus Djinni joins the party: it hops twice, spins and leaps, then shrinks
// away; the leader turns to the camera and plays ANIM_LEADER_ARMS_RAISED while
// 24 particles rise round it (fdEffectUpdateRadialSpread).
void fdDjinnRunVenusJoinEffect(Sint32 djinniId)
{
    ACTOR              *leader;
    ACTOR              *djinni;
    FIELD_EFFECT_STATE *effectState;
    FIELD_PARTICLE     *effect;
    Sint32              remaining;
    FIXED               scale;
    VECTOR3             pos;

    leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    djinni = fdActorGetById(djinniId);
    if (djinni == NULL)
        return;

    fdEffectInitSlots();
    effectState = RamHeapSlots->fieldEffectState;
    // Tint the screen green: PALETTE_TINT_CUSTOM | RGB(4, 16, 4), the form
    // mercury.c spells out for its blue.
    mnShopSaveAndTintFieldPaletteStub(PALETTE_TINT_CUSTOM | RGB(4, 16, 4));
    slSynch(30);
    djinni->paused = 0;
    slSoundPlayStub(SE_JUMP);
    fdActorJump(djinniId, 4, 15);
    slSoundPlayStub(SE_JUMP);
    fdActorJump(djinniId, 4, 15);
    // Spin and leap, then shrink away while the screen shakes (1.3 pixels).
    slSynch(30);
    djinni->update = (OBJECT_UPDATE)fdDjinnAdvanceSpinAngle;
    slSoundPlayStub(SE_HIGH_JUMP);
    fdActorJump(djinniId, 8, 22);
    slSoundPlayStub(SE_SPIN);
    fdMapGridSetScreenShakeStub(toFIXED(13) / 10, toFIXED(13) / 10, toFIXED(1));
    djinni->update = (OBJECT_UPDATE)fdEffectShrinkActorAndDestroyFast;
    fdActorSelectAnimationStub(djinni, DJINNI_ANIMATION_EXCITED);
    // The leader turns to face the camera (FACING_SOUTH).
    slSynch(90);
    fdActorFaceDirectionById(
        MainRoutineStateWork.leaderActorId, FACING_SOUTH, 0);
    slSynch(20);
    fdActorSelectAnimationStub(
        fdActorGetById(MainRoutineStateWork.leaderActorId),
        ANIM_LEADER_ARMS_RAISED);
    slSynch(30);
    fdMapGridSetScreenShakeStub(toFIXED(8) / 5, toFIXED(8) / 5, toFIXED(1));

    pos.x = djinni->x.fixed;
    pos.y = djinni->y.fixed;
    pos.z = djinni->z.fixed;
    fdCameraWorldToScreen(&pos);

    // One rising particle a tick into each of the 24 field effect sprites.
    effect = effectState->particles;
    for (remaining = 0; remaining < (Sint32)ARRAY_COUNT(effectState->particles);
         remaining++)
    {
        fdParticleInit(effect, SPRITE_PARTICLE, pos.x, pos.z);
        fdParticleSetCallback(effect, fdEffectUpdateRadialSpread);
        fdParticleSetAnimation(effect, ANIM_PARTICLE_TWINKLE);
        fdSpriteSetAnimationColorModesStub(effect->sprite,
                                           SPRITE_COLOR_GREEN_TINT);
        effect->scaleX = toFIXED(1) / 2;
        effect->scaleY = slRandom() + toFIXED(3) / 2;
        slSynch(1);
        effect++;
    }

    // After 140 ticks every particle still in use stops rising.
    slSynch(140);
    for (remaining = 0; remaining < PSYNERGY_EFFECT_SLOT_COUNT; remaining++)
    {
        if (effectState->particles[remaining].active)
            effectState->particles[remaining].state = VENUS_PARTICLE_LAST_RISE;
    }

    // A shake of 1/65536 pixel: in effect the shake stops.
    slSynch(20);
    fdMapGridSetScreenShakeStub(1, 1, 1);
    slSynch(30);

    // The motes, evenly spread round a circle, 120 pixels above the leader.
    for (remaining = 0; remaining < VENUS_JOIN_MOTES; remaining++)
    {
        pos.x  = leader->x.fixed;
        pos.y  = leader->y.fixed + toFIXED(120);
        pos.z  = leader->z.fixed;
        djinni = fdActorSpawn(SPRITE_PARTICLE, pos.x, pos.y, pos.z);
        if (djinni != NULL)
        {
            scale              = slRandom() / 3 + toFIXED(1);
            djinni->scaleY     = scale;
            djinni->scaleX     = scale;
            djinni->orbitTicks = 100;
            djinni->orbitAngle = remaining * TRIG_TURN / VENUS_JOIN_MOTES;
            djinni->update = (OBJECT_UPDATE)fdEffectUpdateDescendingOrbitActor;
            djinni->motionFlags = 0;
            fdActorSelectAnimationStub(djinni, ANIM_PARTICLE_TWINKLE);
            fdActorSetSpriteColorModeStub(djinni, SPRITE_COLOR_GREEN_TINT);
        }
    }

    slSynch(100);
    slSoundPlayStub(SE_STOP_EXIT_SE);
    slSynch(1);
    slSoundPlayStub(SE_LIGHT_APPEAR);
    pos.x = leader->x.fixed;
    pos.y = leader->y.fixed + toFIXED(18);
    pos.z = leader->z.fixed;
    // 8 sparks from 18 pixels above the leader, each thrown 32 pixels in a
    // random direction at 1.4 to 2.4 pixels a tick and 5 up (gravity is
    // ACTOR.velocityY), falling, and released after 8 ticks; stop at the first
    // that cannot be spawned.
    for (remaining = 0; remaining <= 7; remaining++)
    {
        djinni = fdActorSpawn(SPRITE_PARTICLE, pos.x, pos.y, pos.z);
        if (djinni == NULL)
            break;
        djinni->scaleY       = toFIXED(3) / 5;
        djinni->scaleX       = toFIXED(3) / 5;
        djinni->motionFlags  = ACTOR_FALLS;
        djinni->velocityY    = toFIXED(5);
        djinni->groundHeight = djinni->y.fixed;
        djinni->speedLimit   = slRandom() + toFIXED(7) / 5;
        fdActorSetTargetPosFromMagnitudeAngle(djinni, toFIXED(32), slRandom());
        fdActorSetSpriteColorModeStub(djinni, SPRITE_COLOR_GREEN_TINT);
        djinni->wait = 8;
        fdActorStartScriptStub(djinni, FieldEffectReleaseScript);
    }

    slSynch(15);
    mnShopRestoreFieldPaletteStub();
    fdEffectReleaseSlots();
}

// Field effect sprite callback of a Mercury Djinni's droplets: each falls from
// 100 pixels above (on screen) to a random point 2 to 8 pixels round a spot 15
// to 20 pixels over the leader, at 3 to 6 pixels a tick, and where it lands
// splashes 12 pixels in a random direction, at half size, with SE_CRACK. It
// then falls again 6 ticks later, until fdDjinnRunMercuryJoinEffect sets its
// state to MERCURY_DROPLET_LAST_FALL: its next splash is its last.
void fdEffectUpdateRandomTargetParticle(FIELD_PARTICLE *effect)
{
    ACTOR  *src;
    VECTOR3 pos;
    Sint32  state;

    src   = fdActorGetById(MainRoutineStateWork.leaderActorId);
    state = effect->state;

    if (state == MERCURY_DROPLET_AIM)
    {
        pos.x = src->x.fixed;
        pos.y = src->y.fixed + slRandom() * 5 + toFIXED(15);
        pos.z = src->z.fixed;
        fdCameraWorldToScreen(&pos);
        slVectorAddPolarOffset(slRandom() * 6 + toFIXED(2), slRandom(), &pos);

        effect->targetX         = pos.x;
        effect->targetZ         = pos.z;
        effect->x               = pos.x;
        effect->z               = pos.z - toFIXED(100);
        effect->acceleration    = toFIXED(3);
        effect->speedMax        = slRandom() * 3 + toFIXED(3);
        effect->scaleX          = toFIXED(1);
        effect->scaleY          = toFIXED(1);
        effect->turnStepLimited = state;
        effect->stopAtTarget    = 1;
        effect->state++;
    }
    else if ((Uint8)(effect->state - MERCURY_DROPLET_FALLING)
             <= MERCURY_DROPLET_LAST_FALL - MERCURY_DROPLET_FALLING)
    {
        if (fdParticleHasPendingTarget(effect) == 0)
        {
            pos.x = effect->x;
            pos.z = effect->z;
            slVectorAddPolarOffset(toFIXED(12), slRandom(), &pos);
            effect->targetX      = pos.x;
            effect->targetZ      = pos.z;
            effect->stopAtTarget = 0;
            effect->speed        = toFIXED(1);
            effect->acceleration = 0;
            effect->speedMax     = slRandom() + toFIXED(11) / 5;
            effect->scaleX       = toFIXED(1) / 2;
            effect->scaleY       = toFIXED(1) / 2;
            slSoundPlayStub(SE_CRACK);

            if (effect->state == MERCURY_DROPLET_FALLING)
                effect->state--;
            else
                effect->state++;
            effect->callbackDelay = 6;
        }
    }
    else if (state == MERCURY_DROPLET_DONE)
    {
        fdParticleFree(effect);
    }
}
