// Flashes an actor's sprite on its timer: white three ticks in four, its own
// colours on the fourth, redrawn each tick.
static void scActorCyclePictures(ACTOR *actor)
{
    SPR           *sprite          = actor->sprite;
    SPR_ANIMATION *spriteAnimation = sprite->entries[0];

    switch (actor->timer & 3)
    {
        case 0:
            spriteAnimation->colorMode = SPRITE_COLOR_WHITE;
            sprite->dirty              = 1;
            sprite->flags              = 2;
            break;
        case 1:
            sprite->dirty = 1;
            sprite->flags = 0;
            break;
        case 2:
            spriteAnimation->colorMode = SPRITE_COLOR_WHITE;
            sprite->dirty              = 1;
            sprite->flags              = 0;
            break;
        case 3:
            spriteAnimation->colorMode = SPRITE_COLOR_NORMAL;
            sprite->dirty              = 1;
            sprite->flags              = 0;
            break;
    }
    actor->timer++;
}
