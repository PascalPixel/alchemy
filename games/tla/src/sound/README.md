# Audio Engine & Assets (`games/tla/src/sound/`)

This folder implements The Lost Age's high-level audio API (`sySoundPlay` in
[`sound_play.c`](sound_play.c)), heard-track bitfield, BGM ramps, and debug
sound test, alongside TLA's `sdk/sound/` overrides and MIDI/WAV sources. For
sound ID ranges, player fallback, and VBlank ducking concepts, see
[Graphics & Sound](../../../../docs/tla/assets.md#sound-architecture-700-tracks-and-musicplayer2000-m4a).

## Engine notes and `../sdk/sound/` overrides

- **ID dispatch & 4-player SFX fallback (`sound_play.c`,
  `../../include/sounds.h`):** `0–79` loop as BGM, `80–99` play as jingles,
  `100–699` play as SFX (unused rows named `SE_UNUSED_*`), and `700+` hold 31
  additional TLA BGM tracks. `sySoundFlagSet` marks every played ID for the
  Battle Arena sound test (`L + R + Select` unlocks all tracks). Sounds assigned
  to `MUSIC_PLAYER_SE_LAST` search back through **3 prior SFX players (4
  total)** for an idle slot before cutting off their own channel.
- **Area & battle rules (`../field/music_rules.s`,
  `../field/field_mode_encounter.c`):** `fdChooseMusic` scans priority-ordered
  area/entrance/flag rules (Daila has 2 rules; World Map has 6). Normal battle
  themes pick sea music while sailing before the ship gains wings, or select by
  front-row party lead (Felix, Isaac, or Jenna); bosses override via
  `EncounterBattleMusic` (`../field/scene_rules.c`).
- **IWRAM mixer & `../sdk/sound/`:** Shared `m4a` code lives in
  [`../../../common/sdk/sound/`](../../../common/sdk/sound)
  ([SDK notes](../../../common/sdk/README.md)), while Camelot's 528-sample/frame
  IWRAM mixer (`31,536 Hz`) places
  [`../system/mixer_render.s`](../system/mixer_render.s) in `system/` to share
  the `-fcall-used-r4` ABI. [`../sdk/sound/`](../sdk/sound) adds five
  TLA-specific files:
  - `mplay_main.s` — TLA's `MPlayMain`, `ply_note`, stereo volume calculation,
    channel unlink, and unreferenced `m4aSoundInitWorkCopy` ROM copies.
  - `leftover_driver.s` — Unreferenced older fragments of `MPlayMain`,
    `ply_note`, and `MidiKeyToFreq` preserved in ROM.
  - `player_work_copy.c`, `dummy_func_work_copy.c`, `bios_sound_driver_mode.s` —
    TLA-specific `m4a` work copies and BIOS wrappers (`BiosSoundDriverMode`,
    `BiosSwi23`).
- **MIDI & WAV naming (`../../sound/`):** Music samples are named for their
  General MIDI voice or drum key slot (e.g., `timpani.pcm8.wav`,
  `side_stick.pcm8.wav`), and SFX samples for their sound (`rumble.pcm8.wav`).

## File map

| Path                                                                                                                                                                         | Role                                                                                                                                                     |
| ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | -------------------------------------------------------------------------------------------------------------------------------------------------------- |
| [`sound_play.c`](sound_play.c), [`sound_test.c`](sound_test.c), [`stubs.s`](stubs.s)                                                                                         | `sySoundPlay`, `sySoundFlagSet`, `sySoundUpdateBGMRamps`, debug sound test, and stubs                                                                    |
| [`../../include/sounds.h`](../../include/sounds.h), [`../../include/sound/sound_driver_symbols.h`](../../include/sound/sound_driver_symbols.h)                               | All `MUS_*`/`SE_*` enums, player indices, `700+` range, and reverb definitions                                                                           |
| [`../field/music_rules.s`](../field/music_rules.s), [`../field/scene_rules.c`](../field/scene_rules.c), [`../field/field_mode_encounter.c`](../field/field_mode_encounter.c) | Area music rules (`fdChooseMusic`), boss battle tracks (`EncounterBattleMusic`), and ship-/front-row-aware battle music (`fdEncounterSelectBattleMusic`) |
| [`../system/mixer_render.s`](../system/mixer_render.s), `resident_mixer*.s`                                                                                                  | Camelot's 528-sample/frame IWRAM mixer (`-fcall-used-r4`, `31,536 Hz`)                                                                                   |
| [`../../../common/sdk/sound/`](../../../common/sdk/sound) & [`../sdk/sound/`](../sdk/sound)                                                                                  | Shared `m4a` driver plus TLA overrides and leftover ROM fragments                                                                                        |
| [`../../sound/`](../../sound)                                                                                                                                                | Editable MIDI songs (`songs/*.mid`), 8-bit PCM WAV samples (`direct_sound_samples/*.pcm8.wav`), voice groups, and `song_table.s`                         |
