// Starts the rain about a doused stone: its tiles decoded into VRAM and every
// drop at the map's origin with a staggered timer, drawn semi-transparent
// (fdGroundParticlesDraw); the overlay's copy of fdEffectInitSparkles.
#include "field/field_engine.h"
#include "field/script_inline.h"
#include "field/weather.h"
#include "macros.h"
#include "scene/dust.h"
#include "scene/ground_effects.h"
#include "scene/scene_effects.h"
#include "system.h"

void fdGroundParticlesDraw(void);

void fdGroundParticlesStart(void)
{
    GROUND_PARTICLE_STATE *state = slHeapSlotAllocateEWRAM(
        HEAP_SLOT_WEATHER, sizeof(GROUND_PARTICLE_STATE));
    WEATHER_PARTICLE *p = state->particles;
    Uint8            *buf;
    Uint32            i;
    Uint32            size;
    volatile Uint32   zero;

    size = 0;
    zero = size;
    slDMAXCopy((const void *)&zero,
               state,
               DMA_FILL_WORDS(sizeof(GROUND_PARTICLE_STATE) / 4),
               REG_DMA3);
    buf = slHeapSlotAllocateEWRAM(HEAP_SLOT_TILE_SCRATCH, 1024);
    slDecompressByteLZ(FieldGroundTiles, buf);
    state->entry    = slVRAMCacheFindFreeEntry();
    state->tileBase = mnVRAMLoad(state->entry, 768, buf);
    slHeapSlotRelease(HEAP_SLOT_TILE_SCRATCH);
    state->leader = (Sint32 *)size;
    i             = 0;
    do
    {
        size             = (Uint32)p;
        *(Uint32 *)size  = 0;
        size            += 4;
        *(Uint32 *)size  = OBJ_SIZE_16X16 | OBJ_MODE(OBJ_MODE_SEMI_TRANSPARENT);
        size            += 4;
        *(Uint32 *)size  = OBJ_PRIORITY(1) | OBJ_PALETTE(11);
        p->posX          = 0;
        p->posZ          = 0;
        p->posY          = toFIXED(fdMapGetTerrainHeight(0, 0, 0));
        p->timer         = (i & (RAIN_SPLASH_FRAMES - 1)) + 1;
        i++;
        p++;
    } while (i < ARRAY_COUNT(state->particles));
    slSetTickEvent(fdGroundParticlesDraw, EVENT_PASS_TICK);
}
