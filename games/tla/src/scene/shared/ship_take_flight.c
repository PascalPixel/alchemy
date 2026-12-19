// The ship takes flight: it powers up for at most 20 ticks, less over a place a
// step cue answers, then glows in flight.
UNUSED static void scShipTakeFlight(void)
{
    ACTOR *ship = fdActorGet(scFieldPartyGetLeaderActor());
    Sint32 i;

    fdScriptPlaySound(SE_POWER_UP);
    scActorSetFlightMode(ship, SHIP_POWERING_UP);
    for (i = 0; i < 20; i++)
    {
        Sint32 behavior = fdWorldMapGetBlockMetatileBehavior(
            (struct WORLD_POS *)&ship->x.fixed);

        if (behavior != 0
            && scSceneCueFindActiveRecord(CUE_STEP, behavior) != 0)
            break;
        slSynch(1);
    }
    scActorSetFlightMode(ship, SHIP_IN_FLIGHT);
}
