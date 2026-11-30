@ In European editions (HALT_ON_CARTRIDGE_REMOVED), entries 10 and 11 of DefaultIrqHandlers hold
@ an inline ARM halt loop, svc 0x00030000; b ., copied into IWRAM at syHalt.
@ Why assembly: line 40, svc 0x00030000: GCC 2.95.2 has no swi pattern.
	.include "games/tbs/include/edition.inc"
.syntax unified
	.section .data,"aw",%progbits
	.arm

	.global IrqHandlers
IrqHandlers:
	.4byte	0	@ VBlank
	.4byte	0	@ HBlank
	.4byte	0	@ VCount
	.4byte	0	@ Timer0
	.4byte	0	@ Timer1
	.4byte	0	@ Timer2
	.4byte	0	@ Timer3
	.4byte	0	@ Serial
	.4byte	0	@ Dma0
	.4byte	0	@ Dma1
	.if HALT_ON_CARTRIDGE_REMOVED
	.global syHalt
syHalt:
	.endif
	.4byte	0	@ Dma2
	.4byte	0	@ Dma3
	.4byte	0	@ Keypad
	.4byte	0	@ GamePak

	.section .rodata,"a",%progbits
	.balign 4
	.global DefaultIrqHandlers
DefaultIrqHandlers:
	.rept	10
	.4byte	syIRQIgnore
	.endr
	.if HALT_ON_CARTRIDGE_REMOVED
	.arm
.L_irq_halt:
	svc	0x00030000
	b	.L_irq_halt
	.else
	.4byte	syIRQIgnore, syIRQIgnore
	.endif
	.4byte	syInputHandleKeyInterrupt, syIRQIgnore
