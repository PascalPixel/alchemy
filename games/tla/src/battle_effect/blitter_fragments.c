// The pieces btEffectBuildBlitter (battle_effect_blitter.c) builds canvas
// blitters from. None of this code runs where it is: the builder copies its
// words into a heap block, one function per canvas size, mirroring, clip and
// mode, after the template's entry code (blitter_template.s) has set up the
// picture and canvas pointers. So each fragment is a function with no entry or
// exit of its own, working on the blitter's registers.
//
// Each pixel fragment combines picture pixels into the canvas: Copy writes
// them, Transparent skips zeros, Max keeps the brighter of the two, Additive
// adds them a pixel at a time, capped at the brightest canvas level. Forward
// fragments read the picture left to right and Reverse ones right to left;
// canvas rows stay in tile order. The 8 variants do eight pixels a pass. For
// whole cells the additive mode uses the colour fragments
// (blitter_color_fragments.c), which add four pixels a word at a time, capped
// with the mask BattleEffectMask loads.

#include "types.h"
#include "system/asm.h"

// The blitter's registers, which the template sets up and every fragment
// shares: the picture and canvas pointers, the cap mask, and the picture and
// canvas pixels. A pixel is signed for Max's compare.
ASM_GLOBAL_REGISTER(Uint8 *picture, "r1");
ASM_GLOBAL_REGISTER(Uint8 *canvas, "r9");
ASM_GLOBAL_REGISTER(Sint32 cap, "sl");
ASM_GLOBAL_REGISTER(Sint32 pixel, "r5");
ASM_GLOBAL_REGISTER(Sint32 below, "r8");

// A fragment: no entry or exit code, since only its body is copied.
#define FRAGMENT void __attribute__((naked))

// The canvas word the canvas pointer is at, stepping the pointer past it.
#ifdef MODERN
// A current GCC takes no cast as an lvalue.
#    define CANVAS_WORD_NEXT (((Uint32 *)(canvas += 4))[-1])
#else
#    define CANVAS_WORD_NEXT (*((Uint32 *)canvas)++)
#endif

FRAGMENT BattleEffectCopyReverse(void)
{
    pixel     = *picture--;
    *canvas++ = pixel;
}

FRAGMENT BattleEffectCopyForward(void)
{
    pixel     = *picture++;
    *canvas++ = pixel;
}

FRAGMENT BattleEffectCopy8Forward(void)
{
    pixel     = *picture++;
    *canvas++ = pixel;
    pixel     = *picture++;
    *canvas++ = pixel;
    pixel     = *picture++;
    *canvas++ = pixel;
    pixel     = *picture++;
    *canvas++ = pixel;
    pixel     = *picture++;
    *canvas++ = pixel;
    pixel     = *picture++;
    *canvas++ = pixel;
    pixel     = *picture++;
    *canvas++ = pixel;
    pixel     = *picture++;
    *canvas++ = pixel;
}

FRAGMENT BattleEffectCopy8Reverse(void)
{
    pixel     = *picture--;
    *canvas++ = pixel;
    pixel     = *picture--;
    *canvas++ = pixel;
    pixel     = *picture--;
    *canvas++ = pixel;
    pixel     = *picture--;
    *canvas++ = pixel;
    pixel     = *picture--;
    *canvas++ = pixel;
    pixel     = *picture--;
    *canvas++ = pixel;
    pixel     = *picture--;
    *canvas++ = pixel;
    pixel     = *picture--;
    *canvas++ = pixel;
}

FRAGMENT BattleEffectTransparentForward(void)
{
    pixel = *picture++;
    if (pixel != 0)
        *canvas = pixel;
    canvas++;
}

FRAGMENT BattleEffectTransparentReverse(void)
{
    pixel = *picture--;
    if (pixel != 0)
        *canvas = pixel;
    canvas++;
}

FRAGMENT BattleEffectTransparent8Forward(void)
{
    pixel = *picture++;
    if (pixel != 0)
        canvas[0] = pixel;
    pixel = *picture++;
    if (pixel != 0)
        canvas[1] = pixel;
    pixel = *picture++;
    if (pixel != 0)
        canvas[2] = pixel;
    pixel = *picture++;
    if (pixel != 0)
        canvas[3] = pixel;
    pixel = *picture++;
    if (pixel != 0)
        canvas[4] = pixel;
    pixel = *picture++;
    if (pixel != 0)
        canvas[5] = pixel;
    pixel = *picture++;
    if (pixel != 0)
        canvas[6] = pixel;
    pixel = *picture++;
    if (pixel != 0)
        canvas[7] = pixel;
    canvas += 8;
}

FRAGMENT BattleEffectTransparent8Reverse(void)
{
    pixel = *picture--;
    if (pixel != 0)
        canvas[0] = pixel;
    pixel = *picture--;
    if (pixel != 0)
        canvas[1] = pixel;
    pixel = *picture--;
    if (pixel != 0)
        canvas[2] = pixel;
    pixel = *picture--;
    if (pixel != 0)
        canvas[3] = pixel;
    pixel = *picture--;
    if (pixel != 0)
        canvas[4] = pixel;
    pixel = *picture--;
    if (pixel != 0)
        canvas[5] = pixel;
    pixel = *picture--;
    if (pixel != 0)
        canvas[6] = pixel;
    pixel = *picture--;
    if (pixel != 0)
        canvas[7] = pixel;
    canvas += 8;
}

FRAGMENT BattleEffectMaxForward(void)
{
    pixel = *picture++;
    below = *canvas++;
    if (pixel > below)
        canvas[-1] = pixel;
}

FRAGMENT BattleEffectMaxReverse(void)
{
    pixel = *picture--;
    below = *canvas++;
    if (pixel > below)
        canvas[-1] = pixel;
}

// Max over the four pixels of one canvas word, read once: each canvas byte is
// taken into cap.
FRAGMENT BattleEffectMax4Forward(void)
{
    pixel = *picture++;
    below = CANVAS_WORD_NEXT;
    ASM_AND_LOW_BYTE(cap, below);
    if (pixel > cap)
        canvas[-4] = pixel;
    pixel = *picture++;
    cap   = below & 0xff00;
    if (pixel > cap >> 8)
        canvas[-3] = pixel;
    pixel = *picture++;
    cap   = below & 0xff0000;
    if (pixel > cap >> 16)
        canvas[-2] = pixel;
    pixel = *picture++;
    if (pixel > (below >> 24 & 0xff))
        canvas[-1] = pixel;
}

FRAGMENT BattleEffectMax4Reverse(void)
{
    pixel = *picture--;
    below = CANVAS_WORD_NEXT;
    ASM_AND_LOW_BYTE(cap, below);
    if (pixel > cap)
        canvas[-4] = pixel;
    pixel = *picture--;
    cap   = below & 0xff00;
    if (pixel > cap >> 8)
        canvas[-3] = pixel;
    pixel = *picture--;
    cap   = below & 0xff0000;
    if (pixel > cap >> 16)
        canvas[-2] = pixel;
    pixel = *picture--;
    if (pixel > (below >> 24 & 0xff))
        canvas[-1] = pixel;
}

FRAGMENT BattleEffectAdditiveForward(void)
{
    pixel = *picture++;
    below = *canvas++;
    ASM_REWRITE(canvas);
    pixel      += below;
    // CANVAS_LEVEL_BRIGHTEST.
    pixel       = (Uint32)pixel > 63 ? 63 : pixel;
    canvas[-1]  = pixel;
}

FRAGMENT BattleEffectAdditiveReverse(void)
{
    pixel = *picture--;
    below = *canvas++;
    ASM_REWRITE(canvas);
    pixel      += below;
    // CANVAS_LEVEL_BRIGHTEST.
    pixel       = (Uint32)pixel > 63 ? 63 : pixel;
    canvas[-1]  = pixel;
}

// Loads the cap mask the colour fragments use: CANVAS_LEVEL_BRIGHTEST + 1 in
// every byte.
FRAGMENT BattleEffectMask(void)
{
    cap  = 0x40;
    cap |= cap << 8;
    cap |= cap << 16;
}
