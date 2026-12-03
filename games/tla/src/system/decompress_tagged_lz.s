@ Relocatable ARM decompressors and resource transfer/patch helpers copied into
@ IWRAM (`slDecompressTaggedLZArm`, `slDecompressMoveToFrontLZCommands`,
@ `slResourceExecuteTransfer`, `slResourcePatchThumbBranch`).
@ Each Thumb entry is arm_entry's bx pc (stub.inc); the reasons below are for the ARM bodies.
@ slResourcePatchThumbBranch patches Thumb BL instructions in place.
@ Why slDecompressTaggedLZArmCode is assembly:
@ Line 43, bcs, reads the carry of lsrs r2, r2, #1 (line 42): GCC 2.95.2 sets flags from a shift
@ only in its CC_NOOV mode, which it tests by eq, ne, mi or pl.
@ Why slDecompressMoveToFrontLZCommandsCode is assembly:
@ Line 229, add pc, r9, r8, lsl #5: GCC 2.95.2 adds into pc only for -fpic. The 32-byte .Ltake slots
@ it enters are part of it.
@ Why slResourceExecuteTransferCode is assembly:
@ Line 455, ldm r0!, {r2, r3, r4}: GCC 2.95.2 writes back only lists that start at r0, and
@ register pairs.
@ Why slResourcePatchThumbBranch is assembly:
@ Line 486, push {r5, r6}: GCC 2.95.2 always pushes lr with saved registers.
	.include "games/tla/src/system/stub.inc"
	.include "games/tla/src/system/move_to_front.inc"

	.section .text,"ax",%progbits
	arm_entry slDecompressTaggedLZArmCode, slDecompressTaggedLZArm
	push	{r5, r6, r7, r9, lr}
	ldrb	r2, [r0], #1
	cmp	r2, #0
	bne	.Lnot_type0
	sub	r1, r1, #1
	add	r9, r1, #33
	ands	r2, r0, #1
	lsl	r4, r2, #3
	ldrbne	r2, [r0], #1
	subs	r4, r4, #16
	blmi	.Ltype0_refill
	b	.Ltype0_next
.Ltype0_literal:
	strb	r2, [r1, #1]!
	lsr	r2, r2, #8
	subs	r4, r4, #9
	ldrhmi	r3, [r0], #2
	addmi	r4, r4, #16
	orrmi	r2, r2, r3, lsl r4
.Ltype0_next:
	lsrs	r2, r2, #1
	bcs	.Ltype0_literal
	lsrs	r2, r2, #1
	bcc	.Ltype0_length_2
	lsrs	r2, r2, #1
	bcc	.Ltype0_length_3
	lsrs	r2, r2, #1
	bcc	.Ltype0_length_4
	lsrs	r2, r2, #1
	bcc	.Ltype0_length_5
	lsrs	r2, r2, #1
	bcs	.Ltype0_length_8_to_10
	lsrs	r2, r2, #1
	bcc	.Ltype0_length_6
	subs	r4, r4, #7
	mov	r5, #7
	bpl	.Ltype0_distance
	blmi	.Ltype0_refill_to_distance
.Ltype0_length_8_to_10:
	ands	r5, r2, #3
	lsr	r2, r2, #2
	beq	.Ltype0_length_11_up
	add	r5, r5, #7
	subs	r4, r4, #8
	bpl	.Ltype0_distance
	blmi	.Ltype0_refill_to_distance
.Ltype0_length_11_up:
	ands	r5, r2, #127
	beq	.Ltype0_end
	add	r5, r5, #10
	lsr	r2, r2, #7
	subs	r4, r4, #15
	bpl	.Ltype0_distance
	blmi	.Ltype0_refill_to_distance
.Ltype0_length_3:
	subs	r4, r4, #3
	mov	r5, #3
	b	.Ltype0_distance
.Ltype0_length_4:
	subs	r4, r4, #4
	mov	r5, #4
	bpl	.Ltype0_distance
	blmi	.Ltype0_refill_to_distance
.Ltype0_length_5:
	subs	r4, r4, #5
	mov	r5, #5
	bpl	.Ltype0_distance
	blmi	.Ltype0_refill_to_distance
.Ltype0_length_6:
	subs	r4, r4, #7
	mov	r5, #6
	bpl	.Ltype0_distance
	blmi	.Ltype0_refill_to_distance
.Ltype0_length_2:
	subs	r4, r4, #2
	mov	r5, #2
.Ltype0_distance:
	lsrs	r2, r2, #1
	bcc	.Ltype0_distance_long
	and	r6, r2, #31
	subs	r4, r4, #6
	lsr	r2, r2, #5
.Ltype0_copy:
	ldrhmi	r3, [r0], #2
	addmi	r4, r4, #16
	orrmi	r2, r2, r3, lsl r4
	lsrs	r5, r5, #1
	ldrbcs	r7, [r1, -r6]
	strbcs	r7, [r1, #1]!
.Ltype0_copy_pair:
	ldrb	r7, [r1, -r6]
	strb	r7, [r1, #1]!
	ldrb	r7, [r1, -r6]
	strb	r7, [r1, #1]!
	subs	r5, r5, #1
	bne	.Ltype0_copy_pair
	b	.Ltype0_next
.Ltype0_distance_long:
	sub	r6, r1, r9
	cmp	r6, #0x800
	bcc	.Ltype0_distance_bits
	ror	r6, r2, #12
	lsr	r2, r2, #12
	lsr	r6, r6, #20
	add	r6, r6, #32
	subs	r4, r4, #13
	b	.Ltype0_copy
.Ltype0_distance_bits:
	mov	r7, #11
	lsls	r6, r6, #22
	bcs	.Ltype0_distance_read
	.rept	10
	sub	r7, r7, #1
	lsls	r6, r6, #1
	bcs	.Ltype0_distance_read
	.endr
	sub	r7, r7, #1
.Ltype0_distance_read:
	mov	r6, #1
	rsb	r6, r6, r6, lsl r7
	and	r6, r2, r6
	add	r6, r6, #32
	lsr	r2, r2, r7
	sub	r4, r4, #1
	subs	r4, r4, r7
	b	.Ltype0_copy
.Ltype0_refill_to_distance:
	adr	lr, .Ltype0_distance
.Ltype0_refill:
	ldrh	r3, [r0], #2
	add	r4, r4, #16
	orr	r2, r2, r3, lsl r4
	bx	lr
.Ltype0_end:
	sub	r9, r9, #33
.Ldecode_done:
	sub	r0, r1, r9
	pop	{r5, r6, r7, r9, lr}
	bx	lr
.Lnot_type0:
	cmp	r2, #1
	beq	.Ltype1
	sub	r9, r1, #4
	b	.Ldecode_done
.Ltype1:
	mov	r9, r1
.Ltype1_flags:
	ldrb	lr, [r0], #1
	mov	r3, #0x1000000
	orrs	lr, r3, lr, lsl #25
	bcs	.Ltype1_match
.Ltype1_literal:
	ldrb	r3, [r0], #1
	strb	r3, [r1], #1
.Ltype1_next_flag:
	lsls	lr, lr, #1
	bcc	.Ltype1_literal
	beq	.Ltype1_flags
.Ltype1_match:
	ldrb	r3, [r0], #1
	ldrb	r4, [r0], #1
	and	r2, r3, #240
	orr	r2, r4, r2, lsl #4
	ands	r3, r3, #15
	beq	.Ltype1_match_long
.Ltype1_copy:
	ldrb	r4, [r1, -r2]
	strb	r4, [r1], #1
	subs	r3, r3, #1
	bne	.Ltype1_copy
	ldrb	r4, [r1, -r2]
	strb	r4, [r1], #1
	b	.Ltype1_next_flag
.Ltype1_match_long:
	movs	r2, r2
	beq	.Ldecode_done
	ldrb	r3, [r0], #1
	add	r3, r3, #16
	b	.Ltype1_copy
	.global slDecompressTaggedLZCodeSize
	.set slDecompressTaggedLZCodeSize, . - slDecompressTaggedLZArmCode

	arm_entry slDecompressMoveToFrontLZCommandsCode, slDecompressMoveToFrontLZCommands
	ldrb	r2, [r0], #1
	cmp	r2, #2
	movne	r0, #4
	bxne	lr
	push	{r5, r6, r7, r8, r9, sl, fp, lr}
	adr	ip, .Ltype2_nibble_list
	ldm	ip, {sl, fp}
	mov	ip, #15
	sub	r1, r1, #1
	add	r9, r1, #33
	ands	r2, r0, #1
	lsl	r4, r2, #3
	ldrbne	r2, [r0], #1
	subs	r4, r4, #16
	blmi	.Ltype2_refill
	b	.Ltype2_loop
.Ltype2_nibble_list:
	.4byte	0xfedcba98
	.4byte	0x76543210

.Ltype2_literal_4bit:
	and	r8, r2, #15
	adr	r9, .Ltake_0
	mov	lr, pc
	add	pc, r9, r8, lsl #5
	mov	r5, r8
	and	r8, r2, #240
	adr	r9, .Ltake_0
	mov	lr, pc
	add	pc, r9, r8, lsl #1
	orr	r5, r5, r8, lsl #4
	lsr	r2, r2, #8
	subs	r4, r4, #11
	blmi	.Ltype2_refill
	b	.Ltype2_literal_store
.Ltype2_literal_3bit:
	lsrs	r2, r2, #1
	bcc	.Ltype2_literal_4bit
	and	r8, r2, #7
	adr	r9, .Ltake_0
	mov	lr, pc
	add	pc, r9, r8, lsl #5
	mov	r5, r8
	and	r8, r2, #56
	adr	r9, .Ltake_0
	mov	lr, pc
	add	pc, r9, r8, lsl #2
	orr	r5, r5, r8, lsl #4
	lsr	r2, r2, #6
	subs	r4, r4, #9
	blmi	.Ltype2_refill
	b	.Ltype2_literal_store
.Ltype2_literal:
	push	{r5, r9}
	lsrs	r2, r2, #1
	bcc	.Ltype2_literal_3bit
	and	r8, r2, #3
	adr	r9, .Ltake_0
	mov	lr, pc
	add	pc, r9, r8, lsl #5
	mov	r5, r8
	and	r8, r2, #12
	adr	r9, .Ltake_0
	mov	lr, pc
	add	pc, r9, r8, lsl #3
	orr	r5, r5, r8, lsl #4
	lsr	r2, r2, #4
	subs	r4, r4, #6
	blmi	.Ltype2_refill
.Ltype2_literal_store:
	strb	r5, [r1, #1]!
	pop	{r5, r9}
.Ltype2_loop:
	lsrs	r2, r2, #1
	bcs	.Ltype2_literal
	lsrs	r2, r2, #1
	bcc	.Ltype2_length_2
	lsrs	r2, r2, #1
	bcc	.Ltype2_length_3
	lsrs	r2, r2, #1
	bcc	.Ltype2_length_4
	lsrs	r2, r2, #1
	bcc	.Ltype2_length_5
	lsrs	r2, r2, #1
	bcs	.Ltype2_length_8_to_10
	lsrs	r2, r2, #1
	bcc	.Ltype2_length_6
	subs	r4, r4, #7
	mov	r5, #6
	bpl	.Ltype2_distance
	blmi	.Ltype2_refill_to_distance
.Ltype2_length_8_to_10:
	ands	r5, r2, #3
	lsr	r2, r2, #2
	beq	.Ltype2_length_11_up
	add	r5, r5, #6
	subs	r4, r4, #8
	bpl	.Ltype2_distance
	blmi	.Ltype2_refill_to_distance
.Ltype2_length_11_up:
	ands	r5, r2, #127
	beq	.Ltype2_end
	add	r5, r5, #9
	lsr	r2, r2, #7
	subs	r4, r4, #15
	bpl	.Ltype2_distance
	blmi	.Ltype2_refill_to_distance
.Ltype2_length_3:
	subs	r4, r4, #3
	mov	r5, #2
	b	.Ltype2_distance
.Ltype2_length_4:
	subs	r4, r4, #4
	mov	r5, #3
	bpl	.Ltype2_distance
	blmi	.Ltype2_refill_to_distance
.Ltype2_length_5:
	subs	r4, r4, #5
	mov	r5, #4
	bpl	.Ltype2_distance
	blmi	.Ltype2_refill_to_distance
.Ltype2_length_6:
	subs	r4, r4, #7
	mov	r5, #5
	bpl	.Ltype2_distance
	blmi	.Ltype2_refill_to_distance
.Ltype2_length_2:
	subs	r4, r4, #2
	mov	r5, #1
.Ltype2_distance:
	lsrs	r2, r2, #1
	bcc	.Ltype2_distance_long
	and	r6, r2, #31
	subs	r4, r4, #6
	lsr	r2, r2, #5
.Ltype2_copy:
	blmi	.Ltype2_refill
	ldrb	r7, [r1, -r6]
	strb	r7, [r1, #1]!
.Ltype2_copy_byte:
	ldrb	r7, [r1, -r6]
	strb	r7, [r1, #1]!
	subs	r5, r5, #1
	beq	.Ltype2_loop
	ldrb	r7, [r1, -r6]
	strb	r7, [r1, #1]!
	subs	r5, r5, #1
	bne	.Ltype2_copy_byte
	b	.Ltype2_loop
.Ltype2_distance_long:
	sub	r6, r1, r9
	cmp	r6, #0x800
	bcc	.Ltype2_distance_bits
	ror	r6, r2, #12
	lsr	r2, r2, #12
	lsr	r6, r6, #20
	add	r6, r6, #32
	subs	r4, r4, #13
	b	.Ltype2_copy
.Ltype2_distance_bits:
	mov	r7, #11
	lsls	r6, r6, #22
	bcs	.Ltype2_distance_read
	.rept	10
	sub	r7, r7, #1
	lsls	r6, r6, #1
	bcs	.Ltype2_distance_read
	.endr
	sub	r7, r7, #1
.Ltype2_distance_read:
	mov	r6, #1
	rsb	r6, r6, r6, lsl r7
	and	r6, r2, r6
	add	r6, r6, #32
	lsr	r2, r2, r7
	sub	r4, r4, #1
	subs	r4, r4, r7
	b	.Ltype2_copy
.Ltype2_refill_to_distance:
	adr	lr, .Ltype2_distance
.Ltype2_refill:
	ldrh	r3, [r0], #2
	add	r4, r4, #16
	orr	r2, r2, r3, lsl r4
	bx	lr
.Ltype2_end:
	sub	r9, r9, #33
	sub	r0, r1, r9
	pop	{r5, r6, r7, r8, r9, sl, fp, lr}
	bx	lr

@ 16 fixed-size 32-byte MTF code slots (nops pad after bx lr or b).
.Ltake_0:
	and	r8, ip, fp
	bx	lr
	.rept	6
	nop
	.endr
.Ltake_1:
	mtf_take_low 1, fp, r8, r9, ip, pad=3
.Ltake_2:
	mtf_take_low 2, fp, r8, r9, ip, pad=3
.Ltake_3:
	mtf_take_low 3, fp, r8, r9, ip, pad=3
.Ltake_4:
	mtf_take_low 4, fp, r8, r9, ip, pad=3
.Ltake_5:
	mtf_take_low 5, fp, r8, r9, ip, pad=3
.Ltake_6:
	mtf_take_low 6, fp, r8, r9, ip, pad=3
.Ltake_7:
	ror	fp, fp, #28
	and	r8, ip, fp
	bx	lr
	.rept	5
	nop
	.endr
.Ltake_8:
	and	r8, ip, sl
	bic	r9, sl, #15
.Lpush_front:
	orr	sl, r9, fp, lsr #28
	orr	fp, r8, fp, lsl #4
	bx	lr
	.rept	3
	nop
	.endr
.Ltake_9:
	mtf_take_high 9, sl, r8, r9, ip, .Lpush_front, pad=3
.Ltake_10:
	mtf_take_high 10, sl, r8, r9, ip, .Lpush_front, pad=3
.Ltake_11:
	mtf_take_high 11, sl, r8, r9, ip, .Lpush_front, pad=3
.Ltake_12:
	mtf_take_high 12, sl, r8, r9, ip, .Lpush_front, pad=3
.Ltake_13:
	mtf_take_high 13, sl, r8, r9, ip, .Lpush_front, pad=3
.Ltake_14:
	mtf_take_high 14, sl, r8, r9, ip, .Lpush_front, pad=3
.Ltake_15:
	and	r8, ip, sl, lsr #28
	lsl	r9, sl, #4
	b	.Lpush_front
	.global slDecompressMoveToFrontLZCommandsEnd
slDecompressMoveToFrontLZCommandsEnd:

	arm_entry slResourceExecuteTransferCode, slResourceExecuteTransfer
	stmfd	sp!, {r5}
	add	r0, r0, #4
.Ltransfer_next:
	ldm	r0!, {r2, r3, r4}
	ands	ip, r4, #0x30000
	beq	.Ltransfer_dma
	tst	r4, #0xc0000
	beq	.Ltransfer_store
	cmp	ip, #0x20000
	ldrbcc	r5, [r3]
	ldrheq	r5, [r3]
	ldrgt	r5, [r3]
	tst	r4, #0x40000
	orrne	r2, r5, r2
	biceq	r2, r5, r2
.Ltransfer_store:
	cmp	ip, #0x20000
	strbcc	r2, [r3]
	strheq	r2, [r3]
	strgt	r2, [r3]
.Ltransfer_count:
	subs	r1, r1, #1
	bgt	.Ltransfer_next
	ldmfd	sp!, {r5}
	bx	lr
.Ltransfer_dma:
	mov	ip, #0x4000000
	add	ip, ip, #212
	stm	ip, {r2, r3, r4}
	b	.Ltransfer_count
	.global slResourceExecuteTransferCodeSize
	.set slResourceExecuteTransferCodeSize, . - slResourceExecuteTransferCode

	arm_entry slResourcePatchThumbBranch
	push	{r5, r6}
	add	r1, r1, r1
	add	r2, r0, r1
	add	r0, r0, #2
	mov	r6, r0
	mov	r4, #31
	mov	r5, #30
.Lpatch_scan:
	cmp	r0, r2
	bcs	.Lpatch_done
	ldrh	ip, [r0], #2
	cmp	r4, ip, lsr #11
	bne	.Lpatch_scan
	ldrh	r3, [r0, #-4]
	cmp	r5, r3, lsr #11
	bne	.Lpatch_scan
	bic	ip, ip, #0xf800
	bic	r3, r3, #0xf800
	orr	ip, ip, r3, lsl #11
	lsl	ip, ip, #1
	sub	r3, r0, r6
	sub	ip, ip, r3
	lsr	r3, ip, #12
	bic	r3, r3, #0xf800
	orr	r3, r3, #0xf000
	lsr	ip, ip, #1
	orr	ip, ip, #0xf800
	strh	r3, [r0, #-4]
	strh	ip, [r0, #-2]
	b	.Lpatch_scan
.Lpatch_done:
	pop	{r5, r6}
	bx	lr
	.global slResourcePatchThumbBranchCodeSize
	.set slResourcePatchThumbBranchCodeSize, . - slResourcePatchThumbBranch
