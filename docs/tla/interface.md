# The menu engine

Every bordered UI box in The Lost Age — villager dialogue, battle messages, the
8-member field menu, the Pause menu, shops, sanctums, inns, and Sunshine's forge
— is driven by one shared menu engine (`window/`, `menu/`, `shop/`).

It rests on two patterns from [The system library](system.md): one per-tick
event (`mnWindowSystemUpdate`) animates and types into every open window, and
every menu or counter is a blocking C function running its own `sySynch(1)`
input loop and returning directly to its caller.

## Windows

![Slowed-down view of a guest's dialogue box in Daila's inn growing from its center, typing two pages, and shrinking back to its center](https://alchemy.pascalpixel.com/tla/guides/window/window-zoom.gif)

A [window](glossary.md#window-and-message) draws its border and fill as tiles on
the UI background layer, while its letters, portrait, and cursor hand are
sprites (or tile strips) freed when the window closes. Unlike _The Broken Seal_
(which dropped international editions to 8), _The Lost Age_ supports **12
simultaneous windows** in every language edition.

Callers request a window (`mnWindowCreate`) and wait in `sySynch(1)` while
`mnWindowSystemUpdate` animates borders, types up to 3 active messages, and
prepares the UI tilemap for VBlank upload. Changing **Window Color** in Settings
updates every box in the game at once
([Windows](../../games/tla/src/window/README.md)).

## Messages

![Felix asks Daila's innkeeper for a room; the night's price is dynamically filled into the sentence beside Yes/No and Your Coins](https://alchemy.pascalpixel.com/tla/guides/window/message-blanks.gif)

All game text lives in `games/tla/text/<lang>.po` and is referenced by symbol
(`MSGNO(...)`), stored on the cartridge with **context-sensitive Huffman
compression** (each decoded character picks the Huffman tree for the next).

Displaying a [message](glossary.md#window-and-message) takes two steps:
`mnMessageDecode` unpacks the string and fills dynamic placeholders (character
names, typed numeric/item arguments, European grammar tags) into a 512-entry
ring buffer; then `mnWindowSystemUpdate` types it a few glyphs per tick (or
8/tick in battle), right-justifying lines and pausing at `{page_break}` and
`{end_wait}` control codes.

## Menus

![Felix opens the field menu in Daila, steps across the icons to Status, opens the Status screen, and closes back with B](https://alchemy.pascalpixel.com/tla/guides/menu/menus.gif)

```mermaid
%%{init: {"theme": "base", "themeVariables": {"lineColor": "#9AA3AE", "edgeLabelBackground": "#FFFFFF"}, "flowchart": {"curve": "basis", "padding": 12}}}%%
flowchart LR
  field(["🏡 Field mode"]) -- "A facing NPC" --> talk(["Scene talk script"])
  talk -- "Across counter" --> counter(["Shop / Sanctum / Inn / Forge"])
  field -- "A facing nothing, or Select" --> menu(["Field menu (Psynergy / Djinn / Item / Status)"])
  field -- "Start" --> pause(["Pause menu (Save / Sleep / Settings)"])
  classDef mode fill:#D2EEF3,stroke:#7FC3D0,color:#1E5966
  classDef request fill:#FBE7C6,stroke:#E0B46A,color:#7A5212
  class field mode
  class talk,counter,menu,pause request
```

Opening the field menu does not switch modes: `fdModeRun` hides actors, suspends
overlay events, and calls the menu directly as a C function. Each screen chains
nested blocking prompts (`A` descends, `B` returns up one level, and `Start`
sets a flag that unwinds every prompt cleanly back to the icons).

**Party-only actions** (casting Cure, equipping gear, moving Djinn) execute
directly inside the menu; **world-affecting actions** (casting Frost, Lash,
Scoop) record the caster and ability in `FIELD_STATE`, set a field Psynergy
request, and close every window before `fdModeRun` runs the spell.

To accommodate an **8-member party**, screens paginate 4 members per page,
Status lets `L`/`R` reorder who fights in front, Item adds `L + A` sorting and
hold-`R` equipment preview, and Djinn adds `Select` help.

## Shops, sanctums, inns, and Sunshine's forge

![Felix talks to Daila's shopkeeper across the counter and buys an Herb, dropping coins from 500 to 490](https://alchemy.pascalpixel.com/tla/guides/shop/shop.gif)

Counter visits start as ordinary NPC talk
[scripts](glossary.md#script-and-script-command) that call the counter UI as a
blocking function when Felix faces the keeper across the counter.

Alongside Weapon, Armor, and Item shops, TLA adds **General Stores** (which
resell global rare artifacts of every category) and **Sunshine's forge** in
Yallam (`shop_forge.c`): handing Sunshine a forgeable stone or rusty weapon
rolls its weighted recipe from `shop_tables.c` immediately, stores the result in
`MainRoutineStateWork`, and makes it ready for purchase from his wife once you
talk to Yallam's innkeeper. Sanctums share one animation across all four healing
services, and inns bill only for living party members.

## Saving and the Pause menu

Pressing `Start` on the field opens the Pause menu (Save, Sleep, Settings; two
game flags can disable saving in restricted scenes). Each save slot stores a
short summary header alongside its 12 KB copy so the File Screen lists files
without reading full saves ([Saving](system.md#saving)).

## Folder guides in this division

- [Windows](../../games/tla/src/window/README.md) — 12-window animation/typing
  event, `mnWindowSystemUpdateBattle`, context Huffman decoding, Pause menu,
  saving UI, and shared battle/debug screens.
- [Menus](../../games/tla/src/menu/README.md) — Paginated 8-member field menu,
  live-copy Djinn preview, self-playing Echo tutorial, title intro, prologue
  crawl, ending scroll, and credits.
- [Shops](../../games/tla/src/shop/README.md) — Shops & General Stores,
  sanctums, inns, Sunshine's forge (`shop_forge.c`), `shop_tables.c`, and item
  picker.
