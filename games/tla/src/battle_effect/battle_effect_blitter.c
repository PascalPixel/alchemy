// The canvas blitter builder: loading and building ARM blitters from
// blitter_template.s and blitter_fragments.s.

#include "battle_effect_internal.h"
#include "battle_effect/blitter_operands.h"

// The template btEffectBuildBlitter walks word by word to write a blitter
// (blitter_template.s); none of it runs where it is.
extern const Uint32 BlitterTemplate[];

// The pixel fragments btEffectBuildBlitter copies into its blitters, from
// blitter_fragments.s: Forward reads the picture left to right and Reverse
// right to left. None of them runs where it is. Loads the mask the
// word-at-a-time additive fragments use: 0x40 in every byte, which caps an
// additive word's pixels at the brightest canvas level.
extern const Uint32 BattleEffectMask[];

// Copy, one pixel, right to left.
extern const Uint32 BattleEffectCopyReverse[];
// Copy, one pixel, left to right.
extern const Uint32 BattleEffectCopyForward[];
// Copy, a full cell's eight pixels, right to left.
extern const Uint32 BattleEffectCopy8Reverse[];
// Copy, a full cell's eight pixels, left to right.
extern const Uint32 BattleEffectCopy8Forward[];
// Transparent, one pixel, right to left.
extern const Uint32 BattleEffectTransparentReverse[];
// Transparent, one pixel, left to right.
extern const Uint32 BattleEffectTransparentForward[];
// Transparent, a full cell's eight pixels, right to left.
extern const Uint32 BattleEffectTransparent8Reverse[];
// Transparent, a full cell's eight pixels, left to right.
extern const Uint32 BattleEffectTransparent8Forward[];
// Max, one pixel, right to left.
extern const Uint32 BattleEffectMaxReverse[];
// Max, one pixel, left to right.
extern const Uint32 BattleEffectMaxForward[];
// Max, four pixels (one canvas word), right to left; a full cell's row takes it
// twice.
extern const Uint32 BattleEffectMax4Reverse[];
// Max, four pixels (one canvas word), left to right; a full cell's row takes it
// twice.
extern const Uint32 BattleEffectMax4Forward[];
// Additive, one pixel, right to left.
extern const Uint32 BattleEffectAdditiveReverse[];
// Additive, one pixel, left to right.
extern const Uint32 BattleEffectAdditiveForward[];
// Additive, four pixels added a word at a time, right to left; a full cell's
// row takes it twice.
extern const Uint32 BattleEffectColorReverse[];
// Additive, four pixels added a word at a time, left to right; a full cell's
// row takes it twice.
extern const Uint32 BattleEffectColorForward[];

// btEffectBuildBlitter(slot, 7, 7, flags, mode) for a 128 by 128 canvas, with
// the flags and the mode packed into one word: mode << 4 | flags.
Sint32              btEffectLoadBlitter(Sint32 slot, Sint32 modeAndFlags)
{
    return btEffectBuildBlitter(
        slot, 7, 7, modeAndFlags & 0xf, (Uint32)modeAndFlags >> 4);
}

// btEffectBuildBlitter walks The Lost Age's blitter template once and writes
// the blitter's ARM code into a heap slot: a list of steps with short copies as
// block moves and longer ones by DMA, its runs those of BLITTER_ADDITIVE,
// BLITTER_MAX, BLITTER_TRANSPARENT or a plain copy, and the second run copied
// from the first by its measured length.

// The most bytes a built blitter takes.
#define BLITTER_BYTES              436
// The run fragments' lengths in words: eight pixels copied, eight copied where
// not 0, and four kept where brighter or added, each laid twice.
#define COPY8_WORDS                16
#define TRANSPARENT8_WORDS         25
#define MAX4_WORDS                 16
#define COLOR_WORDS                14

// An ARM branch's 24-bit word offset from `site` to `target`.
#define BRANCH_FIELD(site, target) ((((target) - (site) - 8) >> 2) & 0xffffff)

// The output cursor and branch sites are byte addresses. The template and
// copy lengths are in words.
#define WORDS_AT(address)          ((Uint32 *)(address))
#define ADVANCE(n)                 dest += (n) * sizeof(Uint32)

// Writing a blitter at dest takes a word, a fragment copied by CPU or
// DMA once or twice, a branch to target, or a branch at site aimed here.
#define PUT(word)                                                              \
    do                                                                         \
    {                                                                          \
        *WORDS_AT(dest) = (word);                                              \
        ADVANCE(1);                                                            \
    } while (0)
#define COPY_FROM(from, n)                                                     \
    slCopyWords(WORDS_AT(dest), from, n);                                      \
    ADVANCE(n)
#define COPY(n)                                                                \
    do                                                                         \
    {                                                                          \
        COPY_FROM(src, n);                                                     \
        src += (n);                                                            \
    } while (0)
#define COPY_LONG(n)                                                           \
    do                                                                         \
    {                                                                          \
        slDMAXCopy(src, WORDS_AT(dest), control | (n), REG_DMA3);              \
        ADVANCE(n);                                                            \
        src += (n);                                                            \
    } while (0)
#define COPY_DMA(from, n)                                                      \
    slDMAXCopy(from, WORDS_AT(dest), DMA_COPY_WORDS(n), REG_DMA3);             \
    ADVANCE(n)
#define COPY_TWICE(from, n)                                                    \
    {                                                                          \
        const Uint32 *part    = (from);                                        \
        Uint32        control = DMA_COPY_WORDS(n);                             \
        slDMAXCopy(part, WORDS_AT(dest), control, REG_DMA3);                   \
        ADVANCE(n);                                                            \
        slDMAXCopy(part, WORDS_AT(dest), control, REG_DMA3);                   \
        ADVANCE(n);                                                            \
    }
#define PUT_BRANCH(target) PUT(*src++ + BRANCH_FIELD(dest, target))
#define PATCH(site)                                                            \
    do                                                                         \
    {                                                                          \
        *WORDS_AT(site) |= BRANCH_FIELD(site, dest);                           \
    } while (0)

// Writes a drawing function for the canvas into heap slot `slot`, built from
// the template BlitterTemplate for one clip, mirroring and blend mode.
Sint32 btEffectBuildBlitter(Sint32 slot,
                            Sint32 widthShift,
                            Sint32 heightShift,
                            Sint32 flags,
                            Uint32 mode)
{
    const Uint32 *src;
    // The byte count requested for the blitter, then its write address.
    Uint32        dest = BLITTER_BYTES;
    Uint32        noRows;
    Uint32        noColumns;
    Uint32        row;
    Uint32        skip;
    Uint32        run;
    Uint32        runSize;
    Uint32        runCopy;
    Uint32        control;
    // LEFTOVER(frame): an unused local the ROM's frame reserves and never
    // * touches.
    UNUSED Uint32 frame[34];

    src  = BlitterTemplate;
    dest = (Uint32)slHeapSlotAllocate(slot, dest);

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

    // Block 3, the columns: the empty-rows skip, the width mask or the twelve
    // clip words, the empty-columns skip, then the rest of the set-up.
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

    // Block 4, the row loop: its head, the leading partial run, the full-cell
    // loop, the trailing partial run and the step back to the head.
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

    skip  = dest + sizeof(Uint32);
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
    runSize = dest - runCopy;
    PUT(*src++);
    if ((flags & COMPOSITE_CLIP_X) == 0)
    {
        PUT(src[0]);
        PUT(src[1]);
    }
    src += 2;
    PATCH(skip);

    skip = dest + sizeof(Uint32);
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
        Sint32 count = runSize / sizeof(Uint32) * sizeof(Uint32);

        // The DMA count is in words.
        EFFECT_BIAS_FOR_SHIFT(count, 2);
        slDMAXCopy(WORDS_AT(runCopy),
                   WORDS_AT(dest),
                   DMA_COPY_WORDS(count >> 2),
                   REG_DMA3);
        ADVANCE(runSize / sizeof(Uint32));
        PATCH(skip);

        // The remaining template fragments are counted in words.
        count = 3;
        COPY(count);

        PUT_BRANCH(row);
        PATCH(noRows);
        PATCH(noColumns);

        // Block 5, the exit, where both skips of block 3 land.
        count = 2;
        COPY(count);
    }
    if (src == (const Uint32 *)BlitterImmediatePowers)
        return TRUE;
    return FALSE;
}
