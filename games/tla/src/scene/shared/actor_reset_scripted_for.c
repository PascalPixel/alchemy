// Stops an actor, shadowless, and starts ScriptedPartScript, which releases it
// half a second on; its animation and colour are left as they are. The second
// argument is not read.
static void scActorResetScriptedFor(ACTOR *actor, Sint32 unused)
{
    actor->motionFlags    = 0;
    actor->collisionFlags = 0;
    fdActorSetSpriteFlags(actor, 0);
    fdActorStartScript(actor, ScriptedPartScript);
    actor->timer        = 0;
    actor->speedLimit   = 0;
    actor->acceleration = 0;
}
