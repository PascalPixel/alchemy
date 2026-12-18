// The interrupt handlers and the tick: slIntFunction, slSynch and the sleep.

#include "sl_local.h"

// The handler of every interrupt nobody has claimed.
void slIRQIgnore(void)
{
}

// Copies the resident code to IWRAM, points the BIOS interrupt vector
// (IrqVector) at its dispatcher, installs the default handler table and enables
// the VBlank and keypad interrupts (and, in the German, French, Spanish and
// Italian editions, the cartridge-removed interrupt, which halts the game).
void slInstallIWRAMAndIRQs(void)
{
    Uint8 *iwram;

    // Keep interrupts masked while replacing both the dispatcher and its table.
    IO_WRITE16(0, &REG_IME);
    iwram = slIWRAMIRQMain;
    // 5,120 bytes of resident code and data.
    slDMAXCopy(IwramResidentRom, iwram, DMA_COPY_WORDS(5120 / 4), REG_DMA3);
    IrqVector = iwram;
    slDMAXCopy(
        DefaultIrqHandlers, IrqHandlers, DMA_COPY_WORDS(IRQ_COUNT), REG_DMA3);
    IO_WRITE16(0, &REG_DISPSTAT);
    // Disarmed until slInit arms the soft-reset keys
    IO_WRITE16(KEYCNT_DISARMED, &REG_KEYCNT);
#if HALT_ON_CARTRIDGE_REMOVED
    IO_WRITE16(INTR_FLAG_VBLANK | INTR_FLAG_KEYPAD | INTR_FLAG_GAMEPAK,
               &REG_IE);
#else
    IO_WRITE16(INTR_FLAG_VBLANK | INTR_FLAG_KEYPAD, &REG_IE);
#endif
    IO_WRITE16(1, &REG_IME);
}

// The word a soft reset leaves in CartridgeResetMarker: a date, 4 July 1967,
// its digits packed four bits each.
#define CARTRIDGE_RESET_MARK 0x19670704

// DISPSTAT's low byte: its flags and interrupt enables, without the VCount line
// above them.
#define DISPSTAT_FLAGS       0xff

// The lines REG_VCOUNT counts in VBlank, after the DISPLAY_HEIGHT drawn: it
// runs to DISPLAY_TOTAL_LINES - 1.
#define VBLANK_LINES         (DISPLAY_TOTAL_LINES - DISPLAY_HEIGHT)

// Restarts the game from the cartridge entry point. The marker word it leaves
// in IWRAM is cleared again by slInit; nothing else reads it.
static __inline__ void slSoftReset(void)
{
    Sint32 (*reset)(void) = (Sint32 (*)(void))CartStart;

    CartridgeResetMarker  = CARTRIDGE_RESET_MARK;
    IO_WRITE16(0, &REG_IME);
    reset();
}

// Halts the CPU (the BIOS Halt) until the VBlank handler has run once.
#define SYNCH_WAIT_VBLANK()                                                    \
    {                                                                          \
        VBlankDone &= ~1;                                                      \
        do                                                                     \
        {                                                                      \
            BiosHalt();                                                        \
        } while (!(VBlankDone & 1));                                           \
    }

// Installs `handler` for interrupt `irq` and enables that interrupt, or with a
// null handler disables it and installs the do-nothing handler.
void slIntFunction(Uint32 irq, Sint32 vcount, INTERRUPT_HANDLER handler)
{
    if (irq <= IRQ_GAMEPAK)
    {
        Uint32 ime;
        Uint32 bit;
        Uint32 ie;

        IRQ_LOCK(ime);
        bit = 1 << irq;
        ie  = REG_IE & ~bit;
        if (handler != 0)
            ie |= bit;
        REG_IE = ie;
        if (irq <= IRQ_VCOUNT)
        {
            // The display interrupts also need their DISPSTAT enable
            Uint32 enable = DISPSTAT_VBLANK_INTR << irq;
            Uint32 keep   = ~enable;
            Uint32 status;

            if (irq == IRQ_VCOUNT)
            {
                enable |= DISPSTAT_VCOUNT_LINE(vcount);
                // The old line goes too.
                keep   &= DISPSTAT_FLAGS;
            }
            status = REG_DISPSTAT & keep;
            if (handler != 0)
                status |= enable;
            REG_DISPSTAT = status;
        }
        if (handler != 0)
            IrqHandlers[irq] = handler;
        else
            IrqHandlers[irq] = slIRQIgnore;
        IRQ_UNLOCK(ime);
    }
}

// Durations used by the sleep transitions: the first two in ticks, the last two
// in frames, since the sleep waits on SYNCH_WAIT_VBLANK alone.
enum
{
    SLEEP_IDLE_TICKS   = 3 * 60 * 60, // three minutes with no key held
    SLEEP_COMBO_TICKS  = 3 * 60,      // three seconds holding only L and R
    SLEEP_WHITE_FRAMES = 60,          // the white screen shown before the Stop
    SLEEP_WAKE_FRAMES  = 10           // waited after waking, screen restored
};

// Ticks the debug CPU-load display holds a peak.
enum
{
    CPU_LOAD_PEAK_TICKS = 30
};

// The game's tick loop: runs `ticks` ticks and returns.
void slSynch(Sint32 ticks)
{
    Uint8 *sp;
    Uint32 frameIndex;
    Uint8 *base;
    Uint32 line;
    Sint32 delayFrame;
    Sint16 savedDisplayControl;
    Sint16 savedBackdropColor;

    slStackPointerGet(sp);

    // Save the caller's stack and continue at the tick-wait stack top
    base = sp;
    if (base < RamTickWaitStackTop)
    {
        Uint8 *top     = RamTickWaitStackTop;

        SavedStackSize = top - base;
        slDMAXCopy(
            base, SavedStack, DMA_COPY_WORDS(SavedStackSize >> 2), REG_DMA3);
        slStackPointerSet(top);
    }
    for (frameIndex = 0; frameIndex < ticks; frameIndex++)
    {
        // Run the tick pass's events and build this tick's sprites
        EventsRunning = 1;
        slExecuteEvent(EVENT_PASS_TICK);
        EventsRunning = 0;
        slOAMBuildBuffer(slHeapSlotAllocate(HEAP_SLOT_TICK_SCRATCH, 1024));
        TickRenderPending = 1;
        if (CpuLoadDisplayEnabled)
        {
            // CPU load: the scanline the tick's work ended on, counted from the
            // last VBlank, plus 256 for each VBlank it overran; the peak is
            // held for 30 ticks The meter reads the line through a plain
            // pointer, where fdScreenTransitionUpdateScanline reads the
            // volatile register.
            line = *(Uint16 *)&REG_VCOUNT;
            if (line >= DISPLAY_HEIGHT)
                line -= DISPLAY_HEIGHT;
            else
                line += VBLANK_LINES;
            line += (TickFrames - 1) << 8;
            if (CpuLoadTimer == 0)
                CpuLoadPeak = 0;
            else
                CpuLoadTimer--;
            if (CpuLoadPeak < line)
            {
                CpuLoadPeak  = line;
                CpuLoadTimer = CPU_LOAD_PEAK_TICKS;
            }
        }
        // Count idle ticks and the L+R hold that request sleep
        if (SleepDisabled == 0)
        {
            if (IdleSleepEnabled)
            {
                if (PerData)
                    IdleTicks = 0;
                else
                {
                    IdleTicks++;
                    if (IdleTicks > SLEEP_IDLE_TICKS)
                        SleepRequested = 1;
                }
            }
            if (PerData == KEYS_SHOULDERS)
            {
                SleepComboTicks++;
                if (SleepComboTicks >= SLEEP_COMBO_TICKS)
                {
                    SleepComboTicks = 0;
                    SleepRequested  = 1;
                }
            }
            else
            {
                SleepComboTicks = 0;
            }
        }
        // Debug builds: Start+Select pauses the game; while paused, A, B,
        // Select or the D-pad advances one tick and Start resumes
        if (DebugMode)
        {
            for (;;)
            {
                if (DebugPaused)
                {
                    if (PerRepeat & (KEY_A | KEY_B | KEY_SELECT))
                        break;
                    if (PerData & KEYS_DPAD)
                        break;
                    if (PerRepeat & KEY_START)
                    {
                        DebugPaused = 0;
                        break;
                    }
                }
                else
                {
                    if (PerData != (KEY_START | KEY_SELECT))
                        break;
                    DebugPaused = 1;
                }
                SYNCH_WAIT_VBLANK();
                slInputUpdateKeyRepeatAndDirection();
                if (ResetRequested)
                {
                    ResetRequested = 0;
                    slSoftReset();
                }
            }
        }
        // Wait for VBlank, then start the next tick
        LastTickFrames = TickFrames;
        TickFrames     = 0;
        SYNCH_WAIT_VBLANK();
        slHeapSlotRelease(HEAP_SLOT_TICK_SCRATCH);
        slOAMResetTick();
        TickCount++;
        PlayTimeTicks++;
        slInputUpdateKeyRepeatAndDirection();
        if (SerialExchangeActive)
        {
            slSerialPollStatus();
            if (SerialStateWork.mode)
                SerialStateWork.transferEnabled = 1;
        }
        // Sleep: after a second of white screen, Stop the CPU until L and R
        // wake it, then restore the screen. A request above 1 counts down
        // first.
        if (SleepRequested && SleepDisabled == 0)
        {
            savedDisplayControl = REG_DISPCNT;
            savedBackdropColor  = PLTT_BACKDROP;
            if (SleepRequested == 1)
            {
                IO_WRITE16(0, &REG_DISPCNT);
                IO_WRITE16(RGB_WHITE, &PLTT_BACKDROP);
                for (delayFrame = 0; delayFrame < SLEEP_WHITE_FRAMES;
                     delayFrame++)
                {
                    SYNCH_WAIT_VBLANK();
                }
                SleepActive = 1;
                IO_WRITE16(KEYCNT_SHOULDERS_WAKE, &REG_KEYCNT);
                BiosSoundBiasOff();
                BiosStop();
                BiosSoundBiasOn();
                IO_WRITE16(KEYCNT_SOFT_RESET, &REG_KEYCNT);
                SleepActive = 0;
                IO_WRITE16((Uint16)savedDisplayControl, &REG_DISPCNT);
                IO_WRITE16((Uint16)savedBackdropColor, &PLTT_BACKDROP);
                for (delayFrame = 0; delayFrame < SLEEP_WAKE_FRAMES;
                     delayFrame++)
                {
                    SYNCH_WAIT_VBLANK();
                }
                SleepRequested = 0;
                IdleTicks      = 0;
            }
            else
            {
                SleepRequested--;
            }
        }
        if (ResetRequested)
        {
            ResetRequested = 0;
            slSoftReset();
        }
    }
    // Put the caller's stack back
    {
        Uint32 *size = &SavedStackSize;

        if (*size != 0)
        {
            // FAKEMATCH(dead): updates of base that cancel out, under a test of
            // * base against size, keep the old base live up to the read.
            // * Giving slStackPointerGet "+r" and "memory" matches insns 0-427
            // * without both dead blocks (d=32, op=2, -2), confirming they
            // * replace a barrier on mov %0, sp (disallowed).
            if (base != (Uint8 *)size)
            {
                base++;
                base--;
            }
            slStackPointerGet(base);
            // FAKEMATCH(dead): updates of size by the new base that cancel out,
            // * before the size is read again and the copy's size by name.
            size += (Uint32)base;
            size -= (Uint32)base;
            base -= *size;
            sp    = base;
            slStackPointerSet(sp);
            slDMAXCopy(SavedStack,
                       base,
                       DMA_COPY_WORDS(SavedStackSize >> 2),
                       REG_DMA3);
            while (DMA3->control & DMA_BUSY)
                ;
            SavedStackSize = 0;
        }
    }
}

#undef SYNCH_WAIT_VBLANK
#undef CARTRIDGE_RESET_MARK
#undef DISPSTAT_FLAGS
#undef VBLANK_LINES
