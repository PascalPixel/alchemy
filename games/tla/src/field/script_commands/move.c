// Move: steering a pushed target with the +Control Pad and the Move hand.

#include "../script_commands_internal.h"
#include "../psynergy_hands.h"
#include "battle/battle.h"
#include "field/field.h"
#include "field/field_engine_script.h"
#include "field/field_psynergy_state.h"
#include "field/scene_tables.h"
#include "macros.h"

// The way the +Control Pad points, in four ways: FACING_EAST to FACING_NORTH,
// or DPAD_ANGLE_NONE when none or a diagonal is held.
Sint32 fdInputGetDpadAngle(Uint32 unused)
{
    // Indexed by the right, left, up and down bits.
    return InputDpadAngles[DPAD_INDEX(PerWork.data)];
}

// The way the +Control Pad points, in eight ways, or DPAD_ANGLE_NONE.
Uint16 fdInputGetDpadAngleEightWay(void)
{
    INPUT_STATE  *input = &PerWork;
    const Uint16 *words = InputDpadAnglesEightWay;

    return *(Uint16 *)((Uint8 *)words + (DPAD_INDEX(input->data) << 1));
}

// Per-tick update of Move's hand: turns it toward the actor it watches, at most
// 1/16 turn a tick, and sheds a particle (SPRITE_SPARKLE) round it.
void fdEffectUpdateMoveHand(ACTOR *src)
{
    ACTOR  *target;
    VECTOR3 pos;
    ACTOR  *fragment;
    Sint32  turn;
    Sint32  radius;

    target = (ACTOR *)src->watchedActor;
    if (target != 0)
    {
        FIXED dx = target->x.fixed - src->x.fixed;
        FIXED dz = target->z.fixed - src->z.fixed;

        if (dx != 0 || dz != 0)
        {
            turn = (Sint16)(slAtan(dz, dx) - src->facing);
            if (turn > FACING_STEP)
                turn = FACING_STEP;
            if (turn < -FACING_STEP)
                turn = -FACING_STEP;
            src->facing += turn;
        }
        // ACTOR_FACES_MOTION off: its motion must not undo the turn.
        src->steeringFlags = 0;
    }

    // The particle starts 8 to 24 pixels lower and up to 48 pixels away in a
    // random direction.
    pos.x    = src->x.fixed;
    pos.y    = src->y.fixed - (slRandom() << 4) - toFIXED(8);
    pos.z    = src->z.fixed;
    radius   = slRandom() * 3;
    radius <<= 4;
    slVectorAddPolarOffset(radius, slRandom(), &pos);

    fragment = fdActorSpawn(SPRITE_SPARKLE, pos.x, pos.y, pos.z);
    fdEffectInitFallingFragment(fragment);
}

struct PENDING_CUE;

// When Move is cast on a target, the pushing hand appears beside it and pushes
// it 16 pixels the way the d-pad points, for as long as the player pushes; A,
// B, L or R end it.
void fdPsynergySteerPushedTarget(Sint32 unused)
{
    VECTOR3             pos;
    VECTOR3             beyond;
    FIELD_EFFECT_STATE *scene  = RamHeapSlots->fieldEffectState;
    ACTOR              *user   = scene->caster;
    ACTOR              *target = scene->target;
    ACTOR              *pusher;
    ACTOR              *hit;
    FIXED               x;
    FIXED               z;
    Sint32              angle = (Uint16)scene->angle + DEGtoANG(180);
    Sint32              moved = 0;
    Sint32              direction;
    Sint32              metatileX;
    Sint32              metatileZ;
    Sint32              (*callback)(void);
    Uint8               savedLayer = target->layer;
    PENDING_CUE        *event;
    Sint32              pushed = 0;
    const Uint8        *modes;

    if (target == NULL)
        return;
    fdPsynergyFadeToCastColor();
    user->watchedActor = (union FIELD_OBJECT *)target;
    fdActorStartScriptStub(user, FieldEffectSourceHoldScript);
    pusher = fdEffectSpawnMoveHand(user);
    if (pusher == NULL)
    {
        fdPsynergyFadeFromCastColor();
        return;
    }

    event                = fdFindPsynergyCue(PSYNERGY_CUE(PSYNERGY_PHASE_ACTS),
                              scene->fieldPsynergy,
                              fdSelectPsynergyTarget(scene->fieldPsynergy));
    pusher->watchedActor = (union FIELD_OBJECT *)target;
    SET_POSITION(
        &pos, target->x.fixed, target->y.fixed + toFIXED(16), target->z.fixed);
    slVectorAddPolarOffset(toFIXED(16), angle, &pos);
    fdActorSetMoveTargetStub(pusher, pos.x, pos.y, pos.z);
    fdEffectGrowHandAndWait(pusher);
    pusher->speedLimit    = toFIXED(4);
    pusher->acceleration  = toFIXED(1) / 2;
    pusher->motionFlags   = ACTOR_FLOATS;
    target->update        = (OBJECT_UPDATE)fdActorCycleSpriteColors;
    target->speedLimit    = toFIXED(2) / 5;
    target->acceleration  = toFIXED(1) / 5;
    target->steeringFlags = moved;
    target->layer         = 2;
    while (1)
    {
        slSynch(1);
        if ((Sint8)scene->mode == 0
            && (PerWork.push & (KEY_A | KEY_B | KEYS_SHOULDERS)))
            break;

        direction = (Uint16)fdInputGetDpadAngle(PerWork.data);
        // A scene's hook gives the way to push in place of the d-pad, or
        // DPAD_ANGLE_NONE to stop.
        callback  = (Sint32 (*)(void))scene->finishCallback;
        if (callback != NULL)
        {
            direction = callback();
            if (direction == DPAD_ANGLE_NONE)
                break;
        }
        else if (direction == DPAD_ANGLE_NONE)
        {
            SET_POSITION(&pos,
                         target->x.fixed,
                         target->y.fixed + toFIXED(16),
                         target->z.fixed);
            slVectorAddPolarOffset(toFIXED(16), angle, &pos);
            fdActorSetMoveTargetStub(pusher, pos.x, pos.y, pos.z);
            fdActorSelectAnimationStub(pusher, MOVE_HAND_ANIMATION_OPEN);
            pusher->velocityX = 0;
            pusher->velocityY = 0;
            pusher->velocityZ = 0;
            continue;
        }

        SET_POSITION(&pos,
                     target->x.fixed,
                     target->y.fixed + toFIXED(16),
                     target->z.fixed);
        slVectorAddPolarOffset(toFIXED(16), angle, &pos);
        slVectorAddPolarOffset(toFIXED(2), direction, &pos);
        fdActorSetMoveTargetStub(pusher, pos.x, pos.y, pos.z);
        fdActorWaitForMoveStub(pusher);
        SET_POSITION(&pos, target->x.fixed, target->y.fixed, target->z.fixed);
        slVectorAddPolarOffset(toFIXED(16), direction, &pos);
        SET_POSITION(
            &beyond, target->x.fixed, target->y.fixed, target->z.fixed);
        slVectorAddPolarOffset(toFIXED(32), direction, &beyond);
        if (fdMapGridCheckCollisionStub(target, &pos) > 0)
        {
            fdActorSelectAnimationStub(pusher, MOVE_HAND_ANIMATION_FLEX);
            if ((TickCount & 15) == 0)
                slSoundPlayStub(SE_MENU_ERROR);
            continue;
        }
        hit = fdActorScriptFindOverlappingActorStub(target, &pos);
        if (hit != NULL)
        {
            if (hit != user)
            {
                fdActorSelectAnimationStub(pusher, MOVE_HAND_ANIMATION_FLEX);
                if ((TickCount & 15) == 0)
                    slSoundPlayStub(SE_MENU_ERROR);
                continue;
            }
            metatileX = user->x.fixed & FIELD_METATILE_MASK;
            metatileZ = user->z.fixed & FIELD_METATILE_MASK;
            if (metatileX == (pos.x & FIELD_METATILE_MASK)
                && metatileZ == (pos.z & FIELD_METATILE_MASK))
            {
                fdActorSelectAnimationStub(pusher, MOVE_HAND_ANIMATION_FLEX);
                if ((TickCount & 15) == 0)
                    slSoundPlayStub(SE_MENU_ERROR);
                continue;
            }
            if (metatileX == (beyond.x & FIELD_METATILE_MASK)
                && metatileZ == (beyond.z & FIELD_METATILE_MASK))
            {
                if (fdMapGridGetTerrainKindStub(user->layer, beyond.x, beyond.z)
                    != 0)
                {
                    fdActorSelectAnimationStub(pusher,
                                               MOVE_HAND_ANIMATION_FLEX);
                    if ((TickCount & 15) == 0)
                        slSoundPlayStub(SE_MENU_ERROR);
                    continue;
                }
                moved = 1;
            }
        }

        slSoundPlayStub(SE_NOTE_HIGH);
        pushed = 1;
        x      = pos.x;
        z      = pos.z;
        modes  = MoveHandPushPoses;
        // The hand's pose for the quarter turn between its side and the push.
        fdActorSelectAnimationStub(
            pusher, modes[(Uint16)(angle - direction) / (TRIG_TURN / 4)]);
        slSynch(15);
        target->paused       = 0;
        target->speedLimit   = toFIXED(1) / 5;
        target->acceleration = toFIXED(1) / 5;
        fdActorSetMoveTargetStub(target, pos.x, pos.y, pos.z);
        pusher->motionFlags  = 0;
        pusher->speedLimit   = toFIXED(1) / 5;
        pusher->acceleration = toFIXED(1) / 5;
        slVectorAddPolarOffset(toFIXED(16), direction, &pos);
        fdActorSetMoveTargetStub(pusher, pos.x, pos.y + toFIXED(16), pos.z);
        if (moved == 1)
        {
            fdActorGetById(scene->casterId)->steeringFlags &=
                ~ACTOR_FACES_MOTION;
            user->speedLimit   = toFIXED(1) / 5;
            user->acceleration = toFIXED(1) / 5;
            fdActorSetMoveTargetStub(user, beyond.x, beyond.y, beyond.z);
        }
        fdActorWaitForMoveStub(target);
        if (event == NULL)
        {
            target->x.fixed   = x;
            target->z.fixed   = z;
            target->velocityX = 0;
            target->velocityZ = 0;
        }
        break;
    }

    target->layer = savedLayer;
    fdActorSetSpriteColorModeStub(target, scene->savedPalette);
    fdActorStartScriptStub(target, scene->savedScript);
    target->update = (OBJECT_UPDATE)scene->savedCallback;
    if (pushed)
    {
        pusher->update = NULL;
        fdActorSelectAnimationStub(pusher, MOVE_HAND_ANIMATION_FLEX);
        fdActorSetPosAndResetMotionStub(
            pusher, pusher->x.fixed, pusher->y.fixed, pusher->z.fixed);
        fdRunPsynergyScript(event, scene->casterId, scene->targetId);
    }
    fdBattleEffectStopMainActor();
    if (moved == 1)
    {
        fdActorGetById(scene->casterId)->steeringFlags |= ACTOR_FACES_MOTION;
    }
    fdPsynergyFadeFromCastColor();
    fdEffectBurstHand(pusher);
}

// Field effect sprite callback of a particle that flies 30 pixels out from
// where it started, comes back and is freed.
void fdEffectUpdateOutAndBack(FIELD_PARTICLE *effect)
{
    VECTOR3 pos;
    Sint32  state;

next_state:
    state = effect->state;
    if (state == OUT_AND_BACK_AIM_OUT)
    {
        Uint32 angle;

        pos.x = effect->originX;
        pos.z = effect->originZ;
        angle = slRandom();
        slVectorAddPolarOffset(toFIXED(30), (Uint16)angle, &pos);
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
        if (fdParticleHasPendingTarget(effect) == 0)
        {
            effect->state++;
            goto next_state;
        }
        return;
    }

    if (state == OUT_AND_BACK_AIM_BACK)
    {
        effect->targetX         = effect->originX;
        effect->targetZ         = effect->originZ;
        effect->turnStepMax     = TRIG_TURN / 64;
        effect->turnStepLimited = 1;
        effect->state++;
        return;
    }

    if (state == OUT_AND_BACK_FLYING_BACK
        && fdParticleHasPendingTarget(effect) == 0)
        fdParticleFree(effect);
}

// When Move is cast with no target, the hand appears beside the caster for 30
// ticks and then turns into particles.
void fdPsynergyMove(void)
{
    // LEFTOVER(frame): an unused local the ROM's frame reserves and never
    // * touches.
    UNUSED Sint32       state[3];
    FIELD_EFFECT_STATE *scene;
    void               *object;

    scene  = RamHeapSlots->fieldEffectState;
    object = scene->caster;

    fdPsynergyFadeToCastColor();
    object = fdEffectSpawnMoveHand(object);
    fdEffectGrowHandAndWait(object);
    if (object != 0)
    {
        fdActorSelectAnimationStub(object, MOVE_HAND_ANIMATION_FLEX);
        slSynch(30);
    }
    fdPsynergyFadeFromCastColor();
    fdEffectBurstHand(object);
}

// Move's hand appears at a quarter size 16 pixels above the caster, with a
// crack and eight sparkles that scatter from it, and sets out 16 pixels the way
// the caster faces, to the nearest quarter turn.
void *fdEffectSpawnMoveHand(void *object)
{
    ACTOR *src = object;
    ACTOR *parent;
    ACTOR *child;
    Sint32 angle;
    FIXED  radius;
    FIXED  speed;
    Sint32 fragmentIndex;
    Uint32 spread;
    Uint32 jitter;

    angle  = (src->facing + DEGtoANG(45)) & TRIG_TURN * 3 / 4;
    parent = fdActorSpawn(SPRITE_MOVE_HAND,
                          src->x.fixed,
                          src->y.fixed + toFIXED(16),
                          src->z.fixed);
    if (parent == 0)
        return 0;
    parent->scaleY       = toFIXED(1) / 4;
    parent->scaleX       = toFIXED(1) / 4;
    parent->update       = fdEffectUpdateMoveHand;
    parent->speedLimit   = toFIXED(2);
    parent->acceleration = toFIXED(2);
    parent->motionFlags  = 0;
    fdActorSelectAnimationStub(parent, MOVE_HAND_ANIMATION_GRIP);
    fdActorSetTargetPosFromMagnitudeAngle(parent, toFIXED(16), angle);

    for (fragmentIndex = 0; fragmentIndex < 8; fragmentIndex++)
    {
        child = fdActorSpawn(SPRITE_SPARKLE,
                             src->x.fixed,
                             src->y.fixed + toFIXED(16),
                             src->z.fixed);
        if (child != 0)
        {
            fdActorStartScriptStub(child, FieldEffectFragmentScript);
            speed               = slRandom() + toFIXED(1);
            child->acceleration = toFIXED(1);
            child->speedLimit   = speed;
            child->motionFlags  = ACTOR_FALLS;
            child->gravity      = toFIXED(1) / 50;
            spread              = slRandom();
            child->velocityY    = spread - slRandom();
            radius              = slRandom() * 24 + toFIXED(8);
            jitter              = slRandom();
            fdActorSetTargetPosFromMagnitudeAngle(
                child, radius, ((jitter - slRandom()) >> 3) + src->facing);
        }
    }
    slSoundPlayStub(SE_ITEM_BREAK);
    return parent;
}

// Grows a hand to full size at once and waits for it to reach where it is
// going.
void fdEffectGrowHandAndWait(ACTOR *actor)
{
    FIXED next;
    FIXED scale;

    if (actor != NULL)
    {
        scale = actor->scaleX;
        if (scale < toFIXED(1))
        {
            do
            {
                next  = scale + toFIXED(1) / 16;
                scale = next;
            } while (next < toFIXED(1));
            actor->scaleX = next;
            actor->scaleY = next;
        }
        fdActorWaitForMoveStub(actor);
    }
}

#define BURST_RISE_TICKS 31
#define BURST_SPARKLES   8

// The hand spins as it rises for BURST_RISE_TICKS, shrinks, and bursts into
// BURST_SPARKLES sparkles (SPRITE_SPARKLE).
void fdEffectBurstHand(void *object)
{
    ACTOR *src = object;
    ACTOR *child;
    Sint32 i;
    Sint32 distance;
    Uint32 spread;

    slSoundPlayStub(SE_CAST);
    for (i = 0; i < BURST_RISE_TICKS; i++)
    {
        src->y.fixed += toFIXED(1);
        src->facing  += DEGtoANG(45);
        src->scaleX  += -toFIXED(1) / 32;
        src->scaleY  += -toFIXED(1) / 32;
        slSynch(1);
    }
    for (i = BURST_SPARKLES - 1; i >= 0; i--)
    {
        child = fdActorSpawn(
            SPRITE_SPARKLE, src->x.fixed, src->y.fixed, src->z.fixed);
        if (child != 0)
        {
            Sint32 speed;
            Sint32 unit = toFIXED(1);

            fdActorStartScriptStub(child, FieldEffectFragmentScript);
            speed                = slRandom();
            child->acceleration  = unit;
            child->speedLimit    = speed + unit;
            child->motionFlags   = ACTOR_FALLS;
            child->gravity       = toFIXED(1) / 25;
            spread               = slRandom();
            child->velocityY     = spread - slRandom();
            distance             = slRandom() * 24;
            distance            += toFIXED(8);
            fdActorSetTargetPosFromMagnitudeAngle(child, distance, slRandom());
        }
    }
    slSoundPlayStub(SE_PSYNERGY_SPARKLE);
    fdActorReleaseStub(src);
}
