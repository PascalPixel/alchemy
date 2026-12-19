// Stops an actor and starts its script, its sprite drawn at `priority`.
static void scActorSetupScriptedPart(ACTOR *actor, Sint32 priority)
{
    actor->motionFlags            = 0;
    actor->collisionFlags         = 0;

    actor->sprite->image.priority = priority;
    fdActorSetSpriteFlags(actor, 0);
    fdActorStartScript(actor, ScriptedPartScript);
    actor->timer        = 0;
    actor->speedLimit   = 0;
    actor->acceleration = 0;
}
