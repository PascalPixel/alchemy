#ifndef ALCHEMY_SCREENS_INTERNAL_H
#define ALCHEMY_SCREENS_INTERNAL_H

// Window helpers shared by the menu screens.

#include "window_internal.h"
#include "window/screens.h"

#ifdef MODERN
// The original screen code calls these without prototypes.
void mnWindowSpriteReleaseFree(WINDOW_SPR *sprite);
void mnWindowMapTextCanvasTiles(
    Sint32 x, Sint32 y, Uint32 width, Uint32 height, Sint32 whole);
#endif

// Supply a number for the next message to expand.
#define MESSAGE_PUSH_NUMBER(number)                                            \
    do                                                                         \
    {                                                                          \
        mnMessageArgumentPush((number), MESSAGE_ARGUMENT_NUMBER);              \
    } while (0)

// First tile for the two-digit standby Djinn counts.
#define DJINN_COUNT_TENS_TILE 416

// The window tilemap entry of standby count `n`: a digit, or a tile from
// DJINN_COUNT_TENS_TILE for 10 on.
#define DJINN_COUNT_TILE(n)                                                    \
    ((n) > 9 ? (n) + WINDOW_TILE(DJINN_COUNT_TENS_TILE - 10)                   \
             : WINDOW_TILE((n) + '0'))

// What mnSaveScanFileSummaries adds to its count of files when every file is
// cleared (its sendFlag set by saving at the game's end).
#define SAVE_SCAN_ALL_CLEARED 100

void          mnBattleStatusDrawPageArrows(Sint32 offset);
WINDOW       *mnMessageShowAndWait(Sint32 msg, Sint32 x, Sint32 y);
Sint32        mnMiscellaneousIconLoadIntoSlot(Sint32 resource, Sint32 index);
Sint32        mnPortraitLoad(Uint32 member, Sint32 cacheSlot);
UNREAD_RESULT mnRangeIconBuildTiles(void);
UNREAD_RESULT mnRangeIconDraw(
    WINDOW *window, Sint32 x, Sint32 y, Sint32 pattern, Sint32 unused);
void mnVRAMCopyTile(Uint32 srcTile, Uint32 destTile);

#endif
