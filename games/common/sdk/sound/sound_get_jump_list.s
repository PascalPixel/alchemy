@ Why assembly: line 7, svc 42: neither alchemy-gcc nor old_agbcc prints svc.
.syntax unified
	.thumb
	.global BiosSoundGetJumpList
	.thumb_func
BiosSoundGetJumpList:
	svc	42
	bx	lr
