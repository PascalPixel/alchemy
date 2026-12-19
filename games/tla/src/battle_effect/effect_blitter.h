#ifndef ALCHEMY_EFFECT_BLITTER_H
#define ALCHEMY_EFFECT_BLITTER_H

// Assembly template and pixel fragments copied into RAM-built canvas blitters
// (blitter_template.s, blitter_fragments.s and blitter_color_fragments.s).

#include "types.h"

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

#endif
