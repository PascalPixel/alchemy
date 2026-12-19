// Characters drawn into windows, as glyph sprites, into a text canvas or as
// tilemap tiles, and the per-tick update that moves and shows the sprites
// windows carry.

#include "window_internal.h"
#include "decoded_text.h"
#include "resource_ids.h"
#include "battle/battle_state.h"
#include "window/articles.h"
#include "window/scales.h"
#include "window/text_font.h"

// The glyph drawer a text canvas window runs from RAM: draws a character at
// pixel (x, y) of the canvas in the given font and returns its width.
typedef Sint32 (*GLYPH_ROUTINE)(
    WINDOW *, Uint32, Uint32, Uint32, const Uint8 *);

// A glyph sprite's size in its OAM attribute 1: 16 by 16, four tiles.
#define GLYPH_SPRITE_SIZE (OBJ_SIZE_16X16 >> 16)

// The glyph drawer's code, which RAM_CODE_LOAD copies to RAM to run, and its
// size, as this symbol's address.
extern const Uint8 mnGlyphDrawCode[];
extern Uint8       mnGlyphDrawCodeSize[];

// Where a glyph sprite sits against its text position, in pixels: the Japanese
// font's glyphs are drawn into their tiles differently (mnTextDrawGlyphPair),
// one pixel further left and two lower.
#define GLYPH_SPRITE_OFFSET_X JAPANESE_OR(1, 2)
#define GLYPH_SPRITE_OFFSET_Y JAPANESE_OR(0, (-2))

// Where the next-page arrow sits on the window interior's last tile, in pixels
// right and down from that tile's corner; it moves with the glyph sprites.
#define PAGE_ARROW_OFFSET_X   JAPANESE_OR(3, 4)
#define PAGE_ARROW_OFFSET_Y   JAPANESE_OR(1, (-1))

// Draws a character of a window's text with its top-left corner at pixel (x, y)
// of the window's interior and returns how far the text advances. A text canvas
// window draws it into the canvas; other windows show it as a sprite carried by
// the window, moving as the text style says. GLYPH_DRAW_PAGE_ARROW shows the
// next-page arrow instead. A sprite glyph takes a window sprite and its four
// tiles from the glyph sheet (WIN_STATE.glyphTiles, four for each sprite); with
// no sprite free nothing is drawn and it returns 0. The sprite stays until its
// window is cleared or closed.
Sint32
mnGlyphDraw(WINDOW *window, Sint32 character, Sint32 x, Sint32 y, Sint32 kind)
{
    WIN_STATE *state = WINDOW_STATE;
    Sint32     width;
    Uint32     spacingX = state->letterSpacing;
    Uint32     spacingY = state->lineSpacing;

    if (kind != GLYPH_DRAW_PAGE_ARROW
        && (window->flags & WINDOW_FLAG_TEXT_CANVAS) != 0)
    {
#if LANGUAGE == LANGUAGE_JAPANESE
        Uint8        *font = NULL;
        GLYPH_ROUTINE draw;
        Sint32        result;
        Sint16        mark;

        // The battle message is drawn in the small font, where a space is 3
        // pixels wide, not 4. A kana's voiced or semi-voiced mark is drawn as a
        // second glyph after it.
        if (RamHeapSlots->battleMsg->window == window)
        {
            font  = slResourceGetTableEntry(RESOURCE_SMALL_FONT);
            width = 3;
            if (character == ' ')
                goto done;
        }
        mark       = FontMarkGlyphCodes[(Uint32)character >> TEXT_MARK_SHIFT];
        character &= (1 << TEXT_MARK_SHIFT) - 1;
        width      = 4;
        if (character != ' ')
        {
            RAM_CODE_LOAD(draw, mnGlyphDrawCode, mnGlyphDrawCodeSize);
            result = draw(window, character, x, y, font);
            {
                Uint16 markCode = mark;

                if (markCode != 0)
                    result += draw(window, markCode, x + result, y, font);
            }
            slHeapRelease(draw);
            return result;
        }
#else
        Uint8        *font;
        GLYPH_ROUTINE draw;
        Sint32        result;

        // A space in the battle message is 3 pixels wide, not 4. The battle
        // message's own font is gone from these editions, but the lookup that
        // fetched it is left, its result unused.
        if (RamHeapSlots->battleMsg->window == window)
        {
            slResourceGetTableEntry(RESOURCE_WINDOW_TILES);
            width = 3;
            if (character == ' ')
                goto done;
        }
        font  = slResourceGetTableEntry(RESOURCE_WINDOW_TILES);
        width = 4;
        if (character != ' ')
        {
            RAM_CODE_LOAD(draw, mnGlyphDrawCode, mnGlyphDrawCodeSize);
            result = draw(window, character, x, y, font);
            slHeapRelease(draw);
            return result;
        }
#endif
    }
    else if (character == ' ')
    {
        width = WINDOW_SPRITE_SPACE_WIDTH;
    }
    else
    {
        Uint32      tiles[32];
        WINDOW_SPR *windowSprite;
        QUEUED_SPR *sprite;
        Sint32      firstTile;

        windowSprite = mnWindowSpriteAcquireFree();
        if (windowSprite == NULL)
            return 0;
        firstTile            = (windowSprite - state->sprites) * 4;
        windowSprite->motion = WINDOW_SPRITE_MOTION_STILL;
        windowSprite->kind   = WINDOW_SPRITE_PLAIN;
        if (kind == GLYPH_DRAW_PAGE_ARROW)
        {
            width                = 1;
            windowSprite->motion = WINDOW_SPRITE_MOTION_PAGE_ARROW;
        }
        else
        {
            switch (state->outline)
            {
                case TEXT_STYLE_SHAKE:
                    windowSprite->motion = WINDOW_SPRITE_MOTION_SHAKE;
                    break;
                case TEXT_STYLE_POP:
                    windowSprite->motion        = WINDOW_SPRITE_MOTION_POP;
                    windowSprite->animationStep = 8;
                    break;
                case TEXT_STYLE_SPIN:
                    windowSprite->motion        = WINDOW_SPRITE_MOTION_SPIN;
                    windowSprite->animationStep = 0;
                    break;
                case TEXT_STYLE_WOBBLE:
                    windowSprite->motion        = WINDOW_SPRITE_MOTION_WOBBLE;
                    windowSprite->animationStep = 0;
                    break;
            }
            {
                Sint32 drawn = mnTextDrawGlyphPair(character, tiles);

                // A glyph drawn 0 pixels wide still advances 1, so it is not
                // taken for "no window sprite free"; the Japanese edition
                // returns the 0.
#if ZERO_WIDTH_GLYPH_ADVANCES
                if (drawn == 0)
                    drawn = 1;
#endif
                width = drawn;
            }
        }

        if ((Uint8)windowSprite->motion == WINDOW_SPRITE_MOTION_PAGE_ARROW)
        {
            sprite = mnWindowSpriteGetSprite(windowSprite);
            if (state->glyphResource == NO_GLYPH_RESOURCE)
                state->glyphResource = slVRAMCacheFindFreeEntry();
            sprite->oam.x = ((Uint16)window->x << 3)
                          + ((window->width - 2) << 3) + PAGE_ARROW_OFFSET_X;
            sprite->oam.y = ((Uint16)window->y << 3)
                          + ((window->height - 2) << 3) + PAGE_ARROW_OFFSET_Y;
        }
        else
        {
            Uint16 *attribute;

            slDMAXCopy(
                tiles,
                (void *)(OBJ_VRAM0
                         + (state->glyphTiles + firstTile) * TILE_SIZE_4BPP),
                DMA_COPY_WORDS(32),
                REG_DMA3);
            attribute = (Uint16 *)&windowSprite->sprite.oam;
            if (state->battleMode & WINDOW_GLYPHS_BLENDED)
                *attribute++ = (y + (spacingY >> 1) + (Uint16)window->y * 8
                                + GLYPH_SPRITE_OFFSET_Y)
                             | OBJ_MODE(OBJ_MODE_SEMI_TRANSPARENT);
            else
                *attribute++ = y + (spacingY >> 1) + (Uint16)window->y * 8
                             + GLYPH_SPRITE_OFFSET_Y;
            *attribute = (x + (spacingX >> 1) + (Uint16)window->x * 8
                          + GLYPH_SPRITE_OFFSET_X)
                       | GLYPH_SPRITE_SIZE;
            attribute[1] = state->glyphTiles + firstTile;
            sprite       = mnWindowSpriteGetSprite(windowSprite);
        }
        windowSprite->depth = OAM_DEPTH_FRONT - 2;
        windowSprite->x     = sprite->oam.x;
        windowSprite->y     = sprite->oam.y;
        windowSprite->index = firstTile;
        windowSprite->next  = NULL;
        mnWindowSpriteAppendToList(&window->sprites, windowSprite);
    }
done:
    return width;
}

// Draws a character as a still glyph sprite on the window at pixel (x, y) of
// its interior and returns its width, or 0 when no window sprite is free.
Sint32 mnGlyphDrawAsSprite(WINDOW *window, Sint32 character, Sint32 x, Sint32 y)
{
    WIN_STATE  *state = RamHeapSlots->windowState;
    Uint32      tiles[32];
    Uint32      spacingX = state->letterSpacing;
    Uint32      spacingY = state->lineSpacing;
    WINDOW_SPR *windowSprite;
    Sint32      firstTile;
    Sint32      width;

    windowSprite = mnWindowSpriteAcquireFree();
    if (windowSprite == NULL)
        return 0;
    firstTile            = (windowSprite - state->sprites) * 4;
    windowSprite->motion = WINDOW_SPRITE_MOTION_STILL;
    windowSprite->kind   = WINDOW_SPRITE_PLAIN;
    width                = mnTextDrawGlyphPair(character, tiles);
    slDMAXCopy(
        tiles,
        (void *)(OBJ_VRAM0 + (state->glyphTiles + firstTile) * TILE_SIZE_4BPP),
        DMA_COPY_WORDS(32),
        REG_DMA3);
    ((Uint16 *)&windowSprite->sprite.oam)[0] =
        y + (spacingY >> 1) + (Uint16)window->y * 8 + GLYPH_SPRITE_OFFSET_Y;
    ((Uint16 *)&windowSprite->sprite.oam)[1] =
        (x + (spacingX >> 1) + (Uint16)window->x * 8 + GLYPH_SPRITE_OFFSET_X)
        | GLYPH_SPRITE_SIZE;
    ((Uint16 *)&windowSprite->sprite.oam)[2] = state->glyphTiles + firstTile;
    windowSprite->depth                      = OAM_DEPTH_FRONT - 2;
    windowSprite->x     = mnWindowSpriteGetSprite(windowSprite)->oam.x;
    windowSprite->y     = mnWindowSpriteGetSprite(windowSprite)->oam.y;
    windowSprite->index = firstTile;
    windowSprite->next  = NULL;
    mnWindowSpriteAppendToList(&window->sprites, windowSprite);
    return width;
}

// Draws a character into the four tiles of a 16 by 16 glyph sprite at dest: the
// symbols of the password that brings The Broken Seal's data over
// (scene/clear.c).
void mnGlyphDrawToTiles(Sint32 character, void *dest)
{
    Uint8 buf[128];

    mnTextDrawGlyphPair(character, (Uint32 *)buf);
    slDMAXCopy(buf, dest, DMA_COPY_WORDS(32), REG_DMA3);
}

// Places a glyph sprite on the window at pixel (x, y) as mnGlyphDrawAsSprite
// does, but draws nothing into it (character is not read), and returns the VRAM
// address of its tiles for the caller to fill, or NULL when no window sprite is
// free.
void *
mnGlyphAddBlankSprite(WINDOW *window, Sint32 character, Sint32 x, Sint32 y)
{
    WIN_STATE    *state = RamHeapSlots->windowState;
    // LEFTOVER(frame): an unused local the ROM's frame reserves and never
    // touches.
    UNUSED Uint32 tiles[32];
    Uint32        spacingX = state->letterSpacing;
    Uint32        spacingY = state->lineSpacing;
    WINDOW_SPR   *windowSprite;
    Sint32        firstTile;
    void         *vram;

    windowSprite = mnWindowSpriteAcquireFree();
    if (windowSprite == NULL)
        return NULL;
    firstTile            = (windowSprite - state->sprites) * 4;
    windowSprite->motion = WINDOW_SPRITE_MOTION_STILL;
    windowSprite->kind   = WINDOW_SPRITE_PLAIN;
    vram =
        (void *)(OBJ_VRAM0 + (state->glyphTiles + firstTile) * TILE_SIZE_4BPP);
    ((Uint16 *)&windowSprite->sprite.oam)[0] =
        y + (spacingY >> 1) + (Uint16)window->y * 8 + GLYPH_SPRITE_OFFSET_Y;
    ((Uint16 *)&windowSprite->sprite.oam)[1] =
        (x + (spacingX >> 1) + (Uint16)window->x * 8 + GLYPH_SPRITE_OFFSET_X)
        | GLYPH_SPRITE_SIZE;
    ((Uint16 *)&windowSprite->sprite.oam)[2] = state->glyphTiles + firstTile;
    windowSprite->depth                      = OAM_DEPTH_FRONT - 2;
    windowSprite->x      = mnWindowSpriteGetSprite(windowSprite)->oam.x;
    windowSprite->y      = mnWindowSpriteGetSprite(windowSprite)->oam.y;
    windowSprite->index  = firstTile;
    windowSprite->next   = NULL;
    // DEAD: motion already holds 1. Reload drops the second store, but
    // the ROM keeps the copy of 1 through mov ip, r3 and mov r2, ip.
    windowSprite->motion = WINDOW_SPRITE_MOTION_STILL;
    mnWindowSpriteAppendToList(&window->sprites, windowSprite);
    return vram;
}

#if (LANGUAGE == LANGUAGE_JAPANESE)
// The tiles a voiced mark takes in place of its own over the border's top edge
// and over a divider; a semi-voiced mark takes the next.
#    define MARK_OVER_BORDER_TILE  30
#    define MARK_OVER_DIVIDER_TILE 14
#endif

// Puts a character into a window's tilemap as a tile, at tile (x, y) of its
// interior; GLYPH_DRAW_PAGE_ARROW instead shows the next-page arrow sprite on
// the interior's last tile. In Japanese, a kana mark goes in the tile above the
// character before it.
void mnWindowPutGlyph(
    WINDOW *window, Uint32 tile, Uint32 x, Uint32 y, Sint32 kind)
{
    WIN_STATE  *state   = WINDOW_STATE;
    Uint16     *tilemap = state->tilemap[0];
    WINDOW_SPR *windowSprite;
    Sint32      firstTile;
    QUEUED_SPR *sprite;
    Uint32      pos;

    if (y > (window->height - 2))
        return;
    if (x > (window->width - 2))
        return;
    if (kind == GLYPH_DRAW_PAGE_ARROW)
    {
        windowSprite = mnWindowSpriteAcquireFree();
        if (windowSprite == NULL)
            return;
        firstTile            = (windowSprite - state->sprites) * 4;
        windowSprite->motion = WINDOW_SPRITE_MOTION_PAGE_ARROW;
        sprite               = mnWindowSpriteGetSprite(windowSprite);
        if (state->glyphResource == NO_GLYPH_RESOURCE)
            state->glyphResource = slVRAMCacheFindFreeEntry();
        sprite->oam.x =
            (window->x << 3) + ((window->width - 2) << 3) + PAGE_ARROW_OFFSET_X;
        sprite->oam.y = (window->y << 3) + ((window->height - 2) << 3)
                      + PAGE_ARROW_OFFSET_Y;
        windowSprite->x     = sprite->oam.x;
        windowSprite->y     = sprite->oam.y;
        windowSprite->index = firstTile;
        windowSprite->next  = NULL;
        // Never true: the arrow's motion was set just above.
        if ((Uint8)windowSprite->motion == 0)
            windowSprite->motion = kind;
        mnWindowSpriteAppendToList(&window->sprites, windowSprite);
    }
    else if (tile <= TEXT_LAST_FONT_CODE)
    {
#if (LANGUAGE == LANGUAGE_JAPANESE)
        if (tile == TEXT_MARK_VOICED || tile == TEXT_MARK_SEMIVOICED)
        {
            // One up and one left of where a character at (x, y) goes. Over the
            // border's top edge or a divider, the mark takes another tile.
            Uint32 line;

            line = (window->y + y) * BG_SCREEN_WIDTH;
            // XXX (no evidence): whether a mark ever lands on a top edge or a
            // divider, where this puts tiles 30 and 31 (in window_tiles_ja.png
            // the HP label's second tile and the PP label) or 14 and 15 (the
            // dividers themselves); the render probe stages scenes only, and
            // cannot open a tla-ja window drawn by tiles with a voiced kana on
            // its top line.
            switch (tilemap[line + (window->x + x)])
            {
                case WINDOW_TILE_BORDER_TOP:
                    tile -= TEXT_MARK_VOICED - MARK_OVER_BORDER_TILE;
                    break;
                case WINDOW_TILE_DIVIDER_HORIZONTAL:
                    tile -= TEXT_MARK_VOICED - MARK_OVER_DIVIDER_TILE;
                    break;
            }
        }
        else
        {
            // Past the border's top-left tile, and only inside the tilemap.
            x++;
            y++;
        }
#else
        // Past the border's top-left tile, and only inside the tilemap.
        x++;
        y++;
#endif
        pos = (window->y + y) * BG_SCREEN_WIDTH + (window->x + x);
        if (pos < BG_SCREEN_WIDTH * DISPLAY_TILE_HEIGHT)
            *(Uint16 *)((Uint32)tilemap + (pos << 1)) = WINDOW_TILE(tile);
    }
}

// A window tilemap's width in tiles, and its entries over the screen's rows.
#define TILEMAP_WIDTH   BG_SCREEN_WIDTH
#define TILEMAP_ENTRIES (TILEMAP_WIDTH * DISPLAY_TILE_HEIGHT)

// Writes value into a window's tilemap at tile (x, y) of its interior, in the
// palette that kind names (TILEMAP_ENTRY_), or as it is for
// TILEMAP_ENTRY_PLAIN; TILEMAP_ENTRY_NONE writes nothing. y -1 is the border's
// top row, where the menus put their page numbers and arrows
// (menu/menu_shared.c); a place beyond the bottom or right border, or outside
// the tilemap, is ignored.
void mnWindowSetTilemapEntry(
    WINDOW *window, Sint32 value, Sint32 x, Sint32 y, Uint32 kind)
{
    Uint16 *map = WINDOW_STATE->tilemap[0];
    Sint32  palette;
    Sint32  cell;

    y += 1;
    x += 1;
    if ((Uint32)y > (Uint32)(window->height - 1))
        return;
    if ((Uint32)x > (Uint32)(window->width - 1))
        return;

    switch (kind)
    {
        case TILEMAP_ENTRY_WINDOW:
            palette = BG_TILE_PALETTE(WINDOW_PALETTE);
            break;
        case TILEMAP_ENTRY_HIGHLIGHT:
            palette = BG_TILE_PALETTE(HIGHLIGHT_PALETTE);
            break;
        case TILEMAP_ENTRY_ICON:
            palette = BG_TILE_PALETTE(STATUS_COLORS_PALETTE);
            break;
        default: palette = 0; break;
    }

    switch (kind)
    {
        case TILEMAP_ENTRY_NONE: return;
        case TILEMAP_ENTRY_HIGHLIGHT:
        case TILEMAP_ENTRY_WINDOW:
        case TILEMAP_ENTRY_ICON:
            cell = (window->y + y) * TILEMAP_WIDTH + (window->x + x);
            if ((Uint32)cell >= TILEMAP_ENTRIES)
                return;
            *(Uint16 *)((Uint8 *)map + (cell << 1)) = palette | value;
            return;
        case TILEMAP_ENTRY_PLAIN:
        default:
            cell = (window->y + y) * TILEMAP_WIDTH + (window->x + x);
            if ((Uint32)cell >= TILEMAP_ENTRIES)
                return;
            *(Uint16 *)((Uint8 *)map + (cell << 1)) = value;
            return;
    }
}

// The steps of WindowSpriteBounceScales: a swell to 1.5 times and back.
#define BOUNCE_SCALE_STEPS 32

// Steps a scaling sprite's animation (WINDOW_SPRITE_MOTION_SWELL to
// WINDOW_SPRITE_MOTION_SHRINK_HALF) and sets its affine scale for this tick.
void mnWindowSpriteUpdateScaleAnimation(WINDOW_SPR *windowSprite)
{
    Sint32           scale  = Q_8_8(1);
    QUEUED_SPR      *sprite = mnWindowSpriteGetSprite(windowSprite);
    AFFINE_TRANSFORM effect;

    switch ((Uint8)windowSprite->motion)
    {
        case WINDOW_SPRITE_MOTION_SWELL:
            scale = WindowSpriteBounceScales[windowSprite->animationStep++
                                             & (BOUNCE_SCALE_STEPS - 1)];
            break;
        case WINDOW_SPRITE_MOTION_SWELL_HALF:
            scale = WindowSpriteBounceScales[windowSprite->animationStep++
                                             & (BOUNCE_SCALE_STEPS - 1)]
                 >> 1;
            break;
        // The shrinks play the bounce's second half at twice its pace.
        case WINDOW_SPRITE_MOTION_SHRINK:
            if (windowSprite->animationStep < BOUNCE_SCALE_STEPS / 4)
                scale =
                    WindowSpriteBounceScales[windowSprite->animationStep++ * 2
                                             + BOUNCE_SCALE_STEPS / 2];
            break;
        case WINDOW_SPRITE_MOTION_SHRINK_HALF:
            if (windowSprite->animationStep < BOUNCE_SCALE_STEPS / 4)
                scale =
                    WindowSpriteBounceScales[windowSprite->animationStep++ * 2
                                             + BOUNCE_SCALE_STEPS / 2]
                    >> 1;
            break;
    }
    if (scale == Q_8_8(1))
    {
        sprite->oam.matrix     = 0;
        sprite->oam.affineMode = OAM_AFFINE_OFF;
        sprite->oam.x          = windowSprite->x;
        sprite->oam.y          = windowSprite->y;
    }
    else
    {
        effect.scaleX      = scale;
        effect.scaleY      = scale;
        effect.angle       = 0;
        sprite->oam.matrix = slOAMMatrixAllocateFromTransform(&effect);
        if (scale > Q_8_8(1))
        {
            sprite->oam.affineMode = OAM_AFFINE_DOUBLE_SIZE;
            // Drawn at double size, so set 8 pixels up and left.
            sprite->oam.x          = windowSprite->x - 8;
            sprite->oam.y          = windowSprite->y - 8;
        }
        else
        {
            sprite->oam.affineMode = OAM_AFFINE_ON;
            sprite->oam.x          = windowSprite->x;
            sprite->oam.y          = windowSprite->y;
        }
    }
}

// A queued sprite (QUEUED_SPR) as mnWindowSpriteUpdateAll writes it: the
// OAM_DATA fields, with the first attribute's y and the bits after it as bytes
// of their own.
typedef struct QUEUED_SPR_BYTES
{
    struct QUEUED_SPR_BYTES *next;
    Uint8                    y;
    Uint8                    affineMode : 2;
    Uint8                    objectMode : 2;
    Uint8                    mosaic     : 1;
    Uint8                    fullColor  : 1;
    Uint8                    shape      : 2;
    Uint16                   x          : 9;
    Uint16                   matrix     : 5;
    Uint16                   size       : 2;
    Uint16                   index      : 10;
    Uint16                   priority   : 2;
    Uint16                   palette    : 4;
} QUEUED_SPR_BYTES;

// A window sprite (WINDOW_SPR) as mnWindowSpriteUpdateAll reads it: its kind,
// motion and index unsigned, and its queued sprite as QUEUED_SPR_BYTES.
typedef struct WINDOW_SPR_BYTES
{
    struct WINDOW_SPR_BYTES *next;
    Uint8                    kind;
    Uint8                    motion;
    Uint16                   x;
    Uint16                   y;
    Uint16                   unused;
    Uint16                   animationStep;
    Uint8                    index;
    Uint8                    depth;
    QUEUED_SPR_BYTES         sprite;
} WINDOW_SPR_BYTES;

// A pop's affine transform as mnWindowSpriteUpdateAll packs it: x and y scale
// and the angle.
typedef struct POP_TRANSFORM
{
    Uint32 scaleX  : 16;
    Uint32 scaleY  : 16;
    Uint32 angle   : 16;
    Uint32 padding : 16;
} POP_TRANSFORM;

// The next-page arrow's pictures, which it turns through as it bobs.
extern const Uint8 WindowSpritePageArrowTiles[];

// articles.c's WindowSpriteWobbleOffsets, as {x, y} pairs, and
// WindowSpriteBounceOffsets.
extern const Sint8 WindowSpriteWobbleOffsets[][2];
extern const Sint8 WindowSpriteBounceOffsets[];

// A picture of the next-page arrow: an 8 by 16 sprite of 256 colors.
#define PAGE_ARROW_PICTURE_BYTES (2 * TILE_SIZE_8BPP)
// The steps of WindowSpriteWobbleOffsets and WindowSpriteBounceOffsets.
#define WOBBLE_STEPS             20
#define HOP_STEPS                16

// The per-tick sprite update: moves each sprite that an open window carries by
// its motion (WINDOW_SPRITE_MOTION_) and queues it for drawing, at its depth
// (WINDOW_SPR.depth).
void mnWindowSpriteUpdateAll(void)
{
    WIN_STATE *state  = WINDOW_STATE;
    WINDOW    *window = state->windows;
    Sint32     i;

    union
    {
        AFFINE_TRANSFORM plain;
        POP_TRANSFORM    packed;
    } effect;

    for (i = 0; i != WINDOW_COUNT; window++, i++)
    {
        WINDOW_SPR_BYTES *windowSprite;
        Uint32            phase;

        if (!(window->flags & WINDOW_FLAG_OPEN))
            continue;
        windowSprite = (WINDOW_SPR_BYTES *)window->sprites.head;
        // The page arrow's picture: one of 8, each shown for 4 frames.
        while (phase = (FrameCount >> 2) & 7, windowSprite != NULL)
        {
            QUEUED_SPR_BYTES *sprite = &windowSprite->sprite;

            switch (windowSprite->motion)
            {
                case WINDOW_SPRITE_MOTION_PAGE_ARROW:
                    // Shown only once it has a VRAM cache slot for its picture.
                    if (state->glyphResource != VRAM_CACHE_ENTRY_COUNT)
                    {
                        const Uint8 *tiles =
                            &WindowSpritePageArrowTiles
                                [phase * PAGE_ARROW_PICTURE_BYTES];

                        sprite->index =
                            slVRAMCacheLoad(state->glyphResource,
                                            PAGE_ARROW_PICTURE_BYTES,
                                            tiles);
                        windowSprite->index = sprite->index;
                        sprite->objectMode  = OBJ_MODE_NORMAL;
                        sprite->mosaic      = 0;
                        sprite->fullColor   = OBJ_COLORS_256;
                        sprite->size        = 0;
                        sprite->shape       = OBJ_SHAPE_VERTICAL;
                        sprite->y =
                            windowSprite->y
                            + WindowSpriteCursorBobOffsets[FrameCount % 80] + 2;
                        sprite->affineMode = OAM_AFFINE_OFF;
                        sprite->matrix     = 0;
                    }
                    break;
                case WINDOW_SPRITE_MOTION_SHAKE:
                    if (FrameCount & 1)
                    {
                        sprite->x =
                            windowSprite->x
                            + (Sint32)(((slRandomBelow(3)) + (slRandomBelow(3)))
                                       >> 1)
                            - 1;
                        sprite->y =
                            windowSprite->y
                            + (Sint32)(((slRandomBelow(3)) + (slRandomBelow(3)))
                                       >> 1)
                            - 1;
                    }
                    break;
                case WINDOW_SPRITE_MOTION_POP:
                    // For its first 8 ticks the glyph is drawn twice its size
                    // in the double-size area, whose middle is the glyph's
                    // middle (GBATEK, "LCD OBJ - OAM Rotation/Scaling
                    // Parameters"). Drawn 5 pixels up and left, the glyph's
                    // pixel 5 across and 5 down stays where it is and the rest
                    // swells out from it.
                    if (windowSprite->animationStep != 0)
                    {
                        effect.packed.scaleX = Q_8_8(2);
                        effect.packed.scaleY = Q_8_8(2);
                        effect.packed.angle  = 0;
                        sprite->matrix =
                            slOAMMatrixAllocateFromTransform(&effect.plain);
                        sprite->affineMode = OAM_AFFINE_DOUBLE_SIZE;
                        sprite->x          = windowSprite->x - 5;
                        sprite->y          = windowSprite->y - 5;
                        windowSprite->animationStep--;
                    }
                    else
                    {
                        sprite->matrix     = 0;
                        sprite->affineMode = OAM_AFFINE_OFF;
                        sprite->x          = windowSprite->x;
                        sprite->y          = windowSprite->y;
                    }
                    break;
                case WINDOW_SPRITE_MOTION_SPIN:
                    // animationStep is the angle, three 256ths of a turn a
                    // tick, a turn in about 85 ticks, while the sprite circles
                    // a point 2 pixels up and left of its place, four pixels
                    // out. The circle runs 3/32 of a turn behind the angle:
                    // 29/32 of a turn on is 3/32 back, and 13/32 is that and
                    // half a turn, which negates the cosine. So the glyph turns
                    // and circles clockwise together.
                    effect.plain.scaleX          = Q_8_8(1);
                    effect.plain.scaleY          = Q_8_8(1);
                    windowSprite->animationStep += TRIG_TURN * 3 / 256;
                    effect.plain.angle           = windowSprite->animationStep;
                    sprite->matrix =
                        slOAMMatrixAllocateFromTransform(&effect.plain);
                    sprite->affineMode = OAM_AFFINE_ON;
                    sprite->x          = windowSprite->x
                              - FIXEDtoINT_FOUR_TIMES(slSin(
                                  effect.plain.angle + TRIG_TURN * 29 / 32))
                              - 2;
                    sprite->y = windowSprite->y
                              - FIXEDtoINT_FOUR_TIMES(slCos(
                                  effect.plain.angle + TRIG_TURN * 13 / 32))
                              - 2;
                    break;
                case WINDOW_SPRITE_MOTION_WOBBLE:
                    if (FrameCount & 1)
                        windowSprite->animationStep++;
                    sprite->x =
                        windowSprite->x
                        + WindowSpriteWobbleOffsets[windowSprite->animationStep
                                                    % WOBBLE_STEPS][0];
                    sprite->y =
                        windowSprite->y
                        + WindowSpriteWobbleOffsets[windowSprite->animationStep
                                                    % WOBBLE_STEPS][1]
                        - 2;
                    break;
                case WINDOW_SPRITE_MOTION_HOP_UP:
                    windowSprite->animationStep++;
                    sprite->y =
                        windowSprite->y
                        - WindowSpriteBounceOffsets[windowSprite->animationStep
                                                    & (HOP_STEPS - 1)];
                    break;
                case WINDOW_SPRITE_MOTION_HOP_DOWN_NEXT_PAGE:
                    windowSprite->animationStep++;
                    sprite->y =
                        windowSprite->y
                        + WindowSpriteBounceOffsets[windowSprite->animationStep
                                                    & (HOP_STEPS - 1)];
                    break;
                case WINDOW_SPRITE_MOTION_HOP_LEFT:
                    windowSprite->animationStep++;
                    sprite->x =
                        windowSprite->x
                        - WindowSpriteBounceOffsets[windowSprite->animationStep
                                                    & (HOP_STEPS - 1)];
                    break;
                case WINDOW_SPRITE_MOTION_HOP_RIGHT:
                    windowSprite->animationStep++;
                    sprite->x =
                        windowSprite->x
                        + WindowSpriteBounceOffsets[windowSprite->animationStep
                                                    & (HOP_STEPS - 1)];
                    break;
                case WINDOW_SPRITE_MOTION_HOP_DOWN_LEFT:
                    windowSprite->animationStep++;
                    sprite->x =
                        windowSprite->x
                        - WindowSpriteBounceOffsets[windowSprite->animationStep
                                                    & (HOP_STEPS - 1)];
                    sprite->y =
                        windowSprite->y
                        + WindowSpriteBounceOffsets[windowSprite->animationStep
                                                    & (HOP_STEPS - 1)];
                    break;
                case WINDOW_SPRITE_MOTION_SWELL:
                case WINDOW_SPRITE_MOTION_SWELL_HALF:
                case WINDOW_SPRITE_MOTION_SHRINK:
                case WINDOW_SPRITE_MOTION_SHRINK_HALF:
                    mnWindowSpriteUpdateScaleAnimation(
                        (WINDOW_SPR *)windowSprite);
                    break;
            }
            if (windowSprite->motion == WINDOW_SPRITE_MOTION_PAGE_ARROW)
            {
                if (state->glyphResource != VRAM_CACHE_ENTRY_COUNT)
                    slOAMAddSpriteAtDepth(sprite, OAM_DEPTH_FRONT);
            }
            else if (windowSprite->motion == WINDOW_SPRITE_MOTION_ON_SCREEN)
            {
                Sint32 x = (Sint16)windowSprite->x;
                Sint32 y = (Sint16)windowSprite->y;

                if ((Uint32)(x + 64) < DISPLAY_WIDTH + 64
                    && (Uint32)(y + 64) < DISPLAY_HEIGHT + 64)
                    slOAMAddSpriteAtDepth(sprite, windowSprite->depth);
            }
            else if (windowSprite->motion != WINDOW_SPRITE_MOTION_HIDDEN)
            {
                slOAMAddSpriteAtDepth(sprite, windowSprite->depth);
            }
            windowSprite = windowSprite->next;
        }
    }
}

#undef GLYPH_SPRITE_OFFSET_X
#undef GLYPH_SPRITE_OFFSET_Y
#undef PAGE_ARROW_OFFSET_X
#undef PAGE_ARROW_OFFSET_Y
#if (LANGUAGE == LANGUAGE_JAPANESE)
#    undef MARK_OVER_BORDER_TILE
#    undef MARK_OVER_DIVIDER_TILE
#endif
