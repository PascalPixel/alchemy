# Codebase Map (`games/tla/src/`)

This folder holds all C source, assembly, maps, sprites, and graphics tables for
The Lost Age, organized into 13 subsystem folders (plus 5 TLA-specific
`sdk/sound/` files) that link into 15 fixed-address resident modules and 114
compressed scene overlays.

## Directory map

| Folder                                      | Division                                            | Owns                                                                                                                                                                                                                    |
| ------------------------------------------- | --------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| [`system/`](system/README.md)               | [Engine & Runtime](../../../docs/tla/engine.md)     | Boot, caller-stack `sySynch()`, 24-slot swapped-pass events, `RamHeapSlots`, `system_flags.c`, OAM/VRAM, matrices, overlays, 12 KB flash saving, link cable, 2,048-row resource directory, 528-sample/frame IWRAM mixer |
| [`game/`](game/README.md)                   | [RPG Data & Rules](../../../docs/tla/rpg-data.md)   | `gmMainRoutineRun`, expanded RPG data tables (516 items, 734 abilities, 380 enemies, 244 classes, 72 named Djinn, 29 summons), `UNIT` recalculation, 8-member party, rare counters, shared combat math                  |
| [`field/`](field/README.md)                 | [World, Scenes & Maps](../../../docs/tla/world.md)  | `fdModeRun` (step/push before battle), carrier-rider physics, movement-mode scripts, 12 new field Psynergies, World Map & Lemurian Ship, encounters, Lucky Dice, Lucky Wheels & Super Lucky Dice                        |
| [`scene/`](scene/README.md)                 | [World, Scenes & Maps](../../../docs/tla/world.md)  | 109 gameplay scene overlays (`entry.s` 7-stub table adding `scPrepareMap`), cues, `EXIT_FLAG_NONE` exits, cutscenes, Clear Data transfer, Battle Arena                                                                  |
| [`map/`](map/README.md)                     | [World, Scenes & Maps](../../../docs/tla/world.md)  | 301 `.tsv` metatile map folders (4 grids per map), height shapes, treasure spots, tileset animations, blends                                                                                                            |
| [`battle/`](battle/README.md)               | [Battle & Effects](../../../docs/tla/battle.md)     | `btRun`, 660 formations, 8-member Switch & reserve swap-in, multi-action enemy AI, build/stage/resolve actions, playback queue, zoomed backgrounds, spoils, per-action link battles                                     |
| [`battle_effect/`](battle_effect/README.md) | [Battle & Effects](../../../docs/tla/battle.md)     | 128×128 brightness canvas, palette ramps, VBlank trail decay, blitters, motes, 29 summons, and IWRAM 3D software-rasterized polygon models                                                                              |
| [`window/`](window/README.md)               | [Dialogue, Menus & Shops](../../../docs/tla/ui.md)  | `mnWindowSystemUpdate` & `mnWindowSystemUpdateBattle` (12 windows in all editions), context-Huffman decoding, text typing/backends, Pause menu & save-lock flags, shared battle/debug screens                           |
| [`menu/`](menu/README.md)                   | [Dialogue, Menus & Shops](../../../docs/tla/ui.md)  | Paginated 8-member field menu + QoL shortcuts, live-copy Djinn preview, Echo tutorial, `title_intro.c`, `credits.c` (prologue crawl & ending scroll)                                                                    |
| [`shop/`](shop/README.md)                   | [Dialogue, Menus & Shops](../../../docs/tla/ui.md)  | Shops & General Stores (`shop_tables.c`), sanctums, inns, Sunshine's Forge (`shop_forge.c`), item picker (reused by Naribwe's fortune teller)                                                                           |
| [`graphics/`](graphics/README.md)           | [Graphics & Sound](../../../docs/tla/assets.md)     | 3,422 indexed PNGs and `.tsv` tables (716 sprite rows, 105 monster strips, 126 tileset folders + 72 palettes, 82 battle backgrounds, summon textures, fonts, UI)                                                        |
| [`sound/`](sound/README.md)                 | [Graphics & Sound](../../../docs/tla/assets.md)     | `sySoundPlay` (`700+` BGM, heard-track bitfield, SFX fallback), BGM ramps, debug sound test, plus TLA driver overrides in [`sdk/sound/`](sdk/sound)                                                                     |
| [`debug/`](debug/README.md)                 | [Debugging & Modding](../../../docs/tla/modding.md) | 5 debug overlays covering 12 test rooms (`TEST0`–`TEST7`, `level.c`, `shop_test.c`, `psynergy_test.c`, `psynergy_test_2.c`)                                                                                             |

## Build layout and conventions

- **15 resident modules (`ld_script.ld`):** Always-mapped Thumb code across the
  16 MB ROM (adding Super Lucky Dice; four modules — `game`, `field_mode`,
  `menu`, `shop` — shift base addresses slightly per language edition).
  Cross-module calls jump through fixed 8-byte `*Stub` thunks (`stubs.s`).
- **114 compressed overlays (`-Os`):** Built from `src/scene/*.c` and
  `src/debug/*.c` with a 7-stub entry table (`src/scene/entry.s`, adding
  `scPrepareMap`) and build-generated import table, compressed into the
  2,048-row resource directory (`src/system/resource_directory.s`).
- **Compiler & heap access:** Main-image C compiles with `-O2 -mtune=gba`
  (emitting inline 4-byte indirect calls instead of TBS's `ip`-return helper
  macros); overlay-only C compiles with `-Os`. Subsystem heap slots live at a
  fixed address accessed through `RamHeapSlots` (`RamHeapSlots->fieldState`).
- **Two-letter prefixes:** `sy` (system), `gm` (game), `fd` (field), `sc`
  (scene), `bt` (battle), `mn` (menu/window/shop), `db` (debug). Types are
  `UPPER_SNAKE_CASE`, globals are `PascalCase`, locals and fields are
  `camelCase` ([CONTRIBUTING.md](../../../CONTRIBUTING.md#names)).
- **Sibling folders:** Public headers live in [`../include/`](../include),
  localized `.po` strings in [`../text/`](../text), and MIDI/WAV audio sources
  in [`../sound/`](../sound).
