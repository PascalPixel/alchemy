// Vale and its home, storm and Babi scenes, Sol Sanctum's eruption, the World Map and Venus
// Lighthouse's aerie: the golden ring that rises around someone using Psynergy, as the main image's
// script_commands_arcs.c draws it. The ring is two arcs of SPRITE_GOLDEN_RINGS, its back half under
// the caster and its front half, the same arc upside down, in front.

// How long a ring lives, in ticks, swelling and shrinking over half a sine wave.
#define RING_RISE_TICKS 32

// An update function for the ring's back half: it rises a pixel a tick over the watched actor, 8
// pixels south of it at full size and up to 13 while small, and is released after RING_RISE_TICKS.
static void scFieldEffectRiseRingBackHalf(ACTOR *actor)
{
    ACTOR *anchor;
    Sint32 tick;
    FIXED  scale;

    anchor                 = (ACTOR *)actor->watchedActor;
    actor->scriptParameter = actor->scriptParameter + 1;
    tick                   = actor->scriptParameter;

    if (tick >= RING_RISE_TICKS)
    {
        fdActorRelease(actor);
        return;
    }

    scale           = sySin(tick * (DEGtoANG(180) / RING_RISE_TICKS));
    actor->scaleX   = scale;
    actor->scaleY   = scale;
    actor->x.fixed  = anchor->x.fixed;
    actor->y.fixed += toFIXED(1);
    actor->z.fixed  = anchor->z.fixed + (toFIXED(1) - scale) * 5 + toFIXED(8);
}

// An update function for the ring's front half, the back half's arc upside down: it rises with the
// back half, 16 pixels south of the watched actor at full size and as little as 11 while small.
static void scFieldEffectRiseRingFrontHalf(ACTOR *actor)
{
    ACTOR *anchor;
    Sint32 tick;
    FIXED  scale;

    anchor                 = (ACTOR *)actor->watchedActor;
    actor->scriptParameter = actor->scriptParameter + 1;
    tick                   = actor->scriptParameter;

    if (tick >= RING_RISE_TICKS)
    {
        fdActorRelease(actor);
        return;
    }

    scale           = sySin(tick * (DEGtoANG(180) / RING_RISE_TICKS));
    actor->scaleX   = scale;
    actor->scaleY   = -scale;
    actor->x.fixed  = anchor->x.fixed;
    actor->y.fixed += toFIXED(1);
    actor->z.fixed  = anchor->z.fixed - (toFIXED(1) - scale) * 5 + toFIXED(16);
}
