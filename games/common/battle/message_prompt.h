#ifndef ALCHEMY_BATTLE_MESSAGE_PROMPT_H
#define ALCHEMY_BATTLE_MESSAGE_PROMPT_H

// Outside the windows, show sprites and hide BG2.
#define BATTLE_PROMPT_LAYERS()                                                 \
    {                                                                          \
        slIOWriteQueueClearBits16((Uint32)&REG_WINOUT, WINOUT_WIN01_BG2);      \
        slIOWriteQueueSetBits16((Uint32)&REG_WINOUT, WINOUT_WIN01_OBJ);        \
        IO_WRITE16(BLEND_ALPHA(BLEND_WEIGHT_MAX, 0), &REG_BLDALPHA);           \
    }

// The arrow accepts B immediately and other held keys after 16 ticks.
// The hand only accepts a fresh press. Both reuse one tile slot until
// the player advances.
#define BATTLE_PROMPT_ARROW 1
#define BATTLE_PROMPT_HAND  0

#define BATTLE_WAIT_PROMPT(sprite, arrow, draw, held, pressed)                 \
    do                                                                         \
    {                                                                          \
        MENU_SPR *prompt_ = (sprite);                                          \
        Sint32    slot_;                                                       \
        Sint32    frame_;                                                      \
        slot_ = slVRAMCacheAllocateEntry((arrow) ? ADVANCE_ARROW_PICTURE_BYTES \
                                                 : 16 * 16 / 2);               \
        for (frame_ = 0;; frame_ += (arrow) ? 1 : 0)                           \
        {                                                                      \
            draw(prompt_, slot_);                                              \
            slOAMAddSpriteAtDepth(prompt_, OAM_DEPTH_WINDOW);                  \
            if (((arrow) && ((held) & KEY_B)) || ((pressed) & KEY_ADVANCE)     \
                || ((arrow) && frame_ > 15 && ((held) & KEY_ADVANCE)))         \
                break;                                                         \
            slSynch(1);                                                        \
        }                                                                      \
        if (arrow)                                                             \
            slSoundPlayStub(SE_MENU_CURSOR_MOVE);                              \
        slVRAMCacheFreeEntry(slot_);                                           \
        slSynch(1);                                                            \
    } while (0)

#endif
