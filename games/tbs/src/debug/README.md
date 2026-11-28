# Debug scenes

Camelot left its internal test rooms and developer menus intact on The Broken
Seal's retail cartridge behind one global flag, `DebugMode` (cleared to `0` at
boot; only an unreachable sprite viewer enables it).

## Debug mode tools

![The TBS debug scene selector opened in Vale, stepping through SPWV00, PLOGV00, WORLD, UTIL, TITLE, MENU, and GET_ITEM](https://alchemy.pascalpixel.com/guides/debug/map-select.gif)

With `DebugMode` enabled, extra button combinations open three developer menus:

- **Scene selector (`window/screens_debug.c`):** Lists all 201 scenes by
  Camelot's internal code (`SPWV00`, `PLOGV00`, `WORLD`, `TITLE`) and entrance
  ID, jumping there through the exact same mode-transition destination mechanism
  used by doors.
- **Flag editor (`window/screens_debug.c`):** Toggleable grid of all 4,096 game
  flags for jumping to any story state.
- **Palette editor (`field/field_mode_palette_editor.c`):** Live hardware
  palette editor.

`DebugMode` also unlocks walk-through-walls, cutscene skipping, single-tick
freeze/step (`DebugPaused`), one-button battle victory, a sound test, and three
stub Pause menu labels (`Rough menu`, `Recovery test`, `Restart quest`). Grep
`games/tbs/src/` for `DebugMode` for a quick tour of every hook.

## The three debug overlays (10 test scenes)

![In a dark debug test room, Isaac talks to Flint and plays the full Djinni capture sequence](https://alchemy.pascalpixel.com/guides/debug/djinn-room.gif)

| File                             | Scenes                                   | Purpose                                                                                                                                                                                                                                                                                     |
| -------------------------------- | ---------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| [`test_scenes.c`](test_scenes.c) | `TEST0`–`TEST7` (8 scenes)               | Dark room with four Djinn that join when talked to and immediately clear their caught flag for re-testing. Under 130 lines — the cleanest minimal scene overlay to read first.                                                                                                              |
| [`level.c`](level.c)             | `GET_ITEM` (**Increase item and level**) | Room for granting any item or level. International editions add an ability browser, two emote testers, `1.6×` level-editor scaling (vs. `1.7×` in `tbs-ja`), and a different Force test ([How the two games relate](../../../../docs/tla/sequel.md#it-grew-from-the-japanese-broken-seal)). |
| [`test.c`](test.c)               | `MENU` (**Menu test**)                   | NPCs that each trigger one UI test (shop, inn, sanctum, messages).                                                                                                                                                                                                                          |
