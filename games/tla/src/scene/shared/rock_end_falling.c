// Ends the falling rocks: removes their event and frees their picture and
// state.
void scRockEndFalling(void)
{
    ROCK_STATE *state = RamHeapSlots->menuState;

    scFieldCloseEvent(scParticleUpdateFalling);
    slVRAMCacheFreeEntry(state->resource);
    slHeapSlotRelease(HEAP_SLOT_MENU);
}
