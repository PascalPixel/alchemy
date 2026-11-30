	.include "games/tbs/src/system/ram.inc"
	.section .sym_iwram_high,"aw",%nobits
	.space 1116
	ram CartridgeResetMarker, 4
	ram BuildStampWork, 508
	ram TickWaitStackTop, 1532
	ram IrqVector
