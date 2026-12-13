#ifndef ALCHEMY_SCENE_WATER_RIPPLE_H
#define ALCHEMY_SCENE_WATER_RIPPLE_H

#include "fixed_math.h"
#include "types.h"

// Lemuria and the Eastern Sea islets use the same ripple for the water.
typedef struct WATER_RIPPLE
{
    FIXED  sine;
    Sint32 line;
} WATER_RIPPLE;

// Keep the next entry in the HBlank table in step with the scanline.
static inline Sint32
scWriteRippleLine(Sint16 **lines, Sint32 *line, Sint32 scroll)
{
    *(*lines)++ = scroll;
    return ++*line;
}

#endif
