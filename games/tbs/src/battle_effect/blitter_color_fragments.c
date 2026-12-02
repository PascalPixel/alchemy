// The colour fragments btEffectBuildBlitter (battle_effect_blitter.c) builds
// canvas blitters from, as it does the others in blitter_fragments.c: each adds
// four picture pixels to a canvas word at once, forward or reverse, and caps
// each byte that reaches the cap mask's bit at the brightest canvas level. None
// of this code runs where it is.

#include "types.h"
#include "system/asm.h"

// The blitter's registers, which the template (blitter_template.s) sets up and
// every fragment shares: the picture and canvas pointers, the cap mask
// BattleEffectMask loads (CANVAS_LEVEL_BRIGHTEST + 1 in every byte), the
// picture pixel and the canvas word.
ASM_GLOBAL_REGISTER(Uint8 *picture, "r1");
ASM_GLOBAL_REGISTER(Uint8 *canvas, "r9");
ASM_GLOBAL_REGISTER(Uint32 cap, "sl");
ASM_GLOBAL_REGISTER(Uint32 pixel, "r5");
ASM_GLOBAL_REGISTER(Uint32 below, "r8");

// A fragment: no entry or exit code, since only its body is copied.
#define FRAGMENT void __attribute__((naked))

// The canvas word the canvas pointer is at, stepping the pointer past it.
#ifdef MODERN
// A current GCC takes no cast as an lvalue.
#    define CANVAS_WORD_NEXT (((Uint32 *)(canvas += 4))[-1])
#else
#    define CANVAS_WORD_NEXT (*((Uint32 *)canvas)++)
#endif

// A byte whose sum reaches 64 has that bit taken off and becomes 63: 0x40 -
// 0x40 / 64 is 0x3f, ORed over what is left of it.
FRAGMENT BattleEffectColorForward(void)
{
    below             = *(Uint32 *)canvas;
    pixel             = *picture++;
    below            += pixel;
    pixel             = *picture++;
    below            += pixel << 8;
    pixel             = *picture++;
    below            += pixel << 16;
    pixel             = *picture++;
    below            += pixel << 24;
    pixel             = below & cap;
    below            &= ~cap;
    pixel            -= pixel >> 6;
    below            |= pixel;
    CANVAS_WORD_NEXT  = below;
}

FRAGMENT BattleEffectColorReverse(void)
{
    below             = *(Uint32 *)canvas;
    pixel             = *picture--;
    below            += pixel;
    pixel             = *picture--;
    below            += pixel << 8;
    pixel             = *picture--;
    below            += pixel << 16;
    pixel             = *picture--;
    below            += pixel << 24;
    pixel             = below & cap;
    below            &= ~cap;
    pixel            -= pixel >> 6;
    below            |= pixel;
    CANVAS_WORD_NEXT  = below;
}
