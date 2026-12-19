// Draws (`show` 1) or stops drawing `count` actors, from `first` on.
static void scActorsSetDrawn(Sint32 show, Sint32 first, Uint32 count)
{
    Uint32 i;

    for (i = 0; i < count; i++)
    {
        ACTOR *actor = fdActorGetById(first + i);

        if (show)
            actor->priorityFlags &= ~ACTOR_PRIORITY_NOT_DRAWN;
        else
            actor->priorityFlags |= ACTOR_PRIORITY_NOT_DRAWN;
    }
}
