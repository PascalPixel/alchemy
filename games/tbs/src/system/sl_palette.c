// Canvas fades, through RAM copies of ARM code.

#include "sl_local.h"

// The canvas fades of battle effects, the element glow and the Lucky Wheels. A
// canvas is a buffer of 8-bit pixels, each a step 0 to 63 of a colour ramp.
// Each function copies the canvas to `dest`, the tiles on screen, 16 bytes at a
// time, and shades each group in the canvas as it goes, so what is drawn next
// lands on a dimmer copy of this tick. `amount` holds the step in each of its
// four bytes (CANVAS_FILL_WORD).
#define CANVAS_DEFINE_FADE_BY(name, code, size)                                \
    void name(Uint8 *buf, Uint32 amount, Uint8 *dest, Uint32 bytes)            \
    {                                                                          \
        Uint32 words = (Uint32)size >> 2;                                      \
        Uint32 routine[words];                                                 \
        slDMAXCopy(code, routine, DMA_COPY_WORDS(words), REG_DMA3);            \
        ((void (*)(Uint8 *, Uint32, Uint8 *, Uint32))routine)(                 \
            buf, amount, dest, bytes);                                         \
    }
#define CANVAS_DEFINE_FADE(name, code, size)                                   \
    void name(Uint8 *buf, Uint8 *dest, Uint32 bytes)                           \
    {                                                                          \
        Uint32 words = (Uint32)size >> 2;                                      \
        Uint32 routine[words];                                                 \
        slDMAXCopy(code, routine, DMA_COPY_WORDS(words), REG_DMA3);            \
        ((void (*)(Uint8 *, Uint8 *, Uint32))routine)(buf, dest, bytes);       \
    }

// Raises every pixel in the canvas by `amount`, stopping at 63.
CANVAS_DEFINE_FADE_BY(slColorBufferBrighten,
                      slColorBufferBrightenArm,
                      slColorBufferBrightenCodeSize)
// Lowers every pixel in the canvas by `amount`, stopping at 0.
CANVAS_DEFINE_FADE_BY(slColorBufferDarken,
                      slColorBufferDarkenArm,
                      slColorBufferDarkenCodeSize)
// Scales every pixel to three quarters.
CANVAS_DEFINE_FADE(slColorBufferScaleThreeQuarters,
                   slColorBufferScaleThreeQuartersArm,
                   slColorBufferScaleThreeQuartersCodeSize)
// Halves every pixel.
CANVAS_DEFINE_FADE(slColorBufferHalve,
                   slColorBufferHalveArm,
                   slColorBufferHalveCodeSize)
// As slColorBufferBrighten, skipping groups already all at 63.
CANVAS_DEFINE_FADE_BY(slColorBufferBrightenPartial,
                      slColorBufferBrightenPartialArm,
                      slColorBufferBrightenPartialCodeSize)
// As slColorBufferDarken, skipping groups already all at 0.
CANVAS_DEFINE_FADE_BY(slColorBufferDarkenPartial,
                      slColorBufferDarkenPartialArm,
                      slColorBufferDarkenPartialCodeSize)
// Scales every pixel to three quarters, skipping all-zero groups.
CANVAS_DEFINE_FADE(slColorBufferScaleNonzeroThreeQuarters,
                   slColorBufferScaleNonzeroThreeQuartersArm,
                   slColorBufferScaleNonzeroThreeQuartersCodeSize)
// Halves every pixel, skipping all-zero groups.
CANVAS_DEFINE_FADE(slColorBufferHalveNonzero,
                   slColorBufferHalveNonzeroArm,
                   slColorBufferHalveNonzeroCodeSize)

#undef CANVAS_DEFINE_FADE_BY
#undef CANVAS_DEFINE_FADE
