// The ground particles (rain) start and the floating motes' update.

#include "../script_commands_internal.h"
#include "field/field.h"
#include "field/map_grid.h"
#include "field/weather.h"
#include "flags.h"
#include "game/stubs.h"

// mote.png's 16 by 16 pictures, four tiles each: two of each size, the motes
// shrinking as they rise and flickering between the two.
#define MOTE_PICTURE_TILES 4
#define MOTE_LARGE         0
#define MOTE_MEDIUM        2
#define MOTE_SMALL         4

// Starts the rain (fdWeatherUpdateRain) with its sound, SE_AMBIENT_WATER: loads
// the splash tiles and puts 32 drops under the leader with staggered timers,
// drawn semi-transparent.
void fdWeatherStartRain(void)
{
    WEATHER_STATE    *state;
    Sint32           *leader;
    WEATHER_PARTICLE *particle;
    // words is the decode buffer, then each particle's attribute cursor.
    Uint32           *words;
    Uint32            i;
    Uint32            fill = 0;

    state  = slHeapSlotAllocateEWRAM(HEAP_SLOT_WEATHER, sizeof(WEATHER_STATE));
    leader = ((MAP_GRID_SCROLL_STATE *)MapGridState[0])->origin;
    fdQueueMusic(SE_AMBIENT_WATER);
    particle = state->particles;
    DMA_FILL32(fill, state, sizeof(WEATHER_STATE));
    words = slHeapSlotAllocateEWRAM(HEAP_SLOT_TILE_SCRATCH, 1024);
    slDecompressByteLZ(WeatherParticleTiles, words);
    state->entry    = slVRAMCacheFindFreeEntry();
    state->tileBase = slVRAMCacheLoad(state->entry, 768, words);
    slHeapSlotRelease(HEAP_SLOT_TILE_SCRATCH);
    for (i = 0; i < WEATHER_PARTICLE_COUNT; i++)
    {
        FIXED x;
        FIXED z;

        words          = (Uint32 *)particle;
        *words++       = 0;
        *words++       = OBJ_SIZE_16X16 | OBJ_MODE(OBJ_MODE_SEMI_TRANSPARENT);
        *words         = OBJ_PRIORITY(1) | OBJ_PALETTE(13);
        x              = leader[0];
        z              = leader[2];
        particle->posX = x;
        particle->posZ = z;
        particle->posY = toFIXED(
            fdMapGridGetTerrainHeightStub(0, FIXEDtoINT(x), FIXEDtoINT(z)));
        particle->timer = (i & (RAIN_SPLASH_FRAMES - 1)) + 1;
        particle++;
    }
    IO_WRITE16(BLDCNT_TGT2_ALL, &REG_BLDCNT);
    IO_WRITE16(BLEND_ALPHA(8, 16), &REG_BLDALPHA);
    IO_WRITE16(0, &REG_BLDY);
    slSetEvent(fdWeatherUpdateRain, EVENT_PASS_TICK);
}

// Event of the motes of light: each rises and shrinks for 120 ticks, then
// starts again within 128 pixels of the leader, eight new ones a tick at most.
void fdMotesUpdate(void)
{
    WEATHER_STATE         *state   = WeatherStateWork;
    MAP_GRID_SCROLL_STATE *grid    = MapGridState[0];
    Uint32                 spawned = 0;
    Uint32                 i;
    WEATHER_PARTICLE      *mote = state->particles;

    for (i = 0; i < WEATHER_PARTICLE_COUNT; i++, mote++)
    {
        Sint32 x;
        Sint32 y;

        if (--mote->timer != GROUND_PARTICLE_FREED)
        {
            Sint32 cameraX = fdMapGridScrollStateView(grid)[0];
            Sint32 cameraZ = fdMapGridScrollStateView(grid)[1];
            Uint16 age     = mote->timer;
            Uint32 firstJitterDraw;
            Uint32 secondJitterDraw;

            if (gmFlagGetStub(FLAG_WEATHER_HELD))
            {
                mote->timer++;
                mote->rise--;
            }
            // x jitters by -1 or 0, and y is the ticks left in pixels above the
            // spot; a quarter of the rise, which builds up as it ages, lifts it
            // further.
            firstJitterDraw  = slRandom();
            secondJitterDraw = slRandom();
            x                = FIXEDtoINT(mote->posX - cameraX)
              + (((firstJitterDraw & 1) + (secondJitterDraw & 1)) >> 1) - 1;
            y = FIXEDtoINT(mote->posZ - mote->posY - cameraZ) - age;
            if ((Uint32)(x + 16) <= 255 && y >= -32 && y <= DISPLAY_HEIGHT - 1)
            {
                if (mote->timer < 60)
                {
                    mote->tile =
                        state->tileBase + MOTE_SMALL * MOTE_PICTURE_TILES;
                    mote->rise += 3;
                }
                else if (mote->timer < 90)
                {
                    mote->tile =
                        state->tileBase + MOTE_MEDIUM * MOTE_PICTURE_TILES;
                    mote->rise++;
                }
                else
                {
                    mote->tile =
                        state->tileBase + MOTE_LARGE * MOTE_PICTURE_TILES;
                }
                if ((TickCount >> 3) & 1)
                    mote->tile += MOTE_PICTURE_TILES;
                mote->x     = x;
                mote->y     = y - (mote->rise >> 2);
                mote->shape = 0;
                mote->size  = 1;
                slOAMAddSpriteAtDepth(mote, OAM_DEPTH_WINDOW);
            }
            else
            {
                mote->timer = 0;
            }
        }
        if (spawned < 8 && mote->timer == 0)
        {
            Sint32 *leader = grid->origin;

            x              = leader[0] + (slRandom() << 8) - toFIXED(128);
            y              = leader[2] + (slRandom() << 8) - toFIXED(128);
            mote->posZ     = y;
            mote->posX     = x;
            mote->posY     = toFIXED(
                fdMapGridGetTerrainHeightStub(0, FIXEDtoINT(x), FIXEDtoINT(y)));
            mote->timer = 120;
            mote->rise  = 0;
            spawned++;
        }
    }
}
