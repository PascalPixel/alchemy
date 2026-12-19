// Actor movement helpers and movement types.

#include "../script_commands_internal.h"
#include "battle/battle.h"
#include "field/emote.h"
#include "field/field.h"
#include "field/scene_tables.h"
#include "field/sprite.h"

extern const Sint32 ActorWaitScript[];

// The script command "actor set attached effect", by ATTACHED_EFFECT_FLAG:
// removes the actor attached to an actor, attaches one (SPRITE_RAY_ARC,
// animation 1) unless one already is, or shows a one-off one (animation 2) that
// ends by itself (ActorWaitScript).
void                fdEffectSetAttached(Sint32 actorId, Sint32 flags)
{
    ACTOR *actor = fdActorLookup(actorId);
    ACTOR *effect;
    SPR   *visual;
    Sint32 mode;

    effect = 0;
    visual = 0;

    if (actor == 0)
        return;

    if ((flags & 3) != 0)
    {
        if ((flags & 3) == ATTACHED_EFFECT_ONCE
            || fdActorIsNotAttachedEffect((ACTOR *)actor->watchedActor))
        {
            effect = fdActorCreateStub(
                SPRITE_RAY_ARC, actor->x.fixed, actor->y.fixed, actor->z.fixed);
        }
    }
    else
    {
        effect = (ACTOR *)actor->watchedActor;
        if (effect == 0)
            return;
        fdActorReleaseStub(effect);
        actor->watchedActor = NULL;
        return;
    }

    if (effect == 0)
        return;

    mode = flags & 3;
    switch (mode)
    {
        case ATTACHED_EFFECT_ATTACH:
            fdActorSelectAnimationStub(effect, 1);
            actor->watchedActor = (union FIELD_OBJECT *)effect;
            effect->timer       = 1;
            break;
        case ATTACHED_EFFECT_ONCE:
            fdActorSelectAnimationStub(effect, 2);
            fdActorStartScriptStub(effect, ActorWaitScript);
            effect->timer = 1;
            break;
    }

    effect->hostActorId  = actorId;
    effect->motionFlags  = 0;
    effect->update       = (OBJECT_UPDATE)fdEffectCopyWatchedActorPos;
    visual               = effect->sprite;
    visual->flags        = 0;
    effect->watchedActor = (union FIELD_OBJECT *)actor;

    // The effect takes sprite priority 1, or the actor's.
    if (flags & ATTACHED_EFFECT_IN_FRONT)
        ((PLACED_SPR *)visual)->priority = 1;
    else
        ((PLACED_SPR *)visual)->priority =
            ((PLACED_SPR *)actor->sprite)->priority;
}

// The SC_CALL function of MOVEMENT_TYPE_CLEAR_COLLISION: clears an actor's
// sprite flags and its collision flags, so nothing collides with it.
Sint32 fdActorClearSpriteAndCollisionFlags(void *object)
{
    fdActorSetSpriteFlagsStub(object, 0);
    ((ACTOR *)object)->collisionFlags = 0;
    return 0;
}

// Actor script hook: clears the actor's sprite flags (outline and shadow).
Sint32 fdActorClearSpriteFlags(ACTOR *object)
{
    fdActorSetSpriteFlagsStub((ACTOR *)object, 0);
    return 0;
}

// Actor script hook: the actor takes its metatiles' priority even where the
// ground in front rises.
Sint32 fdActorIgnoreRises(ACTOR *actor)
{
    actor->priorityFlags |= ACTOR_PRIORITY_IGNORES_RISES;
    return 0;
}

// The SC_CALL function of MOVEMENT_TYPE_FOLLOW_WATCHED: walks toward the
// watched actor, setting out each tick for 16/timer of the way there, and
// stands once within its timer's pixels of it.
Sint32 fdActorMoveTowardTarget(ACTOR *actor)
{
    Sint32 step;
    ACTOR *target;
    FIXED  deltaX;
    FIXED  deltaZ;
    Sint32 pixelsX;
    Sint32 pixelsZ;
    FIXED  newX;
    FIXED  newZ;
    Sint32 distance;

    target = (ACTOR *)actor->watchedActor;
    if (target != 0)
    {
        // Whole pixels, rounded toward zero.
        deltaX   = target->x.fixed - actor->x.fixed;
        pixelsX  = deltaX / toFIXED(1);
        deltaZ   = target->z.fixed - actor->z.fixed;
        pixelsZ  = deltaZ / toFIXED(1);
        distance = slSquartIWRAM(pixelsX * pixelsX + pixelsZ * pixelsZ);
        step     = actor->followDistance;
        if (distance >= step)
        {
            // A target 16 pixels on for each pixel of distance, over the step.
            newX =
                actor->x.fixed + (Sint32)((Uint32)pixelsX * toFIXED(16)) / step;
            newZ =
                actor->z.fixed + (Sint32)((Uint32)pixelsZ * toFIXED(16)) / step;
            fdActorSetMoveTargetStub(actor, newX, actor->y.fixed, newZ);
            fdActorSelectAnimationStub(actor, ANIM_WALK);
        }
        else
        {
            fdActorSelectAnimationStub(actor, ANIM_STAND);
        }
    }
    return 1;
}

// The SC_CALL function of MOVEMENT_TYPE_FACE_LEADER: turns the actor toward its
// watched actor, at most 1/16 turn a tick.
Sint32 fdActorTurnTowardWatchedActor(ACTOR *actor)
{
    Sint16 turnStep;
    Uint16 currentAngle;
    Sint32 targetAngle;
    ACTOR *target;

    target = (ACTOR *)actor->watchedActor;
    if (target != NULL)
    {
        // Clear ACTOR_FACES_MOTION, so moving does not turn it away again.
        actor->steeringFlags &= ~ACTOR_FACES_MOTION;
        targetAngle           = (Uint16)slAtan(target->z.fixed - actor->z.fixed,
                                     target->x.fixed - actor->x.fixed);
        currentAngle          = actor->facing;
        turnStep              = targetAngle - currentAngle;
        if (turnStep != 0)
        {
            if (turnStep > FACING_STEP)
                turnStep = FACING_STEP;
            if (turnStep < -FACING_STEP)
                turnStep = -FACING_STEP;
            actor->facing = (currentAngle + turnStep);
        }
    }
    return 1;
}

// Keeps an actor turning to face another.
void fdActorWatchActor(ACTOR *actor, ACTOR *target)
{
    actor->watchedActor = (union FIELD_OBJECT *)target;
    actor->update       = fdActorTurnTowardWatchedActor;
}

// Gives an actor the leader's sprite priority, so it is drawn in front of and
// behind what he is, and keeps it there.
Sint32 fdActorTakeLeaderLayer(ACTOR *actor)
{
    ACTOR *leader = fdActorLookup(MainRoutineStateWork.leaderActorId);
    Sint32 layer  = ((PLACED_SPR *)leader->sprite)->priority;

    if ((actor->spriteStorageKind & 0xf) == ACTOR_SPRITE_ONE)
    {
        PLACED_SPR *sprite      = actor->sprite;

        sprite->priority        = layer;
        sprite->shadowPriority  = layer;
        actor->priorityFlags   &= ~ACTOR_PRIORITY_AUTOMATIC;
    }
    return 0;
}

extern const Sint32 MovementTypeStandScript[];
extern const Sint32 MovementTypeWanderScript[];
extern const Sint32 MovementTypeWanderNearScript[];
extern const Sint32 MovementTypeWanderCloseScript[];
extern const Sint32 MovementTypeFollowWatchedScript[];
extern const Sint32 MovementTypeFaceLeaderScript[];
extern const Sint32 MovementTypeClearCollisionScript[];
extern const Sint32 MovementTypeSquashScript[];
extern const Sint32 MovementTypeTakeLeaderLayerScript[];
extern const Sint32 MovementTypeIgnoreRisesScript[];
extern const Sint32 MovementTypeClearSpriteFlagsScript[];

// Starts an actor's movement type: an MOVEMENT_TYPE, or any other value as the
// actor script to run itself.
void                fdActorSetMovementType(ACTOR *actor, Sint32 kind)
{
    switch (kind)
    {
        case MOVEMENT_TYPE_STAND: kind = (Sint32)MovementTypeStandScript; break;
        case MOVEMENT_TYPE_WANDER:
            kind = (Sint32)MovementTypeWanderScript;
            break;
        case MOVEMENT_TYPE_WANDER_NEAR:
            kind = (Sint32)MovementTypeWanderNearScript;
            break;
        case MOVEMENT_TYPE_WANDER_CLOSE:
            kind = (Sint32)MovementTypeWanderCloseScript;
            break;
        case MOVEMENT_TYPE_FOLLOW_WATCHED:
            kind = (Sint32)MovementTypeFollowWatchedScript;
            break;
        case MOVEMENT_TYPE_FACE_LEADER:
            actor->watchedActor = (union FIELD_OBJECT *)fdActorGetById(
                MainRoutineStateWork.leaderActorId);
            kind = (Sint32)MovementTypeFaceLeaderScript;
            break;
        case MOVEMENT_TYPE_CLEAR_COLLISION:
            kind = (Sint32)MovementTypeClearCollisionScript;
            break;
        case MOVEMENT_TYPE_SQUASH:
            kind = (Sint32)MovementTypeSquashScript;
            break;
        case MOVEMENT_TYPE_TAKE_LEADER_LAYER:
            kind = (Sint32)MovementTypeTakeLeaderLayerScript;
            break;
        case MOVEMENT_TYPE_IGNORE_RISES:
            kind = (Sint32)MovementTypeIgnoreRisesScript;
            break;
        case MOVEMENT_TYPE_CLEAR_SPRITE_FLAGS:
            kind = (Sint32)MovementTypeClearSpriteFlagsScript;
            break;
    }
    fdActorStartScriptStub(actor, (const void *)kind);
}

// fdActorFindNearestFacingTarget's reach in pixels, and the distance past which
// an actor counts only within 3/16 turn of the facing.
#define FACING_TARGET_REACH 40
#define FACING_TARGET_NEAR  23

// Finds the nearest animated actor to self within FACING_TARGET_REACH and 48
// pixels of height, ignoring actors more than 3/16 turn to either side once
// they are past FACING_TARGET_NEAR; returns it if its first sprite animation is
// sprite id, as The Broken Seal's.
ACTOR *fdActorFindNearestFacingTarget(ACTOR *self, Sint32 id)
{
    ACTOR *entry;
    ACTOR *found;
    Sint32 count;
    Sint32 best;
    FIXED  dy;
    Sint32 dx;
    Sint32 dz;
    Sint32 distance;
    Sint32 angle;
    Sint32 turn;

    found = NULL;
    best  = FACING_TARGET_REACH;
    entry = RamHeapSlots->actors;
    for (count = 0; count < ACTOR_COUNT; count++, entry++)
    {
        if (entry->script == NULL)
            continue;
        if (entry == self)
            continue;
        if (entry->spriteStorageKind != ACTOR_SPRITE_ONE)
            continue;
        dy = entry->y.fixed - self->y.fixed;
        if (dy >= 0)
        {
            if (dy >= toFIXED(48))
                continue;
        }
        else
        {
            if (self->y.fixed - entry->y.fixed >= toFIXED(48))
                continue;
        }
        dx       = (entry->x.fixed - self->x.fixed) / toFIXED(1);
        dz       = (entry->z.fixed - self->z.fixed) / toFIXED(1);
        distance = slSquartIWRAM(dx * dx + dz * dz);
        if (distance >= best)
            continue;
        angle = (Uint16)slAtan(entry->z.fixed - self->z.fixed,
                               entry->x.fixed - self->x.fixed);
        if (distance > FACING_TARGET_NEAR)
        {
            turn = (Sint16)(angle - self->facing);
            if (turn < -(TRIG_TURN * 3 / 16 - 1))
                continue;
            if (turn > TRIG_TURN * 3 / 16 - 1)
                continue;
        }
        found = entry;
        best  = distance;
    }
    if (found == NULL)
        return NULL;
    if (((SPR *)found->sprite)->entries[0]->animationId != id)
        return NULL;
    return found;
}
