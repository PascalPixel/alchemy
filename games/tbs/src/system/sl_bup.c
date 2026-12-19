// Saving: flash sectors, parts and the save state.

#include "sl_local.h"

// Starts a DMA 3 transfer; control_ is the unit count with the DMA_ flags <<
// 16.
#define START_DMA(source_, destination_, control_)                             \
    slDMAXCopy(                                                                \
        (const void *)(source_), (void *)(destination_), (control_), REG_DMA3)

// Waits until a START_DMA transfer is done.
#define WAIT_DMA() slDMAWait(DMA3)

// The save code's timer, retries, sectors and checksum.
enum
{
    BUP_FLASH_TIMER             = 2,     // the hardware timer the SDK's flash
                                         // library uses
    BUP_FLASH_IDENTIFY_ATTEMPTS = 8,     // tries, a tick apart
    BUP_SECTOR_COUNT            = 16,    // sectors scanned; also "none" as a
                                         // sector number below
    BUP_PART_NONE               = 16,    // the part id of a free or invalidated
                                         // sector
    BUP_COUNTER_LIMIT           = 65000, // highest write counter kept; past it,
                                         // rewritten as 1
    BUP_CHECKSUM_BYTES          = 4072   // payload bytes checksummed: all 4080
                                         // but the last 8
};

// Where a file's second copy of the play time lies in its second part:
// mnSaveBuildFileSummary (window/screens/save.c) writes it into
// SceneLocalState, which opens the save image's second half, after the part's
// header.
#define BUP_SECOND_PLAY_TIME_OFFSET                                            \
    (sizeof(BUP_SECTOR_HEADER) + SECOND_PART_PLAY_TIME_WORD * sizeof(Uint32))

// Copies the buffered sector header and waits for DMA to finish.
static inline void slBupCopySectorHeader(BUP_SECTOR_HEADER *dest,
                                         const BUP_STATE   *state)
{
    START_DMA(&state->slot, dest, DMA_COPY_WORDS(sizeof(*dest) / 4));
    WAIT_DMA();
}

// Allocates the save state (heap slot HEAP_SLOT_BUP), installs the SDK's flash
// library's BUP_FLASH_TIMER handler, identifies the flash chip (up to eight
// tries, a tick apart) and scans all 16 sectors into the save state's occupied,
// partId and counter tables: a sector counts as taken when its signature and
// checksum are good, and of two copies of a part only the newer stays taken.
Bool slBupInitState(void)
{
    BUP_STATE         *state;
    BUP_SECTOR_HEADER  header;
    BUP_SECTOR_HEADER *slot;
    Uint32             index;

    state = slHeapSlotAllocateEWRAM(HEAP_SLOT_BUP, sizeof(*state));
    DMA_FILL32(0, state, sizeof(*state));
    SetFlashTimerIntr(BUP_FLASH_TIMER, &IrqHandlers[IRQ_TIMER2]);

    // Wait a tick after every failed probe, including the last one, before
    // reporting that no flash chip answered.
    for (index = 0; index < BUP_FLASH_IDENTIFY_ATTEMPTS; index++)
    {
        if ((Uint16)IdentifyFlash() == 0)
            break;
        slSynch(1);
    }
    if (index >= BUP_FLASH_IDENTIFY_ATTEMPTS)
        return TRUE;

    for (index = 0; index < BUP_SECTOR_COUNT; index++)
    {
        Uint32 status;
        Uint32 part;

        state->occupied[index] = 0;
        state->partId[index]   = BUP_PART_NONE;
        state->count[index]    = 0;
        status                 = slBupReadSector(index);
        slBupCopySectorHeader(&header, state);
        // Held across the signature check and the header reads below.
        slot = &header;

        // Not a save sector, or one for no part, or a damaged one: it stays
        // free.
        if (slBupCompareBytes(slot->signature, "CAMELOT", 7) != 0)
            continue;
        state->count[index] = slot->count;
        part                = slot->partId;
        if ((Uint8)part >= BUP_PART_NONE)
            continue;
        if (status != 0)
            continue;

        state->occupied[index] = 1;
        state->partId[index]   = part;
        // An interrupted replacement can leave both copies valid.
        for (; status < index; status++)
        {
            if (state->partId[status] == (Uint8)part)
            {
                if (state->count[status] < slot->count)
                    state->occupied[status] = 0;
                else
                    state->occupied[index] = 0;
            }
        }
    }
    return FALSE;
}

// Picks the free sector to write part `partId` to, at random, or returns
// BUP_SECTOR_COUNT for none. The last free sector is kept for replacing a part
// that already has a copy.
Uint32 slBupSelectWriteSector(Sint32 partId)
{
    Uint32 empty[BUP_SECTOR_COUNT];
    Sint32 count;
    Uint32 index;
    Uint8 *slot;
    Uint8  value;

    slot  = BupStateWork->occupied;
    count = 0;
    for (index = 0; index < BUP_SECTOR_COUNT; index += 1)
    {
        value = *slot++;
        if (value == 0)
        {
            empty[count++] = index;
        }
    }
    index = BUP_SECTOR_COUNT;
    if (count != 0)
    {
        if (count == 1)
        {
            index = empty[0];
            if (slBupFindLatestSector(partId) == BUP_SECTOR_COUNT)
            {
                index = BUP_SECTOR_COUNT;
            }
        }
        else
        {
            // A free sector at random, so the writes spread over the free
            // sectors and no sector of the flash chip wears out first; nothing
            // else depends on which free sector a part takes.
            index = slRandom() % count;
            index = empty[index];
        }
    }
    return index;
}

// Programs the save state's sector buffer into flash sector `sector` and
// verifies it, through the SDK's flash library's function for this chip.
Uint32 slBupWriteSector(Sint32 sector)
{
    BUP_STATE *state = BupStateWork;
    Uint16     index = sector;

    if (ProgramFlashSectorWork(index, state->slot.bytes) != 0)
        return 1;
    if (VerifyFlashSector(index, state->slot.bytes) != 0)
        return 1;
    return 0;
}

// Reads flash sector `index` into the save state's sector buffer. Returns 0
// when its checksum is good.
Sint32 slBupReadSector(Sint32 index)
{
    BUP_STATE        *state;
    BUP_SECTOR_HEADER header;
    Uint32            checksum;

    state = BupStateWork;
    ReadFlash(index, 0, state->slot.bytes, sizeof(state->slot));
    slBupCopySectorHeader(&header, state);
    checksum = slBupChecksumSector();
    return (Uint16)checksum - header.checksum;
}

// Unused: erases flash sector `sector` with the SDK's flash library's function
// for this chip.
UNUSED Uint16 slBupEraseSector(Uint16 sector)
{
    return EraseFlashSectorWork(sector);
}

// The sector header's first eight bytes: the signature, then a part id byte
// each writer replaces.
static const Uint8 BupHeaderTemplate[8] = {
    'C', 'A', 'M', 'E', 'L', 'O', 'T', 'T'};

// Saves 4080 bytes from `src` as part `partId`: writes the new copy with the
// next counter, then invalidates the old one, updating the save state's sector
// tables.
Bool slBupWritePart(Sint32 partId, void *src)
{
    BUP_STATE        *state;
    BUP_SECTOR_HEADER header;
    Uint32            current;
    Uint32            slot;

    state = BupStateWork;
    DMA_FILL32(0, &state->slot, sizeof(state->slot));
    WAIT_DMA();
    current = slBupFindLatestSector(partId);
    slot    = slBupSelectWriteSector(partId);
    if (slot >= BUP_SECTOR_COUNT)
        return TRUE;

    // Build the new sector before changing which old sector counts as current.
    START_DMA(src,
              state->slot.part.payload,
              DMA_COPY_WORDS(sizeof(state->slot.part.payload) / 4));
    WAIT_DMA();
    START_DMA(BupHeaderTemplate, &header, DMA_COPY_WORDS(2));
    WAIT_DMA();
    header.partId   = partId;
    header.checksum = slBupChecksumSector();
    header.count    = slBupGetLatestCounter(partId) + 1;
    START_DMA(&header, &state->slot.part.header, DMA_COPY_WORDS(4));
    WAIT_DMA();

    if (slBupWriteSector(slot) != 0)
        return TRUE;
    // A power loss before invalidation leaves two valid copies; the next scan
    // chooses the new one by its higher counter.
    if (current < BUP_SECTOR_COUNT && slBupInvalidateSector(current) != 0)
        return TRUE;

    if (header.count > BUP_COUNTER_LIMIT)
    {
        // Past the limit the count starts again at 1, rewritten over the old
        // copy: the scan compares counters plainly, so a wrapped one would
        // lose.
        header.count = 1;
        START_DMA(&header, &state->slot.part.header, DMA_COPY_WORDS(4));
        WAIT_DMA();
        if (slBupWriteSector(current) != 0)
            return TRUE;
        if (slBupInvalidateSector(slot) != 0)
            return TRUE;
        slot = current;
    }

    state->occupied[slot] = 1;
    state->partId[slot]   = partId;
    state->count[slot]    = header.count;
    return FALSE;
}

// Loads the current copy of part `partId` (4080 bytes) into `dest`. Returns 1
// when there is none and 0 otherwise.
Uint32 slBupReadPart(Sint32 partId, void *dest)
{
    BUP_STATE *state;
    Uint32     index;

    state = BupStateWork;
    index = slBupFindLatestSector(partId);
    if (index >= BUP_SECTOR_COUNT)
        return 1;
    slBupReadSector(index);
    START_DMA(state->slot.part.payload,
              dest,
              DMA_COPY_WORDS(sizeof(state->slot.part.payload) / 4));
    WAIT_DMA();
    return 0;
}

// Invalidates the current copy of part `partId`. Called when the file list
// erases a file.
Uint32 slBupDeletePart(Sint32 partId)
{
    Sint32 index;

    index = slBupFindLatestSector(partId);
    if ((Uint32)index >= BUP_SECTOR_COUNT)
    {
        return 1U;
    }
    if (slBupInvalidateSector(index) != 0)
    {
        return 1;
    }
    return 0;
}

// Sums the first BUP_CHECKSUM_BYTES payload bytes of the save state's sector
// buffer; the final eight payload bytes are excluded.
Sint32 slBupChecksumSector(void)
{
    BUP_STATE *state;
    Uint32     limit;
    Uint32     offset;
    Sint32     sum;

    state = BupStateWork;
    limit = BUP_CHECKSUM_BYTES - 1;
    sum   = 0;
    for (offset = 0; offset <= limit; offset += 8)
    {
        sum += state->slot.part.payload[offset + 0];
        sum += state->slot.part.payload[offset + 1];
        sum += state->slot.part.payload[offset + 2];
        sum += state->slot.part.payload[offset + 3];
        sum += state->slot.part.payload[offset + 4];
        sum += state->slot.part.payload[offset + 5];
        sum += state->slot.part.payload[offset + 6];
        sum += state->slot.part.payload[offset + 7];
    }
    return sum;
}

// Returns the occupied sector holding the newest copy of part `partId`, or
// BUP_SECTOR_COUNT.
Uint32 slBupFindLatestSector(Sint32 partId)
{
    BUP_STATE *state;
    Uint32     latestCounter;
    Uint32     latestSlot;
    Uint32     i;

    state         = BupStateWork;
    latestSlot    = BUP_SECTOR_COUNT;
    latestCounter = 0;
    for (i = 0; i < BUP_SECTOR_COUNT; i++)
    {
        if (state->occupied[i] != 0 && partId == state->partId[i])
        {
            if (latestCounter < state->count[i])
            {
                latestCounter = state->count[i];
                latestSlot    = i;
            }
        }
    }
    return latestSlot;
}

// Overwrites sector `index` with a header for no part (BUP_PART_NONE) and
// clears its occupied entry. Returns 0 on success and 1 on failure.
Bool slBupInvalidateSector(Sint32 index)
{
    BUP_STATE        *state;
    BUP_SECTOR_HEADER header;

    state = BupStateWork;
    DMA_FILL32(0, &header, sizeof(header));
    WAIT_DMA();
    START_DMA(BupHeaderTemplate, &header, DMA_COPY_WORDS(2));
    WAIT_DMA();
    header.partId = BUP_PART_NONE;
    header.count  = 0;
    START_DMA(&header, &state->slot.part.header, DMA_COPY_WORDS(4));
    WAIT_DMA();
    if (slBupWriteSector(index) != 0)
        return TRUE;
    state->occupied[index] = 0;
    state->partId[index]   = BUP_PART_NONE;
    state->count[index]    = 0;
    return FALSE;
}

// Compares `count` bytes, as memcmp does.
Sint32 slBupCompareBytes(const Uint8 *left, const Uint8 *right, Sint32 count)
{
    Sint32 difference = 0;

    while (count != 0)
    {
        difference = *left - *right;
        if (difference != 0)
            break;
        count--;
        left++;
        right++;
    }
    return difference;
}

// Returns the highest counter among the copies of part `partId`.
Uint32 slBupGetLatestCounter(Sint32 partId)
{
    BUP_STATE *state;
    Uint32     latestCounter;
    Uint32     i;

    state         = BupStateWork;
    latestCounter = 0;
    for (i = 0; i < BUP_SECTOR_COUNT; i++)
    {
        if (state->occupied[i] != 0 && partId == state->partId[i])
        {
            if (latestCounter < state->count[i])
                latestCounter = state->count[i];
        }
    }
    return latestCounter;
}

// Reads the summary at the start of each of the three save files into the save
// state's summary table for the file list, and each file's second copy of the
// play time, from BUP_SECOND_PLAY_TIME_OFFSET in its second part, into its
// secondPartPlayTime (zero when it has none).
Sint32 slBupLoadFileSummaries(void)
{
    BUP_STATE        *state;
    BUP_FILE_SUMMARY *summary;
    Uint32            group;
    Sint32            count;

    state   = BupStateWork;
    summary = state->summary;
    count   = 0;
    group   = 0;
    do
    {
        Uint32 index;

        DMA_FILL32(0, summary, sizeof(*summary));
        index = slBupFindLatestSector(group);
        if (index < BUP_SECTOR_COUNT)
        {
            ReadFlash(index, 0, (Uint8 *)summary, sizeof(*summary));
            count++;
        }
        index = slBupFindLatestSector(group + BUP_FILE_COUNT);
        if (index < BUP_SECTOR_COUNT)
            ReadFlash(index,
                      BUP_SECOND_PLAY_TIME_OFFSET,
                      (Uint8 *)&summary->secondPartPlayTime,
                      sizeof(summary->secondPartPlayTime));
        else
            summary->secondPartPlayTime = 0;
        group++;
        summary++;
    } while (group < BUP_FILE_COUNT);
    return count;
}

// Removes the flash timer handler and frees the save state's heap slot, with
// every block allocated after it in the same pool.
Uint32 slBupReleaseState(void)
{
    slIntFunction(IRQ_TIMER2, 0, NULL);
    slHeapSlotRelease(HEAP_SLOT_BUP);
    // UB: nothing is returned, and no caller reads the result
#if FIX_FUNCTION_SIGNATURES
    return 0;
#endif
}

#undef BUP_SECOND_PLAY_TIME_OFFSET
#undef WAIT_DMA
#undef START_DMA
