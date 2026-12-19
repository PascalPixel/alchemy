#ifndef ALCHEMY_SCREENS_INTERNAL_H
#define ALCHEMY_SCREENS_INTERNAL_H

// Window helpers shared by the menu screens.

#include "window_internal.h"

#ifdef MODERN
void mnTextDrawPrefixedNumberAtOffset(Sint32        value,
                                      const WINDOW *window,
                                      Sint32        offsetX,
                                      Sint32        offsetY,
                                      Sint32        variant);
#endif

// How the menus open their windows: at once, with no zoom.
#define MENU_WINDOW_FLAGS     (WINDOW_FLAG_INSTANT | WINDOW_FLAG_UNREAD)

// The command window's top tile row: it runs along the bottom three rows.
#define COMMAND_ROW_TOP       17
// A command icon's pixels: 32x32 at a byte a pixel.
#define COMMAND_ICON_BYTES    (32 * 32)

// What mnSaveScanFileSummaries adds to its count of files when every file is
// cleared (its sendFlag set by saving at the game's end).
#define SAVE_SCAN_ALL_CLEARED 100

#endif
