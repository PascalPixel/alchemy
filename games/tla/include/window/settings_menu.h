#ifndef ALCHEMY_SETTINGS_MENU_H
#define ALCHEMY_SETTINGS_MENU_H

// The settings menu's state, which the Pause menu and the debug menus also use,
// and the sound test's starting values.

#include "static_assert.h"
#include "types.h"
#include "window/cursor.h"

struct WINDOW_SPR;

// The settings menu's state (HEAP_SLOT_SETTINGS_MENU): the settings being
// edited and how many values each takes, the row the cursor is on, and the
// cursor, markers and icons. The Pause menu uses its row and icons too, and the
// debug menus take it for their own cursor.
typedef struct SETTINGS_MENU_STATE
{
    // Unused: nothing in this game reads these. The Broken Seal keeps seven
    // 52-byte option entries in entries (OPTION_MENU_ENTRY,
    // games/tbs/src/window/window_settings_menu.c).
    Uint8              unused[1024];
    Uint8              entries[7][52];
    Uint8              unusedAfterEntries[8];
    Uint16             page;        // The row the cursor is on: on the settings
                                    // menu 0 to 4, indexing option and
                                    // optionCount; on the Pause menu its entry,
                                    // indexing icon.
    Uint16             tint[3];     // The window tint's red, green and blue, 0
                                    // to 31.
    Uint16             cursorFrame; // Ticks counted; its low three bits pick
                                    // the picture of the marker of the slider
                                    // in use.
    Uint16             preset;      // The colour preset SELECT last chose, 0 to
                                    // 5, from SettingsMenuHuePresets and
                                    // SettingsMenuBrightnessPresets.
    Uint8              unusedAfterPreset[20];
    Sint8              option[5];   // The settings being edited: window hue (0
                                    // to 23), window brightness (0 to 14),
                                    // message speed (0 to 2), voice sounds and
                                    // auto-sleep (0 or 1).
    // Each setting's values: 24, 15, 3, 2 and 2; it wraps.
    Sint8              optionCount[5];
    Uint8              unusedAfterOptions[6];
    MENU_CURSOR_REF    cursor;
    MENU_CURSOR_REF    marker[2];         // The hue and brightness sliders'
                                          // markers.
    Uint8              unusedAfterMarkers[24];
    struct WINDOW_SPR *choiceIcons[3][3]; // Each choice's icon for message
                                          // speed, voice sounds and auto-sleep
                                          // (options 2 to 4); the chosen one
                                          // pulses.
    struct WINDOW_SPR *icon[6];           // The Pause menu's entries' icons.
} SETTINGS_MENU_STATE;

STATIC_ASSERT(sizeof(SETTINGS_MENU_STATE) == 1576);
STATIC_ASSERT(offsetof(SETTINGS_MENU_STATE, page) == 1396);
STATIC_ASSERT(offsetof(SETTINGS_MENU_STATE, cursor) == 1444);
STATIC_ASSERT(offsetof(SETTINGS_MENU_STATE, icon) == 1552);

// The sound test's four values: music, jingle, sound effect and sound preset.
typedef struct SOUND_TEST_VALUES
{
    Sint32 values[4];
} SOUND_TEST_VALUES;

#endif
