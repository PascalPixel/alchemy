// The interrupt handlers and the tick: slIntFunction, slWaitForVBlankInterrupt,
// slSynch and the sleep.

#include "sl_local.h"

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

// The word a soft reset leaves in CartridgeResetMarker: a date, 4 July 1967,
// its digits packed four bits each.
#define CARTRIDGE_RESET_MARK 0x19670704

// DISPSTAT's low byte: its flags and interrupt enables, without the VCount line
// above them.
#define DISPSTAT_FLAGS       0xff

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

// Waits for the next VBlank; outside the sound test it first runs the music
// ramps and the sound driver's VBlank update, and mixes this VBlank's sound
// when the driver is free.
void slWaitForVBlankInterrupt(void)
{
    Uint32 saved;
    Uint8 *sound;

    if (SoundVBlankStateWork.soundTestActive)
    {
        VBlankDone &= ~1;
        for (;;)
            if (VBlankDone & 1)
                return;
    }
    else
    {
        IRQ_LOCK(saved);
        VBlankDone                     &= ~1;
        SoundVBlankStateWork.lastFrame  = FrameCount;
        SoundVBlankStateWork.updating   = 1;
        sound                           = SoundInfoPointer;
        if (SOUND_INFO_BYTE(sound, transferCountdown) <= 1)
            SoundVBlankStateWork.transferCountdown =
                SOUND_INFO_BYTE(sound, transferPeriod);
        else
            SoundVBlankStateWork.transferCountdown =
                SOUND_INFO_BYTE(sound, transferCountdown) - 1;
        REG_IME = saved;
        slSoundUpdateBGMRampsStub();
        if (SoundDriverEnterVBlankUpdate() == 0)
        {
            void (*render)(Sint32) __attribute__((long_call)) =
                IwramSoundRenderVBlank;

            render(8);
        }
        SoundVBlankStateWork.updating = 0;
        while (!(VBlankDone & 1))
            ;
    }
}

// Durations of the sleep: the first in ticks, the others in frames, since the
// sleep waits on slWaitForVBlankInterrupt alone.
enum
{
    SLEEP_IDLE_TICKS   = 3 * 60 * 60, // three minutes with no key held
    SLEEP_WHITE_FRAMES = 10,          // the white screen shown before the Stop
    SLEEP_WAKE_FRAMES  = 10           // waited after waking, before the screen
};

// The lines REG_VCOUNT counts in VBlank, after the DISPLAY_HEIGHT drawn: it
// runs to DISPLAY_TOTAL_LINES - 1.
#define VBLANK_LINES (DISPLAY_TOTAL_LINES - DISPLAY_HEIGHT)

// Restarts the cartridge: marks CartridgeResetMarker, stops direct sound and
// jumps to the cartridge's start with interrupts off. `entry` is the caller's
// local for the start address.
#define slReset(entry)                                                         \
    {                                                                          \
        CartridgeResetMarker = CARTRIDGE_RESET_MARK;                           \
        slSoundSuspendDirectSoundStub();                                       \
        (entry) = CartStart;                                                   \
        IO_WRITE16(0, &REG_IME);                                               \
        slCartJump(entry);                                                     \
    }

// Ticks the debug CPU-load display holds a peak.
enum
{
    CPU_LOAD_PEAK_TICKS = 30
};

// The game's tick loop: runs `ticks` ticks and returns.
void slSynch(Sint32 ticks)
{
    Uint32 i;
    Uint32 line;
    Sint32 j;
    Sint16 display;
    Sint16 backdrop;
    // The start address, set at each restart.
    Uint32 entry;

    for (i = 0; i < (Uint32)ticks; i++)
    {
        EventsRunning = 1;
        slExecuteEvent(EVENT_PASS_TICK);
        EventsRunning = 0;
        if (OamCopyEnabled)
        {
            slOAMBuildBuffer(
                slHeapSlotAllocate(HEAP_SLOT_TICK_SCRATCH, OAM_SIZE));
        }
        else
        {
            OamUsageWork.used  = 0;
            OamUsageWork.limit = OAM_SIZE / 4;
        }
        TickRenderPending = 1;
        if (CpuLoadDisplayEnabled)
        {
            // CPU load: the line the tick's work ended on, counted from the
            // last VBlank, plus 256 for each VBlank it overran; the peak is
            // held for CPU_LOAD_PEAK_TICKS.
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
        // Idle ticks and the L+R+Select combination request sleep.
        if (SleepDisabled == 0)
        {
            if (IdleSleepEnabled)
            {
                if (PerWork.data)
                    IdleTicks = 0;
                else
                {
                    IdleTicks++;
                    if (IdleTicks > SLEEP_IDLE_TICKS)
                        SleepRequested = 1;
                }
            }
            if (PerWork.data == (KEYS_SHOULDERS | KEY_SELECT))
                SleepRequested = 1;
        }
        // Debug builds: Start+Select pauses the game; while paused, A, B,
        // Select or the D-pad advances one tick and Start resumes.
        if (DebugMode)
        {
            for (;;)
            {
                if (DebugPaused)
                {
                    if (PerWork.repeat & (KEY_A | KEY_B | KEY_SELECT))
                        break;
                    if (PerWork.data & KEYS_DPAD)
                        break;
                    if (PerWork.repeat & KEY_START)
                    {
                        DebugPaused = 0;
                        break;
                    }
                }
                else
                {
                    if (PerWork.data != (KEY_START | KEY_SELECT))
                        break;
                    DebugPaused = 1;
                }
                slWaitForVBlankInterrupt();
                slInputUpdateKeyRepeatAndDirection();
                if (ResetRequested)
                {
                    ResetRequested = 0;
                    slReset(entry);
                }
            }
        }
        LastTickFrames = TickFrames;
        TickFrames     = 0;
        slWaitForVBlankInterrupt();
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
        // Sleep: after a white screen and the keys' release, Stop the CPU until
        // L, R and Select wake it, then restore the screen once they are
        // released. A request above 1 counts down first.
        if (SleepRequested && SleepDisabled == 0)
        {
            display  = REG_DISPCNT;
            backdrop = PLTT_BACKDROP;
            if (SleepRequested == 1)
            {
                IO_WRITE16(0, &REG_DISPCNT);
                IO_WRITE16(RGB_WHITE, &PLTT_BACKDROP);
                for (j = 0; j < SLEEP_WHITE_FRAMES; j++)
                    slWaitForVBlankInterrupt();
                while (PerWork.data)
                    slWaitForVBlankInterrupt();
                SleepActive = 1;
                IO_WRITE16(KEYCNT_SLEEP_WAKE, &REG_KEYCNT);
                BiosSoundBiasOff();
                BiosStop();
                BiosSoundBiasOn();
                IO_WRITE16(KEYCNT_SOFT_RESET, &REG_KEYCNT);
                IO_WRITE16(0, &SleepActive);
                for (j = 0; j < SLEEP_WAKE_FRAMES; j++)
                    slWaitForVBlankInterrupt();
                while (PerWork.data)
                    slWaitForVBlankInterrupt();
                IO_WRITE16((Uint16)display, &REG_DISPCNT);
                IO_WRITE16((Uint16)backdrop, &PLTT_BACKDROP);
                SleepRequested = 0;
                IdleTicks      = 0;
            }
            else
                SleepRequested--;
        }
        if (ResetRequested)
        {
            ResetRequested = 0;
            slReset(entry);
        }
    }
}

#undef CARTRIDGE_RESET_MARK
#undef VBLANK_LINES
#undef DISPSTAT_FLAGS
#undef slReset
