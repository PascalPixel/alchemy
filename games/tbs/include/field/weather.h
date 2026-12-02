#ifndef ALCHEMY_WEATHER_H
#define ALCHEMY_WEATHER_H

// The ground particles, motes of light and sparkles that the weather state
// holds.

#include "edition.h"
#include "fixed_math.h"
#include "static_assert.h"
#include "types.h"
#include "system.h"

#define WEATHER_PARTICLE_COUNT 32 // WEATHER_STATE.particles

// One weather particle: depth-slot link and OAM attributes (written whole by
// start functions as semi-transparent, size 1, priority 1 and palette 13),
// followed by its world position.
typedef struct WEATHER_PARTICLE
{
    Uint8  link[4];          // Queue link (ANIMATION_SPR_PART.link); cleared
                             // with attrs, unread.
    Uint16 y           : 8;  // Screen pixels.
    Uint16 affine      : 2;  // Not named by the effects.
    Uint16 blendMode   : 2;  // 1, semi-transparent; not named by the effects.
    Uint16 mosaic      : 1;  // Not named by the effects.
    Uint16 fullColor   : 1;  // Not named by the effects.
    Uint16 shape       : 2;  // From the ground particle frame; motes, sparkles:
                             // 0.
    Uint16 x           : 9;  // Screen pixels.
    Uint16 affineIndex : 5;  // Sparkles: 8 on alternate ticks, else 0.
    Uint16 size        : 2;  // From the ground particle frame; motes, sparkles:
                             // 1.
    Uint16 tile        : 10; // The state's tileBase plus the tick's tile.
    Uint16 priority    : 2;  // 1.
    Uint16 palette     : 4;  // 13; not named by the effects.
    Uint8  attr3[2];         // The OAM entry's fourth halfword, cleared with
                             // the others.
    FIXED  posX;             // World position, in 16.16 pixels.
    Sint32 posY;             // The ground's height there.
    FIXED  posZ;             // World position, in 16.16 pixels.
    Sint32 rise;             // Motes: height risen; sparkles: phase within a
                             // burst.
    Uint16 timer;            // Ticks left; zero frees the particle.
} WEATHER_PARTICLE;

// WEATHER_PARTICLE.timer after the decrement that counts a live particle down,
// when it was already free (0): the Uint16 wraps.
#define GROUND_PARTICLE_FREED 65535

// The frames of a raindrop's splash on the ground (WeatherRainSplashFrames,
// five halfwords each), played from the last down to the first.
#define RAIN_SPLASH_FRAMES    16
STATIC_ASSERT(offsetof(WEATHER_PARTICLE, posX) == 12);
STATIC_ASSERT(sizeof(WEATHER_PARTICLE) == 32);

// HEAP_SLOT_WEATHER while ground particles, motes or sparkles run.
typedef struct WEATHER_STATE
{
    Sint32           entry;    // Resource entry holding the effect's tiles.
    Sint32           tileBase; // Their first tile in VRAM.
    WEATHER_PARTICLE particles[WEATHER_PARTICLE_COUNT];
    Sint32           unused;   // Unused by the weather effects.
    Sint32           stopped;  // Nonzero stops new sparkle bursts.
} WEATHER_STATE;

STATIC_ASSERT(sizeof(WEATHER_STATE) == 1040);

// HEAP_SLOT_WEATHER: the running ground particles, motes or sparkles.
#define WeatherStateWork (*(WEATHER_STATE **)&HeapSlots[HEAP_SLOT_WEATHER])
#endif
