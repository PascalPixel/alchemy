@ Steps of the 16-entry move-to-front queue shared by
@ syDecompressMoveToFrontLZCommands (decompress_tagged_lz.s) and
@ mnTileDecompress4bpp (window/decompress_4bpp.s). The queue holds one 4-bit
@ entry per nibble: lo holds entries 0..7, entry 0 in its low nibble, and hi
@ entries 8..15. mask holds 0xf and rest is scratch. pad nops after a step's
@ exit keep it the size of a computed-dispatch slot.

@ Takes entry pos (1..6) of lo into out and moves it to the front of lo, then
@ branches to exit, or returns with bx lr when exit is not given.
.macro mtf_take_low pos, lo, out, rest, mask, exit=, pad=0
	lsr	\rest, \lo, #((\pos + 1) * 4)
	orr	\rest, \rest, \lo, lsl #(32 - \pos * 4)
	and	\out, \mask, \lo, lsr #(\pos * 4)
	orr	\lo, \out, \rest, ror #(28 - \pos * 4)
.ifb \exit
	bx	lr
.else
	b	\exit
.endif
	.rept	\pad
	nop
	.endr
.endm

@ Takes entry pos (9..14) of hi into out and leaves hi's other entries, rotated
@ to close the gap, in rest, then branches to exit, which pushes out onto the
@ front of the queue.
.macro mtf_take_high pos, hi, out, rest, mask, exit, pad=0
	and	\out, \mask, \hi, lsr #((\pos - 8) * 4)
	lsr	\rest, \hi, #((\pos - 7) * 4)
	orr	\rest, \rest, \hi, lsl #(32 - (\pos - 8) * 4)
	ror	\rest, \rest, #(28 - (\pos - 8) * 4)
	b	\exit
	.rept	\pad
	nop
	.endr
.endm
