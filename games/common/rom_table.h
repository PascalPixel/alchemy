#ifndef ALCHEMY_ROM_TABLE_H
#define ALCHEMY_ROM_TABLE_H

// GCC 2.9 changes the load order for some tables declared const. Keep the
// same type on both sides of the declaration. The linker places the leading
// .data tables in ROM. Tables interleaved with const data need the explicit
// .rodata section to stay in sequence. New tables should use plain const.
#ifdef MODERN
#    define ROM_TABLE           const
#    define ROM_TABLE_IN_RODATA const
#else
#    define ROM_TABLE
#    define ROM_TABLE_IN_RODATA __attribute__((section(".rodata")))
#endif

#endif
