#ifndef ALCHEMY_WORLD_MAP_GRAPHICS_H
#define ALCHEMY_WORLD_MAP_GRAPHICS_H

#include "field/world_map.h"
#include "field/world_map_affine.h"

// The world map's two tile maps, of 64 by 64 one-byte tiles: BG3's, the lower
// layer, and BG2's, the upper, right after it (fdWorldMapEndStillImage).
#define WORLD_MAP_LOWER_TILE_MAP BG_SCREEN_BLOCK(8)
#define WORLD_MAP_UPPER_TILE_MAP BG_SCREEN_BLOCK(10)
#define WORLD_MAP_TILE_MAP_WIDTH 64

#define WORLD_MAP_LAYER_TILES    1024
#define WORLD_MAP_REGION_GROUP   10

// A world map graphics set, a row of WorldMapGraphicsResources.
typedef enum WORLD_MAP_GRAPHICS_RESOURCE
{
    WORLD_MAP_SET_PALETTE,
    WORLD_MAP_SET_ANIMATION,
    WORLD_MAP_SET_METATILE_ATTRIBUTES,
    WORLD_MAP_SET_TILES_1,
    WORLD_MAP_SET_TILES_2,
    WORLD_MAP_SET_TILES_3,
    WORLD_MAP_SET_TILES_4,
    WORLD_MAP_SET_TILES_5,
    WORLD_MAP_SET_TILES_6,
} WORLD_MAP_GRAPHICS_RESOURCE;

// The still image on BG1 (fdWorldMapStartStillImage): 32 by 20 of the map
// screen's tiles, from its fifth row on.
#define STILL_IMAGE_TILES_ACROSS 32
#define STILL_IMAGE_TILE_ROWS    20
#define STILL_IMAGE_FIRST_TILE                                                 \
    (MAP_SCREEN_FIRST_TILE + 4 * STILL_IMAGE_TILES_ACROSS)
#define STILL_IMAGE_WINDOW_TOP     200
#define STILL_IMAGE_WINDOW_BOTTOM  255

#define WORLD_MAP_TILE(coordinate) ((coordinate) >> 25)
#define WORLD_MAP_TILES_ACROSS     32
#define WORLD_MAP_TILE_INDEX(x, y)                                             \
    ((((y) & (WORLD_MAP_TILES_ACROSS - 1)) << 5)                               \
     + ((x) & (WORLD_MAP_TILES_ACROSS - 1)))

// The world map's four graphics sets, the rows of WorldMapGraphicsResources.
typedef enum WORLD_MAP_GRAPHICS
{
    WORLD_MAP_GRAPHICS_DEFAULT,   // the green lands, deserts and mountains
    WORLD_MAP_GRAPHICS_SNOWFIELD, // Snow and ice: Kalt Island, the Northern
                                  // Reaches, Tundaria.
    WORLD_MAP_GRAPHICS_TROPICAL,  // Palm-covered islands in the seas at the
                                  // world's edges, the Apojii Islands among
                                  // them.
    WORLD_MAP_GRAPHICS_BLIZZARD   // Prox and Mars Lighthouse, snow falling.
} WORLD_MAP_GRAPHICS;

typedef enum WORLD_MAP_REGION_KIND
{
    WORLD_MAP_REGIONS_TROPICAL  = 2,
    WORLD_MAP_REGIONS_BLIZZARD  = 3,
    WORLD_MAP_REGIONS_SNOWFIELD = 4
} WORLD_MAP_REGION_KIND;

// The graphics set a group of world map regions is drawn with.
static inline Sint32 fdWorldMapGetRegionGroupGraphics(Sint32 group)
{
    switch (group)
    {
        case WORLD_MAP_REGIONS_BLIZZARD : return WORLD_MAP_GRAPHICS_BLIZZARD;
        case WORLD_MAP_REGIONS_TROPICAL : return WORLD_MAP_GRAPHICS_TROPICAL;
        case WORLD_MAP_REGIONS_SNOWFIELD: return WORLD_MAP_GRAPHICS_SNOWFIELD;
        default                         : return WORLD_MAP_GRAPHICS_DEFAULT;
    }
}

void fdTileMapDrawRowsFromRam(const WORLD_MAP_AFFINE_PAIR *lines,
                              Uint8                       *pixels);
void fdWorldMapBuildScanlineTable(FIXED               pitchSlope,
                                  Sint32             *pos,
                                  WORLD_MAP_SCANLINE *scanline);

#endif
