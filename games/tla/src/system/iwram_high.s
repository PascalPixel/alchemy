	.include "games/tla/src/system/ram.inc"
	.section .sym_iwram_high,"aw",%nobits
	.space 3100
	ram IwramSoundMixWorkspace, 2112
	ram CartridgeResetMarker, 4
	ram BuildStampWork, 2028
	ram SoundInfoPointer, 12
	ram IrqVector
