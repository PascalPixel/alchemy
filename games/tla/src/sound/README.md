# Audio Engine & Assets (`games/tla/src/sound/`)

The high-level music and sound effects engine that scores Golden Sun: The Lost
Age lives here.

Every town theme, battle track, jingle, and spell sound runs through
`sySoundPlay` in [`sound_play.c`](sound_play.c), which also manages BGM volume
ramps, the debug sound test, and the heard-track bitfield for the Battle Arena.
To hold the sequel's larger soundtrack, The Lost Age extends BGM into the `700+`
range and layers five TLA-specific files into `sdk/sound/`.

Use the engine notes to trace sound ID ranges, four-player SFX fallback, area
and battle music rules, the IWRAM mixer, and MIDI and WAV naming, then check the
file map. For sound ID ranges, player fallback, and VBlank ducking concepts, see
[Graphics & Sound](../../../../docs/tla/assets.md#sound-architecture-700-tracks-and-musicplayer2000-m4a).

## Engine notes and `../sdk/sound/` overrides

- **ID dispatch and 4-player SFX fallback (`sound_play.c`,
  `../../include/sounds.h`):** IDs `0–79` loop as BGM, `80–99` play as jingles,
  and `100–699` play as SFX (with unused rows named `SE_UNUSED_*`). IDs `700+`
  hold 31 additional TLA BGM tracks. `sySoundFlagSet` marks every played ID for
  the Battle Arena sound test, where `L + R + Select` unlocks all tracks. Sounds
  assigned to `MUSIC_PLAYER_SE_LAST` search back through **3 prior SFX players
  (4 total)** for an idle slot before cutting off their own channel.
- **Area and battle rules (`../field/music_rules.s`,
  `../field/field_mode_encounter.c`):** `fdChooseMusic` scans priority-ordered
  area, entrance, and flag rules (Daila has 2 rules, and the World Map has 6).
  Normal battle themes pick sea music while sailing before the ship gains wings,
  or choose a theme by front-row party lead (Felix, Isaac, or Jenna). Bosses
  override the theme through `EncounterBattleMusic` (`../field/scene_rules.c`).
- **IWRAM mixer and `../sdk/sound/`:** Shared `m4a` code lives in
  [`../../../common/sdk/sound/`](../../../common/sdk/sound)
  ([SDK notes](../../../common/sdk/README.md)). Camelot's 528-sample-per-frame
  IWRAM mixer (`31,536 Hz`) places
  [`../system/mixer_render.s`](../system/mixer_render.s) in `system/` to share
  the `-fcall-used-r4` ABI. [`../sdk/sound/`](../sdk/sound) adds five
  TLA-specific files:
  - **`mplay_main.s`:** TLA's `MPlayMain`, `ply_note`, stereo volume
    calculation, channel unlink, and unreferenced `m4aSoundInitWorkCopy` ROM
    copies.
  - **`leftover_driver.s`:** Unreferenced older fragments of `MPlayMain`,
    `ply_note`, and `MidiKeyToFreq` preserved in ROM.
  - **`player_work_copy.c`, `dummy_func_work_copy.c`, and
    `bios_sound_driver_mode.s`:** TLA-specific `m4a` work copies and BIOS
    wrappers (`BiosSoundDriverMode`, `BiosSwi23`).
- **MIDI and WAV naming (`../../sound/`):** Music samples take their names from
  General MIDI voices or drum key slots, like `timpani.pcm8.wav` and
  `side_stick.pcm8.wav`. SFX samples are named for the sound itself, like
  `rumble.pcm8.wav`.

## File map

| Path                                                                                                                                                                         | Role                                                                                                                                                         |
| ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| [`sound_play.c`](sound_play.c), [`sound_test.c`](sound_test.c), [`stubs.s`](stubs.s)                                                                                         | `sySoundPlay`, `sySoundFlagSet`, `sySoundUpdateBGMRamps`, debug sound test, and stubs                                                                        |
| [`../../include/sounds.h`](../../include/sounds.h), [`../../include/sound/sound_driver_symbols.h`](../../include/sound/sound_driver_symbols.h)                               | All `MUS_*` and `SE_*` enums, player indices, `700+` range, and reverb definitions                                                                           |
| [`../field/music_rules.s`](../field/music_rules.s), [`../field/scene_rules.c`](../field/scene_rules.c), [`../field/field_mode_encounter.c`](../field/field_mode_encounter.c) | Area music rules (`fdChooseMusic`), boss battle tracks (`EncounterBattleMusic`), and ship- and front-row-aware battle music (`fdEncounterSelectBattleMusic`) |
| [`../system/mixer_render.s`](../system/mixer_render.s), `resident_mixer*.s`                                                                                                  | Camelot's 528-sample-per-frame IWRAM mixer (`-fcall-used-r4`, `31,536 Hz`)                                                                                   |
| [`../../../common/sdk/sound/`](../../../common/sdk/sound) and [`../sdk/sound/`](../sdk/sound)                                                                                | Shared `m4a` driver plus TLA overrides and leftover ROM fragments                                                                                            |
| [`../../sound/`](../../sound)                                                                                                                                                | Editable MIDI songs (`songs/*.mid`), 8-bit PCM WAV samples (`direct_sound_samples/*.pcm8.wav`), voice groups, and `song_table.s`                             |
