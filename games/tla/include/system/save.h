#ifndef ALCHEMY_SYSTEM_SAVE_H
#define ALCHEMY_SYSTEM_SAVE_H

// Flash save sector headers, file summaries, and save workspace.

#include "types.h"
#include "static_assert.h"

// The save group. The save in flash: its sectors, parts and summaries, and the
// save's state. The save's place in flash and its limits.
enum
{
    BUP_FLASH_TIMER             = 2,     // The timer handed to the SDK's flash
                                         // library.
    BUP_FLASH_IDENTIFY_ATTEMPTS = 8,     // Tries, a tick apart.
    BUP_SECTOR_COUNT            = 15,    // Flash sectors used; as a sector
                                         // number, "none" in the save
                                         // functions.
    BUP_SECTORS_PER_PART        = 3,     // A part fills three sectors in a row.
    BUP_SECTOR_SIZE             = 4096,
    BUP_PART_NONE               = 16,    // The part id of a free or invalidated
                                         // sector.
    BUP_FILE_COUNT              = 3,     // The save files, parts 0 to 2.
    BUP_PART_EXTRA              = 3,     // The part after the files, whose
                                         // summary is the extra one in the
                                         // save's state.
    BUP_COUNTER_LIMIT           = 65000, // The highest counter a write keeps; a
                                         // copy written past it is rewritten as
                                         // 1.
    // Payload bytes summed into the checksum: a part's three sectors less its
    // header.
    BUP_CHECKSUM_BYTES          = BUP_SECTORS_PER_PART * BUP_SECTOR_SIZE - 16
};

// A save file's summary for the file screen: the leader's name, level and
// class, the area, play time, coins, Djinn and party. secondPartPlayTime is
// filled on reading from the start of the file's next sector (offset 0x10, or
// 0x110 for the extra summary); if it differs from playTime, the file was not
// written whole.
typedef struct BUP_SUMMARY
{
    Uint8  slotHeader[16];     // room for the part's BUP_SECTOR_HEADER
    Uint8  name[12];           // the leader's
    Uint8  level;              // the leader's
    Uint8  classId;            // the leader's
    Uint16 area;               // area name number (fdAreaGetNameIndex)
    Uint32 playTime;           // ticks
    Uint32 coins;
    Sint8  djinn[4];           // the party's Djinn of each element
    Sint8  party[5];           // up to four party members, ended by -1
    Sint8  sendFlag;           // MainRoutineStateWork.sendFlag: the file is
                               // cleared
    Sint8  djinnCount;         // the Djinn found: their flags from
                               // FLAG_DJINN_FIRST
    Sint8  reunited;           // FLAG_REUNION is set
    Uint8  windowHue;          // MainRoutineStateWork.windowHue
    Uint8  windowBrightness;   // MainRoutineStateWork.windowBrightness
    Uint16 buildStamp;         // low half of the build stamp saved with the
                               // game
    Uint32 secondPartPlayTime; // next sector's playTime; mismatch flags torn
                               // write
    Uint32 checksum;           // the sum of the 968 words from GameFlagBytes
} BUP_SUMMARY;

// The save's state: which of the BUP_SECTOR_COUNT flash sectors hold a part,
// their part ids and counters, one part's three sectors and the summaries.
typedef struct BUP_WORKSPACE
{
    Uint8  occupied[BUP_SECTOR_COUNT];                   // 1 for a sector
                                                         // holding the current
                                                         // copy of a part.
    Uint8  partId[BUP_SECTOR_COUNT];                     // Each sector's part.
    Uint16 count[BUP_SECTOR_COUNT];                      // Each sector's
                                                         // counter.
    Uint8  slot[BUP_SECTORS_PER_PART * BUP_SECTOR_SIZE]; // One part's sectors,
                                                         // read from or written
                                                         // to flash.
    BUP_SUMMARY summary[BUP_FILE_COUNT];                 // Each file's, from
                                                         // parts 0 to 2.
    BUP_SUMMARY extra;                                   // Part 3's summary.
    void        (*progress)(Sint32 step);                // Called between
                                                         // sector writes, if
                                                         // set.
    Uint16      sectorCount;                             // 0 when a write
                                                         // starts.
    Uint16      sectorTotal;                             // Sectors to write: a
                                                         // part's, and as many
                                                         // again when an old
                                                         // copy is invalidated.
} BUP_WORKSPACE;

// The header of a save sector in flash: its signature, the part it holds, its
// checksum and its counter.
typedef struct BUP_SECTOR_HEADER
{
    // `CAMELOT`, unterminated.
    Uint8  signature[7];
    Uint8  partId;
    Uint16 checksum;
    Uint16 count;
    Uint8  reserved[4]; // No code names it.
} BUP_SECTOR_HEADER;

// Where a save image, EWRAM from BupBuffer as a part holds it, keeps the game
// flags, MainRoutineStateWork and CharacterUnits. The Clear Data and the data
// transferred from The Broken Seal come in this layout.
#define BUP_IMAGE_GAME_FLAGS         64
#define BUP_IMAGE_MAIN_ROUTINE_STATE 576
#define BUP_IMAGE_UNITS              1312
// Where The Broken Seal's save image keeps its units (CharacterUnits), 32 bytes
// before this game's BUP_IMAGE_UNITS: the Clear scene copies an image it
// receives by link from the main routine's state on that much further on, its
// units landing on this game's.
#define BROKEN_SEAL_SAVE_IMAGE_UNITS 1280

STATIC_ASSERT(sizeof(BUP_SUMMARY) == 64);
STATIC_ASSERT(offsetof(BUP_WORKSPACE, count) == 30);
STATIC_ASSERT(offsetof(BUP_WORKSPACE, summary) == 12348);
STATIC_ASSERT(offsetof(BUP_WORKSPACE, extra) == 12540);
STATIC_ASSERT(sizeof(BUP_WORKSPACE) == 12612);
STATIC_ASSERT(sizeof(BUP_SECTOR_HEADER) == 16);

#endif
