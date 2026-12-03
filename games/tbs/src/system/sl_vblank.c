// The VBlank handler, the reverb loader, two unused empty functions and the
// keypad interrupt. Part of system.c.

#define SOUND_REVERB_CODE_COUNT 5   // reverb codes in IwramSoundReverbCodes
#define SOUND_REVERB_CODE_SIZE  152 // bytes in each reverb code

// The VBlank interrupt handler, installed by slInit.
void slVBlankHandler(void)
{
    Uint32 keys;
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
    slSoundUpdateBGMRampsStub();
    slScreenFadeUpdate();
    if (TickRenderPending != 0)
    {
        if (OamCopyEnabled != 0)
            slDMAXCopy(((HEAP_STATE *)HeapSlots)->slots[HEAP_SLOT_TICK_SCRATCH],
                       OAM,
                       DMA_COPY_WORDS(OAM_SIZE / 4),
                       REG_DMA3);
        slDMAXCopy(BgScrollWork, REG_BG0HOFS, DMA_COPY_WORDS(4), REG_DMA3);
        slIOWriteQueueFlushPending();
        TickRenderPending = 0;
    }
    // The hook runs once: it is cleared before it is called
    hook = UserFunction;
    if (hook != 0)
    {
        UserFunction = 0;
        hook();
    }
    slExecuteEvent(EVENT_PASS_VBLANK);

    // Read the keypad (its bits are 0 while pressed).
    keys = REG_KEYINPUT ^ KEYS_MASK;
    {
        Uint32 pressed  = keys & ~PerData;

        PerPush         = pressed;
        PerPushLatch   |= pressed;
    }
    PerData = keys;
    if (keys == 0)
    {
        PerRepeatTimer = INPUT_KEY_REPEAT_FIRST;
        PerRepeat      = keys;
    }
    else if (PerData & (PerDataAtVBlank ^ KEY_WORD_BITS))
    {
        PerRepeatTimer = -1;
        PerRepeat      = keys;
    }
    else if (PerRepeatTimer > 0)
    {
        PerRepeatTimer--;
    }
    PerDataAtVBlank = keys;
    FrameCount++;
    TickFrames++;
    VBlankDone = 1;
    MixerEnter();
}

// Copies the mixer code for reverb code `code` (enum SoundReverbCode; anything
// else loads SOUND_REVERB_MONO) from ROM into IwramSoundReverbCode.
Sint32 slSoundLoadReverbCode(Sint32 code)
{
    Sint32 index;

    index = code;
    if (code < 0 || code >= SOUND_REVERB_CODE_COUNT)
    {
        index = 0;
    }
    slDMAXCopy(IwramSoundReverbCodes + index * SOUND_REVERB_CODE_SIZE,
               IwramSoundReverbCode,
               DMA_COPY_WORDS(SOUND_REVERB_CODE_SIZE / 4),
               REG_DMA3);
    return 0;
}

// Unused: two empty functions after the reverb loader, which nothing calls.
UNUSED void slSoundReservedNoOperationA(void)
{
}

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
#undef SOUND_REVERB_CODE_SIZE
