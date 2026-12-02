// The BGR555 palette scaling kernel, compiled as ARM code: btColorBufferScale
// (color_scale.s) copies it to the stack and runs it there, entered in Thumb
// through ColorBufferScaleKernelCode.

#include "types.h"
#include "system/asm.h"
#include "system/definitions.h"

// Scales count BGR555 colours from source into destination by scale / 256, at
// most 1.0, masking each channel in place.
Sint32 btColorBufferScaleArm(const Uint16 *source,
                             Uint16       *destination,
                             Sint32        scale,
                             Sint32        count)
{
    Sint32 level;
    ASM_REGISTER(Uint32 greenBits, "r6");
    ASM_REGISTER(Uint32 blueBits, "r7");
    ASM_REGISTER(Uint32 redBits, "r8");
    ASM_REGISTER(Uint32 red, "r1");
    ASM_REGISTER(Uint32 green, "r2");
    Uint32 color;
    Uint32 blue;
    Sint32 i;

    level = scale >> 8;
    if (level > 256)
        level = 256;
    greenBits = GREEN_BITS;
    blueBits  = BLUE_BITS;
    redBits   = RED_BITS;
    for (i = 0; i < count; i++)
    {
        color           = *source++;
        red             = color & redBits;
        red            *= level;
        green           = color & greenBits;
        green          *= level;
        blue            = color & blueBits;
        red             = red >> 8 & redBits;
        green           = green >> 8 & greenBits;
        blue            = blue * level >> 8 & blueBits;
        color           = red | green;
        color          |= blue;
        *destination++  = color;
    }
    return 0;
}
