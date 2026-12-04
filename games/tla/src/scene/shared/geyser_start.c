// Starts the geysers: clears their state unless the party keeps its place,
// loads the column's tiles and starts scGeyserUpdate and btGeyserDraw.
void scGeyserStart(Sint32 unused, Sint32 firstTerrain)
{
    GEYSER_WORK *state = GEYSER_STATE;
    void        *buf;

    if (!slGameFlagGet(FLAG_KEEP_PARTY_POSITION))
        slWordsClear((Sint32)state, sizeof(GEYSER_WORK));
#if FIX_FUNCTION_SIGNATURES
    buf = slHeapAllocateEWRAM(2048);
#else
    buf = (void *)Value1((Sint32 (*)())slHeapAllocateEWRAM, 2048);
#endif
    slDecompressTaggedLZ(FieldGeyserTiles, buf);
    state->entry = slVRAMCacheFindFreeEntry();
    slVRAMCacheLoad(state->entry, 2048, buf);
    slHeapRelease(buf);
    state->block = slHeapAllocateEWRAM(GEYSER_SPRITES * 3 * sizeof(Uint32));
    state->firstTerrain = firstTerrain;
    slSetEvent((Sint32)scGeyserUpdate, EVENT_PASS_TICK + 13);
    slSetEvent((Sint32)btGeyserDraw, EVENT_PASS_TICK);
    fdActorGetById(fdPartyGetLeaderActor())->priorityFlags |=
        ACTOR_PRIORITY_WALKS_ON_PLATFORMS;
}
