// Power-up, the cartridge's language, the stub table's empty exports, the build
// stamp and the resource table.

#include "sl_local.h"
#include "field/engine_stubs.h"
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
