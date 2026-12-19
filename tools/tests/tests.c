// tests.c
//
// Exercise host tools with small invented assets, without reading a ROM. Tests
// cover editable inputs, encoded layout, dependency updates, and rejected
// inputs that must leave an existing output intact. Each run uses a temporary
// directory and requires ordinary error exits rather than crashes.
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE
#include "../ags-graphics/graphics.h"
#include "../shared/assembly.h"
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

static char *tools;

static void  check(bool condition, const char *message)
{
    if (!condition)
        fail("test: %s", message);
}

static void equal(const Buffer *a, const Buffer *b, const char *message)
{
    check(a->len == b->len && (!a->len || !memcmp(a->data, b->data, a->len)),
          message);
}

static void save(const char *path, const void *data, size_t size)
{
    Buffer b = {(uint8_t *)data, size, size};
    writeFile(path, &b);
}

static void textFile(const char *path, const char *text)
{
    save(path, text, strlen(text));
}

// Capture each command in its own log. A rejected fixture must fail cleanly
// with status one, not through a signal or missing executable.
static void runProgram(const char *path, bool success, char *const args[])
{
    pid_t child = fork();
    check(child >= 0, "fork");
    if (!child)
    {
        if (!freopen("command.log", "w", stdout)
            || !freopen("command.log", "a", stderr))
            _exit(127);
        execvp(path, args);
        _exit(127);
    }
    int status;
    while (waitpid(child, &status, 0) < 0)
        check(errno == EINTR, "waitpid");
    // A rejected input must produce an ordinary error, never a crash.
    if (!WIFEXITED(status)
        || (success ? WEXITSTATUS(status) != 0 : WEXITSTATUS(status) != 1))
    {
        Buffer log = readFile("command.log");
        fprintf(stderr, "%s", log.data);
        fail("%s returned unexpected status %d", path, status);
    }
}

static void run(const char *name, bool success, char *const args[])
{
    char *path = formatString("%s/ags-%s", tools, name);
    runProgram(path, success, args);
    free(path);
}

#define RUN(name, success, ...)                                                \
    run(name, success, (char *const[]){(char *)name, __VA_ARGS__, NULL})

static Buffer decodePalette(const Buffer *packed)
{
    Buffer out = {0};
    size_t at  = 0;
    for (;;)
    {
        check(at < packed->len, "palette flags are present");
        unsigned flags = packed->data[at++];
        for (unsigned bit = 0; bit < 8; bit++)
        {
            check(at < packed->len, "palette token is present");
            if (!(flags & (0x80 >> bit)))
            {
                byte(&out, packed->data[at++]);
                continue;
            }
            check(at + 2 <= packed->len, "palette copy is complete");
            unsigned first = packed->data[at++], second = packed->data[at++];
            size_t   distance = (first >> 4) * 256 + second;
            if (!distance)
                return out;
            size_t length = (first & 15) + 1;
            if (length == 1)
            {
                check(at < packed->len, "long palette copy is complete");
                length = packed->data[at++] + 17;
            }
            check(distance <= out.len, "palette copy refers to earlier output");
            for (size_t i = 0; i < length; i++)
                byte(&out, out.data[out.len - distance]);
        }
    }
}

// Round-trip invented palette streams, including copies that overlap their
// source and literal edits that differ from the packing input.
static void compression(void)
{
    for (size_t length = 0; length <= 10000;
         length        = length ? length * 3 + 1 : 1)
    {
        Buffer   input = {0};
        uint32_t seed  = 0x12345678;
        for (size_t i = 0; i < length; i++)
        {
            seed = seed * 1664525 + 1013904223;
            byte(&input, i % 32 < 16 ? seed >> 24 : i % 7);
        }
        Buffer packed  = compressLz(&input, &input, "plz", packer);
        Buffer decoded = decodePalette(&packed);
        equal(&input,
              &decoded,
              "palette compression round trip, including overlapping copies");
        free(input.data);
        free(packed.data);
        free(decoded.data);
    }
    uint8_t shipped[600], neutral[600];
    for (size_t i = 0; i < sizeof(shipped); i++)
    {
        shipped[i] = i % 2;
        neutral[i] = i % 2 ? 2 : 0;
    }
    Buffer a = {shipped, sizeof(shipped), 0}, b = {neutral, sizeof(neutral), 0};
    Buffer packed  = compressLz(&a, &b, "plz", packer);
    Buffer decoded = decodePalette(&packed);
    equal(&a, &decoded, "post-packing literal edits survive copies");
    free(packed.data);
    free(decoded.data);

    uint8_t zeros[]    = {0, 0, 7, 0, 8};
    uint8_t expected[] = {0xe1, 7, 0xe0, 8, 0};
    a                  = (Buffer){zeros, sizeof(zeros), 0};
    b                  = (Buffer){expected, sizeof(expected), 0};
    packed             = compressZeros(&a);
    equal(&packed, &b, "zero-skip lengths and terminator");
    free(packed.data);
    Buffer empty = {0};
    writeChanged("empty.ld", &empty);
    writeChanged("empty.ld", &empty);
    check(exists("empty.ld"), "empty linker fragments can be saved repeatedly");
}

static void assembly(void)
{
    Assembly first = {0}, second = {0};
    Buffer   source = {0};
    byte(&first.bytes, 7);
    alignAssembly(&first, 4, 0);
    labelAt(&second, "Start", 0, true);
    labelAt(&second, "Alias", 0, false);
    addPointer(&second, "External", 12);
    byte(&second.bytes, 9);
    labelAt(&second, "End", second.bytes.len, false);
    appendAssembly(&first, &second);
    print(&source, "@ prefix\n");
    appendAssemblySource(&source, &first);
    check(first.labels[0].offset == 4 && first.pointers[0].offset == 4,
          "appended assembly rebases labels and relocations together");
    check(strstr((char *)source.data, "@ prefix\n\t.balign 4\n")
              && strstr((char *)source.data,
                        "Start:\nAlias:\n\t.4byte External + 12\n")
              && strstr((char *)source.data, "\t.byte 0x09\nEnd:\n"),
          "assembly preserves caller text, shared labels, pointers, and end "
          "labels");
    free(source.data);
    freeAssembly(&first);
    freeAssembly(&second);
}

static void graphics(void)
{
    Image image = {.width = 16, .height = 16, .depth = 4};
    for (unsigned i = 0; i < 16; i++)
    {
        byte(&image.palette, i * 8);
        byte(&image.palette, 0);
        byte(&image.palette, 0);
    }
    for (unsigned y = 0; y < 16; y++)
        for (unsigned x = 0; x < 16; x++)
            byte(&image.pixels, (x / 8 + y / 8 * 2 + 1));
    Buffer png = writeImage(&image);
    writeFile("tiles.png", &png);
    RUN("graphics", true, "tiles.png", "tiles.4bpp");
    Buffer tiles = readFile("tiles.4bpp");
    check(tiles.len == 128, "four 4bpp tiles");
    for (size_t i = 0; i < tiles.len; i++)
        check(tiles.data[i] == (i / 32 + 1) * 17,
              "tile order and packed pixel pairs");
    RUN("graphics",
        true,
        "tiles.png",
        "redrawn.png",
        "--from",
        "4bpp",
        "--to",
        "4bpp16x16");
    RUN("graphics", true, "redrawn.png", "redrawn.4bpp16x16");
    Buffer redrawn = readFile("redrawn.4bpp16x16");
    equal(&tiles, &redrawn, "redrawing preserves the tile stream");
    textFile("list.tsv", "part\tform\nTILES\t4bpp\n");
    RUN("graphics", true, "list.tsv", "list.parts");
    Buffer listed = readFile("list.parts"), rules = readFile("list.parts.d");
    equal(&tiles, &listed, "a part list writes its parts in turn");
    check(!strcmp((char *)rules.data, "list.parts: tiles.png\ntiles.png:\n"),
          "a part list names its parts as prerequisites");
    check(!exists("tiles.4bpp.d"), "a single source needs no dependency file");
    textFile("redraw_list.tsv", "part\tform\ntiles\t4bpp\n");
    RUN("graphics",
        true,
        "redraw_list.tsv",
        "list-redrawn.png",
        "--to",
        "4bpp");
    RUN("graphics", true, "list-redrawn.png", "list-redrawn.4bpp");
    Buffer listRedrawn = readFile("list-redrawn.4bpp");
    equal(&tiles, &listRedrawn, "redrawing a part list skips its header");
    // Standalone JASC-PAL palettes: direct .gbapal, parts list, and --palette.
    textFile("swatch.pal", "JASC-PAL\n0100\n4\n0 0 0\n8 0 0\n0 16 0\n0 0 24\n");
    RUN("graphics", true, "swatch.pal", "swatch.gbapal");
    Buffer  palOut      = readFile("swatch.gbapal");
    uint8_t palExpect[] = {0x00, 0x00, 0x01, 0x00, 0x40, 0x00, 0x00, 0x0c};
    Buffer  palRef      = {palExpect, sizeof(palExpect), 0};
    equal(&palOut, &palRef, "JASC-PAL encodes 5-bit GBA colours");
    textFile("pal_parts.tsv", "part\tform\nswatch\tgbapal\n");
    RUN("graphics", true, "pal_parts.tsv", "pal_parts.parts");
    Buffer palPart  = readFile("pal_parts.parts");
    Buffer palRules = readFile("pal_parts.parts.d");
    equal(&palOut, &palPart, "a part list reads a standalone .pal");
    check(!strcmp((char *)palRules.data,
                  "pal_parts.parts: swatch.pal\nswatch.pal:\n"),
          "a part list records .pal prerequisites");
    textFile("full.pal",
             "JASC-PAL\n0100\n16\n0 0 0\n8 0 0\n16 0 0\n24 0 0\n"
             "32 0 0\n40 0 0\n48 0 0\n56 0 0\n64 0 0\n72 0 0\n"
             "80 0 0\n88 0 0\n96 0 0\n104 0 0\n112 0 0\n120 0 0\n");
    RUN("graphics",
        true,
        "redraw_list.tsv",
        "pal-redrawn.png",
        "--to",
        "4bpp",
        "--palette",
        "full.pal");
    RUN("graphics", true, "pal-redrawn.png", "pal-redrawn.gbapal");
    RUN("graphics", true, "full.pal", "full.gbapal");
    Buffer redrawnPal = readFile("pal-redrawn.gbapal"),
           fullPal    = readFile("full.gbapal");
    equal(&redrawnPal, &fullPal, "redraw --palette accepts a .pal file");
    textFile("bad.pal", "JASC-PAL\n0100\n1\n1 0 0\n");
    RUN("graphics", false, "bad.pal", "bad.gbapal");
    free(palOut.data);
    free(palPart.data);
    free(palRules.data);
    free(redrawnPal.data);
    free(fullPal.data);
    free(listRedrawn.data);
    free(listed.data);
    free(rules.data);
    Buffer pictureRun = {0};
    for (unsigned n = 0; n < 2; n++)
    {
        Image picture = {.width = n + 1, .height = 2, .depth = 8};
        for (unsigned i = 0; i < 256; i++)
            for (unsigned c = 0; c < 3; c++)
                byte(&picture.palette, i);
        for (unsigned i = 0; i < picture.width * 2; i++)
            byte(&picture.pixels, n * 16 + i);
        append(&pictureRun, picture.pixels.data, picture.pixels.len);
        Buffer png  = writeImage(&picture);
        char  *name = formatString("run_%02u.png", n);
        writeFile(name, &png);
        free(name);
        free(png.data);
        freeImage(&picture);
    }
    RUN("graphics", true, "run_00.png", "run.bitmaps");
    Buffer written = readFile("run.bitmaps");
    equal(&pictureRun,
          &written,
          "a picture run writes each picture's pixels in turn");
    RUN("graphics", false, "run_01.png", "run.bitmaps");
    free(written.data);
    free(pictureRun.data);
    textFile("map.tsv", "0\t1\n1\t2\n255\t255\n3\t4\n");
    RUN("graphics", true, "map.tsv", "map.plane");
    Buffer  plane      = readFile("map.plane");
    uint8_t expected[] = {1, 2, 255, 255, 3, 4};
    Buffer  reference  = {expected, sizeof(expected), 0};
    equal(&plane,
          &reference,
          "a plane writes a byte for each cell under its header");
    textFile("narrow.tsv", "0\t1\n1\t2\n3\n");
    RUN("graphics", false, "narrow.tsv", "narrow.plane");
    textFile("grid_picture.tsv", "0\t1\n1\t5\n1\t8\n");
    textFile("grid_behavior.tsv", "0\t1\n2\t6\n2\t0\n");
    textFile("grid_shape.tsv", "0\t1\n3\t7\n3\t0\n");
    RUN("graphics", true, "grid_picture.tsv", "grid.grid");
    Buffer  grid          = readFile("grid.grid");
    uint8_t gridBytes[]   = {2, 6, 2, 0, 3, 7, 3, 0, 1, 0, 5, 0, 1, 0, 8, 0};
    Buffer  gridReference = {gridBytes, sizeof(gridBytes), 0};
    equal(&grid,
          &gridReference,
          "a grid writes behaviors, shapes, cell pictures");
    free(grid.data);
    textFile("points.tsv", "id\tx\n1\t2\n");
    textFile("entrances.tsv", "id\tz\n3\t4\n");
    textFile("bounds.tsv", "left\n-1\n");
    RUN("graphics", true, "points.tsv", "scene.scene");
    Buffer  sceneTable     = readFile("scene.scene");
    uint8_t sceneBytes[]   = {12, 0,   16, 0, 18, 0,   0,   0,   1,   2,
                              0,  255, 3,  4, 0,  255, 255, 255, 255, 255};
    Buffer  sceneReference = {sceneBytes, sizeof(sceneBytes), 0};
    equal(&sceneTable,
          &sceneReference,
          "a scene writes its header, its tables each with its end, and an "
          "empty edit list");
    free(sceneTable.data);
    // An edition's scene has all three of its own tables.
    textFile("points_ja.tsv", "id\n1\n");
    textFile("entrances_ja.tsv", "id\n2\n");
    RUN("graphics", false, "points_ja.tsv", "twoscene.scene");
    RUN("graphics", false, "entrances.tsv", "named.scene");
    textFile("grid_picture_ja.tsv", "0\n36863\n");
    RUN("graphics", false, "grid_picture_ja.tsv", "widepicture.grid");
    textFile("grid_picture_ja.tsv", "0\n4095\n");
    textFile("grid_actors_ja.tsv",
             "column\trow\tlayer\tpriority\n0\t0\t0\t0\n");
    RUN("graphics", false, "grid_picture_ja.tsv", "noactor.grid");
    textFile("grid_actors_ja.tsv",
             "column\trow\tlayer\tpriority\n0\t0\t0\t2\n");
    textFile("grid_behavior_ja.tsv", "0\n255\n");
    textFile("grid_shape_ja.tsv", "0\n12\n");
    RUN("graphics", true, "grid_picture_ja.tsv", "bases.grid");
    Buffer  bases          = readFile("bases.grid");
    uint8_t basesBytes[]   = {255, 12, 0xff, 0x8f};
    Buffer  basesReference = {basesBytes, sizeof(basesBytes), 0};
    equal(&bases,
          &basesReference,
          "an edition's grid is its own tables, its actors above the picture");
    free(bases.data);
    textFile("grid_behavior_ja.tsv", "0\nff\n");
    RUN("graphics", false, "grid_picture_ja.tsv", "hexbehavior.grid");
    textFile("grid_behavior_ja.tsv", "0\n255\n");
    textFile("grid_shape_ja.tsv", "0\n256\n");
    RUN("graphics", false, "grid_picture_ja.tsv", "wideshape.grid");
    textFile("grid_shape_ja.tsv", "0\n12\n12\n");
    RUN("graphics", false, "grid_picture_ja.tsv", "tallshape.grid");
    textFile("screen.tsv", "0\t1\n128\t1023\n1\t2\n");
    textFile("screen.flip.tsv", "0\t1\n\th\nv\thv\n");
    textFile("screen.palette.tsv", "0\t1\n14\t14\n14\t14\n");
    RUN("graphics", true, "screen.tsv", "screen.tilemap");
    Buffer  screen          = readFile("screen.tilemap");
    uint8_t screenBytes[]   = {0x80, 0xe0, 0xff, 0xe7, 1, 0xe8, 2, 0xec};
    Buffer  screenReference = {screenBytes, sizeof(screenBytes), 0};
    equal(&screen, &screenReference, "a tile map writes tile, flips, palette");
    free(screen.data);
    textFile("hextile.tsv", "0\n3ff\n");
    RUN("graphics", false, "hextile.tsv", "hextile.tilemap");
    textFile("widetile.tsv", "0\n1024\n");
    RUN("graphics", false, "widetile.tsv", "widetile.tilemap");
    textFile("ragged.tsv", "0\t1\n1\t2\n3\n");
    RUN("graphics", false, "ragged.tsv", "ragged.tilemap");
    textFile("walls.tsv",
             "0\t1\t2\t3\t4\t5\t6\t7\n"
             "0\t1\t2\t3\t4\t5\t6\t7\n"
             "8\t9\t10\t11\t12\t13\t14\t15\n"
             "0\t0\t0\t0\t1\t1\t1\t1\n"
             "2\t2\t2\t2\t3\t3\t3\t3\n"
             "15\t15\t15\t15\t15\t15\t15\t15\n"
             "15\t15\t15\t15\t15\t15\t15\t15\n"
             "15\t15\t15\t15\t15\t15\t15\t15\n"
             "15\t15\t15\t15\t15\t15\t15\t15\n");
    RUN("graphics", true, "walls.tsv", "walls.collision");
    Buffer walls = readFile("walls.collision");
    check(walls.len == 32, "four collision tiles of eight bytes");
    uint8_t wallBytes[]   = {0x10,
                             0x32,
                             0x98,
                             0xba,
                             0,
                             0,
                             0x22,
                             0x22,
                             0x54,
                             0x76,
                             0xdc,
                             0xfe,
                             0x11,
                             0x11,
                             0x33,
                             0x33};
    Buffer  wallReference = {wallBytes, sizeof(wallBytes), 0};
    walls.len             = sizeof(wallBytes);
    equal(&walls,
          &wallReference,
          "collision tiles run across, rows down, left value low");
    free(walls.data);
    textFile("short.tsv", "0\t1\t2\t3\n0\t1\t2\t3\n0\t1\t2\t3\n0\t1\t2\t3\n");
    RUN("graphics", false, "short.tsv", "short.collision");
    textFile("records.tsv", "id\tx\tname\n1\t515\tQuake\n2\t4\tSpire\n");
    RUN("graphics", true, "records.tsv", "records.table");
    Buffer  records         = readFile("records.table");
    uint8_t recordBytes[]   = {1, 3, 2, 2, 4, 0};
    Buffer  recordReference = {recordBytes, sizeof(recordBytes), 0};
    equal(&records, &recordReference, "a label column writes nothing");
    free(records.data);
    textFile("corners.tsv",
             "top_left\ttop_left_flip\ttop_left_palette\n"
             "1\thv\t3\n2\t\t0\n");
    RUN("graphics", true, "corners.tsv", "corners.table");
    Buffer  corners         = readFile("corners.table");
    uint8_t cornerBytes[]   = {1, 0x3c, 2, 0};
    Buffer  cornerReference = {cornerBytes, sizeof(cornerBytes), 0};
    equal(&corners,
          &cornerReference,
          "a corner's flip and palette join the tile before them");
    free(corners.data);
    textFile("anims.tsv",
             "animation\tcommand\tvalue\tcount\tdestination\tticks\n"
             "1\tpicture\t1536\t2\t1152\t10\n1\tjump\t0\n10\tstop\n");
    textFile("anims.paused.tsv", "animation\n10\n");
    RUN("graphics", true, "anims.tsv", "anims.script");
    Buffer  anims         = readFile("anims.script");
    uint8_t animBytes[]   = {0x01,
                             0xfd,
                             0x00,
                             0x06,
                             0x02,
                             0x00,
                             0x80,
                             0x04,
                             0x0a,
                             0x00,
                             0x00,
                             0xfe,
                             0x8a,
                             0xfd,
                             0xff,
                             0xfe,
                             0xff,
                             0xff};
    Buffer  animReference = {animBytes, sizeof(animBytes), 0};
    equal(&anims,
          &animReference,
          "a script writes each animation's marker, a paused one's bit 7, "
          "and its own end");
    free(anims.data);
    textFile(
        "manyanims.tsv",
        "animation\tcommand\tvalue\tcount\tdestination\tticks\n16\tstop\n");
    RUN("graphics", false, "manyanims.tsv", "manyanims.script");
    textFile("blend.tsv",
             "command\tvalue\tticks\ncontrol\t100\n"
             "level\t5\t3\nlevel\t6\t3\njump\t1\n");
    RUN("graphics", false, "blend.tsv", "blend.script");
    textFile("blend.tsv",
             "command\tvalue\tticks\nlevel\t5\t3\n"
             "level\t6\t3\njump\t1\n");
    RUN("graphics", true, "blend.tsv", "blend.script");
    Buffer  blend          = readFile("blend.script");
    uint8_t blendBytes[]   = {5, 0, 3, 0, 6, 0, 3, 0, 1, 0xfe, 0xff, 0xff};
    Buffer  blendReference = {blendBytes, sizeof(blendBytes), 0};
    equal(&blend,
          &blendReference,
          "a blend's jump counts commands and lands on a pair of halfwords");
    free(blend.data);
    Image icon = {.width = 32, .height = 32, .depth = 4};
    for (unsigned i = 0; i < 48; i++)
        byte(&icon.palette, i * 8 % 256);
    for (unsigned i = 0; i < 32 * 32; i++)
        byte(&icon.pixels, i % 3);
    Buffer iconPng = writeImage(&icon);
    writeFile("icon.png", &iconPng);
    free(iconPng.data);
    freeImage(&icon);
    textFile("icons.tsv", "slot\ticon\talign\n0\ticon\t32\n1\n");
    RUN("graphics", true, "icons.tsv", "icons.icons4");
    Buffer icons = readFile("icons.icons4");
    check(
        icons.len % 32 == 0 && read16(icons.data) == 4
            && read16(icons.data + 2) == 0,
        "an icon is padded to its alignment and the empty slot has no offset");
    free(icons.data);
    textFile("icons.tsv", "slot\ticon\talign\n0\ticon\t20\n");
    RUN("graphics", false, "icons.tsv", "icons.icons4");
    writeFile("glyph.png", &png);
    textFile("glyph.tsv", "glyph\twidth\theight\n65\t12\t10\n");
    RUN("graphics", true, "glyph.png", "glyph.font");
    Buffer glyph = readFile("glyph.font");
    check(glyph.len == 22 && read16(glyph.data) == 12
              && read16(glyph.data + 2) == 0xffff,
          "a glyph is its width and the rows kept from the top of its cell");
    free(glyph.data);
    textFile("glyph.tsv", "glyph\twidth\theight\n65\t6\tf\n");
    RUN("graphics", false, "glyph.png", "glyph.font");
    textFile("long.tsv", "id\n256\n");
    RUN("graphics", false, "long.tsv", "long.table");
    RUN("graphics", false, "tiles.png", "tiles.4bpp", "-mwidth", "0");
    Buffer preserved = readFile("tiles.4bpp");
    equal(&tiles, &preserved, "invalid edits leave the previous output intact");
    free(preserved.data);
    free(plane.data);
    free(redrawn.data);
    free(tiles.data);
    free(png.data);
    freeImage(&image);
}

// Exercise every hardware sprite shape in both bit depths and sheet layouts.
static void tileLayouts(void)
{
    static const size_t shapes[][2] = {
        {8,  8 },
        {16, 16},
        {32, 32},
        {64, 64},
        {16, 8 },
        {32, 8 },
        {32, 16},
        {64, 32},
        {8,  16},
        {8,  32},
        {16, 32},
        {32, 64}
    };

    for (unsigned depth = 4; depth <= 8; depth += 4)
        for (size_t shape = 0; shape < sizeof(shapes) / sizeof(*shapes);
             shape++)
        {
            size_t width = shapes[shape][0], height = shapes[shape][1];
            Image  image = {
                 .width = width * 2, .height = height * 2, .depth = depth};
            for (unsigned i = 0; i < (1u << depth); i++)
            {
                byte(&image.palette, i & 248);
                byte(&image.palette, 0);
                byte(&image.palette, 0);
            }
            for (size_t y = 0; y < image.height; y++)
                for (size_t x = 0; x < image.width; x++)
                    byte(&image.pixels,
                         (x * 3 + y * 5 + x / 8) & ((1u << depth) - 1));
            Buffer png = writeImage(&image);
            writeFile("shape.png", &png);
            char *form   = formatString("%ubpp%zux%zu", depth, width, height);
            char *output = formatString("shape.%s", form);
            RUN("graphics", true, "shape.png", output);
            Buffer encoded  = readFile(output);
            Buffer expected = {0};
            // An explicit nested walk is the reference for the shared row
            // iterator.
            for (size_t my = 0; my < image.height; my += height)
                for (size_t mx = 0; mx < image.width; mx += width)
                    for (size_t ty = 0; ty < height; ty += 8)
                        for (size_t tx = 0; tx < width; tx += 8)
                            for (size_t y = 0; y < 8; y++)
                                for (size_t x  = 0; x < 8;
                                     x        += depth == 4 ? 2 : 1)
                                {
                                    size_t at = (my + ty + y) * image.width + mx
                                              + tx + x;
                                    unsigned pixel = image.pixels.data[at];
                                    if (depth == 4)
                                        pixel |= image.pixels.data[at + 1] << 4;
                                    byte(&expected, pixel);
                                }
            equal(&encoded,
                  &expected,
                  "sprite shape preserves picture, tile, and pixel order");
            RUN("graphics",
                true,
                "shape.png",
                "shape-redrawn.png",
                "--from",
                form,
                "--to",
                form,
                "--wide",
                "2");
            Image redrawn = readImageFile("shape-redrawn.png");
            equal(&image.pixels,
                  &redrawn.pixels,
                  "redraw restores the complete sprite sheet");
            freeImage(&redrawn);
            freeImage(&image);
            free(png.data);
            free(encoded.data);
            free(expected.data);
            free(form);
            free(output);
        }
}

// Sprite animations are named commands; each packs as a command byte and its
// argument, with a jump counted in commands and written as a byte offset.
static void spriteAnimations(void)
{
    const char *columns = "animation\tcommand\tvalue\tticks\n";
    textFile("bank.tsv",
             "sprite\twidth\theight\tscale\tdraw\tadjust_x\t"
             "adjust_y\tbox_x\tbox_y\tcodec\tpictures\tanimations\t"
             "animation_count\n"
             "Walker\t8\t8\t256\t0\t0\t0\t0\t0\t0\t\tWalker\n");
    char *walker = formatString(
        "%s0\tpicture\t3\t6\n0\twait\t\t2\n0\tkind\t17\n0\tjump\t1\n"
        "1\tblank\t\t4\n1\tcommand\t242\t10\n1\tplay\t0\n1\thold\t1\n1\tend\n"
        "2\tpicture\t0\t1\n2\tloop\n",
        columns);
    textFile("walker.tsv", walker);
    free(walker);
    RUN("graphics", true, "bank.tsv", "bank.sprites");
    Buffer      bank      = readFile("bank.sprites");
    const char *scripts[] = {
        "SpriteWalkerAnimation0:\n"
        "\t.byte 0x03, 0x06, 0xf5, 0x02, 0xf0, 0x11, 0xfd, 0x02\n",
        "SpriteWalkerAnimation1:\n"
        "\t.byte 0xff, 0x04, 0xf2, 0x0a, 0xfe, 0x00, 0xf1, 0x01, 0xef, 0x00\n",
        "SpriteWalkerAnimation2:\n\t.byte 0x00, 0x01, 0xfd, 0x00\n"};
    for (size_t i = 0; i < sizeof(scripts) / sizeof(*scripts); i++)
        check(strstr((char *)bank.data, scripts[i]) != NULL,
              "animation commands pack as command and argument bytes");
    free(bank.data);
    const char *rejected[] = {"0\tpicture\t0\t1\n0\tjump\t0\n",
                              "0\tpicture\t0\t1\n0\tjump\t2\n",
                              "0\tpicture\t239\t1\n",
                              "0\tcommand\t253\t0\n",
                              "0\tpicture\t0\n",
                              "0\tplay\n"};
    for (size_t i = 0; i < sizeof(rejected) / sizeof(*rejected); i++)
    {
        char *table = formatString("%s%s", columns, rejected[i]);
        textFile("walker.tsv", table);
        free(table);
        RUN("graphics", false, "bank.tsv", "bank.sprites");
    }
    // The old form, a list of commands in one cell, is refused.
    textFile("walker.tsv", "anim\tpicture 0 1, loop\n");
    RUN("graphics", false, "bank.tsv", "bank.sprites");
}

static void audio(void)
{
    uint8_t wav[48] = "RIFF";
    write32(wav + 4, sizeof(wav) - 8);
    memcpy(wav + 8, "WAVEfmt ", 8);
    write32(wav + 16, 16);
    write16(wav + 20, 1);
    write16(wav + 22, 1);
    write32(wav + 24, 8000);
    write32(wav + 28, 8000);
    write16(wav + 32, 1);
    write16(wav + 34, 8);
    memcpy(wav + 36, "data", 4);
    write32(wav + 40, 4);
    wav[44] = 0;
    wav[45] = 128;
    wav[46] = 255;
    wav[47] = 64;
    save("tone.wav", wav, sizeof(wav));
    RUN("audio", true, "tone.wav", "tone.bin");
    Buffer sample = readFile("tone.bin");
    check(sample.len == 20 && read32(sample.data + 4) == 8192000
              && read32(sample.data + 12) == 3,
          "PCM rate and sample count");
    check(sample.data[16] == 128 && sample.data[17] == 0
              && sample.data[18] == 127 && sample.data[19] == 192,
          "unsigned WAV becomes signed PCM");
    save("tone.wav", wav, sizeof(wav) - 1);
    RUN("audio", false, "tone.wav", "tone.bin");
    Buffer preserved = readFile("tone.bin");
    equal(&sample, &preserved, "truncated WAV preserves the previous output");
    free(sample.data);
    free(preserved.data);
}

static void be32(Buffer *b, uint32_t n)
{
    byte(b, n >> 24);
    byte(b, n >> 16);
    byte(b, n >> 8);
    byte(b, n);
}

static void midiFile(unsigned key)
{
    const char *skeleton  = "smsh-sequence 1\nstream Track\nalign 4 0\n"
                            "header block_count=0 priority=0 reverb=0 "
                            "tone_bank=Voices tracks=Track\n";
    Buffer      conductor = {0}, midi = {0};
    byte(&conductor, 0);
    byte(&conductor, 255);
    byte(&conductor, 1);
    size_t n = strlen(skeleton);
    check(n < 16384, "short MIDI fixture");
    if (n >= 128)
        byte(&conductor, (n >> 7) | 128);
    byte(&conductor, n & 127);
    append(&conductor, skeleton, n);
    uint8_t end[] = {0, 255, 47, 0};
    append(&conductor, end, sizeof(end));
    uint8_t header[] = {'M', 'T', 'h', 'd', 0, 0, 0, 6, 0, 1, 0, 2, 0, 24};
    append(&midi, header, sizeof(header));
    append(&midi, "MTrk", 4);
    be32(&midi, conductor.len);
    append(&midi, conductor.data, conductor.len);
    uint8_t track[] = {0, 0x90, key, 100, 24,  0x80, key, 0,   0,  255,
                       6, 4,    'f', 'i', 'n', 'e',  0,   255, 47, 0};
    append(&midi, "MTrk", 4);
    be32(&midi, sizeof(track));
    append(&midi, track, sizeof(track));
    writeFile("song.mid", &midi);
    free(conductor.data);
    free(midi.data);
}

static void music(void)
{
    midiFile(60);
    RUN("music", true, "song.mid", "song.s");
    Buffer first = readFile("song.s");
    check(strstr((char *)first.data, "0x3c")
              && strstr((char *)first.data, "Voices"),
          "MIDI note and tone-bank relocation");
    check(strstr((char *)first.data, ".global SongSong\n") != NULL,
          "the song's label is its file's name");
    midiFile(61);
    RUN("music", true, "song.mid", "song.s");
    Buffer second = readFile("song.s");
    check(strstr((char *)second.data, "0x3d") != NULL,
          "edited MIDI note reaches the assembly");
    textFile("song.mid", "MThd");
    RUN("music", false, "song.mid", "song.s");
    Buffer preserved = readFile("song.s");
    equal(&second, &preserved, "invalid MIDI preserves the previous output");
    free(first.data);
    free(second.data);
    free(preserved.data);
}

// Check output stability, editable text, equivalent markup, and rejected
// obsolete controls without using any game messages.
static void catalog(void)
{
    const char *header =
        "msgid \"\"\nmsgstr \"\"\n"
        "\"X-Alchemy-Format: 1\\n\"\n\"X-Alchemy-Target: tbs-en\\n\"\n"
        "\"X-Alchemy-Symbol-Count: 256\\n\"\n\n";
    char *po = formatString(
        "%smsgctxt \"MsgGreeting\"\nmsgid \"0\"\nmsgstr \"Hello!\"\n", header);
    textFile("text.po", po);
    free(po);
    RUN("text", true, "text.po", "text.inc");
    RUN("text", true, "text.po", "text.h", "--header", "--as-value");
    Buffer ids = readFile("text.h");
    check(strstr((char *)ids.data, "#define MsgGreeting ((s32)MsgGreeting)")
              != NULL,
          "message names remain linker values");
    const char     *outputs[] = {"text.inc", "text.h"};
    struct stat     before[2];
    struct timespec fixedTime[2] = {
        {1, 0},
        {1, 0}
    };
    for (size_t i = 0; i < 2; i++)
    {
        check(!utimensat(AT_FDCWD, outputs[i], fixedTime, 0),
              "set generated text output timestamps");
        check(!stat(outputs[i], before + i), "stat generated text output");
    }
    RUN("text", true, "text.po", "text.inc");
    RUN("text", true, "text.po", "text.h", "--header", "--as-value");
    for (size_t i = 0; i < 2; i++)
    {
        struct stat after;
        check(!stat(outputs[i], &after),
              "stat unchanged generated text output");
        check(
            before[i].st_dev == after.st_dev && before[i].st_ino == after.st_ino
                && before[i].st_mtime == after.st_mtime,
            "identical text archives and headers retain their inode and mtime");
    }
    Buffer first = readFile("text.inc");
    po           = formatString(
        "%smsgctxt \"MsgGreeting\"\nmsgid \"0\"\nmsgstr \"Goodbye!\"\n",
        header);
    textFile("text.po", po);
    free(po);
    RUN("text", true, "text.po", "text.inc");
    Buffer second = readFile("text.inc");
    check(first.len != second.len || memcmp(first.data, second.data, first.len),
          "edited message changes its archive");
    textFile("text.po", "msgid \"0\"\nmsgstr \"broken\"\n");
    RUN("text", false, "text.po", "text.inc");
    Buffer preserved = readFile("text.inc");
    equal(&second, &preserved, "invalid catalog preserves the previous output");
    free(ids.data);
    free(first.data);
    free(second.data);
    free(preserved.data);
    // PO line wrapping must preserve every native symbol, including embedded
    // ending controls and control arguments that equal an opcode.
    po = formatString(
        "%smsgctxt \"MsgGreeting\"\nmsgid \"0\"\n"
        "msgstr "
        "\"{text_color:5}Hello{line_break}there{text_color:1}"
        "{actor_name:2}{end_wait}{text_color:3}red{text_color:9}blue"
        "{text_color:16}white{end_wait}\"\n\n"
        "msgctxt \"MsgDeparture\"\nmsgid \"1\"\n"
        "msgstr \"Now{page_break}go!{end_now}\"\n\n"
        "msgctxt \"MsgLiteral\"\nmsgid \"2\"\n"
        "msgstr \"Literal{byte:5c}n\"\n\n"
        "#, alchemy-null\nmsgctxt \"message\"\nmsgid \"3\"\nmsgstr \"\"\n",
        header);
    textFile("text.po", po);
    free(po);
    RUN("text", true, "text.po", "text.inc");
    Buffer markup = readFile("text.inc");
    po            = formatString(
        "%smsgctxt \"MsgGreeting\"\nmsgid \"0\"\n"
                   "msgstr \"\"\n\"{text_color:yellow}Hello\\n\"\n"
                   "\"there{text_color:1}{actor_name:2}{end_wait}{text_color:red}red"
                   "{text_color:blue}blue{text_color:white}white{end_wait}\"\n\n"
                   "msgctxt \"MsgDeparture\"\nmsgid \"1\"\n"
                   "msgstr \"Now{page_break}go!{end_now}\"\n\n"
                   "msgctxt \"MsgLiteral\"\nmsgid \"2\"\n"
                   "msgstr \"Literal\\\\n\"\n\n"
                   "#, alchemy-null\nmsgctxt \"message\"\nmsgid \"3\"\nmsgstr \"\"\n",
        header);
    textFile("text.po", po);
    free(po);
    RUN("text", true, "text.po", "text.inc");
    Buffer multiline = readFile("text.inc");
    equal(&markup,
          &multiline,
          "PO newlines and four color names preserve numeric colors, controls "
          "and literal \\n");

    const char *invalidFlags[] = {
        "alchemy-end-wait",
        "alchemy-end-now",
        "alchemy-end-wait, alchemy-end-now",
        "alchemy-null, alchemy-end-wait",
        "alchemy-null, alchemy-end-now",
    };
    for (size_t i = 0; i < sizeof(invalidFlags) / sizeof(*invalidFlags); i++)
    {
        po = formatString("%s#, %s\nmsgctxt \"message\"\nmsgid \"0\"\n"
                          "msgstr \"\"\n",
                          header,
                          invalidFlags[i]);
        textFile("text.po", po);
        free(po);
        RUN("text", false, "text.po", "text.inc");
        Buffer unchanged = readFile("text.inc");
        equal(&multiline,
              &unchanged,
              "obsolete ending flags preserve the previous archive");
        free(unchanged.data);
    }
    const char *invalidColors[] = {"{text_color:magenta}",
                                   "{actor_name:yellow}"};
    for (size_t i = 0; i < sizeof(invalidColors) / sizeof(*invalidColors); i++)
    {
        po = formatString("%smsgctxt \"message\"\nmsgid \"0\"\nmsgstr \"%s\"\n",
                          header,
                          invalidColors[i]);
        textFile("text.po", po);
        free(po);
        RUN("text", false, "text.po", "text.inc");
        Buffer unchanged = readFile("text.inc");
        equal(
            &multiline,
            &unchanged,
            "unknown colors and color names on other commands preserve output");
        free(unchanged.data);
    }
    free(markup.data);
    free(multiline.data);
}

static void buildFiles(void)
{
    textFile("a.c", "#include \"a.h\"\n");
    textFile("start.s", ".include \"text/messages.inc\"\n");
    textFile("a.h", "#include \"b.h\"\n");
    textFile("b.h", "#include \"a.h\"\n#include \"text/messages.inc\"\n");
    RUN("deps",
        true,
        "deps.mk",
        "out",
        "out/obj",
        "-I.",
        "-Gtext/",
        "--",
        "a.c",
        "start.s");
    Buffer deps = readFile("deps.mk");
    check(strstr((char *)deps.data,
                 "out/obj/a.o.stamp: a.h b.h out/text/messages.inc")
              != NULL,
          "include cycles terminate and generated dependencies remain");
    check(strstr((char *)deps.data, "out/obj/start.o: out/text/messages.inc"),
          "assembly includes remain prerequisites of the object itself");
    check(strstr((char *)deps.data, "DEPENDENCIES := a.h b.h\n") != NULL,
          "the scan lists the sources it found, not generated files");
    free(deps.data);
    textFile("cycle.c", "#include \"b.h\"\n");
    textFile("extra.h", "");
    textFile("a.h", "#include \"b.h\"\n#include \"extra.h\"\n");
    RUN("deps",
        true,
        "cycle.mk",
        "out",
        "out/obj",
        "-I.",
        "-Gtext/",
        "--",
        "a.c",
        "cycle.c");
    deps = readFile("cycle.mk");
    check(
        strstr((char *)deps.data,
               "out/obj/cycle.o.stamp: a.h b.h extra.h out/text/messages.inc"),
        "each root sees the complete include cycle, including later headers");
    free(deps.data);
    // Make must rescan a changed source or header before deciding which objects
    // need rebuilding, without looping on generated includes.
    textFile("scan.c", "#include \"scan.h\"\n");
    textFile("scan.h", "#include \"out/generated.h\"\n");
    check(!mkdir("out", 0777), "create generated include directory");
    textFile("out/generated.h", "");
    char *makefile = formatString(
        ".DEFAULT_GOAL := all\ninclude scan.mk\n"
        "scan.mk: %s/ags-deps\n"
        "\t%s/ags-deps $@ out out/obj -I. -- scan.c\n"
        "all: out/obj/scan.o.stamp\n"
        "out/obj/scan.o.stamp: scan.c\n\tmkdir -p out/obj\n\ttouch $@\n",
        tools,
        tools);
    textFile("scan.make", makefile);
    free(makefile);
    char *const makeArgs[]  = {"make", "-f", "scan.make", NULL};
    char *const queryArgs[] = {"make", "-q", "-f", "scan.make", NULL};
    runProgram("make", true, makeArgs);
    runProgram("make", true, queryArgs);
    // Force an older scan time, avoiding sleeps and filesystem clock races.
    const struct timespec oldTimes[2] = {
        {1, 0},
        {1, 0}
    };
    check(!utimensat(AT_FDCWD, "scan.mk", oldTimes, 0), "age dependency graph");
    textFile("scan.h", "#include \"out/generated.h\"\n#include \"added.h\"\n");
    textFile("added.h", "");
    runProgram("make", true, makeArgs);
    deps = readFile("scan.mk");
    check(strstr((char *)deps.data,
                 "out/obj/scan.o.stamp: added.h out/generated.h scan.h"),
          "header edits add transitive object dependencies");
    const char *self = strstr((char *)deps.data, "scan.mk:");
    check(self && strstr(self, " scan.c") && strstr(self, " scan.h")
              && strstr(self, " added.h") && !strstr(self, " out/generated.h"),
          "scanner depends on sources and headers, not generated includes");
    free(deps.data);
    runProgram("make", true, queryArgs);
    check(!utimensat(AT_FDCWD, "scan.mk", oldTimes, 0), "age source scan");
    textFile("scan.c", "#include \"scan.h\"\n#include \"source_added.h\"\n");
    textFile("source_added.h", "");
    runProgram("make", true, makeArgs);
    deps = readFile("scan.mk");
    check(strstr((char *)deps.data,
                 "out/obj/scan.o.stamp: added.h out/generated.h scan.h "
                 "source_added.h"),
          "source edits add new object dependencies");
    check(strstr((char *)deps.data, "\nscan.c:\n") != NULL,
          "root sources get empty stub rules so removals do not break make");
    free(deps.data);
    runProgram("make", true, queryArgs);
}

static void header(void)
{
    uint8_t data[257] = {0};
    data[256]         = 42;
    save("sample.gba", data, sizeof(data));
    RUN("header", true, "sample.gba", "-tEXAMPLE", "-cTEST", "-p", "--silent");
    Buffer rom = readFile("sample.gba");
    check(rom.len == 512 && rom.data[256] == 42 && rom.data[257] == 255,
          "header padding preserves payload");
    unsigned sum = 0x19;
    for (size_t i = 0xa0; i <= 0xbd; i++)
        sum += rom.data[i];
    check(!(sum & 255) && !memcmp(rom.data + 0xa0, "EXAMPLE", 7),
          "header fields and complement");
    RUN("header", false, "sample.gba", "-");
    RUN("header", false, "sample.gba", "-r256");
    free(rom.data);
}

static void overlays(void)
{
    uint8_t data[] = {0, 0xf0, 0, 0xf8, 0xff, 0xf7, 0xff, 0xff};
    save("overlay.bin", data, sizeof(data));
    RUN("overlays", true, "overlay.bin", "overlay.lz");
    uint8_t filtered[] = {0, 0xf0, 1, 0xf8, 0, 0xf0, 2, 0xf8};
    Buffer  input      = {filtered, sizeof(filtered), 0};
    Buffer  expected   = compressLz(&input, &input, "tagged", packer),
           actual      = readFile("overlay.lz");
    equal(&expected,
          &actual,
          "overlay filter handles forward calls and wrapped negative "
          "displacements");
    free(expected.data);
    free(actual.data);
}

static void enums(void)
{
    textFile("ids.h",
             "#ifndef IDS_H\n"
             "enum Id {\n"
             "  /// A comment, enum Fake { NOT_THIS },\n"
             "  ID_FIRST, /* also not { this } */\n"
             "  ID_SECOND = 0x10,\n"
             "  ID_THIRD,\n"
             "  ID_AGAIN = ID_FIRST\n"
             "};\n"
             "enum { ANON = -2u, ANON_NEXT };\n"
             "#define FLAG_A 0x845 ///< a flag\n"
             "#define FLAG_WRAPPED \\\n  0x3f0\n"
             "#define NOT_A_NUMBER ID_FIRST\n"
             "#define NOT_ONE(x) 1\n"
             "#define NOT_ALONE 1 + 2\n"
             "#endif\n");
    RUN("enums", true, "ids.h", "ids.inc");
    Buffer out = readFile("ids.inc");
    check(strstr((char *)out.data,
                 "\t.equiv ID_FIRST, 0\n"
                 "\t.equiv ID_SECOND, 16\n"
                 "\t.equiv ID_THIRD, 17\n"
                 "\t.equiv ID_AGAIN, 0\n"
                 "\t.equiv ANON, -2\n"
                 "\t.equiv ANON_NEXT, -1\n"
                 "\t.equiv FLAG_A, 2117\n"
                 "\t.equiv FLAG_WRAPPED, 1008\n")
              && !strstr((char *)out.data, "NOT_"),
          "enum constants and literal macros take their values in order");
    free(out.data);
    textFile("bad.h", "enum Bad {\n#if X\n  BAD_A,\n#endif\n};\n");
    RUN("enums", false, "bad.h", "bad.inc");
    textFile("bad.h", "enum Bad { BAD_A = 1 << 2 };\n");
    RUN("enums", false, "bad.h", "bad.inc");
}

static void removeTree(const char *path)
{
    DIR *dir = opendir(path);
    if (!dir)
    {
        check(!unlink(path), "remove test file");
        return;
    }
    struct dirent *entry;
    while ((entry = readdir(dir)))
    {
        if (!strcmp(entry->d_name, ".") || !strcmp(entry->d_name, ".."))
            continue;
        char *child = formatString("%s/%s", path, entry->d_name);
        removeTree(child);
        free(child);
    }
    closedir(dir);
    check(!rmdir(path), "remove test directory");
}

// The file standard: a tree that meets it passes, and each fault is named.
static void standard(void)
{
    check(!mkdir("games", 0777) && !mkdir("games/x", 0777),
          "create a game folder");
    textFile("games/x/frame_0.png", "");
    textFile("games/x/frame_1.png", "");
    textFile("games/x/good.tsv", "name\tcount\nsword\t3\nshield\n");
    textFile("games/x/good.pal", "JASC-PAL\n0100\n2\n0 0 0\n248 248 248\n");
    textFile("good.list",
             "games/x/frame_0.png\ngames/x/frame_1.png\n"
             "games/x/good.tsv\ngames/x/good.pal\n");
    RUN("check", true, "good.list");

    // Length is an alarm and never a failure: a long file passes.
    check(!mkdir("tools", 0777) && !mkdir("tools/x", 0777),
          "create a tool folder");
    Buffer code = {0};
    for (int line = 0; line < 1600; line++)
        for (const char *at = "\tmov r0, r1\n"; *at; at++)
            byte(&code, (unsigned char)*at);
    byte(&code, 0);
    textFile("tools/x/code.s", (char *)code.data);
    free(code.data);
    textFile("long.list", "tools/x/code.s\n");
    RUN("check", true, "long.list");

    textFile("games/x/notes.txt", "");
    textFile("games/x/wave_52.png", "");
    textFile("games/x/bad.tsv",
             "name\tcount:u8\tname\nsword\t0x10\n\n# note\n"
             "a, b\t1 2\tc\td\nlast");
    textFile("games/x/bad.pal", "JASC-PAL\n0100\n2\n3 0 0\n");
    textFile("bad.list",
             "games/x/notes.txt\ngames/x/wave_52.png\n"
             "games/x/bad.tsv\ngames/x/bad.pal\n");
    RUN("check", false, "bad.list");
    Buffer log = readFile("command.log");
    byte(&log, 0);
    static const char *const faults[] = {
        "notes.txt: .txt is not a kind of source file",
        "wave_52.png: a numbered name that is not one of a series",
        "bad.tsv: does not end with a newline",
        "column name \"count:u8\" is not a plain word",
        "column name \"name\" is given twice",
        "line 2, count:u8: a hexadecimal number",
        "line 3 is blank",
        "line 4 is a comment",
        "line 5, name: a list in one cell",
        "line 5, count:u8: a list in one cell",
        "line 5 is longer than the first line",
        "bad.pal: line 4 has a channel that is not a multiple of eight",
        "bad.pal: lists 1 colours instead of 2",
    };
    for (size_t i = 0; i < sizeof(faults) / sizeof(*faults); i++)
        check(strstr((char *)log.data, faults[i]) != NULL, faults[i]);
    free(log.data);

    // File-scope data has the same type across translation units. Ignore
    // unrelated games, comments, locals and symbols defined by the linker.
    makeParents("games/y/data.c");
    textFile("objects.list",
             "games/x/data.c\n"
             "games/y/data.c\n"
             "games/x/tables.h\n");
    textFile("games/x/data.c",
             "const Uint8 Rows[4][8] = {0};\n"
             "ROM_TABLE_IN_RODATA Sint8 Icons[2] = {1, 2};\n"
             "const FIXED Zoom[] = {1};\n"
             "Uint16 Flag;\n"
             "/*\nUint8 Rows[4];\n*/\n"
             "void draw(void) {\n    Uint8 Rows[4];\n}\n");
    textFile("games/y/data.c", "Sint16 Rows;\nconst Uint8 Foreign[] = {0};\n");
    textFile("games/x/tables.h",
             "extern const Uint8 Rows[][8];\n"
             "extern ROM_TABLE Sint8 Icons[];\n"
             "extern const Sint32 Zoom[];\n"
             "extern Uint16 Flag;\n"
             "extern Uint8 Foreign;\n"
             "extern Uint8 LinkerSymbol;\n");
    RUN("check", true, "objects.list");
    textFile("games/x/tables.h",
             "extern Uint8 Rows[][8];\n"
             "extern const Uint8 Rows[4][9];\n"
             "extern const Uint8 Rows[];\n"
             "extern ROM_TABLE Uint8 Icons[];\n"
             "extern Uint16 Flag[];\n");
    RUN("check", false, "objects.list");
    Buffer objects = readFile("command.log");
    for (int line = 1; line <= 5; line++)
    {
        char *diagnostic = formatString("tables.h:%d:", line);
        check(strstr((char *)objects.data, diagnostic) != NULL, diagnostic);
        free(diagnostic);
    }
    free(objects.data);

    // Module stubs and overlay imports: unique exports and valid targets.
    makeParents("games/x/src/system/overlay/imports.inc");
    textFile("games/x/src/system/stubs.s",
             "\texport_stub slSynch\n\texport_stub slRandom\n");
    textFile("games/x/src/system/overlay/imports.inc",
             "\tstub __divsi3, slIWRAMSignedDivide\n"
             "\tstub slSynch\n"
             "\tstub slImportRandom, slRandomStub\n");
    textFile("stubs_good.list",
             "games/x/src/system/stubs.s\n"
             "games/x/src/system/overlay/imports.inc\n");
    RUN("check", true, "stubs_good.list");

    textFile("games/x/src/system/stubs.s",
             "\texport_stub slSynch\n\texport_stub slSynch\n");
    textFile("games/x/src/system/overlay/imports.inc",
             "\tstub slSynch\n\tstub slSynch\n\tstub slBad\n");
    RUN("check", false, "stubs_good.list");
    Buffer stubLog = readFile("command.log");
    byte(&stubLog, 0);
    static const char *const stubFaults[] = {
        "stubs.s: line 2: duplicate export_stub slSynch",
        "imports.inc: line 2: duplicate import stub slSynch",
        "imports.inc: line 3: import slBad targets unknown stub slBadStub",
    };
    for (size_t i = 0; i < sizeof(stubFaults) / sizeof(*stubFaults); i++)
        check(strstr((char *)stubLog.data, stubFaults[i]) != NULL,
              stubFaults[i]);
    free(stubLog.data);

    // Actor-script arrays must end with a terminator unless annotated
    // with // FALLTHROUGH:.
    textFile("games/x/scripts_good.c",
             "Sint32 S1[] = {\n    SC_WAIT(1),\n    SC_END,\n};\n"
             "Sint32 S2[] = {\n    SC_WAIT(1),\n    SC_LOOP(SC_FOREVER, "
             "SC_TOP),\n};\n"
             "Sint32 S3[] = {\n    SC_CALL(fn),\n};\n"
             "Sint32 S4[] = {\n    SC_END,\n    0x12345678,\n};\n"
             "// FALLTHROUGH: runs on into S1.\n"
             "Sint32 S5[] = {\n    SC_SET(SW_COLLISION, 0),\n};\n");
    textFile("scripts_good.list", "games/x/scripts_good.c\n");
    RUN("check", true, "scripts_good.list");

    textFile(
        "games/x/scripts_bad.c",
        "Sint32 BadLoop[] = {\n    SC_WAIT(1),\n    SC_LOOP(16, SC_TOP),\n};\n"
        "Sint32 BadSet[] = {\n    SC_SET(SW_COLLISION, 0),\n};\n");
    textFile("scripts_bad.list", "games/x/scripts_bad.c\n");
    RUN("check", false, "scripts_bad.list");
    Buffer scriptLog = readFile("command.log");
    byte(&scriptLog, 0);
    check(strstr((char *)scriptLog.data,
                 "scripts_bad.c: line 1: actor script does not end with a "
                 "terminator")
              != NULL,
          "finite loop actor script flagged");
    check(strstr((char *)scriptLog.data,
                 "scripts_bad.c: line 5: actor script does not end with a "
                 "terminator")
              != NULL,
          "unterminated actor script flagged");
    free(scriptLog.data);
}

static void listsAndMaps(void)
{
    // ags-list: name, file, and list modes.
    makeParents("lm/games/tbs/src/demo/a.list.tsv");
    textFile("lm/games/tbs/src/demo/a.list.tsv",
             "name\tfile\tsection\talign\tleft\tpad\tedition\tfill\n"
             "DemoA\tfoo.lz\t\t4\t2f\t4\t\t\n"
             "DemoB\tbar.lz\ta\t\t\t4\ten\tff\n");
    RUN("list",
        true,
        "lm/games/tbs/src/demo/a.list.tsv",
        "lm/games/tbs/src/demo/a.list.s");
    Buffer listA = readFile("lm/games/tbs/src/demo/a.list.s");
    check(strstr((char *)listA.data, "\t.section .rodata\n") != NULL
              && strstr((char *)listA.data, "\t.global DemoA\nDemoA:\n") != NULL
              && strstr((char *)listA.data, "\t.byte 0x2f\n") != NULL
              && strstr((char *)listA.data, "\t.section .rodata.a\n") != NULL
              && strstr((char *)listA.data, "\t.ifdef TBS_EDITION_EN\n") != NULL
              && strstr((char *)listA.data, "\t.balign 4, 0xff\n") != NULL,
          "ags-list name mode emits sections, alignment, leftovers, and "
          "editions");
    free(listA.data);
    textFile("lm/games/tbs/src/demo/b.list.tsv",
             "file\tname\tja\ten\tde\tes\tfr\tit\n"
             "a/b.lz\tItemOne\taa\t\t\t\t\t\n");
    RUN("list",
        true,
        "lm/games/tbs/src/demo/b.list.tsv",
        "lm/games/tbs/src/demo/b.list.s");
    Buffer listB = readFile("lm/games/tbs/src/demo/b.list.s");
    check(strstr((char *)listB.data,
                 "\t.ifdef TBS_EDITION_JA\n\t.byte 0xaa\n\t.endif\n")
              != NULL,
          "ags-list file mode emits per-edition leftovers");
    free(listB.data);
    textFile("lm/games/tbs/src/demo/shared_icon.png", "");
    textFile("lm/games/tbs/src/demo/shared_icon_ja.png", "");
    textFile("lm/games/tbs/src/demo/unique_icon.png", "");
    textFile("lm/games/tbs/src/demo/c.list.tsv",
             "list\t4bpp.lz\n"
             "ListA\tshared_icon\n"
             "ListB\tshared_icon\n"
             "ListB\tunique_icon\n");
    RUN("list",
        true,
        "lm/games/tbs/src/demo/c.list.tsv",
        "lm/games/tbs/src/demo/c.list.s");
    Buffer      listC       = readFile("lm/games/tbs/src/demo/c.list.s");
    const char *firstShared = strstr((char *)listC.data, ".LSharedIcon:\n");
    check(
        strstr((char *)listC.data, "ListA:\n\t.4byte .LSharedIcon\n") != NULL
            && strstr((char *)listC.data,
                      "ListB:\n\t.4byte .LSharedIcon\n\t.4byte .LUniqueIcon\n")
                   != NULL
            && firstShared != NULL
            && strstr(firstShared + 1, ".LSharedIcon:\n") == NULL
            && strstr((char *)listC.data,
                      "\t.ifdef TBS_EDITION_JA\n\t.incbin "
                      "\"lm/games/tbs/src/demo/shared_icon_ja.4bpp.lz\"\n")
                   != NULL
            && strstr((char *)listC.data,
                      ".LUniqueIcon:\n\t.incbin "
                      "\"lm/games/tbs/src/demo/unique_icon.4bpp.lz\"\n")
                   != NULL,
        "ags-list list mode deduplicates labels and emits per-edition "
        "overrides");
    free(listC.data);
    textFile("lm/games/tbs/src/demo/bad_form.list.tsv", "list\t\tfoo\nx\ty\n");
    RUN("list",
        false,
        "lm/games/tbs/src/demo/bad_form.list.tsv",
        "lm/games/tbs/src/demo/bad_form.list.s");
    textFile("lm/games/tbs/src/demo/bad.list.tsv", "unknown\tcol\nx\ty\n");
    RUN("list",
        false,
        "lm/games/tbs/src/demo/bad.list.tsv",
        "lm/games/tbs/src/demo/bad.list.s");
    // ags-list: scenes, map resources, and world map places tables.
    makeParents("lm/games/tla/src/demo/scenes.tsv");
    textFile("lm/games/tla/src/demo/scenes.tsv",
             "name\toverlay\tarea\tkind\tmap\tattributes\n"
             "Daila\tDaila\tAREA_DAILA\tSCENE_TYPE_TOWN\tDaila\t1\n");
    RUN("list",
        true,
        "lm/games/tla/src/demo/scenes.tsv",
        "lm/games/tla/src/demo/scenes.s");
    Buffer listScenes = readFile("lm/games/tla/src/demo/scenes.s");
    check(
        strstr((char *)listScenes.data,
               "\tscene Daila, Daila, AREA_DAILA, SCENE_TYPE_TOWN, Daila, 1\n")
                != NULL
            && strstr((char *)listScenes.data, ".equiv SceneId\\name") != NULL,
        "ags-list scenes mode emits ScenesWork and scene macro rows");
    free(listScenes.data);
    textFile("lm/games/tbs/src/demo/resources.tsv",
             "name\tlayout\tpalette\ttiles_a\ttiles_b\ttiles_c"
             "\tanimation_tiles\n"
             "Vale\tFieldVale\tTilesetValePalette\tTilesetValeTilesA"
             "\tTilesetValeTilesB\tTilesetValeTilesC\tTilesetValeTilesD\n");
    RUN("list",
        true,
        "lm/games/tbs/src/demo/resources.tsv",
        "lm/games/tbs/src/demo/resources.s");
    Buffer listRes = readFile("lm/games/tbs/src/demo/resources.s");
    check(
        strstr((char *)listRes.data, "MapsWork:\n\tmap Vale, FieldVale, ")
                != NULL
            && strstr((char *)listRes.data, "MapsTail:\n\t.4byte 0, 3, 7, 9\n")
                   != NULL,
        "ags-list map resources mode emits MapsWork and MapsTail");
    free(listRes.data);
    textFile("lm/games/tla/src/demo/places.tsv",
             "number\tmarker\tmap_marker\tsprite\tx\tz\tfacing\tshown_flag"
             "\tvisit\tvisit_entrance\tto\tto_entrance\tedition\n"
             "62\t1\t1\tSPRITE_UNSEEN_MARKER\t8893\t3020\tFACING_SOUTH\t-1"
             "\tProx\t-1\tProx\t-1\tja\n"
             "62\t1\t1\tSPRITE_UNSEEN_MARKER\t9120\t3180\tFACING_SOUTH\t-1"
             "\tProx\t-1\tProx\t-1\t!ja\n");
    RUN("list",
        true,
        "lm/games/tla/src/demo/places.tsv",
        "lm/games/tla/src/demo/places.s");
    Buffer listPlaces = readFile("lm/games/tla/src/demo/places.s");
    check(strstr((char *)listPlaces.data, "\t.ifdef TLA_EDITION_JA\n") != NULL
              && strstr((char *)listPlaces.data, "\t.ifndef TLA_EDITION_JA\n")
                     != NULL
              && strstr((char *)listPlaces.data, "\t.fill 20\n") != NULL,
          "ags-list world map places mode emits edition guards and terminator");
    free(listPlaces.data);
    // ags-maps: map header, layers, contents, spots, and tilesets.
    makeParents("lm/games/tla/src/map/snow_cave/header.tsv");
    makeParents("lm/games/tla/src/graphics/tileset/cave_set/packed.tsv");
    textFile("lm/games/tla/src/map/maps.tsv", "folder\tname\nsnow_cave\t\n");
    textFile("lm/games/tla/src/map/snow_cave/header.tsv",
             "a\tb\tc\td\te\tf\tg\th\ti\tj\tk\tl\tedition\n"
             "1\t2\t3\t4\t5\t6\t7\t8\t9\t10\t11\t12\t\n");
    textFile("lm/games/tla/src/map/snow_cave/layers.tsv",
             "a\tb\tc\td\te\tf\tg\th\tedition\n"
             "1\t2\t3\t4\t5\t6\t7\t8\t\n");
    textFile("lm/games/tla/src/map/snow_cave/contents.tsv",
             "block\tfile\tpad\tedition\n"
             "none\t\t\t\n"
             "grid\tmap.grid.lz\t4\t\n"
             "spots\t\t\t\n");
    textFile("lm/games/tla/src/map/snow_cave/spots.tsv",
             "x\ty\tsubject\tedition\n3\t4\t5\t\n");
    textFile("lm/games/tla/src/map/snow_cave/tilesets.tsv",
             "set\tpart\ncave_set\t\n");
    textFile("lm/games/tla/src/graphics/tileset/cave_set/packed.tsv",
             "part\tfile\tleft\tpad\tfill\tedition\n"
             "tiles_a\ttiles_a.lz\t12\t4\t\t\n");
    RUN("maps", true, "lm/games/tla/src/map", "lm/games/tla/src/map/maps.s");
    Buffer maps = readFile("lm/games/tla/src/map/maps.s");
    check(
        strstr((char *)maps.data, "\t.global FieldSnowCave\nFieldSnowCave:\n")
                != NULL
            && strstr((char *)maps.data, "\t.4byte 0\n") != NULL
            && strstr((char *)maps.data,
                      "\t.4byte .LFieldSnowCave_grid - FieldSnowCave\n")
                   != NULL
            && strstr((char *)maps.data,
                      "\t.byte 3, 4, 5\n\t.byte 0xff, 0xff, 0xff\n")
                   != NULL
            && strstr((char *)maps.data,
                      "\t.global TilesetCaveSetTilesA\nTilesetCaveSetTilesA:\n")
                   != NULL,
        "ags-maps emits field headers, blocks, spots, and tilesets");
    free(maps.data);
}

int main(int argc, char **argv)
{
    check(argc == 2, "test runner needs the tools directory");
    tools = realpath(argv[1], NULL);
    check(tools != NULL, "find tools directory");
    char scratch[] = "/tmp/alchemy-tools-XXXXXX";
    check(mkdtemp(scratch) != NULL && !chdir(scratch), "create test directory");
    const char *names[] = {"graphics",
                           "audio",
                           "music",
                           "text",
                           "deps",
                           "header",
                           "overlays",
                           "enums",
                           "list",
                           "maps",
                           "check"};
    for (size_t i = 0; i < sizeof(names) / sizeof(*names); i++)
        RUN(names[i], true, "--help");
    compression();
    assembly();
    graphics();
    tileLayouts();
    spriteAnimations();
    audio();
    music();
    catalog();
    buildFiles();
    header();
    overlays();
    enums();
    listsAndMaps();
    standard();
    check(!chdir("/"), "leave test directory");
    removeTree(scratch);
    free(tools);
    puts("C tools: all tests passed");
    return 0;
}
