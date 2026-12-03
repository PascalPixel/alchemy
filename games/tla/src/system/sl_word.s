@ Word fill and copy, resident in IWRAM (`slIWRAMWordsClear`, `slIWRAMWordsFill`,
@ `slIWRAMWordsCopy`), each a section of its own, linked where the ROM has it.
@ Each Thumb entry is the bx pc of arm_entry or arm_entry_fallthrough (stub.inc); the reasons
@ below are for the ARM bodies.
@ Why slIWRAMWordsClear is assembly:
@ Line 16, mov r2, #0, its last instruction, falls into slIWRAMWordsFill (line 17): GCC 2.95.2
@ ends a function with a return, or bl abort where a noreturn function can return.
@ Why slIWRAMWordsFill is assembly:
@ Line 28, add pc, pc, ip, lsr #3: GCC 2.95.2 adds into pc only for -fpic.
@ Why slIWRAMWordsCopy is assembly:
@ Line 50, add pc, pc, ip, lsr #2: GCC 2.95.2 adds into pc only for -fpic.
	.include "games/tla/src/system/stub.inc"

	.section .text.fill,"ax",%progbits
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

	.section .text.copy,"ax",%progbits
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
