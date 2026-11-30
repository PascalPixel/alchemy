@ Two ARM functions in the credits bank:
@
@ mnVectorInnerProduct(ax, bx, ay, by, az, bz): the 16.16 dot product
@ ax*bx + ay*by + az*bz, the last two arguments on the stack, summed in 64
@ bits and returned shifted right 16. Nothing in the game calls it.
@
@ mnCreditsDecodeBackground(source, destination, offset): decodes a credits
@ slide's packed picture (r0) into 8bpp tiles (r1), 15 bands of 8 tiles of 32
@ rows, adding offset (r2, the same palette offset in every byte) to each
@ pixel. mnCreditsLoadBackground (credits.c) copies it into a heap slot and
@ calls it there, so its first loop relocates the command table indexed by
@ the dispatcher's computed ldr pc.
@
@ Why mnVectorInnerProduct is assembly:
@ smull ip, r0, r1, r0 and both smlal ip, r0, r2, r3 keep the 64-bit sum with
@ its low half in ip (r12) and its high half in r0. mulsidi3 and *mulsidi3adddi
@ write a DI register pair, RdHi = RdLo + 1, earlyclobbered and so apart from
@ the inputs; a pair whose low half is r12 would put its high half in sp, and
@ r0 is also an input of the smull. So these multiplies did not come from the
@ DI patterns. smulsi3_highpart leaves its low half a dead scratch, and
@ orr r0, r0, ip, lsr #16 reads it.
@ This proves a hand-written multiply, not by itself a hand-written file.
@ Nothing else here is a tell: the function is a frameless leaf, and
@ ldm sp, {r2, r3}, which reloads the two stack arguments into argument
@ registers already consumed, has no writeback and is within the compiler's
@ load-multiple patterns.
@ Why mnCreditsDecodeBackground is assembly:
@ its dispatcher (.Ldispatch_bit_command in bit_decoder, battle/background_decode.inc)
@ is a two-instruction fragment with no entry code and no return of its own:
@ and ip, r3, #0x7 / ldr pc, [pc, ip, lsl #2] jumps unconditionally, with no
@ bounds test, where the compiler's casesi always emits cmp, ldrls pc and a
@ default branch; the table it indexes starts right after the nop. It enters
@ seven internal handlers that share live r0/r2/r3 bitstream state, update
@ unsaved r5, and use r11/fp as the bitmask 0x7 rather than a frame pointer; the
@ opening loop rewrites the jump table in place for the RAM copy's address.
.syntax unified
	.include "games/tbs/src/battle/background_decode.inc"
.text
	.arm

	.global mnVectorInnerProduct
mnVectorInnerProduct:
	smull	ip, r0, r1, r0
	smlal	ip, r0, r2, r3
	ldm	sp, {r2, r3}
	smlal	ip, r0, r2, r3
	lsl	r0, r0, #16
	orr	r0, r0, ip, lsr #16
	bx	lr

@ The offset comes from r2, so the word 0x80808080 this copy keeps at
@ .Lpalette_offset is never read.
	.global mnCreditsDecodeBackground
mnCreditsDecodeBackground:
	bit_decoder 32, 0x800, 0x80808080, offset_in_r2=1

	.global CreditsDecodeBackgroundCodeSize
	.set CreditsDecodeBackgroundCodeSize, . - mnCreditsDecodeBackground
