@ Resident IWRAM math, fill, matrix, division, and sprite-decompression
@ routines (`syIWRAMMulFXReturnIp` through `syIWRAMDecompress`).
@
@ Why syIWRAMMulFX is assembly:
@ smull r2, r0, r1, r0 puts the low half in r2 and the high half in r0.
@ mulsidi3 writes a DI register pair, RdHi = RdLo + 1, earlyclobbered and so
@ apart from both inputs; here RdHi is r0, not r3, and is also an input. So
@ this multiply did not come from mulsidi3. smulsi3_highpart can emit this
@ same smull, but its low half is a dead scratch, and orr r0, r0, r2, lsr #16
@ reads it. This proves a hand-written multiply, not by itself a hand-written
@ file: the function has no other tell, since its four instructions are a
@ frameless leaf that reuses the argument registers, as compiled code also may.
@ Why syIWRAMMulFXReturnIp is assembly:
@ the same multiply, then add ip, ip, #1 and bx ip return through ip, a
@ register no procedure-call standard returns through.
@ Why syIWRAMDivFX is assembly:
@ smull r3, r0, r4, r0 leaves both halves live in nonconsecutive r3/r0, and
@ orr r0, r0, r3, lsr #14 reads both. The DI multiply patterns need RdHi =
@ RdLo + 1; smulsi3_highpart leaves its low half dead.
@ Why syIWRAMWordsClear and syIWRAMWordsFill are assembly:
@ push saves r5-r9 without lr, and the computed add pc, pc, ip, lsr #3 enters
@ the unrolled store body partway; syIWRAMWordsClear falls through into
@ syIWRAMWordsFill.
@ Why syIWRAMSquart is assembly:
@ movs r1, r0 copies and tests without a shift. The compilers' copy-and-test
@ (*movsi_compare0) is subs r1, r0, #0; a register-to-register movs comes only
@ with a shift.
@ Secondary: the sign exit that follows is bxmi lr. *movsi_compare0 sets plain
@ CC, where a signed < 0 test is lt; mi is the CC_NOOV spelling, which a
@ copy-and-test never has.
@ Why syIWRAMExpandBitRuns is assembly:
@ bcc and bcs consume the carry set by lsls r3 in the bit-run loop.
@ Why syIWRAMTransformVector and syIWRAMMultiMatrix are assembly:
@ fp is a product high half rather than a frame pointer; stmia writes
@ arithmetic-transformed vectors, not compiler block-copy data.
@ Secondary: both read CurrentMatrix, data placed inside this code, through a
@ pc-relative adr.
@ Why syIWRAMSignedDivide to syIWRAMUnsignedDivide are assembly:
@ the signed wrappers copy and test with unshifted movs (movs r2, r1), and
@ syIWRAMSignedDivide and syIWRAMUnsignedRemainder return through ip
@ (mov ip, lr ... bx ip). The core returns the quotient in r0 and the
@ remainder in r1; the remainder wrappers read that second result
@ (mov r0, r1), a custom internal linkage. lsrs r0, ip, #32 / bcc branches on
@ the carry of the shift, the sign bit of eor ip, r0, r1.
@ Why syIWRAMDecompress is assembly:
@ push saves r5/r6/r7 without lr, and bcc consumes the carry of
@ lsrs r3, r3, #1.
	.include "games/tbs/include/edition.inc"
.syntax unified
.text
	.arm

.macro div_step shift
	rsbs	r3, r2, r1, lsr #\shift
	orrcs	r0, r0, #(1 << \shift)
	subcs	r1, r1, r2, lsl #\shift
.endm

.macro div_nibble shift, skip_label
	rsbs	r3, r2, r1, lsr #\shift
	bcc	\skip_label
	div_step (\shift + 3)
	div_step (\shift + 2)
	div_step (\shift + 1)
	div_step \shift
.endm

	.global syIWRAMMulFXReturnIp
syIWRAMMulFXReturnIp:
	smull	r2, r0, r1, r0
	lsl	r0, r0, #16
	orr	r0, r0, r2, lsr #16
	add	ip, ip, #1
	bx	ip

	.global syIWRAMMulFX
syIWRAMMulFX:
	smull	r2, r0, r1, r0
	lsl	r0, r0, #16
	orr	r0, r0, r2, lsr #16
	bx	lr

	.global syIWRAMDivFX
syIWRAMDivFX:
	stmfd	sp!, {lr}
	mov	r4, r1
	mov	r1, r0
	mov	r0, #0x40000000
	bl	syIWRAMSignedDivide
	smull	r3, r0, r4, r0
	ldmfd	sp!, {lr}
	lsl	r0, r0, #18
	orr	r0, r0, r3, lsr #14
	bx	lr

	.global syIWRAMWordsClear
syIWRAMWordsClear:
	mov	r2, #0
	.global syIWRAMWordsFill
syIWRAMWordsFill:
	push	{r5, r6, r7, r8, r9}
	mov	r3, r2
	mov	r4, r2
	mov	r5, r2
	mov	r6, r2
	mov	r7, r2
	mov	r8, r2
	mov	r9, r2
	ands	ip, r1, #0xe0
	rsb	ip, ip, #0xe0
	add	pc, pc, ip, lsr #3
.L_clear_256:
	.rept	8
	stmia	r0!, {r2, r3, r4, r5, r6, r7, r8, r9}
	.endr
	subs	r1, r1, #256
	bpl	.L_clear_256
	ands	r1, r1, #0x1c
	beq	.L_clear_done
.L_clear_word:
	stmia	r0!, {r2}
	subs	r1, r1, #4
	bgt	.L_clear_word
.L_clear_done:
	pop	{r5, r6, r7, r8, r9}
	bx	lr

	.global syIWRAMSquart
syIWRAMSquart:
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

	.global syIWRAMExpandBitRuns
syIWRAMExpandBitRuns:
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

	.global syIWRAMTransformVector
syIWRAMTransformVector:
	push	{r5, r6, r7, r8, r9, sl, fp, lr}
	ldm	r0, {r2, r3, r4}
	adr	r0, .L_current_matrix
	ldmia	r0!, {r5, r6, r7}
	smull	r8, r9, r2, r5
	smull	sl, fp, r2, r6
	smull	ip, lr, r2, r7
	ldmia	r0!, {r5, r6, r7}
	smlal	r8, r9, r3, r5
	smlal	sl, fp, r3, r6
	smlal	ip, lr, r3, r7
	ldmia	r0!, {r5, r6, r7}
	smlal	r8, r9, r4, r5
	smlal	sl, fp, r4, r6
	smlal	ip, lr, r4, r7
	lsr	r8, r8, #16
	orr	r8, r8, r9, lsl #16
	lsr	sl, sl, #16
	orr	sl, sl, fp, lsl #16
	lsr	ip, ip, #16
	orr	ip, ip, lr, lsl #16
	ldmia	r0!, {r5, r6, r7}
	add	r5, r5, r8
	add	r6, r6, sl
	add	r7, r7, ip
	stmia	r1!, {r5, r6, r7}
	pop	{r5, r6, r7, r8, r9, sl, fp, lr}
	bx	lr

	.global syIWRAMMultiMatrix
syIWRAMMultiMatrix:
	push	{r5, r6, r7, r8, r9, sl, fp, lr}
	sub	sp, sp, #36
	mov	r4, sp
.L_matrix_row:
	adr	r1, .L_current_matrix
	ldmia	r0!, {r2, r3}
	ldmia	r1!, {r5, r6, r7}
	smull	r8, r9, r5, r2
	smull	sl, fp, r6, r2
	smull	ip, lr, r7, r2
	ldmia	r1!, {r5, r6, r7}
	smlal	r8, r9, r5, r3
	smlal	sl, fp, r6, r3
	smlal	ip, lr, r7, r3
	ldmia	r1!, {r5, r6, r7}
	ldr	r2, [r0], #4
	smlal	r8, r9, r5, r2
	smlal	sl, fp, r6, r2
	smlal	ip, lr, r7, r2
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
	ldmia	r1!, {r5, r6, r7}
	add	ip, ip, r7
	add	fp, sl, r6
	add	sl, r8, r5
	pop	{r0, r2, r3, r4, r5, r6, r7, r8, r9}
	stmdb	r1, {r0, r2, r3, r4, r5, r6, r7, r8, r9, sl, fp, ip}
	pop	{r5, r6, r7, r8, r9, sl, fp, lr}
	bx	lr

	.global CurrentMatrix
.L_current_matrix:
CurrentMatrix:
	.4byte	1 << 16, 0, 0, 0
	.4byte	1 << 16, 0, 0, 0
	.4byte	1 << 16, 0, 0, 0

	.global syIWRAMSignedDivide
syIWRAMSignedDivide:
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

	.global syIWRAMSignedRemainder
syIWRAMSignedRemainder:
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

	.global syIWRAMUnsignedRemainder
syIWRAMUnsignedRemainder:
	mov	ip, lr
	bl	syIWRAMUnsignedDivide
	mov	r0, r1
	bx	ip

	.global syIWRAMUnsignedDivide
syIWRAMUnsignedDivide:
	mov	r2, r1
	mov	r1, r0
	mov	r0, #0
.L_divide_core:
	div_nibble 28, .L_divide_24
.L_divide_24:
	div_nibble 24, .L_divide_20
.L_divide_20:
	div_nibble 20, .L_divide_16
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
	div_step 3
	div_step 2
	div_step 1
	rsbs	r3, r2, r1
	orrcs	r0, r0, #1
	subcs	r1, r1, r2
	bx	lr

	.global syIWRAMDecompress
syIWRAMDecompress:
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
