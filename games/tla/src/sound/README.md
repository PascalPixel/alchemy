# Sound

All audio in The Lost Age goes through a single entry point, `sySoundPlay`
([`sound_play.c`](sound_play.c)): callers pass a numeric sound ID from
[`include/sounds.h`](../../include/sounds.h), and the ID's range determines
whether it plays as background music, a jingle, a sound effect, or a fade
control command.

## Sound ID ranges, heard-track flags, and the eight players

| Range     | Kind                      | Behavior                                                                                                                                |
| --------- | ------------------------- | --------------------------------------------------------------------------------------------------------------------------------------- |
| `0–79`    | **Music** (`MUS_*`)       | Loops continuously (`0` is `MUS_SILENCE`); requesting the track already playing is a no-op so town music carries seamlessly into houses |
| `80–99`   | **Jingle** (`MUS_*`)      | Plays once while ducking BGM to silence, then fades BGM back in automatically                                                           |
| `100–699` | **Sound effect** (`SE_*`) | Plays over music and jingles                                                                                                            |
| `700+`    | **TLA Music** (`MUS_*`)   | 31 additional looping BGM tracks added above the SFX band so shared IDs stay aligned with _The Broken Seal_                             |

Special control IDs (`SOUND_FADE_OUT_BGM`, `SOUND_FADE_OUT_ACTION_SE`,
`SOUND_FADE_OUT_EXIT_SE`) fade tracks out smoothly. Every call to `sySoundPlay`
first marks the ID in a heard-sound bitfield (`sySoundFlagSet`), which populates
the Battle Arena lobby's track selector (`L + R + Select` unlocks every track).

Under the hood, the driver exposes **8 music players**: 1 for BGM, 1 for
jingles, and 6 for sound effects. Each row of `SongTable` assigns a sound to a
player — which lets dialogue voice blips cut off cleanly without overlapping —
and TLA adds **fallback allocation** on `MUSIC_PLAYER_SE_LAST`: if that player
is busy, `sySoundPlay` walks backward to `MUSIC_PLAYER_SE_FIRST` to borrow any
idle SFX player before cutting off the oldest sound.

## Rule-based music selection and jingle fade-back

![Felix stays at Daila's inn while the screen closes to black, waits for the inn jingle to finish, and fades town music back in](https://alchemy.pascalpixel.com/tla/guides/sound/inn-fanfare.gif)

- **Area rules (`fdChooseMusic`):** Before a scene overlay loads,
  `gmMainRoutineRun` scans [`../field/music_rules.s`](../field/music_rules.s)
  (matching scene/area/entrance + optional game flag; first match wins) to pick
  area music so houses inherit their town's current story theme automatically.
- **Battle rules (`fdEncounterSelectBattleMusic`):** Boss encounters match
  [`EncounterBattleMusic`](../field/scene_rules.c) (Dullahan, Sentinel, Doom
  Dragon, etc.); link battles keep the lobby music. Otherwise,
  [`../field/field_mode_encounter.c`](../field/field_mode_encounter.c) plays
  `MUS_BATTLE_ON_THE_SEA` while sailing before the ship gains wings, or selects
  the standard battle theme from the active front row: `MUS_BATTLE_THE_LOST_AGE`
  with Felix, `MUS_BATTLE_THE_BROKEN_SEAL` with Isaac, `MUS_BATTLE_JENNA` with
  Jenna, or `MUS_BATTLE_THE_LOST_AGE` as fallback.
- **VBlank jingle ducking (`sySoundUpdateBGMRamps`):** Playing a jingle drops
  the BGM volume target to `0` while keeping music running silently. Every
  VBlank (~60 Hz), volume steps toward its target; once the jingle ends, BGM
  swells back in automatically. Because all audio timing runs on VBlank frames
  rather than game ticks, music holds exact tempo during slowdown.

## MusicPlayer2000 (m4a), TLA SDK overrides, and file map

Under `sound_play.c` sits Nintendo's GBA SDK driver, **MusicPlayer2000**
(`m4a`), playing multi-track MIDI sequences (`songs/*.mid`) over pitched 8-bit
PCM samples (`direct_sound_samples/*.pcm8.wav`, named by General MIDI voice/drum
slot or SFX use) and the four legacy Game Boy tone channels, mixed at 31,536 Hz
by Camelot's upgraded **528-sample/frame** IWRAM mixer (up from TBS's 352
samples/frame).

While most of `m4a` comes from the shared library in
[`games/common/sdk/sound/`](../../../common/sdk/sound)
([SDK documentation](../../../common/sdk/README.md)), _The Lost Age_ keeps five
game-specific SDK sound files in [`../sdk/sound/`](../sdk/sound):

- `mplay_main.s` — TLA's `MPlayMain`, `ply_note`, stereo volume calculation, and
  channel-unlink routines (plus unreferenced `m4aSoundInitWorkCopy` copies left
  in ROM).
- `leftover_driver.s` — Unreferenced older fragments of `MPlayMain`, `ply_note`,
  and `MidiKeyToFreq` preserved on the retail cartridge.
- `player_work_copy.c`, `dummy_func_work_copy.c`, and `bios_sound_driver_mode.s`
  — TLA-specific `m4a` driver work copies and BIOS software interrupt wrappers
  (`BiosSoundDriverMode`, `BiosSwi23`).

| Path                                                                                                                                           | Role                                                                                                                                           |
| ---------------------------------------------------------------------------------------------------------------------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------- |
| [`sound_play.c`](sound_play.c), [`sound_test.c`](sound_test.c), [`stubs.s`](stubs.s)                                                           | `sySoundPlay`, `sySoundUpdateBGMRamps`, heard-sound bitfield, debug sound test, and exported stubs                                             |
| [`../../include/sounds.h`](../../include/sounds.h), [`../../include/sound/sound_driver_symbols.h`](../../include/sound/sound_driver_symbols.h) | All `MUS_*`/`SE_*` enums (unused tracks marked `SE_UNUSED_*`), player indices, `700+` BGM range, and reverb definitions                        |
| [`../field/music_rules.s`](../field/music_rules.s), [`../field/scene_rules.c`](../field/scene_rules.c)                                         | Priority-ordered area music rules (`fdChooseMusic`) and boss battle music table (`EncounterBattleMusic`)                                       |
| [`../system/mixer_render.s`](../system/mixer_render.s), `resident_mixer*.s`                                                                    | Camelot's upgraded 528-sample/frame IWRAM mixer (`-fcall-used-r4`)                                                                             |
| [`../../../common/sdk/sound/`](../../../common/sdk/sound) & [`../sdk/sound/`](../sdk/sound)                                                    | Shared m4a sound driver ([`games/common/sdk/README.md`](../../../common/sdk/README.md)) plus TLA's driver overrides and leftover ROM fragments |
| [`../../sound/`](../../sound)                                                                                                                  | Editable MIDI songs (`songs/*.mid`), 8-bit PCM WAV samples (`direct_sound_samples/*.pcm8.wav`), voice groups, and `song_table.s`               |
