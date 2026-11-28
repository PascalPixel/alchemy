# Debug scenes

Camelot left its internal test rooms and developer menus intact on The Lost
Age's retail cartridge behind one global flag, `DebugMode` (cleared to `0` at
boot; only an unreachable sprite viewer enables it).

## Debug mode tools

![The TLA debug scene selector opened in Daila, stepping through DELY00, OTMP0008, SHR_M23, V_ENT, WORLD_END, WORLD, UTIL, SHOPTEST, and YAMTEST2](https://alchemy.pascalpixel.com/tla/guides/debug/map-select.gif)

With `DebugMode` enabled:

- **`Start + B` — Scene selector (`mnDebugSceneSelectRun` in `window/`):** Lists
  all 325 scenes by number, internal label (`DELY00`, `WORLD`, `SHOPTEST`, ...),
  and area name, jumping straight there through the standard mode-transition
  destination.
- **Flag editor (`mnDebugFlagEditorRun` in `window/`):** Toggleable grid of all
  4,096 game flags for jumping to any story state.
- **`Start + L` — Palette editor (`fdPaletteEditorRun` in `field/`):** Live
  hardware palette editor.
- **Pause menu & gameplay cheats:** Adds `Rough menu`, `Debug menu`, and
  `Restart quest` to the Pause menu, plus walk-through-walls, cutscene skipping,
  single-tick freeze/step (`DebugPaused`), one-button battle victory, sound
  test, and four hidden `gmMainRoutineRun` debug boot starts
  ([System library code](../system/README.md)). Grep `games/tla/src/` for
  `DebugMode` to locate every hook.

## The five debug overlays (12 test scenes)

The final 12 of TLA's 325 scenes live across five overlays here (each linking
[`../scene/entry.s`](../scene/entry.s) with `scInit` through `scPrepareMap`):

| File                                     | Purpose                                                                                                                                                                                                                                                                                                                    |
| ---------------------------------------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| [`test_scenes.c`](test_scenes.c)         | Shared by 8 scenes (`TEST0`–`TEST7`). Carries four one-line Djinni scripts (Flint, Fizz, Forge, Gust), though TLA empties the room's actor placement table so no Djinn spawn. At ~100 lines, it is still the shortest complete TLA scene overlay to read first.                                                            |
| [`level.c`](level.c)                     | **Increase item and level** — inherited directly from the **Japanese** _Broken Seal_ (omitting international TBS's extra testers; see [How the two games relate](../../../../docs/tla/sequel.md#it-grew-from-the-japanese-broken-seal)). Four alternate entrances turn it into rows of NPCs who each speak their own name. |
| [`shop_test.c`](shop_test.c)             | Test NPCs for shops, an inn, a Sanctum, character naming, Sunshine's Forge, and a party level-up window.                                                                                                                                                                                                                   |
| [`psynergy_test.c`](psynergy_test.c)     | Sandbox for TLA's new field Psynergies (4 Scoop spots, Cyclone leaves & warp ring, Pound torch, Parch floor, Blaze startling Kraden) plus shop/inn/Sanctum/naming NPCs.                                                                                                                                                    |
| [`psynergy_test_2.c`](psynergy_test_2.c) | Small test room with a rope, a Burst wall, a rock-scattering actor, and a step-triggered battle.                                                                                                                                                                                                                           |
