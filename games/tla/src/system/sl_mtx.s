@ The current matrix and its two products, resident in IWRAM (`slIWRAMTransformVector`,
@ `slIWRAMMultiMatrix`). CurrentMatrix is data placed inside this code, which both read through
@ a pc-relative adr.
@ In ROM, RelocatedInnerProduct is the 16.16 inner product that slMatrixBuildLookAt copies to the
@ stack and runs there (sl_matrix2.c).
@ Each Thumb entry is arm_entry's bx pc (stub.inc); the reasons below are for the ARM bodies.
@ Why slIWRAMTransformVector is assembly:
@ Line 25, smlal r8, r9, r3, r5: GCC 2.95.2 has no smlal or umlal pattern.
@ Why slIWRAMMultiMatrix is assembly:
@ Line 62, smlalne r8, r9, r5, r2: GCC 2.95.2 has no smlal or umlal pattern.
@ Why RelocatedInnerProduct is assembly:
@ Line 107, smlal ip, r0, r2, r3: GCC 2.95.2 has no smlal or umlal pattern.
	.include "games/tla/src/system/stub.inc"

	.section .text,"ax",%progbits
	arm_entry slIWRAMTransformVector
	push	{r5, r6, r7, r8, r9, sl, fp, lr}
	ldm	r0, {r2, r3, r4}
	adr	r0, CurrentMatrix
	ldm	r0!, {r5, r6, r7}
	smull	r8, r9, r2, r5
	smull	sl, fp, r2, r6
	smull	ip, lr, r2, r7
	ldm	r0!, {r5, r6, r7}
	smlal	r8, r9, r3, r5
	smlal	sl, fp, r3, r6
	smlal	ip, lr, r3, r7
	ldm	r0!, {r5, r6, r7}
	smlal	r8, r9, r4, r5
	smlal	sl, fp, r4, r6
	smlal	ip, lr, r4, r7
	lsr	r8, r8, #16
	orr	r8, r8, r9, lsl #16
	lsr	sl, sl, #16
	orr	sl, sl, fp, lsl #16
	lsr	ip, ip, #16
	orr	ip, ip, lr, lsl #16
	ldm	r0!, {r5, r6, r7}
	add	r5, r5, r8
	add	r6, r6, sl
	add	r7, r7, ip
	stmia	r1!, {r5, r6, r7}
	pop	{r5, r6, r7, r8, r9, sl, fp, lr}
	bx	lr

	arm_entry slIWRAMMultiMatrix
	push	{r5, r6, r7, r8, r9, sl, fp, lr}
	sub	sp, sp, #36
	mov	r4, sp
.L_matrix_row:
	ldm	r0!, {r1, r2, r3}
	movs	r1, r1
	adr	r5, CurrentMatrix
	ldmne	r5, {r5, r6, r7}
	smull	r8, r9, r5, r1
	smull	sl, fp, r6, r1
	smull	ip, lr, r7, r1
	movs	r2, r2
	beq	.L_matrix_col2
	adr	r5, CurrentMatrix + 12
	ldmne	r5, {r5, r6, r7}
	smlalne	r8, r9, r5, r2
	smlalne	sl, fp, r6, r2
	smlalne	ip, lr, r7, r2
.L_matrix_col2:
	movs	r3, r3
	beq	.L_matrix_store_row
	adr	r5, CurrentMatrix + 24
	ldmne	r5, {r5, r6, r7}
	smlalne	r8, r9, r5, r3
	smlalne	sl, fp, r6, r3
	smlalne	ip, lr, r7, r3
.L_matrix_store_row:
	lsr	r8, r8, #16
	orr	r8, r8, r9, lsl #16
	lsr	sl, sl, #16
	orr	sl, sl, fp, lsl #16
	lsr	ip, ip, #16
	orr	ip, ip, lr, lsl #16
	sub	r2, r4, sp
	cmp	r2, #36
	stmiane	r4!, {r8, sl, ip}
	bne	.L_matrix_row
	adr	r1, CurrentMatrixTranslation
	ldm	r1!, {r5, r6, r7}
	add	ip, ip, r7
	add	fp, sl, r6
	add	sl, r8, r5
	pop	{r0, r2, r3, r4, r5, r6, r7, r8, r9}
	stmdb	r1, {r0, r2, r3, r4, r5, r6, r7, r8, r9, sl, fp, ip}
	pop	{r5, r6, r7, r8, r9, sl, fp, lr}
	bx	lr

	.balign 4
	.global CurrentMatrix
CurrentMatrix:
	.4byte	1 << 16, 0, 0
	.4byte	0, 1 << 16, 0
	.4byte	0, 0, 1 << 16
	.global CurrentMatrixTranslation
CurrentMatrixTranslation:
	.4byte	0, 0, 0

	.section .text.rom,"ax",%progbits
	arm_entry RelocatedInnerProduct
	smull	ip, r0, r1, r0
	smlal	ip, r0, r2, r3
	ldm	sp, {r2, r3}
	smlal	ip, r0, r2, r3
	lsl	r0, r0, #16
	orr	r0, r0, ip, lsr #16
	bx	lr
