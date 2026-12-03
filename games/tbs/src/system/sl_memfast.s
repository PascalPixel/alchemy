@ The heap's two releases, in Thumb in ROM (`slHeapSlotRelease`, `slHeapRelease`).
@ Why slHeapSlotRelease is assembly:
@ Line 21, beq.n, reads the flags of lsrs r3, r1, #22 (line 20): alchemy-gcc and old_agbcc
@ print a cmp or cmn right before each conditional branch.
@ Why slHeapRelease is assembly:
@ Not shown to be assembly; C still to be written. May prove it: slHeapSlotRelease also loads its
@ pool word, .L_heap_heads, reaching over its own bx lr.
@ The two zero bytes before slHeapRelease are this file's own fill: its .balign 4, 0 word-aligns
@ slHeapRelease after the 22-byte slHeapSlotRelease.
.syntax unified
.text
	.balign 2
	.thumb
	.global slHeapSlotRelease
	.thumb_func
slHeapSlotRelease:
	ldr	r4, .L_heap_heads
	lsls	r0, r0, #2
	ldr	r1, [r0, r4]
	lsrs	r3, r1, #22
	beq.n	.L_release_done
	movs	r2, #0
	str	r2, [r0, r4]
	movs	r0, #4
	ands	r3, r0
	str	r1, [r3, r4]
.L_release_done:
	bx	lr

	.balign 4, 0
	.global slHeapRelease
	.thumb_func
slHeapRelease:
	ldr	r4, .L_heap_heads
	movs	r1, #4
	lsrs	r2, r0, #22
	ands	r2, r1
	str	r0, [r2, r4]
	bx	lr
.L_heap_heads:
	.4byte	HeapSlots
