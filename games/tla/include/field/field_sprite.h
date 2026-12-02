#ifndef ALCHEMY_FIELD_SPRITE_H
#define ALCHEMY_FIELD_SPRITE_H

// An actor's sprite as the field's scenes read it.

#include "fixed_math.h"
#include "types.h"

struct SPR;
struct SPR_ANIMATION;

// SPR (field/sprite.h) as the field's scenes read it: its image's OAM
// attributes as bit fields, its retain, own-scale and sunk-rows bits, its layer
// count and its shadow's first two attributes as bytes, and its shadow's
// attribute 2 as bit fields; the first layer is record.
typedef struct FIELD_SPR
{
    struct SPR           *link; // The link to the next sprite queued at its
                                // depth (struct ANIMATION_SPR_PART's first
                                // word).
    // The image's OAM attributes 0 to 2, x and y in screen pixels.
    Uint16                y           : 8;
    Uint16                affine      : 2;
    Uint16                objectMode  : 2;
    Uint16                mosaic      : 1;
    // 256 colours.
    Uint16                fullColor   : 1;
    Uint16                shape       : 2;
    Uint16                x           : 9;
    Uint16                affineIndex : 5;
    Uint16                size        : 2;
    // First sprite tile in VRAM.
    Uint16                tile        : 10;
    Uint16                priority    : 2;
    Uint16                palette     : 4;
    Uint8                 unusedAfterPalette[2]; // No code names it.
    FIXED                 scale;                 // 16.16 fixed point,
                                                 // toFIXED(1) full size.
    // VRAM cache entry holding its tiles.
    Uint8                 slot;
    Uint8                 retainCacheEntry : 1;
    Uint8                 useOwnScale      : 1;
    Uint8                 sunkRows         : 6; // Rows SPRITE_FLAG_SUNK pushes
                                                // the picture down, or
                                                // SPRITE_FLAG_SHADED tints at
                                                // its foot.
    Uint16                rotation;             // 1/65536 turns.
    // Its picture's size and its offset from its place, in pixels; a width of
    // zero marks a free sprite.
    Uint8                 width;
    Uint8                 height;
    Sint8                 offsetX;
    Sint8                 offsetY;
    Uint8                 lastNo;          // The animation number last
                                           // selected, saved with the actor's
                                           // snapshot.
    Uint8                 dirty;           // Nonzero redraws its pixels into
                                           // VRAM when next drawn.
    Uint8                 flags;           // The sprite flags (SPR_FLAG), saved
                                           // with the actor's snapshot; zeroed
                                           // for sprites shown without them.
    Uint8                 count;           // The layer count (SPR.count),
                                           // cleared with the first layer.
    Uint8                 unusedShadow[8]; // The shadow's link and attributes 0
                                           // and 1; no code names them.
    // The shadow's OAM attribute 2.
    Uint16                shadowTile     : 10;
    Uint16                shadowPriority : 2;
    Uint16                shadowPalette  : 4;
    Uint8                 unusedAfterShadowPalette[2]; // No code names it.
    struct SPR_ANIMATION *record; // Released by fdSpriteAnimationClearStub.
} FIELD_SPR;

// The depth a sprite the scene draws itself takes past its screen row, just
// behind an actor's image (+ PLACEMENT_IMAGE_DEPTH, field/field.h) and shadow
// (two slots less) at the same spot: light sprites, a hole's mask, map metatile
// sprites, fountains and ropes.
#define SCENE_SPRITE_DEPTH 58

#endif
