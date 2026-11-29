// The canvas blitter builder: loading and building ARM blitters from blitter_template.s and
// blitter_fragments.s. Part of battle_effect.c.

// btEffectBuildBlitter(slot, 7, 7, flags, mode) for a 128 by 128 canvas, with the flags and the
// mode packed into one word: mode << 4 | flags.
Sint32 btEffectLoadBlitter(Sint32 slot, Sint32 modeAndFlags)
{
    return btEffectBuildBlitter(slot, 7, 7, modeAndFlags & 0xf, (Uint32)modeAndFlags >> 4);
}

// btEffectBuildBlitter walks The Lost Age's blitter template once and writes the blitter's ARM code
// into a heap slot: a list of steps with short copies as block moves and longer ones by DMA, its
// runs those of BLITTER_ADDITIVE, BLITTER_MAX, BLITTER_TRANSPARENT or a plain copy, and the second
// run copied from the first by its measured length.

// Copies two words from source to destination with one block load and store.
static __inline__ void CopyWords2(const void *src, void *dest)
{
    ASM_REGISTER(const void *from, "r0") = src;
    ASM_REGISTER(void *to, "r1")         = dest;
    ASM_COPY_WORDS_2(from, to);
}

// Copies three words from source to destination with one block load and store.
static __inline__ void CopyWords3(const void *src, void *dest)
{
    ASM_REGISTER(const void *from, "r0") = src;
    ASM_REGISTER(void *to, "r1")         = dest;
    ASM_COPY_WORDS_3(from, to);
}

// Copies four words from source to destination with one block load and store.
static __inline__ void CopyWords4(const void *src, void *dest)
{
    ASM_REGISTER(const void *from, "r0") = src;
    ASM_REGISTER(void *to, "r1")         = dest;
    ASM_COPY_WORDS_4(from, to);
}

// The most bytes a built blitter takes.
#define BLITTER_BYTES              436
// The run fragments' lengths in words: eight pixels copied, eight copied where not 0, and four kept
// where brighter or added, each laid twice.
#define COPY8_WORDS                16
#define TRANSPARENT8_WORDS         25
#define MAX4_WORDS                 16
#define COLOR_WORDS                14

// An ARM branch's 24-bit word offset from `site` to `target`.
#define BRANCH_FIELD(site, target) ((((Uint32)(target) - (Uint32)(site) - 8) >> 2) & 0xffffff)

// Writing a blitter at dest: a word; words copied from a fragment, by CPU or DMA, once or twice; a
// branch to target; or the branch at site aimed here.
#define PUT(word)                                                                                  \
    do                                                                                             \
    {                                                                                              \
        *dest++ = (word);                                                                          \
    } while (0)
#define COPY_FROM(from, n)                                                                         \
    CopyWords##n(from, dest);                                                                      \
    dest += (n)
#define COPY(n)                                                                                    \
    do                                                                                             \
    {                                                                                              \
        COPY_FROM(src, n);                                                                         \
        src += (n);                                                                                \
    } while (0)
#define COPY_LONG(n)                                                                               \
    do                                                                                             \
    {                                                                                              \
        syDMAXCopy(src, dest, control | (n), REG_DMA3);                                            \
        dest += (n);                                                                               \
        src  += (n);                                                                               \
    } while (0)
#define COPY_DMA(from, n)                                                                          \
    syDMAXCopy(from, dest, DMA_COPY_WORDS(n), REG_DMA3);                                           \
    dest += (n)
#define COPY_TWICE(from, n)                                                                        \
    {                                                                                              \
        const Uint32 *part    = (from);                                                            \
        Uint32        control = DMA_COPY_WORDS(n);                                                 \
        syDMAXCopy(part, dest, control, REG_DMA3);                                                 \
        dest += (n);                                                                               \
        syDMAXCopy(part, dest, control, REG_DMA3);                                                 \
        dest += (n);                                                                               \
    }
#define PUT_BRANCH(target)                                                                         \
    *dest = *src++ + BRANCH_FIELD(dest, target);                                                   \
    dest++
#define PATCH(site)                                                                                \
    do                                                                                             \
    {                                                                                              \
        *(site) |= BRANCH_FIELD(site, dest);                                                       \
    } while (0)

// Writes a drawing function for the canvas into heap slot `slot`, built from the template
// BlitterTemplate for one clip, mirroring and blend mode.
Sint32
btEffectBuildBlitter(Sint32 slot, Sint32 widthShift, Sint32 heightShift, Sint32 flags, Uint32 mode)
{
    const Uint32 *src;
    Uint32       *dest;
    Uint32       *noRows;
    Uint32       *noColumns;
    Uint32       *row;
    Uint32       *skip;
    Uint32       *run;
    Sint32        runSize;
    Uint32       *runCopy;
    Uint32        control;
    // LEFTOVER(frame): an unused local the ROM's frame reserves and never
    // * touches.
    Uint32        frame[34];

    src  = BlitterTemplate;
    // FAKEMATCH(signature): dest, a Uint32 *, holds the blitter's size before
    // * it holds the allocation.
    dest = (Uint32 *)BLITTER_BYTES;
    dest = syHeapSlotAllocate(slot, (Sint32)dest);

    // Block 1, the entry code.
    COPY(4);
    if (mode == BLITTER_ADDITIVE)
    {
        COPY_FROM(BattleEffectMask, 3);
    }

    if ((flags & COMPOSITE_FLIP) == COMPOSITE_FLIP_X)
    {
        COPY_FROM(src, 3);
    }
    src += 3;
    if ((flags & COMPOSITE_FLIP) == COMPOSITE_FLIP_Y)
    {
        COPY_FROM(src, 4);
    }
    src += 4;
    if ((flags & COMPOSITE_FLIP) == COMPOSITE_FLIP)
    {
        COPY_FROM(src, 3);
    }
    src += 3;
    if ((flags & COMPOSITE_FLIP) == 0)
    {
        PUT(src[0]);
    }
    src += 1;

    // Block 2, the vertical clip: the height enters the last two words.
    if ((flags & COMPOSITE_CLIP_Y) != 0)
    {
        COPY(2);
        if ((flags & COMPOSITE_FLIP_Y) != 0)
        {
            PUT(src[0]);
        }
        else
        {
            PUT(src[1]);
        }
        src += 2;
        COPY(2);
        PUT(src[0] + (1 << heightShift));
        PUT(src[1] + (1 << heightShift));
        src -= 6;
    }
    src += 8;

    // Block 3, the columns: the empty-rows skip, the width mask or the twelve clip words, the
    // empty-columns skip, then the rest of the set-up.
    PUT(*src++);
    noRows = dest;
    PUT(*src++);

    if ((flags & COMPOSITE_CLIP_X) == 0)
    {
        PUT(src[0] + (1 << widthShift) - 1);
    }
    src += 1;
    if ((flags & COMPOSITE_CLIP_X) != 0)
    {
        PUT(src[0]);
        PUT(src[1]);
        if ((flags & COMPOSITE_FLIP_X) != 0)
        {
            PUT(src[2]);
            PUT(src[3]);
        }
        else
        {
            PUT(src[4]);
            PUT(src[5]);
        }
        PUT(src[6]);
        PUT(src[7]);
        PUT(src[8] + BlitterImmediatePowers[widthShift]);
        if ((flags & COMPOSITE_FLIP_X) != 0)
        {
            PUT(src[9]);
        }
        else
        {
            PUT(src[10]);
        }
        PUT(src[11] + BlitterImmediatePowers[widthShift]);
    }
    src += 12;

    PUT(*src++);
    noColumns = dest;
    PUT(*src++);

    control = DMA_COPY_WORDS(0);
    COPY_LONG(6);

    PUT(*src++);
    if ((flags & COMPOSITE_CLIP_X) == 0)
    {
        PUT(src[0]);
    }
    src += 1;

    COPY_LONG(5);

    // Block 4, the row loop: its head, the leading partial run, the full-cell loop, the trailing
    // partial run and the step back to the head.
    row = dest;
    PUT(src[0]);
    PUT(src[1] + (1 << (heightShift - 3)) - 1);
    PUT(src[2] + ((widthShift - 3) << 7));
    PUT(src[3]);
    src += 4;

    if ((flags & COMPOSITE_CLIP_X) == 0)
    {
        PUT(src[0]);
    }
    src  += 1;

    skip  = dest + 1;
    COPY(2);
    if ((flags & COMPOSITE_FLIP_X) != 0)
    {
        PUT(src[0]);
    }
    else
    {
        PUT(src[1]);
    }
    src     += 2;

    run      = dest;
    runCopy  = dest;
    switch (mode)
    {
        default:
        {
            const Uint32 *part;

            if ((flags & COMPOSITE_FLIP_X) != 0)
            {
                part = BattleEffectCopyReverse;
            }
            else
            {
                part = BattleEffectCopyForward;
            }
            COPY_FROM(part, 2);
            break;
        }
        case BLITTER_TRANSPARENT:
        {
            const Uint32 *part;

            if ((flags & COMPOSITE_FLIP_X) != 0)
            {
                part = BattleEffectTransparentReverse;
            }
            else
            {
                part = BattleEffectTransparentForward;
            }
            COPY_FROM(part, 4);
            break;
        }
        case BLITTER_MAX:
        {
            const Uint32 *part;

            if ((flags & COMPOSITE_FLIP_X) != 0)
            {
                part = BattleEffectMaxReverse;
            }
            else
            {
                part = BattleEffectMaxForward;
            }
            COPY_FROM(part, 4);
            break;
        }
        case BLITTER_ADDITIVE:
            if ((flags & COMPOSITE_FLIP_X) != 0)
            {
                COPY_DMA(BattleEffectAdditiveReverse, 6);
            }
            else
            {
                COPY_DMA(BattleEffectAdditiveForward, 6);
            }
            break;
    }

    PUT(*src++);
    PUT_BRANCH(run);
    runSize = (Uint8 *)dest - (Uint8 *)runCopy;
    PUT(*src++);
    if ((flags & COMPOSITE_CLIP_X) == 0)
    {
        PUT(src[0]);
        PUT(src[1]);
    }
    src += 2;
    PATCH(skip);

    skip = dest + 1;
    COPY(2);

    run = dest;
    switch (mode)
    {
        default:
            if ((flags & COMPOSITE_FLIP_X) != 0)
            {
                COPY_DMA(BattleEffectCopy8Reverse, COPY8_WORDS);
            }
            else
            {
                COPY_DMA(BattleEffectCopy8Forward, COPY8_WORDS);
            }
            break;
        case BLITTER_TRANSPARENT:
            if ((flags & COMPOSITE_FLIP_X) != 0)
            {
                COPY_DMA(BattleEffectTransparent8Reverse, TRANSPARENT8_WORDS);
            }
            else
            {
                COPY_DMA(BattleEffectTransparent8Forward, TRANSPARENT8_WORDS);
            }
            break;
        case BLITTER_MAX:
            if ((flags & COMPOSITE_FLIP_X) != 0)
            {
                COPY_TWICE(BattleEffectMax4Reverse, MAX4_WORDS);
            }
            else
            {
                COPY_TWICE(BattleEffectMax4Forward, MAX4_WORDS);
            }
            break;
        case BLITTER_ADDITIVE:
            if ((flags & COMPOSITE_FLIP_X) != 0)
            {
                COPY_TWICE(BattleEffectColorReverse, COLOR_WORDS);
            }
            else
            {
                COPY_TWICE(BattleEffectColorForward, COLOR_WORDS);
            }
            break;
    }

    PUT(*src++);
    if ((flags & COMPOSITE_CLIP_X) == 0)
    {
        PUT(src[0]);
        PUT(src[1]);
    }
    src += 2;

    PUT(*src++);
    PUT_BRANCH(run);
    PATCH(skip);

    PUT(*src++);
    skip = dest;
    PUT(*src++);
    if ((flags & COMPOSITE_FLIP_X) != 0)
    {
        PUT(src[0]);
        src += 2;
    }
    else
    {
        PUT(src[1]);
        src += 2;
    }
    {
        Sint32 count = (Uint32)runSize / 4 * 4;

        // FAKEMATCH(dead): the division by 4 rounded towards zero by hand,
        // * under a test never true of a count of bytes.
        if (count < 0)
            count += 3;
        syDMAXCopy(runCopy, dest, DMA_COPY_WORDS(count >> 2), REG_DMA3);
        dest  += (Uint32)runSize / 4;
        // FAKEMATCH(dead): count set to 0, a store nothing reads.
        count  = 0;
    }
    PATCH(skip);

    COPY(3);

    PUT_BRANCH(row);
    PATCH(noRows);
    PATCH(noColumns);

    // Block 5, the exit, where both skips of block 3 land.
    COPY(2);
    if (src == (const Uint32 *)BlitterImmediatePowers)
        return TRUE;
    return FALSE;
}

#undef BRANCH_FIELD
#undef PUT
#undef COPY_FROM
#undef COPY
#undef COPY_LONG
#undef COPY_DMA
#undef COPY_TWICE
#undef PUT_BRANCH
#undef PATCH
