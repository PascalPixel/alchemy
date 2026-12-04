@ Why assembly: tile_expand's push {r5, r6, r7, r8, r9, sl} (tile_expand.inc:14): GCC 2.95.2
@ always pushes lr with saved registers.
.syntax unified
	.include "games/tbs/src/window/tile_expand.inc"
.text
	tile_expand mnTileExpandMasked, TileExpandMaskedCodeSize, masked=1
