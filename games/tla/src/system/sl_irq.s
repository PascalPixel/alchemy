@ The IRQ dispatcher, which restores SPSR and the CPU modes, the halt loop (`slHalt`), and the
@ cartridge-removal code, linked in ROM after the heap's fast paths (sl_memfast.s).
@ Why slIWRAMIRQMain is assembly:
@ Line 38, mrs r0, SPSR: GCC 2.95.2 has no msr or mrs pattern.
@ Why .L_irq_return_thumb is assembly:
@ Line 70, bx pc: alchemy-gcc and old_agbcc never print bx pc in Thumb code. In its ARM part,
@ line 79, msr SPSR_fc, r0: GCC 2.95.2 has no msr or mrs pattern.
@ Why slHalt is assembly:
@ Line 87, svc 0x00030000: GCC 2.95.2 has no swi pattern.
@ The cartridge-removal code is The Broken Seal's slStopOnGamePakRemoved after a halt loop. Every
@ edition here keeps it (The Broken Seal only DE and ES). Unused: nothing in the game reaches it.
@ Its halt loop runs swi 0x30000, the BIOS Stop.
@ Why the halt loop is assembly:
@ Line 93, swi 0x30000: GCC 2.95.2 has no swi pattern.
@ Why the cartridge-removal check is assembly:
@ Line 105, bne .L_gamepak_stop, its last instruction: when (IE & IF & 0x2000) is zero it falls into
@ the next object, Thumb slInit, while the CPU is still in ARM mode. GCC 2.95.2 ends a function
@ with a return, and one declared noreturn that can still return with bl abort.
	.syntax unified
	.include "games/common/sdk/hardware.inc"
	.section .text,"ax",%progbits
	.balign 4
	.arm

@ Test one IRQ bit in r1 and load its handler from IrqHandlers (linked
@ immediately after this section at `.L_irq_handlers`).
	.macro irq_check mask:req, slot:req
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
	mvns	r0, r1, lsl #31
	strhmi	r0, [r3, #OFFSET_REG_IME - OFFSET_REG_IE]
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
	bic	r2, r2, r0
	mov	r1, #IRQ_GAMEPAK
	orr	r1, r1, #IRQ_SERIAL | IRQ_TIMER3 | IRQ_VCOUNT
	and	r1, r1, r2
	orr	r1, r1, r0, lsl #16
	str	r1, [r3]
	mrs	r3, CPSR
	bic	r3, r3, #PSR_INT_AND_MODE_MASK
	orr	r3, r3, #PSR_SYS_MODE
	msr	CPSR_fc, r3
	mov	r5, lr
	adr	lr, .L_irq_return_thumb + 1
	bx	ip
	.thumb
.L_irq_return_thumb:
	mov	lr, r5
	bx	pc
	.arm
	mrs	r3, CPSR
	bic	r3, r3, #PSR_INT_AND_MODE_MASK
	orr	r3, r3, #PSR_IRQ_DISABLE | PSR_IRQ_MODE
	msr	CPSR_fc, r3
	pop	{r0, r1, r2, r3, r4, r5, lr}
	strh	r2, [r3]
	strh	r1, [r3, #OFFSET_REG_IME - OFFSET_REG_IE]
	msr	SPSR_fc, r0
	bx	lr
.L_irq_handlers:			@ IrqHandlers in irq_table.o(.data)

	.section .text.halt,"ax",%progbits
	.arm
	.global slHalt
slHalt:
	svc	0x00030000
	b	slHalt

	.section .text.gamepak_stop,"ax",%progbits
	.arm
.L_halt_on_gamepak_removed:
	swi	0x30000
	b	. - 8	@ Back to slHeapRelease's bx lr and fill (sl_memfast.s), run as andeq

.L_stop_on_gamepak_removed:
	mov	ip, #REG_BASE
	add	r3, ip, #OFFSET_REG_IE
	ldr	r2, [r3]
	and	r1, r2, r2, lsr #16
	mov	r2, #0
	ands	r0, r1, #IRQ_GAMEPAK
	strbne	r0, [r3, #OFFSET_REG_SOUNDCNT_X - OFFSET_REG_IE]
.L_gamepak_stop:
	bne	.L_gamepak_stop
