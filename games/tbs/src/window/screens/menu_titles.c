// The pictures the menus show: the headings and command icons, with their bob
// and pulse, the range icons of the battle lists, the page arrows, icons and
// portraits loaded into the VRAM cache, the link battle timer's window, and the
// battle command row's icons on BG1 with its priority.

#include "../screens_internal.h"

// A row of a command icon's 8x8 tiles, four across, as a sprite holds them.
#define COMMAND_ICON_TILE_ROW_BYTES (4 * TILE_SIZE_8BPP)

// Decompresses picture `picture` of MenuTitlePictures, a 64x16 heading (Save,
// Continue, Copy, Erase, Battle, Link, Pause, Setup) of 512 bytes, into VRAM
// slot `slot`, through a 1 KB staging block in HEAP_SLOT_TILE_SCRATCH.
void mnTitleLoad(Sint32 picture, Sint32 slot)
{
    void *stagingBuf = slHeapSlotAllocateEWRAM(HEAP_SLOT_TILE_SCRATCH, 1024);
    const Uint8 *resource = MenuTitlePictures[picture];

    if (slot < VRAM_CACHE_ENTRY_COUNT)
    {
        slDecompressByteLZ(resource, stagingBuf);
        slVRAMCacheLoad(slot, 512, stagingBuf);
        slHeapSlotRelease(HEAP_SLOT_TILE_SCRATCH);
    }
}

// Shows heading `picture` of MenuTitlePictures as two 32x16 sprites side by
// side at (x, y) in `window`, on draw layer 253, and returns the left one (the
// right one follows it in the window's list).
WINDOW_SPR *mnTitleCreate(Sint32 picture, WINDOW *window, Sint32 x, Sint32 y)
{
    Sint32      slot;
    WINDOW_SPR *first;
    WINDOW_SPR *second;

    slot = slVRAMCacheFindFreeEntry();
    if (slot >= VRAM_CACHE_ENTRY_COUNT)
        return NULL;

    // Each half is 8 tiles. Neither sprite is checked for NULL.
    mnTitleLoad(picture, slot);
    first = mnWindowSpriteCreate(slot, WINDOW_SPRITE_SIZE_32X16, window, x, y);
    first->depth = OAM_DEPTH_FRONT - 2;
    second =
        mnWindowSpriteCreate(slot, WINDOW_SPRITE_SIZE_32X16, window, x + 32, y);
    second->depth             = OAM_DEPTH_FRONT - 2;
    // The right half's tiles, after the left half's 8.
    second->sprite.oam.index += 8;
    return first;
}

// Bobs the two sprites of a pair (see mnTitleCreate) up and down by
// MenuTitleBobOffsets, one step every four ticks.
void mnTitleBob(WINDOW_SPR *sprite)
{
    Sint32 y;

    // The VBlank interrupt counts FrameCount, so each sprite reads it afresh.
    y = (Uint8)sprite->y
      + MenuTitleBobOffsets[(*(volatile Uint32 *)&FrameCount >> 2) & 7];
    sprite->sprite.oam.y = y;
    sprite               = sprite->next;
    y                    = (Uint8)sprite->y
      + MenuTitleBobOffsets[(*(volatile Uint32 *)&FrameCount >> 2) & 7];
    sprite->sprite.oam.y = y;
}

// Decompresses command icon `icon` (a 32x32 picture of 256 colours, 1 KB) into
// VRAM slot `slot`, remapping the colours of its top three rows of tiles by
// table when `remap` is nonzero.
void mnCommandIconLoad(Sint32 icon, Sint32 slot, Sint32 remap)
{
    Sint32  size        = COMMAND_ICON_BYTES;
    void   *buf         = slHeapSlotAllocateEWRAM(HEAP_SLOT_TILE_SCRATCH, size);
    Uint16 *offsetTable = slResourceGetTableEntry(RESOURCE_COMMAND_ICONS);

    if (slot < VRAM_CACHE_ENTRY_COUNT)
    {
        slDecompressByteLZ((void *)((Uint32)offsetTable + offsetTable[icon]),
                           buf);
        if (remap != 0)
            fdSpriteColorRemapPixelsStub(buf, 3 * COMMAND_ICON_TILE_ROW_BYTES);
        slVRAMCacheLoad(slot, size, buf);
        slHeapSlotRelease(HEAP_SLOT_TILE_SCRATCH);
    }
}

// Shows command icon `icon` (see mnCommandIconLoad) as a 32x32 256-colour
// sprite at (x, y) in `window`, on draw layer 251.
WINDOW_SPR *mnCommandIconCreate(
    Sint32 icon, Sint32 remap, WINDOW *window, Sint32 x, Sint32 y)
{
    Sint32      slot;
    WINDOW_SPR *sprite;

    slot   = slVRAMCacheFindFreeEntry();
    sprite = NULL;
    if (slot != VRAM_CACHE_ENTRY_COUNT)
    {
        mnCommandIconLoad(icon, slot, remap);
        sprite =
            mnWindowSpriteCreate(slot, WINDOW_SPRITE_SIZE_32X32, window, x, y);
        sprite->sprite.oam.fullColor = 1;
        sprite->depth                = OAM_DEPTH_FRONT - 4;
    }
    return sprite;
}

// Makes `sprite` pulse: scales it about its centre by WindowSpritePulseScales
// (in 1/65536, used in 1/256), one step every two ticks, and puts it on draw
// layer 252.
void mnWindowSpritePulse(WINDOW_SPR *sprite)
{
    Sint32 scale = WindowSpritePulseScales[(FrameCount >> 1) & 7] / 256;
    AFFINE_TRANSFORM transform;

    if (sprite != 0)
    {
        transform.scaleX = scale;
        transform.scaleY = scale;
        transform.angle  = 0;
        sprite->sprite.oam.matrix =
            slOAMMatrixAllocateFromTransform(&transform);
        // Affine mode 3 doubles the sprite's box, so it moves up and left by 16
        // pixels (-16 in the 16-bit x and 8-bit y) to keep its centre.
        sprite->sprite.oam.affineMode = 3;
        sprite->sprite.oam.x          = sprite->x + (Uint16)-16;
        sprite->sprite.oam.y          = (Uint8)sprite->y + (Uint8)-16;
        sprite->depth                 = OAM_DEPTH_FRONT - 3;
    }
}

// The range icons' two sets of six, each a pair of tiles (16 words).
#define RANGE_PATTERN_SET_COUNT  2
#define RANGE_PATTERN_COUNT      6
#define RANGE_PATTERN_PAIR_WORDS 16
// The first of the range icons' BG tiles, which mnRangeIconDraw draws as
// tilemap entries.
#define RANGE_ICON_FIRST_TILE    788

// Builds the twelve range icons the battle lists draw beside an ability
// (mnRangeIconDraw), each a row of bars, as the 24 BG tiles from
// RANGE_ICON_FIRST_TILE: icon n is a centre tile and an end tile, filled with
// WINDOW_BACKGROUND_COLOR, then marked row by row by XOR with
// MenuBarPatternRows (its colour 5 turns the fill to colour 1). Pattern p of
// either set has 2p + 1 bars; the first set steps them down from the tallest at
// the centre, the second draws them all one height, a row shorter than that
// centre bar.
UNREAD_RESULT mnRangeIconBuildTiles(void)
{
    Uint32 *vram =
        (Uint32 *)(BG_CHAR_BLOCK(0) + RANGE_ICON_FIRST_TILE * TILE_SIZE_4BPP);
    Sint32 patternSet;
    Sint32 patternIndex;

    for (patternSet = 0; patternSet < RANGE_PATTERN_SET_COUNT; patternSet++)
    {
        for (patternIndex = 0; patternIndex < RANGE_PATTERN_COUNT;
             patternIndex++)
        {
            Uint32 *tile =
                vram
                + patternSet * (RANGE_PATTERN_COUNT * RANGE_PATTERN_PAIR_WORDS)
                + patternIndex * RANGE_PATTERN_PAIR_WORDS;
            Sint32 row;

            slWordsFill(tile, 64, TEXT_CANVAS_BACKGROUND_WORD);
            for (row = 1; row <= 7; row++)
            {
                Sint32 srcPattern = patternIndex;

                if (patternSet == 1 && row <= 1)
                {
                    continue;
                }
                if (patternSet == 0 && patternIndex > row - 2)
                {
                    srcPattern = row - 2;
                    if (srcPattern < 0)
                    {
                        srcPattern = 0;
                    }
                }
                tile[row]     = mnXorWord(tile[row],
                                      MenuBarPatternRows[srcPattern].firstTile);
                tile[row + 8] = mnXorWord(
                    tile[row + 8], MenuBarPatternRows[srcPattern].secondTile);
            }
        }
    }
}

// Draws range icon `pattern`, how many targets an ability reaches, across tiles
// (x, y) to (x + 2, y) of `window`'s interior: its end tile mirrored, its
// centre tile and its end tile, in the UI palette.
UNREAD_RESULT mnRangeIconDraw(
    WINDOW *window, Sint32 x, Sint32 y, Sint32 pattern, Sint32 unused)
{
    Sint32 patternOffset = pattern * 2;
    Sint32 rightTile = patternOffset + WINDOW_TILE(RANGE_ICON_FIRST_TILE + 1);

    mnWindowSetTilemapEntry(window, TILE_HFLIP | rightTile, x, y, 0);
    mnWindowSetTilemapEntry(window,
                            patternOffset + WINDOW_TILE(RANGE_ICON_FIRST_TILE),
                            x + 1,
                            y,
                            0);
    mnWindowSetTilemapEntry(window, rightTile, x + 2, y, 0);
}

// A 4bpp tile row's eighth pixel, in the top four bits of its word.
#define ROW_LAST_PIXEL_SHIFT 28

// Merges two 8x8 4bpp tiles row by row into `output`: `second` moved `shift`
// pixels (right when positive, left when negative), drawn over `first`, which
// shows wherever the moved pixel is colour 0.
void mnGraphicsMergeShiftedTileRows(Uint32 *first,
                                    Uint32 *second,
                                    Uint32 *output,
                                    Sint32  shift)
{
    Sint32 oppositeShift;
    Sint32 rightShift;
    Sint32 leftShift;
    Sint32 row;

    oppositeShift = -shift;
    row           = 0;
    rightShift    = oppositeShift * 4;
    leftShift     = shift * 4;

    for (; row <= 7; row++)
    {
        Uint32 result;
        Uint32 shifted;
        Uint32 fallback;
        Sint32 pixel;

        shifted  = *second++;
        result   = 0;
        fallback = *first++;
        if (shift < 0)
            shifted >>= rightShift;
        else
            shifted <<= leftShift;

        for (pixel = 0; pixel < 8; pixel++)
        {
            result <<= 4;
            if (shifted >= 1u << ROW_LAST_PIXEL_SHIFT)
                result += shifted >> ROW_LAST_PIXEL_SHIFT;
            else
                result += fallback >> ROW_LAST_PIXEL_SHIFT;
            shifted  <<= 4;
            fallback <<= 4;
        }

        *output++ = result;
    }
}

// Draws the two page arrows (PageArrowTiles) into the two tiles at VRAM address
// `offset`, sliding outward: the left arrow 2 or 3 pixels to the left, the
// right one as far to the right, eight ticks each.
void mnPageArrowsDraw(Sint32 offset)
{
    Sint32 phase = (TickCount >> 2) & 3;

    // Phases 0 to 3 of a 16-tick cycle become shifts 2, 2, 3, 3.
    if (phase > 2)
    {
        phase = 2;
    }
    if (phase <= 0)
    {
        phase = 1;
    }
    phase++;
    mnGraphicsMergeShiftedTileRows(
        (Uint32 *)(BG_CHAR_BLOCK(0)
                   + (WINDOW_TILE_BORDER_TOP & TILE_NUMBER_MASK)
                         * TILE_SIZE_4BPP),
        (Uint32 *)PageArrowTiles,
        (Uint32 *)offset,
        -phase);
    mnGraphicsMergeShiftedTileRows(
        (Uint32 *)(BG_CHAR_BLOCK(0)
                   + (WINDOW_TILE_BORDER_TOP_RIGHT & TILE_NUMBER_MASK)
                         * TILE_SIZE_4BPP),
        (Uint32 *)(PageArrowTiles + TILE_SIZE_4BPP),
        (Uint32 *)(offset + TILE_SIZE_4BPP),
        phase);
}

// Copies the UI's ten digit tiles ('0' to '9', tiles 48 to 57) twice into
// `dest`, each pixel mapped through GraphicsExpandNibbleTable: first with
// colour 1 drawn as colour 10, then unchanged.
void mnGraphicsExpandVRAMTilesByColorTable(Uint16 *dest)
{
    Sint32 copy          = 0;
    Sint32 paletteOffset = 0;
    Sint32 destStep      = 0;

    // The first copy goes from byte 0, the second from byte 320, after the
    // first's ten tiles.
    for (; copy <= 1; copy++)
    {
        Sint32 digit      = 0;
        Sint32 destOffset = (destStep + copy) << 6;

        do
        {
            Uint16 *output = (Uint16 *)((Uint8 *)dest + destOffset);
            Uint16 *src    = (Uint16 *)(BG_CHAR_BLOCK(0) + '0' * TILE_SIZE_4BPP
                                     + digit * TILE_SIZE_4BPP);
            Sint32  column;

            // A tile is 16 halfwords of four pixels each.
            for (column = 0; column <= 15; column++)
            {
                Uint32 packed   = *src++;
                Uint32 expanded = 0;
                Sint32 nibble   = 0;

                do
                {
                    Uint32 color = GraphicsExpandNibbleTable[(packed & 0xf)
                                                             + paletteOffset]
                                << (nibble * 4);
                    nibble++;
                    packed   >>= 4;
                    expanded  |= color;
                } while (nibble <= 3);

                *output++ = expanded;
            }

            digit++;
            destOffset += TILE_SIZE_4BPP;
        } while (digit <= 9);

        paletteOffset += PALETTE_COLORS;
        destStep      += 4;
    }
}

// Builds icon `resource` (0 to 31) of IconMiscellaneousIconPointers, the table
// the status icons come from (mnIconDrawMiscellaneous), in a transfer block
// taken from HEAP_SLOT_ICON_TRANSFER, reloads VRAM cache entry `index` with it
// and returns the entry's first tile.
Sint32 mnStatusIconLoadIntoSlot(Sint32 resource, Sint32 index)
{
    Sint32         result;
    ICON_TRANSFER *state;

    state = slHeapSlotAllocateEWRAM(HEAP_SLOT_ICON_TRANSFER, sizeof(*state));
    mnIconDrawMiscellaneous(resource);
    result = slVRAMCacheReload(index, (Sint32)state->tiles);
    slHeapSlotRelease(HEAP_SLOT_ICON_TRANSFER);
    return result;
}

// Builds the icon of inventory item `resource` (the count above one and both
// marks) in a transfer block taken from HEAP_SLOT_ICON_TRANSFER, reloads VRAM
// cache entry `index` with it and returns the entry's first tile.
Sint32 mnItemIconLoadIntoSlot(Sint32 resource, Sint32 index)
{
    Sint32         result;
    ICON_TRANSFER *state;

    state = slHeapSlotAllocateEWRAM(HEAP_SLOT_ICON_TRANSFER, sizeof(*state));
    mnItemIconCompose(resource,
                      ICON_COUNT_ABOVE_ONE | ICON_EQUIPPED | ICON_BROKEN);
    result = slVRAMCacheReload(index, (Sint32)state->tiles);
    slHeapSlotRelease(HEAP_SLOT_ICON_TRANSFER);
    return result;
}

// Builds the icon of ability `resource` in a transfer block taken from
// HEAP_SLOT_ICON_TRANSFER, reloads VRAM cache entry `index` with it and returns
// the entry's first tile.
Sint32 mnAbilityIconLoadIntoSlot(Sint32 resource, Sint32 index)
{
    Sint32         tile;
    Sint32         slot;
    Sint32         result;
    ICON_TRANSFER *state;

    state = slHeapSlotAllocateEWRAM(HEAP_SLOT_ICON_TRANSFER, sizeof(*state));
    slot  = index;
    mnAbilityBuildIconTiles(resource, 0, &slot, &tile, 1);
    result = slVRAMCacheReload(index, (Sint32)state->tiles);
    slHeapSlotRelease(HEAP_SLOT_ICON_TRANSFER);
    return result;
}

// Loads the portrait of character `member` (ISAAC to PIERS, 0 to 7; any higher
// value shows Isaac's) into VRAM cache entry `cacheSlot`, in PORTRAIT_PALETTE,
// and returns its first tile.
Sint32 mnPortraitLoad(Uint32 member, Sint32 cacheSlot)
{
    Sint32 tile;
    Sint32 slot;
    Uint32 portrait;

    portrait = member;
    slot     = cacheSlot;
    if (portrait > (Uint32)PIERS)
    {
        portrait = 0;
    }
    if (gmFlagGetStub(FLAG_CHILDHOOD) != 0)
    {
        switch (portrait)
        {
            case ISAAC: portrait = PORTRAIT_ISAAC_CHILD; break;
            case GARET: portrait = PORTRAIT_GARET_CHILD; break;
        }
    }
    mnIconLoadWithPalette(portrait, 0, &slot, &tile, PORTRAIT_PALETTE, 1);
    return tile;
}

// Returns WindowSpritePointerTiles[0], whatever `index` is. The battle engine's
// prompt reads it by stub call (btMessageWaitForAdvanceAt).
Sint32 mnWindowSpriteGetPointerTiles(Sint32 index)
{
    if (index != 0)
        index = 0;
    return WindowSpritePointerTiles[index];
}

// Copies the 4bpp decoder into RAM, calls it with the transfer's encoded source
// and byte buffer, then releases the copied code.
UNUSED void mnIconDecompress(ICON_TRANSFER *state)
{
    RAM_CODE_LOAD_SLOT(HEAP_SLOT_RAM_CODE_TEMP,
                       mnTileDecompress4bpp,
                       TileDecompress4bppCodeSize);
    ((void (*)(const void *, Uint8 *))((HEAP_STATE *)HeapSlots)
         ->slots[HEAP_SLOT_RAM_CODE_TEMP])(state->encoded, state->input);
    slHeapSlotRelease(HEAP_SLOT_RAM_CODE_TEMP);
}

// How the link timer's heading is drawn: Spanish and French at a pixel offset
// (mnTextDrawStringAtOffset), the others one tile a character
// (mnTextDrawStringInWindow).
#define LINK_COUNTDOWN_DRAW_HEADING                                            \
    BY_LANGUAGE(mnTextDrawStringInWindow,                                      \
                mnTextDrawStringInWindow,                                      \
                mnTextDrawStringInWindow,                                      \
                mnTextDrawStringAtOffset,                                      \
                mnTextDrawStringAtOffset,                                      \
                mnTextDrawStringInWindow)

// Opens the link battle timer's window, 6 by 4 tiles at the top left, with its
// heading (LinkTimeLabelString), and returns it; the seconds go under the
// heading (mnBattleMenuUpdate), which keeps the window in
// BATTLE_MENU_STATE.timerWindow until the commands are chosen.
WINDOW *mnLinkCreateCountdownLabelWindow(void)
{
    WINDOW *window = mnWindowCreate(0, 0, 6, 4, MENU_WINDOW_FLAGS);

    LINK_COUNTDOWN_DRAW_HEADING(LinkTimeLabelString, window, 0, 0);
    return window;
}

// Decodes command icon `icon` (ResourceIdCommandIcons, 1 KB of 256-colour
// pixels) in a block taken from HEAP_SLOT_ICON_TRANSFER, reloads VRAM cache
// entry `slotIndex` with it and returns the entry's first tile.
Sint32 mnCommandIconReloadSlot(Sint32 slotIndex, Sint32 icon)
{
    ICON_TRANSFER *buf =
        slHeapSlotAllocate(HEAP_SLOT_ICON_TRANSFER, sizeof(ICON_TRANSFER));
    Uint16 *offsetTable = slResourceGetTableEntry(RESOURCE_COMMAND_ICONS);
    Uint8 **encoded     = &buf->encoded;
    void   *packedIcon  = (void *)((Uint32)offsetTable + offsetTable[icon]);
    Sint32  result;

    *encoded = packedIcon;
    slDecompressByteLZ(packedIcon, buf);
    result = slVRAMCacheReload(slotIndex, (Sint32)buf);
    slHeapSlotRelease(HEAP_SLOT_ICON_TRANSFER);
    return result;
}

// The command icons on BG1 share at most COMMAND_ICON_COLORS BG colours, given
// out in the order their pixels first use them; a colour met after that takes
// colour COMMAND_ICON_COLORS. A ICON_PALETTE slot holds ICON_PALETTE_SLOT_UNSET
// until its colour is given out.
#define COMMAND_ICON_COLORS   64
// A command icon as BG1 tiles: 32 by 32 pixels, 16 tiles of 256 colours.
#define COMMAND_ICON_BG_TILES (COMMAND_ICON_BYTES / TILE_SIZE_8BPP)

// Loads command icon `icon` for the battle command row on BG1:
// COMMAND_ICON_BG_TILES 8bpp tiles in character block 1 from tile `tile`, its
// colours given out from the BG colours the row's icons share (`palette`,
// COMMAND_ICON_COLORS).
void mnBattleCommandRowLoadIconTiles(ICON_PALETTE *palette,
                                     Sint32        icon,
                                     Sint32        tile)
{
    ICON_TRANSFER *decoded;
    Uint8         *icons;
    Uint8         *remapped;
    Uint8         *src;
    Uint8         *dest;
    Sint32         i;
    Uint32         index;

    decoded = slHeapSlotAllocate(HEAP_SLOT_ICON_TRANSFER, sizeof(*decoded));
    icons   = slResourceGetTableEntry((Uint32)RESOURCE_COMMAND_ICONS);
    decoded->encoded = icons + ((Uint16 *)icons)[icon];
    slDecompressByteLZ(decoded->encoded, decoded);
    remapped = slHeapAllocate(COMMAND_ICON_BYTES);
    src      = decoded->input;
    dest     = remapped;
    for (i = 0; i < COMMAND_ICON_BYTES; i++)
    {
        index = *src++;
        if (palette->slot[index] == ICON_PALETTE_SLOT_UNSET)
        {
            palette->slot[index] = palette->count;
            if (palette->count < COMMAND_ICON_COLORS)
            {
                ((Uint16 *)BG_PLTT)[palette->count] =
                    ((Uint16 *)OBJ_PLTT)[index];
                palette->count++;
            }
        }
        *dest++ = palette->slot[index];
    }
    slDMAXCopy(remapped,
               BG_CHAR_BLOCK(1) + tile * TILE_SIZE_8BPP,
               DMA_COPY_WORDS(COMMAND_ICON_BYTES / 4),
               REG_DMA3);
    slHeapRelease(remapped);
    slHeapSlotRelease(HEAP_SLOT_ICON_TRANSFER);
}

// Loads the command row's icon `index` as command icon `icon`: as BG1 tiles
// from tile index * COMMAND_ICON_BG_TILES (mnBattleCommandRowLoadIconTiles),
// and into the row's shared VRAM cache entry for its 32x32 sprite, which
// mnBattleCommandRowRun shows only for the selected icon.
void mnBattleCommandRowLoadIcon(BATTLE_COMMAND_ROW_STATE *state,
                                Sint32                    index,
                                Uint32                    icon)
{
    BATTLE_COMMAND_ROW_ICON *entry = &state->entries[index];

    mnBattleCommandRowLoadIconTiles(
        &state->palette, icon, index * COMMAND_ICON_BG_TILES);
    state->entries[index].kind = icon;
    // FAKEMATCH(dead): once-only block; as MENU_SPR_INIT directly, which lets
    // the union word stores alias the spilled state reload across sched2.
    do
    {
        MENU_SPR_INIT(entry->sprite, OBJ_SIZE_32X32 | OBJ_256_COLORS);
    } while (0);
    entry->sprite.oam.f.tile =
        mnCommandIconReloadSlot(state->entries[index].resource, icon);
}

// Puts BG1 behind the other layers (priority 3).
void mnCommandRowPutBg1Behind(void)
{
    Uint32 value  = REG_BG1CNT;

    value        &= ~BGCNT_PRIORITY(3);
    value        |= BGCNT_PRIORITY(3);
    REG_BG1CNT    = value;
}

// Brings BG1 to the front (priority 0): the command row's VCount handler, run
// at line COMMAND_ROW_TOP * 8, the top of its icon strip.
void mnCommandRowPutBg1InFront(void)
{
    Uint32 value  = REG_BG1CNT;

    value        &= ~BGCNT_PRIORITY(3);
    REG_BG1CNT    = value;
}

// Clears BG0's vertical scroll (REG_BG0VOFS) and installs
// mnCommandRowPutBg1InFront as the VCount handler at line COMMAND_ROW_TOP * 8,
// as the command row does. Nothing calls it.
UNUSED void mnGraphicsInstallBg1VCountHandler(void)
{
    IO_WRITE16(0, &REG_BG0VOFS);
    slIntFunction(IRQ_VCOUNT, COMMAND_ROW_TOP * 8, mnCommandRowPutBg1InFront);
}

#undef COMMAND_ICON_TILE_ROW_BYTES
#undef ROW_LAST_PIXEL_SHIFT
#undef COMMAND_ICON_COLORS
#undef COMMAND_ICON_BG_TILES
