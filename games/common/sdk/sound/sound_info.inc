@ The sound driver's two constants for the assembly of both games, under the
@ names sdk/sound_driver_types.h gives them in C.
@ SOUND_INFO_PTR: the word the BIOS keeps at the end of IWRAM, which holds the
@ address of the sound work (struct SoundInfo).
@ ID_NUMBER: SoundInfo.ident and MusicPlayerInfo.ident when free; its bytes
@ spell `Smsh` in memory order.
	.equ SOUND_INFO_PTR, 0x03007ff0
	.equ ID_NUMBER,      0x68736d53
