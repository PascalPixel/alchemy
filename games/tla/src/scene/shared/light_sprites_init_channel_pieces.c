// Unused: loads Gabomba Statue's channel pieces (FieldChannelPieceTiles) into
// VRAM as the glow pictures and starts drawing the lit actors (none yet),
// small, each at its own priority.
#include "field/actor.h"
#include "scene/scene_effects.h"
#include "system.h"

extern Sint16 LightSpriteTile;
extern Sint16 LightSpriteCount;
extern ACTOR *LightSpriteActors[16];
extern Sint16 LightSpritesLarge;
extern Sint16 LightSpritePriority;
void          scLightSpritesDraw(void);

UNUSED void   scLightSpritesInitChannelPieces(void)
{
    Uint8 *buf = slHeapCallAlternatePool(slHeapAllocate, 3072);

    slWordsClearEntry(LightSpriteActors, sizeof(LightSpriteActors));
    slDecompressTaggedLZ(FieldChannelPieceTiles, buf);
    LightSpriteTile = slVRAMCacheFindFreeEntry();
    slVRAMCacheLoad(LightSpriteTile, 3072, buf);
    slHeapRelease(buf);
    slSetEvent(scLightSpritesDraw, EVENT_PASS_TICK);
    LightSpriteCount    = 0;
    LightSpritesLarge   = 0;
    LightSpritePriority = -1;
}
