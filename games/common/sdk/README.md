# Reconstructed Flash & Audio Libraries (`games/common/sdk/`)

This page is a guide to the `games/common/sdk/` folder of the Alchemy project.
It contains reconstructed flash and MusicPlayer2000 (`m4a`) routines matching
the libraries linked into both Golden Sun cartridges.

Both games compile these shared C and assembly reconstructions for chip
identification, sector erases, timing waits, and byte programming on the 64 KB
flash save chip (`flash/`), and for the MusicPlayer2000 (`sound/`, known as
`m4a` in other GBA reconstructions) audio driver.

Camelot's own higher-level wrappers stay inside each game's tree. Save sector
management lives in `sl_bup.c`, audio volume ramps live in `sound/`, and
Camelot's custom IWRAM mixers sit beside each game's system library.

## Directory contents

- **`flash/`:**
  - `flash.c`: Chip detection and timing helpers.
  - `sst.c`, `atmel.c`, `program_flash_sector.c`: Vendor-specific erase and
    write routines.
  - `flashsst.c`, `flashmx.c`, `flashat.c`, `flashtab.c`: Chip parameter structs
    and lookup table.
- **`sound/`:**
  - `sound.c`: Initialisation (`m4aSoundInit`) and music-player control API.
  - `driver.c`: Core sequencer, CGB channel control, and track commands.
  - `tables.c`: Jump table and pitch lookup tables.
  - `clear_buffer.s`, `mixer.s`, `umul_high.s`: MusicPlayer2000's assembly for
    the song commands, `RealClearChain` and the modulation helpers, IWRAM
    mixing, and `SoundMain` math, in the order pret's `m4a_1.s` has them.
  - `sound_info.inc`: `SOUND_INFO_PTR`, `ID_NUMBER`, and struct offsets for this
    assembly and for each game's sound assembly, under the names
    `sound_driver_types.h` gives them in C.
- **Headers and assembly includes:** `flash.h`, `flash_data.h`,
  `sound_driver.h`, `sound_driver_types.h` (included from game code as
  `#include "sdk/..."`), and `hardware.inc` (GBA hardware registers, DMA/IRQ
  bits, and CPU modes for SDK and game assembly).

## Compiler routing and per-game configuration

Each edition builds its own objects under `out/<edition>/obj/games/common/sdk/`:

- `flash.c`, `sst.c`, `atmel.c`, and `program_flash_sector.c` (`FLASH_C` in the
  root `Makefile`) compile with **`old_agbcc -O`**.
- `sound.c`, `driver.c`, `tables.c`, and TLA's `player_work_copy.c` and
  `midi_key_to_freq_work_copy.c` in `games/tla/src/sound/sdk/` (`SOUND_C` in the root `Makefile`) compile with
  **`old_agbcc -O2`**.
- The chip parameter tables and `empty_callback.c` compile with the game's
  primary GCC toolchain.

The only differences between the compiled objects of the two games are three
constants supplied by each game's `include/sdk_config.h`:

| Macro               | _The Broken Seal_ | _The Lost Age_ | Purpose                                                           |
| ------------------- | ----------------- | -------------- | ----------------------------------------------------------------- |
| `RamMPlayJumpTable` | `0x02004000`      | `0x02006800`   | EWRAM address of the m4a jump table                               |
| `RamSoundMixer`     | `0x03007000`      | `0x03006000`   | IWRAM destination where `m4aSoundInit` copies `.iwram_mixer`      |
| `SOUND_GAME_MODE`   | `0x0097F800`      | `0x0099FA00`   | Initial `SoundMode` value (polyphony, master volume, sample rate) |

> **Matching note:** These three constants must stay literal numbers rather than
> linker symbols. Replacing `RamMPlayJumpTable` with a linked symbol changes
> `old_agbcc`'s code generation in `driver.c` and breaks ROM matching in both
> games. `RamSoundMixer` must match `.iwram_mixer` in the game's `ld_script.ld`.

Everything else (`types.h`, hardware register definitions, `BiosCpuSet`,
`SongTable`, and linker symbols `slSoundMainRAMRom` and `MixerCallViaR3Rom`)
comes from the active game's headers and linker script.

## What stays inside each game

- **`include/sound/sound_driver_symbols.h`:** Camelot's per-game sound ID
  ranges, player assignments, reverb codes, and volume ramp definitions.
- **`src/system/{channel_update_entry.s, resident_mixer.s}`:** Camelot's custom
  IWRAM mixer. The Broken Seal mixes 352 samples per frame, while The Lost Age
  mixes 528 samples per frame with different instructions.
- **`games/tla/src/sound/sdk/`:** Extra SDK bytes present only on _The Lost
  Age_'s cartridge. This folder holds TLA's active `MPlayMain` and `ply_note`
  (`mplay_main.s`), unreferenced older driver copies (`leftover_driver.s`,
  `player_work_copy.c`, `dummy_func_work_copy.c`), and two unused BIOS wrappers
  (`bios_sound_driver_mode.s`). Because TLA overrides `MPlayMain` and
  `ply_note`, the shared definitions in `clear_buffer.s` are marked weak so that
  TBS links them while TLA overrides them.
