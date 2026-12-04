#ifndef ALCHEMY_WINDOW_SPRITE_H
#define ALCHEMY_WINDOW_SPRITE_H

// Sprites as OAM takes them, and the window sprites: the characters, icons and
// portraits a window carries.

#include "types.h"
#include "static_assert.h"
#include "edition.h"
#include "system.h"

// An icon slot that holds no VRAM cache entry.
#define ICON_NONE VRAM_CACHE_ENTRY_COUNT

// An icon sprite's OAM attributes, as OAM lays them out.
typedef struct ICON_ATTR
{
    Uint8  y;
    Uint8  attr0High;
    Uint16 x         : 9;
    Uint16 attr1High : 7;
    Uint16 tile      : 10;
    Uint16 attr2High : 6;
    Uint16 affineParam; // OAM's fourth halfword, the affine parameter slot
} ICON_ATTR;

STATIC_ASSERT(sizeof(ICON_ATTR) == 8);

// An icon's sprite: its link in the sprite list and its OAM attributes.
typedef struct ICON_SPR
{
    Uint32    link;
    ICON_ATTR attribute;
} ICON_SPR;

STATIC_ASSERT(sizeof(ICON_SPR) == 12);
STATIC_ASSERT(offsetof(ICON_SPR, attribute) == 4);

struct WINDOW;

// Shows ability `abilityId`'s icon as a 16x16 sprite at (x, y) pixels of
// `window`.
Sint32 mnWindowSpriteCreateAbilityIcon(struct WINDOW *window,
                                       Sint32         x,
                                       Sint32         y,
                                       Sint32         abilityId);

// OAM_DATA.matrix's bits for a sprite that is not affine: mirrored left to
// right, top to bottom.
#define OAM_MIRROR_X 8
#define OAM_MIRROR_Y 16

// Attributes zero through two as the hardware lays them out in OAM, plus the
// halfword after them.
typedef struct OAM_DATA
{
    Uint16 y          : 8;  // screen pixels
    Uint16 affineMode : 2;  // 0 plain, 1 affine, 3 affine at double size
    Uint16 objectMode : 2;  // an SPR_MODE
    Uint16 mosaic     : 1;
    Uint16 fullColor  : 1;  // 256 colours instead of a 16-colour palette
    Uint16 shape      : 2;  // 0 square, 1 wide, 2 tall
    Uint16 x          : 9;  // screen pixels
    Uint16 matrix     : 5;  // affine matrix; plain sprite: 8 mirrors
                            // left-right, 16 top-bottom
    Uint16 size       : 2;  // with shape, the sprite's size
    Uint16 index      : 10; // first sprite tile in VRAM
    Uint16 priority   : 2;  // 0 to 3: drawn over backgrounds of the same or
                            // larger priority
    Uint16 palette    : 4;  // 16-colour palette
    Uint16 high;
} OAM_DATA;

STATIC_ASSERT(sizeof(OAM_DATA) == 8);

// A sprite as the depth queue takes it: slOAMAddSpriteAtDepth writes the link
// to the next sprite queued at the same depth, and the OAM attributes follow.
typedef struct QUEUED_SPR
{
    struct QUEUED_SPR *next; // the next sprite queued at its depth
    OAM_DATA           oam;
} QUEUED_SPR;

STATIC_ASSERT(sizeof(QUEUED_SPR) == 12);
STATIC_ASSERT(offsetof(QUEUED_SPR, oam) == 4);

// A window sprite: a sprite in a window's sprite list (a character, an icon or
// a portrait), with its VRAM cache slot and OAM attributes.
typedef struct WINDOW_SPR
{
    struct WINDOW_SPR *next;          // the next sprite in its list
    Sint8              kind;          // a WINDOW_SPR_KIND
    Sint8              motion;        // its WINDOW_SPRITE_MOTION_ motion; 0
                                      // while free
    Uint16             x;             // screen pixels
    Uint16             y;             // screen pixels
    Uint16             unused;
    Uint16             animationStep; // step of its motion's animation
    Sint8              index;         // VRAM cache slot, or a glyph's tile
                                      // after glyphTiles
    Uint8              depth;         // depth slot (slOAMAddSpriteAtDepth);
                                      // higher draws in front
    QUEUED_SPR         sprite;        // queued at its depth each tick
} WINDOW_SPR;

// The queued sprite of window sprite `sprite` (WINDOW_SPR.sprite).
static inline QUEUED_SPR *mnWindowSpriteGetSprite(WINDOW_SPR *sprite)
{
    return &sprite->sprite;
}

// A list of window sprites: its first sprite and the link to append after.
typedef struct WINDOW_SPR_LIST
{
    WINDOW_SPR  *head;
    WINDOW_SPR **tailLink;
} WINDOW_SPR_LIST;

STATIC_ASSERT(sizeof(WINDOW_SPR_LIST) == 8);
STATIC_ASSERT(offsetof(WINDOW_SPR_LIST, tailLink) == 4);

STATIC_ASSERT(offsetof(WINDOW_SPR, animationStep) == 12);

STATIC_ASSERT(offsetof(WINDOW_SPR, depth) == 15);
STATIC_ASSERT(offsetof(WINDOW_SPR, sprite) == 16);
STATIC_ASSERT(offsetof(WINDOW_SPR, sprite.oam) == 20);
STATIC_ASSERT(sizeof(WINDOW_SPR) == 28);

#endif
