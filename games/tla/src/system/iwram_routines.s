@ Each Thumb entry is the bx pc of arm_entry or arm_entry_fallthrough (stub.inc); the reasons below
@ are for the ARM bodies. CurrentMatrix is data placed inside this code, which
@ slIWRAMTransformVector and slIWRAMMultiMatrix read through a pc-relative adr. The divide core
@ returns the quotient in r0 and the remainder in r1.
@
@ Why slIWRAMMulFX is assembly:
@ Line 66, smull r2, r0, r1, r0: GCC 2.95.2 prints smull into a register pair, rN low and rN+1 high,
@ or for the high word alone with a scratch low word, but the orr (line 68) reads the low from r2.
@ Why slIWRAMDivFX is assembly:
@ Line 72, push {r1, lr}: GCC 2.95.2 pushes r0-r3 only alone, to spill a variadic function's
@ arguments.
@ Why slIWRAMWordsClear is assembly:
@ Line 83, mov r2, #0, its last instruction, falls into slIWRAMWordsFill (line 84): GCC 2.95.2
@ ends a function with a return, or bl abort where a noreturn function can return.
@ Why slIWRAMWordsFill is assembly:
@ Line 95, add pc, pc, ip, lsr #3: GCC 2.95.2 adds into pc only for -fpic.
@ Why slIWRAMSquart is assembly:
@ Line 113, movs r1, r0: GCC 2.95.2 copies and tests as subs r1, r0, #0 (*movsi_compare0) and
@ prints movs only with a shift, dropped by shift_op only for a shift of 0, which never reaches it.
@ Why slIWRAMExpandBitRuns is assembly:
@ Line 141, bcc, reads the carry of lsls r3, r3, #17 (line 140): GCC 2.95.2 sets flags from a shift
@ only in its CC_NOOV mode, which it tests by eq, ne, mi or pl.
@ Why slIWRAMTransformVector is assembly:
@ Line 164, smlal r8, r9, r3, r5: GCC 2.95.2 has no smlal pattern.
@ Why slIWRAMMultiMatrix is assembly:
@ Line 201, smlalne r8, r9, r5, r2: GCC 2.95.2 has no smlal pattern.
@ Why slIWRAMSignedRemainder is assembly:
@ Line 273, bmi .L_signed_rem_neg, its last instruction, falls into slIWRAMUnsignedRemainder:
@ GCC 2.95.2 ends a function with a return, or bl abort where a noreturn function can return.
@ Why slIWRAMUnsignedRemainder is assembly:
@ Line 274, arm_entry_fallthrough's andeq r4, r0, #120, 14 (stub.inc): as encodes a compiled
@ 0x1e00000 as #30, 12.
@ Why slIWRAMSignedDivide is assembly:
@ Line 282, bmi .L_signed_divide_neg, its last instruction, falls into slIWRAMUnsignedDivide:
@ GCC 2.95.2 ends a function with a return, or bl abort where a noreturn function can return.
@ Why slIWRAMUnsignedDivide is assembly:
@ Line 295, umulls r3, r0, r1, r3: GCC 2.95.2 prints umull, never umulls.
@ Why slIWRAMDecompress is assembly:
@ Line 334, push {r5, r6, r7}: GCC 2.95.2 always pushes lr with saved registers.
@ Why slIWRAMWordsCopy is assembly:
@ Line 378, add pc, pc, ip, lsr #2: GCC 2.95.2 adds into pc only for -fpic.
@ Why slHalt is assembly:
@ Line 400, svc 0x00030000: GCC 2.95.2 has no swi pattern.
	.include "games/tla/include/edition.inc"
	.include "games/tla/src/system/stub.inc"

	.macro div_nibble shift:req, next:req
	rsbs	r3, r2, r1, lsr #\shift
	bcc	\next
	rsbs	r3, r2, r1, lsr #(\shift + 3)
	orrcs	r0, r0, #(1 << (\shift + 3))
	subcs	r1, r1, r2, lsl #(\shift + 3)
	rsbs	r3, r2, r1, lsr #(\shift + 2)
	orrcs	r0, r0, #(1 << (\shift + 2))
	subcs	r1, r1, r2, lsl #(\shift + 2)
	rsbs	r3, r2, r1, lsr #(\shift + 1)
	orrcs	r0, r0, #(1 << (\shift + 1))
	subcs	r1, r1, r2, lsl #(\shift + 1)
	rsbs	r3, r2, r1, lsr #\shift
	orrcs	r0, r0, #(1 << \shift)
	subcs	r1, r1, r2, lsl #\shift
	.endm

	.section .text,"ax",%progbits
	arm_entry slIWRAMMulFX
	smull	r2, r0, r1, r0
	lsl	r0, r0, #16
	orr	r0, r0, r2, lsr #16
	bx	lr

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

	arm_entry slIWRAMWordsClear
	mov	r2, #0
	arm_entry_fallthrough slIWRAMWordsFill
	push	{r5, r6, r7, r8, r9}
	mov	r3, r2
	mov	r4, r2
	mov	r5, r2
	mov	r6, r2
	mov	r7, r2
	mov	r8, r2
	mov	r9, r2
	ands	ip, r1, #224
	rsb	ip, ip, #224
	add	pc, pc, ip, lsr #3
.L_clear_256:
	.rept	8
	stmia	r0!, {r2, r3, r4, r5, r6, r7, r8, r9}
	.endr
	subs	r1, r1, #0x100
	bpl	.L_clear_256
	ands	r1, r1, #28
	beq	.L_clear_done
.L_clear_word:
	stmia	r0!, {r2}
	subs	r1, r1, #4
	bgt	.L_clear_word
.L_clear_done:
	pop	{r5, r6, r7, r8, r9}
	bx	lr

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

	arm_entry slIWRAMExpandBitRuns
	.ifeq EDITION_INTERNATIONAL
	add	ip, r0, #24
	.else
	add	ip, r0, #28
	.endif
.L_expand_halfword:
	mov	r4, r1
	ldrh	r3, [r0], #2
	bic	r3, r3, #3
	lsls	r3, r3, #17
	bcc	.L_expand_zero
.L_expand_store:
	strb	r2, [r4], #1
.L_expand_shift:
	lsls	r3, r3, #1
	bcs	.L_expand_store
.L_expand_zero:
	add	r4, r4, #1
	bne	.L_expand_shift
	add	r1, r1, #16
	cmp	r0, ip
	bne	.L_expand_halfword
	bx	lr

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

	.arm
.L_signed_divide_neg:
	eor	ip, r0, r1
	movs	r2, r1
	rsbmi	r2, r2, #0
	movs	r1, r0
	rsbmi	r1, r1, #0
	lsrs	r0, ip, #32
	bcc	.L_divide_core
	mov	ip, lr
	bl	.L_divide_core
	rsb	r0, r0, #0
	bx	ip
.L_signed_rem_neg:
	stmfd	sp!, {lr}
	eor	ip, r0, r1
	movs	r2, r1
	rsbmi	r2, r2, #0
	movs	r1, r0
	rsbmi	r1, r1, #0
	mov	r0, #0
	bl	.L_divide_core
	mov	r0, r1
	movs	ip, ip
	rsbmi	r0, r0, #0
	ldmfd	sp!, {lr}
	bx	lr

	arm_entry slIWRAMSignedRemainder
	orrs	r3, r0, r1
	bmi	.L_signed_rem_neg
	arm_entry_fallthrough slIWRAMUnsignedRemainder
	mov	ip, lr
	bl	slIWRAMUnsignedDivide
	mov	r0, r1
	bx	ip

	arm_entry slIWRAMSignedDivide
	orrs	r3, r0, r1
	bmi	.L_signed_divide_neg
	arm_entry_fallthrough slIWRAMUnsignedDivide
	mov	r2, r1
	mov	r1, r0
	mov	r0, #0
.L_divide_core:
	@ The dual-mode word again, with no Thumb caller: the fall-through above
	@ and the bcc and bl to .L_divide_core all run it as andeq.
	arm_entry_fallthrough
	cmp	r2, #0x4000
	bcs	.L_divide_16
	ldr	r3, .L_reciprocal_table
	ldr	r3, [r3, r2, lsl #2]
	umulls	r3, r0, r1, r3
	mulne	r3, r0, r2
	subne	r1, r1, r3
	bxne	lr
	mov	r0, r1
	mov	r1, #0
	bx	lr
.L_reciprocal_table:
	.4byte	SystemReciprocalTable
.L_divide_16:
	div_nibble 16, .L_divide_12
.L_divide_12:
	div_nibble 12, .L_divide_8
.L_divide_8:
	div_nibble 8, .L_divide_4
.L_divide_4:
	div_nibble 4, .L_divide_low
.L_divide_low:
	rsbs	r3, r2, r1
	bxcc	lr
	rsbs	r3, r2, r1, lsr #3
	orrcs	r0, r0, #8
	subcs	r1, r1, r2, lsl #3
	rsbs	r3, r2, r1, lsr #2
	orrcs	r0, r0, #4
	subcs	r1, r1, r2, lsl #2
	rsbs	r3, r2, r1, lsr #1
	orrcs	r0, r0, #2
	subcs	r1, r1, r2, lsl #1
	rsbs	r3, r2, r1
	orrcs	r0, r0, #1
	subcs	r1, r1, r2
	bx	lr

	arm_entry slIWRAMDecompress
	ldrb	r2, [r0], #1
	ldrb	r3, [r0], #1
	orrs	r2, r2, r3, lsl #8
	bxeq	lr
	push	{r5, r6, r7}
	mov	r6, r0
	add	r2, r2, r0
	sub	r2, r2, #2
.L_decompress_flag_reload:
	ldrb	r3, [r2], #1
	orr	r3, r3, #0x100
.L_decompress_flag:
	lsrs	r3, r3, #1
	bcc	.L_decompress_backref
	beq	.L_decompress_flag_reload
	ldrb	r4, [r0], #1
	subs	r5, r4, #223
	addhi	r1, r1, r5
	strbls	r4, [r1], #1
	b	.L_decompress_flag
.L_decompress_backref:
	ldrb	r4, [r2], #1
	ldrb	ip, [r2], #1
	orrs	r4, ip, r4, lsl #8
	beq	.L_decompress_done
	bic	ip, r4, #0xf000
	sub	ip, r6, ip
	lsrs	r4, r4, #12
	ldrbeq	r4, [r2], #1
	addeq	r4, r4, #16
	add	r4, r4, #1
.L_decompress_copy:
	ldrb	r5, [ip], #1
	subs	r7, r5, #223
	addhi	r1, r1, r7
	strbls	r5, [r1], #1
	subs	r4, r4, #1
	bpl	.L_decompress_copy
	b	.L_decompress_flag
.L_decompress_done:
	pop	{r5, r6, r7}
	mov	r0, #0
	bx	lr

	arm_entry slIWRAMWordsCopy
	push	{r5, r6, r7, r8, r9}
	ands	ip, r2, #224
	rsb	ip, ip, #240
	add	pc, pc, ip, lsr #2
.L_copy_block:
	.rept	8
	ldm	r1!, {r3, r4, r5, r6, r7, r8, r9, ip}
	stmia	r0!, {r3, r4, r5, r6, r7, r8, r9, ip}
	.endr
	subs	r2, r2, #0x100
	bpl	.L_copy_block
	ands	r2, r2, #28
	beq	.L_copy_done
.L_copy_word:
	ldm	r1!, {r3}
	stmia	r0!, {r3}
	subs	r2, r2, #4
	bgt	.L_copy_word
.L_copy_done:
	pop	{r5, r6, r7, r8, r9}
	bx	lr

	.arm
	.global slHalt
slHalt:
	svc	0x00030000
	b	slHalt
