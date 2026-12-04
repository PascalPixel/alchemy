@ Why btParticleAdvanceWithGravity3D and btParticleAdvanceWithGravity2D are assembly:
@ advance_with_gravity's ldmia moves 6 and 5 registers (field/advance_with_gravity.inc:27, 45):
@ alchemy-gcc and old_agbcc move at most 3 registers.
.syntax unified
	.include "games/tla/src/field/advance_with_gravity.inc"

	advance_with_gravity btParticleAdvanceWithGravity3D, btParticleAdvanceWithGravity2D
