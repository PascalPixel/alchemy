// Lift: lifting a target with two hands and the heavy impact burst.

#include "../script_commands_internal.h"
#include "../psynergy_effects.h"
#include "../psynergy_hands.h"
#include "battle/battle.h"
#include "field/field_psynergy_state.h"
#include "field/scene_tables.h"
#include "field/sprite.h"
#include "macros.h"

// A hand appears 32 pixels to either side, each moves 14 pixels in, and they
// lift the target 32 pixels with them.
void fdPsynergyLiftOnTarget(Sint32 targetId)
{
    FIELD_EFFECT_STATE *effectState;
    ACTOR              *caster;
    void               *child;
    void               *anchors[2];
    FIXED               pos[3];
    Sint32              x;
    FIXED               y;
    Sint32              z;
    Sint32              index;
    Sint32              startY;

    effectState = RamHeapSlots->fieldEffectState;
    child       = effectState->target;
    caster      = effectState->caster;
    if (child == 0)
        return;

    fdPsynergyFadeToCastColor();
    caster->watchedActor = child;
    fdActorStartScriptStub(caster, FieldEffectSourceHoldScript);

    x          = effectState->x;
    pos[0]     = x;
    y          = effectState->y + toFIXED(16);
    pos[1]     = y;
    z          = effectState->z;
    pos[2]     = z;
    anchors[0] = fdEffectSpawnLiftHand(x + toFIXED(32), y, z, FACING_WEST);
    anchors[1] = fdEffectSpawnLiftHand(
        pos[0] - toFIXED(32), pos[1], pos[2], FACING_EAST);

    slSynch(15);
    for (index = 0; index < 2; index++)
    {
        void *anchor = anchors[index];
        if (anchor != 0)
            fdActorSetTargetPosFromMagnitudeAngle(
                anchor, toFIXED(14), ((ACTOR *)anchor)->facing);
    }

    fdActorWaitForMoveStub(anchors[0]);
    ((EFFECT_CHILD *)child)->callback =
        (void (*)(void))fdActorCycleSpriteColors;
    slSoundPlayStub(SE_PSYNERGY_START);
    ((EFFECT_CHILD *)child)->flags = 4;

    startY                         = ((EFFECT_CHILD *)child)->y;
    if (anchors[0] != 0 && anchors[1] != 0 && startY <= startY + toFIXED(32))
    {
        do
        {
            ((ACTOR *)anchors[0])->y.fixed += toFIXED(1) / 4;
            ((ACTOR *)anchors[1])->y.fixed += toFIXED(1) / 4;
            ((EFFECT_CHILD *)child)->y     += toFIXED(1) / 4;
            slSynch(1);
        } while (((EFFECT_CHILD *)child)->y <= startY + toFIXED(32));
    }

    fdEffectBurstHand(anchors[0]);
    fdEffectBurstHand(anchors[1]);
    fdPsynergyFadeFromCastColor();
}

// Lift cast with no target: two hands appear 32 pixels to either side of the
// spot, close 24 pixels in and meet with a crash that scatters
// CLAP_SPARKLE_COUNT sparkles, then vanish.
void fdPsynergyLift(void)
{
    FIELD_EFFECT_STATE *state;
    ACTOR              *object;
    ACTOR              *pair[2];
    VECTOR3             pos;
    ACTOR             **walk;
    Sint32              n;
    FIXED               distance;

    state = RamHeapSlots->fieldEffectState;
    fdPsynergyFadeToCastColor();
    SET_POSITION(&pos, state->x, state->y + toFIXED(16), state->z);
    pair[0] =
        fdEffectSpawnLiftHand(pos.x + toFIXED(32), pos.y, pos.z, DEGtoANG(180));
    pair[1] = fdEffectSpawnLiftHand(pos.x - toFIXED(32), pos.y, pos.z, 0);

    slSynch(15);
    walk = pair;
    for (n = 0; n < 2; n++)
    {
        object = *walk++;
        if (object != 0)
            fdActorSetTargetPosFromMagnitudeAngle(
                object, toFIXED(24), object->facing);
    }

    fdActorWaitForMoveStub(pair[0]);
    slSoundPlayStub(SE_HEAVY_IMPACT);
    for (n = 0; n < CLAP_SPARKLE_COUNT; n++)
    {
        SET_POSITION(&pos, state->x, state->y + toFIXED(16), state->z);
        object = fdActorSpawn(SPRITE_SPARKLE, pos.x, pos.y, pos.z);
        if (object != 0)
        {
            fdActorStartScriptStub(object, FieldEffectFragmentScript);
            object->speedLimit   = slRandom() + toFIXED(2);
            object->acceleration = toFIXED(2);
            object->motionFlags  = 0;
            distance             = slRandom() * 24 + toFIXED(8);
            fdActorSetTargetPosFromMagnitudeAngle(object, distance, slRandom());
        }
    }

    fdActorReleaseStub(pair[0]);
    fdActorReleaseStub(pair[1]);
    fdPsynergyFadeFromCastColor();
}

// Spawns one of Lift's hands (SPRITE_MOVE_HAND) and grows it from a quarter to
// full size, an eighth of a turn a tick, then faces it to angle.
ACTOR *fdEffectSpawnLiftHand(Sint32 x, Sint32 y, Sint32 z, Sint32 angle)
{
    ACTOR *actor;
    Sint32 scale;

    slSoundPlayStub(SE_ITEM_BREAK);
    actor = fdActorSpawn(SPRITE_MOVE_HAND, x, y, z);
    if (actor != NULL)
    {
        actor->scaleX = actor->scaleY = toFIXED(1) / 4;
        actor->acceleration = actor->speedLimit = toFIXED(3);
        ((SPR *)actor->sprite)->image.priority  = 0;
        fdActorSelectAnimationStub(actor, MOVE_HAND_ANIMATION_GRIP);
        scale = actor->scaleX;
        if (scale < toFIXED(1))
        {
            do
            {
                scale         += toFIXED(1) / 32;
                actor->scaleY  = scale;
                actor->scaleX  = scale;
                actor->facing += DEGtoANG(45);
                slSynch(1);
                scale = actor->scaleX;
            } while (scale < toFIXED(1));
        }
        actor->facing = angle;
    }
    return actor;
}

// Field effect sprite callback of Force's particles (OUT_AND_BACK_STATE): each
// flies 25 pixels from where it appeared, then back to a point 8 pixels toward
// the caster's facing from 16 pixels above it, on screen, give or take 4
// pixels, and is freed on arrival.
void fdEffectUpdateRadialBurst(FIELD_PARTICLE *effect)
{
    // OUT_AND_BACK_FLYING_OUT must enter OUT_AND_BACK_AIM_BACK immediately.
    FIELD_EFFECT_STATE *effectState = RamHeapSlots->fieldEffectState;
    VECTOR3             pos;
    Sint32              state;

again:
    state = effect->state;
    if (state == OUT_AND_BACK_AIM_OUT)
    {
        // 25 pixels from the origin, in a random direction.
        pos.x = effect->originX;
        pos.z = effect->originZ;
        slVectorAddPolarOffset(toFIXED(25), (Uint16)slRandom(), &pos);
        effect->targetX         = pos.x;
        effect->targetZ         = pos.z;
        effect->acceleration    = toFIXED(3);
        effect->speedMax        = toFIXED(3);
        effect->turnStepLimited = 0;
        effect->state++;
        return;
    }

    if (state == OUT_AND_BACK_FLYING_OUT)
    {
        // On arrival, go straight on.
        if (fdParticleHasPendingTarget(effect) == 0)
        {
            effect->state++;
            goto again;
        }
        return;
    }

    if (state == OUT_AND_BACK_AIM_BACK)
    {
        // 8 pixels toward effectState->angle from 16 pixels above the main
        // actor, on screen, give or take 4 pixels.
        ACTOR *caster = effectState->caster;

        pos.x         = caster->x.fixed;
        pos.y         = caster->y.fixed + toFIXED(16);
        pos.z         = caster->z.fixed;
        slVectorAddPolarOffset(toFIXED(8), effectState->angle, &pos);
        fdCameraWorldToScreen(&pos);
        slVectorAddPolarOffset(toFIXED(4), slRandom(), &pos);
        effect->targetX         = pos.x;
        effect->targetZ         = pos.z;
        effect->turnStepMax     = TRIG_TURN / 32;
        effect->turnStepLimited = 1;
        effect->state++;
        return;
    }

    if (state == OUT_AND_BACK_FLYING_BACK
        && fdParticleHasPendingTarget(effect) == 0)
        fdParticleFree(effect);
}

#define IMPACT_SHARDS 12

// A heavy impact, as The Broken Seal's: an actor placed below the source for a
// moment, scattering IMPACT_SHARDS shards from it.
Sint32 fdEffectSpawnHeavyImpact(ACTOR *src)
{
    VECTOR3 pos;
    ACTOR  *impact;
    ACTOR  *fragment;
    Sint32  fragmentIndex;

    slSoundPlayStub(SE_HEAVY_IMPACT);
    pos.x  = src->x.fixed;
    pos.y  = src->y.fixed;
    pos.z  = src->z.fixed;
    impact = fdActorSpawn(SPRITE_STAR_BURST, pos.x, pos.y - toFIXED(32), pos.z);
    if (impact != NULL)
    {
        impact->motionFlags = 0;
        impact->wait        = 20;
        fdActorStartScriptStub(impact, FieldEffectReleaseScript);
    }

    // Shards: 1 to 2 pixels a tick, 8 to 32 pixels in a random direction.
    for (fragmentIndex = 0; fragmentIndex < IMPACT_SHARDS; fragmentIndex++)
    {
        fragment = fdActorSpawn(SPRITE_SPARKLE, pos.x, pos.y, pos.z);
        if (fragment != NULL)
        {
            fdActorStartScriptStub(fragment, FieldEffectFragmentScript);
            fragment->speedLimit   = slRandom() + toFIXED(1);
            fragment->acceleration = toFIXED(1);
            fragment->motionFlags  = 0;
            fdActorSetTargetPosFromMagnitudeAngle(
                fragment, slRandom() * 24 + toFIXED(8), slRandom());
        }
    }
    return 0;
}
