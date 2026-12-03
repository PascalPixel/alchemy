# Sound and music (`games/tla/src/sound/`)

This page is a guide to the `games/tla/src/sound/` folder of the Alchemy
project, where the high-level music and sound effects code that scores Golden
Sun: The Lost Age is kept.

Every town theme, battle track, jingle, and spell sound runs through
`slSoundPlay` in [`sound.c`](sound.c), which also manages BGM volume ramps, the
debug sound test, and the heard-track bitfield for the Battle Arena. To hold the
sequel's larger soundtrack, The Lost Age extends BGM into the `700+` range and
layers seven TLA-specific files into [`sdk/`](sdk).

The notes below cover sound ID ranges, four-player SFX fallback, area and battle
music rules, the IWRAM mixer, and MIDI and WAV naming, followed by the file map.
Sound ID ranges, player fallback, and VBlank ducking concepts are explained in
[Graphics & Sound](../../../../docs/tla/assets.md#sound-architecture-700-tracks-and-musicplayer2000-m4a).

## How it works, and `sdk/` overrides

- **ID dispatch and 4-player SFX fallback (`sound.c`,
  `../../include/sounds.h`):** IDs `0–79` loop as BGM, `80–99` play as jingles,
  and `100–699` play as SFX (with unused rows named `SE_UNUSED_*`). IDs `700+`
  hold 31 additional TLA BGM tracks. `slSoundFlagSet` marks every played ID for
  the Battle Arena sound test, where `L + R + Select` unlocks all tracks. Sounds
  assigned to `MUSIC_PLAYER_SE_LAST` search back through **3 prior SFX players
  (4 total)** for an idle slot before cutting off their own channel.
- **Area and battle rules (`../field/music_rules.s`,
  `../field/field_engine_encounter.c`):** `fdChooseMusic` scans priority-ordered
  area, entrance, and flag rules (Daila has 2 rules, and the World Map has 6).
  Normal battle themes pick sea music while sailing before the ship gains wings,
  or choose a theme by front-row party lead (Felix, Isaac, or Jenna). Bosses
  override the theme through `EncounterBattleMusic` (`../field/battle_music.c`).
- **IWRAM mixer and `sdk/`:** Reconstructed `m4a` routines are kept in
  [`../../../common/sdk/sound/`](../../../common/sdk/sound)
  ([SDK notes](../../../common/sdk/README.md)). Camelot's 528-sample-per-frame
  IWRAM mixer (`31,536 Hz`) places
  [`../system/resident_mixer.s`](../system/resident_mixer.s) in `system/` to
  share the `-fcall-used-r4` ABI. [`sdk/`](sdk) adds seven TLA-specific files:
  - **`mplay_main.s`:** TLA's `MPlayMain`, `ply_note`, stereo volume
    calculation, channel unlink, and the unreferenced head of a second
    `m4aSongNumStart` copy and ARM high multiply.
  - **`leftover_driver.s`, `leftover_modulation_helpers.c`,
    `midi_key_to_freq_work_copy.c`:** Unreferenced older fragments of
    `MPlayMain`, `ply_note`, the modulation commands' helpers, and
    `MidiKeyToFreq` preserved in ROM.
  - **`player_work_copy.c`, `dummy_func_work_copy.c`, and
    `bios_sound_driver_mode.s`:** TLA-specific `m4a` work copies (among them
    `m4aSoundInitWorkCopy` to `m4aSongNumStartOrChangeWorkCopy`, whose
    unlinked addresses and offset calls are symbols in `ld_script.ld` and
    `mplay_main.s`) and BIOS wrappers (`BiosSoundDriverMode`, `BiosSwi23`).
- **MIDI and WAV naming (`../../sound/`):** Music samples take their names from
  General MIDI voices or drum key slots, such as `timpani.pcm8.wav` and
  `side_stick.pcm8.wav`. SFX samples are named for the sound itself, such as
  `rumble.pcm8.wav`.

## File map

| Path                                                                                                                                                                               | Role                                                                                                                                                         |
| ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| [`sound.c`](sound.c), [`sound_test.c`](sound_test.c), [`stubs.s`](stubs.s)                                                                                                         | `slSoundPlay`, `slSoundFlagSet`, `slSoundUpdateBGMRamps`, debug sound test, and stubs                                                                        |
| [`../../include/sounds.h`](../../include/sounds.h), [`../../include/sound/sound_driver_symbols.h`](../../include/sound/sound_driver_symbols.h)                                     | All `MUS_*` and `SE_*` enums, player indices, `700+` range, and reverb definitions                                                                           |
| [`../field/music_rules.s`](../field/music_rules.s), [`../field/battle_music.c`](../field/battle_music.c), [`../field/field_engine_encounter.c`](../field/field_engine_encounter.c) | Area music rules (`fdChooseMusic`), boss battle tracks (`EncounterBattleMusic`), and ship- and front-row-aware battle music (`fdEncounterSelectBattleMusic`) |
| [`../system/resident_mixer.s`](../system/resident_mixer.s), `../system/channel_update_entry.s`                                                                                     | Camelot's 528-sample-per-frame IWRAM mixer (`-fcall-used-r4`, `31,536 Hz`)                                                                                   |
| [`../../../common/sdk/sound/`](../../../common/sdk/sound) and [`sdk/`](sdk)                                                                                                        | Reconstructed `m4a` routines plus TLA overrides and leftover ROM fragments                                                                                   |
| [`../../sound/`](../../sound)                                                                                                                                                      | MIDI songs (`songs/*.mid`), 8-bit PCM WAV samples (`direct_sound_samples/*.pcm8.wav`), voice groups, and `song_table.s`                                      |
