# Audio Engine & Assets (`games/tla/src/sound/`)

Everything heard in The Lost Age passes through one call, `sySoundPlay` in
[`sound_play.c`](sound_play.c): a single numeric ID decides whether to play
classic BGM, play one of TLA's `700+` sequel tracks, duck music for a jingle,
layer an SFX with overflow fallback, or trigger a fade sentinel. For conceptual
background, see
[Graphics & Sound](../../../../docs/tla/assets.md#sound-architecture-700-tracks-and-musicplayer2000-m4a).

## Sound IDs, 4-player SFX fallback, and music rules

![Felix scoops up a Psy Crystal in Daila, playing the treasure jingle over town music](https://alchemy.pascalpixel.com/tla/guides/field/scoop.gif)

- **ID ranges (`../../include/sounds.h`):** `0–79` (`MUS_*`) play BGM (repeating
  the active track is a no-op across indoor doors), `80–99` play jingles,
  `100–699` (`SE_*`) play sound effects, and **`700+`** holds 31 additional TLA
  BGM tracks (unused rows carry `SE_UNUSED_*` names). Every played sound sets a
  bit via `sySoundFlagSet` that unlocks tracks in the Battle Arena sound test
  (holding `L + R + Select` while opening the lobby unlocks all of them).
- **Eight players with overflow fallback:** One player for BGM, one for jingles,
  and six for SFX. Sounds targeting the last SFX player (`MUSIC_PLAYER_SE_LAST`)
  look back through **three prior SFX players (four total)** for a free slot
  before cutting off their own channel.
- **Area & front-row battle music (`../field/music_rules.s`,
  `../field/field_mode_encounter.c`):** `fdChooseMusic` scans priority-ordered
  area/entrance/flag rules (Daila has 2 rules; the World Map has 6). Standard
  battle themes check who stands in the active front four: Felix's theme if
  Felix is in front, Isaac's if Isaac is without Felix, and Jenna's if Jenna is
  there without either.

## Jingle ducking, the IWRAM mixer, and `../sdk/sound/`

![Felix stays at Daila's inn while the inn fanfare plays and the screen stays dark before morning returns](https://alchemy.pascalpixel.com/tla/guides/sound/inn-fanfare.gif)

A jingle never stops town BGM — it ducks BGM volume to zero in VBlank while the
song keeps running silently, then fades it back in over roughly a second as if
the band had played through the night. All timing runs in VBlank frames so music
holds tempo during visual slowdown.

Most of Nintendo's MusicPlayer2000 (`m4a`) driver lives in
[`games/common/sdk/sound/`](../../../common/sdk/sound)
([SDK notes](../../../common/sdk/README.md)), while Camelot's 528-sample/frame
IWRAM mixer places [`../system/mixer_render.s`](../system/mixer_render.s) inside
`system/` because it shares the `-fcall-used-r4` ABI.
[`../sdk/sound/`](../sdk/sound) holds five TLA-specific files:

- `mplay_main.s` — TLA's `MPlayMain`, `ply_note`, stereo volume calculation, and
  channel-unlink routines (plus unreferenced `m4aSoundInitWorkCopy` copies
  preserved on the retail cartridge).
- `leftover_driver.s` — Unreferenced older fragments of `MPlayMain`, `ply_note`,
  and `MidiKeyToFreq` preserved in ROM.
- `player_work_copy.c`, `dummy_func_work_copy.c`, `bios_sound_driver_mode.s` —
  TLA-specific `m4a` work copies and BIOS software interrupt wrappers
  (`BiosSoundDriverMode`, `BiosSwi23`).

Editable songs (`songs/*.mid`) and 8-bit PCM WAV samples
(`direct_sound_samples/*.pcm8.wav`) live in [`../../sound/`](../../sound), with
music samples named by General MIDI voice or drum key slot (e.g.,
`timpani.pcm8.wav`, `side_stick.pcm8.wav`) and SFX samples named by sound
(`rumble.pcm8.wav`).

## File map

| Path                                                                                                                                                                         | Role                                                                                                                                                     |
| ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | -------------------------------------------------------------------------------------------------------------------------------------------------------- |
| [`sound_play.c`](sound_play.c), [`sound_test.c`](sound_test.c), [`stubs.s`](stubs.s)                                                                                         | `sySoundPlay`, `sySoundFlagSet` heard-track bitfield, `sySoundUpdateBGMRamps`, debug sound test, and stubs                                               |
| [`../../include/sounds.h`](../../include/sounds.h), [`../../include/sound/sound_driver_symbols.h`](../../include/sound/sound_driver_symbols.h)                               | All `MUS_*`/`SE_*` enums, player indices, `700+` range, and reverb definitions                                                                           |
| [`../field/music_rules.s`](../field/music_rules.s), [`../field/scene_rules.c`](../field/scene_rules.c), [`../field/field_mode_encounter.c`](../field/field_mode_encounter.c) | Area music rules (`fdChooseMusic`), boss battle tracks (`EncounterBattleMusic`), and ship-/front-row-aware battle music (`fdEncounterSelectBattleMusic`) |
| [`../system/mixer_render.s`](../system/mixer_render.s), `resident_mixer*.s`                                                                                                  | Camelot's upgraded 528-sample/frame IWRAM mixer (`-fcall-used-r4`, 31,536 Hz)                                                                            |
| [`../../../common/sdk/sound/`](../../../common/sdk/sound) & [`../sdk/sound/`](../sdk/sound)                                                                                  | Shared `m4a` driver plus TLA overrides and leftover ROM fragments                                                                                        |
| [`../../sound/`](../../sound)                                                                                                                                                | Editable MIDI songs (`songs/*.mid`), 8-bit PCM WAV samples (`direct_sound_samples/*.pcm8.wav`), voice groups, and `song_table.s`                         |
