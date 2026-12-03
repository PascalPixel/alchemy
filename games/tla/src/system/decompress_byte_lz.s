@ The byte LZ decoder, copied to RAM to run. ResourceDecodeByteLz's return pops the r1 saved at
@ entry into r0.
@ Each Thumb entry is arm_entry's bx pc (stub.inc); the reasons below are for the ARM bodies.
@ Why ResourceDecodeByteLzCode is assembly:
@ Line 64, add pc, pc, ip, lsl #3: GCC 2.95.2 adds into pc only for -fpic.
	.include "games/tla/src/system/stub.inc"

	.section .text,"ax",%progbits
	arm_entry ResourceDecodeByteLzCode, ResourceDecodeByteLz
	push	{r1, r5, r6, r7, lr}
.Lbyte_flags:
	ldrb	lr, [r0], #1
	lsls	lr, lr, #24
	bne	.Lbyte_mixed
	ands	r2, r0, #3
	ldmeq	r0!, {r4, r5}
	beq	.Lbyte_literals_8
	ldm	r0, {r4, r5, r6}
	lsl	r2, r2, #3
	rsb	r7, r2, #32
	lsr	r4, r4, r2
	orr	r4, r4, r5, lsl r7
	lsr	r5, r5, r2
	orr	r5, r5, r6, lsl r7
	add	r0, r0, #8
.Lbyte_literals_8:
	strb	r4, [r1], #1
	.rept	3
	lsr	r4, r4, #8
	strb	r4, [r1], #1
	.endr
	strb	r5, [r1], #1
	.rept	3
	lsr	r5, r5, #8
	strb	r5, [r1], #1
	.endr
	b	.Lbyte_flags
	.rept	4
	ldrb	r3, [r0], #1
	strb	r3, [r1], #1
	ldrb	r2, [r0], #1
	strb	r2, [r1], #1
	.endr
	b	.Lbyte_flags
.Lbyte_mixed:
	orr	lr, lr, #0x800000
	lsls	lr, lr, #1
	bcs	.Lbyte_match
.Lbyte_literal:
	ldrb	r3, [r0], #1
	strb	r3, [r1], #1
	lsls	lr, lr, #1
	bcc	.Lbyte_literal
	beq	.Lbyte_flags
.Lbyte_match:
	ldrb	ip, [r0], #1
	ldrb	r3, [r0], #1
	and	r2, ip, #240
	rsb	r3, r3, r1
	sub	r4, r3, r2, lsl #4
	ands	ip, ip, #15
	beq	.Lbyte_match_long
	rsb	ip, ip, #15
	add	pc, pc, ip, lsl #3
@ The slot pc + 8 skips; never run.
	nop
	.rept	16
	ldrb	r3, [r4], #1
	strb	r3, [r1], #1
	.endr
	lsls	lr, lr, #1
	bcc	.Lbyte_literal
	beq	.Lbyte_flags
	b	.Lbyte_match
.Lbyte_match_long:
	cmp	r4, r1
	beq	.Lbyte_done
	ldrb	r3, [r0], #1
	add	r3, r3, #16
	and	ip, r3, #15
	rsb	ip, ip, #15
	add	pc, pc, ip, lsl #3
@ The slot pc + 8 skips; never run.
	nop
.Lbyte_match_block:
	.rept	16
	ldrb	r2, [r4], #1
	strb	r2, [r1], #1
	.endr
	subs	r3, r3, #16
	bge	.Lbyte_match_block
	lsls	lr, lr, #1
	bcc	.Lbyte_literal
	beq	.Lbyte_flags
	b	.Lbyte_match
.Lbyte_done:
	pop	{r0, r5, r6, r7, ip}
	sub	r0, r1, r0
	bx	ip
	.global ResourceDecodeByteLzCodeSize
	.set ResourceDecodeByteLzCodeSize, . - ResourceDecodeByteLzCode
