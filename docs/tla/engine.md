# Engine & Runtime

The system library is the runtime foundation of Golden Sun: The Lost Age. It
owns boot, top-level mode switching across five gameplay modes, the caller-stack
blocking tick loop (`sySynch`), the 24-slot swapped-pass event scheduler,
fixed-address `RamHeapSlots`, 4,096 game flags (`system_flags.c`), 114 `-Os`
scene overlays, 12 KB copy-on-write flash saving, and link-cable I/O.

Four core ideas explain how the whole program hangs together.

## 1. The mode loop and cold starts

![Felix walks through a cave in the Kandorean Temple until a random battle with an Angle Worm starts, wins, and returns to the same spot](https://alchemy.pascalpixel.com/tla/guides/overworld/battle-return.gif)

Power-on and soft reset (`A + B + Select + Start`) both run `syInit`
(`system_start_up.c`), which clears RAM, copies hot ARM routines into IWRAM,
enables interrupts, and enters `gmMainRoutineRun` (`game/main_routine.c`), which
never returns.

`gmMainRoutineRun` is a coarse-grained **mode loop**, not a per-frame loop. Each
iteration runs one complete gameplay [mode](glossary.md#mode) to completion and
then launches the next:

```mermaid
%%{init: {"theme": "base", "themeVariables": {"lineColor": "#9AA3AE", "edgeLabelBackground": "#FFFFFF"}, "flowchart": {"curve": "basis", "padding": 12}}}%%
flowchart TD
  loop(["gmMainRoutineRun: wipe heaps & events, read next mode"])
  loop --> field(["🏡 Field mode (one scene)"])
  loop --> battle(["⚔️ Battle mode (MODE_BATTLE)"])
  loop --> dice(["🎲 Lucky Dice (MODE_DICE)"])
  loop --> wheels(["🎰 Lucky Wheels (MODE_SLOTS)"])
  loop --> superdice(["🎲 Super Lucky Dice (MODE_SUPER_DICE)"])
  field & battle & dice & wheels & superdice --> ret(["Mode returns exit/result in MainRoutineStateWork"])
  ret --> loop
  classDef mainRoutine fill:#DDE3EC,stroke:#8FA0B8,color:#2E3C50
  classDef mode fill:#D2EEF3,stroke:#7FC3D0,color:#1E5966
  classDef request fill:#FBE7C6,stroke:#E0B46A,color:#7A5212
  class loop mainRoutine
  class field,battle,dice,wheels,superdice mode
  class ret request
```

- **Field mode** runs one scene (a town, dungeon floor, World Map, Title Screen,
  File Screen, or Battle Arena lobby) until the party leaves or requests another
  mode.
- **Battle mode** (`MODE_BATTLE`) runs one fight and writes back `won`, `fled`,
  or `lost`.
- **Minigames** run Lucky Dice (`MODE_DICE`), Lucky Wheels (`MODE_SLOTS`), and
  The Lost Age's new **Super Lucky Dice** (`MODE_SUPER_DICE`) in Contigo's tent.
- **Menus, shops, and the forge are not modes.** They are blocking C functions
  called inside field mode that return directly to their caller.

Between every two modes, `gmMainRoutineRun` resets everything: it clears the
event callback table, empties both bump allocators (`IwramHeap`, `EwramHeap`),
stops looping sounds, and disables HBlank line effects. Returning from a
Kandorean Temple random battle rebuilds the cave from scratch rather than
resuming it from memory.

Only **four persistent global blocks** outside the heaps survive a mode
transition:

- **`MainRoutineStateWork`** — Party order, coins, play time, settings,
  Sunshine's Forge state, next mode/destination, and the last mode's outcome.
- **`GameFlags`** — 4,096 boolean bits (managed by `system_flags.c`, including
  two 256-bit auto-clearing temporary ranges; see
  [RPG Data & Rules](rpg-data.md#game-flags-and-auto-clearing-puzzle-state)).
- **`CharacterUnits`** — Persistent 332-byte `UNIT` stats, inventory, Djinn, and
  Psynergy records for all eight playable characters.
- **`SnapshotObjects`** — Saved positions and facings of every actor in the
  current scene, captured before entering battle or writing a save.

Consider Obaba in the caverns above Champa: the cutscene script writes win and
loss destinations into `MainRoutineStateWork`, requests `MODE_BATTLE`, and lets
field mode end. Battle mode knows nothing about Champa; `gmReturnFromMode` reads
the outcome and launches a fresh field mode at the matching destination.

## 2. The blocking tick loop (`sySynch`) and events

![Felix talks to the man by the pond in Daila: a dialogue box opens at the top of the screen, types two pages with a bobbing arrow, and closes](https://alchemy.pascalpixel.com/tla/guides/window/talk.gif)

Rather than an inverted top-level frame loop, The Lost Age puts its tick loop
inside one blocking function, `sySynch(Sint32 ticks)` (`system_frame.c`):

```c
void sySynch(Sint32 ticks)
{
    for (Sint32 i = 0; i < ticks; i++)
    {
        syExecuteEvent(EVENT_PASS_TICK); /* run tick-pass callbacks, highest priority first */
        syOAMBuildBuffer(...);           /* flatten depth-sorted sprites into shadow OAM */
        TickRenderPending = 1;           /* mark this tick ready for VBlank */
        /* halt CPU until VBlank commits the frame to hardware */
        /* clear OAM buckets, increment TickCount, update key repeat & idle sleep */
    }
}
```

Calling `sySynch(10)` executes ten full game ticks inline and returns to the
next line of C. Unlike _The Broken Seal_, TLA's `sySynch()` runs events directly
on the caller's stack without relocating it.

```mermaid
%%{init: {"theme": "base", "themeVariables": {"lineColor": "#9AA3AE", "edgeLabelBackground": "#FFFFFF"}, "flowchart": {"curve": "basis", "padding": 12}}}%%
flowchart LR
  caller(["Foreground C calls sySynch(n)"]) --> events(["Tick-pass events run by priority"])
  events --> oam(["Sprites flattened to shadow OAM"])
  oam --> ready(["TickRenderPending = 1"])
  ready --> vblank(["Halt until VBlank commits frame"])
  vblank -- "ticks left" --> events
  vblank -- "done: returns" --> caller
  classDef code fill:#DDE3EC,stroke:#8FA0B8,color:#2E3C50
  classDef tick fill:#D2EEF3,stroke:#7FC3D0,color:#1E5966
  classDef hardware fill:#FBE7C6,stroke:#E0B46A,color:#7A5212
  class caller code
  class events,oam,ready tick
  class vblank hardware
```

This single-coroutine model lets cutscenes, menus, shops, and battle effects
read top to bottom as straight C, using the call stack itself as the state
machine.

### Per-tick events vs. actor scripts

An **[event](glossary.md#event)** (`EVENT` in `EventBuf`, expanded to **24**
slots in TLA) is a registered per-tick C callback — _not_ a cutscene (cutscenes
are blocking C scripts). Events split into two passes by priority high byte
(swapped relative to TBS so VBlank callbacks sort to the front):
`EVENT_PASS_VBLANK = 0xC80` runs inside `syVBlankHandler`, while
`EVENT_PASS_TICK = 0x480` runs inside `sySynch()`.

Four rules keep this deterministic:

- **Events run only inside `sySynch()`.** If foreground code stops calling
  `sySynch()`, nothing in the world moves.
- **Events must never call `sySynch()`** (or add/re-sort events mid-pass).
- **One event drives an entire subsystem.** One event
  (`fdActorUpdateAllOnField`) steps all 64 actors each tick, followed by
  `fdActorMoveWithCarriers` for riding actors; individual NPCs pause using
  non-blocking `SC_WAIT(n)` countdowns inside their bytecode
  [actor script](glossary.md#actor-and-actor-script).
- **Event slots carry no user data.** Persistent state lives in a numbered heap
  slot accessed at a fixed address through `RamHeapSlots` (e.g.,
  `RamHeapSlots->fieldState`).

| Context                                                        | Caller                            | May call `sySynch()`? |
| -------------------------------------------------------------- | --------------------------------- | --------------------- |
| Foreground code (modes, scripts, menus, shops, battle effects) | `gmMainRoutineRun` and each other | **Yes**               |
| Tick-pass `EVENT` callback                                     | `sySynch()`                       | **No**                |
| Actor script opcode (`SC_*`)                                   | `fdActorUpdateAllOnField`         | **No**                |
| VBlank IRQ handler and VBlank-pass events                      | GBA hardware interrupt            | **No**                |

To animate multiple actors concurrently from foreground C (such as the two
guards on Madra Drawbridge), start them with non-blocking calls
(`fdActorWalkTo`) and wait once (`fdActorWalkToAndWait` /
`fdActorWaitForMoveById`).

### Ticks, frames, VBlank, and slowdown

During a tick, game code fills RAM buffers and queues hardware register changes
(`syIOWriteQueueStore*`). At every ~60 Hz hardware VBlank, `syVBlankHandler`
commits finished ticks atomically when `TickRenderPending` is set, and
unconditionally increments `FrameCount`, runs VBlank-pass events, polls the
keypad, and runs the 528-sample/frame audio mixer (`MixerEnter`). If a heavy
tick exceeds one frame, VBlank redisplays the previous frame — producing
tear-free **slowdown** while music holds exact tempo.

## 3. Compressed scene overlays

All 325 scenes' dialogue, tables, and cutscenes are stored compressed in the
2,048-row [resource directory](glossary.md#resource-directory-and-overlay) as
**114 `-Os` overlays** (e.g., the three scenes of Suhalla Gate share one
overlay).

On scene entry, `syOverlayLoad` unpacks the overlay into a fixed 32 KB EWRAM
buffer (`0x02008000`), overwriting the previous one. Overlays never call each
other; shared helpers in `scene/shared/` compile into each overlay that includes
them. The resident main image queries the active overlay through a fixed
**7-stub** entry table (`scene/entry.s` — adding `scPrepareMap` over TBS's 6),
and the overlay calls back through a build-generated import table at its end.

## 4. Atomic 12 KB copy-on-write flash saving

![Felix opens the Pause menu in Daila, picks Save your quest, chooses slot 1, and confirms the 12 KB atomic flash write](https://alchemy.pascalpixel.com/tla/guides/runtime/save.gif)

A save file stores the four blocks that survive a mode transition: `GameFlags`,
`MainRoutineStateWork`, `CharacterUnits`, and `SnapshotObjects` (re-captured as
saving starts).

On the cartridge's 64 KB [flash chip](glossary.md#flash-chip) (16 × 4 KB
sectors), each of the three save files occupies one **12 KB copy** spanning **3
contiguous sectors**. The chip fits **5** such 12 KB slots, leaving **2 spare
slots** at all times. `syBupWritePart` writes the new copy with a higher
sequence counter and checksum into a spare slot, verifies it by reading it back,
and only then retires the prior slot — keeping the previous save safe if power
fails mid-write.

## Code reference

- **[System library (`games/tla/src/system/`)](../../games/tla/src/system/README.md)**
  — File map, `RamHeapSlots`, `system_flags.c`, `-mtune=gba` compiler/ABI
  changes, TLA system call additions, four hidden boot starts, and the 16 MB
  Game Pak layout.
