// Placing a still actor of a given sprite, shared by twenty-three scenes: a black, translucent mask
// in front of the backgrounds, which the scenes set where something sinks or drops out of sight (a
// pillar into the floor, Isaac through a hole), and an invisible actor sorted under the others.
// Each routine takes a 16.16 position, and the macro of the same name without FX whole pixels.

// Sets the actor's sprite priority (0 in front of the backgrounds, 3 behind).
UNUSED static void scSetActorSpritePriority(ACTOR *actor, Sint32 priority)
{
    actor->sprite->image.priority = priority;
}

// The black, translucent mask, its sprite's shape drawn in front of the backgrounds (sprite
// priority 0) and never a target.
UNUSED static void *scPlaceTranslucentBlackActorFX(FIXED x, FIXED y, FIXED z, Sint32 type)
{
    ACTOR *actor = scFieldActorCreate(type, x, y, z);

    if (actor != NULL)
    {
        actor->sprite->image.priority = 0;
        actor->motionFlags            = 0;
        actor->collisionFlags         = ACTOR_NOT_TARGETED;
        fdActorSetSpriteFlags(actor, 0);
        fdActorSetSpriteColor(actor, SPRITE_COLOR_BLACK);
        fdActorSetBlendMode(actor, ACTOR_BLEND_TRANSLUCENT);
        return actor;
    }
    return NULL;
}

// scPlaceTranslucentBlackActorFX at a point in whole pixels:
// `scPlaceTranslucentBlackActor(464, 0, 290, PIT_MASK)`.
#define scPlaceTranslucentBlackActor(x, y, z, type)                                                \
    scPlaceTranslucentBlackActorFX(toFIXED(x), toFIXED(y), toFIXED(z), type)

// The invisible actor, at sprite priority 1, sorted under the other actors and never a target.
UNUSED static void *scPlaceHiddenActorFX(FIXED x, FIXED y, FIXED z, Sint32 type)
{
    ACTOR *actor = scFieldActorCreate(type, x, y, z);

    if (actor != NULL)
    {
        actor->sprite->image.priority = 1;
        actor->motionFlags            = 0;
        actor->collisionFlags         = ACTOR_NOT_TARGETED;
        fdActorSetSpriteFlags(actor, 0);
        fdActorSetSpriteColor(actor, SPRITE_COLOR_HIDDEN);
        actor->priorityFlags =
            (actor->priorityFlags & ~ACTOR_PRIORITY_AUTOMATIC) | ACTOR_PRIORITY_UNDERFOOT;
        return actor;
    }
    return NULL;
}

// scPlaceHiddenActorFX at a point in whole pixels: `scPlaceHiddenActor(128, 0, 420, SPRITE_CRATE)`.
#define scPlaceHiddenActor(x, y, z, type)                                                          \
    scPlaceHiddenActorFX(toFIXED(x), toFIXED(y), toFIXED(z), type)
