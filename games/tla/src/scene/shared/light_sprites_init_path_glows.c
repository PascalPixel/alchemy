// Loads the path pieces' glows (FieldPathGlowTiles) into VRAM and starts
// drawing the lit actors (none yet), small, each at its own priority.
void scLightSpritesInitPathGlows(void)
{
    Uint8 *buf = slHeapAllocate(3072);

    slWordsClearEntry(LightSpriteActors, sizeof(LightSpriteActors));
    slDecompressTaggedLZ(FieldPathGlowTiles, buf);
    LightSpriteTile = slVRAMCacheFindFreeEntry();
    mnVRAMLoad(LightSpriteTile, 2048, buf);
    slHeapRelease(buf);
    slSetTickEvent(scLightSpritesDraw, EVENT_PASS_TICK);
    LightSpriteCount    = 0;
    LightSpritesLarge   = 0;
    LightSpritePriority = -1;
}
