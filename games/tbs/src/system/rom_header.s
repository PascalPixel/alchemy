@ The cartridge header: the BIOS starts the game at its first word, a branch to syEntry.
@ Why assembly: not shown to be assembly; C still to be written. May prove it: b syEntry (line 8)
@ heads 188 bytes of cartridge header data.
	.section .rodata
	.arm
	.global RomStart
RomStart:
	b	syEntry			@ Entry point
	.space	156				@ The cartridge logo, written by gbafix
	.ifdef TBS_EDITION_JA
	.ascii	"OugonTaiyo_A"			@ Game title
	.else
	.ifdef TBS_EDITION_EN
	.ascii	"Golden_Sun_A"
	.else
	.ascii	"GOLDEN_SUN_A"
	.endif
	.endif
	.ascii	"AGS"				@ Game code
	.global RomLanguageCode
RomLanguageCode:
	.ifdef TBS_EDITION_JA
	.ascii	"J"
	.endif
	.ifdef TBS_EDITION_EN
	.ascii	"E"
	.endif
	.ifdef TBS_EDITION_DE
	.ascii	"D"
	.endif
	.ifdef TBS_EDITION_ES
	.ascii	"S"
	.endif
	.ifdef TBS_EDITION_FR
	.ascii	"F"
	.endif
	.ifdef TBS_EDITION_IT
	.ascii	"I"
	.endif
	.ascii	"01"				@ Maker code
	.byte	0x96				@ Fixed value
	.byte	0				@ Main unit code
	.byte	0				@ Device type
	.space	7				@ Reserved
	.byte	0				@ Software version
	.byte	0				@ Complement check, calculated by gbafix
	.space	2				@ Reserved
	.ifdef ROM_SHIFT
	.space	ROM_SHIFT			@ The shift test's padding (make SHIFT=n)
	.endif
