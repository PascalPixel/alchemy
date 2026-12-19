// The weather on the field: the rain splashing round the leader and the
// lightning of the storm over Vale.

#include "../script_commands_internal.h"
#include "field/field.h"
#include "field/field_blend.h"
#include "field/map_grid.h"
#include "field/speaker.h"
#include "field/weather.h"
#include "flags.h"
#include "game/stubs.h"
#include "graphics/palette_buffers.h"

// Event of the rain: each drop splashes on the ground and starts again at a new
// spot within 128 pixels of the leader.
void fdWeatherUpdateRain(void)
{
    MAP_GRID_SCROLL_STATE *grid     = MapGridState[0];
    WEATHER_STATE         *state    = WeatherStateWork;
    Sint32                 cameraX  = fdMapGridScrollStateView(grid)[0];
    Sint32                 cameraZ  = fdMapGridScrollStateView(grid)[1];
    WEATHER_PARTICLE      *particle = state->particles;
    Uint32                 i;

    for (i = 0; i < WEATHER_PARTICLE_COUNT; i++, particle++)
    {
        const Sint16 *frame;
        Sint32        x;
        Sint32        y;

        if (--particle->timer == GROUND_PARTICLE_FREED)
            continue;
        // BUG: freezing a timer of 16 indexes past the 16-tick table.
        if (gmFlagGetStub(FLAG_WEATHER_HELD))
            particle->timer++;
        frame = &WeatherRainSplashFrames[5 * particle->timer];
        x     = (particle->posX - cameraX) / toFIXED(1) + *frame++;
        y = (particle->posZ - particle->posY - cameraZ) / toFIXED(1) + *frame++;
        if ((x >= -16 && x <= DISPLAY_WIDTH - 1) && y >= -32
            && y <= DISPLAY_HEIGHT - 1)
        {
            particle->priority = 1;
            particle->x        = x;
            particle->y        = y;
            particle->tile     = state->tileBase + *(const Uint16 *)frame;
            frame++;
            particle->shape = *(const Uint8 *)frame;
            particle->size  = *(const Uint8 *)(frame + 1);
            slOAMAddSpriteAtDepth(particle, OAM_DEPTH_WINDOW);
        }
        if (particle->timer == 0)
        {
            Sint32 *leader = grid->origin;

            // A new spot up to 128 pixels either way of the leader.
            x              = leader[0] + (slRandom() << 8) - toFIXED(128);
            y              = leader[2] + (slRandom() << 8) - toFIXED(128);
            particle->posX = x;
            particle->posZ = y;
            particle->posY = toFIXED(
                fdMapGridGetTerrainHeightStub(0, FIXEDtoINT(x), FIXEDtoINT(y)));
            particle->timer = RAIN_SPLASH_FRAMES;
        }
    }
}

// Event for the storm: lightning flashes the BG colours three times, 5 ticks
// apart.
void fdWeatherUpdateLightning(void)
{
    FIELD_BLEND_STATE *state  = FieldBlendStateWork[0];
    PALETTE_FADE      *target = PaletteFadeState;

    if (state->timer < 0)
        return;
    if (gmFlagGetStub(FLAG_WEATHER_HELD))
        state->timer = 128;
    switch (state->timer--)
    {
        case 0:
            // The burst ends: arm the next.
            if (state->enabled != 0)
            {
                state->timer =
                    slRandom16Below(400) - slRandom16Below(100) + 150;
                if (state->loud != 0)
                    slSoundPlayStub(SE_THUNDER_LOUD);
                else
                    slSoundPlayStub(SE_THUNDER);
            }
            // fall through
        case 5:
        case 10:
            // A tick after each flash: fade back to the dark colours over 12
            // ticks.
            fdPaletteFadeSetTarget((Sint32)state, 1);
            slDMAXCopy(state->delta,
                       target->delta,
                       DMA_COPY_WORDS(sizeof target->delta / 4),
                       REG_DMA3);
            target->duration = 12;
            target->step     = 0;
            break;
        case 1:
        case 6:
        case 11:
            // The flash: the lit colours, in one tick.
            fdPaletteFadeSetTarget((Sint32)state->to, 1);
            target->duration = 1;
            target->step     = 0;
            break;
    }
}
