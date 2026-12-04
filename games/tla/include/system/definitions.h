#ifndef ALCHEMY_SYSTEM_DEFINITIONS_H
#define ALCHEMY_SYSTEM_DEFINITIONS_H

// The system library's types and constants, split by subsystem.
// system.h includes it; a file built by another compiler can include it
// alone, or include the subsystem headers directly.

#include "types.h"
#include "fixed_math.h"
#include "edition.h"
#include "static_assert.h"

#include "system/io_reg.h"
#include "system/video.h"
#include "system/event.h"
#include "system/heap.h"
#include "system/ram_addresses.h"
#include "system/state.h"
#include "system/save.h"
#include "system/serial.h"

#endif
