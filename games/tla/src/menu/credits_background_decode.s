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
@ smull ip, r0, r1, r0 and both smlal ip, r0, r2, r3 keep the 64-bit sum with
@ its low half in ip (r12) and its high half in r0. mulsidi3 and *mulsidi3adddi
@ write a DI register pair, RdHi = RdLo + 1, earlyclobbered and so apart from
@ the inputs; a pair whose low half is r12 would put its high half in sp, and
@ r0 is also an input of the smull. So these multiplies did not come from the
@ DI patterns. smulsi3_highpart leaves its low half a dead scratch, and
@ orr r0, r0, ip, lsr #16 reads it.
@ This proves a hand-written multiply, not by itself a hand-written file.
@ Nothing else here is a tell: each is a frameless leaf, and
@ ldm sp, {r2, r3}, which reloads the two stack arguments into argument
@ registers already consumed, has no writeback and is within the compiler's
@ load-multiple patterns.
@ Why mnCreditsDecodeBackgroundCode and EndingImageDecodeCode are assembly:
@ each Thumb entry's bx pc switches to the ARM code that follows, a mode switch
@ inside a function; the halfword after bx pc is never run. Each dispatcher
@ (.Lread_\@ in picture_decoder) is a two-instruction fragment with no entry
@ code and no return of its own: and ip, r3, #0x7 / ldr pc, [pc, ip, lsl #2]
@ jumps unconditionally, with no bounds test, where the compiler's casesi
@ always emits cmp, ldrls pc and a default branch; the table it indexes starts
@ right after the nop. It enters seven internal handlers that share live
@ r0/r2/r3 bitstream state, update unsaved r5, and use r11/fp as the bitmask
@ 0x7 rather than a frame pointer; the opening loop rewrites the jump table in
@ place for the RAM copy's address.
.syntax unified
	.include "games/tla/src/system/stub.inc"

.macro pack_quad read_fn, stride
	bl	\read_fn
	lsr	r6, r5, #25
	bl	\read_fn
	orr	r6, r6, r5, lsr #17
	bl	\read_fn
	orr	r6, r6, r5, lsr #9
	bl	\read_fn
	orr	r6, r6, r5, lsr #1
	add	r6, r6, sl
	str	r6, [r1], #\stride
.endm

.macro refill bits
	subs	r2, r2, #\bits
	movpl	pc, lr
	ldrh	ip, [r0], #2
	add	r2, r2, #16
	orr	r3, r3, ip, lsl r2
	mov	pc, lr
.endm

.macro case4 op
	and	ip, r3, #0x8
	lsrs	r3, r3, #4
	add	ip, ip, #8
	\op	r5, r5, ip, lsl #22
	refill	4
.endm

.macro case6 op
	and	ip, fp, r3, lsr #3
	lsr	r3, r3, #6
	add	ip, ip, #3
	\op	r5, r5, ip, lsl #25
	refill	6
.endm

.macro picture_decoder inner_name, code_name, size_name, rows, band_bytes
	.arm
	.balign 4
	.global \inner_name
\inner_name:
	smull	ip, r0, r1, r0
	smlal	ip, r0, r2, r3
	ldm	sp, {r2, r3}
	smlal	ip, r0, r2, r3
	lsl	r0, r0, #16
	orr	r0, r0, ip, lsr #16
	bx	lr

	arm_entry \code_name
	push	{r5, r6, r7, r8, r9, sl, fp, lr}
	mov	sl, r2
	ldr	r2, .Lcase_table_addr_\@
	adr	r3, .Lcase_table_\@
	sub	r2, r3, r2
	adr	r4, .Ldispatch_table_\@
	mov	r5, #8
.Lrelocate_\@:
	ldr	r6, [r3], #4
	add	r6, r6, r2
	str	r6, [r4], #4
	subs	r5, r5, #1
	bne	.Lrelocate_\@
	mov	fp, #0x7
	ldrh	r3, [r0], #2
	mov	r2, #0
	mov	r5, #0
	mov	r9, #15
.Lband_\@:
	mov	r8, #8
.Lcolumn_\@:
	mov	r7, #\rows
.Lrow_\@:
	pack_quad .Lread_\@, 4
	pack_quad .Lread_\@, 60
	subs	r7, r7, #1
	bne	.Lrow_\@
	sub	r1, r1, #\band_bytes
	add	r1, r1, #8
	subs	r8, r8, #1
	bne	.Lcolumn_\@
	sub	r1, r1, #64
	add	r1, r1, #\band_bytes
	subs	r9, r9, #1
	bne	.Lband_\@
	pop	{r5, r6, r7, r8, r9, sl, fp, lr}
	bx	lr

	.balign 4
	.4byte	0x80808080
.Lcase_table_addr_\@:
	.4byte	.Lcase_table_\@

.Lread_\@:
	and	ip, r3, #0x7
	ldr	pc, [pc, ip, lsl #2]
	nop
@ Branch targets filled in at runtime in the RAM copy.
.Ldispatch_table_\@:
	.space	32, 0
.Lcase_table_\@:
	.4byte	.Lcase2_\@, .Lcase4_plus_\@, .Lcase8_\@, .Lcase6_plus_\@
	.4byte	.Lcase2_\@, .Lcase4_minus_\@, .Lcase10_\@, .Lcase6_minus_\@

.Lcase2_\@:
	lsr	r3, r3, #2
	refill	2

.Lcase4_plus_\@:
	case4	add

.Lcase4_minus_\@:
	case4	sub

.Lcase6_plus_\@:
	case6	add

.Lcase6_minus_\@:
	case6	sub

.Lcase8_\@:
	mov	ip, #0xf
	ands	ip, ip, r3, lsr #4
	add	ip, ip, #11
	rsbcs	ip, ip, #0
	add	r5, r5, ip, lsl #25
	lsr	r3, r3, #8
	refill	8

.Lcase10_\@:
	ror	r5, r3, #10
	and	r5, r5, #0xfe000000
	lsr	r3, r3, #10
	refill	10

	.global \size_name
	.set \size_name, . - \code_name
.endm

	picture_decoder mnVectorInnerProduct, mnCreditsDecodeBackgroundCode, CreditsDecodeBackgroundCodeSize, 32, 0x800
	picture_decoder EndingImageInnerProduct, EndingImageDecodeCode, EndingImageDecodeCodeSize, 64, 0x1000
