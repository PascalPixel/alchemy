@ The 16.16 fixed-point multiply, resident in IWRAM (`slIWRAMMulFX`).
@ Its Thumb entry is arm_entry's bx pc (stub.inc); the first reason below is for the ARM body.
@ In ROM, the Thumb entries of the two high multiplies, slMathUnsignedMultiplyHigh and
@ slMathUnsignedMultiplyHighAdd: each is bx pc, then its ARM part, C in sl_mul_arm.c, linked
@ straight after it from a section of its own.
@ Why slIWRAMMulFX is assembly:
@ Line 15, smull r2, r0, r1, r0: GCC 2.95.2 prints smull into a register pair, rN low and rN+1 high,
@ or for the high word alone with a scratch low word, but the orr (line 17) reads the low from r2.
@ Why the two entries are assembly:
@ Lines 26 and 35, bx pc: alchemy-gcc and old_agbcc never print bx pc in Thumb code.
	.include "games/tla/src/system/stub.inc"

	.section .text,"ax",%progbits
.ifdef MODERN
	arm_entry slIWRAMMulFXCode, slIWRAMMulFX
.else
	arm_entry slIWRAMMulFX
.endif
	smull	r2, r0, r1, r0
	lsl	r0, r0, #16
	orr	r0, r0, r2, lsr #16
	bx	lr

	.section .text.multiply_high_entry,"ax",%progbits
	.balign 4
	.thumb
	.global slMathUnsignedMultiplyHigh
	.thumb_func
slMathUnsignedMultiplyHigh:
	bx	pc
	nop

	.section .text.multiply_high_add_entry,"ax",%progbits
	.balign 4
	.thumb
	.global slMathUnsignedMultiplyHighAdd
	.thumb_func
slMathUnsignedMultiplyHighAdd:
	bx	pc
	nop
