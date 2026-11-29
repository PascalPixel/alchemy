@ Thumb-to-ARM entries and ARM-to-Thumb call helper for RAM-copied ARM routines
@ in the field bank:
@ - fdWorldMapUpdateAffineLinesCode: Thumb entry of fdWorldMapUpdateAffineLines
@   (world_map_lines.c).
@ - fdMatrixCallInThumb: calls a Thumb target in ip from ARM with a Thumb return
@   address, switching back to ARM via bx pc on return.
@ - fdGridDrawOutlineCode: Thumb entry of fdGridDrawOutlineArm (grid_outline.c).
@
@ Why assembly: each entry performs an in-function Thumb/ARM mode switch via
@ bx pc (the halfword after bx pc is never run), and fdMatrixCallInThumb uses a
@ custom ip-target interworking linkage no procedure-call standard produces.
.syntax unified
	.include "games/tla/src/system/stub.inc"

	.section .text.world_map_lines_entry,"ax",%progbits
	arm_entry fdWorldMapUpdateAffineLinesCode

	.section .text.world_map_lines_call_thumb,"ax",%progbits
	.arm
	.balign 4
	.global fdMatrixCallInThumb
	.type fdMatrixCallInThumb, %function
fdMatrixCallInThumb:
	stmfd	sp!, {lr}
	add	lr, pc, #1
	bx	ip
	.thumb
	bx	pc
	movs	r0, r0
	.arm
	ldmfd	sp!, {pc}

	.section .text.grid_outline_entry,"ax",%progbits
	arm_entry fdGridDrawOutlineCode
