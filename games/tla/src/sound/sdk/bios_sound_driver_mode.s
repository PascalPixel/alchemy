@ Why BiosSoundDriverMode and BiosSwi23 are assembly:
@ Each calls the BIOS with svc (lines 8 and 13): neither alchemy-gcc nor old_agbcc prints svc.
.syntax unified
	.thumb
	.global BiosSoundDriverMode
	.thumb_func
BiosSoundDriverMode:
	svc	27
	bx	lr
	.global BiosSwi23
	.thumb_func
BiosSwi23:
	svc	35
	bx	lr
