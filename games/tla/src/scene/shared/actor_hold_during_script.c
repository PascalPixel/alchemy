// Holds the actor still while the field engine is handling requests.
static void scActorHoldDuringScript(ACTOR *actor)
{
    actor->paused = fdScriptGetFlag(FLAG_FIELD_HANDLING_REQUESTS);
}
