// Loads the energy block's glow (FieldEnergyBlockGlowTiles) into VRAM and
// starts drawing the lit actors (none yet), large, each at its own priority.
void scLightSpritesInitEnergyBlockGlow(void)
{
    Uint8 *buf = slHeapCallAlternatePool(slHeapAllocate, 2048);

    slWordsClearEntry(LightSpriteActors, sizeof(LightSpriteActors));
    slDecompressTaggedLZ(FieldEnergyBlockGlowTiles, buf);
    LightSpriteTile = slVRAMCacheFindFreeEntry();
    mnVRAMLoad(LightSpriteTile, 2048, buf);
    slHeapRelease(buf);
    slSetTickEvent(scLightSpritesDraw, EVENT_PASS_TICK);
    LightSpriteCount    = 0;
    LightSpritesLarge   = 1;
    LightSpritePriority = -1;
}
