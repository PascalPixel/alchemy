@ Decodes a battle background's packed bitstream (r0) into 8bpp tiles (r1):
@ 15 bands of 8 columns of 32 rows (8 pixels per row), biasing every pixel by
@ 0x60. btLoadBattleBackground (battle_background.c) copies this block into a
@ heap slot and calls it there, so the opening loop relocates the command table
@ indexed by the dispatcher's computed ldr pc.
@
@ Why btModelDecodeCode is assembly:
@ Its Thumb entry is arm_entry's bx pc (stub.inc). Line 17's bit_decoder jumps with
@ ldr pc, [pc, ip, lsl #2] (background_decode.inc:112): GCC 2.95.2 prints this only as ldrls
@ (casesi). Its seven command handlers, .Lrepeat_pixel to .Lset_pixel, are part of it, entered
@ only through that table.
.syntax unified
	.include "games/tla/src/system/stub.inc"
	.include "games/tla/src/battle/background_decode.inc"

	arm_entry btModelDecodeCode
	bit_decoder 32, 0x800, 0x60606060

	.global btModelDecodeEnd
btModelDecodeEnd:
