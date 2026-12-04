@ GBA hardware memory map, I/O register addresses, DMA control words, IRQ
@ bitmasks, and ARM CPU mode constants for the assembly of the SDK and both
@ games, matching system/definitions.h and sdk/sound_driver_types.h.
	.ifndef ALCHEMY_HARDWARE_INC
	.set ALCHEMY_HARDWARE_INC, 1

@ Memory map and BIOS stack/vector addresses
	.equ IWRAM_START,             0x03000000
	.equ SP_USR,                  0x03007f00
	.equ SP_IRQ,                  0x03007fa0
	.equ BIOS_IRQ_VECTOR,         0x03007ffc

@ ARM CPSR mode and interrupt mask bits
	.equ PSR_IRQ_MODE,            0x12
	.equ PSR_SYS_MODE,            0x1f
	.equ PSR_MODE_MASK,           0x1f
	.equ PSR_FIQ_DISABLE,         0x40
	.equ PSR_IRQ_DISABLE,         0x80
	.equ PSR_INT_AND_MODE_MASK,   PSR_IRQ_DISABLE | PSR_FIQ_DISABLE | PSR_MODE_MASK

@ I/O registers
	.equ REG_BASE,                0x04000000
	.equ REG_VCOUNT,              0x04000006
	.equ REG_NR10,                0x04000060
	.equ REG_DMA1SAD,             0x040000bc
	.equ REG_DMA1CNT,             0x040000c4
	.equ REG_DMA1CNT_H,           0x040000c6
	.equ REG_DMA2CNT,             0x040000d0
	.equ REG_DMA2CNT_H,           0x040000d2
	.equ REG_DMA3,                0x040000d4

@ I/O register offsets from REG_BASE
	.equ OFFSET_REG_SOUNDCNT_X,   0x084
	.equ OFFSET_REG_IE,           0x200
	.equ OFFSET_REG_IF,           0x202
	.equ OFFSET_REG_IME,          0x208

@ DMA control words (count in low halfword, flags in high halfword)
	.equ DMA_ENABLE_32BIT,        0x84000000
	.equ DMA_SOUND_STOP,          0x84400004

@ Interrupt flags (REG_IE / REG_IF)
	.equ IRQ_VBLANK,              0x0001
	.equ IRQ_HBLANK,              0x0002
	.equ IRQ_VCOUNT,              0x0004
	.equ IRQ_TIMER1,              0x0010
	.equ IRQ_TIMER2,              0x0020
	.equ IRQ_TIMER3,              0x0040
	.equ IRQ_SERIAL,              0x0080
	.equ IRQ_KEYPAD,              0x1000
	.equ IRQ_GAMEPAK,             0x2000

	.endif
