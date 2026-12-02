@ Audio mixing, playback commands and music-player updates.
	.include "games/tla/src/system/stub.inc"
	.global StubsSound
StubsSound:
	export_stub m4aSoundMain
	export_stub slSoundInit
	export_stub slSoundPlay
	export_stub slSoundVSync
	export_stub slSoundSetBGMTempo
	export_stub slSoundSetBGMPitch
	export_stub slSoundSetBGMTempoPitchTarget
	export_stub slSoundSetBGMVolume
	export_stub slSoundSetBGMVolumeTarget
	export_stub slSoundGetBGMRestoreDelay
	export_stub slSoundTestRun
	export_stub slSoundStopAllMusicPlayers
	export_stub slSoundResumeAllMusicPlayers
	export_stub slSoundUpdateCommandMask
	export_stub slSoundGetCurrentBGM
	export_stub slSoundWaitForBGMRestore
	export_stub slSoundSuspendDirectSound
	export_stub slSoundUpdateBGMRamps
	export_stub slSoundFlagTest
	export_stub slSoundFlagSet
	export_stub slSoundFlagClear
	export_stub slSoundNoOperation
