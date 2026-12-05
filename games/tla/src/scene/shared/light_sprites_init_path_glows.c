// Loads the path pieces' glows (FieldPathGlowTiles) into VRAM and starts
// drawing the lit actors (none yet), small, each at its own priority.
#include "field/actor.h"
#include "field/script_inline.h"
#include "game/system_call.h"
#include "scene/scene_effects.h"
#include "system.h"

extern Sint16 LightSpriteTile;
extern Sint16 LightSpriteCount;
extern ACTOR *LightSpriteActors[16];
extern Sint16 LightSpritesLarge;
extern Sint16 LightSpritePriority;
void          scLightSpritesDraw(void);

void          scLightSpritesInitPathGlows(void)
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
