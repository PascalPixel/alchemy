#ifndef ALCHEMY_BATTLE_BLITTER_H
#define ALCHEMY_BATTLE_BLITTER_H

// The canvas blitters battle effects draw with: their clip and mirroring flags,
// blend modes and rectangle-drawing function pointer.

#include "edition.h"
#include "types.h"

struct BATTLE_EFFECT_PARM;

// The flags of a composite draw: clip the picture at the canvas's edges, and
// mirror it.
enum
{
    COMPOSITE_CLIP_X = 1,
    COMPOSITE_CLIP_Y = 2,
    COMPOSITE_FLIP_X = 4,
    COMPOSITE_FLIP_Y = 8,
    COMPOSITE_FLIP   = COMPOSITE_FLIP_X | COMPOSITE_FLIP_Y
};

// How a blitter btEffectBuildBlitter builds lays a picture on the canvas (its
// mode): BLITTER_ADDITIVE adds the picture's levels to the canvas's,
// BLITTER_MAX keeps the brighter of the two, and BLITTER_COPY copies the
// picture as it is.
enum
{
    BLITTER_ADDITIVE,
    BLITTER_MAX,
    BLITTER_TRANSPARENT,
    BLITTER_COPY
};

typedef Sint32 (*DRAW_RECTANGLE)(void       *destination,
                                 const void *source,
                                 Sint32      x,
                                 Sint32      y,
                                 Sint32      width,
                                 Sint32      height);

// Draw a picture centered on (x, y). The dimensions are in pixels.
#define DRAW_CENTERED_RECTANGLE(draw, dest, src, x, y, width, height)          \
    do                                                                         \
    {                                                                          \
        (draw)((dest),                                                         \
               (src),                                                          \
               (x) - (width) / 2,                                              \
               (y) - (height) / 2,                                             \
               (width),                                                        \
               (height));                                                      \
    } while (0)

#endif
