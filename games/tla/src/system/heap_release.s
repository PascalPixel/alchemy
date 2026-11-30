@ Why syHeapSlotRelease is assembly:
@ it branches on lsrs flags without cmp/cmn (lsrs r3, r1, #22 / beq);
@ alchemy-gcc's Thumb cbranchsi4 and negated_cbranchsi4 always emit a compare.
@ Why syHeapRelease is assembly:
@ nothing yet shows it is: its instructions are ordinary Thumb with no tell of
@ their own, and it has no pool of its own here. It stays beside
@ syHeapSlotRelease until it is matched as C or shown not to be.
@ Why the ARM tail is assembly:
@ it is The Broken Seal's heap_release.s tail, which every edition here keeps
@ (The Broken Seal only DE and ES). Unused: nothing in the game reaches it. Its
@ halt loop runs swi 0x30000, the BIOS Stop. Its cartridge-removal check, The
@ Broken Seal's syStopOnGamePakRemoved, has an exit with no return or
@ interworking branch: when (IE & IF & 0x2000) is zero, its final bne falls
@ straight into Thumb syInit, the next object's first function, while the CPU
@ is still in ARM mode. Neither a procedure return nor a tail call can have
@ this linkage: agbcc's gcc_arm/config/arm/arm.c output_func_epilogue emits
@ bx lr for this frameless interworking exit, and output_return_instruction
@ does likewise for an early return. The proof is the missing exit, not
@ ands/bne, which the ARM backend can emit; preserve the fallthrough as shipped.
	.syntax unified
	.section .text,"ax",%progbits
	.balign 4
	.thumb
	.global syHeapSlotRelease
	.thumb_func
syHeapSlotRelease:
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
	.global syHeapRelease
	.thumb_func
syHeapRelease:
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
