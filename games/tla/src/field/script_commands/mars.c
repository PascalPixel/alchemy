// A Mars Djinni joining the party, the fast shrink that ends a spin, and a
// Venus Djinni's motes and particles.

#include "../script_commands_internal.h"
#include "../djinni_effects.h"
#include "battle/battle.h"
#include "field/field.h"
#include "field/field_psynergy_state.h"
#include "field/scene_tables.h"
#include "field/sprite.h"
#include "graphics/palette_buffers.h"
#include "macros.h"
#include "shop/stubs.h"

// A Mars Djinni joins the party: it turns to the camera, bounces three times,
// spins ever faster and shrinks away in a fountain of sparks
// (fdEffectUpdateMarsSpark). The leader turns to the camera and raises its
// arms, the sparks swarm it while it pulses for 100 ticks, and the sparks
// vanish.
void fdDjinnRunMarsJoinEffect(Sint32 djinniId)
{
    VECTOR3             pos;
    FIXED               scale;
    Sint32              remaining;
    ACTOR              *djinni;
    FIELD_EFFECT_STATE *effectState;
    ACTOR              *leader;
    FIELD_PARTICLE     *effect;

    djinni = fdActorGetById(djinniId);
    leader = fdActorGetById(MainRoutineStateWork.leaderActorId);
    if (djinni == NULL)
        return;

    fdEffectInitSlots();
    effectState = RamHeapSlots->fieldEffectState;
    // Tint the screen red.
    mnShopSaveAndTintFieldPaletteStub(PALETTE_TINT_CUSTOM | RGB(16, 4, 4));
    slSynch(30);
    // Turn to face the camera (FACING_SOUTH), then bounce three times, a rising
    // note on each.
    fdActorFaceDirectionById(djinniId, FACING_SOUTH, 0);
    slSynch(20);
    slSoundPlayStub(SE_NOTE_LOW);
    fdActorRunRepeatedMotion(djinniId, 1);
    slSoundPlayStub(SE_NOTE_MID);
    fdActorRunRepeatedMotion(djinniId, 1);
    slSoundPlayStub(SE_NOTE_HIGH);
    fdActorRunRepeatedMotion(djinniId, 1);
    // Spin up for 80 ticks, then spin and shrink away.
    slSynch(20);
    slSoundPlayStub(SE_SPIN);
    djinni->update = (OBJECT_UPDATE)fdEffectAdvanceAngleWithRamp;
    djinni->timer  = 0;
    slSynch(80);
    djinni->update = (OBJECT_UPDATE)fdEffectShrinkActorAndDestroySlow;
    fdActorSelectAnimationStub(djinni, DJINNI_ANIMATION_EXCITED);

    // The sparks start where the Djinni is on screen.
    pos.x = djinni->x.fixed;
    pos.y = djinni->y.fixed;
    pos.z = djinni->z.fixed;
    fdCameraWorldToScreen(&pos);

    // One spark a tick into each field effect sprite.
    effect = effectState->particles;
    for (remaining = 0; remaining < (Sint32)ARRAY_COUNT(effectState->particles);
         remaining++)
    {
        fdParticleInit(effect, SPRITE_PARTICLE, pos.x, pos.z);
        fdParticleSetCallback(effect, fdEffectUpdateMarsSpark);
        fdParticleSetAnimation(effect, ANIM_PARTICLE_TWINKLE);
        fdSpriteSetAnimationColorModesStub(effect->sprite,
                                           SPRITE_COLOR_RED_TINT);
        scale          = slRandom() / 3 + toFIXED(1); // 1.0 to 1.33
        effect->scaleY = scale;
        effect->scaleX = scale;
        slSynch(1);
        effect++;
    }

    slSynch(60);
    fdActorFaceDirectionById(
        MainRoutineStateWork.leaderActorId, FACING_SOUTH, 0);
    slSynch(20);
    fdActorSelectAnimationStub(
        fdActorGetById(MainRoutineStateWork.leaderActorId),
        ANIM_LEADER_ARMS_RAISED);

    // Every spark still in use stops its fountain.
    slSynch(20);
    for (remaining = 0; remaining < PSYNERGY_EFFECT_SLOT_COUNT; remaining++)
    {
        if (effectState->particles[remaining].active)
            effectState->particles[remaining].state = MARS_SPARK_STOPPING;
    }

    // The leader pulses while the sparks swarm it.
    slSynch(60);
    leader->update = (OBJECT_UPDATE)fdEffectPulseActorScale;
    slSynch(100);

    // Every spark still in use goes.
    for (remaining = 0; remaining < PSYNERGY_EFFECT_SLOT_COUNT; remaining++)
    {
        if (effectState->particles[remaining].active)
            effectState->particles[remaining].state = MARS_SPARK_LEAVING;
    }

    // The leader stops pulsing.
    slSynch(10);
    leader->update = NULL;
    leader->scaleX = toFIXED(1);
    leader->scaleY = toFIXED(1);
    // Fade the palette back from the tint and free the field effect sprites.
    slSynch(30);
    mnShopRestoreFieldPaletteStub();
    fdEffectReleaseSlots();
}

// Spins an actor 1/8 turn and shrinks it by 1/64 a tick, releasing it once its
// scale falls below 3/16: 53 ticks from full size.
void fdEffectShrinkActorAndDestroyFast(void *object)
{
    ACTOR *actor = object;
    Sint32 step  = -(toFIXED(1) / 64);
    Sint32 scaleY;
    Sint32 scale;
    Sint32 angle;

    scaleY         = actor->scaleY + step;
    scale          = actor->scaleX;
    actor->scaleY  = scaleY;
    angle          = actor->facing;
    scale         += step;
    actor->facing  = angle + DEGtoANG(45);
    actor->scaleX  = scale;
    if (scale < toFIXED(3) / 16)
        fdActorReleaseStub(actor);
}

// Per-tick update of a Venus Djinni's falling motes: each circles the leader on
// a shrinking spiral (radius timer * 0.4 pixels) while it sinks a pixel a tick,
// and is released 20 pixels above the leader's feet. Set by
// fdDjinnRunVenusJoinEffect, the Venus Djinni's effect.
void fdEffectUpdateDescendingOrbitActor(ACTOR *mote)
{
    VECTOR3 pos;
    ACTOR  *leader;
    Sint32  timer;
    Sint16  ticks;
    FIXED   y;

    leader           = fdActorGetById(MainRoutineStateWork.leaderActorId);
    timer            = mote->orbitTicks - 1;
    mote->orbitTicks = timer;
    ticks            = mote->orbitTicks;
    pos.x            = leader->x.fixed;
    pos.z            = leader->z.fixed;
    slVectorAddPolarOffset(ticks * (toFIXED(2) / 5),
                           ticks * (TRIG_TURN / 32) + mote->orbitAngle,
                           &pos);
    mote->x.fixed = pos.x;
    mote->z.fixed = pos.z;
    y             = mote->y.fixed - toFIXED(1);
    mote->y.fixed = y;
    if (y < leader->y.fixed + toFIXED(20))
        fdActorReleaseStub(mote);
}

// Field effect sprite callback of a Venus Djinni's particles: each starts on
// screen at a random point 10 to 20 pixels round the leader and flies 120
// pixels up the screen, over and over, until it is set to
// VENUS_PARTICLE_LAST_RISE and freed once it arrives.
void fdEffectUpdateRadialSpread(FIELD_PARTICLE *effect)
{
    VECTOR3 pos;
    ACTOR  *src;
    Sint32  state;
    Uint32  random;

    src   = fdActorGetById(MainRoutineStateWork.leaderActorId);
    state = effect->state;

    if (state == VENUS_PARTICLE_AIM)
    {
        pos.x  = src->x.fixed;
        pos.y  = src->y.fixed;
        pos.z  = src->z.fixed;

        random = slRandom() * 10 + toFIXED(10);
        slVectorAddPolarOffset(random, slRandom(), &pos);
        fdCameraWorldToScreen(&pos);

        effect->originX = pos.x;
        effect->originZ = pos.z;
        effect->x       = pos.x;
        effect->z       = pos.z;
        pos.x           = effect->x;
        pos.z           = effect->z;

        slVectorAddPolarOffset(toFIXED(120), FACING_NORTH, &pos);
        effect->targetX         = pos.x;
        effect->targetZ         = pos.z;
        effect->acceleration    = toFIXED(1);
        effect->speedMax        = toFIXED(5);
        effect->turnStepLimited = state;
        effect->state++;

        if ((FrameCount & 1) != 0)
            slSoundPlayStub(SE_CLATTER);
    }
    else if (state == VENUS_PARTICLE_RISING)
    {
        if (fdParticleHasPendingTarget(effect) == 0)
            effect->state--;
    }
    else if (state == VENUS_PARTICLE_LAST_RISE)
    {
        if (fdParticleHasPendingTarget(effect) == 0)
            fdParticleFree(effect);
    }
}
