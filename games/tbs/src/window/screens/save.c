// Saving, loading, copying and erasing the three save files, and the file list
// the player picks one from: for the file under the cursor, its summary, its
// party and its Djinn, in that file's own window colours.

#include "../screens_internal.h"
#include "djinn_ids.h"
#include "flags.h"
#include "sounds.h"
#include "battle/battle_side.h"
#include "field/engine_stubs.h"
#include "field/script.h"
#include "field/stubs.h"
#include "game/stubs.h"
#include "graphics/graphics.h"
#include "menu/menu.h"
#include "shop/shop.h"
#include "shop/stubs.h"
#include "text/msg_ids.h"

// The menus' state (heap slot HEAP_SLOT_MENU) as the file list reads it: the
// party row and the four Djinn sprites of the file under the cursor.
typedef struct FILE_LIST_STATE
{
    Uint8       menuScreens[276];    // the windows and lists before the party
                                     // row
    struct SPR *partyMemberIcons[8]; // up to four party sprites, null for none;
                                     // room for eight
    Sint16      partyMemberX[8];     // pixels
    Sint16      partyMemberY[8];     // pixels
    FIXED       partyMemberScale[8]; // 16.16 fixed point, toFIXED(1) full size
    Uint8       betweenRows[176];    // menu fields between the party row and
                                     // the Djinn row
    struct SPR *figures[4];          // the four Djinn sprites, one per element
    Sint16      figureX[4];          // pixels
    Sint16      figureY[4];          // pixels
} FILE_LIST_STATE;

STATIC_ASSERT(offsetof(FILE_LIST_STATE, partyMemberIcons) == 276);
STATIC_ASSERT(offsetof(FILE_LIST_STATE, figures) == 548);
STATIC_ASSERT(offsetof(FILE_LIST_STATE, figureX) == 564);
STATIC_ASSERT(offsetof(FILE_LIST_STATE, figureY) == 572);

// A file's half in bytes: the first is written to the file's own part, the
// second to the part BUP_FILE_COUNT on.
#define BUP_PART_BYTES    4096
// mnSaveFindFreeFile's result when all three files are in use.
#define SAVE_NO_FREE_FILE 999

// What the save functions return when they fail, after showing the message.
#define SAVE_ERROR_READ   -2  // a part could not be read
#define SAVE_ERROR_WRITE                                                       \
    -3                        // writing failed: "Failed to save." (or "Failed
                              // to erase.")
#define SAVE_ERROR_ERASE   -4 // erasing failed: "Failed to erase."
#define SAVE_ERROR_NO_FILE -5 // no empty file to copy into: "Failed to erase."
#define SAVE_ERROR_NO_MEMORY                                                   \
    -9                        // no backup memory: "Unable to detect backup
                              // memory."

// mnFileListSelectFile's result when no file can be chosen in its mode.
#define FILE_LIST_NO_FILE       -2

// The play time shown stops at PLAY_TIME_HOURS_MAX hours and 59 minutes.
#define PLAY_TIME_HOURS_MAX     999
#define MINUTES_PER_HOUR        60
#define SECONDS_PER_MINUTE      60

// A two-digit field for mnStringFormatNumber: with 100 added, its last two
// digits keep their leading zero.
#define WITH_LEADING_ZERO(n)    ((n) + 100)

// The words of SceneLocalState (system/ewram.s), which InventorySnapshotWork
// follows.
#define SCENE_LOCAL_STATE_WORDS 30
// The words from GameFlagBytes that a file's checksum sums.
#define BUP_CHECKSUM_WORDS      968

// The file list's glow: the middle colour that HIGHLIGHT_PALETTE's colours 8 to
// 11 sway round, red twice as far as green and blue.
#define FILE_LIST_GLOW_RED      22
#define FILE_LIST_GLOW_GREEN    16
#define FILE_LIST_GLOW_BLUE     20

// Writes the play time `ticks` (at 60 ticks a second) into `out` as hours and
// minutes, "hhh:mm" with the hours right-aligned in three characters, and
// returns `out`. The time stops at 999:59.
void *mnStringFormatPlayTime(Sint32 ticks, Uint8 *out)
{
    Uint8  digits[64];
    Uint32 totalMinutes;
    Uint32 hours;
    Sint32 minutes;
    Uint8 *digitsCursor;
    Uint8 *textCursor;

    totalMinutes = (Uint32)ticks / (TICKS_PER_SECOND * SECONDS_PER_MINUTE);
    if (totalMinutes
        > PLAY_TIME_HOURS_MAX * MINUTES_PER_HOUR + MINUTES_PER_HOUR - 1)
        totalMinutes =
            PLAY_TIME_HOURS_MAX * MINUTES_PER_HOUR + MINUTES_PER_HOUR - 1;

    hours        = totalMinutes / MINUTES_PER_HOUR;
    minutes      = totalMinutes % MINUTES_PER_HOUR;

    digitsCursor = mnStringFormatNumber(digits, hours, 3);
    *out         = *digitsCursor;
    digitsCursor++;
    textCursor  = out + 1;
    *textCursor = *digitsCursor;
    textCursor++;
    *textCursor = digitsCursor[1];
    minutes     = WITH_LEADING_ZERO(minutes);
    textCursor++;
    *textCursor  = ':';

    digitsCursor = mnStringFormatNumber(digits, minutes, 2);
    textCursor++;
    *textCursor = digitsCursor[0];
    textCursor++;
    *textCursor   = digitsCursor[1];
    textCursor[1] = 0;

    return out;
}

// Returns the first save file whose summary shows it empty (level 0), or
// SAVE_NO_FREE_FILE when all three are in use. The summaries must be loaded.
Uint32 mnSaveFindFreeFile(void)
{
    Uint32            file;
    BUP_FILE_SUMMARY *summary;

    summary = BupStateWork->summary;
    for (file = 0; file < BUP_FILE_COUNT; file++, summary++)
    {
        if (summary->level == 0)
            return file;
    }
    return SAVE_NO_FREE_FILE;
}

// Returns how many save files there are, leaving out those whose summary has
// its send flag set (the files saved at the end of the game) when `excludeSent`
// is nonzero, or SAVE_ERROR_NO_MEMORY when the backup memory cannot be read. It
// opens and releases the save state itself.
Sint32 mnSaveCountFilesExcludingSent(Sint32 excludeSent)
{
    Sint32            file;
    Sint32            count;
    BUP_FILE_SUMMARY *summary;

    if (slBupInitState() != 0)
    {
        count = SAVE_ERROR_NO_MEMORY;
    }
    else
    {
        count = slBupLoadFileSummaries();
        if (excludeSent != 0)
        {
            summary = BupStateWork->summary;
            for (file = 0; file < BUP_FILE_COUNT; file++)
            {
                if (summary[file].sendFlag != 0)
                    count--;
            }
        }
    }
    slBupReleaseState();
    return count;
}

// Loads the save file summaries for the File Screen and returns how many files
// there are: plus SAVE_SCAN_ALL_CLEARED when every file is cleared (its send
// flag set), or SAVE_ERROR_NO_MEMORY when the backup memory cannot be read.
Sint32 mnSaveScanFileSummaries(void)
{
    Sint32 error;
    Sint32 sentCount;
    Sint32 fileCount;

    error     = slBupInitState();
    sentCount = 0;
    fileCount = SAVE_ERROR_NO_MEMORY;
    if (error == 0)
    {
        Sint32     i;
        BUP_STATE *state;

        fileCount                = slBupLoadFileSummaries();
        state                    = BupStateWork;
        TitleSendOptionEnabled   = 0;
        TitleBattleOptionEnabled = 0;
        for (i = 0; i < BUP_FILE_COUNT; i++)
        {
            if (state->summary[i].sendFlag != 0)
            {
                TitleSendOptionEnabled = 1;
                sentCount++;
            }
            if (state->summary[i].djinnCount != 0)
            {
                TitleBattleOptionEnabled = 1;
            }
        }

        if ((PerData & (KEY_R | KEY_LEFT)) != (KEY_R | KEY_LEFT))
        {
            TitleSendOptionEnabled = 0;
        }
    }
    slBupReleaseState();
    if (fileCount != 0 && sentCount == fileCount)
    {
        return fileCount + SAVE_SCAN_ALL_CLEARED;
    }
    return fileCount;
}

// Prepares the save buffer for writing: stamps the main routine's state with
// the time and options, then fills the file summary shown on the file menus
// (the leader's name, level and class, the play time, area, coins, Djinn of
// each element, the party, the send flag and how many Djinn have been found)
// and its checksum, the sum of BUP_CHECKSUM_WORDS words from GameFlagBytes on.
Uint32 mnSaveBuildFileSummary(void)
{
    Uint16            members[14];
    BUP_FILE_SUMMARY *summary;
    UNIT             *leader;
    Uint8            *src;
    Uint8            *dest;
    Uint32           *word;
    Sint32            i;
    Uint32            sum           = 0;

    // The summary's header comes before the save buffer.
    summary                         = (BUP_FILE_SUMMARY *)((Uint32)BupBuffer
                                   - offsetof(BUP_FILE_SUMMARY, name));
    MainRoutineStateWork.buildStamp = gmBuildStampGetTimeStub(0);
    MainRoutineStateWork.playTime   = PlayTimeTicks;
    // A second copy of the play time in the file's second part, which
    // slBupLoadFileSummaries reads back into
    // BUP_FILE_SUMMARY.secondPartPlayTime: the file list lists a file whose two
    // play times differ as corrupted. UB: the copy is written through
    // SceneLocalState past its own bytes, into InventorySnapshotWork's last
    // word; UBFIX writes it through InventorySnapshotWork.
    {
#if FIX_POINTER_OUTSIDE_OBJECT
        Uint32 *copy = (Uint32 *)InventorySnapshotWork;
        copy[SECOND_PART_PLAY_TIME_WORD - SCENE_LOCAL_STATE_WORDS] =
            PlayTimeTicks;
#else
        Uint32 *copy                     = (Uint32 *)SceneLocalState;
        copy[SECOND_PART_PLAY_TIME_WORD] = PlayTimeTicks;
#endif
    }
    MainRoutineStateWork.idleSleepEnabled = IdleSleepEnabled;

    leader = gmUnitGetStub(MainRoutineStateWork.leaderActorId);
    dest   = summary->name;
    src    = leader->name;
    for (i = 0; i < (Sint32)sizeof(summary->name); i++)
        *dest++ = *src++;
    summary->level    = leader->level;
    summary->playTime = MainRoutineStateWork.playTime;
    summary->area     = fdAreaGetNameIndexStub(MainRoutineStateWork.next,
                                           MainRoutineStateWork.entrance);
    summary->classId  = leader->classId;
    summary->coins    = MainRoutineStateWork.holdings.coins;
    summary->djinn[ELEMENT_VENUS] = gmPartySumDjinnCountsStub(ELEMENT_VENUS);
    summary->djinn[ELEMENT_MERCURY] =
        gmPartySumDjinnCountsStub(ELEMENT_MERCURY);
    summary->djinn[ELEMENT_MARS] = gmPartySumDjinnCountsStub(ELEMENT_MARS);
    summary->djinn[ELEMENT_JUPITER] =
        gmPartySumDjinnCountsStub(ELEMENT_JUPITER);
    // Up to four party members, ended by -1.
    gmPartyListMembersStub(members);
    for (i = 0; i <= 3 && members[i] != BATTLE_UNIT_LIST_END; i++)
        summary->party[i] = members[i];
    summary->party[i]         = -1;
    summary->windowHue        = MainRoutineStateWork.windowHue;
    summary->windowBrightness = MainRoutineStateWork.windowBrightness;
    summary->sendFlag         = MainRoutineStateWork.sendFlag;
    summary->djinnCount       = 0;
    for (i = FLAG_DJINN_FIRST;
         i < FLAG_DJINNI(ELEMENT_COUNT * DJINN_PER_ELEMENT);
         i++)
    {
        if (gmFlagGetStub(i))
            summary->djinnCount++;
    }
    summary->childhood = gmFlagGetStub(FLAG_CHILDHOOD) != 0;
    {
        Sint32 n;
        Uint32 ticks;

        ticks   = MainRoutineStateWork.buildStamp;
        // The checksum's words, counted in fours and multiplied back below.
        n       = BUP_CHECKSUM_WORDS / 4;
        i       = 0;
        n     <<= 2;
        word    = (Uint32 *)GameFlagBytes;
        IO_WRITE32(ticks, &summary->buildStamp);
        // A while loop, entered at its test.
        goto test;
        do
        {
            sum += *word++;
            i++;
        test:;
        } while (i < n);
    }
    summary->checksum = sum;
    return sum;
}

// Saves the game to the current file (BupSlot): builds the summary and writes
// both halves of the save buffer, as parts BupSlot and BupSlot +
// BUP_FILE_COUNT.
Sint16 mnSaveWriteCurrentFile(void)
{
    Sint16 file;
    Sint16 result;
    Sint32 error;

    result = 0;
    file   = BupSlot;
    if (file != -1)
    {
        error = slBupInitState();
        if (error != 0)
        {
            mnFieldMessageShow(MsgNoBackupMemory, FIELD_MESSAGE_ZOOM);
            result = SAVE_ERROR_NO_MEMORY;
        }
        else
        {
            mnSaveBuildFileSummary();
            {
                void  *half = &BupBuffer;
                Sint32 current;

                error    = slBupWritePart(BupSlot, half);
                current  = BupSlot;
                half     = (char *)half + BUP_PART_BYTES;
                error   |= slBupWritePart(current + BUP_FILE_COUNT, half);
                if (error != 0)
                {
                    mnFieldMessageShow(MsgSaveFailed, FIELD_MESSAGE_ZOOM);
                    result = SAVE_ERROR_WRITE;
                }
            }
        }
        slBupReleaseState();
        file = result;
    }
    return file;
}

// Writes both halves of the save buffer, as they are, to save file `file`.
// Returns 0, or a SAVE_ERROR_* after showing its message.
Sint32 mnSaveWriteFile(Sint32 file)
{
    Sint32 error;
    Sint16 result = 0;

    error         = slBupInitState();
    if (error != 0)
    {
        mnFieldMessageShow(MsgNoBackupMemory, FIELD_MESSAGE_ZOOM);
        result = SAVE_ERROR_NO_MEMORY;
    }
    else
    {
        void *half  = &BupBuffer;

        error       = slBupWritePart(file, half);
        half        = (char *)half + BUP_PART_BYTES;
        error      |= slBupWritePart(file + BUP_FILE_COUNT, half);
        if (error != 0)
        {
            mnFieldMessageShow(MsgSaveFailed, FIELD_MESSAGE_ZOOM);
            result = SAVE_ERROR_WRITE;
        }
    }
    slBupReleaseState();
    return result;
}

// Saves the Battle Arena's results, under "Saving battle results." or "Saving
// Monster Battle results.": writes the 16 bytes at BattleArenaSaveStamp, which
// lie in the first half of the save buffer, into the current file's first part,
// and leaves the rest of the file as it was saved.
Sint32 mnSaveWriteLinkTallies(void)
{
    void  *part;
    Sint32 result;
    Sint32 error;
    Uint8 *stamp;

    part   = slHeapAllocateEWRAM(BUP_PART_BYTES);
    result = 0;
    // BUG: returns without freeing the part buffer.
    if (BupSlot == -1)
        return -1;
    error = slBupInitState();
    if (error != 0)
    {
        mnFieldMessageShow(MsgNoBackupMemory, FIELD_MESSAGE_ZOOM);
        result = SAVE_ERROR_NO_MEMORY;
    }
    else
    {
        error = slBupReadPart(BupSlot, part);
        // A failed read is reported, but the part is still written below from
        // whatever the buffer holds.
        if (error != 0)
        {
            mnFieldMessageShow(MsgSaveFailed, FIELD_MESSAGE_ZOOM);
            result = SAVE_ERROR_READ;
        }
        // The stamp's place in the part is its place in the save buffer.
        stamp  = (Uint8 *)part + (Sint32)BattleArenaSaveStamp;
        stamp -= (Sint32)BupBuffer;
        slWordsCopy(stamp, BattleArenaSaveStamp, 16);
        error = slBupWritePart(BupSlot, part);
        if (error != 0)
        {
            mnFieldMessageShow(MsgSaveFailed, FIELD_MESSAGE_ZOOM);
            result = SAVE_ERROR_WRITE;
        }
    }
    slBupReleaseState();
    slHeapRelease(part);
    return result;
}

// Asks whether to save over the current file and, on Yes, writes the Battle
// Arena's results into it (mnSaveWriteLinkTallies) and says "Your game was
// saved."
UNUSED Sint32 mnSaveConfirmAndWriteLinkTallies(void)
{
    Sint32 result;

    // UB: on No, result is returned without ever being set.
#if FIX_UNINITIALIZED_READ
    result = 0;
#endif

    mnMessageOpenWindow(MsgOverwriteConfirm, 8, 12, MESSAGE_WINDOW_UNREAD);
    while (mnMessageAllTyped() == 0)
    {
        slSynch(1);
    }
    if (mnYesNoMenuRun(1, 0, 0, 1))
    {
        mnMessageCloseFinishedWindows();
    }
    else
    {
        mnMessageCloseFinishedWindows();
        slSoundPlayStub(MUS_SAVED);
        result = mnSaveWriteLinkTallies();
        if (result >= 0)
        {
            mnFieldMessageShow(MsgGameSaved, FIELD_MESSAGE_ZOOM);
        }
    }
    return result;
}

// The file list's Copy (scene/file_screen.c): lets the player choose a file,
// reads both of its parts into the save buffer, overwriting it, and writes them
// to the first empty file.
Sint32 mnSaveCopyFile(void)
{
    Uint32 error;
    Sint32 file;
    Sint32 result;

    result = 0;
    error  = slBupInitState();
    if (error != 0)
    {
        mnFieldMessageShow(MsgNoBackupMemory, FIELD_MESSAGE_ZOOM);
        result = SAVE_ERROR_NO_MEMORY;
    }
    else
    {
        slBupLoadFileSummaries();
        file = mnFileListSelectFile(0, FILE_LIST_COPY);
        if (file == -1)
        {
            result = file;
        }
        else
        {
            void *lower = &BupBuffer;
            void *upper;

            error  = slBupReadPart(file, lower);
            upper  = (Uint8 *)lower + BUP_PART_BYTES;
            error |= slBupReadPart(file + BUP_FILE_COUNT, upper);
            if (error != 0)
            {
                mnFieldMessageShow(MsgLoadFailed, FIELD_MESSAGE_ZOOM);
                result = SAVE_ERROR_READ;
            }
            else
            {
                file = mnSaveFindFreeFile();
                if (file == SAVE_NO_FREE_FILE)
                {
                    // The game says "Failed to erase." here too.
                    mnFieldMessageShow(MsgEraseFailed, FIELD_MESSAGE_ZOOM);
                    result = SAVE_ERROR_NO_FILE;
                }
                else
                {
                    error  = slBupWritePart(file, lower);
                    error |= slBupWritePart(file + BUP_FILE_COUNT, upper);
                    if (error != 0)
                    {
                        mnFieldMessageShow(MsgEraseFailed, FIELD_MESSAGE_ZOOM);
                        result = SAVE_ERROR_WRITE;
                    }
                    else
                    {
                        mnFieldMessageShow(MsgFileCopied, FIELD_MESSAGE_ZOOM);
                    }
                }
            }
        }
    }

    slBupReleaseState();
    return result;
}

// The file list's Erase (scene/file_screen.c): lets the player choose a file,
// asks whether to erase it and on Yes deletes both of its parts.
Sint32 mnSaveEraseSelectedFile(void)
{
    Sint32 error;
    Sint32 file;
    Sint32 result = 0;

    error         = slBupInitState();
    if (error != 0)
    {
        mnFieldMessageShow(MsgNoBackupMemory, FIELD_MESSAGE_ZOOM);
        result = SAVE_ERROR_NO_MEMORY;
    }
    else
    {
        slBupLoadFileSummaries();
        file = mnFileListSelectFile(0, FILE_LIST_ERASE);
        if (file == -1)
        {
            result = file;
        }
        else
        {
            mnMessageOpenWindow(MsgEraseConfirm, 8, 1, MESSAGE_WINDOW_UNREAD);
            while (mnMessageAllTyped() == 0)
            {
                slSynch(1);
            }
            if (mnYesNoMenuRun(1, 0, 3, 1) != 0)
            {
                mnMessageCloseFinishedWindows();
            }
            else
            {
                mnMessageCloseFinishedWindows();
                error  = slBupDeletePart(file);
                error |= slBupDeletePart(file + BUP_FILE_COUNT);
                if (error != 0)
                {
                    mnFieldMessageShow(MsgEraseFailed, FIELD_MESSAGE_ZOOM);
                    result = SAVE_ERROR_ERASE;
                }
                else
                {
                    mnFieldMessageShow(MsgFileErased, FIELD_MESSAGE_ZOOM);
                }
            }
        }
    }
    slBupReleaseState();
    return result;
}

#if FILE_LIST_GLOW_BAR_CURSOR

// An event that makes colours 8 to 11 of HIGHLIGHT_PALETTE glow: each follows a
// sine wave of the frame count, eight frames behind the one before.
void mnFileListUpdateGlow(void)
{
    Sint32          *frameCount;
    volatile Uint16 *palette;
    Sint32           colour;
    FIXED            sine;
    Sint32           i;

    frameCount = (Sint32 *)&FrameCount;
    palette    = &BG_PLTT_COLOR(HIGHLIGHT_PALETTE, 8);
    i          = 0;
    do
    {
#    if FIX_SIGNED_OVERFLOW
        // Wrap the frame phase before slSin takes its low sixteen bits.
        sine = slSin((((Uint32)*frameCount + i * 8U) * (TRIG_TURN * 3 / 256U))
                     & TRIG_ANGLE_MASK);
#    else
        sine = slSin((*frameCount + i * 8) * (TRIG_TURN * 3 / 256));
#    endif
        colour = sine / (toFIXED(1) / 4);
        {
            // A negative sine must be shifted as unsigned bits.
            Uint32 red    = (Uint32)colour << 1;
            Uint32 green  = colour;

            red          += FILE_LIST_GLOW_RED;
            green        += FILE_LIST_GLOW_GREEN;
            colour       += FILE_LIST_GLOW_BLUE;
            IO_WRITE16(RGB(red, green, colour), palette++);
        }
    } while (++i <= 3);
}

#endif

#if FILE_LIST_GLOW_BAR_CURSOR

// Starts the palette glow (mnFileListUpdateGlow) as an event.
void mnFileListStartGlow(void)
{
    slSetEvent(mnFileListUpdateGlow, EVENT_PASS_TICK);
}

// Stops the file list's glow (mnFileListUpdateGlow).
void mnFileListStopGlow(void)
{
    slCloseEvent(mnFileListUpdateGlow);
}

// The window tile the file list's highlight bar is made of, drawn in
// HIGHLIGHT_PALETTE.
#    define FILE_LIST_BAR_TILE 6

// Fills the `width` x `height` tile rectangle at (x, y) inside `window`,
// clipped to the screen as mnWindowSetInteriorPaletteBit clips, with the
// highlight bar's tile in HIGHLIGHT_PALETTE, the palette mnFileListUpdateGlow
// makes glow.
void mnWindowFillTilemapRect(
    WINDOW *window, Sint32 x, Sint32 y, Sint32 width, Sint32 height)
{
    Uint16 *tilemap = (Uint16 *)WindowStateWork[0];
    Sint32  sum;

    sum = x + window->x;
    x   = sum + 1;
    sum = y + (window)->y;
    y   = sum + 1;

    if (x < 0)
    {
        width += x;
        x      = 0;
    }
    if (x + width > DISPLAY_TILE_WIDTH - 1)
        width = DISPLAY_TILE_WIDTH - x;

    if (y < 0)
    {
        height += y;
        y       = 0;
    }
    // BUG: the bottom is tested against the screen's width, so a rectangle
    // ending below row DISPLAY_TILE_HEIGHT writes past WIN_STATE.tilemap; the
    // one caller, the file list's highlight, never does.
#    if FIX_RECT_BOTTOM_CLIP
    if (y + height > DISPLAY_TILE_HEIGHT - 1)
#    else
    if (y + height > DISPLAY_TILE_WIDTH - 1)
#    endif
        height = DISPLAY_TILE_HEIGHT - y;

    if (width > 0 && height > 0)
    {
        // Byte offsets: BG_SCREEN_WIDTH entries of 2 bytes a row.
        Sint32 yOffset = y * (BG_SCREEN_WIDTH * 2);
        Sint32 xOffset = x << 1;
        Sint32 offset  = yOffset + xOffset;
        do
        {
            Sint32  remaining = width;
            Uint16 *cell      = (Uint16 *)(offset + (Sint32)tilemap);
            for (; remaining != 0; remaining--)
                *cell++ =
                    BG_TILE_PALETTE(HIGHLIGHT_PALETTE) | FILE_LIST_BAR_TILE;
            height--;
            offset += BG_SCREEN_WIDTH * 2;
        } while (height != 0);
        ((WIN_STATE *)tilemap)->dirty = 1;
    }
}

#endif

// The file list shows the chosen file's party as standing sprites in a row, and
// four Djinn sprites, one for each element, over the file's Djinn counts: both
// rows three tiles apart.
#define FILE_LIST_SPRITE_SPACING 3

// Shows the party of save file `summary` (up to four party members) as sprites
// in a row from tile (x, y) inside `window`, and starts placing them every tick
// (mnFileListPlacePartySprites).
void mnFileListShowPartySprites(WINDOW           *window,
                                Sint32            x,
                                Sint32            y,
                                BUP_FILE_SUMMARY *summary)
{
    SHOP_STATE *menu = MenuState;
    Sint32      i;

    for (i = 0; i < 4 && summary->party[i] != -1; i++)
    {
        SPR *sprite =
            fdSpriteCreateStub(fdPartyGetCharacterSpriteForChildhoodStub(
                summary->party[i], summary->childhood));

        if (sprite != NULL)
        {
            fdSpriteStartAnimationStub(sprite, ANIM_STAND);
            sprite->flags          = 0;
            sprite->image.priority = 0;
        }

        menu->partyMemberIcons[i] = sprite;
        menu->partyMemberX[i] =
            (x + window->x + i * FILE_LIST_SPRITE_SPACING) * 8 + 16;
        menu->partyMemberY[i]     = (y + window->y) * 8 + 16;
        menu->partyMemberScale[i] = toFIXED(1);
    }

    slSetEvent(mnFileListPlacePartySprites, EVENT_PASS_TICK);
}

// Stops placing the party sprites of the file list and releases them.
void mnFileListHidePartySprites(void)
{
    SHOP_STATE *menu = MenuState;
    Sint32      i;

    slCloseEvent(mnFileListPlacePartySprites);
    for (i = 0; i < 4; i++)
    {
        if (menu->partyMemberIcons[i] != NULL)
        {
            fdSpriteDestroyStub(menu->partyMemberIcons[i]);
            menu->partyMemberIcons[i] = NULL;
        }
    }
}

// An event: draws each party sprite of the file list at its place and scale for
// this tick.
void mnFileListPlacePartySprites(void)
{
    SHOP_STATE   *menu = MenuState;
    SPR_SCALE     scale;
    SPR_PLACEMENT pos;
    Sint32        index = 0;
    SPR          *sprite;

    while (1)
    {
        sprite = menu->partyMemberIcons[index];
        if (sprite != 0)
        {
            // Offset height and y equally to keep the visible row fixed.
            scale.x    = menu->partyMemberScale[index];
            scale.y    = menu->partyMemberScale[index];
            pos.x      = toFIXED(menu->partyMemberX[index]);
            pos.height = toFIXED(500);
            pos.y      = toFIXED(menu->partyMemberY[index]) + toFIXED(500);
            pos.groundHeight = 0;
            fdRenderApplyProjectedPlacementStub(
                sprite, &pos, &scale, FACING_SOUTH);
        }
        index += 1;
        if (index > 3)
        {
            break;
        }
    }
}

// Shows the four Djinn sprites, one for each element, in a row from tile (x, y)
// inside `window`, and starts placing them every tick
// (mnFileListPlaceDjinnSprites). Does nothing when `window` is NULL.
void mnFileListShowDjinnSprites(WINDOW *window, Sint32 x, Sint32 y)
{
    FILE_LIST_STATE *menu = MenuState;
    Sint32           i;

    if (window != NULL)
    {
        for (i = 0; i < 4; i++)
        {
            SPR *sprite = fdSpriteCreateStub(FileListDjinnSpriteIds[i]);

            if (sprite != NULL)
            {
                fdSpriteStartAnimationStub(sprite, ANIM_WALK);
                sprite->flags          = 0;
                sprite->image.priority = 0;
            }

            menu->figures[i] = sprite;
            menu->figureX[i] =
                (window->x + x + i * FILE_LIST_SPRITE_SPACING) * 8 + 16;
            menu->figureY[i] = (window->y + y) * 8 + 16;
        }

        slSetEvent(mnFileListPlaceDjinnSprites, EVENT_PASS_TICK);
    }
}

// Stops placing the Djinn sprites of the file list and releases them.
void mnFileListHideDjinnSprites(void)
{
    FILE_LIST_STATE *menu = MenuState;
    Sint32           i;

    slCloseEvent(mnFileListPlaceDjinnSprites);
    for (i = 0; i < 4; i++)
    {
        if (menu->figures[i] != NULL)
        {
            fdSpriteDestroyStub(menu->figures[i]);
            menu->figures[i] = NULL;
        }
    }
}

// An event: draws each Djinn sprite of the file list at its place, at scale
// 1.0, for this tick.
void mnFileListPlaceDjinnSprites(void)
{
    FILE_LIST_STATE *menu = MenuState;
    SPR_SCALE        scale;
    SPR_PLACEMENT    pos;
    Sint32           index;

    for (index = 0; index <= 3; index++)
    {
        SPR *sprite = menu->figures[index];

        if (sprite != NULL)
        {
            FIXED fullSize   = toFIXED(1);
            FIXED height     = toFIXED(500);

            scale.x          = fullSize;
            scale.y          = fullSize;
            pos.x            = toFIXED(menu->figureX[index]);
            pos.height       = height;
            pos.y            = toFIXED(menu->figureY[index]) + height;
            pos.groundHeight = 0;
            fdRenderApplyProjectedPlacementStub(
                sprite, &pos, &scale, FACING_SOUTH);
        }
    }
}

// Draws the Djinn counts of save file `summary`, one for each element, two
// digits each, 24 pixels apart on row 16 of `window`, under the Djinn sprites.
void mnFileListDrawDjinnCounts(WINDOW *window, BUP_FILE_SUMMARY *summary)
{
    Sint32 i;

    if (window != NULL)
    {
        for (i = 0; i < 4; i++)
            mnTextDrawNumberAtOffset(summary->djinn[i],
                                     2,
                                     window,
                                     i * FILE_LIST_SPRITE_SPACING * 8,
                                     16);
    }
}

// Where each edition draws the "Lv" label and the coin label, in pixels.
#define SUMMARY_LEVEL_X BY_LANGUAGE(72, 72, 72, 64, 59, 72)
#define SUMMARY_COINS_X BY_LANGUAGE(48, 48, 48, 56, 56, 48)
#define SUMMARY_DRAW_LEVEL                                                     \
    BY_LANGUAGE(mnTextDrawStringInWindow,                                      \
                mnTextDrawStringInWindow,                                      \
                mnTextDrawStringInWindow,                                      \
                mnTextDrawStringAtOffset,                                      \
                mnTextDrawStringAtOffset,                                      \
                mnTextDrawStringInWindow)

// Draws the summary of save file `summary` into `window`: the leader's name,
// level and class, the play time and the coins.
void mnFileListDrawSummary(WINDOW *window, BUP_FILE_SUMMARY *summary)
{
    Uint32 playTime[4];
    Sint32 y;

    if (window != 0)
    {
        mnWindowSpritePrepareForRedraw(window);
        mnWindowDrawDividerLine(window, 0, 4, 13, 4);
        mnTextDrawStringAtOffset(summary->name, window, 0, 0);
        y = 0;
        SUMMARY_DRAW_LEVEL(
            StatusScreenLevelLetterString, window, SUMMARY_LEVEL_X, 0);
        mnTextDrawNumberAtOffset(summary->level, 2, window, 80, y);
        mnTextDrawMessageAsTiles(
            summary->classId + MsgClassName, window, 0, 16);
#if LANGUAGE == LANGUAGE_JAPANESE
        // Coins on the third row, then "Play Time:" and the time.
        y = 32;
        mnTextDrawNumberInWindow(summary->coins, 6, window, 24, y);
        mnTextDrawMessageAsTiles(MsgCoins, window, 72, 32);
        mnTextDrawMessageAsTiles(MsgStatusLabel, window, 0, 48);
        mnTextDrawStringInWindow(
            mnStringFormatPlayTime(summary->playTime, (Uint8 *)playTime),
            window,
            48,
            48);
#else
        // "Play Time:" with the time under it, then the coins.
        mnTextDrawMessageAsTiles(MsgStatusLabel, window, 0, 32);
        mnTextDrawStringInWindow(
            mnStringFormatPlayTime(summary->playTime, (Uint8 *)playTime),
            window,
            48,
            40);
        y = 48;
        mnTextDrawNumberInWindow(summary->coins, 6, window, 0, y);
#    if LANGUAGE == LANGUAGE_FRENCH
        // French takes the singular "Pièce" for one coin or none.
        if (summary->coins > 1)
            mnTextDrawMessageAsTiles(MsgCoins, window, SUMMARY_COINS_X, 48);
        else
            mnTextDrawMessageAsTiles(MsgPiece, window, SUMMARY_COINS_X, 48);
#    else
        mnTextDrawMessageAsTiles(MsgCoins, window, SUMMARY_COINS_X, 48);
#    endif
#endif
    }
}

// The file list: lists the three files with each one's leader and area (or why
// it cannot be chosen) and, for the file under the cursor, its summary, its
// party and its Djinn, with the file's own palette glow.
Sint32 mnFileListSelectFile(Sint32 selectedFile, Sint32 menuMode)
{
    WINDOW *fileList;
#if FILE_LIST_GLOW_BAR_CURSOR
    BUP_STATE        *save;
    WINDOW           *summaryWindow;
    WINDOW           *partyWindow;
    WINDOW           *djinnWindow;
    BUP_FILE_SUMMARY *summary;
    WINDOW_SPR       *modePicture;
    Bool              summaryDirty;
    WIN_STATE        *state;
    Uint32            buildStamp;
    SHOP_STATE       *spriteState;
    Sint32            result;
    Sint32            i;
    Sint32            y;
#else
    WINDOW           *summaryWindow;
    BUP_STATE        *save;
    WINDOW           *partyWindow;
    WINDOW           *djinnWindow;
    BUP_FILE_SUMMARY *summary;
    WINDOW_SPR       *modePicture;
    Sint32            cursorStyle;
    Bool              summaryDirty;
    WIN_STATE        *state;
    Uint32            buildStamp;
    SHOP_STATE       *spriteState;
    MENU_CURSOR       fileCursor;
    Sint32            result;
    Sint32            i;
    Sint32            x;
    Sint32            y;
    Sint32            vramSlot;
    WINDOW_SPR       *cursorSprite;
#endif

    spriteState   = slHeapSlotAllocate(HEAP_SLOT_MENU, sizeof(*spriteState));
    save          = BupStateWork;
    summaryWindow = NULL;
    partyWindow   = NULL;
    djinnWindow   = NULL;
    summaryDirty  = TRUE;
    state         = WINDOW_STATE;
    buildStamp    = gmBuildStampGetTimeStub();
    // Start on the first file the mode allows. BUG: when none is, the jump to
    // done returns FILE_LIST_NO_FILE without releasing spriteState's
    // HEAP_SLOT_MENU block.
    if (selectedFile < 0)
        selectedFile = 0;
#if FILE_LIST_GLOW_BAR_CURSOR
    if (menuMode == FILE_LIST_CONTINUE)
    {
        for (i = 0; i < BUP_FILE_COUNT
                    && (save->summary[selectedFile].level == 0
                        || save->summary[selectedFile].sendFlag != 0);
             i++)
        {
            selectedFile++;
            if (selectedFile == BUP_FILE_COUNT)
                selectedFile = 0;
        }
        if (i == BUP_FILE_COUNT)
        {
            result = FILE_LIST_NO_FILE;
            goto done;
        }
    }
    else if (menuMode == FILE_LIST_BATTLE)
    {
        for (i = 0; i < BUP_FILE_COUNT
                    && (save->summary[selectedFile].level == 0
                        || save->summary[selectedFile].djinnCount == 0);
             i++)
        {
            selectedFile++;
            if (selectedFile == BUP_FILE_COUNT)
                selectedFile = 0;
        }
        if (i == BUP_FILE_COUNT)
        {
            result = FILE_LIST_NO_FILE;
            goto done;
        }
    }
    else if (menuMode == FILE_LIST_CLEARED)
    {
        for (i = 0; i < BUP_FILE_COUNT
                    && (save->summary[selectedFile].level == 0
                        || save->summary[selectedFile].sendFlag == 0);
             i++)
        {
            selectedFile++;
            if (selectedFile == BUP_FILE_COUNT)
                selectedFile = 0;
        }
        if (i == BUP_FILE_COUNT)
        {
            result = FILE_LIST_NO_FILE;
            goto done;
        }
    }
    else if (menuMode != FILE_LIST_SAVE)
    {
        for (i = 0;
             i < BUP_FILE_COUNT && (save->summary[selectedFile].level == 0);
             i++)
        {
            selectedFile++;
            if (selectedFile == BUP_FILE_COUNT)
                selectedFile = 0;
        }
        if (i == BUP_FILE_COUNT)
        {
            result = FILE_LIST_NO_FILE;
            goto done;
        }
    }

    // The file list, and the mode's sprite above it.
    DMA_FILL32(0, spriteState, sizeof(*spriteState));
    mnFileListStartGlow();
    fileList = mnWindowCreate(1, 2, 28, 7, WINDOW_FLAG_INSTANT);
    summary  = save->summary;
    y        = 0;
    for (i = 0; i < BUP_FILE_COUNT; i++, y += 16, summary++)
    {
        if (summary->level == 0)
        {
            mnTextDrawMessage(MsgSaveNoData, fileList, 10, y);
        }
        else if (summary->buildStamp < buildStamp)
        {
            // Saved by an older build: "(Continue from a Sanctum)", since such
            // a file resumes at MAIN_ROUTINE_STATE.restartScene, not where it
            // was saved (scene/file_screen.c).
            mnTextDrawMessage(MsgSaveContinue, fileList, 10, y);
        }
        else if (summary->playTime != summary->secondPartPlayTime)
        {
            mnTextDrawMessage(MsgSaveCorrupted, fileList, 10, y);
        }
        else if (menuMode == FILE_LIST_CLEARED && summary->sendFlag == 0)
        {
            mnTextDrawMessage(MsgSaveNotCleared, fileList, 10, y);
        }
        else
        {
            mnTextDrawString(summary->name, fileList, FILE_LIST_NAME_X, y);
            mnTextDrawMessage(
                summary->area + MsgDebugAreaName, fileList, 62, y);
            state->dirty = 1;
        }
    }
    mnWindowDrawDividerLine(fileList, 0, 2, 27, 2);
    mnWindowDrawDividerLine(fileList, 0, 4, 27, 4);
#else
    if (menuMode != FILE_LIST_SAVE)
    {
        for (i = 0;
             i < BUP_FILE_COUNT && (save->summary[selectedFile].level == 0);
             i++)
        {
            selectedFile++;
            if (selectedFile == BUP_FILE_COUNT)
                selectedFile = 0;
        }
        if (i == BUP_FILE_COUNT)
        {
            result = FILE_LIST_NO_FILE;
            goto done;
        }
    }
    if (menuMode == FILE_LIST_CONTINUE)
    {
        for (i = 0;
             i < BUP_FILE_COUNT && (save->summary[selectedFile].sendFlag != 0);
             i++)
        {
            selectedFile++;
            if (selectedFile == BUP_FILE_COUNT)
                selectedFile = 0;
        }
        if (i == BUP_FILE_COUNT)
        {
            result = FILE_LIST_NO_FILE;
            goto done;
        }
    }
    if (menuMode == FILE_LIST_BATTLE)
    {
        for (i = 0; i < BUP_FILE_COUNT
                    && (save->summary[selectedFile].djinnCount == 0);
             i++)
        {
            selectedFile++;
            if (selectedFile == BUP_FILE_COUNT)
                selectedFile = 0;
        }
        if (i == BUP_FILE_COUNT)
        {
            result = FILE_LIST_NO_FILE;
            goto done;
        }
    }
    if (menuMode == FILE_LIST_CLEARED)
    {
        for (i = 0;
             i < BUP_FILE_COUNT && (save->summary[selectedFile].sendFlag == 0);
             i++)
        {
            selectedFile++;
            if (selectedFile == BUP_FILE_COUNT)
                selectedFile = 0;
        }
        if (i == BUP_FILE_COUNT)
        {
            result = FILE_LIST_NO_FILE;
            goto done;
        }
    }

    // The file list, and the mode's sprite above it.
    DMA_FILL32(0, spriteState, sizeof(*spriteState));
    fileList = mnWindowCreate(1, 2, 28, 7, WINDOW_FLAG_INSTANT);

    for (i = 0, summary = save->summary; i < BUP_FILE_COUNT; i++, summary++)
    {
        if (save->summary[i].level == 0)
        {
            mnTextDrawMessage(MsgSaveNoData, fileList, 10, i * 16);
        }
        else if (save->summary[i].buildStamp < buildStamp)
        {
            // Saved by an older build: see the other editions' list above.
            mnTextDrawMessage(MsgSaveContinue, fileList, 10, i * 16);
        }
        else if (save->summary[i].playTime
                 != save->summary[i].secondPartPlayTime)
        {
            mnTextDrawMessage(MsgSaveCorrupted, fileList, 10, i * 16);
        }
        else if (menuMode == FILE_LIST_CLEARED
                 && save->summary[i].sendFlag == 0)
        {
            mnTextDrawMessage(MsgSaveNotCleared, fileList, 10, i * 16);
        }
        else
        {
            y = i * 16;
            mnTextDrawString(summary->name, fileList, FILE_LIST_NAME_X, y);
            mnTextDrawMessage(
                save->summary[i].area + MsgDebugAreaName, fileList, 72, y);
            state->dirty = 1;
        }
    }
    mnWindowDrawDividerLine(fileList, 0, 2, 27, 2);
    mnWindowDrawDividerLine(fileList, 0, 4, 27, 4);
    vramSlot = slVRAMCacheFindFreeEntry();
    if (vramSlot < VRAM_CACHE_ENTRY_COUNT)
    {
        slVRAMCacheLoad(vramSlot, 128, PointingHandTiles);
        x            = -12;
        y            = selectedFile * 16 + 4;
        cursorSprite = mnWindowSpriteCreate(
            vramSlot, WINDOW_SPRITE_SIZE_16X16, fileList, x, y);
        cursorSprite->motion = WINDOW_SPRITE_MOTION_STILL;
        fileCursor.anchor    = cursorSprite;
    }
    cursorStyle = 1;
#endif
    modePicture = mnTitleCreate(menuMode, fileList, 72, -24);

    while (1)
    {
        // Show the file under the cursor after it moves.
        if (summaryDirty != 0)
        {
            summaryDirty = FALSE;
            if (save->summary[selectedFile].level != 0)
            {
                mnWindowColorApply(
                    save->summary[selectedFile].windowHue,
                    save->summary[selectedFile].windowBrightness);
                if (summaryWindow == NULL)
                    summaryWindow =
                        mnWindowCreate(1, 10, 14, 9, WINDOW_FLAG_INSTANT);
                mnFileListDrawSummary(summaryWindow,
                                      &save->summary[selectedFile]);
                slSynch(1);
                if (partyWindow == NULL)
                    partyWindow =
                        mnWindowCreate(16, 10, 13, 3, WINDOW_FLAG_INSTANT);
                mnFileListHidePartySprites();
                mnFileListShowPartySprites(
                    partyWindow, 0, 0, &save->summary[selectedFile]);
                slSynch(1);
                if (save->summary[selectedFile].djinn[0]
                        + save->summary[selectedFile].djinn[1]
                        + save->summary[selectedFile].djinn[2]
                        + save->summary[selectedFile].djinn[3]
                    != 0)
                {
                    if (djinnWindow == NULL)
                        djinnWindow =
                            mnWindowCreate(16, 14, 13, 5, WINDOW_FLAG_INSTANT);
                    mnFileListDrawDjinnCounts(djinnWindow,
                                              &save->summary[selectedFile]);
                    mnFileListHideDjinnSprites();
                    mnFileListShowDjinnSprites(djinnWindow, 0, 0);
                }
                else
                {
                    mnFileListHideDjinnSprites();
                    mnWindowClose(djinnWindow, WINDOW_FLAG_INSTANT);
                    djinnWindow = NULL;
                }
            }
            else
            {
                mnWindowColorApply(MainRoutineStateWork.windowHue,
                                   MainRoutineStateWork.windowBrightness);
                mnFileListHideDjinnSprites();
                mnFileListHidePartySprites();
                mnWindowClose(djinnWindow, WINDOW_FLAG_INSTANT);
                mnWindowClose(partyWindow, WINDOW_FLAG_INSTANT);
                mnWindowClose(summaryWindow, WINDOW_FLAG_INSTANT);
                djinnWindow   = NULL;
                partyWindow   = NULL;
                summaryWindow = NULL;
            }
#if FILE_LIST_GLOW_BAR_CURSOR
            mnWindowSpriteRedrawSavedRect(fileList);
            mnWindowDrawDividerLine(fileList, 0, 2, 27, 2);
            mnWindowDrawDividerLine(fileList, 0, 4, 27, 4);
            mnWindowFillTilemapRect(fileList, 0, selectedFile * 2, 26, 1);
        }
#else
            x = fileList->x * 8 - 4;
            y = (fileList->y << 3) + selectedFile * 16 + 12;
            mnCursorSetStub(&fileCursor, x, y, cursorStyle);
            cursorStyle = 3;
        }
        mnCursorAdvanceStub(&fileCursor);
#endif
        mnTitleBob(modePicture);
        slSynch(1);
        // Up and down move to the previous or next file the mode allows; saving
        // allows every file, an empty one too.
        if (PerRepeat & KEY_UP)
        {
            slSoundPlayStub(SE_MENU_CURSOR_MOVE);
            summaryDirty = TRUE;
            do
            {
                selectedFile =
                    (selectedFile + BUP_FILE_COUNT - 1) % BUP_FILE_COUNT;
                if (menuMode == FILE_LIST_SAVE)
                    break;
            } while ((save->summary[selectedFile].level == 0
                      || (menuMode == FILE_LIST_CONTINUE
                          && save->summary[selectedFile].sendFlag != 0)
                      || (menuMode == FILE_LIST_BATTLE
                          && save->summary[selectedFile].djinnCount == 0)
                      || (menuMode == FILE_LIST_CLEARED
                          && save->summary[selectedFile].sendFlag == 0)));
        }
        else if (PerRepeat & KEY_DOWN)
        {
            slSoundPlayStub(SE_MENU_CURSOR_MOVE);
            summaryDirty = TRUE;
            do
            {
                selectedFile =
                    (selectedFile + BUP_FILE_COUNT + 1) % BUP_FILE_COUNT;
                if (menuMode == FILE_LIST_SAVE)
                    break;
            } while ((save->summary[selectedFile].level == 0
                      || (menuMode == FILE_LIST_CONTINUE
                          && save->summary[selectedFile].sendFlag != 0)
                      || (menuMode == FILE_LIST_BATTLE
                          && save->summary[selectedFile].djinnCount == 0)
                      || (menuMode == FILE_LIST_CLEARED
                          && save->summary[selectedFile].sendFlag == 0)));
        }
        else if (PerPush & KEY_B)
        {
            slSoundPlayStub(SE_MENU_CANCEL);
            result = -1;
            break;
        }
        else if (PerPush & KEY_A)
        {
            slSoundPlayStub(SE_MENU_CONFIRM);
            result = selectedFile;
            break;
        }
    }
    // Close the list and put the current game's window colours back.
    mnFileListHideDjinnSprites();
    mnFileListHidePartySprites();
    mnWindowClose(djinnWindow, WINDOW_FLAG_INSTANT);
    mnWindowClose(partyWindow, WINDOW_FLAG_INSTANT);
    mnWindowClose(summaryWindow, WINDOW_FLAG_INSTANT);
    mnWindowClose(fileList, WINDOW_FLAG_INSTANT);
#if FILE_LIST_GLOW_BAR_CURSOR
    mnFileListStopGlow();
#endif
    slHeapSlotRelease(HEAP_SLOT_MENU);
    mnWindowColorApply(MainRoutineStateWork.windowHue,
                       MainRoutineStateWork.windowBrightness);
    slSynch(1);
done:
    return result;
}

// The Save command: lets the player choose a file (the current one first), asks
// whether to save over it when it has data, then saves the game to it,
// ActorsWork included, and makes it the current file.
Sint32 mnSaveToChosenFile(void)
{
    Sint32     result;
    Sint32     file;
    Sint32     error;
    BUP_STATE *state;

    result = 0;
    error  = slBupInitState();
    if (error != 0)
    {
        mnFieldMessageShow(MsgNoBackupMemory, FIELD_MESSAGE_ZOOM);
        result = SAVE_ERROR_NO_MEMORY;
    }
    else
    {
        slBupLoadFileSummaries();
        state = BupStateWork;
        file  = mnFileListSelectFile(BupSlot, FILE_LIST_SAVE);
        if (file == -1)
        {
            result = file;
        }
        else
        {
            if (state->summary[file].level != 0)
            {
                mnFieldMessageShow(MsgOverwriteConfirm,
                                   FIELD_MESSAGE_ZOOM | FIELD_MESSAGE_KEEP_OPEN
                                       | FIELD_MESSAGE_LOWER);
                while (mnMessageAllTyped() == 0)
                {
                    slSynch(1);
                }
                if (mnYesNoMenuRun(1, 0, 0, 1) != 0)
                {
                    mnMessageCloseFinishedWindows();
                    goto done;
                }
                mnMessageCloseFinishedWindows();
            }
            BupSlot = file;
            slSoundPlayStub(MUS_SAVED);
            mnFieldMessageShow(MsgSaving,
                               FIELD_MESSAGE_ZOOM | FIELD_MESSAGE_KEEP_OPEN
                                   | FIELD_MESSAGE_LOWER);
            while (mnMessageAllTyped() == 0)
            {
                slSynch(1);
            }
            mnSaveBuildFileSummary();
            fdActorSnapshotStub();
            error  = slBupWritePart(file, BupBuffer);
            error |= slBupWritePart(file + BUP_FILE_COUNT,
                                    BupBuffer + BUP_PART_BYTES);
            mnMessageCloseFinishedWindows();
            if (error != 0)
            {
                mnFieldMessageShow(MsgSaveFailed, FIELD_MESSAGE_ZOOM);
                result = SAVE_ERROR_WRITE;
            }
            else
            {
                mnFieldMessageShow(MsgGameSaved,
                                   FIELD_MESSAGE_ZOOM | FIELD_MESSAGE_LOWER);
            }
        }
    }
done:
    slBupReleaseState();
    return result;
}

// Lets the player choose a file in file list `mode` (see FILE_LIST_MODE) and
// loads it into the save buffer as the current file, restoring its play time
// and options.
Sint32 mnSaveChooseAndLoadFile(Sint32 mode)
{
    Sint32 result = 0;
    Sint32 error  = slBupInitState();

    if (error != 0)
    {
        mnFieldMessageShow(MsgNoBackupMemory, FIELD_MESSAGE_ZOOM);
        result = SAVE_ERROR_NO_MEMORY;
    }
    else
    {
        Sint32 file;

        slBupLoadFileSummaries();
        file = mnFileListSelectFile(BupSlot, mode);
        if (file == -1)
        {
            result = file;
        }
        else
        {
            void *half  = &BupBuffer;

            error       = slBupReadPart(file, half);
            half        = (char *)half + BUP_PART_BYTES;
            error      |= slBupReadPart(file + BUP_FILE_COUNT, half);
            if (error != 0)
            {
                mnFieldMessageShow(MsgLoadFailed, FIELD_MESSAGE_ZOOM);
                result = SAVE_ERROR_READ;
            }
            else
            {
                PlayTimeTicks    = MainRoutineStateWork.playTime;
                IdleSleepEnabled = MainRoutineStateWork.idleSleepEnabled;
                IdleTicks        = 0;
                BupSlot          = file;
            }
        }
    }
    slBupReleaseState();
    return result;
}

// Loads the pointing hand cursor's tiles (PointingHandTiles, 128 bytes) into a
// free VRAM slot and returns the slot, which the caller frees with
// slVRAMCacheFreeEntry.
Sint32 mnPointingHandLoadIntoFreeSlot(void)
{
    Sint32 slot;

    slot = slVRAMCacheFindFreeEntry();
    slVRAMCacheLoad(slot, 128, PointingHandTiles);
    return slot;
}
