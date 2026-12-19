#ifndef ALCHEMY_SCREENS_INTERNAL_H
#define ALCHEMY_SCREENS_INTERNAL_H

// Window helpers shared by the menu screens.

#include "window_internal.h"
#include "window/screens.h"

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

struct BUP_SUMMARY;
struct ICON_PALETTE;
struct ICON_TRANSFER;
struct PSYNERGY_ENTRY;

void          mnBattleStatusDrawPageArrows(Sint32 offset);
WINDOW       *mnMessageShowAndWait(Sint32 msg, Sint32 x, Sint32 y);
Sint32        mnMiscellaneousIconLoadIntoSlot(Sint32 resource, Sint32 index);
Sint32        mnPortraitLoad(Uint32 member, Sint32 cacheSlot);
UNREAD_RESULT mnRangeIconBuildTiles(void);
UNREAD_RESULT mnRangeIconDraw(
    WINDOW *window, Sint32 x, Sint32 y, Sint32 pattern, Sint32 unused);
void   mnVRAMCopyTile(Uint32 srcTile, Uint32 destTile);
Sint32 mnStringFormatNumberToHalfwords(Sint16 *out, Sint32 value);
Sint32
     mnBattleDjinnMenuListChangedPsynergy(const struct PSYNERGY_ENTRY *oldGrid,
                                          const struct PSYNERGY_ENTRY *newGrid,
                                          Uint16                      *out,
                                          Sint32                      *gained,
                                          Sint32                      *lost);
void mnDebugSceneSelectDrawRow(void         *window,
                               Sint16        scene,
                               const Sint16 *entrance);
void mnStringFormatHexDigits(Uint32 value, Uint32 count, Uint8 *out);
void mnReservedNoOperation(void);
void mnDjinnSetFoundFlagAndAdd(Sint32 member, Sint32 element, Sint32 index);
void mnWindowSetTextTileBitRect(const WINDOW *window,
                                Sint32        x,
                                Sint32        y,
                                Sint32        width,
                                Sint32        height,
                                Uint32        set);
Sint32 mnIconMenuAnimateTo(Sint32 start, Sint32 goal);
void   mnCommandIconLoadIntoSlot(Sint32 slot, Sint32 index);
void   mnIconMenuCenter(Sint32 row, Sint32 width, Sint32 resourceBase);
void   mnPasswordLevelMenuDrawContents(void);
void   mnTransferMethodMenuDrawHelp(void);
void   mnDebugSceneSelectSchedule(void);
Sint32 mnPartyGetMemberPortraitSprite(Uint32 index);
void   mnTitleLoad(Sint32 picture, Sint32 slot);
void   mnIconDecompress(struct ICON_TRANSFER *state);
void   mnBattleCommandRowLoadIconTiles(struct ICON_PALETTE *palette,
                                       Sint32               glyph,
                                       Sint32               tile);
void   mnGraphicsInstallBg1VCountHandler(void);
Bool   mnNameEntryAcceptsMark(Sint32 letter, Sint32 prev);
Sint32 mnNameEntryCountLetters(const Uint8 *name);
Sint32 mnNameEntryAcceptsAnyLetter(void);
void   mnWindowCopyTilemapRegion(WINDOW *window, const void *resource);
Sint32 mnTextMeasureString(const Uint8 *str);
void   mnNameEntryDrawName(WINDOW *window, Uint8 *name);
void   mnPartyStatusBuildLayoutBounds(Sint32 flags);
void   mnWindowDrawColumnBorders(WINDOW *window, Uint32 flags);
UNREAD_RESULT
mnPartyStatusDrawBars(WINDOW *window, Sint32 x, Sint32 y, Sint32 length);
void    mnSaveProgressAdvance(Sint32 step);
WINDOW *mnSaveProgressOpen(Uint32 kind);
WINDOW *mnSaveProgressClose(WINDOW *window);
Sint32  mnSaveWritePartMasked(Sint32 partId, void *buf);
Sint32  mnSaveDeletePartMasked(Sint32 partId);
Uint32  mnSaveFindFreeFile(void);
Sint32  mnSaveBuildFileSummary(void);
void    mnFileListStartPulse(void);
void    mnFileListStopPulse(void);
void    mnFileListFillHighlight(
       WINDOW *window, Sint32 x, Sint32 y, Sint32 width, Sint32 height);
void mnFileListShowPartySprites(WINDOW             *window,
                                Sint32              x,
                                Sint32              y,
                                struct BUP_SUMMARY *summary);
void mnFileListHidePartySprites(void);
void mnFileListDrawDjinnCounts(WINDOW *window, struct BUP_SUMMARY *summary);
void mnFileListDrawSummary(WINDOW *window, struct BUP_SUMMARY *summary);
WINDOW_SPR        *mnWindowSpriteCreateCommandIcon(Sint32  icon,
                                                   WINDOW *window,
                                                   Sint32  x,
                                                   Sint32  y);

// Internal screen tables and RAM-copied code shared across window/screens/*.c.
extern const Uint8 NameEntryVoicedMarkRanges[];
extern const Uint8 NameEntrySemivoicedMarkRanges[];
#if LANGUAGE == LANGUAGE_JAPANESE
extern const Uint8 NameEntryAlternateKeyboardTilemap[];
#endif
#if LANGUAGE == LANGUAGE_GERMAN || LANGUAGE == LANGUAGE_SPANISH                \
    || LANGUAGE == LANGUAGE_FRENCH
extern const Uint8 NameEntryDeleteKeyLabel[];
extern const Uint8 NameEntryEndKeyLabel[];
#endif
extern const Uint8           MenuTitleBobOffsets[8];
extern const BAR_PATTERN_ROW MenuBarPatternRows[6];
extern const Uint16          SummonAbilities[];
extern const Uint8           WindowProgressBarRows[];
extern const Uint8           WindowProgressBarTiles[];
extern Uint8                 mnScanlineWindowBuildSpansCode[];
extern const Uint8           IconBrowserItemTitle[];
extern const Uint8           IconBrowserEnergyTitle[];
extern const Uint8           IconBrowserStatusTitle[];
extern const Uint8           IconBrowserPageLabel[];
extern const Uint8           IconBrowserRangeDash[];
extern const Uint8           PartyStatusDigitTiles[];
extern const Uint8           DjinnMenuBlinkTile[32];
extern Uint8                 DjinnMenuElementXOffsets[4];
extern Uint8                 DjinnMenuElementYOffsets[4];
extern Sint8                 MenuSaveSlotActionByPosition[];

#endif
