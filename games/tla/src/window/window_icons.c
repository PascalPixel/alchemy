// The 16x16 icons of items, Psynergy and commands, built from their pictures, a
// tick under them and the marks over them, and the 32x32 icons and portraits
// loaded with their colours.

#include "window_internal.h"
#include "battle/battle_unit.h"
#include "game/stubs.h"
#include "graphics/glyph.h"
#include "graphics/graphics.h"

// The encoded icons: the command icons' bases and the pictures drawn over them,
// the marks an item icon may carry (equipped, broken), and the digits of its
// count.
extern Uint8 *IconBasePointerTable[];
extern Uint8 *IconOverlayPointerTable[];
extern Uint8 *IconMarkPointers[];
extern Uint8 *IconDigitPointers[];

// The ticks an icon is drawn over (IconBasePointerTable).
typedef enum ICON_BASE_KIND
{
    ICON_BASE_COMMAND     = 0,
    ICON_BASE_COMMAND_RED = 1,
    ICON_BASE_ITEM        = 2
} ICON_BASE_KIND;

// The marks drawn over an item's icon (IconMarkPointers).
typedef enum ICON_MARK
{
    ICON_MARK_EQUIPPED = 0, // the E of an item equipped
    ICON_MARK_BROKEN   = 1, // the cross of a broken item
    ICON_MARK_ARTIFACT = 2  // The phi of an equipped item that cannot be
                            // removed (ICON_CURSED)
} ICON_MARK;

// IconDigitPointers: the digits 0 to 9, then the tens 10 to 30 from this entry.
#define ICON_DIGIT_TENS_FIRST 10

void   mnIconDecode(ICON_TRANSFER *glyph, Sint32 overlay);

// Returns how many item icons the icon table holds; mnIconBuildItemIconTiles
// draws icon 0 for a number past them.
Sint32 mnIconCountItemIcons(void)
{
    return ItemIconsEnd - ItemIcons;
}

// Returns how many Psynergy icons the icon table holds;
// mnIconBuildAbilityIconTiles draws icon 0 for a number past them.
Sint32 mnIconCountPsynergyIcons(void)
{
    return PsynergyIconsEnd - PsynergyIcons;
}

// Builds a command icon (overlay overlayIcon over base baseIcon) and loads it
// into a sprite tile slot: *slot, or a free one when reuse is 0.
void mnIconBuildCommandIconTiles(Sint32  overlayIcon,
                                 Sint32  baseIcon,
                                 Sint32 *slot,
                                 Sint32 *tileOut,
                                 Sint32  reuse)
{
    ICON_TRANSFER *state;

    state = slHeapSlotAllocate(HEAP_SLOT_ICON_TRANSFER, sizeof(ICON_TRANSFER));
    state->encoded = IconBasePointerTable[baseIcon];
    state->width   = 2;
    state->height  = 2;
    mnIconDecode(state, 0);
    state->encoded = IconOverlayPointerTable[overlayIcon];
    state->width   = 2;
    state->height  = 2;
    mnIconDecode(state, 1);
    if (reuse == 0)
    {
        *slot = slVRAMCacheFindFreeEntry();
    }
    *tileOut = slVRAMCacheLoad(*slot, 2 * 2 * TILE_SIZE_4BPP, state->tiles);
    slHeapSlotRelease(HEAP_SLOT_ICON_TRANSFER);
}

// Unused: builds the icon of a battle action as an item's icon
// (mnIconBuildItemIconTiles), where mnAbilityBuildIconTiles builds its Psynergy
// icon.
UNUSED void mnAbilityBuildItemIconTiles(
    Sint32 action, Sint32 withBase, Sint32 *slot, Sint32 *tile, Sint32 reuse)
{
    mnIconBuildItemIconTiles(
        gmAbilityGetDefinitionStub(action)->icon, withBase, slot, tile, reuse);
}

// Builds item icon glyph, over the icon base when withBase is set, and loads it
// into *cacheSlot (a free slot unless reuse is set). Returns the tile in
// *tileOut.
void mnIconBuildItemIconTiles(Uint32  glyph,
                              Sint32  withBase,
                              Sint32 *cacheSlot,
                              Sint32 *tileOut,
                              Sint32  reuse)
{
    ICON_TRANSFER *state;
    Sint32         overlay;

    overlay = 0;
    state = slHeapSlotAllocate(HEAP_SLOT_ICON_TRANSFER, sizeof(ICON_TRANSFER));

    if (glyph >= mnIconCountItemIcons())
        glyph = 0;

    if (withBase != 0)
    {
        state->encoded = IconBasePointerTable[ICON_BASE_ITEM];
        state->width   = 2;
        state->height  = 2;
        mnIconDecode(state, 0);
        overlay = 1;
    }

    state->encoded = ItemIcons[glyph];
    state->width   = 2;
    state->height  = 2;
    mnIconDecode(state, overlay);

    if (reuse == 0)
        *cacheSlot = slVRAMCacheFindFreeEntry();

    *tileOut =
        slVRAMCacheLoad(*cacheSlot, 2 * 2 * TILE_SIZE_4BPP, state->tiles);
    slHeapSlotRelease(HEAP_SLOT_ICON_TRANSFER);
}

// Draws an item's icon into the glyph buffer from its inventory code
// (INVENTORY_ENCODING) with the layers asked for (ICON_ flags): the tick, the
// equipped, broken and artifact marks, and the count. Returns 256, which no
// caller reads, or -1 without the glyph buffer.
Sint32 mnItemIconCompose(Uint32 code, Uint32 layers)
{
    Bool             overlay;
    ITEM_DEFINITION *item;
    ICON_TRANSFER   *state;
    Sint32           count;

    overlay = FALSE;
    count   = 0;
    item    = gmItemGetDefinitionStub(code & INVENTORY_ITEM_ID_MASK);
    state   = RamHeapSlots->glyphTransfer;
    if (state == NULL)
        return -1;
    if (layers & ICON_BASE)
    {
        state->encoded = IconBasePointerTable[ICON_BASE_ITEM];
        state->width   = 2;
        state->height  = 2;
        mnIconDecode(state, 0);
        overlay = TRUE;
    }
    state->encoded = ItemIcons[item->icon];
    state->width   = 2;
    state->height  = 2;
    mnIconDecode(state, overlay);
    if ((layers & ICON_BROKEN) && (code & INVENTORY_BROKEN))
    {
        state->encoded = IconMarkPointers[ICON_MARK_BROKEN];
        state->width   = 2;
        state->height  = 2;
        mnIconDecode(state, 1);
    }
    if ((layers & ICON_EQUIPPED) && (code & INVENTORY_EQUIPPED))
    {
        state->encoded = IconMarkPointers[ICON_MARK_EQUIPPED];
        state->width   = 2;
        state->height  = 2;
        mnIconDecode(state, 1);
    }
    if ((layers & ICON_CURSED) && (code & INVENTORY_EQUIPPED)
        && (item->flags & ITEM_CURSED) && (item->flags & ITEM_CANNOT_UNEQUIP))
    {
        state->encoded = IconMarkPointers[ICON_MARK_ARTIFACT];
        state->width   = 2;
        state->height  = 2;
        mnIconDecode(state, 1);
    }
    if (layers & ICON_COUNT_ABOVE_ONE)
    {
        count = (code & INVENTORY_QUANTITY_MASK) >> INVENTORY_QUANTITY_SHIFT;
        count++;
        if (count <= 1)
            count = 0;
    }
    if (layers & ICON_COUNT)
    {
        count = (code & INVENTORY_QUANTITY_MASK) >> INVENTORY_QUANTITY_SHIFT;
        count++;
    }
    // Counts up to a full stack show: the ones digit, and over it the tens.
    if (count != 0 && count <= INVENTORY_STACK_MAX)
    {
        Sint32 ones    = count % 10;

        state->encoded = IconDigitPointers[ones];
        state->width   = 2;
        state->height  = 2;
        mnIconDecode(state, 1);
        if (count / 10 != 0)
        {
            state->encoded =
                IconDigitPointers[count / 10 + (ICON_DIGIT_TENS_FIRST - 1)];
            state->width  = 2;
            state->height = 2;
            mnIconDecode(state, 1);
        }
    }
    return 256;
}

// Draws an item's icon from its inventory code with the layers asked for
// (mnItemIconCompose) and loads it into VRAM cache entry cacheSlot.
Sint32 mnItemIconLoadLayersIntoSlot(Sint32 inventoryCode,
                                    Sint32 layers,
                                    Sint32 cacheSlot)
{
    ICON_TRANSFER *state;

    state = slHeapSlotAllocate(HEAP_SLOT_ICON_TRANSFER, sizeof(ICON_TRANSFER));
    mnItemIconCompose(inventoryCode, layers);
    slVRAMCacheLoad(cacheSlot, 2 * 2 * TILE_SIZE_4BPP, state->tiles);
    slHeapSlotRelease(HEAP_SLOT_ICON_TRANSFER);
    return 1;
}

// Draws one of the other icons (ICON_KIND_PATTERN) and loads it into cacheSlot,
// as mnItemIconLoadLayersIntoSlot does an item's.
Sint32
mnIconBuildMiscellaneousIconTiles(Sint32 icon, Sint32 unused, Sint32 cacheSlot)
{
    ICON_TRANSFER *state;

    state = slHeapSlotAllocate(HEAP_SLOT_ICON_TRANSFER, sizeof(ICON_TRANSFER));
    mnIconDrawMiscellaneous(icon);
    slVRAMCacheLoad(cacheSlot, 2 * 2 * TILE_SIZE_4BPP, state->tiles);
    slHeapSlotRelease(HEAP_SLOT_ICON_TRANSFER);
    return 1;
}

// Decodes item code's icon (the first icon for code 0) into the glyph buffer.
void mnIconDrawItem(Sint32 code)
{
    ICON_TRANSFER   *state = RamHeapSlots->glyphTransfer;
    ITEM_DEFINITION *item =
        gmItemGetDefinitionStub(INVENTORY_ITEM_ID_MASK & code);

    if (code != 0)
        state->encoded = ItemIcons[item->icon];
    else
        state->encoded = ItemIcons[0];
    state->width  = 2;
    state->height = 2;
    mnIconDecode(state, 0);
}

// Builds the Psynergy icon of a battle action, as mnIconBuildAbilityIconTiles.
void mnAbilityBuildIconTiles(
    Sint32 action, Sint32 withBase, Sint32 *slot, Sint32 *tile, Sint32 reuse)
{
    mnIconBuildAbilityIconTiles(
        gmAbilityGetDefinitionStub(action)->icon, withBase, slot, tile, reuse);
}

// Builds Psynergy icon glyph, over the icon base when withBase is set, and
// loads it into *cacheSlot (a free slot unless reuse is set). Returns the tile
// in *tileOut.
void mnIconBuildAbilityIconTiles(Uint32  glyph,
                                 Sint32  withBase,
                                 Sint32 *cacheSlot,
                                 Sint32 *tileOut,
                                 Sint32  reuse)
{
    ICON_TRANSFER *state;
    Sint32         overlay;

    state = slHeapSlotAllocate(HEAP_SLOT_ICON_TRANSFER, sizeof(ICON_TRANSFER));
    overlay = 0;

    if (glyph >= mnIconCountPsynergyIcons())
        glyph = 0;

    if (withBase != 0)
    {
        state->encoded = IconBasePointerTable[ICON_BASE_ITEM];
        state->width   = 2;
        state->height  = 2;
        mnIconDecode(state, 0);
        overlay = 1;
    }

    state->encoded = PsynergyIcons[glyph];
    state->width   = 2;
    state->height  = 2;
    mnIconDecode(state, overlay);

    if (reuse == 0)
        *cacheSlot = slVRAMCacheFindFreeEntry();

    *tileOut =
        slVRAMCacheLoad(*cacheSlot, 2 * 2 * TILE_SIZE_4BPP, state->tiles);
    slHeapSlotRelease(HEAP_SLOT_ICON_TRANSFER);
}

// Draws one of the other icons into the glyph buffer.
void mnIconDrawMiscellaneous(Uint32 index)
{
    ICON_TRANSFER *state = RamHeapSlots->glyphTransfer;

    state->encoded       = IconMiscellaneousIconPointers[index];
    state->width         = 2;
    state->height        = 2;
    mnIconDecode(state, 0);
}

// The icon resource's row of the first sprite portrait,
// PORTRAIT_FIRST_SPRITE_PORTRAIT.
#define PORTRAIT_FIRST_SPRITE_ICON 16

// Loads a 32x32 icon from the icon resource into sprite tile slot *slot (a free
// slot unless reuse is set) and its colours into the sprite palette named by
// palette. Returns the tile in *tile. Each icon of the resource has its
// PALETTE_COLORS colours before its encoded tiles. Portraits (mnPortraitCreate)
// come through here.
void mnIconLoadWithPalette(Uint32  icon,
                           Sint32  unused,
                           Sint32 *slot,
                           Sint32 *tile,
                           Sint32  palette,
                           Sint32  reuse)
{
    ICON_TRANSFER *state;
    Uint16        *table;
    Uint8         *entry;
    Uint32         index;

    state = slHeapSlotAllocate(HEAP_SLOT_ICON_TRANSFER, sizeof(ICON_TRANSFER));
    table = slResourceGetTableEntry(RESOURCE_ICONS);
    if (icon < PORTRAIT_FIRST_SPRITE_PORTRAIT)
        index = icon;
    else
        index =
            icon - PORTRAIT_FIRST_SPRITE_PORTRAIT + PORTRAIT_FIRST_SPRITE_ICON;
    entry          = (Uint8 *)table + table[index];
    state->encoded = entry + PALETTE_COLORS * sizeof(Uint16);
    state->width   = 4;
    state->height  = 4;
    mnIconDecode(state, 0);
    if (reuse == 0)
        *slot = slVRAMCacheFindFreeEntry();
    *tile = slVRAMCacheLoad(*slot, 4 * 4 * TILE_SIZE_4BPP, state->tiles);
    slHeapSlotRelease(HEAP_SLOT_ICON_TRANSFER);
    slDMAXCopy(entry,
               (void *)&OBJ_PLTT_COLOR(palette, 0),
               DMA_COPY_HALFWORDS(PALETTE_COLORS),
               REG_DMA3);
}

// Unused: does nothing.
UNUSED void mnIconReservedNoOperation(void)
{
}

// The tile functions RAM_CODE_LOAD copies to RAM to run, and their sizes, as
// these symbols' addresses.
extern Uint8 mnTileDecompress4bppCode[];
extern Uint8 mnTileExpandMaskedCode[];
extern Uint8 mnTileExpandOpaqueCode[];
extern Uint8 TileDecompress4bppCodeSize[];
extern Uint8 TileExpandMaskedCodeSize[];
extern Uint8 TileExpandOpaqueCodeSize[];

// Decodes a compressed icon into the glyph buffer and expands it to tiles,
// opaque for the first layer, or over what is there, its colour 0 clear, when
// overlay is set. glyph->width and height are the icon's size in tiles.
void         mnIconDecode(ICON_TRANSFER *glyph, Sint32 overlay)
{
    void *code;

    RAM_CODE_LOAD(code, mnTileDecompress4bppCode, TileDecompress4bppCodeSize);
    ((void (*)(const void *, Uint8 *))code)(glyph->encoded, glyph->input);
    slHeapRelease(code);
    if (overlay)
        RAM_CODE_LOAD(code, mnTileExpandMaskedCode, TileExpandMaskedCodeSize);
    else
        RAM_CODE_LOAD(code, mnTileExpandOpaqueCode, TileExpandOpaqueCodeSize);
    ((void (*)(Uint8 *, Uint8 *, Uint32, Uint32))code)(glyph->input,
                                                       glyph->tiles,
                                                       (Uint16)glyph->width,
                                                       (Uint16)glyph->height);
    slHeapRelease(code);
}
