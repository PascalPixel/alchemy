// Blinks an actor red, four ticks in every eight: the update of a leader a
// flame or a fireball has hurt.
static void fdActorBlink(ACTOR *actor)
{
    switch (TickCount & 7)
    {
        case 0: fdActorSetSpriteColorMode(actor, SPRITE_COLOR_RED_TINT); break;
        case 4: fdActorSetSpriteColorMode(actor, SPRITE_COLOR_NORMAL); break;
    }
}
