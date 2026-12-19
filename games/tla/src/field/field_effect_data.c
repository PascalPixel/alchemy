// The ropes' phases, the tints a field Psynergy fades toward, and the scripts
// that hold and release a field effect.

#include "rom_table.h"
#include "field/actor_script.h"
#include "field/field.h"

// UB: the rope scripts write to six words in cartridge ROM. The words stay
// zero. FIX_ROPE_ROM_WRITES skips the ineffective stores.
ROM_TABLE Sint32 RopeLashPhase               = 0;
ROM_TABLE Sint32 RopeUntiePhase              = 0;
ROM_TABLE Sint32 RopeDebugSwinging           = 0;
ROM_TABLE Sint32 TightropeLashPhase          = 0;
ROM_TABLE Sint32 TightropeUntiePhase         = 0;
ROM_TABLE Sint32 TightropeDebugSwinging      = 0;

// The eight tints the screen fades toward while a field Psynergy is cast:
// picked by the Psynergy, by a FLAG_PSYNERGY_TINT flag, or at a summon tablet
// by the tick counter.
// clang-format off
const Uint32 FieldPsynergyCastColors[8] = {
    RGB(4, 4, 16),  RGB(4, 16, 4),  RGB(16, 4, 4), RGB(2, 10, 10),
    RGB(12, 2, 12), RGB(12, 12, 2), RGB(8, 8, 8),  RGB(16, 16, 16),
};
// clang-format on

// A script that releases its actor at once: a Mind Read crescent's end, once it
// reaches the caster (fdMindReadUpdateCrescent).
const Sint32     MindReadCrescentEndScript[] = {
    SC_RELEASE,
};

// The field effects' three scripts by how long an effect lasts: short, medium
// and long.
const Sint32 *const FieldEffectDurationScripts[3] = {
    FieldEffectShortEffectScript,
    FieldEffectMediumEffectScript,
    FieldEffectLongEffectScript,
};
