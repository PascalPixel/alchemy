@ The IRQ dispatcher, which restores SPSR and the CPU modes, and in DE and ES the stop on a pulled
@ cartridge (`slStopOnGamePakRemoved`), linked in ROM after the heap's fast paths (sl_memfast.s).
@ Why slIWRAMIRQMain is assembly:
@ Line 32, mrs r0, SPSR: GCC 2.95.2 has no msr or mrs pattern; its .L_irq_return also has
@ mrs r3, CPSR (line 62).
@ Why IwramIrqModeWord is assembly:
@ Line 67, msr CPSR_fc, r3: GCC 2.95.2 has no msr or mrs pattern.
@ Why slStopOnGamePakRemoved is assembly:
@ Line 96, bne .L_gamepak_stop, its last instruction: when (IE & IF & 0x2000) is zero it falls into
@ the next object, Thumb slInit, while the CPU is still in ARM mode. GCC 2.95.2 ends a function
@ with a return, and one declared noreturn that can still return with bl abort.
@ Only DE and ES contain these eight ARM instructions, with no pool; The Lost
@ Age keeps this routine, after a halt loop, in every edition.
.syntax unified
.text
	.arm
	.balign 4

@ Test one IRQ bit in r1 and load its handler from IrqHandlers (linked
@ immediately after this section at `.L_irq_handlers`).
.macro irq_check mask, slot
	ands	r0, r1, #\mask
	ldrne	ip, .L_irq_handlers + (\slot * 4)
	bne	.L_irq_dispatch
.endm

	.global slIWRAMIRQMain
slIWRAMIRQMain:
	mov	r3, #0x04000000
	ldr	r2, [r3, #0x200]!
	ldrh	r1, [r3, #8]
	mrs	r0, SPSR
	push	{r0, r1, r2, r3, r4, r5, lr}
	mov	r0, #1
	strh	r0, [r3, #8]
	and	r1, r2, r2, lsr #16
	irq_check 0x0002, 1		@ HBlank
	irq_check 0x0001, 0		@ VBlank
	irq_check 0x0004, 2		@ VCount
	irq_check 0x0040, 6		@ Timer3
	irq_check 0x0080, 7		@ Serial
	irq_check 0x0010, 4		@ Timer1
	irq_check 0x0020, 5		@ Timer2
	irq_check 0x1000, 12		@ Keypad
	ands	r0, r1, #0x2000		@ GamePak
	ldr	ip, .L_irq_handlers + (13 * 4)
.L_irq_dispatch:
	strh	r0, [r3, #2]
	mov	r1, #0x20c0
	bic	r2, r2, r0
	and	r1, r1, r2
	strh	r1, [r3]
	mrs	r3, CPSR
	bic	r3, r3, #0xdf
	orr	r3, r3, #0x1f
	msr	CPSR_fc, r3
	mov	r5, lr
	adr	lr, .L_irq_return
	bx	ip
.L_irq_return:
	mov	lr, r5
	mrs	r3, CPSR
	bic	r3, r3, #0xdf
	.global IwramIrqModeWord
IwramIrqModeWord:
	orr	r3, r3, #0x92
	msr	CPSR_fc, r3
	pop	{r0, r1, r2, r3, r4, r5, lr}
	strh	r2, [r3]
	strh	r1, [r3, #8]
	msr	SPSR_fc, r0
	bx	lr
.L_irq_handlers:			@ IrqHandlers in irq_table.o(.data)

	.ifdef TBS_EDITION_DE
	.set GAMEPAK_STOP, 1
	.endif
	.ifdef TBS_EDITION_ES
	.set GAMEPAK_STOP, 1
	.endif
	.ifdef GAMEPAK_STOP
.section .text.gamepak_stop,"ax",%progbits
@ On a cartridge interrupt, stop the sound and halt.
	.balign 4
	.arm
	.global slStopOnGamePakRemoved
slStopOnGamePakRemoved:
	mov	ip, #0x04000000
	add	r3, ip, #0x200
	ldr	r2, [r3]
	and	r1, r2, r2, lsr #16
	mov	r2, #0
	ands	r0, r1, #0x2000
	strbne	r0, [r3, #-0x17c]
.L_gamepak_stop:
	bne	.L_gamepak_stop
	.endif
