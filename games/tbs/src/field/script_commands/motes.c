// Weather drawn in sprites on the field, and the storm's lightning: floating
// motes, rising sparkles, and the flashes of the palettes.

#include "../script_commands_internal.h"
#include "field/field.h"
#include "field/field_blend.h"
#include "field/map_grid.h"
#include "field/speaker.h"
#include "field/weather.h"
#include "flags.h"
#include "game/stubs.h"
#include "graphics/palette_buffers.h"

// A particle's first word, seen as a value or a link.
typedef union PARTICLE_LINK_WORD
{
    Uint32 value;
    void  *link;
} PARTICLE_LINK_WORD;

// Starts the floating motes (fdMotesUpdate): loads their tiles and puts 32 of
// them under the leader with staggered timers, drawn semi-transparent.
void fdMotesStart(void)
{
    WEATHER_STATE    *state;
    WEATHER_PARTICLE *mote;
    Uint8            *tiles;
    Uint32            i;
    Uint32            size;

    size  = sizeof(WEATHER_STATE);
    state = slHeapSlotAllocateEWRAM(HEAP_SLOT_WEATHER, size);
    mote  = state->particles;
    // size, done with once the state is allocated, carries the fill's 0.
    size  = 0;
    DMA_FILL32(size, state, sizeof(*state));
    tiles = slHeapSlotAllocateEWRAM(HEAP_SLOT_TILE_SCRATCH, 1024);
    slDecompressByteLZ(FieldEffectMoteTiles, tiles);
    state->entry    = slVRAMCacheFindFreeEntry();
    state->tileBase = slVRAMCacheLoad(state->entry, 768, tiles);
    slHeapSlotRelease(HEAP_SLOT_TILE_SCRATCH);
    for (i = 0; i < WEATHER_PARTICLE_COUNT; i++)
    {
        Sint32 *pos = ((MAP_GRID_SCROLL_STATE *)MapGridState[0])->origin;
        // p walks the sprite's attribute words, then holds the x, as size
        // carries the fill's 0 above.
        Uint32  p   = (Uint32)mote;
        FIXED   z;
        *(Sint32 *)p  = 0;
        p            += sizeof(Sint32);
        *(Sint32 *)p  = OBJ_SIZE_16X16 | OBJ_MODE(OBJ_MODE_SEMI_TRANSPARENT);
        p            += sizeof(Sint32);
        *(Sint32 *)p  = OBJ_PRIORITY(1) | OBJ_PALETTE(13);
        p             = pos[0];
        z             = pos[2];
        mote->posX    = (Sint32)p;
        mote->posZ    = z;
        mote->posY    = toFIXED(fdMapGridGetTerrainHeightStub(
            0, FIXEDtoINT((Sint32)p), FIXEDtoINT(z)));
        // Staggered as the raindrops are.
        mote->timer   = (i & (RAIN_SPLASH_FRAMES - 1)) + 1;
        mote++;
    }
    IO_WRITE16(BLDCNT_TGT2_ALL, &REG_BLDCNT);
    IO_WRITE16(BLEND_ALPHA(8, 16), &REG_BLDALPHA);
    IO_WRITE16(0, &REG_BLDY);
    slSetEvent(fdMotesUpdate, EVENT_PASS_TICK);
}

// Event of the sparkles: now and then a burst of up to four twinkles on one
// spot within 128 pixels of the leader.
void fdEffectUpdateSparkles(void)
{
    WEATHER_STATE         *state;
    Uint32                 spawned;
    Uint32                 i;
    MAP_GRID_SCROLL_STATE *grid;
    Sint32                *camera;
    FIXED                  spawnX;
    FIXED                  spawnZ;
    WEATHER_PARTICLE      *sparkle;
    const Uint16          *frame;
    Sint32                *leader;
    Sint32                 cameraX;
    Sint32                 cameraZ;
    Sint32                 sx;
    Sint32                 sy;
    Sint32                 delay;
    Sint32                 x;
    Uint32                 a;
    Uint32                 b;
    Uint32                 ticks;

    state   = WeatherStateWork;
    spawned = 0;
    grid    = MapGridState[0];
    camera  = grid->view;
    spawnX  = 0;
    spawnZ  = 0;
    i       = 0;
    sparkle = state->particles;
    delay   = 0;
    sx      = 0;
    sy      = 0;
    do
    {
        if (sparkle->timer != 0)
        {
            cameraX = camera[0];
            cameraZ = camera[1];
            if (gmFlagGetStub(FLAG_WEATHER_HELD) != 0)
                sparkle->timer++;
            frame = (const Uint16 *)&FieldEffectSparklePictures[sparkle->timer
                                                                >> 1];
            a     = slRandom();
            b     = slRandom();
            x     = FIXEDtoINT(sparkle->posX - cameraX)
              + (((a & 1) + (b & 1)) >> 1);
            sx = x - 1;
            sy = (sparkle->posZ - sparkle->posY - cameraZ) / toFIXED(1)
               + *(const Sint16 *)frame;
            frame++;
            if ((Uint32)(x + 15) <= 255 && sy >= -32
                && sy <= DISPLAY_HEIGHT - 1)
            {
                sparkle->tile  = state->tileBase + *frame;
                sparkle->x     = sx;
                sparkle->shape = 0;
                sparkle->size  = 1;
#if FIX_TYPE_PUNNING
                ticks = TickCount;
#else
                // UB: this drops volatile and reads a Uint32 as unsigned long.
                // UBFIX reads the declared type.
                ticks = *(unsigned long *)&TickCount;
#endif
                sparkle->y           = sy;
                sparkle->affineIndex = ((ticks >> 1) & 1) << 3;
                slOAMAddSpriteAtDepth(sparkle, OAM_DEPTH_WINDOW);
            }
            sparkle->timer--;
        }
        if (spawned <= 3 && sparkle->timer == 0 && state->stopped == 0)
        {
            if (delay != 0)
            {
                // The rest of a burst, on the first sparkle's spot.
                sparkle->posX  = spawnX;
                sparkle->posZ  = spawnZ;
                sparkle->posY  = toFIXED(fdMapGridGetTerrainHeightStub(
                    0, FIXEDtoINT(sx), FIXEDtoINT(sy)));
                sparkle->timer = 62 - delay;
                sparkle->rise  = 0;
                spawned++;
                delay += 4;
            }
            else if ((slRandom() & 255) == 0)
            {
                // A burst starts at a random spot.
                leader         = grid->origin;
                spawnX         = leader[0] + (slRandom() << 8) - toFIXED(128);
                spawnZ         = leader[2] + (slRandom() << 8) - toFIXED(128);
                sparkle->posX  = spawnX;
                sparkle->posZ  = spawnZ;
                sparkle->posY  = toFIXED(fdMapGridGetTerrainHeightStub(
                    0, FIXEDtoINT(sx), FIXEDtoINT(sy)));
                sparkle->timer = 30;
                sparkle->rise  = delay;
                spawned++;
                delay = 4;
            }
        }
        i++;
        sparkle++;
    } while (i < WEATHER_PARTICLE_COUNT);
}

// Starts the sparkles (fdEffectUpdateSparkles): loads their tiles and clears
// the 32 sparkles.
void fdEffectInitSparkles(void)
{
    Uint32            size  = sizeof(WEATHER_STATE);
    WEATHER_STATE    *state = slHeapSlotAllocateEWRAM(HEAP_SLOT_WEATHER, size);
    WEATHER_PARTICLE *sparkle = state->particles;
    Uint8            *tiles;
    Uint32            i;

    // size, done with once the state is allocated, carries the fill's 0.
    size = 0;
    DMA_FILL32(size, state, sizeof(*state));
    tiles = slHeapSlotAllocateEWRAM(HEAP_SLOT_TILE_SCRATCH, 1024);
    slDecompressByteLZ(FieldEffectSparkleTiles, tiles);
    state->entry    = slVRAMCacheFindFreeEntry();
    state->tileBase = slVRAMCacheLoad(state->entry, 512, tiles);
    slHeapSlotRelease(HEAP_SLOT_TILE_SCRATCH);
    i = 0;
    do
    {
        MAP_GRID_SCROLL_STATE *view = MapGridState[0];
        Sint32                *leader;
        // attribute walks the sprite's attribute words, then holds the x.
        Uint32                 attribute;
        Sint32                 z;

        attribute             = (Uint32)sparkle;
        *(Uint32 *)attribute  = 0;
        attribute            += sizeof(PARTICLE_LINK_WORD);
        leader                = view->origin;
        *(Uint32 *)attribute =
            OBJ_SIZE_16X16 | OBJ_MODE(OBJ_MODE_SEMI_TRANSPARENT);
        attribute            += sizeof(PARTICLE_LINK_WORD);
        *(Uint32 *)attribute  = OBJ_PRIORITY(1) | OBJ_PALETTE(13);
        attribute             = leader[0];
        z                     = leader[2];
        sparkle->posX         = 0;
        sparkle->posZ         = 0;
        sparkle->posY         = toFIXED(fdMapGridGetTerrainHeightStub(
            0, FIXEDtoINT((Sint32)attribute), FIXEDtoINT(z)));
        // Staggered as the raindrops are.
        sparkle->timer        = (i & (RAIN_SPLASH_FRAMES - 1)) + 1;
        i++;
        sparkle++;
    } while (i < WEATHER_PARTICLE_COUNT);
    slSetEvent(fdEffectUpdateSparkles, EVENT_PASS_TICK);
}

// Starts the storm's lightning (fdWeatherUpdateLightning): builds the dark
// (PALETTE_TINT_DIM) and lit (PALETTE_TINT_PALE) BG colours and their 12-step
// fade, and arms the first burst to end in 600 ticks, repeating.
void fdWeatherStartLightning(void)
{
    FIELD_BLEND_STATE *state;
    PALETTE_FADE      *buffers;

    state   = slHeapSlotAllocateEWRAM(HEAP_SLOT_FIELD_BLEND,
                                    sizeof(FIELD_BLEND_STATE));
    buffers = PaletteFadeState;
    DMA_FILL32(0, state, sizeof(FIELD_BLEND_STATE));
    fdPaletteFadeBuild(PALETTE_TINT_DIM, (Uint16 *)buffers, (Uint16 *)state, 1);
    fdPaletteFadeBuild(
        PALETTE_TINT_PALE, (Uint16 *)buffers, (Uint16 *)state->to, 1);
    fdPaletteFadeCalculateSteps(state->to, state->from, state->delta, 12);
    fdPaletteFadeBuild((Sint32)state, 0, buffers->target, 1);
    state->timer   = 600;
    state->enabled = 1;
    slSetEvent(fdWeatherUpdateLightning, EVENT_PASS_TICK);
}

// Stops the lightning: no flash for 32767 ticks, and none after.
void fdWeatherStopLightning(void)
{
    FIELD_BLEND_STATE *state = slHeapSlotAllocateEWRAM(
        HEAP_SLOT_FIELD_BLEND, sizeof(FIELD_BLEND_STATE));
    state->timer   = 32767;
    state->enabled = 0;
}

// One last burst of lightning, its first flash two ticks from now (timer 12;
// fdWeatherUpdateLightning flashes at 11), then no more.
void fdWeatherLastLightning(void)
{
    FIELD_BLEND_STATE *state = slHeapSlotAllocateEWRAM(
        HEAP_SLOT_FIELD_BLEND, sizeof(FIELD_BLEND_STATE));
    state->timer   = 12;
    state->enabled = 0;
}

// Restarts the lightning: the next burst ends in 128 ticks, its first flash 118
// ticks from now, and bursts repeat.
void fdWeatherResumeLightning(void)
{
    FIELD_BLEND_STATE *state = slHeapSlotAllocateEWRAM(
        HEAP_SLOT_FIELD_BLEND, sizeof(FIELD_BLEND_STATE));
    state->timer   = 128;
    state->enabled = 1;
}

// Flashes the palette with the storm's event: one burst of three flashes of
// palette to, each fading back to palette from (fdPaletteFadeBuild modes) on
// the BG colours, ending 120 ticks from now, and no more after.
void fdWeatherStartLightningFlash(Sint32 from, Sint32 to)
{
    FIELD_BLEND_STATE *state;
    PALETTE_FADE      *buffers;
    Sint16            *target;

    state   = slHeapSlotAllocateEWRAM(HEAP_SLOT_FIELD_BLEND,
                                    sizeof(FIELD_BLEND_STATE));
    buffers = PaletteFadeState;
    DMA_FILL32(0, state, sizeof(FIELD_BLEND_STATE));
    fdPaletteFadeBuild(from, (Uint16 *)buffers, (Uint16 *)state, 1);
    target = state->to;
    fdPaletteFadeBuild(to, (Uint16 *)buffers, (Uint16 *)target, 1);
    fdPaletteFadeCalculateSteps(target, state->from, state->delta, 12);
    fdPaletteFadeBuild((Sint32)state, 0, buffers->target, 1);
    state->timer   = 120;
    state->enabled = 0;
    slSetEvent(fdWeatherUpdateLightning, EVENT_PASS_TICK);
}
