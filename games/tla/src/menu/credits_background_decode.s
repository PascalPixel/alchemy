@ Two pairs of ARM functions in module 09, beside the credits and ending images:
@
@ mnVectorInnerProduct / EndingImageInnerProduct(ax, bx, ay, by, az, bz): the
@ 16.16 dot product ax*bx + ay*by + az*bz, the last two arguments on the stack,
@ summed in 64 bits and returned shifted right 16. Nothing in the game calls
@ either copy.
@
@ mnCreditsDecodeBackgroundCode(source, destination, offset): decodes a credits
@ backdrop's packed picture (r0) into 8bpp tiles (r1), 15 bands of 8 columns of
@ 32 rows (0x800 bytes per band), adding offset (r2, the same palette offset in
@ every byte) to each pixel. mnCreditsLoadBackground (credits.c) copies it into
@ a heap block and calls it there, so its first loop relocates the command table
@ for wherever the copy landed.
@
@ EndingImageDecodeCode(source, destination, offset): the same decoder for the
@ ending's scrolling images, writing 64 rows per band (0x1000 bytes per band).
@ mnEndingImageShow (credits.c) copies it into a heap block and calls it there.
@
@ Why mnVectorInnerProduct and EndingImageInnerProduct are assembly:
@ Line 36, smlal ip, r0, r2, r3: GCC 2.95.2 has no smlal or umlal pattern.
@ Why mnCreditsDecodeBackgroundCode and EndingImageDecodeCode are assembly:
@ Each Thumb entry is arm_entry's bx pc (stub.inc). The bit_decoder on lines 48 and 54 jumps
@ with ldr pc, [pc, ip, lsl #2] (battle/background_decode.inc:112): GCC 2.95.2 prints this only as
@ ldrls (casesi). Each decoder's seven command handlers, .Lrepeat_pixel to .Lset_pixel, are part
@ of it, entered only through that table.
.syntax unified
	.include "games/tla/src/system/stub.inc"
	.include "games/tla/src/battle/background_decode.inc"

.macro vector_inner_product name
	.arm
	.balign 4
	.global \name
\name:
	smull	ip, r0, r1, r0
	smlal	ip, r0, r2, r3
	ldm	sp, {r2, r3}
	smlal	ip, r0, r2, r3
	lsl	r0, r0, #16
	orr	r0, r0, ip, lsr #16
	bx	lr
.endm

@ Both decoders take the offset from r2, so the word 0x80808080 each keeps at
@ .Lpalette_offset is never read.
	vector_inner_product mnVectorInnerProduct
	arm_entry mnCreditsDecodeBackgroundCode
	bit_decoder 32, 0x800, 0x80808080, offset_in_r2=1
	.global CreditsDecodeBackgroundCodeSize
	.set CreditsDecodeBackgroundCodeSize, . - mnCreditsDecodeBackgroundCode

	vector_inner_product EndingImageInnerProduct
	arm_entry EndingImageDecodeCode
	bit_decoder 64, 0x1000, 0x80808080, offset_in_r2=1
	.global EndingImageDecodeCodeSize
	.set EndingImageDecodeCodeSize, . - EndingImageDecodeCode
