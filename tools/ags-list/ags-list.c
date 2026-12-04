// ags-list.c
//
// Write the assembly for a table, in the table's order. The table's first line
// names its columns and says which form it is.
//
//   ags-list FOLDER/table.tsv FOLDER/table.s
//
// "list" and a form (icon4): lists of packed pictures. Each row is the list a
// picture belongs to and its file name without ".png", beside the table. A
// picture named NAME_ja.png, _de, _es, _fr or _it beside NAME.png replaces it
// in that edition. Each list becomes a global table of pointers ended by -1,
// with a global LISTEnd label at that -1, followed by its pictures in the same
// order. A picture named again later is pointed at again and placed once.
//
// "name\tfile\t...": a plain run of placements, one row each: the global name
// it starts (empty when it continues the one above), the packed file beside the
// table, "section" (empty, or the letter of a .rodata.X section), "align" (an
// alignment before it), "left" (bytes the original packer left after it, as hex
// digits) and "pad" (an alignment to fill to after it), "edition" (empty, or
// the one language edition the row is for: ja, en, de, es, fr or it) and "fill"
// (the byte the padding is made of, as hex digits, when it is not zero).
//
// "file\tname\t...": files whose leftovers differ by edition, one row each: the
// file as the assembler finds it, the global name it is placed under, then the
// bytes the original packer left after it in each edition (ja, en, de, es, fr,
// it), as hex digits. Each is filled to four bytes.
//
// "name\toverlay\tarea\tkind\tmap[\tattributes]": the scene table (ScenesWork),
// emitting SceneId<name>, OverlayId<overlay>, area, kind, MapIndex<map>, and
// optional attributes (0 when omitted).
//
// "name\tlayout\tpalette\ttiles_a\ttiles_b\ttiles_c\tanimation_tiles": the map
// resource table (MapsWork) and its trailing MapsTail words, emitting
// MapIndex<name> and MapResource<...> entries.
//
// "number\tmarker\tmap_marker\tsprite\tx\tz\tfacing\tshown_flag\tvisit\t
// visit_entrance\tto\tto_entrance\tedition": WorldMapPlaces, with optional
// per-edition rows ("ja" or "!ja").
//
// The table must be under games/GAME/: a row for one edition is assembled when
// the build defines GAME_EDITION_ and the edition, in capitals.
#include "../shared/shared.h"
#include <ctype.h>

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
    else if (!strcmp(header, "name\toverlay\tarea\tkind\tmap")
             || !strcmp(header, "name\toverlay\tarea\tkind\tmap\tattributes"))
    {
        bool hasAttrs = strstr(header, "\tattributes") != NULL;

        print(
            &out,
            "@ Written by ags-list from its table: do not edit.\n"
            "\t.include \"enums/area_ids.inc\"\n"
            "\t.include \"enums/game/main_routine_state.inc\"\n"
            "\t.macro scene name, overlay:req, area:req, kind:req, map:req%s\n"
            "\t.ifnb \\name\n"
            "\t.global SceneId\\name\n"
            "\t.equiv SceneId\\name, (. - ScenesWork) / 8\n"
            "\t.endif\n"
            "\t.2byte OverlayId\\overlay\n"
            "\t.byte \\area, \\kind\n"
            "\t.2byte MapIndex\\map, %s\n"
            "\t.endm\n"
            "\t.section .rodata\n"
            "\t.balign 4\n"
            "\t.global ScenesWork\n"
            "ScenesWork:\n",
            hasAttrs ? ", attributes:req" : "",
            hasAttrs ? "\\attributes" : "0");
        for (size_t i = 1; i < lines.len; i++)
        {
            if (!lines.items[i][0])
                continue;
            Strings f    = split(lines.items[i], '\t');
            size_t  need = hasAttrs ? 6 : 5;
            if (f.len != need)
                fail(
                    "%s: line %zu: expected %zu columns", argv[1], i + 1, need);
            if (hasAttrs)
                print(&out,
                      "\tscene %s, %s, %s, %s, %s, %s\n",
                      f.items[0],
                      f.items[1],
                      f.items[2],
                      f.items[3],
                      f.items[4],
                      f.items[5]);
            else
                print(&out,
                      "\tscene %s, %s, %s, %s, %s\n",
                      f.items[0],
                      f.items[1],
                      f.items[2],
                      f.items[3],
                      f.items[4]);
            freeStrings(&f);
        }
    }
    else if (!strcmp(header,
                     "name\tlayout\tpalette\ttiles_a\ttiles_b\ttiles_c"
                     "\tanimation_tiles"))
    {
        print(&out,
              "@ Written by ags-list from its table: do not edit.\n"
              "\t.macro map name:req, layout:req, palette:req, tiles_a:req, "
              "tiles_b:req, tiles_c:req, animation_tiles:req\n"
              "\t.global MapIndex\\name\n"
              "\t.equiv MapIndex\\name, (. - MapsWork) / 12\n"
              "\t.2byte MapResource\\layout, MapResource\\palette\n"
              "\t.2byte MapResource\\tiles_a, MapResource\\tiles_b, "
              "MapResource\\tiles_c\n"
              "\t.2byte MapResource\\animation_tiles\n"
              "\t.endm\n"
              "\t.section .rodata\n"
              "\t.balign 4\n"
              "\t.global MapsWork\n"
              "MapsWork:\n");
        for (size_t i = 1; i < lines.len; i++)
        {
            if (!lines.items[i][0])
                continue;
            Strings f = split(lines.items[i], '\t');
            if (f.len != 7)
                fail("%s: line %zu: expected 7 columns", argv[1], i + 1);
            print(&out,
                  "\tmap %s, %s, %s, %s, %s, %s, %s\n",
                  f.items[0],
                  f.items[1],
                  f.items[2],
                  f.items[3],
                  f.items[4],
                  f.items[5],
                  f.items[6]);
            freeStrings(&f);
        }
        print(&out,
              "\t.balign 4\n"
              "\t.global MapsTail\n"
              "MapsTail:\n"
              "\t.4byte 0, 3, 7, 9\n");
    }
    else if (!strcmp(header,
                     "number\tmarker\tmap_marker\tsprite\tx\tz\tfacing"
                     "\tshown_flag\tvisit\tvisit_entrance\tto\tto_entrance"
                     "\tedition"))
    {
        print(&out,
              "@ Written by ags-list from its table: do not edit.\n"
              "\t.include \"enums/flags.inc\"\n"
              "\t.include \"enums/sprite_ids.inc\"\n"
              "\t.include \"enums/field/scene_tables.inc\"\n"
              "\t.macro place number:req, marker:req, map_marker:req, "
              "sprite:req, x:req, z:req, facing:req, shown_flag:req, "
              "visit:req, visit_entrance:req, to:req, to_entrance:req\n"
              "\t.byte \\number, \\marker | \\map_marker << 4\n"
              "\t.2byte \\sprite, \\x, \\z, \\facing, \\shown_flag\n"
              "\t.ifc \\visit, never\n"
              "\t.2byte -1\n"
              "\t.else\n"
              "\t.2byte SceneId\\visit\n"
              "\t.endif\n"
              "\t.2byte \\visit_entrance\n"
              "\t.ifc \\to, none\n"
              "\t.2byte 0\n"
              "\t.else\n"
              "\t.2byte SceneId\\to\n"
              "\t.endif\n"
              "\t.2byte \\to_entrance\n"
              "\t.endm\n"
              "\t.section .rodata\n"
              "\t.balign 4\n"
              "\t.global WorldMapPlaces\n"
              "WorldMapPlaces:\n");
        for (size_t i = 1; i < lines.len; i++)
        {
            if (!lines.items[i][0])
                continue;
            Strings f = split(lines.items[i], '\t');
            if (f.len < 12 || f.len > 13)
                fail("%s: line %zu: expected 12 or 13 columns", argv[1], i + 1);
            const char *lang = cell(&f, 12);
            if (lang[0] == '!')
            {
                if (!lang[1] || !lang[2] || lang[3])
                    fail("%s: line %zu: bad edition \"%s\"",
                         argv[1],
                         i + 1,
                         lang);
                print(&out,
                      "\t.ifndef %s_EDITION_%c%c\n",
                      edition,
                      toupper((unsigned char)lang[1]),
                      toupper((unsigned char)lang[2]));
            }
            else if (lang[0])
                emitEditionIfdef(&out, edition, lang);
            print(&out,
                  "\tplace %s, %s, %s, %s, %s, %s, %s, %s, %s, %s, %s, %s\n",
                  f.items[0],
                  f.items[1],
                  f.items[2],
                  f.items[3],
                  f.items[4],
                  f.items[5],
                  f.items[6],
                  f.items[7],
                  f.items[8],
                  f.items[9],
                  f.items[10],
                  f.items[11]);
            if (lang[0])
                print(&out, "\t.endif\n");
            freeStrings(&f);
        }
        print(&out, "\t.fill 20\n");
    }
    else
        fail("%s: unrecognized table header", argv[1]);
    writeChanged(argv[2], &out);
    free(out.data);
    freeStrings(&lines);
    free(folder);
    return 0;
}
