@ Why slHeapSlotRelease is assembly:
@ Line 23, lsls r4, r4, #24: alchemy-gcc and old_agbcc build 0x03000000 as movs #192 and lsls #18,
@ the least shift whose byte holds it, never as #3 and #24.
@ Why slHeapRelease is assembly:
@ Line 40, lsls r4, r4, #24, as in slHeapSlotRelease.
@ The ARM tail is The Broken Seal's heap_release.s tail, which every edition here keeps (The Broken
@ Seal only DE and ES). Unused: nothing in the game reaches it. Its halt loop runs swi 0x30000, the
@ BIOS Stop, and its cartridge-removal check is The Broken Seal's slStopOnGamePakRemoved.
@ Why the halt loop is assembly:
@ Line 50, swi 0x30000: GCC 2.95.2 has no swi pattern.
@ Why the cartridge-removal check is assembly:
@ Line 62, bne .L_gamepak_stop, its last instruction: when (IE & IF & 0x2000) is zero it falls into
@ the next object, Thumb slInit, while the CPU is still in ARM mode. GCC 2.95.2 ends a function
@ with a return, and one declared noreturn that can still return with bl abort.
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
	.arm
.L_halt_on_gamepak_removed:
	swi	0x30000
	b	. - 8

.L_stop_on_gamepak_removed:
	mov	ip, #0x04000000
	add	r3, ip, #0x200
	ldr	r2, [r3]
	and	r1, r2, r2, lsr #16
	mov	r2, #0
	ands	r0, r1, #0x2000
	strbne	r0, [r3, #-0x17c]
.L_gamepak_stop:
	bne	.L_gamepak_stop
