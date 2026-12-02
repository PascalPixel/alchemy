// The interrupt handlers: the table the IWRAM dispatcher calls through, and the
// handlers start-up copies into it.

#include "system.h"

// The handler the IWRAM dispatcher calls for each interrupt source; empty until
// start-up copies DefaultIrqHandlers in.
INTERRUPT_HANDLER       IrqHandlers[IRQ_COUNT]        = {0};

// The handlers start-up copies into IrqHandlers: only the keypad interrupt has
// one of its own.
const INTERRUPT_HANDLER DefaultIrqHandlers[IRQ_COUNT] = {
    [IRQ_VBLANK]  = slIRQIgnore,
    [IRQ_HBLANK]  = slIRQIgnore,
    [IRQ_VCOUNT]  = slIRQIgnore,
    [IRQ_TIMER0]  = slIRQIgnore,
    [IRQ_TIMER1]  = slIRQIgnore,
    [IRQ_TIMER2]  = slIRQIgnore,
    [IRQ_TIMER3]  = slIRQIgnore,
    [IRQ_SERIAL]  = slIRQIgnore,
    [IRQ_DMA0]    = slIRQIgnore,
    [IRQ_DMA1]    = slIRQIgnore,
    [IRQ_DMA2]    = slIRQIgnore,
    [IRQ_DMA3]    = slIRQIgnore,
    [IRQ_KEYPAD]  = slInputHandleKeyInterrupt,
    [IRQ_GAMEPAK] = slIRQIgnore,
};
