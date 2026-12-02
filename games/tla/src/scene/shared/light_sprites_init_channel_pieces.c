// Unused: loads Gabomba Statue's channel pieces (FieldChannelPieceTiles) into
// VRAM as the glow pictures and starts drawing the lit actors (none yet),
// small, each at its own priority.
UNUSED void scLightSpritesInitChannelPieces(void)
{
    Uint8 *buf = syHeapCallAlternatePool(syHeapAllocate, 3072);

    syWordsClearEntry(LightSpriteActors, sizeof(LightSpriteActors));
    syDecompressTaggedLZ(FieldChannelPieceTiles, buf);
    LightSpriteTile = syVRAMCacheFindFreeEntry();
    syVRAMCacheLoad(LightSpriteTile, 3072, buf);
    syHeapRelease(buf);
    sySetEvent(scLightSpritesDraw, EVENT_PASS_TICK);
    LightSpriteCount    = 0;
    LightSpritesLarge   = 0;
    LightSpritePriority = -1;
}
