# Engine & Runtime

The system library is the runtime foundation of Golden Sun: The Broken Seal. It
owns boot, top-level mode switching (`gmMainRoutineRun`), the blocking tick loop
(`sySynch`), the 20-slot event scheduler, linear bump heaps, compressed scene
overlays, atomic flash saving, and link-cable I/O.

Four core ideas explain how the whole program hangs together.

## 1. The mode loop and cold starts

![Isaac walks through Goma Cave until a random battle starts, wins the battle, and returns to the same spot in the cave](https://alchemy.pascalpixel.com/guides/overworld/battle-return.gif)

Power-on and soft reset (`A + B + Select + Start`) both run `syInit`
(`system_start_up.c`), which clears RAM, copies hot ARM routines into fast
on-chip memory (**IWRAM**, 32 KB), enables interrupts, and enters
`gmMainRoutineRun` (`game/main_routine.c`), which never returns.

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
  File Screen, or Battle Arena) until the party takes an exit or starts another
  mode.
- **Battle mode** (`MODE_BATTLE`) runs one fight and writes back `won`, `fled`,
  or `lost`.
- **Lucky Dice** (`MODE_DICE`) and **Lucky Wheels** (`MODE_SLOTS`) run Tolbi's
  two minigames.
- **Menus and shops are not modes.** They are ordinary blocking C functions
  called inside field mode that return directly to their caller.

Between every two modes, `gmMainRoutineRun` wipes the slate clean: it clears the
event callback table, resets both bump allocators (`IwramHeap` in 32 KB fast RAM
and `EwramHeap` in 256 KB main RAM — each handing out memory like a stack of
plates), stops looping sounds, and disables scanline (**HBlank**) effects. When
you leave Goma Cave for a random battle and win, the cave is torn down before
the fight and rebuilt from scratch afterward.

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

That cold-start boundary keeps every mode decoupled: the Vault inn thieves
cutscene writes win and loss destinations into `MainRoutineStateWork`, requests
`MODE_BATTLE`, and lets field mode end. Battle mode knows nothing about Vault;
`gmReturnFromMode` reads the battle outcome and launches a fresh field mode at
the matching destination.

## 2. Waiting (`sySynch`) and events

![A villager by Vale's river waits for the A Button. Watch the river behind him: it keeps flowing the whole time he waits.](https://alchemy.pascalpixel.com/guides/engine/waiting-talk.gif)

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

Calling `sySynch(10)` runs ten full game ticks inline and returns to the next
line of C.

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

If you have used coroutines, foreground C is the one coroutine, and `sySynch()`
is its yield and scheduler in one. A night at an inn is literally: wait, fade to
black, play the jingle and wait for it to finish, restore HP/PP, and fade back
in. No state machine remembers how far the night has got: **the place in the
code is the memory.**

### Events vs. actor scripts (two kinds of waiting)

An **[event](glossary.md#event)** (`EVENT` in `EventBuf`, capacity **20**) is a
registered per-tick C callback — _not_ a cutscene (cutscenes are blocking C
`sc*` scripts). Each tick, `sySynch()` calls active tick-pass events
(`EVENT_PASS_TICK = 0xC80`) in descending `priority` order; VBlank-pass events
(`EVENT_PASS_VBLANK = 0x480`) run inside `syVBlankHandler` to copy finished
buffers to VRAM.

Four rules govern events:

- **Events run only inside `sySynch()`.** While dialogue waits for `A`, it loops
  on `sySynch(1)`, which keeps Vale's river and townsfolk moving.
- **Events must never call `sySynch()`** (or add/re-sort events mid-pass).
- **One event drives an entire subsystem.** One event
  (`fdActorUpdateAllOnField`) steps all 64 field actors; an NPC cannot call
  `sySynch()` between strolls, so its bytecode
  **[actor script](glossary.md#actor-and-actor-script)** uses a per-actor
  countdown (`SC_WAIT`) instead:

```c
SC_ANIMATION(2),          /* walk */
SC_WANDER_HOME(4, 8, 16), /* pick a spot near home and head for it */
SC_SYNC,                  /* stay on this line until arrival */
SC_ANIMATION(1),          /* stand */
SC_WAIT(20),              /* count down 20 ticks inside this actor */
```

- **Event slots carry no user data.** Persistent state lives in a numbered heap
  slot (`HeapSlots`, e.g., `FieldStateWork` or `MenuState`).

|                    | `sySynch(20)` in C                                             | `SC_WAIT(20)` in an actor script                         |
| ------------------ | -------------------------------------------------------------- | -------------------------------------------------------- |
| What it is         | Blocking function running 20 game ticks                        | Bytecode order storing a countdown of 20 in the actor    |
| Who uses it        | Foreground code (modes, scripts, menus, shops, battle effects) | Each of the 64 field actors independently                |
| Blocks other work? | Pauses the caller; tick events keep running                    | No — the actor event decrements the counter and moves on |
| How many at once   | One active call stack (may nest arbitrarily deep)              | Up to 64 actors pausing in parallel                      |

### Concurrent actions and every way of taking time

Because there is one foreground call stack, two C routines never wait side by
side. To move two characters together, start both with non-blocking calls and
wait once:

```c
fdActorWalkTo(ACTOR_PARTY_LEADER, 120, 96); /* returns at once */
fdActorWalkTo(ACTOR_GARET, 136, 96);        /* returns at once */
sySynch(40);                                /* both walk while this runs */
```

Commands ending in `AndWait` start the action and loop `sySynch(1)` until it
finishes (`fdActorWalkToAndWait` gives up after **600 ticks / 10 seconds** so a
stuck actor never soft-locks a cutscene). Because an event cannot block or start
a conversation directly, events write a
**[field request](glossary.md#field-request)** into `FieldStateWork`, which
`fdModeRun` services right after `sySynch(1)` returns.

| Written as                         | Where          | What it does                                                               |
| ---------------------------------- | -------------- | -------------------------------------------------------------------------- |
| `sySynch(n)`                       | Foreground C   | Runs `n` ticks inline and returns                                          |
| `fdScriptWait(n)`                  | Scene script   | Calls `sySynch(n)` (skipped if `DebugMode` fast-forward is on)             |
| `fdScriptShowMessage` / `*AndWait` | Scene script   | Starts an action and loops `sySynch(1)` until done (600-tick cap on walks) |
| `SC_WAIT(n)`                       | Actor script   | Sets a per-actor countdown decremented once per tick                       |
| `SC_SYNC`                          | Actor script   | Holds the actor script until movement arrives                              |
| Counter in subsystem state         | Event callback | Checked once per tick (mid-line text pauses, battle hit flashes)           |

### A talk, tick by tick

Isaac walks up to a man in Vault's street and the player presses `A`. Here is
who runs what across six steps:

1. `fdModeRun` is in its walking loop calling `sySynch(1)` over and over — the
   only foreground code waiting.
2. Inside one `sySynch(1)`, `fdActorUpdateAllOnField` reaches Isaac
   (`SC_PLAYER`), sees the `A` Button, and records a request in
   `FieldStateWork`. It then moves on to the villager, who is mid-`SC_WAIT`, and
   decrements his countdown by 1.
3. `sySynch(1)` returns. `fdModeRun` sees the request, leaves its walking loop,
   switches Isaac to the idle script, finds the villager within reach and a
   matching `CUE_TALK` row, and dispatches the talk — zero ticks have passed.
4. The talk handler marks the villager paused, turns Isaac and the villager to
   face each other, and requests a dialogue window (`mnWindowCreate`), which
   returns immediately.
5. Foreground code now loops `sySynch(1)` until the window closes. Each tick,
   `mnWindowSystemUpdate` grows the box, types a few glyphs, and watches for
   `A`. Because the villager is paused, `fdActorUpdateAllOnField` skips him so
   his `SC_WAIT` countdown stays frozen.
6. The player presses `A`. `mnWindowSystemUpdate` shrinks and closes the box,
   ending the loop. The villager unpauses, Isaac returns to `SC_PLAYER`,
   `fdModeRun` re-enters its walking loop, and the villager's countdown resumes
   right where it stopped.

### When nothing waits: VBlank and slowdown

During a tick, game code never writes directly to visible sprite hardware
(**OAM**); it fills RAM buffers and queues hardware register changes
(`syIOWriteQueueStore*`). At every ~60 Hz hardware
[VBlank](glossary.md#wait-tick-frame-vblank-and-slowdown), `syVBlankHandler`
commits finished ticks atomically when `TickRenderPending` is set, and
unconditionally increments `FrameCount`, runs VBlank-pass events, polls buttons,
and steps the audio mixer (`MixerEnter`).

When a heavy tick exceeds one frame (~1/60 s), VBlank simply redisplays the
previous frame and commits the new tick on the next VBlank — producing tear-free
**slowdown** while music keeps exact tempo. Code that never called `sySynch()`
would leave a still image on screen with the tune playing on.

## 3. Compressed scene overlays

All 201 scenes' dialogue, cue tables, and cutscenes exceed GBA RAM, and only one
scene runs at a time. Scene code is therefore stored compressed in the 1,000-row
[resource directory](glossary.md#resource-directory-and-overlay) as **96
overlays** (often shared across related scenes, such as Crossbone Isle and all
nine floors of its cave).

On scene entry, `syOverlayLoad` unpacks the overlay into a fixed 32 KB EWRAM
buffer (`0x02008000`) and patches its long branches, overwriting the previous
overlay. Overlays never call each other; shared helpers in `scene/shared/`
compile into each overlay that includes them. The resident main image queries
the active overlay through a fixed **6-stub** entry table (`scene/entry.s`), and
the overlay calls back through a build-generated import table at its end.
Battles and Tolbi's minigames load no overlay.

## 4. Atomic copy-on-write flash saving

![Isaac opens the Pause menu in Vale and saves to slot 1: Saving... holds briefly while the new copy is written and verified before the old sector is retired](https://alchemy.pascalpixel.com/guides/runtime/save.gif)

A save file writes the exact three persistent blocks that survive a mode
transition: `GameFlags`, `MainRoutineStateWork`, and `ActorSnapshotWork`
(re-captured as saving starts).

The cartridge's 64 KB [flash chip](glossary.md#flash-chip) has sixteen 4 KB
sectors. Each of the three save slots occupies **two 4 KB parts** (1 sector
each), leaving **10 spare sectors**. `syBupWritePart` writes the updated part
with a higher sequence counter and checksum into a spare sector, verifies it by
reading it back, and only then retires the old sector — guaranteeing that losing
power mid-save never corrupts the existing save.

## Code reference

- **[System library (`games/tbs/src/system/`)](../../games/tbs/src/system/README.md)**
  — File map, `sySynch()` stack backup, GBA bus/ARM-in-IWRAM hardware table,
  `-fcall-used-r4` ABI & IRQ handler, SGL call reference, flash chip hardware
  quirks, and the 8 MB Game Pak layout.
