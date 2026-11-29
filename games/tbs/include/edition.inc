@ The edition for the assembler: EDITION_INTERNATIONAL is 1 in every edition
@ but the Japanese, and building more than one edition at once is an error.
@ The features the assembly asks for are set here for each edition as
@ edition.h turns them on for C: each is 1 or 0, tested with .if.
	.ifndef ALCHEMY_EDITION_INC
	.set ALCHEMY_EDITION_INC, 1
	.set EDITION_INTERNATIONAL, 0
	.set HALT_ON_CARTRIDGE_REMOVED, 0
	.set FIELD_MENU_STOPS_REVEAL_SPARKLES, 0
	.set IWRAM_LAYOUT_SHIFT, 0
	.set IWRAM_GAP_AFTER_KEYS_DIRECTION, 0
	.set UNUSED_HP_PP_LABEL_TILES_DROPPED, 0
	.macro select_edition international
	.ifdef EDITION_SELECTED
	.error "multiple game editions selected"
	.endif
	.set EDITION_SELECTED, 1
	.set EDITION_INTERNATIONAL, \international
	.endm
	.ifdef TBS_EDITION_JA
	select_edition 0
	.endif
	.ifdef TBS_EDITION_EN
	select_edition 1
	.endif
	.ifdef TBS_EDITION_DE
	select_edition 1
	.set HALT_ON_CARTRIDGE_REMOVED, 1
	.set FIELD_MENU_STOPS_REVEAL_SPARKLES, 1
	.set IWRAM_LAYOUT_SHIFT, 1
	.set IWRAM_GAP_AFTER_KEYS_DIRECTION, 1
	.endif
	.ifdef TBS_EDITION_ES
	select_edition 1
	.set HALT_ON_CARTRIDGE_REMOVED, 1
	.set FIELD_MENU_STOPS_REVEAL_SPARKLES, 1
	.endif
	.ifdef TBS_EDITION_FR
	select_edition 1
	.set HALT_ON_CARTRIDGE_REMOVED, 1
	.set FIELD_MENU_STOPS_REVEAL_SPARKLES, 1
	.set UNUSED_HP_PP_LABEL_TILES_DROPPED, 1
	.endif
	.ifdef TBS_EDITION_IT
	select_edition 1
	.set HALT_ON_CARTRIDGE_REMOVED, 1
	.set FIELD_MENU_STOPS_REVEAL_SPARKLES, 1
	.endif
	.purgem select_edition
	.endif
