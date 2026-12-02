#ifndef ALCHEMY_SHOP_STUBS_H
#define ALCHEMY_SHOP_STUBS_H

// The stub calls into the shop module, as the other modules' code calls them.

#include "types.h"

struct MENU_CURSOR;

// Moves a menu cursor a tick along its straight line toward its target
// (mnCursorAdvance).
void mnCursorAdvanceStub(struct MENU_CURSOR *cursor);

// Moves a menu cursor a quarter of the way to its target, at least a pixel
// (mnCursorMoveTowardTarget).
void mnCursorMoveTowardTargetStub(struct MENU_CURSOR *cursor);

// Moves a menu cursor to (x, y), gliding as ticks says.
void mnCursorSetStub(void *cursor, Sint32 x, Sint32 y, Sint32 ticks);

// Places a menu cursor at (x, y) at once.
void mnCursorSetPosImmediateStub(void *cursor, Sint32 x, Sint32 y);

// Saves the field's background colours in the field state and tints them by
// `tint` (a fdPaletteFadeBuild mode, PALETTE_TINT_CUSTOM with a colour) over 16
// ticks.
void mnShopSaveAndTintFieldPaletteStub(Sint32 tint);
// Fades back to the colours mnShopSaveAndTintFieldPaletteStub saved, over 16
// ticks.
void mnShopRestoreFieldPaletteStub(void);

// Decompresses resource `resourceId` and loads its first `size` bytes into VRAM
// cache entry `entryId`.
void mnVRAMBlockLoadResourceStub(Sint32 entryId,
                                 Sint32 size,
                                 Sint32 resourceId);

#endif
