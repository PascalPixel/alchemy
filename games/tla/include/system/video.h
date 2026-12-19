#ifndef ALCHEMY_SYSTEM_VIDEO_H
#define ALCHEMY_SYSTEM_VIDEO_H

// Palette RAM, VRAM, OAM, sprite attributes, affine transforms, and the VRAM
// cache.

#include "types.h"
#include "static_assert.h"
#include "system/io_reg.h"

// Background colour 0, the backdrop shown where no layer draws.
#define PLTT_BACKDROP   (*(volatile Uint16 *)0x05000000)

// Palette RAM sizes and colour counts.
#define BG_PLTT_SIZE    512                  // bytes for 256 background colours
#define BG_PLTT_COLORS  (BG_PLTT_SIZE / 2)   // the background's 256 colours
#define OBJ_PLTT_SIZE   512                  // bytes for 256 sprite colours
#define OBJ_PLTT_COLORS (OBJ_PLTT_SIZE / 2)  // the sprites' 256 colours
#define PLTT_COLORS     (2 * BG_PLTT_COLORS) // palette RAM colours (BG then OBJ)

// 16 palettes of 16 colours
#define BG_PLTT         ((volatile Uint16 *)0x05000000)
// Colours in one 16-colour palette.
#define PALETTE_COLORS  16
// Bytes in one 16-colour palette, as a 16-colour picture's resource begins with
// one.
#define PALETTE_BYTES   (PALETTE_COLORS * 2)
// Colour `color` of 16-colour background palette `palette`.
#define BG_PLTT_COLOR(palette, color)                                          \
    (BG_PLTT[(palette) * PALETTE_COLORS + (color)])
// the sprites' 256 colours
#define OBJ_PLTT ((volatile Uint16 *)0x05000200)
// Colour `color` of 16-colour sprite palette `palette`.
#define OBJ_PLTT_COLOR(palette, color)                                         \
    (OBJ_PLTT[(palette) * PALETTE_COLORS + (color)])

// Where a 15-bit colour keeps its green and blue levels, above red's five bits.
#define RGB_GREEN_SHIFT                  5
#define RGB_BLUE_SHIFT                   10
// A 15-bit colour from its red, green and blue levels (0 to 31 each), as the
// palette stores it: blue in the high bits.
#define RGB(r, g, b)                     (((b) << RGB_BLUE_SHIFT) | ((g) << RGB_GREEN_SHIFT) | (r))

// A 15-bit colour's red, green and blue levels, 0 to 31 each.
#define RGB_RED(color)                   ((color) & 0x1f)
#define RGB_GREEN(color)                 (((color) >> RGB_GREEN_SHIFT) & 0x1f)
#define RGB_BLUE(color)                  (((color) >> RGB_BLUE_SHIFT) & 0x1f)
// A colour channel's brightest level.
#define RGB_LEVEL_MAX                    31
// The brightest colour, every channel at its highest level.
#define RGB_WHITE                        RGB(RGB_LEVEL_MAX, RGB_LEVEL_MAX, RGB_LEVEL_MAX)
// A 15-bit colour's red, green and blue bits.
#define RED_BITS                         RGB(RGB_LEVEL_MAX, 0, 0)
#define GREEN_BITS                       RGB(0, RGB_LEVEL_MAX, 0)
#define BLUE_BITS                        RGB(0, 0, RGB_LEVEL_MAX)
// Video RAM: background tiles and maps, then sprite tiles.
#define VRAM                             0x06000000
// Bytes in a character block, 16 KB.
#define BG_CHAR_SIZE                     16384
// Bytes in a screen block, 2 KB.
#define BG_SCREEN_SIZE                   2048
// Tiles in a row of a screen block, whose map is 32 tiles square.
#define BG_SCREEN_WIDTH                  32
// The bytes of one row of a text background map, 32 entries.
#define MAP_ROW_BYTES                    (BG_SCREEN_WIDTH * 2)
// The words of the same row, two entries a word.
#define MAP_ROW_WORDS                    (MAP_ROW_BYTES / 4)
// Two screen entries in a word, tiles n and n + 1 side by side, for numbering a
// map's tiles two at a time; adding TILE_PAIR_STEP moves both on by two.
#define TILE_PAIR(n)                     ((Uint32)((n) + 1) << 16 | (n))
#define TILE_PAIR_STEP                   ((Uint32)2 << 16 | 2)
// A screen block entry's 16-colour palette, in its top four bits.
#define BG_TILE_PALETTE(n)               ((n) << 12)
// The palette a map entry draws its tile with, 0 to 15.
#define BG_TILE_PALETTE_OF(entry)        (((entry) >> 12) & 0xf)
// A word of eight 4-bit pixels, all colour `color`: one row of a 16-colour
// tile.
#define PIXELS_4BPP(color)               ((color) * 0x11111111u)
// A word of four 8-bit pixels, all colour `color`.
#define PIXELS_8BPP(color)               ((color) * 0x01010101u)

// Background tile memory's 16 KB character block `n`, 0 to 3.
#define BG_CHAR_BLOCK(n)                 ((Uint8 *)VRAM + (n) * BG_CHAR_SIZE)
// The 2 KB screen block `n` of VRAM, 0 to 31, that holds a map.
#define BG_SCREEN_BLOCK(n)               ((Uint8 *)VRAM + (n) * BG_SCREEN_SIZE)
// Bytes in an 8x8 tile of 16 colours.
#define TILE_SIZE_4BPP                   32
// Bytes in an 8x8 tile of 256 colours.
#define TILE_SIZE_8BPP                   64
// The bytes of one pixel row of a 16-colour tile.
#define TILE_ROW_SIZE_4BPP               (TILE_SIZE_4BPP / 8)
// The tiles a sprite of `width` by `height` pixels takes in sprite tile memory,
// counted in its 32-byte steps, of 16 colours and of 256 (two steps a tile): a
// picture's sprites follow one another so.
#define SPRITE_TILES(width, height)      ((width) / 8 * ((height) / 8))
#define SPRITE_TILES_8BPP(width, height) (2 * SPRITE_TILES(width, height))
// Sprite tile memory: the 32 KB from 0x06010000.
#define OBJ_VRAM0                        0x06010000
// Sprite tile memory as bytes, where a sprite's tile number counts from.
#define OBJ_VRAM                         ((Uint8 *)OBJ_VRAM0)

// Screen block 7: BG2's affine map of a battle effect's canvas, a byte a tile.
#define BG_CANVAS_MAP                    ((volatile Sint16 *)BG_SCREEN_BLOCK(7))

// The sprites' attributes.
#define OAM                              ((void *)0x07000000)

// OAM's size in bytes: 128 sprites of 8 bytes.
#define OAM_SIZE                         1024

// A sprite's mode, OAM attribute 0's bits 11..10.
typedef enum SPR_MODE
{
    OBJ_MODE_NORMAL           = 0,
    OBJ_MODE_SEMI_TRANSPARENT = 1, // blended as BLDCNT's first target
    OBJ_MODE_WINDOW           = 2  // drawn into the OBJ window, not shown
} SPR_MODE;

// A sprite's affine mode, OAM attribute 0's bits 9..8: a plain sprite, one
// scaled or turned through its matrix, or one drawn so in a box twice its size
// so that a scale above 1 is not cut off.
typedef enum OAM_AFFINE_MODE
{
    OAM_AFFINE_OFF         = 0,
    OAM_AFFINE_ON          = 1,
    OAM_AFFINE_DOUBLE_SIZE = 3
} OAM_AFFINE_MODE;

// A sprite's colours, OAM attribute 0's bit 13: 16 colours from one of the 16
// palettes, or 256.
typedef enum OBJ_COL
{
    OBJ_COLORS_16  = 0,
    OBJ_COLORS_256 = 1
} OBJ_COL;

// A sprite's shape, OAM attribute 0's bits 15..14; its size, attribute 1's bits
// 15..14, gives its dimensions with it (GBATEK, "LCD OBJ - OAM Attributes").
typedef enum OBJ_SHAPE
{
    OBJ_SHAPE_SQUARE     = 0,
    OBJ_SHAPE_HORIZONTAL = 1, // wider than tall
    OBJ_SHAPE_VERTICAL   = 2  // taller than wide
} OBJ_SHAPE;

// A sprite's attributes 0 and 1 as one word, attr0 | attr1 << 16, the way
// functions that build their own sprite lists write them; x, 0 to 511, is
// shifted into the high half and y, 0 to 255, is the low byte.
#define OBJ_SIZE_8X8                0x00000000
#define OBJ_SIZE_16X16              0x40000000
#define OBJ_SIZE_32X32              0x80000000
#define OBJ_SIZE_64X64              0xc0000000
#define OBJ_SIZE_16X8               0x00004000
#define OBJ_SIZE_32X8               0x40004000
#define OBJ_SIZE_32X16              0x80004000
#define OBJ_SIZE_64X32              0xc0004000
#define OBJ_SIZE_8X16               0x00008000
#define OBJ_SIZE_16X32              0x80008000
#define OBJ_SIZE_32X64              0xc0008000
// Drawn through its affine matrix.
#define OBJ_AFFINE                  0x00000100
// An affine sprite drawn in a box twice its size, so turning never clips it.
#define OBJ_DOUBLE_SIZE             0x00000200
// A sprite's x in the attr01 word of an OAM_WORDS entry, whose attribute 1 is
// its high half.
#define OBJ_X(x)                    ((x) << 16)
// An SPR_MODE.
#define OBJ_MODE(mode)              ((mode) << 10)
// 8bpp tiles, as BGCNT_256_COLORS.
#define OBJ_256_COLORS              0x00002000
// A plain sprite mirrored left to right.
#define OBJ_HFLIP                   0x10000000
// A plain sprite mirrored top to bottom.
#define OBJ_VFLIP                   0x20000000
// Attribute 2 above its tile number: the sprite's priority, 0 in front to 3
// behind, and its 16-colour palette.
#define OBJ_PRIORITY(n)             ((n) << 10)
#define OBJ_PALETTE(n)              ((n) << 12)
// An affine parameter in the high half of an OAM_WORDS entry's attr2 word: the
// entries 4n to 4n + 3 hold affine matrix n's four.
#define OBJ_AFFINE_PARAMETER(value) ((value) << 16)
// Attribute 1's nine bits of x: a sprite left of the screen is at 512 less its
// distance.
#define OBJ_X_MASK                  0x1ff
// Attribute 0's eight bits of y: a sprite's y wraps round at 256 lines.
#define OBJ_Y_MASK                  0xff
// A sprite's place in its attr01 word: x in attribute 1's nine bits and y in
// attribute 0's eight, each wrapped as the screen wraps them.
#define OBJ_POSITION(x, y)          (OBJ_X((x) & OBJ_X_MASK) | ((y) & OBJ_Y_MASK))
// Attribute 2's ten bits of tile number, counted in 4-bit tiles from the start
// of sprite VRAM.
#define OBJ_TILE_MASK               0x3ff

// The affine group. Sprite rotation and scaling: a sprite's transform and the
// OAM matrices this tick hands out for it. Full size in an AFFINE_TRANSFORM's
// 8.8 scales.
#define AFFINE_SCALE_ONE            (1 << 8)

// A sprite's rotation and scale: scales in 8.8 fixed point (AFFINE_SCALE_ONE is
// full size), the angle in 1/65536 turns.
typedef struct AFFINE_TRANSFORM
{
    Uint16 scaleX;  // 8.8 fixed point, read signed
    Uint16 scaleY;  // 8.8 fixed point, read signed
    Uint16 angle;   // 1/65536 turns
    Uint16 padding; // never read; keeps the struct 8 bytes
} AFFINE_TRANSFORM;

// One OAM rotation-scaling matrix: pa, pb, pc and pd in 8.8 fixed point, the
// inverse of the transform the sprite is drawn with.
typedef union OAM_MATRIX
{
    Sint16 coefficients[4]; // pa, pb, pc and pd
    Uint32 rows[2];         // pa and pb, then pc and pd, written whole when
                            // only the diagonal is set.
} OAM_MATRIX;

STATIC_ASSERT(sizeof(AFFINE_TRANSFORM) == 8);
STATIC_ASSERT(offsetof(AFFINE_TRANSFORM, scaleY) == 2);
STATIC_ASSERT(offsetof(AFFINE_TRANSFORM, angle) == 4);
STATIC_ASSERT(sizeof(OAM_MATRIX) == 8);

// The bg_scroll group. The four backgrounds' scroll offsets, written to the
// hardware each VBlank. A background's hardware scroll offsets.
typedef struct BG_SCROLL
{
    Uint16 x, y; // pixels
} BG_SCROLL;

STATIC_ASSERT(sizeof(BG_SCROLL) == 4);

// The oam group. How much of OAM the tick's sprites take. How many OAM entries
// are in use, and the most that may be.
typedef struct OAM_USAGE
{
    Uint16 used;  // 32-bit words DMA copies to OAM each tick; 0 when reset
    Uint16 limit; // OAM_SIZE / 4, all of OAM, when reset
} OAM_USAGE;

STATIC_ASSERT(sizeof(OAM_USAGE) == 4);
STATIC_ASSERT(offsetof(OAM_USAGE, limit) == 2);

// The oam_words group. OAM_WORDS, a sprite entry a function builds by hand and
// DMA copies to OAM. One sprite's two OAM words. volatile: the words are built
// in place for the DMA to copy to OAM.
typedef struct OAM_WORDS
{
    volatile Uint32 attr01; // attr0 | attr1 << 16
    volatile Uint32 attr2;  // attr2 | affine value << 16
} OAM_WORDS;

STATIC_ASSERT(sizeof(OAM_WORDS) == 8);
STATIC_ASSERT(offsetof(OAM_WORDS, attr2) == 4);

// The sprite_metadata group. A sprite's animation metadata, its row of
// SpriteAnimationMetadata. An animation's metadata: the sprite's size, scale
// and offsets, how its pictures are drawn and decoded, its pictures and its
// animation scripts. spriteTop (signed pixels from the actor's feet up to the
// top of its sprite) gives where Mind Read's line starts and what an actor
// carried on top of another is raised by.
typedef struct ANIMATION_METADATA
{
    Uint8   width;          // pixels; 0 marks a row with no sprite
    Uint8   height;         // pixels
    Uint16  scale;          // 8.8 fixed point, 256 full size (a Sprite's scale
                            // over 256)
    Uint8   drawKind;       // ANIMATION_FACING_KIND: which facing table turns
                            // its pictures
    Uint8   animationCount; // scripts in animation
    Sint8   adjustX;        // pixels the sprite is drawn off its position
    Sint8   adjustY;        // pixels the sprite is drawn off its position
    Uint8   spriteTop;      // signed pixels from feet to sprite top (Mind Read,
                            // carried actors)
    Uint8   footprint;      // pixels across the actor stands on, twice its
                            // radius
    Uint8   pictureCodec;   // how its pictures are packed: 1 type-01, 3 LZ,
                            // anything else raw
    void  **pictures;       // null for a sprite whose pictures a cache loads
    Uint8 **animation;      // its command scripts, one per animation number
} ANIMATION_METADATA;

STATIC_ASSERT(sizeof(ANIMATION_METADATA) == 20);
STATIC_ASSERT(offsetof(ANIMATION_METADATA, scale) == 2);
STATIC_ASSERT(offsetof(ANIMATION_METADATA, animationCount) == 5);
STATIC_ASSERT(offsetof(ANIMATION_METADATA, spriteTop) == 8);
STATIC_ASSERT(offsetof(ANIMATION_METADATA, footprint) == 9);
STATIC_ASSERT(offsetof(ANIMATION_METADATA, pictureCodec) == 10);
STATIC_ASSERT(offsetof(ANIMATION_METADATA, pictures) == 12);
STATIC_ASSERT(offsetof(ANIMATION_METADATA, animation) == 16);

// The vram_cache group. The VRAM cache: numbered entries, each holding a run of
// 64-byte blocks of sprite VRAM for a sprite or a loaded picture. The VRAM
// cache's sizes: its entries, the 64-byte blocks of sprite VRAM it hands out,
// and the markers of a free block and a free entry.
typedef enum VRAM_BLOCK_LIMITS
{
    VRAM_CACHE_ENTRY_COUNT    = 96,
    VRAM_BLOCK_COUNT          = 512,
    VRAM_BLOCK_BYTES          = 64,
    VRAM_BLOCK_OWNER_FREE     = 255,
    VRAM_CACHE_OFFSET_FREE    = 65535,
    VRAM_CACHE_SIZE_NO_BLOCKS = 16, // The largest size an entry has while it
                                    // holds no blocks: slVRAMCacheReleaseVRAM
                                    // leaves 1, which keeps the entry taken.
    // the most bytes slVRAMCacheLoad takes at once
    VRAM_CACHE_LOAD_MAX       = 8192
} VRAM_BLOCK_LIMITS;

// The window sprites' glyph tiles (WIN_STATE.glyphTiles), a cache entry kept
// for this one use.
#define VRAM_CACHE_ENTRY_GLYPH_TILES 95

// A sprite slot of the VRAM cache: the size of its block and where the block
// starts in sprite VRAM.
typedef struct VRAM_CACHE_ENTRY
{
    Uint16 size;
    Uint16 offset;
} VRAM_CACHE_ENTRY;

STATIC_ASSERT(sizeof(VRAM_CACHE_ENTRY) == 4);
STATIC_ASSERT(offsetof(VRAM_CACHE_ENTRY, offset) == 2);

// slVRAMCacheLoad's source that clears the entry's VRAM instead of copying.
#define VRAM_CACHE_CLEAR ((const void *)-1)

#endif
