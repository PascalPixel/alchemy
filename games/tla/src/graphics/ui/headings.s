@ Eighteen headings of 26x5 tiles of 16 colours, drawn in colours 0 and 1,
@ each packed on its own as a palette-LZ stream after a table of their
@ offsets. The first seven carry a title in Japanese over a rule, with the
@ title in roman letters under it: Gimikku Test, Shinden, Rounge, Markyury,
@ Takara Jima, Takara Doukutsu and Kaizoku Ship; the other eleven are the
@ rule alone. No loader of the resource was found, so the palette is a
@ reconstruction choice: the pictures carry the window palette
@ (WindowPalette), white on window blue.
	.section .rodata
	.global UiHeadings
UiHeadings:
	.4byte .LUi_Heading00 - UiHeadings
	.4byte .LUi_Heading01 - UiHeadings
	.4byte .LUi_Heading02 - UiHeadings
	.4byte .LUi_Heading03 - UiHeadings
	.4byte .LUi_Heading04 - UiHeadings
	.4byte .LUi_Heading05 - UiHeadings
	.4byte .LUi_Heading06 - UiHeadings
	.set .Lblank_index, 0
	.rept 11
	.4byte (.LUi_HeadingBlank - UiHeadings) + .Lblank_index * ((.LUi_HeadingBlankEnd - .LUi_HeadingBlank) / 11)
	.set .Lblank_index, .Lblank_index + 1
	.endr
.LUi_Heading00:
	.incbin "games/tla/src/graphics/ui/headings/heading_00.4bpp.plz"
	.balign 4, 0
.LUi_Heading01:
	.incbin "games/tla/src/graphics/ui/headings/heading_01.4bpp.plz"
	.balign 4, 0
.LUi_Heading02:
	.incbin "games/tla/src/graphics/ui/headings/heading_02.4bpp.plz"
	.balign 4, 0
.LUi_Heading03:
	.incbin "games/tla/src/graphics/ui/headings/heading_03.4bpp.plz"
	.balign 4, 0
.LUi_Heading04:
	.incbin "games/tla/src/graphics/ui/headings/heading_04.4bpp.plz"
	.balign 4, 0
.LUi_Heading05:
	.incbin "games/tla/src/graphics/ui/headings/heading_05.4bpp.plz"
	.balign 4, 0
.LUi_Heading06:
	.incbin "games/tla/src/graphics/ui/headings/heading_06.4bpp.plz"
	.balign 4, 0
.LUi_HeadingBlank:
	.rept 11
	.incbin "games/tla/src/graphics/ui/headings/heading_blank.4bpp.plz"
	.endr
.LUi_HeadingBlankEnd:
