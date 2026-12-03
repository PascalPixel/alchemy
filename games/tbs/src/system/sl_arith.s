@ The 16.16 fixed-point divide and the integer square root, resident in IWRAM (`slIWRAMDivFX`,
@ `slIWRAMSquart`), each a section of its own, linked where the ROM has it.
@ Why slIWRAMDivFX is assembly:
@ Line 20, smull r3, r0, r4, r0: GCC 2.95.2 prints smull into a register pair, rN low and rN+1 high,
@ or for the high word alone with a scratch low word, but the orr (line 23) reads the low from r3.
@ Why slIWRAMSquart is assembly:
@ Line 30, movs r1, r0: GCC 2.95.2 copies and tests as subs r1, r0, #0 (*movsi_compare0) and
@ prints movs only with a shift, dropped by shift_op only for a shift of 0, which never reaches it.
.syntax unified
.section .text.divide_fx,"ax",%progbits
	.arm

	.global slIWRAMDivFX
slIWRAMDivFX:
	stmfd	sp!, {lr}
	mov	r4, r1
	mov	r1, r0
	mov	r0, #0x40000000
	bl	slIWRAMSignedDivide
	smull	r3, r0, r4, r0
	ldmfd	sp!, {lr}
	lsl	r0, r0, #18
	orr	r0, r0, r3, lsr #14
	bx	lr

.section .text.square_root,"ax",%progbits
	.arm
	.global slIWRAMSquart
slIWRAMSquart:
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
