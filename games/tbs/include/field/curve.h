#ifndef ALCHEMY_CURVE_H
#define ALCHEMY_CURVE_H

// The step counts, value shift, and per-pixel tables of the terrain height
// curves (terrain_tables.c).

#include "types.h"

extern const Uint8 TerrainRoundedSquareMask[256];

// The sample fdTerrainGetSampleTableHeight reads at each position: 0, 1 or 2,
// split along two diagonals.
extern const Uint8 TerrainSampleIndexTable[256];

enum
{
    CURVE_VALUE_SHIFT = 19, // turns a height sample (8-pixel units) into 16.16
                            // fixed-point pixels
    CURVE_HALF_STEPS  = 8,  // pixels to the middle of a 16-pixel metatile
    CURVE_FULL_STEPS  = 16, // pixels across a metatile
};

#endif
