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
@ its dispatcher (.Lread) is a two-instruction fragment with no entry code and
@ no return of its own: and ip, r3, #0x7 / ldr pc, [pc, ip, lsl #2] jumps
@ unconditionally, with no bounds test, where the compiler's casesi always
@ emits cmp, ldrls pc and a default branch; the table it indexes starts right
@ after the nop. It enters seven internal handlers that share live r0/r2/r3
@ bitstream state, update unsaved r5, and use r11/fp as the bitmask 0x7 rather
@ than a frame pointer; the opening loop rewrites the jump table in place for
@ the RAM copy's address.
.syntax unified
.text
	.arm

.macro pack_quad stride
	bl	.Lread
	lsr	r6, r5, #25
	bl	.Lread
	orr	r6, r6, r5, lsr #17
	bl	.Lread
	orr	r6, r6, r5, lsr #9
	bl	.Lread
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

	.global mnVectorInnerProduct
mnVectorInnerProduct:
	smull	ip, r0, r1, r0
	smlal	ip, r0, r2, r3
	ldm	sp, {r2, r3}
	smlal	ip, r0, r2, r3
	lsl	r0, r0, #16
	orr	r0, r0, ip, lsr #16
	bx	lr

	.global mnCreditsDecodeBackground
mnCreditsDecodeBackground:
	push	{r5, r6, r7, r8, r9, sl, fp, lr}
	mov	sl, r2
	ldr	r2, .Ldispatch_base
	adr	r3, .Lcase_table
	sub	r2, r3, r2
	adr	r4, .Ldispatch_runtime
	mov	r5, #8
.Lrelocate:
	ldr	r6, [r3], #4
	add	r6, r6, r2
	str	r6, [r4], #4
	subs	r5, r5, #1
	bne	.Lrelocate
	mov	fp, #0x7
	ldrh	r3, [r0], #2
	mov	r2, #0
	mov	r5, #0
	mov	r9, #15
.Lband:
	mov	r8, #8
.Lcolumn:
	mov	r7, #32
.Lrow:
	pack_quad 4
	pack_quad 60
	subs	r7, r7, #1
	bne	.Lrow
	sub	r1, r1, #2048
	add	r1, r1, #8
	subs	r8, r8, #1
	bne	.Lcolumn
	sub	r1, r1, #64
	add	r1, r1, #2048
	subs	r9, r9, #1
	bne	.Lband
	pop	{r5, r6, r7, r8, r9, sl, fp, lr}
	bx	lr

	.balign 4
	.4byte	0x80808080
.Ldispatch_base:
	.4byte	.Lcase_table

.Lread:
	and	ip, r3, #0x7
	ldr	pc, [pc, ip, lsl #2]
	nop
@ Branch targets filled in at runtime in the RAM copy.
.Ldispatch_runtime:
	.space	32, 0
.Lcase_table:
	.4byte	.Lcase_2, .Lcase_4_plus, .Lcase_8, .Lcase_6_plus
	.4byte	.Lcase_2, .Lcase_4_minus, .Lcase_10, .Lcase_6_minus

.Lcase_2:
	lsr	r3, r3, #2
	refill	2

.Lcase_4_plus:
	case4	add

.Lcase_4_minus:
	case4	sub

.Lcase_6_plus:
	case6	add

.Lcase_6_minus:
	case6	sub

.Lcase_8:
	mov	ip, #0xf
	ands	ip, ip, r3, lsr #4
	add	ip, ip, #11
	rsbcs	ip, ip, #0
	add	r5, r5, ip, lsl #25
	lsr	r3, r3, #8
	refill	8

.Lcase_10:
	ror	r5, r3, #10
	and	r5, r5, #0xfe000000
	lsr	r3, r3, #10
	refill	10

	.global CreditsDecodeBackgroundCodeSize
	.set CreditsDecodeBackgroundCodeSize, . - mnCreditsDecodeBackground
