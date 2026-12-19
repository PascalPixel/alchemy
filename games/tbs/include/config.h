#ifndef ALCHEMY_CONFIG_H
#define ALCHEMY_CONFIG_H

// make modern (or UBFIX=1) enables the fixes for undefined behaviour.
// BUGFIX=1 uses the same compiler and also repairs gameplay bugs.
// The original compilers cannot parse the anonymous unions used by UBFIX.
#if MODERN || defined(BUGFIX)
#    ifndef UBFIX
#        define UBFIX
#    endif
#endif

#endif
