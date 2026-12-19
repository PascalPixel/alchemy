#ifndef ALCHEMY_MENU_INTERNAL_H
#define ALCHEMY_MENU_INTERNAL_H

// Cursor, icon and status panel conventions shared by the field menus.

#include "edition.h"

#include "window/screens.h"
#include "window/stubs.h"
#include "window/window.h"
#include "window/window_sprite.h"

// Where an entry or category icon waits, just past the screen's bottom right
// corner, until a screen places it.
#define MENU_ICON_HIDDEN_X      (DISPLAY_WIDTH + 8)
#define MENU_ICON_HIDDEN_Y      (DISPLAY_HEIGHT + 8)

// The y a party or Djinni figure is parked at, below the screen, while a screen
// has no place for it.
#define MENU_FIGURE_HIDDEN_Y    200

// Game flags of the menus. Start was pressed: every menu screen unwinds and the
// whole menu closes.
#define FLAG_MENU_START_PRESSED 0x150
// The info window holds a message the next selection must not draw over.
#define FLAG_MENU_INFO_KEPT     0x151

// The bytes of the menu state, heap block HEAP_SLOT_MENU. Each screen's run
// function takes the block as it opens and releases it as it closes.
#define MENU_STATE_SIZE         2672

// The icon grids are eight wide: mnSpawnIconEntries and
// mnPsynergyMenuCreateEntryGrid make their icons a row at a time.
#define ICON_GRID_ROW           8

// What mnStatusPanelDraw shows below the name and statuses: the low byte of its
// mode.
typedef enum STAT_PANEL_KIND
{
    STATUS_PANEL_EXPERIENCE = 0, // class, HP, PP and experience
    STATUS_PANEL_EQUIP      = 2, // stats if equipped (or removed if
                                 // equipPreview); +1 draws same
    STATUS_PANEL_LEARN      = 4, // the Psynergy a Psynergy item teaches
    STATUS_PANEL_CLASS      = 6, // class, HP and PP; no call passes it
    STATUS_PANEL_STATS      = 8, // Attack, Defense, Agility and Luck (R held on
                                 // Item screen)
} STAT_PANEL_KIND;

// The panel kind in mnStatusPanelDraw's mode; the bits above it are
// STATUS_PANEL_LOWER_ONLY.
#define STATUS_PANEL_KIND_MASK  0xff
// Keeps the open window, the name and the statuses, and redraws only the part
// below them.
#define STATUS_PANEL_LOWER_ONLY 0x100

// The information side's text: outside Japanese it is drawn character by
// character into the window's tiles, so clearing it redraws the empty window;
// the Japanese edition decodes it into the text canvas (mnTextDrawMessage), so
// clearing it releases the canvas's window sprites.
#define MENU_RESET_DESCRIPTION_WINDOW                                          \
    JAPANESE_OR(mnWindowSpriteClearListStub, mnWindowSpriteRedrawSavedRectStub)
#define MENU_DRAW_DESCRIPTION                                                  \
    JAPANESE_OR(mnTextDrawMessageStub, mnTextDrawMessageAsTilesStub)

// Status labels use the Latin font's pixel positions or the Japanese tile grid.
#define MENU_DRAW_STATUS_LABEL                                                 \
    JAPANESE_OR(mnTextDrawStringInWindowStub, mnTextDrawStringAtOffsetStub)

// Text colours of the status panel's numbers.
#define TEXT_COLOR_LOW_HP TEXT_COLOR_YELLOW // HP under a quarter of the maximum
#define TEXT_COLOR_NO_HP  TEXT_COLOR_RED    // HP 0
#define TEXT_COLOR_NORMAL TEXT_COLOR_WHITE  // the window text's default colour

// WINDOW_SPR.motion as the menu sets it: shown, or hidden but kept.
#define ICON_SHOWN        1  // WINDOW_SPRITE_MOTION_STILL
#define ICON_HIDDEN       13 // WINDOW_SPRITE_MOTION_HIDDEN

#endif
