@ The heap's two releases, in Thumb in ROM (`slHeapSlotRelease`, `slHeapRelease`).
@ Why slHeapSlotRelease is assembly:
@ Line 18, lsls r4, r4, #24: alchemy-gcc and old_agbcc build 0x03000000 as movs #192 and lsls #18,
@ the least shift whose byte holds it, never as #3 and #24.
@ Why slHeapRelease is assembly:
@ Line 35, lsls r4, r4, #24, as in slHeapSlotRelease.
@ The two zero bytes after slHeapRelease are this file's own fill: its .balign 4, 0 word-aligns the
@ cartridge-removal code (sl_irq.s) linked after it. That code's halt loop branches back to
@ slHeapRelease's bx lr and this fill, a word that ARM runs as andeq r4, r0, r0, ror r7.
	.syntax unified
	.section .text,"ax",%progbits
	.balign 4
	.thumb
	.global slHeapSlotRelease
	.thumb_func
slHeapSlotRelease:
	movs	r4, #3
	lsls	r4, r4, #24
	ldr	r1, [r0, r4]
	lsrs	r3, r1, #22
	beq.n	.L_slot_release_done
	movs	r2, #0
	str	r2, [r0, r4]
	movs	r0, #4
	ands	r3, r0
	str	r1, [r3, r4]
.L_slot_release_done:
	bx	lr

	.balign 4, 0
	.global slHeapRelease
	.thumb_func
slHeapRelease:
	movs	r4, #3
	lsls	r4, r4, #24
	movs	r1, #4
	lsrs	r2, r0, #22
	ands	r2, r1
	str	r0, [r2, r4]
	bx	lr

	.balign 4, 0
