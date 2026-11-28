# Engine & Runtime

The system library is the runtime foundation of Golden Sun: The Broken Seal. It
owns boot, top-level mode switching (`gmMainRoutineRun`), the blocking tick loop
(`sySynch`), the 20-slot event scheduler, bump-allocated heaps, compressed scene
overlays, atomic flash saving, and link-cable I/O.

Four core ideas explain how the entire program fits together.

## 1. The mode loop and cold starts

![Isaac walks through Goma Cave until a random battle starts, wins the battle, and returns to the same spot in the cave](https://alchemy.pascalpixel.com/guides/overworld/battle-return.gif)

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
  field & battle & dice & wheels --> ret(["Mode returns exit/result in MainRoutineStateWork"])
  ret --> loop
  classDef mainRoutine fill:#DDE3EC,stroke:#8FA0B8,color:#2E3C50
  classDef mode fill:#D2EEF3,stroke:#7FC3D0,color:#1E5966
  classDef request fill:#FBE7C6,stroke:#E0B46A,color:#7A5212
  class loop mainRoutine
  class field,battle,dice,wheels mode
  class ret request
```

- **Field mode** runs one scene (a town, dungeon floor, World Map, Title Screen,
  File Screen, or Battle Arena) until the party takes an exit or requests
  another mode.
- **Battle mode** (`MODE_BATTLE`) runs one fight and writes back `won`, `fled`,
  or `lost`.
- **Lucky Dice** (`MODE_DICE`) and **Lucky Wheels** (`MODE_SLOTS`) run Tolbi's
  two minigames.
- **Menus and shops are not modes.** They are ordinary blocking C functions
  called inside field mode that return directly to their caller.

Between every two modes, `gmMainRoutineRun` wipes everything: it clears the
event callback table, resets both bump allocators (`IwramHeap` and `EwramHeap`),
stops looping sounds, and disables HBlank line effects. When you leave Goma Cave
for a random battle and win, the cave is torn down before battle and
reconstructed from scratch afterward.

Only **three persistent global blocks** outside the heaps survive a mode
transition:

- **`MainRoutineStateWork`** — Party roster and `UNIT` stats, coins, play time,
  settings, next destination/mode, and the last mode's outcome.
- **`GameFlags`** — 4,096 boolean bits remembering chests, Djinn, and story
  progress (including two 256-bit auto-clearing temporary ranges; see
  [RPG Data & Rules](rpg-data.md#game-flags-and-auto-clearing-puzzle-state)).
- **`ActorSnapshotWork`** — Saved positions and facings of every actor in the
  current scene, captured before entering a battle or writing a save so the
  scene restores identically.

That cold-start boundary decouples every mode cleanly: the Vault inn thieves
cutscene writes win/loss destinations into `MainRoutineStateWork`, requests
`MODE_BATTLE`, and lets field mode end. Battle mode knows nothing about Vault;
`gmReturnFromMode` reads the battle result and starts a fresh field mode at the
matching destination.

## 2. The blocking tick loop (`sySynch`) and events

![A villager by Vale's river waits for the A Button while the animated river keeps flowing behind him](https://alchemy.pascalpixel.com/guides/engine/waiting-talk.gif)

Instead of an inverted `while (running)` loop at the top of `main()`, The Broken
Seal puts its tick loop inside one blocking function, `sySynch(Sint32 ticks)`
(`system_frame.c`):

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
next line of C.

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

This single-coroutine design lets cutscenes, menus, shops, and battle effects
read top to bottom as plain C: the C call stack _is_ the state machine.

### Per-tick events vs. actor scripts

An **[event](glossary.md#event)** (`EVENT` in `EventBuf`, capacity **20**) is a
registered per-tick C callback — _not_ a cutscene (cutscenes are blocking C
scripts). Each tick, `sySynch()` calls active tick-pass events
(`EVENT_PASS_TICK = 0xC80`) in descending `priority` order; VBlank-pass events
(`EVENT_PASS_VBLANK = 0x480`) run inside `syVBlankHandler` instead.

Four rules keep this deterministic:

- **Events run only inside `sySynch()`.** While dialogue waits for `A`, it loops
  on `sySynch(1)`, which keeps Vale's river and townsfolk moving.
- **Events must never call `sySynch()`** (or add/re-sort events mid-pass).
- **One event drives an entire subsystem.** One event
  (`fdActorUpdateAllOnField`) updates all 64 field actors; individual NPCs pause
  using non-blocking `SC_WAIT(n)` countdowns inside their bytecode
  [actor script](glossary.md#actor-and-actor-script).
- **Event slots carry no user data.** Persistent state lives in a numbered heap
  slot (`HeapSlots`, e.g., `FieldStateWork` or `MenuState`).

| Context                                                        | Caller                            | May call `sySynch()`? |
| -------------------------------------------------------------- | --------------------------------- | --------------------- |
| Foreground code (modes, scripts, menus, shops, battle effects) | `gmMainRoutineRun` and each other | **Yes**               |
| Tick-pass `EVENT` callback                                     | `sySynch()`                       | **No**                |
| Actor script opcode (`SC_*`)                                   | `fdActorUpdateAllOnField`         | **No**                |
| VBlank IRQ handler and VBlank-pass events                      | GBA hardware interrupt            | **No**                |

To animate multiple actors concurrently from foreground C, start them with
non-blocking calls (`fdActorWalkTo`) and wait once (`sySynch(40)` or
`*AndWait`). Events communicate upward by writing a prioritized request (such as
`FieldStateWork`), which the enclosing mode handles right after `sySynch(1)`
returns.

### Ticks, frames, VBlank, and slowdown

During a tick, game code writes into RAM buffers and queues hardware register
changes (`syIOWriteQueueStore*`). At every ~60 Hz hardware
[VBlank](glossary.md#wait-tick-frame-vblank-and-slowdown), `syVBlankHandler`
runs:

1. If `TickRenderPending` is set, it commits shadow OAM and queued register
   writes atomically.
2. Unconditionally (even if a heavy tick is still running), it increments
   `FrameCount`, runs VBlank-pass events, polls buttons, and steps the audio
   mixer (`MixerEnter`).

When a tick exceeds one frame (~1/60 s), VBlank keeps showing the previous
finished frame and commits the new tick on the next VBlank — producing tear-free
**slowdown** while VBlank-timed music keeps exact tempo.

## 3. Compressed scene overlays

All 201 scenes' dialogue, cue tables, and cutscenes exceed GBA RAM, and only one
scene runs at a time. Scene code is therefore compressed in the 1,000-row
[resource directory](glossary.md#resource-directory-and-overlay) as **96
[overlays](glossary.md#resource-directory-and-overlay)** (often shared across
related scenes, such as Crossbone Isle and its nine cave floors).

On scene entry, `syOverlayLoad` unpacks the overlay into a fixed 32 KB EWRAM
buffer (`0x02008000`), overwriting the previous one. Overlays never call one
another; shared helpers in `scene/shared/` compile into each overlay that
includes them. The resident main image calls into the active overlay through a
fixed **6-stub** entry table (`scene/entry.s`), and the overlay calls back
through a build-generated import table at its end. Battles and Tolbi's minigames
load no overlay.

## 4. Atomic copy-on-write flash saving

A save file stores the exact three blocks that survive a mode transition:
`GameFlags`, `MainRoutineStateWork`, and `ActorSnapshotWork` (re-captured when
saving begins).

The cartridge's 64 KB [flash chip](glossary.md#flash-chip) contains sixteen 4 KB
sectors. Each of the three save slots occupies **two 4 KB parts** (1 sector
each), leaving **10 spare sectors**. `syBupWritePart` writes the updated part
with a higher sequence counter and checksum into a spare sector, verifies it by
reading it back, and only then retires the old sector — ensuring a power loss
mid-save never corrupts the existing save.

## Code reference

- **[System library (`games/tbs/src/system/`)](../../games/tbs/src/system/README.md)**
  — File map, `sySynch()` stack handling, `HeapSlots`, overlay import mechanics,
  SGL call reference table, link-cable packets, and the 8 MB Game Pak layout.
