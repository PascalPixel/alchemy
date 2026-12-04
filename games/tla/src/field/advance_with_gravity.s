@ Why fdAdvanceWithGravity3D and fdAdvanceWithGravity2D are assembly:
@ advance_with_gravity's ldmia moves 6 and 5 registers (advance_with_gravity.inc:27, 45):
@ alchemy-gcc and old_agbcc move at most 3 registers.
.syntax unified
	.include "games/tla/src/field/advance_with_gravity.inc"

	advance_with_gravity fdAdvanceWithGravity3D, fdAdvanceWithGravity2D
