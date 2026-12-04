#ifndef ALCHEMY_SYSTEM_SAVE_H
#define ALCHEMY_SYSTEM_SAVE_H

// Flash save sector headers, file summaries, and save state.

#include "types.h"
#include "static_assert.h"
#include "system/heap.h"

// The save group. The save state: sector headers and file summaries. The save
// files; file n is parts n and n + BUP_FILE_COUNT.
#define BUP_FILE_COUNT 3

// The header of a save sector in flash: its signature, the part it holds, its
// checksum and its counter.
typedef struct BUP_SECTOR_HEADER
{
    Uint8  signature[7]; // `CAMELOT`, unterminated
    Uint8  partId;       // parts n, n + BUP_FILE_COUNT; BUP_PART_NONE
                         // (system/sl_bup.c) free
    Uint16 checksum;     // low half of the payload's checksum
    Uint16 count;        // the highest is the current copy; restarts after
                         // 65000
    Uint8  reserved[4];
} BUP_SECTOR_HEADER;

// A save file's summary for the file list: the leader's name, level and class,
// the area, play time, coins, Djinn and party.
typedef struct BUP_FILE_SUMMARY
{
    Uint8  slotHeader[16];       // Room for the part's BUP_SECTOR_HEADER.
    Uint8  name[12];             // The leader's.
    Uint8  level;                // The leader's; 0 for an empty file.
    Uint8  classId;              // The leader's.
    Uint16 area;                 // Area name number (fdAreaGetNameIndex).
    Uint32 playTime;             // Ticks.
    Uint32 coins;
    Sint8  djinn[4];             // The party's Djinn of each element.
    Sint8  party[5];             // Up to four party members, ended by -1.
    Sint8  sendFlag;             // Copied from MAIN_ROUTINE_STATE.sendFlag,
                                 // which saving at the end of the game sets;
                                 // the file list for cleared data lists a file
                                 // without it as not cleared.
    Sint8  djinnCount;           // How many Djinn flags (FLAG_DJINN_FIRST on)
                                 // are set.
    Sint8  childhood;            // FLAG_CHILDHOOD is set; remaps the party's
                                 // sprites.
    Uint16 windowHue        : 8; // bits: 15..8 windowBrightness | 7..0
                                 // windowHue MAIN_ROUTINE_STATE.windowHue.
    Uint16 windowBrightness : 8; // MAIN_ROUTINE_STATE.windowBrightness.
    Uint16 buildStamp;           // Low half of MAIN_ROUTINE_STATE.buildStamp; a
                                 // file below the current stamp is listed as
                                 // from an older build.
    Uint32 secondPartPlayTime;   // Filled on reading: the play time from the
                                 // file's second part. A file whose playTime
                                 // differs is listed as corrupted.
    Uint32 checksum;             // The sum of the 968 words from GameFlagBytes.
} BUP_FILE_SUMMARY;

// The save state: which of the 16 flash sectors hold a part, their part ids and
// counters, one sector's buffer and the three files' summaries.
typedef struct BUP_STATE
{
    Uint8  occupied[16]; // 1 for a sector holding the current copy of a part.
    Uint8  partId[16];   // Each sector's part; 16 for none.
    Uint16 count[16];    // Each sector's counter.

    union                // One sector, read from or written to flash.
    {
        struct
        {
            BUP_SECTOR_HEADER header;
            Uint8             payload[4080];
        } part;

        Uint8 bytes[4096];
    } slot;

    BUP_FILE_SUMMARY summary[BUP_FILE_COUNT]; // Each file's summary, read from
                                              // its first part.
} BUP_STATE;

STATIC_ASSERT(sizeof(BUP_FILE_SUMMARY) == 64);
STATIC_ASSERT(offsetof(BUP_FILE_SUMMARY, level) == 28);
STATIC_ASSERT(offsetof(BUP_FILE_SUMMARY, sendFlag) == 49);
STATIC_ASSERT(offsetof(BUP_FILE_SUMMARY, checksum) == 60);
STATIC_ASSERT(offsetof(BUP_STATE, slot) == 64);
STATIC_ASSERT(offsetof(BUP_STATE, summary) == 4160);
STATIC_ASSERT(sizeof(BUP_SECTOR_HEADER) == 16);
STATIC_ASSERT(sizeof(BUP_STATE) == 4352);
STATIC_ASSERT(offsetof(BUP_STATE, partId) == 16);
STATIC_ASSERT(offsetof(BUP_STATE, count) == 32);
STATIC_ASSERT(offsetof(BUP_FILE_SUMMARY, djinnCount) == 50);
STATIC_ASSERT(offsetof(BUP_FILE_SUMMARY, secondPartPlayTime) == 56);

// The save state, heap slot HEAP_SLOT_BUP under its own name; null between save
// operations.
#define BupStateWork               (*(BUP_STATE **)&HeapSlots[HEAP_SLOT_BUP])

// The word, counted from SceneLocalState (system/ewram.s), which opens a file's
// second part, that holds the second copy of the play time
// (mnSaveBuildFileSummary): InventorySnapshotWork's last, past SceneLocalState.
#define SECOND_PART_PLAY_TIME_WORD 64

#endif
