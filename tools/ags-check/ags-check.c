// ags-check.c
//
// The file standard of this repository, and the check that holds it.
//
// git ls-files games tools | ags-check [--alarms] [LIST]
//
// Reads the names of the tracked files, one a line, from LIST or standard
// input, and looks only at those under games/ and tools/. It prints one line
// for each file that breaks the standard, "path: what is wrong", and exits with
// status one when there is any. "make test" runs it.
//
// KINDS. A source file is one of: C (.c), a header (.h), assembly (.s) that
// holds real instructions or data that is honestly shaped by hand (a table that
// was assembler source, or that gives the numbers C reads at link time, is rows
// under a macro stated above them), a table (.tsv) of files or of what an
// editor made, a picture (.png), a standalone palette (.pal, JASC-PAL), a
// sample (.wav), a song (.mid), dialogue (.po), a linker script (.ld), and a
// Makefile. Nothing else: no notes (.md, .txt) but a folder's README.md, which
// explains that folder (the book about the games is in docs/), no .json, no
// scripts (.py, .sh, .js, .ts, .rs), no binary dumps (.bin, .gba), and no
// assembler include (.inc) but the few in INCLUDES below, each named with its
// reason.
//
// LINKING. A scene, a resource or anything else whose number is its row in a
// list is a symbol the linker fills in, and a reference to one is written as
// its name, never as its number: C names the symbol in a word, and a table that
// holds one in a narrower field is assembly whose row macro pastes the name
// onto the symbol (.2byte SceneId\scene), so that a number in a name's place
// links to nothing. No rule of this file can tell a number written bare from
// any other number, so none here tries; the row macros hold it, and "make
// test-linking" adds a row to each list and links.
//
// LENGTH. A file is split by what it holds, one thing a file, and never by how
// long it is: a table of every enemy stays whole, and so does one scene's code.
// A .c file of more than 2,000 lines, a .h of more than 500 and a .s of more
// than 1,500 are alarms, so that someone looks whether it holds more than one
// thing.
//
// TABLES. A .tsv file is rows of cells divided by tabs and ended by newlines.
// Its first line is the names of its columns and nothing else: each name is
// lower-case letters, digits and underscores, with no type after a colon, and
// no name is given twice. A grid names its columns by number, 0 1 2 and so on.
// A cell holds one thing: never a hexadecimal number (0x...), never a list
// (several things divided by ", ", or several numbers divided by spaces). There
// is no blank line, no comment line starting with #, and no carriage return,
// and the file ends with a newline. A row is never longer than the first line;
// it may be shorter, its empty last cells left off.
//
// NAMES. No file or folder has a placeholder for a name: a word and a number
// that only tells it from its neighbours, like wave_52 or set_119. A name may
// end in _NUMBER (before a language's _ja, _en, _de, _es, _fr or _it) only as
// one of a series: the same name beside it in the same folder with the numbers
// running without a gap from wherever they start, all written at one width, as
// in digit_0 to digit_9 or the frames blast_00 to blast_30. The few names whose
// number is their own and yet stand alone are in NUMBERED below, each with its
// reason.
//
// STUBS. Within each game, no two stub tables (*stubs.s) export the same
// export_stub symbol, no overlay import name appears twice in
// src/system/overlay/imports.inc, and every import target names an exported
// stub (or one of the four IWRAM divide routines).
//
// SCRIPTS. An actor-script array in C (a file-scope initializer holding SC_*
// commands) ends with SC_END, SC_RELEASE, SC_JUMP, SC_GOTO, SC_CALL, or
// SC_LOOP(SC_FOREVER, ...), ignoring trailing non-SC_ padding words, unless an
// adjacent or inline // FALLTHROUGH: comment marks an intentional ROM
// fallthrough into the next array.
//
// ALARMS. These are things to look at, not errors, and --alarms lists them: a
// table in C that is over the limit code has; a table of more than 1,000 rows,
// of more than 16 columns (a grid aside) or of more than 64 KB; rows that end
// in empty cells; cells that hold spaces; and cells that hold a "/", since a
// file should not name another file's path where that can be avoided.

#include "../shared/shared.h"
#include "declarations.h"
#include <ctype.h>
#include <stdarg.h>

static const char *const KINDS[] = {
    "c", "h", "s", "tsv", "png", "pal", "wav", "mid", "po", "ld"};

static const struct
{
    const char *kind;
    long        lines;
} LIMITS[] = {
    {"c", 2000},
    {"h", 500 },
    {"s", 1500}
};

// The assembler includes that stay, as paths inside a game's folder.
static const char *const INCLUDES[] = {
    // Sets the edition's symbols for every assembly file.
    "include/edition.inc",
    // The stub macro the tables and overlays share.
    "src/system/stub.inc",
    // The import list the build cuts down for each overlay.
    "src/system/overlay/imports.inc",
    // The queue steps the two move-to-front decoders share across both games.
    "engine/move_to_front.inc",
    // The bit-command decoder of the battle backgrounds and credits pictures.
    "engine/background_decode.inc",
    // The damped-gravity routines shared by the field and battle-effect banks.
    "src/field/advance_with_gravity.inc",
    // The 4bpp tile expander shared by expand_masked.s and expand_opaque.s.
    "src/window/tile_expand.inc",
    // GBA hardware registers, DMA/IRQ bits, and CPU modes for the SDK's and
    // both games' assembly.
    "sdk/hardware.inc",
    // The sound driver's SoundInfo pointer, ident, and struct offsets for the
    // SDK's and both games' assembly.
    "sdk/sound/sound_info.inc",
};
// The numbered names that stay though no series, as paths inside a game.
static const char *const NUMBERED[] = {
    // A picture of the number 159, shown for an empty ability slot.
    "src/graphics/ui/menu_icons/psynergy_159.png",
    // The game's own name for the room: message 3770 of its debug menu.
    "src/debug/psynergy_test_2.c",
};

#define COUNT(list) (sizeof(list) / sizeof(*(list)))

static bool alarms;
static int  violations;

static bool among(const char *text, const char *const *list, size_t count)
{
    for (size_t i = 0; i < count; i++)
        if (!strcmp(text, list[i]))
            return true;
    return false;
}

static void wrong(const char *path, const char *format, ...)
{
    va_list args;
    va_start(args, format);
    printf("%s: ", path);
    vprintf(format, args);
    putchar('\n');
    va_end(args);
    violations++;
}

// Things counted rather than failed: the alarms.
static struct Tally
{
    char what[160];
    int  count;
}            *tallies;

static size_t tallyCount;

static void   tally(const char *path, long size, const char *format, ...)
{
    char    what[160];
    va_list args;
    va_start(args, format);
    vsnprintf(what, sizeof(what), format, args);
    va_end(args);
    if (alarms && path && size)
        printf("%s: alarm: %s (%ld)\n", path, what, size);
    else if (alarms && path)
        printf("%s: alarm: %s\n", path, what);
    size_t i = 0;
    while (i < tallyCount && strcmp(tallies[i].what, what))
        i++;
    if (i == tallyCount)
    {
        tallies          = resize(tallies, ++tallyCount, sizeof(*tallies));
        tallies[i].count = 0;
        strcpy(tallies[i].what, what);
    }
    tallies[i].count++;
}

static char *readText(const char *path, size_t *size)
{
    if (!exists(path))
    {
        wrong(path, "cannot be read");
        return NULL;
    }
    Buffer b = readFile(path);
    *size    = b.len;
    return (char *)b.data;
}

// Cut text at the next mark, and say where the piece after it starts.
static char *cut(char *text, char mark)
{
    char *end = strchr(text, mark);
    if (!end)
        return NULL;
    *end = '\0';
    return end + 1;
}

static bool holdsHex(const char *cell)
{
    for (const char *at = strstr(cell, "0x"); at; at = strstr(at + 1, "0x"))
        if (isxdigit((unsigned char)at[2])
            && (at == cell
                || !(isalnum((unsigned char)at[-1]) || at[-1] == '_')))
            return true;
    return false;
}

static bool holdsList(const char *cell)
{
    if (strstr(cell, ", "))
        return true;
    return strchr(cell, ' ') && strpbrk(cell, "0123456789")
        && cell[strspn(cell, "0123456789- ")] == '\0';
}

static void checkTable(const char *path, const char *name)
{
    size_t size;
    char  *text = readText(path, &size);
    if (!text)
        return;
    if (!size || text[size - 1] != '\n')
        wrong(path, "does not end with a newline");
    if (memchr(text, '\r', size))
        wrong(path, "holds a carriage return");
    if (memchr(text, '\0', size))
        wrong(path, "holds a zero byte");

    // The first line: the names of the columns.
    char  *row     = cut(text, '\n');
    size_t columns = 1;
    for (const char *at = text; *at; at++)
        columns += *at == '\t';
    char **names = allocate(columns, sizeof(*names));
    bool   grid  = true;
    char  *next  = text;
    for (size_t i = 0; i < columns; i++)
    {
        char *column = names[i] = next, number[24];
        next                    = cut(column, '\t');
        snprintf(number, sizeof(number), "%zu", i);
        grid = grid && !strcmp(column, number);
        if (!*column)
            wrong(path, "column %zu has no name", i + 1);
        else if (column[strspn(column,
                               "abcdefghijklmnopqrstuvwxyz0123456789_")])
            wrong(path, "column name \"%s\" is not a plain word", column);
        for (size_t j = 0; j < i; j++)
            if (*column && !strcmp(column, names[j]))
                wrong(path, "column name \"%s\" is given twice", column);
    }

    long rows = 0;
    for (long line = 2; row && *row; line++, rows++)
    {
        char *after = cut(row, '\n'), *cell = row;
        if (!*row)
            wrong(path, "line %ld is blank", line);
        else if (*row == '#')
            wrong(path, "line %ld is a comment", line);
        else if (row[strlen(row) - 1] == '\t')
            tally(NULL, 0, "row that ends in empty cells");
        for (size_t i = 0; cell; i++)
        {
            char       *following = cut(cell, '\t');
            const char *column    = i < columns ? names[i] : "?";
            if (i == columns)
                wrong(path, "line %ld is longer than the first line", line);
            if (holdsHex(cell))
                wrong(path, "line %ld, %s: a hexadecimal number", line, column);
            if (holdsList(cell))
                wrong(path, "line %ld, %s: a list in one cell", line, column);
            else if (strchr(cell, ' '))
                tally(NULL, 0, "%s, %s: cell that holds a space", name, column);
            if (strchr(cell, '/'))
                tally(NULL, 0, "%s, %s: cell that holds a /", name, column);
            cell = following;
        }
        row = after;
    }
    if (rows > 1000)
        tally(path, rows, "table of more than 1,000 rows");
    if (columns > 16 && !grid)
        tally(path, (long)columns, "table of more than 16 columns");
    if (size > 64 * 1024)
        tally(path, (long)size, "table of more than 64 KB");
    free(names);
    free(text);
}

static bool decimal(const char *text, long *value)
{
    if (!*text)
        return false;
    long n = 0;
    for (const char *p = text; *p; p++)
    {
        if (!isdigit((unsigned char)*p) || n > 1000)
            return false;
        n = n * 10 + (*p - '0');
    }
    *value = n;
    return true;
}

static void checkPalette(const char *path)
{
    size_t size;
    char  *text = readText(path, &size);
    if (!text)
        return;
    if (!size || text[size - 1] != '\n')
        wrong(path, "does not end with a newline");
    if (memchr(text, '\r', size))
        wrong(path, "holds a carriage return");
    if (memchr(text, '\0', size))
        wrong(path, "holds a zero byte");

    char *second = cut(text, '\n');
    char *third  = second ? cut(second, '\n') : NULL;
    char *row    = third ? cut(third, '\n') : NULL;
    if (strcmp(text, "JASC-PAL") || !second || strcmp(second, "0100") || !third)
    {
        wrong(path, "not a JASC-PAL 0100 palette");
        free(text);
        return;
    }
    long count = 0;
    if (!decimal(third, &count) || count < 1 || count > 256)
    {
        wrong(path, "invalid palette colour count \"%s\"", third);
        free(text);
        return;
    }
    long seen = 0;
    for (long line = 4; row; line++)
    {
        char *after = cut(row, '\n');
        if (!*row)
        {
            if (!after)
                break;
            wrong(path, "line %ld is blank", line);
            row = after;
            continue;
        }
        seen++;
        char *g  = cut(row, ' ');
        char *b  = g ? cut(g, ' ') : NULL;
        long  rv = 0, gv = 0, bv = 0;
        if (!g || !b || strchr(b, ' ') || !decimal(row, &rv) || !decimal(g, &gv)
            || !decimal(b, &bv) || rv > 255 || gv > 255 || bv > 255)
            wrong(path, "line %ld is not an RGB triple", line);
        else if ((rv & 7) || (gv & 7) || (bv & 7))
            wrong(path,
                  "line %ld has a channel that is not a multiple of eight",
                  line);
        row = after;
    }
    if (seen != count)
        wrong(path, "lists %ld colours instead of %ld", seen, count);
    free(text);
}

static bool isScriptWord(char c)
{
    return isalnum((unsigned char)c) || c == '_';
}

static bool hasWord(const char *start, const char *end, const char *word)
{
    size_t len = strlen(word);
    for (const char *p = start; p + len <= end; p++)
    {
        if (!memcmp(p, word, len) && (p == start || !isScriptWord(p[-1]))
            && (p + len == end || !isScriptWord(p[len])))
            return true;
    }
    return false;
}

static bool startsWithWord(const char *start, const char *end, const char *word)
{
    size_t len = strlen(word);
    return (size_t)(end - start) >= len && !memcmp(start, word, len)
        && ((size_t)(end - start) == len || !isScriptWord(start[len]));
}

static const char *skipCodeSpace(const char *p, const char *end)
{
    while (p < end)
    {
        if (isspace((unsigned char)*p))
        {
            p++;
            continue;
        }
        if (p + 1 < end && p[0] == '/' && p[1] == '/')
        {
            p += 2;
            while (p < end && *p != '\n')
                p++;
            continue;
        }
        if (p + 1 < end && p[0] == '/' && p[1] == '*')
        {
            p += 2;
            while (p + 1 < end && !(p[0] == '*' && p[1] == '/'))
                p++;
            if (p + 1 < end)
                p += 2;
            continue;
        }
        if (*p == '#')
        {
            while (p < end && *p != '\n')
                p++;
            continue;
        }
        break;
    }
    return p;
}

static bool isTerminatingScriptItem(const char *start, const char *end)
{
    start = skipCodeSpace(start, end);
    if (start >= end)
        return false;
    if (startsWithWord(start, end, "SC_END")
        || startsWithWord(start, end, "SC_RELEASE")
        || startsWithWord(start, end, "SC_JUMP")
        || startsWithWord(start, end, "SC_GOTO")
        || startsWithWord(start, end, "SC_CALL"))
        return true;
    if (startsWithWord(start, end, "SC_LOOP"))
        return hasWord(start, end, "SC_FOREVER");
    return false;
}

static bool containsTag(const char *start, const char *end, const char *tag)
{
    size_t len = strlen(tag);
    for (const char *p = start; p + len <= end; p++)
        if (!memcmp(p, tag, len))
            return true;
    return false;
}

static void checkActorScripts(const char *path, const char *text)
{
    if (strncmp(path, "games/", 6))
        return;
    long        line       = 1;
    int         braceDepth = 0;
    bool        sawAssign  = false;
    bool        inScript   = false;
    long        startLine  = 1;
    const char *bodyStart  = NULL;
    const char *itemStart  = NULL;
    const char *lastStart  = NULL;
    const char *lastEnd    = NULL;
    bool        hasScript  = false;
    int         parenDepth = 0;

    for (const char *p = text; *p; p++)
    {
        if (*p == '\n')
        {
            line++;
            continue;
        }
        if (*p == '/' && p[1] == '/')
        {
            p += 2;
            while (*p && *p != '\n')
                p++;
            if (*p == '\n')
                line++;
            continue;
        }
        if (*p == '/' && p[1] == '*')
        {
            p += 2;
            while (*p && !(*p == '*' && p[1] == '/'))
            {
                if (*p == '\n')
                    line++;
                p++;
            }
            if (*p)
                p++;
            continue;
        }
        if (*p == '"' || *p == '\'')
        {
            char quote = *p++;
            while (*p && *p != quote)
            {
                if (*p == '\\' && p[1])
                {
                    if (p[1] == '\n')
                        line++;
                    p += 2;
                    continue;
                }
                if (*p == '\n')
                    line++;
                p++;
            }
            if (!*p)
                break;
            continue;
        }
        if (*p == '#' && (p == text || p[-1] == '\n'))
        {
            while (*p && *p != '\n')
                p++;
            if (*p == '\n')
                line++;
            continue;
        }

        if (braceDepth == 0)
        {
            if (*p == '=')
                sawAssign = true;
            else if (*p == ';' || *p == ')')
                sawAssign = false;
            else if (*p == '{')
            {
                braceDepth = 1;
                if (sawAssign)
                {
                    inScript   = true;
                    startLine  = line;
                    bodyStart  = p + 1;
                    itemStart  = p + 1;
                    lastStart  = NULL;
                    lastEnd    = NULL;
                    hasScript  = false;
                    parenDepth = 0;
                }
                sawAssign = false;
            }
            continue;
        }

        if (*p == '{')
        {
            braceDepth++;
            continue;
        }
        if (*p == '}')
        {
            if (braceDepth == 1 && inScript)
            {
                const char *trimmed = skipCodeSpace(itemStart, p);
                if (trimmed + 3 <= p && !memcmp(trimmed, "SC_", 3)
                    && isupper((unsigned char)trimmed[3]))
                {
                    hasScript = true;
                    lastStart = trimmed;
                    lastEnd   = p;
                }
                if (hasScript && !isTerminatingScriptItem(lastStart, lastEnd))
                {
                    // Accept // FALLTHROUGH: either inside the array or in the
                    // comment block directly above it (up to 6 lines back).
                    const char *ctx = bodyStart;
                    int         nl  = 0;
                    while (ctx > text && nl < 7)
                    {
                        ctx--;
                        if (*ctx == '\n')
                            nl++;
                    }
                    if (!containsTag(ctx, p, "FALLTHROUGH:"))
                        wrong(path,
                              "line %ld: actor script does not end with a "
                              "terminator (add // FALLTHROUGH: if intentional)",
                              startLine);
                }
                inScript = false;
            }
            braceDepth--;
            continue;
        }
        if (braceDepth == 1 && inScript)
        {
            if (*p == '(')
                parenDepth++;
            else if (*p == ')' && parenDepth > 0)
                parenDepth--;
            else if (*p == ',' && parenDepth == 0)
            {
                const char *trimmed = skipCodeSpace(itemStart, p);
                if (trimmed + 3 <= p && !memcmp(trimmed, "SC_", 3)
                    && isupper((unsigned char)trimmed[3]))
                {
                    hasScript = true;
                    lastStart = trimmed;
                    lastEnd   = p;
                }
                itemStart = p + 1;
            }
        }
    }
}

static void checkLines(const char *path, const char *kind, long limit)
{
    size_t size;
    char  *text = readText(path, &size);
    if (!text)
        return;
    if (!strcmp(kind, "c") || !strcmp(kind, "h"))
        noteDeclarations(path, text);
    if (!strcmp(kind, "c"))
        checkActorScripts(path, text);
    long lines = 0;
    for (size_t i = 0; i < size; i++)
        lines += text[i] == '\n';
    free(text);
    if (lines > limit)
        tally(path, lines, ".%s file of more than %ld lines", kind, limit);
}

static void checkKind(const char *path)
{
    const char *name = strrchr(path, '/') + 1;
    const char *dot = strrchr(name, '.'), *kind = dot ? dot + 1 : "";
    if (!strcmp(name, "Makefile") || !strcmp(name, "README.md"))
        return;
    if (!strcmp(kind, "tsv"))
        checkTable(path, name);
    else if (!strcmp(kind, "pal"))
        checkPalette(path);
    for (size_t i = 0; i < COUNT(LIMITS); i++)
        if (!strcmp(kind, LIMITS[i].kind))
            checkLines(path, kind, LIMITS[i].lines);
    if (among(kind, KINDS, COUNT(KINDS)))
        return;
    // games/GAME/REST: an include is allowed by the path inside its game.
    const char *game = strchr(path, '/') + 1, *rest = strchr(game, '/');
    if (!strcmp(kind, "inc") && !strncmp(path, "games/", 6) && rest
        && among(rest + 1, INCLUDES, COUNT(INCLUDES)))
        return;
    if (dot)
        wrong(path, ".%s is not a kind of source file", kind);
    else
        wrong(path, "a file without a kind");
}

// A file or folder whose name ends in _NUMBER, filed under its series.
static struct Numbered
{
    char *series; // the path with # for the number; a folder ends in /
    long  number;
    int   width;
}            *numbered;

static size_t numberedCount;

// Note path[0..end) when its last part, before its first dot, is numbered.
static void   noteName(const char *path, size_t end, bool folder)
{
    static const char *const LANGUAGES[] = {
        "_ja", "_en", "_de", "_es", "_fr", "_it"};
    size_t start = end;
    while (start && path[start - 1] != '/')
        start--;
    size_t stem = start, tail;
    while (stem < end && path[stem] != '.')
        stem++;
    tail = stem;
    for (size_t i = 0; i < COUNT(LANGUAGES); i++)
        if (stem - start > 3 && !strncmp(path + stem - 3, LANGUAGES[i], 3))
            tail = stem - 3;
    size_t digits = tail;
    while (digits > start && isdigit((unsigned char)path[digits - 1]))
        digits--;
    if (digits == tail || digits < start + 2 || path[digits - 1] != '_'
        || !islower((unsigned char)path[digits - 2]))
        return;
    numbered     = resize(numbered, ++numberedCount, sizeof(*numbered));
    char *series = formatString("%.*s#%.*s%s",
                                (int)digits,
                                path,
                                (int)(end - tail),
                                path + tail,
                                folder ? "/" : "");
    numbered[numberedCount - 1] = (struct Numbered){
        series, strtol(path + digits, NULL, 10), (int)(tail - digits)};
}

static int byName(const void *a, const void *b)
{
    const struct Numbered *one = a, *other = b;
    int                    order = strcmp(one->series, other->series);
    if (order)
        return order;
    if (one->number != other->number)
        return one->number < other->number ? -1 : 1;
    return one->width - other->width;
}

static void checkNames(void)
{
    if (numberedCount)
        qsort(numbered, numberedCount, sizeof(*numbered), byName);
    for (size_t first = 0, end; first < numberedCount; first = end)
    {
        // A folder is noted once for each file in it: count it once.
        long members = 1;
        bool series  = true;
        for (end = first + 1;
             end < numberedCount
             && !strcmp(numbered[end].series, numbered[first].series);
             end++)
        {
            if (!byName(&numbered[end], &numbered[end - 1]))
                continue;
            members++;
            series = series
                  && numbered[end].number == numbered[end - 1].number + 1
                  && numbered[end].width == numbered[first].width;
        }
        if (series && members > 1)
            continue;
        const char *path = numbered[first].series, *name = strrchr(path, '#');
        for (size_t i = first; i < end; i++)
        {
            if (i > first && !byName(&numbered[i], &numbered[i - 1]))
                continue;
            char shown[1024];
            snprintf(shown,
                     sizeof(shown),
                     "%.*s%0*ld%s",
                     (int)(name - path),
                     path,
                     numbered[i].width,
                     numbered[i].number,
                     name + 1);
            // games/GAME/REST: a name is allowed by the path inside its game.
            const char *rest =
                strncmp(shown, "games/", 6) ? NULL : strchr(shown + 6, '/');
            if (!rest || !among(rest + 1, NUMBERED, COUNT(NUMBERED)))
                wrong(shown, "a numbered name that is not one of a series");
        }
    }
}

// Module export stubs (*stubs.s) and overlay import lists (imports.inc),
// checked per game once all tracked paths have been seen.
static struct StubExport
{
    char *game;
    char *symbol;
    char *path;
    long  line;
}            *stubExports;

static size_t stubExportCount;

static struct ImportFile
{
    char *game;
    char *path;
}            *importFiles;

static size_t importFileCount;

static bool   isIdentChar(char c)
{
    return isalnum((unsigned char)c) || c == '_';
}

// Parse one identifier starting at *at, skipping leading spaces/tabs.
static bool readIdent(const char **at, char *out, size_t cap)
{
    const char *p = *at;
    while (*p == ' ' || *p == '\t')
        p++;
    size_t len = 0;
    while (isIdentChar(p[len]))
        len++;
    if (!len || len >= cap)
        return false;
    memcpy(out, p, len);
    out[len] = '\0';
    *at      = p + len;
    return true;
}

static bool hasExport(const char *game, const char *symbol)
{
    for (size_t i = 0; i < stubExportCount; i++)
        if (!strcmp(stubExports[i].game, game)
            && !strcmp(stubExports[i].symbol, symbol))
            return true;
    return false;
}

static bool gameHasStubs(const char *game)
{
    for (size_t i = 0; i < stubExportCount; i++)
        if (!strcmp(stubExports[i].game, game))
            return true;
    return false;
}

static void recordStubFile(const char *game, const char *path)
{
    size_t size;
    char  *text = readText(path, &size);
    if (!text)
        return;
    char *row = text;
    for (long line = 1; row && *row; line++)
    {
        char       *after = cut(row, '\n');
        const char *p     = row;
        char        op[64], name[256];
        if (readIdent(&p, op, sizeof(op)) && !strcmp(op, "export_stub")
            && readIdent(&p, name, sizeof(name)))
        {
            char *symbol = formatString("%sStub", name);
            if (hasExport(game, symbol))
                wrong(path, "line %ld: duplicate export_stub %s", line, name);
            stubExports =
                resize(stubExports, ++stubExportCount, sizeof(*stubExports));
            stubExports[stubExportCount - 1] = (struct StubExport){
                copyString(game), symbol, copyString(path), line};
        }
        row = after;
    }
    free(text);
}

static void noteStubPath(const char *path)
{
    if (strncmp(path, "games/", 6))
        return;
    const char *slash = strchr(path + 6, '/');
    if (!slash)
        return;
    char   game[64];
    size_t gameLen = (size_t)(slash - (path + 6));
    if (!gameLen || gameLen >= sizeof(game))
        return;
    memcpy(game, path + 6, gameLen);
    game[gameLen]    = '\0';
    const char *rest = slash + 1;
    if (!strcmp(rest, "src/system/overlay/imports.inc"))
    {
        importFiles =
            resize(importFiles, ++importFileCount, sizeof(*importFiles));
        importFiles[importFileCount - 1] =
            (struct ImportFile){copyString(game), copyString(path)};
        return;
    }
    size_t len = strlen(rest);
    if (!strncmp(rest, "src/", 4) && len >= 7
        && !strcmp(rest + len - 7, "stubs.s"))
        recordStubFile(game, path);
}

static void checkStubs(void)
{
    static const char *const IWRAM_DIVIDES[] = {
        "slIWRAMSignedDivide",
        "slIWRAMSignedRemainder",
        "slIWRAMUnsignedDivide",
        "slIWRAMUnsignedRemainder",
    };

    for (size_t f = 0; f < importFileCount; f++)
    {
        const char *game = importFiles[f].game;
        const char *path = importFiles[f].path;
        size_t      size;
        char       *text = readText(path, &size);
        if (!text)
            continue;
        bool   verifyTargets = gameHasStubs(game);
        char **seen          = NULL;
        size_t seenCount     = 0;
        char  *row           = text;
        for (long line = 1; row && *row; line++)
        {
            char       *after = cut(row, '\n');
            const char *p     = row;
            char        op[64], name[256], target[256];
            if (readIdent(&p, op, sizeof(op)) && !strcmp(op, "stub")
                && readIdent(&p, name, sizeof(name)))
            {
                bool dup = false;
                for (size_t i = 0; i < seenCount; i++)
                    if (!strcmp(seen[i], name))
                    {
                        dup = true;
                        break;
                    }
                if (dup)
                    wrong(
                        path, "line %ld: duplicate import stub %s", line, name);
                else
                {
                    seen = resize(seen, ++seenCount, sizeof(*seen));
                    seen[seenCount - 1] = copyString(name);
                }
                while (*p == ' ' || *p == '\t')
                    p++;
                if (*p == ',')
                {
                    p++;
                    if (!readIdent(&p, target, sizeof(target)))
                        target[0] = '\0';
                }
                else
                    snprintf(target, sizeof(target), "%sStub", name);
                if (verifyTargets && target[0] && !hasExport(game, target)
                    && !among(target, IWRAM_DIVIDES, COUNT(IWRAM_DIVIDES)))
                    wrong(path,
                          "line %ld: import %s targets unknown stub %s",
                          line,
                          name,
                          target);
            }
            row = after;
        }
        for (size_t i = 0; i < seenCount; i++)
            free(seen[i]);
        free(seen);
        free(text);
    }
}

int main(int argc, char **argv)
{
    const char *usage =
        "usage: git ls-files games tools | ags-check [--alarms] [LIST]";

    startTool(argc, argv, usage);
    FILE *list = stdin;
    for (int i = 1; i < argc; i++)
    {
        if (!strcmp(argv[i], "--alarms"))
            alarms = true;
        else if (argv[i][0] == '-' || list != stdin
                 || !(list = fopen(argv[i], "r")))
        {
            fprintf(stderr, "%s\n", usage);
            return 2;
        }
    }
    char path[1024];
    long files = 0;
    while (fgets(path, sizeof(path), list))
    {
        path[strcspn(path, "\n")] = '\0';
        if (strncmp(path, "games/", 6) && strncmp(path, "tools/", 6))
            continue;
        files++;
        checkKind(path);
        noteStubPath(path);
        size_t length = strlen(path);
        noteName(path, length, false);
        for (size_t i = 6; i < length; i++)
            if (path[i] == '/')
                noteName(path, i, true);
    }
    checkNames();
    checkStubs();
    violations += checkDeclarations();
    if (alarms)
        for (size_t i = 0; i < tallyCount; i++)
            printf("ags-check: alarm: %d x %s\n",
                   tallies[i].count,
                   tallies[i].what);
    printf(
        "ags-check: %ld files, %d against the standard\n", files, violations);
    return violations != 0;
}
