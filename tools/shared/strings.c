// strings.c
//
// Owned string lists and checked numeric input. Lists copy their entries and
// release them together. Tokenizers copy ranges directly, preserving empty
// delimited fields while discarding whitespace between words. Numeric parsing
// rejects trailing or out-of-range input.
#include "shared.h"
#include <ctype.h>
#include <errno.h>

char *copyString(const char *text)
{
    size_t size   = strlen(text) + 1;
    char  *result = allocate(size, 1);
    memcpy(result, text, size);
    return result;
}

char *trim(char *text)
{
    while (isspace((unsigned char)*text))
        text++;
    size_t len = strlen(text);
    while (len && isspace((unsigned char)text[len - 1]))
        text[--len] = 0;
    return text;
}

// Lists own their strings. Add a range directly so tokenizers copy only once.
static void addRange(Strings *strings, const char *start, size_t length)
{
    if (strings->len == strings->cap)
    {
        strings->cap   = strings->cap ? strings->cap * 2 : 16;
        strings->items = resize(strings->items, strings->cap, sizeof(char *));
    }
    char *text = allocate(length + 1, 1);
    memcpy(text, start, length);
    strings->items[strings->len++] = text;
}

void addString(Strings *strings, const char *text)
{
    addRange(strings, text, strlen(text));
}

void addUniqueString(Strings *strings, const char *text)
{
    if (!hasString(strings, text))
        addString(strings, text);
}

bool hasString(const Strings *strings, const char *text)
{
    for (size_t i = 0; i < strings->len; i++)
        if (!strcmp(strings->items[i], text))
            return true;
    return false;
}

static int compareStrings(const void *a, const void *b)
{
    return strcmp(*(char *const *)a, *(char *const *)b);
}

void sortStrings(Strings *strings)
{
    if (strings->len > 1)
        qsort(strings->items, strings->len, sizeof(char *), compareStrings);
}

// Preserve empty fields, including the one after a trailing separator. TSV
// column positions depend on those fields.
Strings split(const char *text, char separator)
{
    Strings     result = {0};
    const char *start  = text;
    for (;; text++)
        if (*text == separator || !*text)
        {
            addRange(&result, start, text - start);
            if (!*text)
                break;
            start = text + 1;
        }
    return result;
}

// Convert snake_case identifiers into PascalCase (item_sword -> ItemSword).
char *camelCase(const char *text)
{
    char  *result = allocate(strlen(text) + 1, 1);
    size_t at     = 0;
    bool   upper  = true;

    for (; *text; text++)
        if (*text == '_')
            upper = true;
        else
        {
            result[at++] = upper ? (char)toupper((unsigned char)*text) : *text;
            upper        = false;
        }
    result[at] = 0;
    return result;
}

void freeStrings(Strings *strings)
{
    for (size_t i = 0; i < strings->len; i++)
        free(strings->items[i]);
    free(strings->items);
    *strings = (Strings){0};
}

uint64_t decimalOrHex(const char *text, uint64_t maximum)
{
    return !strncmp(text, "0x", 2) ? number(text + 2, 16, maximum)
                                   : number(text, 10, maximum);
}

// Require one complete nonnegative number in the requested base.
uint64_t number(const char *text, int base, uint64_t maximum)
{
    if (!*text || *text == '-' || isspace((unsigned char)*text))
        fail("invalid number: %s", text);
    errno = 0;
    char              *end;
    unsigned long long value = strtoull(text, &end, base);
    if (errno || *end || value > maximum)
        fail("number out of range: %s", text);
    return value;
}

// Require one complete base-10 signed integer within [minimum, maximum].
int64_t signedNumber(const char *text, int64_t minimum, int64_t maximum)
{
    if (!*text || isspace((unsigned char)*text))
        fail("invalid number: %s", text);
    errno = 0;
    char     *end;
    long long value = strtoll(text, &end, 10);
    if (errno || *end || value < minimum || value > maximum)
        fail("number out of range: %s", text);
    return (int64_t)value;
}

void gamePrefix(const char *path, char out[4])
{
    const char *at = strstr(path, "games/");

    if (!at || strlen(at) < 10 || at[9] != '/')
        fail("%s: path must be under games/<game>/", path);
    for (int i = 0; i < 3; i++)
        out[i] = (char)toupper((unsigned char)at[6 + i]);
    out[3] = 0;
}

void emitEditionIfdef(Buffer *out, const char *game, const char *lang)
{
    if (!lang[0] || !lang[1] || lang[2])
        fail("edition must be two letters: %s", lang);
    print(out,
          "\t.ifdef %s_EDITION_%c%c\n",
          game,
          toupper((unsigned char)lang[0]),
          toupper((unsigned char)lang[1]));
}

void emitHexBytes(Buffer *out, const char *hex)
{
    for (; hex[0]; hex += 2)
    {
        if (!hex[1] || !isxdigit((unsigned char)hex[0])
            || !isxdigit((unsigned char)hex[1]))
            fail("bad hex bytes: %s", hex);
        print(out, "\t.byte 0x%c%c\n", hex[0], hex[1]);
    }
}
