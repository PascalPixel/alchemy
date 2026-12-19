// Carry: two hands lift the target, move it with the d-pad and drop it, or
// crash together when cast at nothing.

#include "../script_commands_internal.h"
#include "../psynergy_hands.h"
#include "battle/battle.h"
#include "field/field.h"
#include "field/field_psynergy_state.h"
#include "field/map_grid.h"
#include "field/scene_tables.h"
#include "field/sprite.h"
#include "macros.h"

// The sparkles Carry throws out as it drops its target.
#define CARRY_SHARDS 20

// Event while Carry holds its target: drops one particle a tick round the
// lifted actor, 8 to 24 pixels above it and 0 to 48 pixels away in a random
// direction (fdEffectInitFallingFragment).
void fdEffectSpawnFallingParticles(void)
{
    ACTOR  *liftedActor;
    VECTOR3 pos;
    ACTOR  *fragment;
    Uint32  radius;

    liftedActor =
        ((FIELD_EFFECT_STATE *)RamHeapSlots->fieldEffectState)->target;
    pos.x  = liftedActor->x.fixed;
    pos.y  = liftedActor->y.fixed - slRandom() * 16 + toFIXED(24);
    pos.z  = liftedActor->z.fixed;

    radius = slRandom() * 3;
    slVectorAddPolarOffset(radius * 16, slRandom(), &pos);

    fragment = fdActorSpawn(SPRITE_SPARKLE, pos.x, pos.y, pos.z);
    fdEffectInitFallingFragment(fragment);
}

void                     fdEffectSpawnRadialParticleRing(ACTOR *actor);

// The collision at position for the actor standing 16 pixels higher.
static __inline__ Sint32 fdActorProbeRaised(ACTOR *actor, VECTOR3 *pos)
{
    Sint32 hit;

    actor->groundHeight += toFIXED(16);
    hit                  = fdMapGridCheckCollisionStub(actor, pos);
    actor->groundHeight -= toFIXED(16);
    return hit;
}

// When Carry is cast on a target, two hands lift it to 24 pixels above the
// ground; the d-pad moves it 16 pixels at a time and A, B, L or R drops it
// where it is.
void fdPsynergySteerLiftedTarget(Sint32 targetId)
{
    FIELD_EFFECT_STATE *state;
    ACTOR              *src;
    ACTOR              *target;
    UNUSED ACTOR       *shards[CARRY_SHARDS];
    VECTOR3             pos;
    ACTOR              *anchors[2];
    ACTOR              *actor;
    ACTOR              *right;
    Sint32              i;
    Sint32              angle;
    Sint32              magnitude;

    state  = RamHeapSlots->fieldEffectState;
    src    = state->caster;
    target = state->target;
    if (target == NULL)
        return;
    fdPsynergyFadeToCastColor();
    src->watchedActor = (union FIELD_OBJECT *)target;
    fdActorStartScriptStub(src, FieldEffectSourceHoldScript);
    SET_POSITION(&pos, state->x, state->y + toFIXED(16), state->z);
    actor = fdEffectSpawnCarryHand(
        pos.x + toFIXED(32), pos.y, pos.z, DEGtoANG(180));
    anchors[0] = actor;
    right      = fdEffectSpawnCarryHand(pos.x - toFIXED(32), pos.y, pos.z, 0);
    anchors[1] = right;
    if (anchors[0] == NULL || right == NULL)
    {
        fdPsynergyFadeFromCastColor();
        return;
    }
    slSynch(15);
    SET_POSITION(
        &pos, target->x.fixed, target->y.fixed + toFIXED(16), target->z.fixed);
    fdActorSetMoveTargetStub(actor, pos.x + toFIXED(16), pos.y, pos.z);
    fdActorSetMoveTargetStub(right, pos.x - toFIXED(16), pos.y, pos.z);
    fdActorWaitForMoveStub(actor);
    fdActorWaitForMoveStub(right);
    actor->x.fixed   = pos.x + toFIXED(16);
    actor->velocityX = 0;
    right->x.fixed   = pos.x - toFIXED(16);
    right->velocityX = 0;
    target->update   = fdActorCycleSpriteColors;
    slSetEvent(fdEffectSpawnFallingParticles, EVENT_PASS_TICK);
    slSoundPlayStub(SE_PSYNERGY_START);
    target->motionFlags = ACTOR_FLOATS;
    fdActorSetSpriteFlagsStub(target, 0);
    if (anchors[0] != NULL && anchors[1] != NULL)
    {
        while (target->y.fixed - target->groundHeight <= toFIXED(24))
        {
            actor->y.fixed  += toFIXED(3) / 8;
            right->y.fixed  += toFIXED(3) / 8;
            target->y.fixed += toFIXED(3) / 8;
            slSynch(1);
        }
    }
    anchors[0]->speedLimit   = toFIXED(4);
    anchors[0]->acceleration = toFIXED(1) / 2;
    anchors[1]->speedLimit   = toFIXED(4);
    anchors[1]->acceleration = toFIXED(1) / 2;
    target->speedLimit       = toFIXED(2) / 5;
    target->acceleration     = toFIXED(1) / 5;
    target->steeringFlags    = 0;
    target->layer            = MAPGRID_LAYER_OVERHEAD;
    for (;;)
    {
        slSynch(1);
        if ((PerWork.push & (KEY_A | KEY_B | KEYS_SHOULDERS)) != 0)
            break;
        angle = (Uint16)fdInputGetDpadAngle(PerWork.data);
        if (angle == DPAD_ANGLE_NONE)
        {
            SET_POSITION(&pos,
                         target->x.fixed,
                         target->y.fixed + toFIXED(16),
                         target->z.fixed);
            fdActorSetMoveTargetStub(
                anchors[0], pos.x + toFIXED(16), pos.y, pos.z);
            fdActorSetMoveTargetStub(
                anchors[1], pos.x - toFIXED(16), pos.y, pos.z);
            fdActorSelectAnimationStub(anchors[0], 1);
            fdActorSelectAnimationStub(anchors[1], 1);
            continue;
        }
        SET_POSITION(&pos,
                     target->x.fixed,
                     target->y.fixed + toFIXED(16),
                     target->z.fixed);
        slVectorAddPolarOffset(toFIXED(2), angle, &pos);
        fdActorSetMoveTargetStub(anchors[0], pos.x + toFIXED(16), pos.y, pos.z);
        fdActorSetMoveTargetStub(anchors[1], pos.x - toFIXED(16), pos.y, pos.z);
        fdActorWaitForMoveStub(anchors[0]);
        fdActorWaitForMoveStub(anchors[1]);
        SET_POSITION(
            &pos, target->x.fixed, target->groundHeight, target->z.fixed);
        slVectorAddPolarOffset(toFIXED(16), angle, &pos);
        i = fdActorScriptCheckOverlapStub(target, &pos);
        // Blocked by an actor or by the ground: the hands strain and a buzz
        // sounds.
        if (i != 0)
            goto blocked;
        if (fdActorProbeRaised(target, &pos) > 0)
        {
        blocked:
            fdActorSelectAnimationStub(anchors[0], 4);
            fdActorSelectAnimationStub(anchors[1], 4);
            if ((TickCount & 15) == 0)
                slSoundPlayStub(SE_MENU_ERROR);
            continue;
        }
        {
            ACTOR *second;
            FIXED  x;
            FIXED  z;

            slSoundPlayStub(SE_NOTE_HIGH);
            x = pos.x;
            z = pos.z;
            fdActorSelectAnimationStub(anchors[0], 4);
            fdActorSelectAnimationStub(anchors[1], 4);
            slSynch(15);
            target->paused       = 0;
            target->speedLimit   = toFIXED(1) / 5;
            target->acceleration = toFIXED(1) / 5;
            fdActorSetMoveTargetStub(target, pos.x, pos.y, pos.z);
            anchors[0]->speedLimit   = toFIXED(1) / 5;
            anchors[0]->acceleration = toFIXED(1) / 5;
            second                   = anchors[1];
            second->speedLimit       = toFIXED(1) / 5;
            second->acceleration     = toFIXED(1) / 5;
            fdActorSetMoveTargetStub(
                anchors[0], pos.x + toFIXED(16), pos.y, pos.z);
            fdActorSetMoveTargetStub(second, pos.x - toFIXED(16), pos.y, pos.z);
            fdActorWaitForMoveStub(target);
            target->x.fixed   = x;
            target->z.fixed   = z;
            target->velocityX = 0;
            target->velocityZ = 0;
            slSynch(10);
            break;
        }
    }
    fdActorSelectAnimationStub(anchors[0], 4);
    fdActorSelectAnimationStub(anchors[1], 4);
    slCloseEvent(fdEffectSpawnFallingParticles);
    slSoundPlayStub(SE_CLICK);
    slSynch(15);
    slSoundPlayStub(SE_CLICK);
    slSynch(15);
    SET_POSITION(
        &pos, target->x.fixed, target->y.fixed + toFIXED(16), target->z.fixed);
    for (i = 0; i < CARRY_SHARDS; i++)
    {
        actor     = fdActorSpawn(SPRITE_SPARKLE, pos.x, pos.y, pos.z);
        // DEAD: nothing reads the shards back; the ROM keeps the stores.
        shards[i] = actor;
        if (actor != NULL)
        {
            fdActorStartScriptStub(actor, FieldEffectFragmentScript);
            actor->speedLimit   = slRandom() + toFIXED(2);
            actor->acceleration = toFIXED(2);
            actor->motionFlags  = 0;
            magnitude           = slRandom() * 24 + toFIXED(8);
            fdActorSetTargetPosFromMagnitudeAngle(actor, magnitude, slRandom());
        }
    }
    slSoundPlayStub(SE_PSYNERGY_SPARKLE);
    fdActorReleaseStub(anchors[0]);
    fdActorReleaseStub(anchors[1]);
    fdActorSetSpriteColorModeStub(target, state->savedPalette);
    fdActorStartScriptStub(target, state->savedScript);
    target->update      = state->savedCallback;
    target->motionFlags = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    target->velocityY   = toFIXED(10);
    target->bounce      = toFIXED(1) / 5;
    target->layer       = MAPGRID_LAYER_GROUND;
    src->update         = NULL;
    fdActorSetSpriteColorModeStub(src, SPRITE_COLOR_NORMAL);
    if ((Sint8)state->sceneVariant != 0)
    {
        for (i = 0; i < 90 && target->velocityY >= 0; i++)
            slSynch(1);
        slSynch(1);
        for (i = 0; i < 90 && target->velocityY < 0; i++)
            slSynch(1);
        fdEffectSpawnRadialParticleRing(target);
        fdPsynergyFadeFromCastColor();
        slSynch(30);
    }
    else
    {
        fdPsynergyFadeFromCastColor();
    }
}

#undef CARRY_SHARDS

// Carry cast with no target: two hands appear 32 pixels to either side of the
// spot, close 24 pixels in and meet with a crash that scatters
// CLAP_SPARKLE_COUNT sparkles, then vanish.
void fdPsynergyCarry(void)
{
    FIELD_EFFECT_STATE *state;
    ACTOR              *actor;
    ACTOR              *pair[2];
    VECTOR3             pos;
    ACTOR             **hand;
    Sint32              n;
    FIXED               distance;

    state = RamHeapSlots->fieldEffectState;
    fdPsynergyFadeToCastColor();
    SET_POSITION(&pos, state->x, state->y + toFIXED(16), state->z);
    pair[0] =
        fdEffectSpawnCarryHand(pos.x + toFIXED(32), pos.y, pos.z, FACING_WEST);
    pair[1] =
        fdEffectSpawnCarryHand(pos.x - toFIXED(32), pos.y, pos.z, FACING_EAST);

    slSynch(15);
    hand = pair;
    for (n = 0; n < 2; n++)
    {
        actor = *hand++;
        if (actor != 0)
            fdActorSetTargetPosFromMagnitudeAngle(
                actor, toFIXED(24), actor->facing);
    }

    fdActorWaitForMoveStub(pair[0]);
    slSoundPlayStub(SE_HEAVY_IMPACT);
    for (n = 0; n < CLAP_SPARKLE_COUNT; n++)
    {
        SET_POSITION(&pos, state->x, state->y + toFIXED(16), state->z);
        actor = fdActorSpawn(SPRITE_SPARKLE, pos.x, pos.y, pos.z);
        if (actor != 0)
        {
            fdActorStartScriptStub(actor, FieldEffectFragmentScript);
            actor->speedLimit   = slRandom() + toFIXED(2);
            actor->acceleration = toFIXED(2);
            actor->motionFlags  = 0;
            distance            = slRandom() * 24 + toFIXED(8);
            fdActorSetTargetPosFromMagnitudeAngle(actor, distance, slRandom());
        }
    }

    fdActorReleaseStub(pair[0]);
    fdActorReleaseStub(pair[1]);
    fdPsynergyFadeFromCastColor();
}

// Spawns a hand (SPRITE_MOVE_HAND) with the item break sound and grows it,
// spinning 1/8 turn a tick, from a quarter to full size over 24 ticks; angle is
// the way it faces once grown.
ACTOR *fdEffectSpawnCarryHand(Sint32 x, Sint32 y, Sint32 z, Sint32 angle)
{
    ACTOR *actor;
    FIXED  scale;

    slSoundPlayStub(SE_ITEM_BREAK);
    actor = fdActorSpawn(SPRITE_MOVE_HAND, x, y, z);
    if (actor != NULL)
    {
        actor->scaleY        = toFIXED(1) / 4;
        actor->scaleX        = toFIXED(1) / 4;
        actor->speedLimit    = toFIXED(3);
        actor->acceleration  = toFIXED(3);
        actor->steeringFlags = 0;
        fdActorSelectAnimationStub(actor, MOVE_HAND_ANIMATION_OPEN);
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
