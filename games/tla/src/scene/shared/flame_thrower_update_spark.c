// A flame thrower's spark in flight: it drifts on, slowing, growing and
// spinning; just over the leader's head it stops going on and rises away.
void scFlameThrowerUpdateSpark(ACTOR *actor)
{
    ACTOR     *leader = fdActorGet(MainRoutineStateWork.leaderActorId);
    FIXED      dx     = actor->bounce;
    FIXED      dz;
    FIELD_SPR *sprite;
    Sint32     rate;
    Sint32     scale;

    actor->x.fixed   += dx;
    actor->y.fixed   += actor->gravity;
    dz                = actor->sceneWord;
    actor->z.fixed   += dz;
    actor->bounce     = dx - dx / 18;
    actor->sceneWord  = dz - dz / 16;
    rate              = actor->speedLimit;
    scale             = actor->scaleX;
    sprite            = actor->sprite;
    actor->scaleX     = scale + rate;
    actor->scaleY    += actor->acceleration;
    sprite->rotation += actor->spin;
    if (leader->y.fixed == leader->groundHeight
        && scActorIsAbove(actor, leader))
    {
        actor->z.fixed   -= actor->sceneWord;
        actor->gravity   += actor->sceneWord >> 2;
        actor->sceneWord  = 0;
    }
}
