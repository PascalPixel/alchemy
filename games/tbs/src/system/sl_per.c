// Key repeat: the held keys' repeats and their one D-pad direction, once a
// tick. Part of system.c.

// Every bit of a key word, as KEYINPUT's 16 bits.
#define KEY_WORD_BITS          0xffff

// Ticks a key is held before it first repeats, and between later repeats.
#define INPUT_KEY_REPEAT_FIRST 19
#define INPUT_KEY_REPEAT_NEXT  6

// Restarts the key repeat delay, so held keys wait the full delay again.
void slInputResetKeyRepeat(void)
{
    PerRepeatTimer = INPUT_KEY_REPEAT_FIRST;
}

// Works out this tick's repeating and newly pressed keys, once a tick after
// VBlank (slSynch()). Held keys repeat after INPUT_KEY_REPEAT_FIRST ticks, then
// every INPUT_KEY_REPEAT_NEXT; PerRepeatDirected is that repeat with at most
// one D-pad direction, the newer of two held and none of four.
void slInputUpdateKeyRepeatAndDirection(void)
{
    Sint32 delay = PerRepeatTimer;
    Uint32 keys;
    Uint32 axis = 0;
    Uint32 directionCount;
    Uint32 mask;

    if (delay <= 0)
    {
        PerRepeat = PerData;
        keys      = PerRepeat;
        if (delay == 0)
            PerRepeatTimer = INPUT_KEY_REPEAT_NEXT;
        else
            PerRepeatTimer = INPUT_KEY_REPEAT_FIRST;
    }
    else
    {
        PerRepeat = 0;
        keys      = PerRepeat;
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

        PerRepeatDirected = keys;
        switch (directionCount)
        {
            default:
                PerDirection       = KEYS_HORIZONTAL;
                mask               = KEY_WORD_BITS & ~KEYS_DPAD;
                PerRepeatDirected &= mask;
                break;
            case 0: PerDirection = KEYS_HORIZONTAL; break;
            case 1: PerDirection = keys & KEYS_DPAD; break;
            case 2:
                if ((PerDirection & PerRepeatDirected) == 0)
                    PerDirection = KEYS_HORIZONTAL;
                PerRepeatDirected &= PerDirection ^ KEY_WORD_BITS;
                break;
            case 3:
                if (PerDirection & KEYS_HORIZONTAL)
                    axis = KEYS_HORIZONTAL;
                if (PerDirection & KEYS_VERTICAL)
                    axis = KEYS_VERTICAL;
                mask               = KEY_WORD_BITS ^ axis;
                PerDirection       = keys & mask;
                PerRepeatDirected &= mask;
                break;
        }
    }
    else
    {
        PerRepeatDirected = keys;
    }

    PerPush     = (PerData ^ PerDataLast) & PerData;
    PerDataLast = PerData;
}

#undef INPUT_KEY_REPEAT_NEXT
