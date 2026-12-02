// ags-maps.c
//
// Write the assembly for every map of the field from the tables in its folder.
//
//   ags-maps games/GAME/src/map games/GAME/src/map/maps.s
//
// maps.tsv, beside the maps' folders, lists the folders in the order the Game
// Pak holds the maps, with a name for a map when the folder's is not used
// (snow_cave is FieldSnowCave). Each folder holds the map's own tables:
//
//   header.tsv  one row: the twelve numbers of the map's header.
//   layers.tsv  three rows: the eight numbers of each layer.
//   contents.tsv  one row for each block the header points at, in order: the
//               block's name, its packed file (in this folder, or as
//               FOLDER/FILE in another map's) and an alignment to zero-fill
//               to after it. The block "none" is a pointer of zero; a block
//               with no file is the map's treasure spots.
//   spots.tsv   one row a treasure spot: column, row and subject. Only where
//               the map has any.
//   tilesets.tsv  the tilesets that follow the map, where any does: the
//               tileset's folder in ../graphics/tileset and, when only one
//               part of it follows (one palette of the folder "palette"),
//               that part.
//   placed.tsv  only for the test maps, which each hold a copy of the same
//               blank tileset under a name of their own: a global name, a
//               packed file as a path from the maps' folder, and what follows
//               it, as in a tileset's packed.tsv.
//
// Each tileset's folder has packed.tsv, one row a packed file in the order the
// Game Pak holds them: the part (palette, tiles_a), its file, the bytes the
// original packer left after it as hex digits, an alignment to fill to and the
// byte to fill with when it is not zero. A part's global name is made of the
// folder's and its own: TilesetVenusLighthouseTilesA.
//
// The last column of each is "edition": empty, or the one language edition the
// row is for (ja, en, de, es, fr or it).
#include "../shared/shared.h"

#define MAX_CELLS 16

typedef struct
{
    char  *text;
    char  *(*rows)[MAX_CELLS];
    size_t count;
} Table;

static char game[4];

static void freeTable(Table *table)
{
    free(table->rows);
    free(table->text);
    *table = (Table){0};
}

// Read a table whole; every cell a row lacks is an empty string. A table that
// may be left out is empty when its file is not there.
static Table load(const char *folder, const char *name, bool needed)
{
    Table table = {0};
    char *path  = formatString("%s/%s.tsv", folder, name);

    if (!needed && !exists(path))
    {
        free(path);
        return table;
    }
    Buffer raw = readFile(path);
    free(path);
    table.text  = (char *)raw.data;
    size_t room = 0;
    char  *line = strchr(table.text, '\n');
    for (line = line ? line + 1 : table.text + raw.len; *line;)
    {
        char *next = strchr(line, '\n');
        if (next)
            *next++ = 0;
        else
            next = line + strlen(line);
        if (!*line)
        {
            line = next;
            continue;
        }
        if (table.count == room)
        {
            room       = room ? room * 2 : 16;
            table.rows = resize(table.rows, room, sizeof *table.rows);
        }
        for (int empty = 0; empty < MAX_CELLS; empty++)
            table.rows[table.count][empty] = "";
        table.rows[table.count][0] = line;
        int cell                   = 0;
        for (char *at = line; *at; at++)
            if (*at == '\t' && cell < MAX_CELLS - 1)
            {
                *at                             = 0;
                table.rows[table.count][++cell] = at + 1;
            }
        table.count++;
        line = next;
    }
    return table;
}

static void begin(Buffer *out, const char *edition)
{
    if (edition[0])
        emitEditionIfdef(out, game, edition);
}

static void end(Buffer *out, const char *edition)
{
    if (edition[0])
        print(out, "\t.endif\n");
}

static void bytes(Buffer *out, char **cells, int count)
{
    print(out, "\t.byte %s", cells[0]);
    for (int cell = 1; cell < count; cell++)
        print(out, ", %s", cells[cell]);
    byte(out, '\n');
}

// A packed file under its global name, and what the packer left after it.
static void place(Buffer     *out,
                  const char *name,
                  const char *folder,
                  const char *file,
                  char      **after)
{
    begin(out, after[3]);
    print(out,
          "\t.global %s\n%s:\n\t.incbin \"%s/%s\"\n",
          name,
          name,
          folder,
          file);
    emitHexBytes(out, after[0]);
    if (after[1][0])
        print(out,
              "\t.balign %s, 0x%s\n",
              after[1],
              after[2][0] ? after[2] : "0");
    end(out, after[3]);
}

int main(int argc, char **argv)
{
    const char *usage = "usage: ags-maps FOLDER FOLDER/maps.s";

    startTool(argc, argv, usage);

    if (argc != 3)
        fail("%s", usage);
    const char *folder = argv[1];
    gamePrefix(folder, game);
    Table  maps = load(folder, "maps", true);
    char  *sets = formatString("%s/../graphics/tileset", folder);
    Buffer out  = {0};
    print(&out,
          "@ Written by ags-maps from the tables in each map's folder: "
          "do not edit.\n\t.section .rodata\n");
    for (size_t map = 0; map < maps.count; map++)
    {
        const char *name     = maps.rows[map][0];
        char       *own      = formatString("%s/%s", folder, name);
        Table       header   = load(own, "header", true);
        Table       layers   = load(own, "layers", true);
        Table       blocks   = load(own, "contents", true);
        Table       spots    = load(own, "spots", false);
        Table       tilesets = load(own, "tilesets", false);
        Table       placed   = load(own, "placed", false);
        char       *field;
        if (maps.rows[map][1][0])
            field = copyString(maps.rows[map][1]);
        else
        {
            char *suffix = camelCase(name);

            field        = formatString("Field%s", suffix);
            free(suffix);
        }
        for (size_t row = 0; row < header.count; row++)
        {
            char **cells = header.rows[row];
            begin(&out, cells[12]);
            print(&out, "\t.global %s\n%s:\n", field, field);
            bytes(&out, cells, 12);
            end(&out, cells[12]);
        }
        for (size_t row = 0; row < layers.count; row++)
        {
            char **cells = layers.rows[row];
            begin(&out, cells[8]);
            bytes(&out, cells, 8);
            end(&out, cells[8]);
        }
        for (size_t row = 0; row < blocks.count; row++)
        {
            char **cells = blocks.rows[row];
            begin(&out, cells[3]);
            if (!strcmp(cells[0], "none"))
                print(&out, "\t.4byte 0\n");
            else
                print(&out, "\t.4byte .L%s_%s - %s\n", field, cells[0], field);
            end(&out, cells[3]);
        }
        for (size_t row = 0; row < blocks.count; row++)
        {
            char **cells = blocks.rows[row];
            if (!strcmp(cells[0], "none"))
                continue;
            begin(&out, cells[3]);
            print(&out, ".L%s_%s:\n", field, cells[0]);
            if (cells[1][0])
                print(&out,
                      "\t.incbin \"%s/%s\"\n",
                      strchr(cells[1], '/') ? folder : own,
                      cells[1]);
            else
            {
                for (size_t spot = 0; spot < spots.count; spot++)
                {
                    char **one = spots.rows[spot];
                    if (cells[3][0] && one[3][0] && strcmp(cells[3], one[3]))
                        continue;
                    if (!cells[3][0])
                        begin(&out, one[3]);
                    bytes(&out, one, 3);
                    if (!cells[3][0])
                        end(&out, one[3]);
                }
                print(&out, "\t.byte 0xff, 0xff, 0xff\n");
            }
            if (cells[2][0])
                print(&out, "\t.balign %s, 0\n", cells[2]);
            end(&out, cells[3]);
        }
        for (size_t row = 0; row < tilesets.count; row++)
        {
            char **cells   = tilesets.rows[row];
            char  *set     = formatString("%s/%s", sets, cells[0]);
            Table  packed  = load(set, "packed", true);
            char  *setName = camelCase(cells[0]);
            for (size_t part = 0; part < packed.count; part++)
            {
                char **one   = packed.rows[part];
                bool   other = !strncmp(one[1], "../", 3);

                if (cells[1][0] && strcmp(cells[1], one[0]))
                    continue;
                char *partName = camelCase(one[0]);
                char *global   = formatString("Tileset%s%s", setName, partName);
                place(&out,
                      global,
                      other ? sets : set,
                      one[1] + (other ? 3 : 0),
                      one + 2);
                free(global);
                free(partName);
            }
            free(setName);
            freeTable(&packed);
            free(set);
        }
        for (size_t row = 0; row < placed.count; row++)
            place(&out,
                  placed.rows[row][0],
                  folder,
                  placed.rows[row][1],
                  placed.rows[row] + 2);
        free(field);
        freeTable(&placed);
        freeTable(&tilesets);
        freeTable(&spots);
        freeTable(&blocks);
        freeTable(&layers);
        freeTable(&header);
        free(own);
    }
    writeChanged(argv[2], &out);
    free(out.data);
    free(sets);
    freeTable(&maps);
    return 0;
}
