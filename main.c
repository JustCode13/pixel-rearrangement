#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "include/animate.h"
#include "include/color.h"

typedef enum { MODE_IMAGE, MODE_VIDEO } Mode;

typedef struct {
    const char *src_path;
    const char *tgt_path;
    const char *out;
    int size;
    int frames;
    EaseType ease;
    Mode mode;
} Args;

void print_usage(const char *prog) {
    fprintf(
        stderr,
        "usage: %s <src> <tgt> [--mode image|video] [--size N] [--frames N]\n"
        "          [--ease linear|cubic] [--out path]\n"
        "  image mode: --out is a .png file   (default output/result.png)\n"
        "  video mode: --out is a directory   (default output/frames)\n",
        prog);
}

static void make_dirs(const char *path) {
    char tmp[512];

    snprintf(tmp, sizeof(tmp), "%s", path);

    for (char *p = tmp + 1; *p; p++) {
        if (*p == '/') {
            *p = '\0';
            mkdir(tmp, 0755);
            *p = '/';
        }
    }

    mkdir(tmp, 0755);
}

static int parse_args(int argc, char **argv, Args *a) {
    if (argc < 3)
        return 0;

    a->src_path = argv[1];
    a->tgt_path = argv[2];
    a->out = NULL;
    a->size = 1080;
    a->frames = 500;
    a->ease = EASE_IN_OUT_CUBIC;
    a->mode = MODE_IMAGE;

    for (int i = 3; i < argc; i++) {
        if (i + 1 >= argc)
            return 0;

        const char *k = argv[i];
        const char *v = argv[++i];

        if (!strcmp(k, "--size")) // we are check if k is equal to --size, if it
                                  // is we store the value in integer
            a->size = atoi(v);

        else if (!strcmp(k, "--frames"))
            a->frames = atoi(v);

        else if (!strcmp(k, "--out"))
            a->out = v;

        else if (!strcmp(k, "--ease")) {
            if (!strcmp(v, "linear"))
                a->ease = EASE_LINEAR;
            else if (!strcmp(v, "cubic"))
                a->ease = EASE_IN_OUT_CUBIC;
            else
                return 0;
        }

        else if (!strcmp(k, "--mode")) {
            if (!strcmp(v, "video"))
                a->mode = MODE_VIDEO;
            else if (!strcmp(v, "image"))
                a->mode = MODE_IMAGE;
            else
                return 0;
        }

        else
            return 0;
    }

    if (a->size < 1 || a->frames < 2)
        return 0;

    if (!a->out) { // we are check if its NULL, if it is store our default
                   // values.
        a->out =
            (a->mode == MODE_VIDEO) ? "output/frames" : "output/result.png";
    }

    return 1;
}

int main(int argc, char **argv) {
    Args a;

    if (!parse_args(argc, argv, &a)) {
        print_usage(argv[0]);
        return 1;
    }

    Image *src_raw = image_load(a.src_path);
    Image *tgt_raw = image_load(a.tgt_path);

    if (!src_raw || !tgt_raw) {
        fprintf(stderr, "Error: cannot load images. \n");
        image_free(src_raw);
        image_free(tgt_raw);

        return 1;
    }

    Image *src = image_resize(src_raw, a.size, a.size);
    Image *tgt = image_resize(tgt_raw, a.size, a.size);

    if (!src || !tgt) {
        fprintf(stderr, "Error: cannot load images. \n");
        image_free(src_raw);
        image_free(tgt_raw);

        return 1;
    }

    Mapping *m = mapping_create(src, tgt);

    if (!m || !mapping_validate(m)) {
        fprintf(stderr, "Error: invalid pixel mapping. \n");
        mapping_free(m);
        image_free(src);
        image_free(tgt);

        return 1;
    }

    int ok;

    if (a.mode == MODE_VIDEO) {
        make_dirs(a.out);

        AnimConfig cfg = {a.frames, a.ease, a.out};

        ok = animate_run(src, m, &cfg);
    } else {
        char dir[512];

        snprintf(dir, sizeof(dir), "%s", a.out);

        char *slash = strchr(dir, '/');

        if (slash) {
            *slash = '\0';
            make_dirs(dir);
        }

        ok = animate_save_final(src, m, a.out);
    }

    if (ok) {
        printf("Done: %s\n", a.out);
    } else {
        fprintf(stderr, "Error: failed writing to %s", a.out);
    }

    mapping_free(m);
    image_free(src);
    image_free(tgt);

    return ok ? 0 : 1;
}
