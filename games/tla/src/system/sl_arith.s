@ The 16.16 fixed-point divide and the integer square root, resident in IWRAM (`slIWRAMDivFX`,
@ `slIWRAMSquart`), each a section of its own, linked where the ROM has it.
@ Each Thumb entry is arm_entry's bx pc (stub.inc); the reasons below are for the ARM bodies.
@ Why slIWRAMDivFX is assembly:
@ Line 14, push {r1, lr}: GCC 2.95.2 pushes r0-r3 only alone, to spill a variadic function's
@ arguments.
@ Why slIWRAMSquart is assembly:
@ Line 26, movs r1, r0: GCC 2.95.2 copies and tests as subs r1, r0, #0 (*movsi_compare0) and
@ prints movs only with a shift, dropped by shift_op only for a shift of 0, which never reaches it.
	.include "games/tla/src/system/stub.inc"

	.section .text.divide_fx,"ax",%progbits
	arm_entry slIWRAMDivFX
	push	{r1, lr}
	mov	r1, r0
	mov	r0, #0x40000000
	bl	slIWRAMSignedDivide
	pop	{r1, lr}
	smull	r3, r0, r1, r0
	lsl	r0, r0, #18
	orr	r0, r0, r3, lsr #14
	bx	lr

	.section .text.square_root,"ax",%progbits
	arm_entry slIWRAMSquart
	movs	r1, r0
	mov	r0, #0
	bxmi	lr
	mov	r2, #0x8000
.L_sqrt_coarse:
	add	r0, r0, r2
	mul	r3, r0, r0
	cmp	r3, r1
	subhi	r0, r0, r2
	add	r0, r0, r2, lsr #1
	mul	r3, r0, r0
	cmp	r3, r1
	subhi	r0, r0, r2, lsr #1
	lsrs	r2, r2, #2
	bne	.L_sqrt_coarse
	bx	lr
