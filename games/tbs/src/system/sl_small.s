@ The glyph-row expander, resident in IWRAM (`slIWRAMExpandBitRuns`).
@ Why slIWRAMExpandBitRuns is assembly:
@ Line 22, bcc, reads the carry of lsls r3, r3, #17 (line 21): GCC 2.95.2 sets flags from a shift
@ only in its CC_NOOV mode, which it tests by eq, ne, mi or pl.
	.include "games/tbs/include/edition.inc"
.syntax unified
.text
	.arm

	.global slIWRAMExpandBitRuns
slIWRAMExpandBitRuns:
	.ifeq EDITION_INTERNATIONAL
	add	ip, r0, #24
	.else
	add	ip, r0, #28
	.endif
.L_expand_halfword:
	mov	r4, r1
	ldrh	r3, [r0], #2
	bic	r3, r3, #3
	lsls	r3, r3, #17
	bcc	.L_expand_zero
.L_expand_store:
	strb	r2, [r4], #1
.L_expand_shift:
	lsls	r3, r3, #1
	bcs	.L_expand_store
.L_expand_zero:
	add	r4, r4, #1
	bne	.L_expand_shift
	add	r1, r1, #16
	cmp	r0, ip
	bne	.L_expand_halfword
	bx	lr
