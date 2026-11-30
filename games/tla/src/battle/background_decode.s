@ Decodes a battle background's packed bitstream (r0) into 8bpp tiles (r1):
@ 15 bands of 8 columns of 32 rows (8 pixels per row), biasing every pixel by
@ 0x60. btLoadBattleBackground (battle_background.c) copies this block into a
@ heap slot and calls it there, so the opening loop relocates the command table
@ indexed by the dispatcher's computed ldr pc.
@
@ Why btModelDecodeCode is assembly:
@ its Thumb entry's bx pc switches to the ARM code that follows, a mode switch
@ inside a function; the halfword after bx pc is never run.
@ Its dispatcher (.Ldispatch_bit_command in bit_decoder, background_decode.inc) is a
@ two-instruction fragment with no entry code and no return of its own:
@ and ip, r3, #0x7 / ldr pc, [pc, ip, lsl #2] jumps unconditionally, with no
@ bounds test, where the compiler's casesi always emits cmp, ldrls pc and a
@ default branch; the table it indexes starts right after the nop. It enters
@ seven internal handlers that share live r0/r2/r3 bitstream state, update
@ unsaved r5, and use r11/fp as the bitmask 0x7 rather than a frame pointer; the
@ opening loop rewrites the jump table in place for the RAM copy's address.
.syntax unified
	.include "games/tla/src/system/stub.inc"
	.include "games/tla/src/battle/background_decode.inc"

	arm_entry btModelDecodeCode
	bit_decoder 32, 0x800, 0x60606060

	.global btModelDecodeEnd
btModelDecodeEnd:
