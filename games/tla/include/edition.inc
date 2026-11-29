@ The edition for the assembler: EDITION_INTERNATIONAL is 1 in every edition
@ but the Japanese, and building more than one edition at once is an error.
	.ifndef ALCHEMY_EDITION_INC
	.set ALCHEMY_EDITION_INC, 1
	.set EDITION_INTERNATIONAL, 0
	.macro select_edition international
	.ifdef EDITION_SELECTED
	.error "multiple game editions selected"
	.endif
	.set EDITION_SELECTED, 1
	.set EDITION_INTERNATIONAL, \international
	.endm
	.ifdef TLA_EDITION_JA
	select_edition 0
	.endif
	.ifdef TLA_EDITION_EN
	select_edition 1
	.endif
	.ifdef TLA_EDITION_DE
	select_edition 1
	.endif
	.ifdef TLA_EDITION_ES
	select_edition 1
	.endif
	.ifdef TLA_EDITION_FR
	select_edition 1
	.endif
	.ifdef TLA_EDITION_IT
	select_edition 1
	.endif
	.ifndef EDITION_SELECTED
	.error "no TLA edition selected"
	.endif
	.purgem select_edition
	.endif
