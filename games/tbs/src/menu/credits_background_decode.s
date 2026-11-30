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
@ Line 29, smlal ip, r0, r2, r3: GCC 2.95.2 has no smlal or umlal pattern.
@ Why mnCreditsDecodeBackground is assembly:
@ Line 40's bit_decoder jumps with ldr pc, [pc, ip, lsl #2] (battle/background_decode.inc:112):
@ GCC 2.95.2 jumps via pc only in casesi's ldrls. Its seven command handlers, .Lrepeat_pixel to
@ .Lset_pixel, are part of it, entered only through that table; the long-delta pair also reads fp
@ (and ip, fp, r3, lsr #3, background_decode.inc:53), a fixed register GCC 2.95.2 never allocates.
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
