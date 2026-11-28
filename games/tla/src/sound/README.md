# Audio Engine & Assets (`games/tla/src/sound/`)

Code and asset reference for The Lost Age's high-level audio layer
(`sySoundPlay` in [`sound_play.c`](sound_play.c)), heard-track bitfield, BGM
ramps, debug sound test, TLA's `sdk/sound/` driver files, the 528-sample/frame
IWRAM mixer, and MIDI/WAV sources. For sound ID ranges (`700+` BGM), player
fallback, music rules, and VBlank ducking concepts, see
[Graphics & Sound](../../../../docs/tla/assets.md#sound-architecture-700-tracks-and-musicplayer2000-m4a).

## TLA SDK sound files (`../sdk/sound/`)

Most of MusicPlayer2000 (`m4a`) lives in
[`games/common/sdk/sound/`](../../../common/sdk/sound)
([SDK notes](../../../common/sdk/README.md)), while
[`../sdk/sound/`](../sdk/sound) holds five TLA-specific files:

- `mplay_main.s` — TLA's `MPlayMain`, `ply_note`, stereo volume calculation, and
  channel-unlink routines (plus unreferenced `m4aSoundInitWorkCopy` copies
  preserved on the retail cartridge).
- `leftover_driver.s` — Unreferenced older fragments of `MPlayMain`, `ply_note`,
  and `MidiKeyToFreq` preserved in ROM.
- `player_work_copy.c`, `dummy_func_work_copy.c`, `bios_sound_driver_mode.s` —
  TLA-specific `m4a` work copies and BIOS software interrupt wrappers
  (`BiosSoundDriverMode`, `BiosSwi23`).

## File map

| Path                                                                                                                                                                         | Role                                                                                                                                                                                                                                                       |
| ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| [`sound_play.c`](sound_play.c), [`sound_test.c`](sound_test.c), [`stubs.s`](stubs.s)                                                                                         | `sySoundPlay` (`0–79` BGM, `80–99` jingles, `100–699` SFX with fallback on `MUSIC_PLAYER_SE_LAST`, `700+` TLA BGM), `sySoundFlagSet` heard-track bitfield (`L + R + Select` unlocks all in Battle Arena), `sySoundUpdateBGMRamps`, debug sound test, stubs |
| [`../../include/sounds.h`](../../include/sounds.h), [`../../include/sound/sound_driver_symbols.h`](../../include/sound/sound_driver_symbols.h)                               | All `MUS_*`/`SE_*` enums (unused marked `SE_UNUSED_*`), player indices, `700+` range, and reverb definitions                                                                                                                                               |
| [`../field/music_rules.s`](../field/music_rules.s), [`../field/scene_rules.c`](../field/scene_rules.c), [`../field/field_mode_encounter.c`](../field/field_mode_encounter.c) | Area music rules (`fdChooseMusic`), boss battle tracks (`EncounterBattleMusic`), and ship-/front-row-aware battle music (`fdEncounterSelectBattleMusic`)                                                                                                   |
| [`../system/mixer_render.s`](../system/mixer_render.s), `resident_mixer*.s`                                                                                                  | Camelot's upgraded 528-sample/frame IWRAM mixer (`-fcall-used-r4`, 31,536 Hz)                                                                                                                                                                              |
| [`../../../common/sdk/sound/`](../../../common/sdk/sound) & [`../sdk/sound/`](../sdk/sound)                                                                                  | Shared m4a driver plus TLA overrides and leftover ROM fragments                                                                                                                                                                                            |
| [`../../sound/`](../../sound)                                                                                                                                                | Editable MIDI songs (`songs/*.mid`), 8-bit PCM WAV samples (`direct_sound_samples/*.pcm8.wav`, named by GM voice/drum slot or SFX use), voice groups, and `song_table.s`                                                                                   |
