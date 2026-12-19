// The ground heights and the collision of metatiles and the World Map.

#include "field_internal.h"
#include "world_map_graphics.h"
#include "field/curve.h"
#include "field/field_state.h"
#include "field/map.h"

// A world map collision tile: 4 by 4 values of 4 bits, each for 4 by 4 pixels,
// in 8 bytes.
#define WORLD_MAP_COLLISION_TILE_BYTES   8
#define WORLD_MAP_COLLISION_TILES        256
#define WORLD_MAP_COLLISION_FLYABLE_LAST 8

// How the ground at a point stands to a height (fdMapGridCheckCollisionAt):
// level enough to walk on, rising more than 8 pixels above it, falling more
// than 12 below it, or a wall.
#define GROUND_LEVEL                     0
#define GROUND_RISES                     1
#define GROUND_DROPS                     -1
#define GROUND_WALL                      2

// The ground height functions (MapGridTerrainHeightFunctions): each takes a
// metatile's height samples after its kind byte and a pixel (x, y) within the
// 16x16 metatile, and returns the ground height there in 16.16 pixels.
FIXED fdTerrainGetFlatHeight(const Sint8 *samples)
{
    return samples[0] << CURVE_VALUE_SHIFT;
}

// The height of a slope across x at position (0 to 15 of the metatile): a
// straight line from samples[0] to samples[1].
FIXED fdTerrainGetSlopeXHeight(const Sint8 *samples, Sint32 pos)
{
    Sint32 start;
    Sint32 delta;

    start = samples[0] << CURVE_VALUE_SHIFT;
    delta = ((samples[1] << CURVE_VALUE_SHIFT) - start) * pos;
    return start + delta / CURVE_FULL_STEPS;
}

// A slope along y: from sample 0 at the top to sample 1 at the bottom.
FIXED fdTerrainGetSlopeYHeight(const Sint8 *samples, Sint32 unused, Sint32 pos)
{
    Sint32 base;
    Sint32 offset;

    base   = samples[0] << CURVE_VALUE_SHIFT;
    offset = ((samples[1] << CURVE_VALUE_SHIFT) - base) * pos;
    return base + offset / CURVE_FULL_STEPS;
}

// A step across the diagonal x + y = 15: sample 0 before it, sample 1 after it
// and the higher of the two on it.
FIXED fdTerrainGetStepSumDiagonalHeight(const Sint8 *samples,
                                        Sint32       x,
                                        Sint32       y)
{
    Sint32 first;
    Sint32 second;
    Sint32 maximum;
    Uint32 pos;

    first   = samples[0] << CURVE_VALUE_SHIFT;
    second  = samples[1] << CURVE_VALUE_SHIFT;
    maximum = first;
    if (second > first)
    {
        maximum = second;
    }
    pos = x + y;
    if (pos == CURVE_FULL_STEPS - 1)
    {
        return maximum;
    }
    if (pos < CURVE_FULL_STEPS - 1)
    {
        second = first;
    }
    return second;
}

// A step across the diagonal x = y: sample 0 where y < x, sample 1 where y > x
// and the higher of the two on it.
FIXED fdTerrainGetStepDifferenceDiagonalHeight(const Sint8 *samples,
                                               Sint32       x,
                                               Sint32       y)
{
    Sint32 first;
    Sint32 second;
    Sint32 maximum;
    Sint32 difference;
    Uint32 pos = x;

    first      = samples[0] << CURVE_VALUE_SHIFT;
    second     = samples[1] << CURVE_VALUE_SHIFT;
    maximum    = first;
    if (second > first)
    {
        maximum = second;
    }
    difference = y - pos;
    pos        = difference + CURVE_FULL_STEPS - 1;
    if (pos == CURVE_FULL_STEPS - 1)
    {
        return maximum;
    }
    if (pos < CURVE_FULL_STEPS - 1)
    {
        second = first;
    }
    return second;
}

// A slope that bends on the diagonal x + y = 15: from sample 0 at the top left
// corner to sample 1 on the diagonal to sample 2 at the bottom right.
FIXED fdTerrainGetBendSumDiagonalHeight(const Sint8 *samples,
                                        Sint32       x,
                                        Sint32       y)
{
    Sint32 first;
    Sint32 middle;
    Sint32 last;
    Sint32 result;

    first  = *samples++ << CURVE_VALUE_SHIFT;
    middle = *samples << CURVE_VALUE_SHIFT;
    last   = samples[1] << CURVE_VALUE_SHIFT;
    // x now holds x + y, which is 15 on the diagonal.
    x      = x + y;
    if ((Uint32)x == CURVE_FULL_STEPS - 1)
    {
        result = middle;
    }
    else if ((Uint32)x < CURVE_FULL_STEPS - 1)
    {
        result = first + (middle - first) * x / (CURVE_FULL_STEPS - 1);
    }
    else
    {
        x      = x - (CURVE_FULL_STEPS - 1);
        result = middle + (last - middle) * x / (CURVE_FULL_STEPS - 1);
    }
    return result;
}

// A slope that bends on the diagonal x = y: from sample 0 at the top right
// corner to sample 1 on the diagonal to sample 2 at the bottom left.
FIXED fdTerrainGetBendDifferenceDiagonalHeight(const Sint8 *samples,
                                               Sint32       x,
                                               Sint32       y)
{
    Sint32 first;
    Sint32 second;
    Sint32 third;
    Sint32 difference;
    Sint32 delta;

    first        = *samples++ << CURVE_VALUE_SHIFT;
    second       = samples[0] << CURVE_VALUE_SHIFT;
    third        = samples[1];
    // x now holds y - x + 15, which is 15 on the diagonal.
    difference   = y - x;
    x            = difference + CURVE_FULL_STEPS - 1;
    third      <<= CURVE_VALUE_SHIFT;

    if (x == CURVE_FULL_STEPS - 1)
        return second;

    if ((Uint32)x < CURVE_FULL_STEPS - 1)
    {
        delta      = second - first;
        difference = delta * x / CURVE_FULL_STEPS;
        return first + difference;
    }
    else
    {
        difference *= third - second;
        return second + difference / CURVE_FULL_STEPS;
    }
}

// A raised or sunken rounded square: sample 1 where TerrainRoundedSquareMask is
// 1, sample 0 in the corners.
FIXED fdTerrainGetRoundedSquareHeight(const Sint8 *samples,
                                      Sint32       pos,
                                      Sint32       row)
{
    Sint32 start;

    start = samples[0] << CURVE_VALUE_SHIFT;
    // The weight is 0 or 1, so the result is one sample or the other, never
    // between.
    return start
         + (((samples[1] << CURVE_VALUE_SHIFT) - start)
            * TerrainRoundedSquareMask[pos + (row * CURVE_FULL_STEPS)]);
}

// The height of a step across x at position (0 to 15 of the metatile):
// samples[0] on the metatile's first half, samples[1] on its second.
FIXED fdTerrainGetStepXHeight(const Sint8 *samples, Uint32 pos)
{
    Sint32 value;
    if (pos < CURVE_HALF_STEPS)
        value = samples[0];
    else
        value = samples[1];
    return value << CURVE_VALUE_SHIFT;
}

// A step along y: sample 0 above the middle, sample 1 below it.
FIXED fdTerrainGetStepYHeight(const Sint8 *samples, Uint32 unused, Uint32 pos)
{
    Sint32 value;
    if (pos < CURVE_HALF_STEPS)
        value = samples[0];
    else
        value = samples[1];
    return value << CURVE_VALUE_SHIFT;
}

// As fdTerrainGetSampleTableHeight with x and y swapped.
FIXED fdTerrainGetSampleTableTransposedHeight(const Sint8 *samples,
                                              Uint32       pixelX,
                                              Uint32       pixelY)
{
    return samples[TerrainSampleIndexTable[pixelY + (pixelX << 4)]]
        << CURVE_VALUE_SHIFT;
}

// As fdTerrainGetSampleTableMirroredHeight with x and y swapped.
FIXED fdTerrainGetSampleTableTransposedMirroredHeight(const Sint8 *samples,
                                                      Uint32       row,
                                                      Uint32       pos)
{
    const Uint8 *table = TerrainSampleIndexTable;
    Uint32       index;

    index  = (row << 4) - pos;
    index += CURVE_FULL_STEPS - 1;
    return samples[table[index]] << CURVE_VALUE_SHIFT;
}

// The sample TerrainSampleIndexTable picks for (x, y): a byte per pixel of the
// metatile, row by row.
FIXED fdTerrainGetSampleTableHeight(const Sint8 *samples,
                                    Uint32       pos,
                                    Uint32       row)
{
    return samples[TerrainSampleIndexTable[pos + (row << 4)]]
        << CURVE_VALUE_SHIFT;
}

// The same, with the table mirrored left to right.
FIXED fdTerrainGetSampleTableMirroredHeight(const Sint8 *samples,
                                            Uint32       pos,
                                            Uint32       row)
{
    const Uint8 *table = TerrainSampleIndexTable;
    Uint32       index;

    index  = (row << 4) - pos;
    index += CURVE_FULL_STEPS - 1;
    return samples[table[index]] << CURVE_VALUE_SHIFT;
}

// Above y 8 a step along x from the first sample to the second; below, the
// third.
FIXED fdTerrainGetSplitTopStepHeight(const Sint8 *samples,
                                     Uint32       column,
                                     Uint32       row)
{
    Sint32 value;

    if (row < CURVE_HALF_STEPS)
    {
        if (column < CURVE_HALF_STEPS)
            value = samples[0];
        else
            value = samples[1];
    }
    else
    {
        value = samples[2];
    }
    return value << CURVE_VALUE_SHIFT;
}

// Above y 8 the first sample; below, a step along x from the second to the
// third.
FIXED fdTerrainGetSplitBottomStepHeight(const Sint8 *samples,
                                        Uint32       column,
                                        Uint32       row)
{
    Sint32 value;

    if (row < CURVE_HALF_STEPS)
        value = samples[0];
    else if (column < CURVE_HALF_STEPS)
        value = samples[1];
    else
        value = samples[2];
    return value << CURVE_VALUE_SHIFT;
}

typedef Sint32 (*TERRAIN_HEIGHT_FN)(Uint8 *heights, Sint32 x, Sint32 z);

extern const TERRAIN_HEIGHT_FN MapGridTerrainHeightFunctions[16];

// The ground height the shape at code gives at pixel (x, z) of its metatile, in
// 16.16 pixels: its terrain kind's height function on its samples. UB: the kind
// byte is read, and the samples after it passed, in one unsequenced expression.
#if FIX_UNSEQUENCED_SIDE_EFFECT
#    define fdMapGridGetShapeHeight(code, x, z)                                \
        MapGridTerrainHeightFunctions[(code)[0] & MAPGRID_SHAPE_KIND_MASK](    \
            (code) + 1,                                                        \
            (x) & (MAPGRID_METATILE_PIXELS - 1),                               \
            (z) & (MAPGRID_METATILE_PIXELS - 1))
#else
#    define fdMapGridGetShapeHeight(code, x, z)                                \
        MapGridTerrainHeightFunctions[*(code)++ & MAPGRID_SHAPE_KIND_MASK](    \
            (code),                                                            \
            (x) & (MAPGRID_METATILE_PIXELS - 1),                               \
            (z) & (MAPGRID_METATILE_PIXELS - 1))
#endif

// Returns the ground height of a layer at (x, z) in 16.16 pixels, as The Broken
// Seal's: the height function of the metatile's terrain kind applied to its
// samples.
FIXED fdMapGridGetTerrainHeight(Sint32 layer, FIXED x, FIXED z)
{
    MAP_STATE *map = RamHeapSlots->mapGrid;
    Uint8     *grid;
    Uint8     *code;

    x >>= 16;
    z >>= 16;
    if (map != NULL)
        grid = map->layers[layer & 3].terrainIds;
    else
        grid = MapShapeGrid;
    // A row of the grid is MAPGRID_SIZE metatiles, 1 << 7; a shape is 4 bytes.
    grid += x / MAPGRID_METATILE_PIXELS + (z / MAPGRID_METATILE_PIXELS << 7);
    code  = RamMapCollision + *grid * 4;
    return fdMapGridGetShapeHeight(code, x, z);
}

// Returns the terrain kind of a layer's metatile at (x, z) in 16.16 pixels, as
// The Broken Seal's.
Sint32 fdMapGridGetTerrainKindAt(Sint32 layer, FIXED x, FIXED z)
{
    MAP_STATE *map = RamHeapSlots->mapGrid;
    Uint8     *grid;

    x >>= 16;
    z >>= 16;
    if (map != NULL)
        grid = map->layers[layer & 3].terrainIds;
    else
        grid = MapShapeGrid;
    return RamMapCollision[grid[x / MAPGRID_METATILE_PIXELS
                                + (z / MAPGRID_METATILE_PIXELS << 7)]
                           * 4]
         & MAPGRID_SHAPE_KIND_MASK;
}

// As fdMapGridGetTerrainKindAt, but a rounded square whose two samples differ
// reads as TERRAIN_BUMP.
Sint32 fdMapGridGetTerrainKindOrBumpAt(Sint32 layer, Sint32 x, Sint32 z)
{
    MAP_STATE *map = RamHeapSlots->mapGrid;
    Uint8     *grid;
    Uint8     *code;
    Sint32     kind;

    x >>= 16;
    z >>= 16;
    if (map != NULL)
        grid = map->layers[layer & 3].terrainIds;
    else
        grid = MapShapeGrid;
    code = &RamMapCollision[grid[x / MAPGRID_METATILE_PIXELS
                                 + (z / MAPGRID_METATILE_PIXELS << 7)]
                            * 4];
    kind = code[0];
    if (kind == TERRAIN_ROUNDED_SQUARE && code[1] != code[2])
        kind = TERRAIN_BUMP;
    return kind;
}

// The highest ground at (x, z) and at the four points `reach` away from it
// along x and z, all in 16.16 pixels.
FIXED fdMapGridGetHighestTerrainHeightAround(Sint32 layer,
                                             FIXED  x,
                                             FIXED  z,
                                             FIXED  reach)
{
    FIXED best;
    FIXED height;

    best   = fdMapGridGetTerrainHeight(layer, x, z);
    height = fdMapGridGetTerrainHeight(layer, x - reach, z);
    if (best < height)
        best = height;
    height = fdMapGridGetTerrainHeight(layer, x + reach, z);
    if (best < height)
        best = height;
    height = fdMapGridGetTerrainHeight(layer, x, z - reach);
    if (best < height)
        best = height;
    height = fdMapGridGetTerrainHeight(layer, x, z + reach);
    if (best < height)
        best = height;
    return best;
}

// Gives the metatile at (x, z) of layer the ground height `height`, in 8-pixel
// steps, by tagging its shape with terrain kind 0 at that height.
void fdMapGridSetMetatileHeight(Sint32 x, Sint32 z, Sint32 layer, Sint32 height)
{
    MAP_STATE *map = RamHeapSlots->mapGrid;
    Uint8     *shape;

    shape = MapShapeGrid
          + (map->layers[layer & 3].metatiles
             - (MAP_METATILE *)RamMapMetatileBuffer);
    shape  += (FIELD_METATILE(x)) + FIELD_METATILE(z) * MAPGRID_SIZE;
    *shape  = fdMapShapeFindOrAddStub(layer, 0, height);
}

// The ground height at (x, z) of layer, in 8-pixel steps.
Sint32 fdMapGridGetMetatileHeight(FIXED x, FIXED z, Sint32 layer)
{
    return fdMapGridGetTerrainHeight(layer, x, z) >> CURVE_VALUE_SHIFT;
}

// As fdMapGridGetTerrainKindAt, under the name the scenes' overlays import.
Sint32 fdMapGridGetTerrainKind(Sint32 layer, Sint32 x, Sint32 z)
{
    MAP_STATE *map = RamHeapSlots->mapGrid;
    Uint8     *grid;

    x >>= 16;
    z >>= 16;
    if (map != NULL)
        grid = map->layers[layer & 3].terrainIds;
    else
        grid = MapShapeGrid;
    return RamMapCollision[grid[x / MAPGRID_METATILE_PIXELS
                                + (z / MAPGRID_METATILE_PIXELS << 7)]
                           * 4]
         & MAPGRID_SHAPE_KIND_MASK;
}

// Returns the metatile behavior of a layer's metatile at (x, y) in 16.16
// pixels.
Uint8 fdMapGridGetMetatileBehaviorAt(Sint32 layer, FIXED x, FIXED y)
{
    MAP_STATE    *state;
    MAP_METATILE *metatiles;

    state     = RamHeapSlots->mapGrid;
    x         = FIELD_METATILE(x);
    y         = FIELD_METATILE(y);
    metatiles = (MAP_METATILE *)MapGridMetatileBuffer;
    if (state != NULL)
    {
        metatiles = state->layers[layer & 3].metatiles;
    }
    metatiles += x + y * MAPGRID_SIZE;
    return metatiles->collisionCode;
}

// Sets the metatile behavior of a layer's metatile at (x, y) in 16.16 pixels.
// Writes the metatile in the map's grid; does nothing before the map is set up.
void fdMapGridSetMetatileBehaviorAt(Uint32 layer,
                                    FIXED  x,
                                    FIXED  y,
                                    Uint32 collisionCode)
{
    MAP_STATE *state = RamHeapSlots->mapGrid;

    x                = FIELD_METATILE(x);
    y                = FIELD_METATILE(y);
    if (state != NULL)
    {
        MAP_METATILE *metatiles   = state->layers[layer & 3].metatiles;

        metatiles                += x + y * MAPGRID_SIZE;
        metatiles->collisionCode  = collisionCode;
    }
}

// The height of the ground at (px, pz) (16.16 pixels) on the given layer, less
// base; a layer past 2 reads the shape grid. With no map, or on the World Map,
// it is 0.
FIXED fdMapGridGetTerrainHeightAbove(FIXED  px,
                                     FIXED  pz,
                                     Sint32 layer,
                                     FIXED  base)
{
    Sint32       x     = FIXEDtoINT(px);
    Sint32       z     = FIXEDtoINT(pz);
    MAP_STATE   *map   = RamHeapSlots->mapGrid;
    FIELD_STATE *state = RamHeapSlots->fieldState;
    Uint8       *shapes;
    Uint8       *code;

    if (map == NULL)
        return 0;
    if (state->mode == ACTOR_SYSTEM_WORLD_MAP)
        return 0;
    if (layer <= 2)
        shapes = map->layers[layer].terrainIds;
    else
        shapes = MapShapeGrid;
    code = RamMapCollision
         + shapes[x / MAPGRID_METATILE_PIXELS
                  + (z / MAPGRID_METATILE_PIXELS << 7)]
               * 4;
    return fdMapGridGetShapeHeight(code, x, z) - base;
}

// How the ground at (px, pz) (16.16 pixels) on the given layer stands to
// height: GROUND_WALL, GROUND_RISES, GROUND_DROPS or GROUND_LEVEL. A layer past
// 2 reads the metatile buffer and shape grid. With no map, or on the World Map,
// every point is level.
Sint32
fdMapGridCheckCollisionAt(FIXED px, FIXED pz, Sint32 layer, Sint32 height)
{
    Sint32       x     = FIXEDtoINT(px);
    Sint32       z     = FIXEDtoINT(pz);
    MAP_STATE   *map   = RamHeapSlots->mapGrid;
    FIELD_STATE *state = RamHeapSlots->fieldState;
    Uint8       *metatiles;
    Uint8       *shapes;
    Uint8       *code;
    Sint32       index;
    Sint32       rise;

    if (map == NULL)
        return GROUND_LEVEL;
    if (state->mode == ACTOR_SYSTEM_WORLD_MAP)
        return GROUND_LEVEL;
    if (layer <= 2)
    {
        metatiles = (Uint8 *)map->layers[layer].metatiles;
        shapes    = map->layers[layer].terrainIds;
    }
    else
    {
        metatiles = MapGridMetatileBuffer;
        shapes    = MapShapeGrid;
    }
    index = x / MAPGRID_METATILE_PIXELS + (z / MAPGRID_METATILE_PIXELS << 7);
    metatiles += index * 4;
    shapes    += index;
    if (metatiles[2] == METATILE_BEHAVIOR_WALL)
        return GROUND_WALL;
    code = RamMapCollision + *shapes * 4;
    rise = fdMapGridGetShapeHeight(code, x, z) - height;
    if (rise > toFIXED(8))
        return GROUND_RISES;
    if (rise < -toFIXED(12))
        return GROUND_DROPS;
    return GROUND_LEVEL;
}

// As fdMapGridCheckCollisionAt for the point position (16.16 pixels, read as
// its whole-pixel halves) on the actor's layer, against its ground height.
Sint32 fdMapGridCheckCollision(ACTOR *actor, void *rawPos)
{
    POS         *pos   = rawPos;
    Sint32       x     = ((FIELD_COORDINATE *)&pos->x)->part[0].integer;
    Sint32       z     = ((FIELD_COORDINATE *)&pos->z)->part[0].integer;
    MAP_STATE   *map   = RamHeapSlots->mapGrid;
    FIELD_STATE *state = RamHeapSlots->fieldState;
    Uint8       *metatiles;
    Uint8       *shapes;
    Uint8       *code;
    Sint32       index;
    Sint32       rise;

    if (map == NULL)
        return GROUND_LEVEL;
    if (state->mode == ACTOR_SYSTEM_WORLD_MAP)
        return GROUND_LEVEL;
    if (actor->layer <= 2)
    {
        metatiles = (Uint8 *)map->layers[actor->layer].metatiles;
        shapes    = map->layers[actor->layer].terrainIds;
    }
    else
    {
        metatiles = MapGridMetatileBuffer;
        shapes    = MapShapeGrid;
    }
    index = x / MAPGRID_METATILE_PIXELS + (z / MAPGRID_METATILE_PIXELS << 7);
    metatiles += index * 4;
    shapes    += index;
    if (metatiles[2] == METATILE_BEHAVIOR_WALL)
        return GROUND_WALL;
    code = RamMapCollision + *shapes * 4;
    rise = fdMapGridGetShapeHeight(code, x, z) - actor->groundHeight;
    if (rise > toFIXED(8))
        return GROUND_RISES;
    if (rise < -toFIXED(12))
        return GROUND_DROPS;
    return GROUND_LEVEL;
}

// As fdMapGridCheckCollision, against the actor's height and never
// GROUND_DROPS: the ground the hovering leader (SC_HOVER) cannot float over.
Sint32 fdMapGridCheckCollisionAbove(ACTOR *actor, POS *pos)
{
    Sint32       x     = ((FIELD_COORDINATE *)&pos->x)->part[0].integer;
    Sint32       z     = ((FIELD_COORDINATE *)&pos->z)->part[0].integer;
    MAP_STATE   *map   = RamHeapSlots->mapGrid;
    FIELD_STATE *state = RamHeapSlots->fieldState;
    Uint8       *metatiles;
    Uint8       *shapes;
    Uint8       *code;
    Sint32       index;

    if (map == NULL)
        return GROUND_LEVEL;
    if (state->mode == ACTOR_SYSTEM_WORLD_MAP)
        return GROUND_LEVEL;
    if (actor->layer <= 2)
    {
        metatiles = (Uint8 *)map->layers[actor->layer].metatiles;
        shapes    = map->layers[actor->layer].terrainIds;
    }
    else
    {
        metatiles = MapGridMetatileBuffer;
        shapes    = MapShapeGrid;
    }
    index = x / MAPGRID_METATILE_PIXELS + (z / MAPGRID_METATILE_PIXELS << 7);
    metatiles += index * 4;
    shapes    += index;
    if (metatiles[2] == METATILE_BEHAVIOR_WALL)
        return GROUND_WALL;
    code = RamMapCollision + *shapes * 4;
    if (fdMapGridGetShapeHeight(code, x, z) - actor->y.fixed > toFIXED(8))
        return GROUND_RISES;
    return GROUND_LEVEL;
}

// Returns -1 when the metatile under position (its x, and z less its height) in
// the overhead layer is a wall, else 0; also 0 before the map state exists.
Sint32 fdMapGridIsWallAt(Sint32 *pos)
{
    Sint32 x = pos[0] / toFIXED(1);
    Sint32 z = (Uint32)((pos[2] & FIELD_METATILE_MASK) - pos[1]) / toFIXED(1);
    MAP_STATE    *map = RamHeapSlots->mapGrid;
    MAP_METATILE *metatile;

    if (map == NULL)
        return 0;
    metatile  = map->layers[MAPGRID_LAYER_OVERHEAD].metatiles;
    metatile += x / MAPGRID_METATILE_PIXELS
              + (z / MAPGRID_METATILE_PIXELS) * MAPGRID_SIZE;
    return (metatile->collisionCode != METATILE_BEHAVIOR_WALL) - 1;
}

// The metatile behavior of the world map block under position (blocks 32 pixels
// square on a 32 by 32 grid), which the World Map's step cues answer
// (world_map.c: STEP_CUE_AREA(AREA_DAILA) enters Daila,
// METATILE_BEHAVIOR_WORLD_MAP_IRON meets Iron), or METATILE_BEHAVIOR_WALL where
// the map has no block.
Sint32 fdWorldMapGetBlockMetatileBehavior(WORLD_POS *pos)
{
    Sint32 z = pos->y;
    Sint32 x = pos->x;
    Uint32 index;

    index = ((x / toFIXED(WORLD_MAP_METATILE_PIXELS))
             & (WORLD_MAP_VIEW_METATILES - 1))
          + ((z / toFIXED(WORLD_MAP_METATILE_PIXELS))
             & (WORLD_MAP_VIEW_METATILES - 1))
                * WORLD_MAP_VIEW_METATILES;
#if FIX_TYPE_PUNNING
    return ((const Uint8 *)MetatileTiles)[index * sizeof(WORLD_MAP_BLOCK)
                                          + offsetof(WORLD_MAP_BLOCK, place)];
#else
    return ((WORLD_MAP_BLOCKS *)MetatileTiles)->blocks[index].place;
#endif
}

// Returns the world map's collision value (1-15) at position: from the upper
// collision layer where it has one, else the lower, else
// WORLD_MAP_COLLISION_DEFAULT.
Sint32 fdWorldMapGetCollision(WORLD_POS *pos)
{
    Sint32 halfPixelX = FIXEDtoINT(pos->x) >> 1;
    Sint32 y          = pos->y;
    Sint32 halfPixelY = FIXEDtoINT(y) >> 1;
    Uint32 collisionMetatile;
    Uint32 pixelOffset;
    Uint8  collisionTile;
    Uint8  packedCollisions;
    Uint32 result;

    // Coordinates in 2-pixel units, a tile map's tile 8 of them across.
    collisionMetatile = ((halfPixelY / 8) & (WORLD_MAP_TILE_MAP_WIDTH - 1))
                          * WORLD_MAP_TILE_MAP_WIDTH
                      + ((halfPixelX / 8) & (WORLD_MAP_TILE_MAP_WIDTH - 1));
    pixelOffset   = (((halfPixelY / 2) & 3) << 1) + ((halfPixelX / 4) & 1);

    // The upper layer's collision tiles follow the lower layer's.
    collisionTile = WORLD_MAP_UPPER_TILE_MAP[collisionMetatile];
    packedCollisions =
        *(RamMapCollision
          + WORLD_MAP_COLLISION_TILES * WORLD_MAP_COLLISION_TILE_BYTES
          + collisionTile * WORLD_MAP_COLLISION_TILE_BYTES + pixelOffset);
    if (packedCollisions != 0)
    {
        if (halfPixelX & 2)
            result = packedCollisions >> 4;
        else
            result = packedCollisions & 0xf;
        if (result != 0)
            return result;
    }

    // The lower layer's, at the start of the buffer.
    collisionTile = WORLD_MAP_LOWER_TILE_MAP[collisionMetatile];
    packedCollisions =
        *(RamMapCollision + collisionTile * WORLD_MAP_COLLISION_TILE_BYTES
          + pixelOffset);
    if (packedCollisions != 0)
    {
        if (halfPixelX & 2)
            result = packedCollisions >> 4;
        else
            result = packedCollisions & 0xf;
        if (result != 0)
            return result;
    }

    return WORLD_MAP_COLLISION_DEFAULT;
}

// Returns 0 when the world map at position can be walked on (a place there, and
// collision WORLD_MAP_COLLISION_WALKABLE_FIRST to
// WORLD_MAP_COLLISION_WALKABLE_LAST), else -1.
Sint32 fdWorldMapIsWalkable(void *mover, void *rawPos)
{
    WORLD_POS *pos = rawPos;
    if (fdWorldMapGetBlockMetatileBehavior(pos) != METATILE_BEHAVIOR_WALL)
    {
        if ((Uint32)(fdWorldMapGetCollision(pos)
                     - WORLD_MAP_COLLISION_WALKABLE_FIRST)
            <= WORLD_MAP_COLLISION_WALKABLE_LAST
                   - WORLD_MAP_COLLISION_WALKABLE_FIRST)
            return 0;
    }
    return -1;
}

// Returns 0 where the ship can sail (the sea or shallow water), else -1.
Sint32 fdWorldMapIsSailable(void *mover, void *rawPos)
{
    WORLD_POS *pos = rawPos;
    if (fdWorldMapGetBlockMetatileBehavior(pos) != METATILE_BEHAVIOR_WALL)
    {
        Sint32       collision = fdWorldMapGetCollision(pos);
        FIELD_STATE *state     = RamHeapSlots->fieldState;
        Sint32       mode;

        // Whichever water the ship was last over, it sails the same water; last
        // over ground (SHIP_TERRAIN_GROUND), it sails nowhere.
        mode = state->terrainKind;
        if (mode == SHIP_TERRAIN_SEA)
        {
            if ((Uint32)(collision - WORLD_MAP_COLLISION_SEA_FIRST)
                    <= WORLD_MAP_COLLISION_SEA_LAST
                           - WORLD_MAP_COLLISION_SEA_FIRST
                || collision == WORLD_MAP_COLLISION_SHALLOW_WATER)
                return 0;
        }
        else if (mode == SHIP_TERRAIN_SHALLOWS)
        {
            if ((Uint32)(collision - WORLD_MAP_COLLISION_SEA_FIRST)
                    <= WORLD_MAP_COLLISION_SEA_LAST
                           - WORLD_MAP_COLLISION_SEA_FIRST
                || collision == WORLD_MAP_COLLISION_SHALLOW_WATER)
                return 0;
        }
        else if (mode == SHIP_TERRAIN_SEA_LAST)
        {
            if ((Uint32)(collision - WORLD_MAP_COLLISION_SEA_FIRST)
                    <= WORLD_MAP_COLLISION_SEA_LAST
                           - WORLD_MAP_COLLISION_SEA_FIRST
                || collision == WORLD_MAP_COLLISION_SHALLOW_WATER)
                return 0;
        }
    }
    return -1;
}

// Returns 0 where the flying ship can go, else -1: low down, where it can sail;
// higher, more of the ground by the kind it last flew over.
Sint32 fdWorldMapIsFlyable(ACTOR *mover, void *rawPos)
{
    WORLD_POS *pos = rawPos;
    if (fdWorldMapGetBlockMetatileBehavior(pos) != METATILE_BEHAVIOR_WALL)
    {
        Sint32       collision = fdWorldMapGetCollision(pos);
        FIELD_STATE *state     = RamHeapSlots->fieldState;

        Sint32       height    = mover->y.fixed;

        if (height < toFIXED(4))
        {
            if ((Uint32)(collision - WORLD_MAP_COLLISION_SEA_FIRST)
                    > WORLD_MAP_COLLISION_SEA_LAST
                          - WORLD_MAP_COLLISION_SEA_FIRST
                && collision != WORLD_MAP_COLLISION_SHALLOW_WATER)
                return -1;
            return 0;
        }
        else
        {
            Sint32 mode = state->terrainKind;

            if (mode == SHIP_TERRAIN_SEA)
            {
                if ((Uint32)(collision - WORLD_MAP_COLLISION_SEA_FIRST)
                    <= WORLD_MAP_COLLISION_SHALLOW_WATER
                           - WORLD_MAP_COLLISION_SEA_FIRST)
                    return 0;
            }
            else if (mode == SHIP_TERRAIN_SHALLOWS)
            {
                if ((Uint32)(collision - WORLD_MAP_COLLISION_SEA_FIRST)
                    <= WORLD_MAP_COLLISION_FLYABLE_LAST
                           - WORLD_MAP_COLLISION_SEA_FIRST)
                    return 0;
            }
            else
            {
                if (mode == SHIP_TERRAIN_SEA_LAST)
                {
                    if ((Uint32)(collision - WORLD_MAP_COLLISION_SEA_FIRST)
                        <= WORLD_MAP_COLLISION_FLYABLE_LAST
                               - WORLD_MAP_COLLISION_SEA_FIRST)
                        return 0;
                }
                else
                {
                    if ((Uint32)(collision - WORLD_MAP_COLLISION_SEA_LAST)
                        <= WORLD_MAP_COLLISION_FLYABLE_LAST
                               - WORLD_MAP_COLLISION_SEA_LAST)
                        return 0;
                }
                // XXX (no evidence): what ground collision 10 is, which a
                // battle counts as grassland as it does 7, 8, 11 and 12;
                // nothing in reach shows the World Map's collision under a
                // point, and no text names it.
                if (collision == 10)
                    return 0;
            }
        }
    }
    return -1;
}
