// The VBlank handler, the reverb loader (only its range check is left), two
// unused empty functions and the keypad interrupt. Part of system.c.

// The VBlank interrupt handler, installed by slInit.
void slVBlankHandler(void)
{
    Uint32 keys;
    Uint32 frameCount;
    void   (*hook)(void);

    // The display writes come first, while the blank lasts: OAM can be written
    // only in a blank, and a palette or scroll changed while lines are drawn
    // shows half changed.
    DMA0_STOP();
    if (SerialExchangeActive != 0)
    {
        LinkStatusWork = slSerialExchangePayloads((void *)&SerialTransfer,
                                                  SerialPeerPayloads);
        slSerialStepBlockTransfer();
    }
    SoundDriverVSyncRefresh();
    if (ScreenFadeFrames != 0)
        slScreenFadeUpdate();
    if (TickRenderPending != 0)
    {
        TickRenderPending = 0;
        if (OamUsageWork.used != 0)
            slDMAXCopy(RamHeapSlots->frameScratch,
                       OAM,
                       DMA_COPY_WORDS(0) + OamUsageWork.used,
                       REG_DMA3);
        slCopyWords(REG_BG0HOFS, BgScrollWork, 4);
        slIOWriteQueueFlushPending();
    }
    // The hook runs once: it is cleared before it is called.
    hook = UserFunction;
    if (hook != 0)
    {
        UserFunction = 0;
        hook();
    }
    slRunPassBeforeTickEvents(EVENT_PASS_VBLANK);

    // Read the keypad (its bits are 0 while pressed).
    keys = REG_KEYINPUT ^ KEYS_MASK;
    {
        // volatile: the code this interrupt broke into reads the same state.
        volatile INPUT_STATE *input    = &PerWork;
        Uint32                pressed  = keys & ~input->data;

        input->push                    = pressed;
        input->pendingPush            |= pressed;
        input->data                    = keys;
        if (keys == 0)
        {
            input->repeatTimer = INPUT_KEY_REPEAT_FIRST;
            input->repeat      = keys;
        }
        else if (input->data & (input->prevVblankData ^ KEY_WORD_BITS))
        {
            input->repeatTimer = -1;
            input->repeat      = keys;
        }
        else if (input->repeatTimer > 0)
        {
            input->repeatTimer--;
        }
    }
    {
        // volatile: the tick loop waits on the count this interrupt advances.
        volatile Uint32                  *count;
        volatile struct SoundVBlankState *sound;

        count                                              = &FrameCount;
        ((volatile INPUT_STATE *)&PerWork)->prevVblankData = keys;
        sound      = &SoundVBlankStateWork;
        frameCount = *count;
        if (sound->lastFrame != (Uint8)frameCount && sound->updating == 0)
        {
            sound->transferCountdown =
                SOUND_INFO_BYTE(SoundInfoPointer, transferCountdown);
            slSoundUpdateBGMRampsStub();
            if (SoundDriverEnterVBlankUpdate() == 0)
            {
                void (*render)(Sint32) = IwramSoundRenderVBlank;

                render(8);
            }
            sound->lastFrame = frameCount;
        }
        *count = frameCount + 1;
    }
    IO_WRITE32(TickFrames + 1, &TickFrames);
    VBlankDone = 1;
}

#define SOUND_REVERB_CODE_COUNT 5 // the codes of enum SoundReverbCode

// Where The Broken Seal copies the mixer code for reverb code `code` (enum
// SoundReverbCode) into IWRAM, The Lost Age keeps only the range check and
// returns 0, so its callers (the battle engine, the lobby, the sound test and
// the debug menu) change nothing.
Sint32 slSoundLoadReverbCode(Sint32 code)
{
    if ((Uint32)code > SOUND_REVERB_CODE_COUNT - 1)
        code = 0;
    return 0;
}

// Empty: nothing calls it or its neighbour.
UNUSED void slSoundReservedNoOperationA(void)
{
}

// Empty, as slSoundReservedNoOperationA.
UNUSED void slSoundReservedNoOperationB(void)
{
}

// The keypad interrupt, from the handler table: A+B+Select+Start was pressed,
// so it sets ResetRequested for the tick loop and disarms the interrupt.
void slInputHandleKeyInterrupt(void)
{
    if (SleepActive == 0)
    {
        IO_WRITE16(KEYCNT_DISARMED, &REG_KEYCNT);
        ResetRequested = 1;
    }
}

#undef KEY_WORD_BITS
#undef INPUT_KEY_REPEAT_FIRST
#undef SOUND_REVERB_CODE_COUNT
