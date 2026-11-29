	.section .sym_iwram_high,"aw",%nobits
.macro ram name, size=0
    .global \name
\name:
.if \size
    .space \size
.endif
.endm
	.space 3100
	ram IwramSoundMixWorkspace, 2112
	ram CartridgeResetMarker, 4
	ram BuildStampWork, 2028
	ram SoundInfoPointer, 12
	ram IrqVector
