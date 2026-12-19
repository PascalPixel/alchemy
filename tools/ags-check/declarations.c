// The linker checks names, but cannot tell a byte from a script word or a
// scalar from an array. Compare simple file-scope objects across source files.
// Only accept complete declarators in the project's column-zero style. Leave
// functions, pointers, compound types and macro expansions to the compiler.

#include "declarations.h"
#include "../shared/shared.h"
#include <ctype.h>

typedef struct
{
    char         *path;
    size_t        line;
    bool          external;
    char          name[128];
    char          type[128];
    unsigned      rank;
    unsigned long bounds[4];
} Object;

static Object     *objects;
static size_t      count, capacity;

static const char *readWord(const char *s, char *out, size_t size)
{
    size_t n = 0;
    while (isalnum((unsigned char)s[n]) || s[n] == '_')
        n++;
    if (!n || n >= size)
        return NULL;
    memcpy(out, s, n);
    out[n]  = '\0';
    s      += n;
    return s + strspn(s, " \t\r\n");
}

static bool parse(const char *s, Object *obj)
{
    char type[96];
    s = readWord(s, type, sizeof(type));
    if (s && !strcmp(type, "extern"))
    {
        obj->external = true;
        s             = readWord(s, type, sizeof(type));
    }
    const char *qualifier = "";
    if (s && !strcmp(type, "const"))
        qualifier = "const ";
    else if (s
             && (!strcmp(type, "ROM_TABLE")
                 || !strcmp(type, "ROM_TABLE_IN_RODATA")))
        qualifier = "ROM_TABLE ";
    if (*qualifier)
        s = readWord(s, type, sizeof(type));
    if (!s || !strcmp(type, "static") || !strcmp(type, "typedef")
        || !strcmp(type, "struct") || !strcmp(type, "union")
        || !strcmp(type, "enum"))
        return false;
    s = readWord(s, obj->name, sizeof(obj->name));
    if (!s)
        return false;
    snprintf(obj->type,
             sizeof(obj->type),
             "%s%s",
             qualifier,
             !strcmp(type, "FIXED") ? "Sint32" : type);
    while (*s == '[')
    {
        const char *end = strchr(++s, ']');
        if (!end || obj->rank == sizeof(obj->bounds) / sizeof(*obj->bounds))
            return false;
        // An omitted bound and an unevaluated expression are both unknown.
        char         *after;
        unsigned long value = strtoul(s, &after, 0);
        if (after == end)
            obj->bounds[obj->rank] = value;
        obj->rank++;
        s  = end + 1;
        s += strspn(s, " \t\r\n");
    }
    return *s == ';' || (!obj->external && *s == '=');
}

void noteDeclarations(const char *path, const char *text)
{
    if (strncmp(path, "games/", 6) || !strchr(path + 6, '/'))
        return;
    size_t line  = 1;
    bool   block = false;
    for (const char *s = text; *s; s++)
    {
        if (!block && (s == text || s[-1] == '\n')
            && (isalpha((unsigned char)*s) || *s == '_'))
        {
            Object obj = {0};
            if (parse(s, &obj))
            {
                if (count == capacity)
                {
                    capacity = capacity ? capacity * 2 : 256;
                    objects  = resize(objects, capacity, sizeof(*objects));
                }
                obj.path         = copyString(path);
                obj.line         = line;
                objects[count++] = obj;
            }
        }
        if (*s == '\n')
            line++;
        else if (block)
        {
            if (*s == '*' && s[1] == '/')
            {
                block = false;
                s++;
            }
        }
        else if (*s == '/' && s[1] == '*')
        {
            block = true;
            s++;
        }
        else if (*s == '/' && s[1] == '/')
            s += strcspn(s, "\n") - 1;
        else if (*s == '"' || *s == '\'')
        {
            char quote = *s;
            while (s[1] && s[1] != '\n')
            {
                s++;
                if (*s == quote)
                    break;
                if (*s == '\\' && s[1] && s[1] != '\n')
                    s++;
            }
        }
    }
}

static int byName(const void *a, const void *b)
{
    return strcmp(((const Object *)a)->name, ((const Object *)b)->name);
}

static bool sameGame(const Object *a, const Object *b)
{
    return !strncmp(a->path, b->path, strchr(a->path + 6, '/') + 1 - a->path)
        || !strncmp(a->path, "games/common/", 13)
        || !strncmp(b->path, "games/common/", 13);
}

static bool compatible(const Object *a, const Object *b)
{
    if (strcmp(a->type, b->type) || a->rank != b->rank)
        return false;
    for (unsigned i = 0; i < a->rank; i++)
        if (a->bounds[i] && b->bounds[i] && a->bounds[i] != b->bounds[i])
            return false;
    return true;
}

static void describe(const Object *obj)
{
    printf("%s:%zu: %s %s", obj->path, obj->line, obj->type, obj->name);
    for (unsigned i = 0; i < obj->rank; i++)
        if (obj->bounds[i])
            printf("[%lu]", obj->bounds[i]);
        else
            printf("[]");
}

int checkDeclarations(void)
{
    int violations = 0;
    if (count)
        qsort(objects, count, sizeof(*objects), byName);
    for (size_t start = 0, end; start < count; start = end)
    {
        end = start + 1;
        while (end < count && !strcmp(objects[start].name, objects[end].name))
            end++;
        for (size_t i = start; i < end; i++)
        {
            Object *decl = &objects[i];
            if (!decl->external)
                continue;
            // Accept any matching definition among edition alternatives.
            // Objects supplied by assembly or the linker have none here.
            Object *conflict = NULL;
            for (size_t j = start; j < end; j++)
            {
                Object *def = &objects[j];
                if (def->external || !sameGame(decl, def))
                    continue;
                if (compatible(decl, def))
                {
                    conflict = NULL;
                    break;
                }
                conflict = def;
            }
            if (conflict)
            {
                describe(decl);
                printf(" disagrees with ");
                describe(conflict);
                putchar('\n');
                violations++;
            }
        }
    }
    for (size_t i = 0; i < count; i++)
        free(objects[i].path);
    free(objects);
    return violations;
}
