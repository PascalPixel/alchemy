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

#endif
