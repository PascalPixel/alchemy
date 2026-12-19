#ifndef ALCHEMY_WEATHER_SPRITES_H
#define ALCHEMY_WEATHER_SPRITES_H

// Tile size and palette shared by motes and ground particles.

#include "system/video.h"

// The weather's sprites: 16 by 16 pictures of 16 colours, four tiles each, in
// the last basic sprite palette (slPaletteLoadBasicSpriteColors loads 0 to 13).
#define WEATHER_PICTURE_BYTES (SPRITE_TILES(16, 16) * TILE_SIZE_4BPP)
#define WEATHER_PALETTE       13
#define OAM_SIZE_16X16        1

#endif
