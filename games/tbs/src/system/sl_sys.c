// Power-up, the cartridge's language, the stub table's empty exports, the build
// stamp and the resource table.

#include "sl_local.h"

// Powers the game up: stops any HBlank DMA left running, sets the cartridge
// wait states, clears IWRAM, installs the interrupt handlers and the resident
// IWRAM code, loads the window graphics and the sound driver, then enters
// gmMainRoutineRun and never returns.
void slInit(void)
{
    DMA0_STOP();
    IO_WRITE16(WAITCNT_GAME, &REG_WAITCNT);
    // Clear IWRAM up to the heap's end (the stacks above it are in use), then
    // install the resident IWRAM code before any service can use its state
    // blocks
    DMA_FILL32(0, (void *)IWRAM_START, 30 * 1024);
    slHeapInit();
    slInstallIWRAMAndIRQs();
    // UB: count and its padding are cleared as one word.
#if FIX_TYPE_PUNNING
    IoWriteQueueWork.count = 0;
    IoWriteQueueWork.pad   = 0;
#else
    *(Uint32 *)&IoWriteQueueWork.count = 0;
#endif
    DebugTextEnabled      = 0;
    DebugMode             = 0;
    CpuLoadDisplayEnabled = 0;
    slCopyBuildStamp();
    slWindowLoadGraphics();
    slPrintClear();
    REG_DISPCNT = DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON;
    slIntFunction(IRQ_VBLANK, 1, (void (*)(void))slVBlankHandler);
#if HALT_ON_CARTRIDGE_REMOVED
    slIntFunction(IRQ_GAMEPAK, 1, slHalt);
#endif
    IO_WRITE16(KEYCNT_SOFT_RESET, &REG_KEYCNT);
    // Start audio and tick services only after the interrupt handlers are
    // ready.
    slSoundInitStub();
    slVRAMCacheReset();
    slInitEvent();
    CartridgeResetMarker = 0;
    OamCopyEnabled       = 1;
    SleepDisabled        = 0;
    slSynch(10);
    gmMainRoutineRunStub(GAME_START_TITLE);
}

// Unused: waits out ticks forever; the tick loop still runs the events.
UNUSED void slIdleForever(void)
{
    for (;;)
    {
        (void)PerPush;
        slSynch(1);
    }
}

#if BATTLE_LABELS_BY_HEADER_LANGUAGE

// Returns the language of this cartridge from the header's game code letter, an
// CARTRIDGE_LANGUAGE. Only the Spanish and Italian editions have it.
Sint32 slGetLanguage(void)
{
    Sint32 language;

    switch (RomLanguageCode)
    {
        case 'D': language = CARTRIDGE_LANGUAGE_GERMAN; break;
        case 'F': language = CARTRIDGE_LANGUAGE_FRENCH; break;
        case 'S': language = CARTRIDGE_LANGUAGE_SPANISH; break;
        case 'I': language = CARTRIDGE_LANGUAGE_ITALIAN; break;
        default : language = CARTRIDGE_LANGUAGE_ENGLISH; break;
    }
    return language;
}
#endif

// Unused: five empty exports of the system library's stub table, which nothing
// calls.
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

// An exported stub that ignores its arguments and reports 0.
Sint32 slDummyReturnZero(Sint32 resourceId, const Uint8 *table)
{
    return 0;
}

// The build stamp's twelve digit characters copied to IWRAM, and a zero word
// after them that ends the string.
typedef struct BUILD_STAMP_COPY
{
    Uint32 digits[3];
    Uint32 terminator;
} BUILD_STAMP_COPY;

// Copies the build stamp resource (twelve digits) into BuildStampWork in high
// IWRAM and writes the zero word that ends it.
void slCopyBuildStamp(void)
{
    const void       *stamp;
    BUILD_STAMP_COPY *copy;

    stamp = slResourceGetTableEntry((Uint32)RESOURCE_BUILD_STAMP);
    copy  = (BUILD_STAMP_COPY *)BuildStampWork;
    slDMAXCopy(stamp, copy, DMA_COPY_WORDS(3), REG_DMA3);
    copy->terminator = 0;
}

// An exported stub that does nothing with its argument. The Title, Lucky Dice
// and Lucky Wheels (fdLuckyWheelsRun) call it with a stub call resource id.
void slResourceReservedNoOperation(Sint32 unused)
{
}

// Returns the ROM address of resource `index` from the resource directory.
void *slResourceGetTableEntry(Sint32 index)
{
    return ResourceDirectoryTable[index];
}
