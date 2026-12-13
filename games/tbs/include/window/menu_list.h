#ifndef ALCHEMY_MENU_LIST_H
#define ALCHEMY_MENU_LIST_H

// The menus' sprites and cursors, the party status window's layout, and the
// battle command menus' state, with its remembered page and row.

#include "edition.h"
#include "static_assert.h"
#include "edition_values.h"
#include "types.h"
#include "field/sprite.h"
#include "system/globals.h"
#include "window/screens.h"
#include "window/window.h"
#include "window/window_sprite.h"

// The items a battle's item list shows at once, two tiles a row.
enum
{
    BATTLE_LIST_ROWS = 5
};

// A menu sprite: a list link and its OAM attributes, as two words or as fields.
typedef struct MENU_SPR
{
    struct MENU_SPR *next;

    union
    {
        struct
        {
            unsigned long attr01;
            unsigned long attr23;
        } word;

        struct
        {
            Uint16 y           : 8;
            Uint16 affine      : 2;
            Uint16 mode        : 2;
            Uint16 mosaic      : 1;
            Uint16 colors      : 1;
            Uint16 shape       : 2;
            Uint16 x           : 9;
            Uint16 affineIndex : 5;
            Uint16 size        : 2;
            Uint16 tile        : 10;
            Uint16 priority    : 2;
            Uint16 palette     : 4;
            Uint16 unused;
        } f;
    } oam;
} MENU_SPR;

// Unused: MENU_SPR's layout with its OAM fields named directly, for a sprite
// whose attributes are never written as words; nothing in the game declares
// one.
typedef struct CURSOR_SPR
{
    struct CURSOR_SPR *next;
    Uint16             y           : 8;
    Uint16             affine      : 2;
    Uint16             mode        : 2;
    Uint16             mosaic      : 1;
    Uint16             colors      : 1;
    Uint16             shape       : 2;
    Uint16             x           : 9;
    Uint16             affineIndex : 5;
    Uint16             size        : 2;
    Uint16             tile        : 10;
    Uint16             priority    : 2;
    Uint16             palette     : 4;
    Uint16             unused;
} CURSOR_SPR;

// Sets a menu sprite's shape and mode and clears its other attributes, its tile
// and place still to come. The battle lists, the status screen and the command
// row start their sprites so. A memory barrier ends it, so the two words are
// written before the sprite's tile and place: the game matches only with it,
// as The Lost Age does.
#define MENU_SPR_INIT_MODE(sprite, shape, mode)                                \
    {                                                                          \
        (sprite).oam.word.attr01 = (shape) | OBJ_MODE(mode);                   \
        (sprite).oam.word.attr23 = 0;                                          \
        __asm__ volatile("" ::: "memory");                                     \
    }

// The list icons and the command row use normal sprites.
#define MENU_SPR_INIT(sprite, shape)                                           \
    do                                                                         \
    {                                                                          \
        MENU_SPR_INIT_MODE(sprite, shape, OBJ_MODE_NORMAL);                    \
    } while (0)

// The party status window's layout: its window, its place and size, and what it
// shows (PARTY_STATUS_ flags).
typedef struct PARTY_STAT_WINDOW
{
    WINDOW *window;
    Uint16  x;      // tiles
    Uint16  y;      // tiles
    Uint16  width;  // tiles
    Uint16  height; // tiles
    Uint16  flags;  // PARTY_STATUS_ flags
} PARTY_STAT_WINDOW;

STATIC_ASSERT(sizeof(PARTY_STAT_WINDOW) == 16);
STATIC_ASSERT(offsetof(PARTY_STAT_WINDOW, flags) == 12);

// A point on the screen where a menu shows its cursor.
typedef struct MENU_POINT
{
    Sint32 x; // screen pixels
    Sint32 y; // screen pixels
} MENU_POINT;

// The sprites BATTLE_MENU_STATE.icons holds.
typedef enum BATTLE_MENU_ICON
{
    BATTLE_MENU_ICON_COMMAND,  // the chosen command's icon, 32x32
    BATTLE_MENU_ICON_ABILITY,  // the chosen Psynergy, summon or item's icon
    BATTLE_MENU_ICON_PORTRAIT, // the party member's portrait
    BATTLE_MENU_ICON_COUNT
} BATTLE_MENU_ICON;

// The battle command menus' state, HEAP_SLOT_BATTLE_MENU (260 bytes), reached
// as BattleMenuStateWork.
typedef struct BATTLE_MENU_STATE
{
    MENU_SPR icons[BATTLE_MENU_ICON_COUNT];     // The sprites
                                                // mnBattleMenuUpdate draws each
                                                // tick: the chosen command's
                                                // icon, the chosen ability's
                                                // icon and the party member's
                                                // portrait.
    Uint8    iconShown[BATTLE_MENU_ICON_COUNT]; // Whether each of icons is
                                                // drawn.
    Uint8    padding;                           // Up to the word
                                                // targetViewOffset starts on.
    Sint32   targetViewOffset;                  // Where the battle view slides
                                                // to (btCameraSetCommandView's
                                                // vertical offset): -2 or 16 by
                                                // the target menu's mode, 0
                                                // otherwise.
    Sint32   viewOffset;                        // Where the slide has reached;
                                                // a third of the way a tick.
    Sint32   row;                               // The list row chosen last.
    Sint32   page;                              // The list page chosen last.
    Sint32   preferredRow;                      // The row to return to.
    Sint32   commandSelection[2];               // The command row's choice: [0]
                                                // for the party's row (fight,
                                                // flee, status), [1] for a
                                                // party member's commands.
    WINDOW  *timerWindow;                       // The window that shows the
                                                // link battle's seconds left,
                                                // or NULL.
    Sint32   timerHidden;                       // Set while the status screen
                                                // is open, so the timer opens
                                                // no window.
    Sint32   timer;                             // Ticks left to choose commands
                                                // in a link battle; -1 outside
                                                // link battles. At 0 a menu
                                                // ends as if cancelled, or
                                                // takes the first command.
    Sint32   linkTimer;                         // 1 while the link battle's
                                                // timer runs.
    Uint8    standbyDjinn[8][4];                // The party's standby Djinn by
                                                // element before each command:
                                                // what the summons chosen by
                                                // the earlier commands leave.
    Uint8    listSlots[34];                     // The Psynergy list's action
                                                // slots, ended by 0.
    Uint16   listAbilities[33];                 // The Psynergy list's ability
                                                // ids, ended by 0.
    Sint32   tutorialStep;                      // The Djinn tutorial's step: 0
                                                // off, 1 from the start of each
                                                // turn while FLAG_DJINN_LESSON
                                                // is set, then one more for
                                                // each hint shown.
    Sint32   tutorialDelay;                     // Ticks until the tutorial's
                                                // next key press.
    Sint32   commandActor;                      // The party member whose
                                                // commands are being chosen; -1
                                                // between members.
    Uint32   chosenDjinn[8];                    // The Djinni each command has
                                                // chosen, element << 8 | index,
                                                // or BATTLE_MENU_NO_DJINNI.
} BATTLE_MENU_STATE;

// BATTLE_MENU_STATE.chosenDjinn of a command that has chosen no Djinni.
#define BATTLE_MENU_NO_DJINNI 0x80000000

STATIC_ASSERT(sizeof(BATTLE_MENU_STATE) == 260);
STATIC_ASSERT(offsetof(BATTLE_MENU_STATE, targetViewOffset) == 40);
STATIC_ASSERT(offsetof(BATTLE_MENU_STATE, row) == 48);
STATIC_ASSERT(offsetof(BATTLE_MENU_STATE, commandSelection) == 60);
STATIC_ASSERT(offsetof(BATTLE_MENU_STATE, timerWindow) == 68);
STATIC_ASSERT(offsetof(BATTLE_MENU_STATE, timer) == 76);
STATIC_ASSERT(offsetof(BATTLE_MENU_STATE, standbyDjinn) == 84);
STATIC_ASSERT(offsetof(BATTLE_MENU_STATE, tutorialStep) == 216);
STATIC_ASSERT(offsetof(BATTLE_MENU_STATE, commandActor) == 224);
STATIC_ASSERT(offsetof(BATTLE_MENU_STATE, chosenDjinn) == 228);

// Restores the previous selection: page, row and return row.
#define BATTLE_MENU_GET_CURSOR(page_, row_, preferred_)                        \
    do                                                                         \
    {                                                                          \
        (page_)      = BattleMenuStateWork->page;                              \
        (row_)       = BattleMenuStateWork->row;                               \
        (preferred_) = BattleMenuStateWork->preferredRow;                      \
    } while (0)

// Saves the selection: page, row and return row.
#define BATTLE_MENU_SET_CURSOR(page_, row_, preferred_)                        \
    do                                                                         \
    {                                                                          \
        BattleMenuStateWork->page         = (page_);                           \
        BattleMenuStateWork->row          = (row_);                            \
        BattleMenuStateWork->preferredRow = (preferred_);                      \
    } while (0)

#define BattleMenuStateWork                                                    \
    (*(BATTLE_MENU_STATE **)&HeapSlots[HEAP_SLOT_BATTLE_MENU])
// The animated cursor's pictures, a spinning pink gem, each 16 by 16 at a byte
// a pixel (graphics/ui/sprite_cursors/spin).
extern const Uint8 MenuAnimatedCursorTiles[];

#endif
