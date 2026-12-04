@ The IRQ dispatcher, which restores SPSR and the CPU modes, and in DE and ES an unused stop on a
@ pulled cartridge (`slStopOnGamePakRemoved`), after the heap's fast paths (sl_memfast.s) in ROM.
@ Why slIWRAMIRQMain is assembly:
@ Line 33, mrs r0, SPSR: GCC 2.95.2 has no msr or mrs pattern; its .L_irq_return also has
@ mrs r3, CPSR (line 63).
@ Why IwramIrqModeWord is assembly:
@ Line 68, msr CPSR_fc, r3: GCC 2.95.2 has no msr or mrs pattern.
@ Why slStopOnGamePakRemoved is assembly:
@ Line 97, bne .L_gamepak_stop, its last instruction: when (IE & IF & 0x2000) is zero it falls into
@ the next object, Thumb slInit, while the CPU is still in ARM mode. GCC 2.95.2 ends a function
@ with a return, and one declared noreturn that can still return with bl abort.
@ Only DE and ES contain these eight ARM instructions, with no pool; The Lost
@ Age keeps this routine, after a halt loop, in every edition.
.syntax unified
	.include "games/common/sdk/hardware.inc"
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
	mov	r3, #REG_BASE
	ldr	r2, [r3, #OFFSET_REG_IE]!
	ldrh	r1, [r3, #OFFSET_REG_IME - OFFSET_REG_IE]
	mrs	r0, SPSR
	push	{r0, r1, r2, r3, r4, r5, lr}
	mov	r0, #1
	strh	r0, [r3, #OFFSET_REG_IME - OFFSET_REG_IE]
	and	r1, r2, r2, lsr #16
	irq_check IRQ_HBLANK, 1
	irq_check IRQ_VBLANK, 0
	irq_check IRQ_VCOUNT, 2
	irq_check IRQ_TIMER3, 6
	irq_check IRQ_SERIAL, 7
	irq_check IRQ_TIMER1, 4
	irq_check IRQ_TIMER2, 5
	irq_check IRQ_KEYPAD, 12
	ands	r0, r1, #IRQ_GAMEPAK
	ldr	ip, .L_irq_handlers + (13 * 4)
.L_irq_dispatch:
	strh	r0, [r3, #OFFSET_REG_IF - OFFSET_REG_IE]
	mov	r1, #IRQ_GAMEPAK | IRQ_SERIAL | IRQ_TIMER3
	bic	r2, r2, r0
	and	r1, r1, r2
	strh	r1, [r3]
	mrs	r3, CPSR
	bic	r3, r3, #PSR_INT_AND_MODE_MASK
	orr	r3, r3, #PSR_SYS_MODE
	msr	CPSR_fc, r3
	mov	r5, lr
	adr	lr, .L_irq_return
	bx	ip
.L_irq_return:
	mov	lr, r5
	mrs	r3, CPSR
	bic	r3, r3, #PSR_INT_AND_MODE_MASK
	.global IwramIrqModeWord
IwramIrqModeWord:
	orr	r3, r3, #PSR_IRQ_DISABLE | PSR_IRQ_MODE
	msr	CPSR_fc, r3
	pop	{r0, r1, r2, r3, r4, r5, lr}
	strh	r2, [r3]
	strh	r1, [r3, #OFFSET_REG_IME - OFFSET_REG_IE]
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
	mov	ip, #REG_BASE
	add	r3, ip, #OFFSET_REG_IE
	ldr	r2, [r3]
	and	r1, r2, r2, lsr #16
	mov	r2, #0
	ands	r0, r1, #IRQ_GAMEPAK
	strbne	r0, [r3, #OFFSET_REG_SOUNDCNT_X - OFFSET_REG_IE]
.L_gamepak_stop:
	bne	.L_gamepak_stop
	.endif
