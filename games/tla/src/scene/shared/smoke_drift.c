// Each tick, a puff of chimney smoke drifts sideways ever faster, rises and
// spreads, until its ticks run out and it is gone.
static void scSmokeDrift(ACTOR *actor)
{
    actor->x.fixed    += actor->smokeDrift << 8;
    actor->y.fixed    += toFIXED(1) / 2;
    actor->scaleX     += toFIXED(1) / 50;
    actor->scaleY     += toFIXED(1) / 50;
    actor->smokeDrift += 2;
    if (--ACTOR_WATCHED_TICKS(actor) == 0)
        fdActorRelease(actor);
}
