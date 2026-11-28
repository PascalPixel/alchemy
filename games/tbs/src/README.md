# Codebase Map (`games/tbs/src/`)

This folder holds all C source, assembly, maps, sprites, and graphics tables for
The Broken Seal, organized into 13 subsystem folders that link into 14
fixed-address resident modules and 96 compressed scene overlays.

## Directory map

| Folder                                      | Division                                            | Owns                                                                                                                                                         |
| ------------------------------------------- | --------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| [`system/`](system/README.md)               | [Engine & Runtime](../../../docs/tbs/engine.md)     | Boot, `sySynch()`, 20-slot events, heaps, OAM/VRAM, matrices, decompressors, overlays, flash saving, link cable, ROM header, resource directory, IWRAM mixer |
| [`game/`](game/README.md)                   | [RPG Data & Rules](../../../docs/tbs/rpg-data.md)   | `gmMainRoutineRun`, all RPG data tables, `UNIT` stat recalculation, classes, Djinn, levels, 4,096 game flags, rare counters, shared combat math              |
| [`field/`](field/README.md)                 | [World, Scenes & Maps](../../../docs/tbs/world.md)  | `fdModeRun`, 12 field requests, 64 actors & `SC_*` scripts, collision, field Psynergy, World Map, random encounters, Lucky Dice & Lucky Wheels               |
| [`scene/`](scene/README.md)                 | [World, Scenes & Maps](../../../docs/tbs/world.md)  | 93 gameplay scene overlays (`entry.s` 6-stub table), cues, exits, entrances, cutscenes, Title/File Screen/Clear Data passwords, Battle Arena                 |
| [`map/`](map/README.md)                     | [World, Scenes & Maps](../../../docs/tbs/world.md)  | 182 `.tsv` metatile map folders, height shapes, treasure spots, tileset animations, blends                                                                   |
| [`battle/`](battle/README.md)               | [Battle & Effects](../../../docs/tbs/battle.md)     | `btRun`, 380 formations, turn order, enemy AI, build/stage/resolve actions, playback queue, zoomed backgrounds, spoils, auto-battle, link battles            |
| [`battle_effect/`](battle_effect/README.md) | [Battle & Effects](../../../docs/tbs/battle.md)     | 128×128 brightness canvas, palette ramps, VBlank trail decay, blitters, motes, weapon/Psynergy/Djinni/summon animations                                      |
| [`window/`](window/README.md)               | [Dialogue, Menus & Shops](../../../docs/tbs/ui.md)  | `mnWindowSystemUpdate` (12 JA / 8 intl windows), Huffman decoding, text typing/backends, Pause menu, save UI, shared battle/debug screens                    |
| [`menu/`](menu/README.md)                   | [Dialogue, Menus & Shops](../../../docs/tbs/ui.md)  | Call-stack field menu (Psynergy, Djinn, Item, Status), live-copy Djinn preview, Flint tutorial, `title_intro.c`, `credits.c`                                 |
| [`shop/`](shop/README.md)                   | [Dialogue, Menus & Shops](../../../docs/tbs/ui.md)  | Weapon/armor/item shops (`shop_stock.c`), sanctums, inns, full-pack item picker                                                                              |
| [`graphics/`](graphics/README.md)           | [Graphics & Sound](../../../docs/tbs/assets.md)     | 2,103 indexed PNGs and `.tsv` tables (sprites, monsters, tilesets, battle backgrounds, effects, fonts, UI)                                                   |
| [`sound/`](sound/README.md)                 | [Graphics & Sound](../../../docs/tbs/assets.md)     | `sySoundPlay`, BGM volume ramps, post-jingle fade-back, stubs (over `games/common/sdk/sound/` and `games/tbs/sound/`)                                        |
| [`debug/`](debug/README.md)                 | [Debugging & Modding](../../../docs/tbs/modding.md) | 3 debug overlays covering 10 test rooms (`TEST0`–`TEST7`, `GET_ITEM`, `MENU`)                                                                                |

## Build layout and conventions

- **14 resident modules (`ld_script.ld`):** Always-mapped Thumb code at fixed
  ROM addresses so modules can grow without shifting neighbors. Cross-module
  calls jump through fixed 8-byte `*Stub` thunks (`stubs.s`) at each module's
  start.
- **96 compressed overlays:** Built from `src/scene/*.c` and `src/debug/*.c`,
  linked against `src/system/overlay/overlay.ld` with a 6-stub entry table
  (`src/scene/entry.s`) and a build-generated import table, then compressed into
  the 1,000-row resource directory (`src/system/resource_directory.s`).
- **Parts included into one object:** Large translation units (such as
  `system/system.c`, `battle/battle.c`, `shop/shop.c`) `#include` sibling `.c`
  files in exact ROM order so files stay readable while compiling into one
  matching `.o`.
- **Two-letter prefixes:** `sy` (system), `gm` (game), `fd` (field), `sc`
  (scene), `bt` (battle), `mn` (menu/window/shop), `db` (debug). Types are
  `UPPER_SNAKE_CASE`, globals are `PascalCase`, locals and fields are
  `camelCase` ([CONTRIBUTING.md](../../../CONTRIBUTING.md#names)).
- **Compiler:** Game C compiles as Thumb with Alchemy GCC (`xgcc -O2`, July 2000
  GCC 2.96 snapshot) and ARM C with GCC 2.95.2; Nintendo SDK files in
  [`games/common/sdk/`](../../common/sdk/README.md) compile with `old_agbcc`.
- **Sibling folders:** Public headers live in [`../include/`](../include),
  localized `.po` strings in [`../text/`](../text), and MIDI/WAV audio sources
  in [`../sound/`](../sound).
