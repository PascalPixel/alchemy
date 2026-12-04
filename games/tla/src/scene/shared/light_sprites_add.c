// Adds an actor to the glow list, its glow showing `frame`.
void scLightSpritesAdd(Sint32 id, Sint32 frame)
{
    ACTOR *actor = fdActorGet(id);

    if (actor != NULL)
    {
        Sint16 *count;

        actor->lightFrame         = frame;
        count                     = &LightSpriteCount;
        LightSpriteActors[*count] = (__typeof__(LightSpriteActors[0]))actor;
        (*count)++;
    }
}
