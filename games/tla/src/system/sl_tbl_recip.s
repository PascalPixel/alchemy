@ The reciprocal table: entry d is 2^32 / d rounded up, for d from 1 to 0x3fff, and entry 0 is 0.
@ The integer divides (sl_div.s) and the battle effects' render kernels read it.
	.section .rodata,"a",%progbits
	.balign 4
	.global SystemReciprocalTable
	.type SystemReciprocalTable, %object
SystemReciprocalTable:
	.4byte	0
	.set	.Ldivisor, 1
	.rept	0x3fff
	.4byte	((0x100000000 + .Ldivisor - 1) / .Ldivisor) & 0xffffffff
	.set	.Ldivisor, .Ldivisor + 1
	.endr
	.size	SystemReciprocalTable, . - SystemReciprocalTable
