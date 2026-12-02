// ags-list.c
//
// Write the assembly that places the files a table lists, in the table's order.
// The table's first line names its columns and says which of three kinds it is.
// The tool knows these forms and nothing of what the files hold.
//
//   ags-list FOLDER/list.tsv FOLDER/list.s
//
// "list" and a form (icon4): lists of packed pictures. Each row is the list a
// picture belongs to and its file name without ".png", beside the table. A
// picture named NAME_ja.png, _de, _es, _fr or _it beside NAME.png replaces it
// in that edition. Each list becomes a global table of pointers ended by -1,
// with a global LISTEnd label at that -1, followed by its pictures in the same
// order. A picture named again later is pointed at again and placed once.
//
// "name": a plain run of placements, one row each: the global name it starts
// (empty when it continues the one above), the packed file beside the table,
// "section" (empty, or the letter of a .rodata.X section), "align" (an
// alignment before it), "left" (bytes the original packer left after it, as hex
// digits) and "pad" (an alignment to fill to after it), "edition" (empty, or
// the one language edition the row is for: ja, en, de, es, fr or it) and "fill"
// (the byte the padding is made of, as hex digits, when it is not zero).
//
// "file": files whose leftovers differ by edition, one row each: the file as
// the assembler finds it, the global name it is placed under, then the bytes
// the original packer left after it in each edition (ja, en, de, es, fr, it),
// as hex digits. Each is filled to four bytes.
//
// The table must be under games/GAME/: a row for one edition is assembled when
// the build defines GAME_EDITION_ and the edition, in capitals.
#include "../shared/shared.h"

static const char *const LANGUAGES[] = {"ja", "de", "es", "fr", "it"};

static const char       *cell(const Strings *fields, size_t index)
{
    return index < fields->len ? fields->items[index] : "";
}

int main(int argc, char **argv)
{
    const char *usage = "usage: ags-list FOLDER/list.tsv FOLDER/list.s";
    startTool(argc, argv, usage);

    if (argc != 3)
        fail("%s", usage);
    const char *slash = strrchr(argv[1], '/');
    if (!slash)
        fail("%s: the table must sit in a folder", argv[1]);
    char *folder = formatString("%.*s", (int)(slash - argv[1]), argv[1]);
    char  edition[4];
    gamePrefix(folder, edition);
    Buffer  raw   = readFile(argv[1]);
    Strings lines = split((char *)raw.data, '\n');
    free(raw.data);
    if (!lines.len || !lines.items[0][0])
        fail("%s: empty", argv[1]);
    const char *header = lines.items[0];
    Buffer      out    = {0};
    if (!strncmp(header, "file\tname\t", 10))
    {
        static const char *const EDITIONS[] = {
            "JA", "EN", "DE", "ES", "FR", "IT"};

        print(&out,
              "@ Written by ags-list from its table: do not edit.\n"
              "\t.section .rodata\n");
        for (size_t i = 1; i < lines.len; i++)
        {
            if (!lines.items[i][0])
                continue;
            Strings f = split(lines.items[i], '\t');
            print(&out,
                  "\t.global %s\n%s:\n\t.incbin \"%s\"\n",
                  cell(&f, 1),
                  cell(&f, 1),
                  cell(&f, 0));
            for (size_t col = 2; col < 8; col++)
            {
                const char *left = cell(&f, col);

                if (!left[0])
                    continue;
                print(&out,
                      "\t.ifdef %s_EDITION_%s\n",
                      edition,
                      EDITIONS[col - 2]);
                emitHexBytes(&out, left);
                print(&out, "\t.endif\n");
            }
            print(&out, "\t.balign 4, 0\n");
            freeStrings(&f);
        }
    }
    else if (!strncmp(header, "name\tfile\t", 10))
    {
        char *section = copyString("\1");

        print(&out, "@ Written by ags-list from its table: do not edit.\n");
        for (size_t i = 1; i < lines.len; i++)
        {
            if (!lines.items[i][0])
                continue;
            Strings     f    = split(lines.items[i], '\t');
            const char *name = cell(&f, 0), *file = cell(&f, 1),
                       *sec = cell(&f, 2), *align = cell(&f, 3),
                       *left = cell(&f, 4), *pad = cell(&f, 5),
                       *lang = cell(&f, 6), *fill = cell(&f, 7);
            if (strcmp(section, sec))
            {
                free(section);
                section = copyString(sec);
                print(&out,
                      "\t.section .rodata%s%s\n",
                      section[0] ? "." : "",
                      section);
            }
            if (lang[0])
                emitEditionIfdef(&out, edition, lang);
            if (align[0])
                print(&out, "\t.balign %s\n", align);
            if (name[0])
                print(&out, "\t.global %s\n%s:\n", name, name);
            if (file[0])
                print(&out, "\t.incbin \"%s/%s\"\n", folder, file);
            emitHexBytes(&out, left);
            if (pad[0])
                print(&out, "\t.balign %s, 0x%s\n", pad, fill[0] ? fill : "0");
            if (lang[0])
                print(&out, "\t.endif\n");
            freeStrings(&f);
        }
        free(section);
    }
    else if (!strncmp(header, "list\t", 5) && header[5])
    {
        Strings     headerCells = split(header, '\t');
        const char *form        = headerCells.items[1];
        Strings     lists = {0}, names = {0};

        if (!form[0])
            fail("%s: missing list form", argv[1]);

        for (size_t i = 1; i < lines.len; i++)
        {
            if (!lines.items[i][0])
                continue;
            Strings f = split(lines.items[i], '\t');
            if (f.len != 2 || !f.items[0][0] || !f.items[1][0])
                fail("%s: %s", argv[1], lines.items[i]);
            addString(&lists, f.items[0]);
            addString(&names, f.items[1]);
            freeStrings(&f);
        }
        print(&out,
              "@ Written by ags-list from list.tsv: do not edit.\n"
              "\t.section .rodata\n");
        for (size_t first = 0; first < lists.len;)
        {
            size_t end = first;

            while (end < lists.len
                   && !strcmp(lists.items[end], lists.items[first]))
                end++;
            print(&out,
                  "\t.balign 4\n\t.global %s\n%s:\n",
                  lists.items[first],
                  lists.items[first]);
            for (size_t row = first; row < end; row++)
            {
                char *text = camelCase(names.items[row]);

                print(&out, "\t.4byte .L%s\n", text);
                free(text);
            }
            print(&out,
                  "\t.global %sEnd\n%sEnd:\n\t.4byte -1\n",
                  lists.items[first],
                  lists.items[first]);
            for (size_t row = first; row < end; row++)
            {
                size_t earlier = 0;

                while (earlier < row
                       && strcmp(names.items[earlier], names.items[row]))
                    earlier++;
                if (earlier < row)
                    continue;
                char *png = formatString("%s/%s.png", folder, names.items[row]);
                if (!exists(png))
                    fail("%s: no such picture", png);
                free(png);
                char *text = camelCase(names.items[row]);
                print(&out, ".L%s:\n", text);
                free(text);
                int open = 0;
                for (size_t l = 0; l < sizeof LANGUAGES / sizeof *LANGUAGES;
                     l++)
                {
                    char *lp = formatString(
                        "%s/%s_%s.png", folder, names.items[row], LANGUAGES[l]);
                    bool found = exists(lp);

                    free(lp);
                    if (!found)
                        continue;
                    emitEditionIfdef(&out, edition, LANGUAGES[l]);
                    print(&out,
                          "\t.incbin \"%s/%s_%s.%s\"\n\t.else\n",
                          folder,
                          names.items[row],
                          LANGUAGES[l],
                          form);
                    open++;
                }
                print(&out,
                      "\t.incbin \"%s/%s.%s\"\n",
                      folder,
                      names.items[row],
                      form);
                while (open--)
                    print(&out, "\t.endif\n");
            }
            print(&out, "\t.balign 4, 0\n");
            first = end;
        }
        freeStrings(&lists);
        freeStrings(&names);
        freeStrings(&headerCells);
    }
    else
        fail("%s: the first line must start with list, name or file", argv[1]);
    writeChanged(argv[2], &out);
    free(out.data);
    freeStrings(&lines);
    free(folder);
    return 0;
}
