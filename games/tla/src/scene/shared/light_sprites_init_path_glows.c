// Loads the path pieces' glows (FieldPathGlowTiles) into VRAM and starts drawing the lit actors
// (none yet), small, each at its own priority.
void scLightSpritesInitPathGlows(void)
{
    Uint8 *buf = syHeapAllocate(3072);

    syWordsClearEntry(LightSpriteActors, sizeof(LightSpriteActors));
    syDecompressTaggedLZ(FieldPathGlowTiles, buf);
    LightSpriteTile = syVRAMCacheFindFreeEntry();
    mnVRAMLoad(LightSpriteTile, 2048, buf);
    syHeapRelease(buf);
    sySetTickEvent(scLightSpritesDraw, EVENT_PASS_TICK);
    LightSpriteCount    = 0;
    LightSpritesLarge   = 0;
    LightSpritePriority = -1;
}
