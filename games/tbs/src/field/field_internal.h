#ifndef ALCHEMY_FIELD_INTERNAL_H
#define ALCHEMY_FIELD_INTERNAL_H

#include "field/field.h"
#include "graphics/render_placement.h"

// Layered-map viewport distances in 16.16 pixels. The followed point is below
// the vertical centre; scroll bounds and camera following share this origin.
enum
{
    FIELD_VIEW_FOCUS_X = toFIXED(120), // followed point from the left edge
    FIELD_VIEW_FOCUS_Y = toFIXED(96),  // followed point from the top edge
    FIELD_VIEW_WIDTH   = toFIXED(240), // the screen's width
    FIELD_VIEW_HEIGHT  = toFIXED(160)  // the screen's height
};

// Where a layout's tileset animation and blend scripts are decoded, in the
// space after the shapes; the world map decodes its tileset animation there
// too.
#define MAPGRID_ANIMATION_SCRIPT (RamMapGridShapes + 4096)
#define MAPGRID_BLEND_SCRIPT     (RamMapGridShapes + 7680)

// One of the world map area's four tile sets, half a character block; they are
// decoded one after another into BgTileBuffer.
#define WORLD_MAP_TILE_SET_BYTES 8192

// A row of SpritePictureCacheSources (sprite_sources.s): the packed resource
// that holds an animation number's pictures, ending at number 0.
typedef struct SPR_PICTURE_CACHE_SOURCE
{
    Uint16 resource;
    Sint16 number;
} SPR_PICTURE_CACHE_SOURCE;

extern SPR_PICTURE_CACHE_SOURCE SpritePictureCacheSources[];

// The debug sprite viewer's ring scale (sprite_viewer_scale.c).
extern const SPR_SCALE          SpriteViewerScale;

#endif
