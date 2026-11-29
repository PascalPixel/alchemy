// shared.h
//
// Shared allocation, buffer, file, and string-list interfaces. Returned buffers and strings belong
// to the caller unless the declaration says otherwise.
#ifndef AGS_SHARED_H
#define AGS_SHARED_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Buffers own their allocation. Append operations keep a spare trailing NUL; len counts only the
// payload, which may contain zero bytes.
typedef struct
{
    uint8_t *data;
    size_t   len, cap;
} Buffer;

// Lists own each string as well as the item array.
typedef struct
{
    char **items;
    size_t len, cap;
} Strings;

// count includes bits used in a partial final byte.
typedef struct
{
    Buffer bytes;
    size_t count;
} Bits;

// Diagnostics and allocation.
void           startTool(int argc, char **argv, const char *usage);
_Noreturn void fail(const char *format, ...);
void          *allocate(size_t count, size_t size);
void          *resize(void *data, size_t count, size_t size);
char          *copyString(const char *text);
char          *formatString(const char *format, ...);

// Byte buffers and little-endian integers.
void           reserve(Buffer *buffer, size_t extra);
void           append(Buffer *buffer, const void *data, size_t size);
void           byte(Buffer *buffer, unsigned value);
void           half(Buffer *buffer, unsigned value);
void           word(Buffer *buffer, uint32_t value);
void           print(Buffer *buffer, const char *format, ...);
void           alignBuffer(Buffer *buffer, size_t alignment);
uint16_t       read16(const uint8_t *data);
uint32_t       read32(const uint8_t *data);
void           write16(uint8_t *data, unsigned value);
void           write32(uint8_t *data, uint32_t value);

// File contents and paths. Returned buffers and paths are owned.
void           trackReads(bool enabled);

Buffer         readFile(const char *path);

// Every path readFile has read while tracking is enabled; owned by files.c.
const Strings *filesRead(void);
void           writeFile(const char *path, const Buffer *buffer);
void           writeChanged(const char *path, const Buffer *buffer);
bool           exists(const char *path);
void           makeParents(const char *path);
char          *beside(const char *path, const char *name);

// Both point into path; neither must be freed.
const char    *baseName(const char *path);
const char    *extension(const char *path);

// Text parsing and owned string lists. trim returns a view into text.
char          *trim(char *text);
char          *camelCase(const char *text);
Strings        split(const char *text, char separator);
uint64_t       decimalOrHex(const char *text, uint64_t maximum);
void           freeStrings(Strings *strings);
void           addUniqueString(Strings *strings, const char *text);
void           addString(Strings *strings, const char *text);
bool           hasString(const Strings *strings, const char *text);
void           sortStrings(Strings *strings);
uint64_t       number(const char *text, int base, uint64_t maximum);
int64_t        signedNumber(const char *text, int64_t minimum, int64_t maximum);

// Game/edition assembly helpers shared by ags-list and ags-maps.
void           gamePrefix(const char *path, char out[4]);
void           emitEditionIfdef(Buffer *out, const char *game, const char *lang);
void           emitHexBytes(Buffer *out, const char *hex);

// Least-significant-bit-first output.
void           putBits(Bits *bits, uint32_t value, unsigned count);
void           alignBits(Bits *bits, unsigned alignment, unsigned fill);
unsigned       bitLength(size_t value);

#endif
