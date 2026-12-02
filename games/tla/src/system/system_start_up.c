// Power-up, the cartridge's language, the build stamp and code loading. Part of
// system.c.

#include "sound/stubs.h"

// Powers the game up: stops any HBlank DMA left running, sets the cartridge
// wait states, clears IWRAM, installs the interrupt handlers and the resident
// IWRAM code, loads the window graphics and the sound driver, then enters
// gmMainRoutineRun and never returns.
void slInit(void)
{
    DMA0_STOP();
    IO_WRITE16(WAITCNT_GAME, &REG_WAITCNT);
    // Clear IWRAM up to CartridgeResetMarker; the stacks above it are in use.
    DMA_FILL32(0, (void *)IWRAM_START, 30 * 1024);
    slHeapInit();
    slInstallIWRAMAndIRQs();
#if FIX_TYPE_PUNNING
    IoWriteQueueWork.count   = 0;
    IoWriteQueueWork.padding = 0;
#else
    *(Uint32 *)&IoWriteQueueWork.count = 0;
#endif
    DebugTextEnabled      = 0;
    DebugMode             = 0;
    CpuLoadDisplayEnabled = 0;
    slCopyBuildStamp();
    slWindowLoadGraphics();
    slPrintClear();
    REG_DISPCNT = DISPCNT_BG0_ON | DISPCNT_OBJ_1D_MAP;
    slIntFunction(IRQ_VBLANK, 1, slVBlankHandler);
    slIntFunction(IRQ_GAMEPAK, 1, slHalt);
    IO_WRITE16(KEYCNT_SOFT_RESET, &REG_KEYCNT);
    slSoundInitStub();
    slVRAMCacheReset();
    slInitEvent();
    CartridgeResetMarker = 0;
    OamCopyEnabled       = 1;
    OamUsageWork.limit   = OAM_SIZE / 4;
    OamUsageWork.used    = 0;
    SleepDisabled        = 0;
    slSynch(10);
    gmMainRoutineRunStub(GAME_START_TITLE);
}

// Unused: lets ticks pass forever, the events still running each tick.
UNUSED void slIdleForever(void)
{
    volatile INPUT_STATE *input = &PerWork;

    for (;;)
    {
        input->push;
        slSynch(1);
    }
}

#if BATTLE_LABELS_BY_HEADER_LANGUAGE
// Returns the language of this cartridge from the last letter of the game code
// in its header, as an CARTRIDGE_LANGUAGE. Only the German, Spanish, French and
// Italian editions have it.
Sint32 slGetLanguage(void)
{
    Sint32 language;

    switch (CartLanguageCode)
    {
        case 'D': language = CARTRIDGE_LANGUAGE_GERMAN; break;
        case 'F': language = CARTRIDGE_LANGUAGE_FRENCH; break;
        case 'I': language = CARTRIDGE_LANGUAGE_ITALIAN; break;
        case 'S': language = CARTRIDGE_LANGUAGE_SPANISH; break;
        default : language = CARTRIDGE_LANGUAGE_ENGLISH; break;
    }
    return language;
}
#endif

// Unused: five empty exports the system library's stub table reserves; nothing
// calls them.
UNUSED void slDummyReservedNoOperationA(void)
{
}

UNUSED void slDummyReservedNoOperationB(void)
{
}

UNUSED void slDummyReservedNoOperationC(void)
{
}

UNUSED void slDummyReservedNoOperationD(void)
{
}

UNUSED void slDummyReservedNoOperationE(void)
{
}

// An exported stub that ignores its arguments and returns 0.
Sint32 slDummyReturnZero(Sint32 resourceId, const Uint8 *table)
{
    return 0;
}

// Copies the build stamp resource (three words) into BuildStampWork and writes
// the zero word that ends it. Called at power-up, before the window graphics
// load.
void slCopyBuildStamp(void)
{
    slDMAXCopy(slResourceGetTableEntry(RESOURCE_BUILD_STAMP),
               BuildStampWork,
               DMA_COPY_WORDS(3),
               REG_DMA3);
    BuildStampWork[3] = 0;
}

// An exported stub that does nothing with its argument. The title, the staff
// credits, Lucky Dice, Super Lucky Dice and Lucky Wheels call it with a stub
// call resource id.
void slResourceReservedNoOperation(Sint32 unused)
{
}

// Returns the ROM address of resource `index` from the resource directory.
// Called throughout the game before decoding a resource.
void *slResourceGetTableEntry(Sint32 index)
{
    return ResourceDirectoryTable[index];
}

// A Thumb long branch (BL) is two halfwords: the first carries the marker
// THUMB_BL_HIGH and the offset's high eleven bits, from THUMB_BL_HIGH_SHIFT,
// the second the marker THUMB_BL_LOW and the low eleven bits of the halfword
// offset (THUMB_BL_OFFSET_BITS each).
#define THUMB_BL_HIGH        0xf000
#define THUMB_BL_LOW         0xf800
#define THUMB_BL_OFFSET_BITS 0x7ff
#define THUMB_BL_HIGH_SHIFT  12

// Unused: resolves the Thumb long branches (BL pairs) of a block of code whose
// branch offsets are stored from the start of the block. Each pair's offset is
// reduced by the pair's own position in the block, which turns it into the
// pc-relative offset the CPU expects; the pairs are rewritten in place.
// `byteLength` is the code size. Nothing calls it: slOverlayLoad uses the ARM
// function that does the same.
UNUSED void slCodeResolveLongBranches(Uint16 *pair, Sint32 byteLength)
{
    Sint32 entryCount = byteLength >> 1;
    Sint32 i          = 1;

    pair++;
    if (i < entryCount)
    {
        Uint32 lowMarker  = THUMB_BL_LOW;
        Uint32 offsetBits = THUMB_BL_OFFSET_BITS;
        Uint32 highMarker = THUMB_BL_HIGH;

#if !FIX_POINTER_OUTSIDE_OBJECT
        // UB: the walk starts a halfword before the block.
        pair -= 2;
#endif
        // Each halfword from the second on is tried as the second of a pair.
        for (; i < entryCount; i++)
        {
            Uint16 first, second;
            Uint32 secondMarker, firstMarker;

#if FIX_POINTER_OUTSIDE_OBJECT
            second = pair[0];
#else
            second = pair[2];
#endif
            secondMarker = second & lowMarker;

#if !FIX_POINTER_OUTSIDE_OBJECT
            pair++;
#endif
            if (secondMarker == lowMarker)
            {
#if FIX_POINTER_OUTSIDE_OBJECT
                first = pair[-1];
#else
                first = pair[0];
#endif
                firstMarker = first & secondMarker;

                if (firstMarker == highMarker)
                {
                    Uint32 offset =
                        (((first & offsetBits) << THUMB_BL_HIGH_SHIFT)
                         | ((second & offsetBits) * 2))
                        - i * 2;
                    Uint32 newFirst =
                        ((offset >> THUMB_BL_HIGH_SHIFT) & offsetBits)
                        | firstMarker;
                    Uint32 newSecond =
                        ((offset >> 1) & offsetBits) | secondMarker;

#if FIX_POINTER_OUTSIDE_OBJECT
                    pair[-1] = newFirst;
                    pair[0]  = newSecond;
#else
                    pair[0] = newFirst;
                    pair[1] = newSecond;
#endif
                }
            }
#if FIX_POINTER_OUTSIDE_OBJECT
            pair++;
#endif
        }
    }
}

// Decodes the compressed code resource `index` to `dest` and resolves its long
// branches there, with a RAM copy of the ARM function that does what
// slCodeResolveLongBranches does; the copy is allocated and freed again.
void slOverlayLoad(Uint32 index, void *dest)
{
    void   (*patchBranches)(void *, Sint32);
    Sint32 codeSize;

    codeSize = slDecompressTaggedLZ(slResourceGetTableEntry(index), dest);
    RAM_CODE_LOAD(patchBranches,
                  slResourcePatchThumbBranch,
                  slResourcePatchThumbBranchCodeSize);
    patchBranches(dest, codeSize);
    slHeapRelease(patchBranches);
}

// The handler of every interrupt nobody has claimed.
void slIRQIgnore(void)
{
}

// Copies the resident code to IWRAM (4 KB), points the BIOS interrupt vector
// (IrqVector) at its dispatcher, installs the default handler table and enables
// the VBlank, keypad and cartridge-removed interrupts.
void slInstallIWRAMAndIRQs(void)
{
    // Keep interrupts masked while replacing both the dispatcher and its table.
    IO_WRITE16(0, &REG_IME);
    slDMAXCopy(
        IwramResidentRom, RamIwramIrqMain, DMA_COPY_WORDS(1024), REG_DMA3);
    *RamIrqVector = slIWRAMIRQMain;
    slDMAXCopy(
        DefaultIrqHandlers, IrqHandlers, DMA_COPY_WORDS(IRQ_COUNT), REG_DMA3);
    IO_WRITE16(0, &REG_DISPSTAT);
    // Disarmed until slInit arms the soft-reset keys
    IO_WRITE16(KEYCNT_DISARMED, &REG_KEYCNT);
    IO_WRITE16(INTR_FLAG_VBLANK | INTR_FLAG_KEYPAD | INTR_FLAG_GAMEPAK,
               &REG_IE);
    IO_WRITE16(1, &REG_IME);
}

#undef THUMB_BL_HIGH
#undef THUMB_BL_LOW
#undef THUMB_BL_OFFSET_BITS
#undef THUMB_BL_HIGH_SHIFT
