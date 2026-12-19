#include "../field_psynergy_internal.h"
#include "macros.h"
#include "field/scene_tables.h"
#include "field/script.h"
#include "field/stubs.h"

// The states of a Retreat particle (fdRetreatUpdateSpark).
typedef enum RETREAT_PARTICLE_STATE
{
    RETREAT_PARTICLE_AIM         = 0, // placed on the main actor and aimed
    RETREAT_PARTICLE_FLYING      = 1, // back to RETREAT_PARTICLE_AIM on arrival
    RETREAT_PARTICLE_LAST_FLIGHT = 2  // Set by fdPsynergyRetreat: freed on
                                      // arrival
} RETREAT_PARTICLE_STATE;

// Per-tick update: spins by FACING_STEP + spinRampTicks * 80 a tick, speeding
// up (spinRampTicks counts up) until spinRampTicks * 80 reaches FACING_STEP:
// from 1/16 turn a tick to just over 1/8 in 52 ticks, as
// fdEffectAdvanceAngleWithRamp.
void fdEffectUpdateSpinAngle(ACTOR *actor)
{
    Uint32 step;

    step          = actor->spinRampTicks * 80;
    actor->facing = actor->facing + step + FACING_STEP;
    if (step < FACING_STEP)
        actor->spinRampTicks = actor->spinRampTicks + 1;
}

// Per-tick update: spins 1/8 turn a tick as it shrinks, rising a pixel a tick;
// its sprite is hidden once its scale falls below 3/16.
void fdEffectUpdateRetreatCaster(ACTOR *actor)
{
    Uint32 scale;

    actor->scaleY  -= toFIXED(5) / 512;
    scale           = actor->scaleX - toFIXED(5) / 512;
    actor->facing  += DEGtoANG(45);
    actor->y.fixed += toFIXED(1);
    actor->scaleX   = scale;
    if ((Sint32)scale < toFIXED(3) / 16)
        actor->spriteStorageKind = ACTOR_SPRITE_NONE;
}

// Field effect sprite callback: a spark flies 120 pixels from the caster's
// place on screen (8 pixels lower) in a direction within 1/8 turn of up the
// screen, at up to 5 pixels a tick, and starts again from the caster on arrival
// until it takes its last flight.
void fdRetreatUpdateSpark(FIELD_PARTICLE *effect)
{
    VECTOR3 pos;
    ACTOR  *caster;
    Sint32  state;
    Uint32  spread;

    caster = ((FIELD_EFFECT_STATE *)RamHeapSlots->fieldEffectState)->caster;
    state  = effect->state;

    if (state == RETREAT_PARTICLE_AIM)
    {
        pos.x = caster->x.fixed;
        pos.y = caster->y.fixed;
        pos.z = caster->z.fixed;
        fdCameraWorldToScreen(&pos);

        effect->x = effect->originX = pos.x;
        effect->z = effect->originZ = pos.z + toFIXED(8);

        // Up the screen, within 1/8 turn either way.
        spread                      = slRandom();
        slVectorAddPolarOffset(toFIXED(120),
                               FIXEDtoINT(spread * (TRIG_TURN / 8))
                                   - slRandomBelow(TRIG_TURN / 8)
                                   + FACING_NORTH,
                               &pos);

        effect->targetX         = pos.x;
        effect->targetZ         = pos.z;
        effect->acceleration    = toFIXED(5);
        effect->speedMax        = toFIXED(5);
        effect->turnStepLimited = state;
        effect->state++;

        if ((TickCount & 2) != 0)
            slSoundPlayStub(SE_GLITTER);
    }
    else if (state == RETREAT_PARTICLE_FLYING)
    {
        if (fdParticleHasPendingTarget(effect) == 0)
            effect->state--;
    }
    else if (state == RETREAT_PARTICLE_LAST_FLIGHT)
    {
        if (fdParticleHasPendingTarget(effect) == 0)
            fdParticleFree(effect);
    }
}

// Retreat ("Return to the dungeon's entrance."): the caster turns to face the
// player, raises their arms, spins faster and faster and shrinks away while
// sparks fly up the screen, one a tick.
void fdPsynergyRetreat(void)
{
    FIELD_EFFECT_STATE *effectState = RamHeapSlots->fieldEffectState;
    ACTOR              *actor       = effectState->caster;
    VECTOR3             pos;
    FIELD_PARTICLE     *effect;
    FIELD_PARTICLE     *effects;
    Uint32              i;

    fdScriptStart();
    fdCameraMoveWithinMapBounds(CAMERA_KEEP, CAMERA_KEEP, CAMERA_KEEP, 0);
    fdPsynergyFadeToCastColor();
    slSynch(10);
    fdActorFaceDirectionById(effectState->casterId, FACING_SOUTH, 0);
    slSynch(30);
    actor->update = (OBJECT_UPDATE)fdActorCycleSpriteColors;
    slSoundPlayStub(SE_PSYNERGY_SPARKLE);
    fdActorSelectAnimationStub(actor, ANIM_LEADER_ARMS_RAISED);
    slSynch(40);

    // Start spinning.
    slSoundPlayStub(SE_SHIMMER);
    fdActorSetSpriteColorModeStub(actor, SPRITE_COLOR_NORMAL);
    fdActorSelectAnimationStub(actor, 3);
    actor->update = (OBJECT_UPDATE)fdEffectUpdateSpinAngle;
    actor->timer  = 0;
    slSynch(70);

    // Start shrinking, and send particles from where it is on screen.
    fdActorSetSpriteFlagsStub(actor, 0);
    actor->motionFlags = 0;
    actor->update      = (OBJECT_UPDATE)fdEffectUpdateRetreatCaster;
    actor->targetX     = ACTOR_NO_TARGET;
    SET_POSITION(&pos, actor->x.fixed, actor->y.fixed, actor->z.fixed);
    fdCameraWorldToScreen(&pos);
    i       = 0;
    effect  = effectState->particles;
    effects = effect;
    do
    {
        FIXED scale;

        fdParticleInit(effect, SPRITE_PARTICLE, pos.x, pos.z);
        fdParticleSetCallback(effect, fdRetreatUpdateSpark);
        fdParticleSetAnimation(effect, ANIM_PARTICLE_TWINKLE);
        fdSpriteSetAnimationColorModesStub(effect->sprite, slRandomBelow(7));
        scale          = (slRandom() >> 1) + toFIXED(6) / 5; // 1.2 to 1.7
        effect->scaleY = scale;
        effect->scaleX = scale;
        slSynch(1);
        i++;
        effect++;
    } while (i < PSYNERGY_EFFECT_SLOT_COUNT);
    slSynch(70);

    // The flying particles vanish once they arrive.
    i      = 0;
    effect = effects;
    do
    {
        if (effect->active != 0)
            effect->state = RETREAT_PARTICLE_LAST_FLIGHT;
        i++;
        effect++;
    } while (i < PSYNERGY_EFFECT_SLOT_COUNT);
    slSynch(40);
    fdPsynergyFadeFromCastColor();
    actor->scaleX  = 0;
    actor->y.fixed = actor->groundHeight;
    slSynch(10);
}
