@ The halfword LZ decoder, copied to RAM to run (`slDecompressHalfwordLZ`).
@
@ Why slDecompressHalfwordLZ is assembly:
@ Not shown to be assembly; C still to be written. May prove it: its bcc and adc use the carry of
@ lsls.
.syntax unified
.text
	.arm

	.global slDecompressHalfwordLZ
slDecompressHalfwordLZ:
	mov	r3, #0x80000000
	b	.Lhalfword_next_flag
.Lhalfword_literal:
	strh	r2, [r1], #2
.Lhalfword_next_flag:
	lsls	r3, r3, #1
.Lhalfword_read:
	ldrh	r2, [r0], #2
	bcc	.Lhalfword_literal
	bne	.Lhalfword_match
	adc	r3, r2, r2
	lsls	r3, r3, #16
	b	.Lhalfword_read
.Lhalfword_match:
	cmp	r2, #0
	bxeq	lr
	sub	ip, r1, r2, lsr #5
	sub	ip, ip, r2, lsr #5
	and	r2, r2, #31
	add	r2, r2, #2
.Lhalfword_copy:
	ldrh	r4, [ip], #2
	strh	r4, [r1], #2
	subs	r2, r2, #1
	bne	.Lhalfword_copy
	b	.Lhalfword_next_flag
	.global slDecompressHalfwordsCodeSize
	.set slDecompressHalfwordsCodeSize, . - slDecompressHalfwordLZ
