// Save files, the file list and the saving screen's progress bar.

#include "../screens_internal.h"
#include "flags.h"
#include "sounds.h"
#include "battle/battle.h"
#include "battle/battle_side.h"
#include "field/field_sprite.h"
#include "field/scene_tables.h"
#include "field/stubs.h"
#include "game/stubs.h"
#include "menu/menu.h"
#include "menu/stubs.h"
#include "sound/sound.h"
#include "sound/stubs.h"
#include "text/msg_ids.h"

// The menus' state (heap slot HEAP_SLOT_MENU) as the file list reads it: the
// party row of the shop's SHOP_STATE (shop/shop_internal.h), holding the party
// sprites of the file under the cursor, where each stands and its scale.
typedef struct FILE_LIST_STATE
{
    Uint8  menuScreens[248];    // the windows and lists before the party row
    void  *partyMemberIcons[8]; // up to four party sprites, null for none; row
                                // has room for eight
    Sint16 partyMemberX[8];     // pixels
    Sint16 partyMemberY[8];     // pixels
    FIXED  partyMemberScale[4]; // 16.16 fixed point, toFIXED(1) full size
} FILE_LIST_STATE;

// The saving screen's progress bar: its seven stages, a row of tile numbers
// each.
extern const Uint8 WindowProgressBarRows[];

// The progress bar's tiles, compressed.
extern const Uint8 WindowProgressBarTiles[];

// What mnSaveFindFreeFile returns when all BUP_FILE_COUNT files are in use.
#define SAVE_NO_FREE_FILE 999

// What the save functions return when they fail, after showing the message.
#define SAVE_ERROR_READ   -2  // a part could not be read
#define SAVE_ERROR_WRITE                                                       \
    -3                        // writing failed: "Failed to save." (or "Failed
                              // to erase.")
#define SAVE_ERROR_ERASE   -4 // erasing failed: "Failed to erase."
#define SAVE_ERROR_NO_FILE -5 // no empty file to copy into
#define SAVE_ERROR_NO_MEMORY                                                   \
    -9                        // no backup memory: "Unable to detect backup
                              // memory."

// The play time shown stops at PLAY_TIME_HOURS_MAX hours and 59 minutes.
#define PLAY_TIME_HOURS_MAX      999
#define MINUTES_PER_HOUR         60
#define SECONDS_PER_MINUTE       60

// A two-digit field for mnStringFormatNumber: with 100 added, its last two
// digits keep their leading zero.
#define WITH_LEADING_ZERO(n)     ((n) + 100)

// The words from GameFlagBytes that a file's checksum sums.
#define BUP_CHECKSUM_WORDS       968

// The file list's glow: the middle colour that HIGHLIGHT_PALETTE's colours 8 to
// 11 sway round, red twice as far as green and blue.
#define FILE_LIST_GLOW_RED       22
#define FILE_LIST_GLOW_GREEN     16
#define FILE_LIST_GLOW_BLUE      20

// The tiles between two of the file list's party sprites, and between two of
// its Djinn counts, one for each element.
#define FILE_LIST_SPRITE_SPACING 3
// How high the file list lifts a party sprite, in pixels, and how far it brings
// it forward: the two cancel on screen, and its depth runs past the field's
// last slot, so it is drawn in front of every field sprite and behind the
// windows' (OAM_DEPTH_WINDOW).
#define FILE_LIST_SPRITE_LIFT    500

// The progress bar: twelve tiles wide at tile column 9, row 9 of the window
// map, drawn from tiles 128 on (mnSaveProgressOpen loads them), in seven
// stages.
#define PROGRESS_BAR_X           9
#define PROGRESS_BAR_Y           9
#define PROGRESS_BAR_WIDTH       12
#define PROGRESS_BAR_LAST_ROW    6
#define PROGRESS_BAR_FIRST_TILE  128

// The music fades out under the progress screen and back after it by this much
// of BGM_UNITY_SCALE a frame.
#define PROGRESS_MUSIC_FADE_STEP 30

// The save's progress callback: moves the progress bar on by `step` sectors and
// draws its row of WindowProgressBarRows, the last (PROGRESS_BAR_LAST_ROW) once
// the bar is full.
void mnSaveProgressAdvance(Sint32 step)
{
    BUP_WORKSPACE *save = RamHeapSlots->bupState;
    Uint32         row;
    const Uint8   *src;
    Uint16        *dest;
    Sint32         i;

    // A three-sector write moves the bar twice as far a sector.
    if ((Sint16)save->sectorTotal <= 3)
        step <<= 1;
    row = (Sint16)(save->sectorCount += step);
    if (row > PROGRESS_BAR_LAST_ROW)
        row = PROGRESS_BAR_LAST_ROW;
    dest = (Uint16 *)WINDOW_TILEMAP_VRAM + PROGRESS_BAR_Y * BG_SCREEN_WIDTH
         + PROGRESS_BAR_X;
    src = WindowProgressBarRows + row * PROGRESS_BAR_WIDTH;
    for (i = 0; i < PROGRESS_BAR_WIDTH; i++)
        *dest++ = *src++ + WINDOW_TILE(PROGRESS_BAR_FIRST_TILE);
}

// Heading x coordinate: only French differs.
#define SAVING_X  FRENCH_OR(40, 76)
#define ERASING_X FRENCH_OR(48, 92)
#define COPYING_X FRENCH_OR(48, 84)

// What the progress screen says it is doing.
typedef enum SAVE_PROGRESS_KIND
{
    SAVE_PROGRESS_SAVING  = 0, // "Saving..." (MsgSaving)
    SAVE_PROGRESS_ERASING = 1, // "Erasing..." (MsgErasing)
    SAVE_PROGRESS_COPYING = 2  // "Copying..." (MsgCopying)
} SAVE_PROGRESS_KIND;

// Opens the progress screen for a SAVE_PROGRESS_KIND.
WINDOW *mnSaveProgressOpen(Uint32 kind)
{
    WINDOW *window;
    void   *tiles;
    Sint32  msg;

    window = mnWindowCreate(0, 0, 30, 20, 0);
    tiles  = slHeapAllocateEWRAM(256);
    slDecompressTaggedLZ(WindowProgressBarTiles, tiles);
    slDMAXCopy(tiles,
               BG_CHAR_BLOCK(0) + PROGRESS_BAR_FIRST_TILE * TILE_SIZE_4BPP,
               DMA_COPY_WORDS(64),
               REG_DMA3);
    switch (kind)
    {
        case SAVE_PROGRESS_SAVING:
            mnTextDrawMessage((Sint32)MsgSaving, window, SAVING_X, 40);
            break;
        case SAVE_PROGRESS_ERASING:
            mnTextDrawMessage((Sint32)MsgErasing, window, ERASING_X, 40);
            break;
        case SAVE_PROGRESS_COPYING:
            mnTextDrawMessage((Sint32)MsgCopying, window, COPYING_X, 40);
            break;
    }
    msg = (Sint32)MsgDoNotTurnThePower;
    mnTextDrawMessage(msg, window, 40, 88);
    mnTextDrawMessage(msg + 1, window, 40, 104);
    slSoundSetBGMVolumeTargetStub(0, PROGRESS_MUSIC_FADE_STEP);
    slSoundPlayStub(SE_STOP_EXIT_SE);
    slSynch(10);
    slHeapRelease(tiles);
    return window;
}

// Closes the progress screen.
WINDOW *mnSaveProgressClose(WINDOW *window)
{
    slSynch(10);
    fdPlayQueuedMusicStub();
    slSoundSetBGMVolumeTargetStub(BGM_UNITY_SCALE, PROGRESS_MUSIC_FADE_STEP);
    mnWindowClose(window, 0);
    return window;
}

// Stops DMA channel n.
#define DMA_STOP(n)                                                            \
    do                                                                         \
    {                                                                          \
        volatile Uint16 *dma  = REG_DMA0 + (n) * 6;                            \
        dma[5]               &= (Uint16)~DMA_START_TIMING_DRQ_REPEAT;          \
        dma[5]               &= (Uint16)~DMA_ENABLE;                           \
        dma[5];                                                                \
    } while (0)

// Runs slBupWritePart with interrupts masked and all four DMA channels stopped,
// setting mnSaveProgressAdvance as the save's progress callback around it, then
// restores IE and IME. mnSaveDeletePartMasked does the same around
// slBupDeletePart.
Sint32 mnSaveWritePartMasked(Sint32 partId, void *buf)
{
    volatile Uint32 ime;
    volatile Uint32 ie;
    Sint32          result;

    IRQ_LOCK(ime);
    IO_SAVE16(&REG_IE, ie);
    IO_WRITE16(0, &REG_IE);
    DMA_STOP(0);
    DMA_STOP(1);
    DMA_STOP(2);
    DMA_STOP(3);
    IRQ_UNLOCK(ime);
    slBupSetProgressCallback(mnSaveProgressAdvance);
    result = slBupWritePart(partId, buf);
    slBupSetProgressCallback(0);
    IRQ_LOCK(ime);
    REG_IE = ie;
    IRQ_UNLOCK(ime);
    return result;
}

// Deletes a part of a save file (slBupDeletePart) with interrupts masked and
// all four DMA channels stopped, setting mnSaveProgressAdvance as the save's
// progress callback around it, as mnSaveWritePartMasked does around
// slBupWritePart.
Sint32 mnSaveDeletePartMasked(Sint32 partId)
{
    volatile Uint32 ime;
    volatile Uint32 ie;
    Sint32          result;

    IRQ_LOCK(ime);
    IO_SAVE16(&REG_IE, ie);
    IO_WRITE16(0, &REG_IE);
    DMA_STOP(0);
    DMA_STOP(1);
    DMA_STOP(2);
    DMA_STOP(3);
    IRQ_UNLOCK(ime);
    slBupSetProgressCallback(mnSaveProgressAdvance);
    result = slBupDeletePart(partId);
    slBupSetProgressCallback(0);
    IRQ_LOCK(ime);
    REG_IE = ie;
    IRQ_UNLOCK(ime);
    return result;
}

// Unused: writes ticks as "HHH:MM:SS:CC", hours to hundredths, into out and
// returns out. Its stub is exported (stubs.s), but no overlay imports it and
// nothing calls it.
Uint8 *mnStringFormatStopwatch(Uint32 ticks, Uint8 *out)
{
    Uint8  digits[16];
    Uint8 *digitsCursor;
    Uint8 *textCursor;
    Uint32 fraction;
    Uint32 seconds;
    Uint32 minutes;
    Uint32 hours;
    Uint32 hundredths;

    fraction      = ticks % TICKS_PER_SECOND;
    ticks        /= TICKS_PER_SECOND;
    hundredths    = fraction * 100 / TICKS_PER_SECOND;
    seconds       = ticks % SECONDS_PER_MINUTE;
    ticks        /= SECONDS_PER_MINUTE;
    minutes       = ticks % MINUTES_PER_HOUR;
    hours         = ticks / MINUTES_PER_HOUR;

    digitsCursor  = mnStringFormatNumber(digits, hours, 3);
    *out          = *digitsCursor;
    digitsCursor++;
    textCursor  = out + 1;
    *textCursor = *digitsCursor;
    textCursor++;
    *textCursor = digitsCursor[1];
    textCursor++;
    *textCursor  = ':';

    digitsCursor = mnStringFormatNumber(digits, WITH_LEADING_ZERO(minutes), 2);
    textCursor++;
    *textCursor = digitsCursor[0];
    textCursor++;
    *textCursor = digitsCursor[1];
    textCursor++;
    *textCursor  = ':';

    digitsCursor = mnStringFormatNumber(digits, WITH_LEADING_ZERO(seconds), 2);
    textCursor++;
    *textCursor = digitsCursor[0];
    textCursor++;
    *textCursor = digitsCursor[1];
    textCursor++;
    *textCursor = ':';

    digitsCursor =
        mnStringFormatNumber(digits, WITH_LEADING_ZERO(hundredths), 2);
    textCursor++;
    *textCursor = digitsCursor[0];
    textCursor++;
    *textCursor   = digitsCursor[1];
    textCursor[1] = 0;

    return out;
}

// Writes the play time `ticks` into `out` as hours and minutes, "hhh:mm" with
// the hours right-aligned in three characters, and returns `out`. The time
// stops at 999:59.
void *mnStringFormatPlayTime(Sint32 ticks, Uint8 *out)
{
    Uint8  digits[16];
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
    BUP_WORKSPACE *state = RamHeapSlots->bupState;
    BUP_SUMMARY   *summary;
    Uint32         i;

    summary = state->summary;
    for (i = 0; i < BUP_FILE_COUNT; i++, summary++)
    {
        if (summary->level == 0)
            return i;
    }
    return SAVE_NO_FREE_FILE;
}

// Returns how many save files there are, leaving out those whose summary has
// its send flag set (the files saved at the end of the game) when `excludeSent`
// is nonzero, or SAVE_ERROR_NO_MEMORY when the backup memory cannot be read. It
// opens and releases the save workspace itself.
Sint32 mnSaveCountFilesExcludingSent(Sint32 excludeSent)
{
    Sint32         i;
    Sint32         count;
    BUP_SUMMARY   *summary;
    BUP_WORKSPACE *state;

    if (slBupInitState() != 0)
    {
        count = SAVE_ERROR_NO_MEMORY;
    }
    else
    {
        count = slBupLoadFileSummaries();
        if (excludeSent != 0)
        {
            state   = RamHeapSlots->bupState;
            summary = state->summary;
            for (i = 0; i < BUP_FILE_COUNT; i++)
            {
                if (summary[i].sendFlag != 0)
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
// Sets the title's options from them: Battle when a file has found a Djinni,
// Update when a file has a level and FLAG_REUNION clear.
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
        Sint32         i;
        BUP_WORKSPACE *state;

        fileCount                = slBupLoadFileSummaries();
        state                    = RamHeapSlots->bupState;
        AnyFileCleared           = 0;
        TitleBattleOptionEnabled = 0;
        TitleUpdateOptionEnabled = 0;
        for (i = 0; i < BUP_FILE_COUNT; i++)
        {
            if (state->summary[i].sendFlag != 0)
            {
                AnyFileCleared = 1;
                sentCount++;
            }
            if (state->summary[i].djinnCount != 0)
                TitleBattleOptionEnabled = 1;
            if (state->summary[i].level != 0 && state->summary[i].reunited == 0)
                TitleUpdateOptionEnabled = 1;
        }
    }
    slBupReleaseState();
    if (fileCount != 0 && sentCount == fileCount)
        return fileCount + SAVE_SCAN_ALL_CLEARED;
    return fileCount;
}

// Prepares the save buffer for writing: stamps the main routine's state with
// the time and options, then fills the file summary shown on the file menus
// (the leader's name, level and class, the play time, area, coins, Djinn of
// each element, the party, the send flag and how many Djinn it has found) and
// its checksum, the sum of the BUP_CHECKSUM_WORDS words from GameFlagBytes on.
Sint32 mnSaveBuildFileSummary(void)
{
    Uint16       members[14];
    BUP_SUMMARY *summary;
    UNIT        *leader;
    Uint8       *src;
    Uint8       *dest;
    Uint32      *word;
    Sint32       i;
    Uint32       sum = 0;

    // The summary's header comes before the save buffer.
    summary = (BUP_SUMMARY *)((Uint32)BupBuffer - offsetof(BUP_SUMMARY, name));
    MainRoutineStateWork.buildStamp       = gmBuildStampGetTimeStub(0);
    MainRoutineStateWork.playTime         = PlayTimeTicks;
    // A second copy of the play time, at the start of SceneLocalState.
    *(Uint32 *)SceneLocalState            = PlayTimeTicks;
    MainRoutineStateWork.idleSleepEnabled = IdleSleepEnabled;
    leader = gmUnitGet(MainRoutineStateWork.leaderActorId);
    dest   = summary->name;
    src    = leader->name;
    for (i = 0; i < (Sint32)sizeof(summary->name); i++)
        *dest++ = *src++;
    summary->level    = leader->level;
    summary->playTime = MainRoutineStateWork.playTime;
    summary->area     = fdAreaGetNameIndexStub(MainRoutineStateWork.next,
                                           MainRoutineStateWork.entrance);
    summary->classId  = leader->classId;
    summary->coins    = MainRoutineStateWork.coins;
    summary->djinn[0] = gmPartySumDjinnCountsStub(0);
    summary->djinn[1] = gmPartySumDjinnCountsStub(1);
    summary->djinn[2] = gmPartySumDjinnCountsStub(2);
    summary->djinn[3] = gmPartySumDjinnCountsStub(3);
    // Up to four party members, ended by -1.
    gmPartyListMembersStub((Sint16 *)members);
    for (i = 0; i <= 3 && members[i] != BATTLE_UNIT_LIST_END; i++)
        summary->party[i] = members[i];
    summary->party[i]         = -1;
    summary->windowHue        = MainRoutineStateWork.windowHue;
    summary->windowBrightness = MainRoutineStateWork.windowBrightness;
    summary->sendFlag         = MainRoutineStateWork.sendFlag;
    summary->djinnCount       = 0;
    for (i = FLAG_DJINN_FIRST; i <= FLAG_DJINNI(DJINNI_WIND19); i++)
    {
        if (slGameFlagGet(i))
            summary->djinnCount++;
    }
    summary->reunited = slGameFlagGet(FLAG_REUNION) != 0;
    {
        Sint32 n;
        Uint32 ticks;

        ticks   = MainRoutineStateWork.buildStamp;
        word    = (Uint32 *)GameFlagBytes;
        // The checksum's words, counted in fours and multiplied back below.
        n       = BUP_CHECKSUM_WORDS / 4;
        i       = 0;
        n     <<= 2;
        IO_WRITE32(ticks, &summary->buildStamp);
        goto test;
        do
        {
            sum += *word++;
            i++;
        test:;
        } while (i < n);
    }
    summary->checksum = sum;
    return 0;
}

// Writes both halves of the save buffer, as they are, to save file `file`.
// Returns 0, or a SAVE_ERROR_* after showing its message.
Sint32 mnSaveWriteFile(Sint32 file)
{
    Sint32 result = 0;

    if (slBupInitState() != 0)
    {
        mnFieldMessageShow((Sint32)MsgNoBackupMemory, FIELD_MESSAGE_ZOOM);
        result = SAVE_ERROR_NO_MEMORY;
    }
    else if (mnSaveWritePartMasked(file, BupBuffer) != 0)
    {
        mnFieldMessageShow((Sint32)MsgSaveFailed, FIELD_MESSAGE_ZOOM);
        result = SAVE_ERROR_WRITE;
    }
    slBupReleaseState();
    return result;
}

// Writes the link lobby's tallies (MainRoutineStateWork.linkTallies) into the
// current file's first part (BupSlot), under the saving screen, leaving the
// rest of the part as it was saved. Returns -1 when no file is current.
Sint32 mnSaveWriteLinkTallies(void)
{
    void  *part;
    Sint32 value;
    Sint32 result;
    Sint32 error;
    Sint32 progress;

    result = 0;
    part   = slHeapAllocateEWRAM(BUP_SECTORS_PER_PART * BUP_SECTOR_SIZE);
    value  = BupSlot;
    if (value != -1)
    {
        error = slBupInitState();
        if (error != 0)
        {
            mnFieldMessageShow((Sint32)MsgNoBackupMemory, FIELD_MESSAGE_ZOOM);
            result = SAVE_ERROR_NO_MEMORY;
        }
        else
        {
            Uint8 *tallies;

            error = slBupReadPart(BupSlot, part);
            // A failed read is reported, but the part is still written below
            // from whatever the buffer holds.
            if (error != 0)
            {
                mnFieldMessageShow((Sint32)MsgSaveFailed, FIELD_MESSAGE_ZOOM);
                result = SAVE_ERROR_READ;
            }
            // The tallies' place in the part is their place in the save buffer.
            tallies  = (Uint8 *)part + (Sint32)MainRoutineStateWork.linkTallies;
            tallies -= (Sint32)BupBuffer;
            slWordsCopyEntry(tallies,
                             MainRoutineStateWork.linkTallies,
                             sizeof(MainRoutineStateWork.linkTallies));
            progress = (Sint32)mnSaveProgressOpen(SAVE_PROGRESS_SAVING);
            error    = mnSaveWritePartMasked(BupSlot, part);
            mnSaveProgressClose((WINDOW *)progress);
            if (error != 0)
            {
                mnFieldMessageShow((Sint32)MsgSaveFailed, FIELD_MESSAGE_ZOOM);
                result = SAVE_ERROR_WRITE;
            }
        }
        slBupReleaseState();
        slHeapRelease(part);
        value = result;
    }
    return value;
}

// Saves the game to `file` (the last file for any past it) under "Saving...",
// then says "Your game was saved." or that it failed.
Sint32 mnSaveToFile(Uint32 file)
{
    Sint32 result = 0;
    Sint32 error;

    if (file > BUP_FILE_COUNT - 1)
        file = BUP_FILE_COUNT - 1;
    if (slBupInitState() != 0)
    {
        mnFieldMessageShow((Sint32)MsgNoBackupMemory, FIELD_MESSAGE_ZOOM);
        result = SAVE_ERROR_NO_MEMORY;
    }
    else
    {
        slBupLoadFileSummaries();
        BupSlot = file;
        slSoundPlayStub(MUS_SAVED);
        mnFieldMessageShow((Sint32)MsgSaving,
                           FIELD_MESSAGE_ZOOM | FIELD_MESSAGE_KEEP_OPEN
                               | FIELD_MESSAGE_LOWER);
        mnSaveBuildFileSummary();
        fdActorTableSnapshotStub();
        error = mnSaveWritePartMasked(file, BupBuffer);
        while (mnMessageAllTyped() == 0)
            slSynch(1);
        mnMessageCloseFinishedWindows();
        if (error != 0)
        {
            mnFieldMessageShow((Sint32)MsgSaveFailed, FIELD_MESSAGE_ZOOM);
            result = SAVE_ERROR_WRITE;
        }
        else
        {
            mnFieldMessageShow((Sint32)MsgGameSaved,
                               FIELD_MESSAGE_ZOOM | FIELD_MESSAGE_LOWER);
        }
    }
    slBupReleaseState();
    return result;
}

// Lets the player choose a file and saves the game to it, asking first before
// it writes over a file in use.
Sint32 mnSaveToChosenFile(void)
{
    Sint32         result = 0;
    Sint32         file;
    Sint32         error;
    Sint32         progress;
    BUP_WORKSPACE *state;

    if (slBupInitState() != 0)
    {
        mnFieldMessageShow((Sint32)MsgNoBackupMemory, FIELD_MESSAGE_ZOOM);
        result = SAVE_ERROR_NO_MEMORY;
    }
    else
    {
        slBupLoadFileSummaries();
        file = mnFileListSelectFile(BupSlot, FILE_LIST_SAVE);
        if (file == -1)
        {
            result = file;
        }
        else
        {
            state = RamHeapSlots->bupState;
            if (state->summary[file].level != 0)
            {
                mnFieldMessageShow((Sint32)MsgOverwriteConfirm,
                                   FIELD_MESSAGE_ZOOM | FIELD_MESSAGE_KEEP_OPEN
                                       | FIELD_MESSAGE_LOWER);
                while (mnMessageAllTyped() == 0)
                    slSynch(1);
                if (mnYesNoMenuRun(1, 0, 0, NO) != YES)
                {
                    mnMessageCloseFinishedWindows();
                    goto done;
                }
                mnMessageCloseFinishedWindows();
            }
            BupSlot  = file;
            progress = (Sint32)mnSaveProgressOpen(SAVE_PROGRESS_SAVING);
            mnSaveBuildFileSummary();
            fdActorTableSnapshotStub();
            error = mnSaveWritePartMasked(file, BupBuffer);
            mnSaveProgressClose((WINDOW *)progress);
            mnMessageCloseFinishedWindows();
            if (error != 0)
            {
                mnFieldMessageShow((Sint32)MsgSaveFailed, FIELD_MESSAGE_ZOOM);
                result = SAVE_ERROR_WRITE;
            }
            else
            {
                mnFieldMessageShow((Sint32)MsgGameSaved,
                                   FIELD_MESSAGE_ZOOM | FIELD_MESSAGE_LOWER);
            }
        }
    }
done:
    slBupReleaseState();
    return result;
}

// Lets the player choose a file for `purpose` (FILE_LIST_PURPOSE) and loads it,
// with its play time and Auto-Sleep setting. Returns 0, -1 when cancelled, or a
// SAVE_ERROR_* after showing its message.
Sint32 mnSaveChooseAndLoadFile(Sint32 purpose)
{
    Sint32 result = 0;
    Sint32 file;

    if (slBupInitState() != 0)
    {
        mnFieldMessageShow((Sint32)MsgNoBackupMemory, FIELD_MESSAGE_ZOOM);
        result = SAVE_ERROR_NO_MEMORY;
    }
    else
    {
        slBupLoadFileSummaries();
        file = mnFileListSelectFile(BupSlot, purpose);
        if (file == -1)
        {
            result = file;
        }
        else if (slBupReadPart(file, BupBuffer) != 0)
        {
            mnFieldMessageShow((Sint32)MsgLoadFailed, FIELD_MESSAGE_ZOOM);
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
    slBupReleaseState();
    return result;
}

// Selects a file and copies it to a free file. Its failures say "Failed to
// erase." (MsgEraseFailed), as erasing's do.
Sint32 mnSaveCopyFile(void)
{
    Sint32 result = 0;
    Sint32 file;   // the file chosen, then the free file it is copied into
    Sint32 status; // the read's, then the write's
    Sint32 progress;

    if (slBupInitState() != 0)
    {
        mnFieldMessageShow((Sint32)MsgNoBackupMemory, FIELD_MESSAGE_ZOOM);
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
            void *buf = BupBuffer;

            status    = slBupReadPart(file, buf);
            if (status != 0)
            {
                mnFieldMessageShow((Sint32)MsgLoadFailed, FIELD_MESSAGE_ZOOM);
                result = SAVE_ERROR_READ;
            }
            else
            {
                file = mnSaveFindFreeFile();
                if (file == SAVE_NO_FREE_FILE)
                {
                    mnFieldMessageShow((Sint32)MsgEraseFailed,
                                       FIELD_MESSAGE_ZOOM);
                    result = SAVE_ERROR_NO_FILE;
                }
                else
                {
                    progress =
                        (Sint32)mnSaveProgressOpen(SAVE_PROGRESS_COPYING);
                    status = mnSaveWritePartMasked(file, buf);
                    mnSaveProgressClose((WINDOW *)progress);
                    if (status != 0)
                    {
                        mnFieldMessageShow((Sint32)MsgEraseFailed,
                                           FIELD_MESSAGE_ZOOM);
                        result = SAVE_ERROR_WRITE;
                    }
                    else
                    {
                        mnFieldMessageShow((Sint32)MsgFileCopied,
                                           FIELD_MESSAGE_ZOOM);
                    }
                }
            }
        }
    }
    slBupReleaseState();
    return result;
}

#if (LANGUAGE == LANGUAGE_FRENCH)
// The French confirmation window is farther left.
#    define ERASE_CONFIRM_X 4
#else
#    define ERASE_CONFIRM_X 8
#endif

// Lets the player choose a file and, once they answer Yes, erases it.
Sint32 mnSaveEraseSelectedFile(void)
{
    Sint32 result = 0;
    Sint32 file;
    Sint32 progress;
    Sint32 error;

    if (slBupInitState() != 0)
    {
        mnFieldMessageShow((Sint32)MsgNoBackupMemory, FIELD_MESSAGE_ZOOM);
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
            mnMessageOpenWindow((Sint32)MsgEraseConfirm,
                                ERASE_CONFIRM_X,
                                1,
                                MESSAGE_WINDOW_UNREAD);
            while (mnMessageAllTyped() == 0)
                slSynch(1);
            if (mnYesNoMenuRun(1, 0, 3, NO) != YES)
            {
                mnMessageCloseFinishedWindows();
            }
            else
            {
                mnMessageCloseFinishedWindows();
                progress = (Sint32)mnSaveProgressOpen(SAVE_PROGRESS_ERASING);
                error    = mnSaveDeletePartMasked(file);
                mnSaveProgressClose((WINDOW *)progress);
                if (error != 0)
                {
                    mnFieldMessageShow((Sint32)MsgEraseFailed,
                                       FIELD_MESSAGE_ZOOM);
                    result = SAVE_ERROR_ERASE;
                }
                else
                {
                    mnFieldMessageShow((Sint32)MsgFileErased,
                                       FIELD_MESSAGE_ZOOM);
                }
            }
        }
    }
    slBupReleaseState();
    return result;
}

// An event that makes colours 8-11 of HIGHLIGHT_PALETTE glow: each follows a
// sine wave of the frame counter, eight frames behind the one before.
void mnFileListUpdatePulse(void)
{
    Sint32          *frameCount;
    volatile Uint16 *palette;
    Sint32           colour;
    FIXED            sine;
    Sint32           i;

    frameCount = (Sint32 *)&FrameCount;
    palette    = (volatile Uint16 *)&BG_PLTT_COLOR(HIGHLIGHT_PALETTE, 8);
    for (i = 0; i <= 3; i++)
    {
#if FIX_SIGNED_OVERFLOW
        // Wrap the frame phase before slSin takes its low sixteen bits.
        sine = slSin((((Uint32)*frameCount + i * 8U) * (TRIG_TURN * 3 / 256U))
                     & TRIG_ANGLE_MASK);
#else
        sine = slSin((*frameCount + i * 8) * (TRIG_TURN * 3 / 256));
#endif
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
    }
}

// Starts the palette glow (mnFileListUpdatePulse) as an event.
void mnFileListStartPulse(void)
{
    slSetEvent(mnFileListUpdatePulse, EVENT_PASS_TICK);
}

// Stops the palette glow.
void mnFileListStopPulse(void)
{
    slCloseEvent(mnFileListUpdatePulse);
}

// The window tile the file list's chosen row is filled with, drawn in
// HIGHLIGHT_PALETTE, whose colours mnFileListUpdatePulse makes glow.
#define FILE_LIST_HIGHLIGHT_TILE 6

// Fills the `width` x `height` tile rectangle at (x, y) inside `window`,
// clipped to the screen as mnWindowSetTextTileBitRect clips, with
// FILE_LIST_HIGHLIGHT_TILE: the file list's glowing bar under the chosen file.
void mnFileListFillHighlight(
    WINDOW *window, Sint32 x, Sint32 y, Sint32 width, Sint32 height)
{
    WIN_STATE *state = (WIN_STATE *)RamHeapSlots->windowState;
    Sint32     sum;

    sum = x + window->x;
    x   = sum + 1;
    sum = y + window->y;
    y   = sum + 1;

    if (x < 0)
    {
        width += x;
        x      = 0;
    }
    if (x + width > (DISPLAY_TILE_WIDTH - 1))
        width = DISPLAY_TILE_WIDTH - x;

    if (y < 0)
    {
        height += y;
        y       = 0;
    }
    // BUG: the bottom is tested against the screen's width, so a rectangle
    // ending below row DISPLAY_TILE_HEIGHT writes past WIN_STATE.tilemap; the
    // one caller, the file list's highlight, never does.
#if FIX_RECT_BOTTOM_CLIP
    if (y + height > DISPLAY_TILE_HEIGHT - 1)
#else
    if (y + height > DISPLAY_TILE_WIDTH - 1)
#endif
        height = DISPLAY_TILE_HEIGHT - y;

    if (width > 0 && height > 0)
    {
        // Byte offsets: BG_SCREEN_WIDTH entries of 2 bytes a row.
        Sint32 yOffset = y * (BG_SCREEN_WIDTH * 2);
        Sint32 xOffset = x << 1;
        Sint32 offset  = yOffset + ((Sint32)state + xOffset);
        do
        {
            Sint32  remaining = width;
            Uint16 *cell = (Uint16 *)(offset + offsetof(WIN_STATE, tilemap));
            if (remaining != 0)
            {
                do
                {
                    remaining--;
                    *cell++ = BG_TILE_PALETTE(HIGHLIGHT_PALETTE)
                            | FILE_LIST_HIGHLIGHT_TILE;
                } while (remaining != 0);
            }
            height--;
            offset += BG_SCREEN_WIDTH * 2;
        } while (height != 0);
        state->dirty = 1;
    }
}

// Shows the party of save file `summary` (up to four party members) as sprites
// in a row from tile (x, y) inside `window`, and starts placing them every tick
// (mnFileListPlacePartySprites).
void mnFileListShowPartySprites(WINDOW      *window,
                                Sint32       x,
                                Sint32       y,
                                BUP_SUMMARY *summary)
{
    FILE_LIST_STATE *state = RamHeapSlots->menuState;
    Sint32           i;

    for (i = 0; i < 4 && summary->party[i] != -1; i++)
    {
        FIELD_SPR *sprite = (FIELD_SPR *)fdSpriteCreateStub(summary->party[i]);

        if (sprite != 0)
        {
            fdSpriteStartAnimationStub(sprite, ANIM_STAND);
            sprite->flags    = 0;
            sprite->priority = 0;
        }

        state->partyMemberIcons[i] = sprite;
        state->partyMemberX[i] =
            (x + window->x + i * FILE_LIST_SPRITE_SPACING) * 8 + 16;
        state->partyMemberY[i]     = (y + window->y) * 8 + 16;
        state->partyMemberScale[i] = toFIXED(1);
    }

    slSetEvent(mnFileListPlacePartySprites, EVENT_PASS_TICK);
}

// Stops placing the party sprites of the file list and releases them.
void mnFileListHidePartySprites(void)
{
    FILE_LIST_STATE *state = RamHeapSlots->menuState;
    Sint32           i;

    slCloseEvent(mnFileListPlacePartySprites);
    for (i = 0; i < 4; i++)
    {
        if (state->partyMemberIcons[i] != NULL)
        {
            fdSpriteDestroyStub(state->partyMemberIcons[i]);
            state->partyMemberIcons[i] = NULL;
        }
    }
}

// An event: draws each party sprite of the file list at its place and scale for
// this tick.
void mnFileListPlacePartySprites(void)
{
    FILE_LIST_STATE *state = (FILE_LIST_STATE *)RamHeapSlots->menuState;
    Sint32           scale[2];
    FIXED            pos[4];
    Sint32           index = 0;
    FIELD_SPR       *sprite;

    while (1)
    {
        sprite = state->partyMemberIcons[index];
        if (sprite != NULL)
        {
            scale[0] = state->partyMemberScale[index];
            scale[1] = state->partyMemberScale[index];
            pos[0]   = toFIXED(state->partyMemberX[index]);
            pos[1]   = toFIXED(FILE_LIST_SPRITE_LIFT);
            pos[2]   = toFIXED(state->partyMemberY[index])
                   + toFIXED(FILE_LIST_SPRITE_LIFT);
            pos[3] = 0;
            fdRenderApplyProjectedPlacementStub(
                (SPR *)sprite, pos, scale, FACING_SOUTH);
        }
        index += 1;
        if (index > 3)
        {
            break;
        }
    }
}

// Draws a saved game's Djinn of each element into `window`, four two-digit
// numbers 24 pixels apart at y 16; nothing when `window` is null.
void mnFileListDrawDjinnCounts(WINDOW *window, BUP_SUMMARY *summary)
{
    Sint32 i;

    if (window != 0)
    {
        for (i = 0; i < ELEMENT_COUNT; i++)
            mnTextDrawNumberAtOffset(summary->djinn[i],
                                     2,
                                     window,
                                     i * FILE_LIST_SPRITE_SPACING * 8,
                                     16);
    }
}

// Edition-specific x positions of the level and coin labels, in pixels.
#if (LANGUAGE == LANGUAGE_SPANISH)
#    define SUMMARY_LEVEL_X 64
#    define SUMMARY_COINS_X 56
#elif (LANGUAGE == LANGUAGE_FRENCH)
#    define SUMMARY_LEVEL_X 59
#    define SUMMARY_COINS_X 56
#elif (LANGUAGE == LANGUAGE_GERMAN) || (LANGUAGE == LANGUAGE_ITALIAN)
#    define SUMMARY_COINS_X 56
#else
#    define SUMMARY_COINS_X 48
#endif

// Draws a file's summary into window, when there is one: the leader's name,
// level and class, the play time and the coins.
void mnFileListDrawSummary(WINDOW *window, BUP_SUMMARY *summary)
{
    Uint32 playTime[4]; // the play time text
    Sint32 y;

    if (window != 0)
    {
        mnWindowSpritePrepareForRedraw(window);
        mnWindowDrawDividerLine(window, 0, 4, 13, 4);
        mnTextDrawStringAtOffset(summary->name, window, 0, 0);
        y = 0;
#if (LANGUAGE == LANGUAGE_SPANISH) || (LANGUAGE == LANGUAGE_FRENCH)
        mnTextDrawStringAtOffset(
            (Uint8 *)StatusMenuLevelLetterString, window, SUMMARY_LEVEL_X, 0);
#else
        mnTextDrawStringInWindow(
            (Uint8 *)StatusMenuLevelLetterString, window, 72, 0);
#endif
        mnTextDrawNumberAtOffset(summary->level, 2, window, 80, y);
        mnTextDrawMessageAsTiles(
            summary->classId + (Sint32)MsgClassName, window, 0, 16);
#if (LANGUAGE == LANGUAGE_JAPANESE)
        y = 32;
        mnTextDrawNumberInWindow(summary->coins, 6, window, 24, y);
        mnTextDrawMessageAsTiles((Sint32)MsgCoins, window, 72, 32);
        mnTextDrawMessageAsTiles((Sint32)MsgStatusLabel, window, 0, 48);
        mnTextDrawStringInWindow(
            mnStringFormatPlayTime(summary->playTime, (Uint8 *)playTime),
            window,
            48,
            48);
#else
        mnTextDrawMessageAsTiles((Sint32)MsgStatusLabel, window, 0, 32);
        mnTextDrawStringInWindow(
            mnStringFormatPlayTime(summary->playTime, (Uint8 *)playTime),
            window,
            48,
            40);
        y = 48;
        mnTextDrawNumberInWindow(summary->coins, 6, window, 0, y);
#    if (LANGUAGE == LANGUAGE_FRENCH)
        // French takes the singular "Pièce" for one coin or none.
        if (summary->coins > 1)
            mnTextDrawMessageAsTiles(
                (Sint32)MsgCoins, window, SUMMARY_COINS_X, 48);
        else
            mnTextDrawMessageAsTiles(
                (Sint32)MsgPiece, window, SUMMARY_COINS_X, 48);
#    else
        mnTextDrawMessageAsTiles((Sint32)MsgCoins, window, SUMMARY_COINS_X, 48);
#    endif
#endif
    }
}

// Where the leader's name and the area name start in a file's row of the file
// list, in pixels: the European languages start both farther left.
#define FILE_LIST_LEADER_X BY_LANGUAGE(12, 12, 6, 6, 6, 6)
#define FILE_LIST_AREA_X   BY_LANGUAGE(72, 72, 62, 62, 62, 62)

// mnFileListSelectFile's result when no file can be chosen for its purpose.
#define SAVE_MENU_NO_FILE  -2

// Moves mnFileListSelectFile's cursor round the files, from selectedFile, to
// the first that is neither empty nor `unusable`; when every file is one or the
// other, the list never opens and returns SAVE_MENU_NO_FILE.
#define FILE_LIST_SKIP_FILES(unusable)                                         \
    for (i = 0; i < BUP_FILE_COUNT                                             \
                && (save->summary[selectedFile].level == 0 || (unusable));     \
         i++)                                                                  \
    {                                                                          \
        selectedFile++;                                                        \
        if (selectedFile > BUP_FILE_COUNT - 1)                                 \
            selectedFile = 0;                                                  \
    }                                                                          \
    if (i == BUP_FILE_COUNT)                                                   \
    {                                                                          \
        result = SAVE_MENU_NO_FILE;                                            \
        goto done;                                                             \
    }

// The file list: lists the three files with each one's leader and area (or why
// it cannot be chosen) and, for the file under the cursor, its summary, its
// party and its Djinn, in that file's window colours. Returns the file chosen
// for `purpose` (FILE_LIST_PURPOSE), or -1 when cancelled.
Sint32 mnFileListSelectFile(Sint32 selectedFile, Sint32 purpose)
{
    WINDOW        *fileList;
    BUP_WORKSPACE *save;
    WINDOW        *summaryWindow;
    WINDOW        *partyWindow;
    WINDOW        *djinnWindow;
    BUP_SUMMARY   *summary;
    void          *heading;
    Bool           summaryDirty;
    Uint32         buildStamp;
    void          *menuState;
    Sint32         result;
    Sint32         i;
    Sint32         y;

    menuState     = slHeapSlotAllocate(HEAP_SLOT_MENU, MENU_STATE_SIZE);
    save          = RamHeapSlots->bupState;
    summaryWindow = NULL;
    partyWindow   = NULL;
    djinnWindow   = NULL;
    summaryDirty  = TRUE;
    buildStamp    = gmBuildStampGetTimeStub();
    if (selectedFile < 0)
        selectedFile = 0;
    // Move the cursor on to the first file the purpose can take.
    if (purpose == FILE_LIST_CONTINUE)
    {
        FILE_LIST_SKIP_FILES(save->summary[selectedFile].sendFlag != 0);
    }
    else if (purpose == FILE_LIST_BATTLE)
    {
        // FILE_LIST_SKIP_FILES, written out because this loop alone wraps the
        // cursor when it reaches BUP_FILE_COUNT rather than when it passes the
        // last file.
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
            result = SAVE_MENU_NO_FILE;
            goto done;
        }
    }
    else if (purpose == FILE_LIST_CLEARED)
    {
        FILE_LIST_SKIP_FILES(save->summary[selectedFile].sendFlag == 0);
    }
    else if (purpose == FILE_LIST_UPDATE)
    {
        FILE_LIST_SKIP_FILES(save->summary[selectedFile].reunited != 0);
    }
    else if (purpose != FILE_LIST_SAVE)
    {
        FILE_LIST_SKIP_FILES(FALSE);
    }

    DMA_FILL32(0, menuState, MENU_STATE_SIZE);
    mnFileListStartPulse();
    fileList = mnWindowCreate(1, 2, 28, 7, WINDOW_FLAG_INSTANT);
    for (i = 0, summary = save->summary; i < BUP_FILE_COUNT; i++, summary++)
    {
        if (save->summary[i].level == 0)
        {
            mnTextDrawMessage((Sint32)MsgSaveNoData, fileList, 10, i * 16);
        }
        else if (save->summary[i].buildStamp < buildStamp)
        {
            mnTextDrawMessage((Sint32)MsgSaveContinue, fileList, 10, i * 16);
        }
        else if (save->summary[i].playTime
                 != save->summary[i].secondPartPlayTime)
        {
            mnTextDrawMessage((Sint32)MsgSaveCorrupted, fileList, 10, i * 16);
        }
        else if (purpose == FILE_LIST_CLEARED && save->summary[i].sendFlag == 0)
        {
            mnTextDrawMessage((Sint32)MsgSaveNotCleared, fileList, 10, i * 16);
        }
        else if (purpose == FILE_LIST_UPDATE && save->summary[i].reunited != 0)
        {
            mnTextDrawMessage((Sint32)MsgSavePostReunion, fileList, 10, i * 16);
        }
        else
        {
            y = i * 16;
            mnTextDrawString(summary->name, fileList, FILE_LIST_LEADER_X, y);
            mnTextDrawMessage(save->summary[i].area + (Sint32)MsgDebugAreaName,
                              fileList,
                              FILE_LIST_AREA_X,
                              y);
        }
    }
    heading = mnTitleCreate(purpose, (WINDOW *)fileList, 72, -24);
    mnDjinnFiguresInitTopRowStub();
    for (i = 0, y = 144; i < 4; i++, y += 24)
        mnDjinnFiguresSetSlotPosStub(i, y, 128);
    mnDjinnFiguresSetShownStub(0);
    slSynch(1);

    while (1)
    {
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
                    (WINDOW *)partyWindow, 0, 0, &save->summary[selectedFile]);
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
                    mnFileListDrawDjinnCounts((WINDOW *)djinnWindow,
                                              &save->summary[selectedFile]);
                    mnDjinnFiguresSetShownStub(1);
                }
                else
                {
                    mnDjinnFiguresSetShownStub(0);
                    mnWindowClose(djinnWindow, 2);
                    djinnWindow = NULL;
                }
            }
            else
            {
                mnWindowColorApply(MainRoutineStateWork.windowHue,
                                   MainRoutineStateWork.windowBrightness);
                mnDjinnFiguresSetShownStub(0);
                mnFileListHidePartySprites();
                mnWindowClose(djinnWindow, 2);
                mnWindowClose(partyWindow, 2);
                mnWindowClose(summaryWindow, 2);
                djinnWindow   = NULL;
                partyWindow   = NULL;
                summaryWindow = NULL;
            }
            mnWindowSpriteRedrawSavedRect(fileList);
            mnWindowDrawDividerLine(fileList, 0, 2, 27, 2);
            mnWindowDrawDividerLine(fileList, 0, 4, 27, 4);
            mnFileListFillHighlight(fileList, 0, selectedFile * 2, 26, 1);
        }
        mnTitleBob(heading);
        slSynch(1);
        if (PerWork.repeat & KEY_UP)
        {
            slSoundPlayStub(SE_MENU_CURSOR_MOVE);
            summaryDirty = TRUE;
            do
            {
                selectedFile =
                    (selectedFile + BUP_FILE_COUNT - 1) % BUP_FILE_COUNT;
                if (purpose == FILE_LIST_SAVE)
                    break;
            } while (save->summary[selectedFile].level == 0
                     || (purpose == FILE_LIST_CONTINUE
                         && save->summary[selectedFile].sendFlag != 0)
                     || (purpose == FILE_LIST_BATTLE
                         && save->summary[selectedFile].djinnCount == 0)
                     || (purpose == FILE_LIST_CLEARED
                         && save->summary[selectedFile].sendFlag == 0)
                     || (purpose == FILE_LIST_UPDATE
                         && save->summary[selectedFile].reunited != 0));
        }
        else if (PerWork.repeat & KEY_DOWN)
        {
            slSoundPlayStub(SE_MENU_CURSOR_MOVE);
            summaryDirty = TRUE;
            do
            {
                selectedFile =
                    (selectedFile + BUP_FILE_COUNT + 1) % BUP_FILE_COUNT;
                if (purpose == FILE_LIST_SAVE)
                    break;
            } while (save->summary[selectedFile].level == 0
                     || (purpose == FILE_LIST_CONTINUE
                         && save->summary[selectedFile].sendFlag != 0)
                     || (purpose == FILE_LIST_BATTLE
                         && save->summary[selectedFile].djinnCount == 0)
                     || (purpose == FILE_LIST_CLEARED
                         && save->summary[selectedFile].sendFlag == 0)
                     || (purpose == FILE_LIST_UPDATE
                         && save->summary[selectedFile].reunited != 0));
        }
        else if (PerWork.push & KEY_B)
        {
            slSoundPlayStub(SE_MENU_CANCEL);
            result = -1;
            break;
        }
        else if (PerWork.push & KEY_A)
        {
            slSoundPlayStub(SE_MENU_CONFIRM);
            result = selectedFile;
            break;
        }
    }
    mnDjinnFiguresReleaseTopRowStub();
    mnFileListHidePartySprites();
    mnWindowClose(djinnWindow, 2);
    mnWindowClose(partyWindow, 2);
    mnWindowClose(summaryWindow, 2);
    mnWindowClose(fileList, 2);
    mnFileListStopPulse();
    slHeapSlotRelease(HEAP_SLOT_MENU);
    mnWindowColorApply(MainRoutineStateWork.windowHue,
                       MainRoutineStateWork.windowBrightness);
    slSynch(1);
done:
    return result;
}
