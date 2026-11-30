@ Why syHeapSlotRelease is assembly:
@ Not shown to be assembly; C still to be written. May prove it: its beq (line 20) uses
@ lsrs r3, r1, #22's flags with no compare.
@ Why syHeapRelease is assembly:
@ Not shown to be assembly; C still to be written. May prove it: syHeapSlotRelease also loads its
@ pool word, .L_heap_heads, reaching over its own bx lr.
@ The two zero bytes before syHeapRelease are this file's own fill: its .balign 4, 0 word-aligns
@ syHeapRelease after the 22-byte syHeapSlotRelease.
.syntax unified
.text
	.balign 2
	.thumb
	.global syHeapSlotRelease
	.thumb_func
syHeapSlotRelease:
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
	.global syHeapRelease
	.thumb_func
syHeapRelease:
	ldr	r4, .L_heap_heads
	movs	r1, #4
	lsrs	r2, r0, #22
	ands	r2, r1
	str	r0, [r2, r4]
	bx	lr
.L_heap_heads:
	.4byte	HeapSlots

@ Why syStopOnGamePakRemoved is assembly:
@ Not shown to be assembly; C still to be written. May prove it: when (IE & IF & 0x2000) is zero,
@ its final bne (line 67) falls into Thumb syInit while the CPU is still in ARM mode.
@ Only DE and ES contain these eight ARM instructions, with no pool; The Lost
@ Age keeps this routine, after a halt loop, in every edition.
	.ifdef TBS_EDITION_DE
	.set GAMEPAK_STOP, 1
	.endif
	.ifdef TBS_EDITION_ES
	.set GAMEPAK_STOP, 1
	.endif
	.ifdef GAMEPAK_STOP
@ On a cartridge interrupt, stop the sound and halt.
	.balign 4
	.arm
	.global syStopOnGamePakRemoved
syStopOnGamePakRemoved:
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
