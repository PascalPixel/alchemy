// ags-graphics.c
//
// Select an image conversion or resource recipe from command-line options.
// Ordinary resource forms and codecs come from the output suffix. Redrawing and
// explicit LZ conversion have separate options and validation.
#include "graphics.h"

// Options are pairs validated by main. Keep first-occurrence lookup so a
// repeated option has the same interpretation in every conversion path.
static const char *option(int argc, char **argv, const char *name)
{
    for (int i = 3; i < argc; i++)
        if (!strcmp(argv[i], name))
        {
            if (i + 1 == argc)
                fail("%s needs a value", name);
            return argv[i + 1];
        }
    return NULL;
}

// A recipe reads more than its INPUT: a part list its parts, a sprite bank its
// sprites. OUTPUT.d names them for make, as a compiler's -MMD -MP would, and is
// removed when nothing else was read.
static void writeDependencies(const char *input, const char *output)
{
    const Strings *read  = filesRead();
    char          *path  = formatString("%s.d", output);
    Buffer         rules = {0};
    bool           other = false;
    print(&rules, "%s:", output);
    for (size_t i = 0; i < read->len; i++)
        if (strcmp(read->items[i], input))
        {
            print(&rules, " %s", read->items[i]);
            other = true;
        }
    byte(&rules, '\n');
    for (size_t i = 0; i < read->len; i++)
        if (strcmp(read->items[i], input))
            print(&rules, "%s:\n", read->items[i]);
    if (other)
        writeFile(path, &rules);
    else if (exists(path))
        remove(path);
    free(rules.data);
    free(path);
}

int main(int argc, char **argv)
{
    const char *usage =
        "usage: ags-graphics INPUT OUTPUT [-mwidth N -mheight N]\n"
        "       ags-graphics INPUT OUTPUT.png --from FORM --to FORM "
        "[--wide N] [--palette PNG|PAL]";
    startTool(argc, argv, usage);
    if (argc < 3)
        fail("%s", usage);
    trackReads(true);
    const char *input = argv[1], *output = argv[2];
    Buffer      out       = {0};
    const char *allowed[] = {
        "-mwidth", "-mheight", "--from", "--to", "--wide", "--palette"};
    for (int i = 3; i < argc; i += 2)
    {
        bool valid = false;
        for (size_t j = 0; j < sizeof allowed / sizeof *allowed; j++)
            valid |= !strcmp(argv[i], allowed[j]);
        if (!valid || i + 1 == argc)
            fail("unknown or incomplete option: %s", argv[i]);
    }
    if (!strcmp(extension(output), "png"))
    {
        const char *wide  = option(argc, argv, "--wide");
        size_t      width = wide ? number(wide, 10, SIZE_MAX) : SIZE_MAX;
        out               = redraw(input,
                                   option(argc, argv, "--from"),
                                   option(argc, argv, "--to"),
                                   width,
                                   option(argc, argv, "--palette"));
    }
    else if (!strcmp(extension(input), "png")
             && (!strcmp(extension(output), "4bpp")
                 || !strcmp(extension(output), "8bpp")))
    {
        const char *w = option(argc, argv, "-mwidth"),
                   *h = option(argc, argv, "-mheight");
        size_t mw     = w ? number(w, 10, SIZE_MAX / 8) : 1,
               mh     = h ? number(h, 10, SIZE_MAX / 8) : 1;
        Image  image  = readImageFile(input);
        out = tiles(&image, extension(output)[0] - '0', mw * 8, mh * 8);
        freeImage(&image);
    }
    else
    {
        Strings parts = split(baseName(output), '.');
        if ((parts.len != 2 && parts.len != 3) || !*parts.items[0])
            fail("output must name STEM.FORM[.CODEC]");
        if (parts.len == 2 && !strncmp(parts.items[1], "sprite", 6))
            out = spriteSource(
                input, parts.items[0], !strcmp(parts.items[1], "spriteblocks"));
        else
            out = buildResource(input,
                                parts.items[1],
                                parts.len == 3 ? parts.items[2] : NULL,
                                0);
        freeStrings(&parts);
    }
    writeFile(output, &out);
    if (strcmp(extension(output), "png"))
        writeDependencies(input, output);
    free(out.data);
    return 0;
}
