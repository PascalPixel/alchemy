@ Decodes a battle background's packed bitstream (r0) into 8bpp tiles (r1):
@ 15 bands of 8 columns of 32 rows (8 pixels per row), biasing every pixel by
@ 0x60. btBackgroundLoad (battle_background.c) copies this block into a heap
@ slot and calls it there, so the opening loop relocates the command table
@ indexed by the dispatcher's computed ldr pc.
@
@ Why btBitDecoderDecodeImage is assembly:
@ Line 19's bit_decoder jumps with ldr pc, [pc, ip, lsl #2] (background_decode.inc:112): GCC
@ 2.95.2 jumps via pc only in casesi's ldrls. Its seven command handlers, .Lrepeat_pixel to
@ .Lset_pixel, are part of it, entered only through that table; the long-delta pair also reads fp
@ (and ip, fp, r3, lsr #3, background_decode.inc:53), a fixed register GCC 2.95.2 never allocates.
.syntax unified
	.include "games/tbs/src/battle/background_decode.inc"
.text
	.arm

	.global btBitDecoderDecodeImage
btBitDecoderDecodeImage:
	bit_decoder 32, 0x800, 0x60606060
