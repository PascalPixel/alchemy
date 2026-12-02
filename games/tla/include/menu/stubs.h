#ifndef ALCHEMY_MENU_STUBS_H
#define ALCHEMY_MENU_STUBS_H

// The stub calls into the menu module, as the other modules' code calls them.

#include "types.h"

struct WINDOW_SPR;

// The field menu's Item screen; returns 1 when an item is to be used.
Sint32 mnItemMenuRunStub(void);

// The field menu's Psynergy screen.
Sint32 mnPsynergyMenuRunStub(void);

// The field menu's Status screen.
Sint32 mnStatusScreenRunStub(void);
// Turns an icon's window sprite on and copies its screen position into its OAM
// attributes, with no affine matrix.
void   mnIconShowStub(struct WINDOW_SPR *object);

// The field menu's Djinn screen; returns 1 to open the field menu again.
Sint32 mnDjinnMenuRunStub(void);
// Describes item in window with the entry's own count.
void   mnItemMenuDrawItemDetailsStub(void *window, Sint32 item);
// Describes an item (an inventory entry) in window, one 8-pixel row a line,
// with count as its count.
void   mnItemMenuDrawItemDetailsWithCountStub(void  *window,
                                              Sint32 item,
                                              Sint32 count);
// Lends HIGHLIGHT_PALETTE to the element icons.
void   mnPaletteLoadIconsIntoHighlightStub(void);

// Replaces the menu's party figures with up to four party members' figures,
// from party place first on.
void   mnCreatePartyFiguresStub(Sint32 first);

// Creates the first four party members' figures in a row from tile (originX,
// originY) inside window, three tiles apart.
void   mnShowPartyFiguresStub(void *window, Sint32 originX, Sint32 originY);

// Destroys the menu's party figures and stops placing them.
void   mnReleasePartyFiguresStub(void);

// Creates the four Djinn figures of the file list's top row.
void   mnDjinnFiguresInitTopRowStub(void);

// Destroys the four Djinn figures and stops placing them.
void   mnDjinnFiguresReleaseTopRowStub(void);

// Shows the Djinn figures (nonzero) or hides them (0).
void   mnDjinnFiguresSetShownStub(Sint32 shown);

// Moves Djinn figure `index` to screen pixel (x, y), if it exists.
void   mnDjinnFiguresSetSlotPosStub(Sint32 index, Sint32 x, Sint32 y);

#endif
