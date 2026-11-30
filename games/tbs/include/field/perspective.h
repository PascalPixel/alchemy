#ifndef ALCHEMY_PERSPECTIVE_H
#define ALCHEMY_PERSPECTIVE_H

// The world map's perspective view state.

#include "fixed_math.h"
#include "static_assert.h"
#include "types.h"

// The world map's perspective view: the followed position, screen shake, view position, window,
// pitch and yaw, tile ids and zoom, in HEAP_SLOT_MAP_GRID where a map keeps its
// MAP_GRID_SCROLL_STATE.
typedef struct WORLD_MAP_VIEW
{
    // The followed point, as in MAP_GRID_SCROLL_STATE.
    Sint32 *origin;
    // The screen shake, as in MAP_GRID_SCROLL_STATE.
    Sint32  shakeX, shakeY, shakeDecay;
    // MAP_GRID_SCROLL_STATE's treasure spots (markers); NULL at load.
    Uint8  *script;
    // MAP_GRID_SCROLL_STATE's flags: REG_DISPCNT bits, BG0 to BG3 and the sprites at load.
    Uint16  shownLayers;
    // MAP_GRID_SCROLL_STATE's wideTiles, 0x80 at load.
    Uint8   wideTiles;
    // As MAP_GRID_SCROLL_STATE from byte 23 up to view at 228: footprints, tileset animations and
    // blend script.
    Uint8   animationsAndBlend[228 - 23];
    // The view's top left, x then y, 16.16 fixed-point pixels.
    FIXED   view[2];
    // The view's bounds, as MAP_GRID_SCROLL_STATE's minX, minY, maxX and maxY, in 16.16 fixed-point
    // pixels: 32, 64, 8160 and 8160 at load, and not read by these names.
    FIXED   scaleX;
    FIXED   scaleY;
    FIXED   limitX;
    FIXED   limitY;
    // Set by fdWorldMapStartStillImage while BG1 shows the drawn map; the tileset animations are
    // then neither suspended nor resumed.
    Sint8   stillImageShown;
    Uint8   unused[3];
    // Screen rows, 0 and 159 at load and 200 and 255 from fdWorldMapStartStillImage; each VBlank
    // copies them to shownTop and shownBottom and picks BG mode 2 or 0 from them.
    Uint16  windowTop;
    Uint16  windowBottom;
    // windowTop as the VBlank last applied it.
    Uint16  shownTop;
    // windowBottom as the VBlank last applied it.
    Uint16  shownBottom;
    // Cleared each VBlank; not set by name.
    Uint16  windowPending;
    Uint8   unusedAfterWindow[6];
    // The world map's tile offsets (ResourceIdWorldMapPerspectiveTiles), each tile LZ-compressed.
    void   *tiles;
    Uint8   unusedAfterTiles[4];
    // 1/65536 turns.
    Uint16  pitch;
    // 1/65536 turns.
    Uint16  yaw;
    // A row of WorldMapGraphicsResources, by terrain.
    Uint32 *resources;
    Uint8   unusedAfterResources[24];
    // The world map tile in each of 16 by 16 grid cells.
    Uint16  tileIds[256];
    // The tile each quarter of each layer's block buffer shows, so an unchanged quarter is not
    // decoded again.
    Uint16  quarterTiles[8];
    // 510 pixels at load.
    Sint32  farPlane;
    // farPlane scaled by the zoom.
    Sint32  distance;
    // The zoom a transition starts from.
    Sint32  prevZoom;
    // 16.16 fixed point, toFIXED(1) full size.
    FIXED   zoom;
    // A zoom transition's length in ticks; 0 when none.
    Sint16  zoomTransitionTicks;
    // Ticks of the transition done.
    Sint16  zoomTransitionStep;
} WORLD_MAP_VIEW;

STATIC_ASSERT(sizeof(WORLD_MAP_VIEW) == 860);
STATIC_ASSERT(offsetof(WORLD_MAP_VIEW, view) == 228);
STATIC_ASSERT(offsetof(WORLD_MAP_VIEW, pitch) == 280);
STATIC_ASSERT(offsetof(WORLD_MAP_VIEW, stillImageShown) == 252);
STATIC_ASSERT(offsetof(WORLD_MAP_VIEW, resources) == 284);
STATIC_ASSERT(offsetof(WORLD_MAP_VIEW, tileIds) == 312);
STATIC_ASSERT(offsetof(WORLD_MAP_VIEW, quarterTiles) == 824);
STATIC_ASSERT(offsetof(WORLD_MAP_VIEW, farPlane) == 840);
STATIC_ASSERT(offsetof(WORLD_MAP_VIEW, zoom) == 852);
STATIC_ASSERT(offsetof(WORLD_MAP_VIEW, prevZoom) == 848);
STATIC_ASSERT(offsetof(WORLD_MAP_VIEW, zoomTransitionTicks) == 856);
STATIC_ASSERT(offsetof(WORLD_MAP_VIEW, zoomTransitionStep) == 858);

// The first tile, in BG1's character base, of the 30 by 20 tile picture of 256 colours that screen
// block 6 numbers: the still image's (fdWorldMapStartStillImage), and the map screen's
// (fdMapScreenShow).
#define WORLD_MAP_STILL_FIRST_TILE 424

#endif
