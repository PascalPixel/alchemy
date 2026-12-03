// Key repeat: the held keys' repeats and their one D-pad direction, once a
// tick. Part of system.c.

// Ticks a key is held before it first repeats, and between later repeats.
#define INPUT_KEY_REPEAT_FIRST 19
#define INPUT_KEY_REPEAT_NEXT  6

// Every bit of a key word, as KEYINPUT's 16 bits.
#define KEY_WORD_BITS          0xffff

// Restarts the key repeat delay, so held keys wait the full delay again.
void slInputResetKeyRepeat(void)
{
    PerWork.repeatTimer = INPUT_KEY_REPEAT_FIRST;
}

// Turns the keys the VBlank handler read into repeats, once a tick after
// VBlank. When the repeat timer has run out, the held keys repeat into
// PerWork.repeat. PerWork.direction is the same keys with at most one D-pad
// direction: of several held directions it keeps the one added last
// (prevDirection remembers it), and with all four it keeps none. Last, the keys
// newly held since the previous tick go to pressed, and prevData takes held.
void slInputUpdateKeyRepeatAndDirection(void)
{
    Uint32 held;
    Uint32 keys;
    Uint32 axis = 0;
    Uint32 directionCount;
    Uint32 mask;
    Sint32 delay;

    held  = PerWork.data;
    delay = PerWork.repeatTimer;
    if (delay <= 0)
    {
        keys           = held;
        PerWork.repeat = held;
        if (delay == 0)
            PerWork.repeatTimer = INPUT_KEY_REPEAT_NEXT;
        else
            PerWork.repeatTimer = INPUT_KEY_REPEAT_FIRST;
    }
    else
    {
        keys           = 0;
        PerWork.repeat = 0;
    }

    if (keys != 0)
    {
        // Count the D-pad directions in the repeat
        directionCount = 0;
        if (keys & KEY_UP)
            directionCount = 1;
        if (keys & KEY_DOWN)
            directionCount++;
        if (keys & KEY_LEFT)
            directionCount++;
        if (keys & KEY_RIGHT)
            directionCount++;

        PerWork.direction = keys;
        switch (directionCount)
        {
            default:
                PerWork.prevDirection  = KEYS_HORIZONTAL;
                mask                   = KEY_WORD_BITS & ~KEYS_DPAD;
                PerWork.direction     &= mask;
                break;
            case 0: PerWork.prevDirection = KEYS_HORIZONTAL; break;
            case 1: PerWork.prevDirection = keys & KEYS_DPAD; break;
            case 2:
                if ((PerWork.prevDirection & PerWork.direction) == 0)
                    PerWork.prevDirection = KEYS_HORIZONTAL;
                PerWork.direction &= PerWork.prevDirection ^ KEY_WORD_BITS;
                break;
            case 3:
                if (PerWork.prevDirection & KEYS_HORIZONTAL)
                    axis = KEYS_HORIZONTAL;
                if (PerWork.prevDirection & KEYS_VERTICAL)
                    axis = KEYS_VERTICAL;
                mask                   = KEY_WORD_BITS ^ axis;
                PerWork.prevDirection  = keys & mask;
                PerWork.direction     &= mask;
                break;
        }
    }
    else
    {
        PerWork.direction = keys;
    }

    PerWork.push = held & ~PerWork.prevData;
    IO_WRITE16(held, &PerWork.prevData);
}

#undef INPUT_KEY_REPEAT_NEXT
