// A Jupiter Djinni joining the party, and per-tick updates the field effects
// share: a pulse, a quickening spin, a slow shrink, and a Mars Djinni's sparks.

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

// A Jupiter Djinni joins the party: it bounces three times, spins, leaps out of
// sight and bursts into PSYNERGY_EFFECT_SLOT_COUNT lights, which circle and
// close in on the leader, who turns to the camera and raises its arms
// (ANIM_LEADER_ARMS_RAISED).
void fdDjinnRunJupiterJoinEffect(Sint32 djinniId)
{
    VECTOR3             pos;
    ACTOR              *djinni;
    FIELD_EFFECT_STATE *effectState;
    FIELD_PARTICLE     *effect;
    FIXED               scale;
    Sint32              i;

    djinni = fdActorGetById(djinniId);
    if (djinni == NULL)
        return;
    fdEffectInitSlots();
    effectState = RamHeapSlots->fieldEffectState;
    // Tint the screen yellow.
    mnShopSaveAndTintFieldPaletteStub(PALETTE_TINT_CUSTOM | RGB(12, 12, 4));
    slSoundPlayStub(SE_NOTE_LOW);
    fdActorRunRepeatedMotion(djinniId, 1);
    slSoundPlayStub(SE_NOTE_MID);
    fdActorRunRepeatedMotion(djinniId, 1);
    slSoundPlayStub(SE_NOTE_HIGH);
    fdActorRunRepeatedMotion(djinniId, 1);
    slSynch(20);

    // Spin, then leap high.
    slSoundPlayStub(SE_SPIN);
    djinni->update = (OBJECT_UPDATE)fdDjinnAdvanceSpinAngle;
    slSynch(40);
    slSoundPlayStub(SE_HIGH_JUMP);
    fdActorJump(djinniId, 12, 22);

    // A light particle in every slot the effect state has, from where the
    // Djinni is on screen.
    pos.x = djinni->x.fixed;
    pos.y = djinni->y.fixed;
    pos.z = djinni->z.fixed;
    fdCameraWorldToScreen(&pos);
    fdActorReleaseStub(djinni);
    slSoundPlayStub(SE_SCATTER);
    effect = effectState->particles;
    // One a tick, each in a random colour mode from SPRITE_COLOR_NORMAL to
    // SPRITE_COLOR_GREY.
    for (i = 0; i < (Sint32)ARRAY_COUNT(effectState->particles); i++)
    {
        fdParticleInit(effect, SPRITE_PARTICLE, pos.x, pos.z);
        fdParticleSetCallback(effect, fdEffectRunAngledApproachPhases);
        fdParticleSetAnimation(effect, ANIM_PARTICLE_TWINKLE);
        fdSpriteSetAnimationColorModesStub(
            effect->sprite, (slRandom() * (SPRITE_COLOR_GREY + 1)) >> 16);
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
    slSynch(40);
    slSoundPlayStub(SE_SCATTER);
    slSynch(100);
    mnShopRestoreFieldPaletteStub();
    fdEffectReleaseSlots();
}

// Per-tick update: makes an actor pulse, switching its scale between the two
// values of FieldEffectPulseScales every 4 ticks.
void fdEffectPulseActorScale(ACTOR *actor)
{
    const Uint32 *table = FieldEffectPulseScales;
    Uint32        index = ((Uint32)FrameCount >> 2) & 1;
    Uint32        scale = table[index];

    actor->scaleX       = scale;
    actor->scaleY       = scale;
}

// Per-tick update: spins an actor ever faster, from 1/16 turn a tick up to just
// over 1/8 (DEGtoANG(45) + 64), 80 more each tick for 52 ticks.
void fdEffectAdvanceAngleWithRamp(ACTOR *actor)
{
    Uint32 step;

    step          = actor->spinRampTicks * 80;
    actor->facing = actor->facing + step + FACING_STEP;
    if (step < FACING_STEP)
    {
        actor->spinRampTicks = actor->spinRampTicks + 1;
    }
}

// Per-tick update: spins an actor 1/8 turn and shrinks it by 7/1024 a tick,
// releasing it once its scale falls below 3/16, 119 ticks from full size. The
// Mars Djinni's joining shrinks the Djinni away with it.
void fdEffectShrinkActorAndDestroySlow(void *object)
{
    ACTOR *actor = object;
    Sint32 step  = -(toFIXED(7) / 1024);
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

// Field effect sprite callback of a Mars Djinni's sparks (enum
// MARS_SPARK_STATE): the spark flies 120 pixels up the screen (give or take
// 3/32 turn) from its origin at up to 5 pixels a tick and starts over, until it
// stops where it arrives, hidden; 40 ticks later it swarms to points within 4
// pixels of one 20 pixels over the leader, until it is freed once it arrives.
void fdEffectUpdateMarsSpark(FIELD_PARTICLE *effect)
{
    ACTOR  *owner;
    VECTOR3 pos;
    Sint32  state;

    owner = fdActorGetById(MainRoutineStateWork.leaderActorId);
    state = effect->state;

    if (state == MARS_SPARK_AIM)
    {
        effect->x = effect->originX;
        effect->z = effect->originZ;
        pos.x     = effect->x;
        pos.z     = effect->z;
        slVectorAddPolarOffset(toFIXED(120),
                               slRandomBelow(TRIG_TURN * 3 / 32)
                                   - slRandomBelow(TRIG_TURN * 3 / 32)
                                   + FACING_NORTH,
                               &pos);
        effect->targetX         = pos.x;
        effect->targetZ         = pos.z;
        effect->acceleration    = toFIXED(5);
        effect->speedMax        = toFIXED(5);
        effect->turnStepLimited = 0;
        effect->state++;

        // At the leader's sprite priority, until MARS_SPARK_RISING brings it in
        // front after 3 ticks.
        ((SPR *)effect->sprite)->image.priority = owner->sprite->image.priority;
        effect->flags                           = 0;
        effect->age                             = 0;
        if ((FrameCount & 1) != 0)
            slSoundPlayStub(SE_HEAVY_IMPACT);
    }
    else if (state == MARS_SPARK_RISING)
    {
        if ((Sint16)effect->age == 3)
        {
            ((SPR *)effect->sprite)->image.priority = 0;
            effect->flags = FIELD_PARTICLE_LIFTED_BY_Z;
        }
        if (fdParticleHasPendingTarget(effect) == 0)
            effect->state--;
    }
    else if (state == MARS_SPARK_STOPPING)
    {
        if (fdParticleHasPendingTarget(effect) == 0)
        {
            effect->originX                         = effect->x;
            effect->originZ                         = effect->z;
            ((SPR *)effect->sprite)->image.priority = 0;
            effect->flags  = FIELD_PARTICLE_LIFTED_BY_Z;
            effect->render = 0;
            effect->state++;
            effect->callbackDelay = 40;
        }
    }
    else if (state == MARS_SPARK_AIM_LEADER)
    {
        effect->render = 1;
        effect->x      = effect->originX;
        effect->z      = effect->originZ;
        SET_POSITION(
            &pos, owner->x.fixed, owner->y.fixed + toFIXED(20), owner->z.fixed);
        fdCameraWorldToScreen(&pos);
        slVectorAddPolarOffset(toFIXED(4), slRandom(), &pos);
        effect->targetX = pos.x;
        effect->targetZ = pos.z;
        effect->state++;
        if ((FrameCount & 1) != 0)
            slSoundPlayStub(SE_CRASH);
    }
    else if (state == MARS_SPARK_SWARMING)
    {
        if (fdParticleHasPendingTarget(effect) == 0)
            effect->state--;
    }
    else if (state == MARS_SPARK_LEAVING)
    {
        if (fdParticleHasPendingTarget(effect) == 0)
            fdParticleFree(effect);
    }
}
