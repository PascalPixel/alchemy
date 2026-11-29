	.section .sym_iwram_high,"aw",%nobits
.macro ram name, size=0
    .global \name
\name:
.if \size
    .space \size
.endif
.endm
	.space 1116
	ram CartridgeResetMarker, 4
	ram BuildStampWork, 508
	ram TickWaitStackTop, 1532
	ram IrqVector
