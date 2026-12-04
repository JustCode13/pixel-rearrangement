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

    if (argc < 3) {
        return 0;
    }
    // 1. Initialize defaults
    a->src_path = argv[1];
    a->tgt_path = argv[2];
    a->out = NULL;
    a->size = 1080;
    a->frames = 500;
    a->ease = EASE_IN_OUT_CUBIC;
    a->mode = MODE_IMAGE;

    for (int i = 3; i < argc; i++) {
        if (i + 1 >= argc) {
            return 0;
        }

        const char *k = argv[i];
        const char *v = argv[i + 1];

        if (!strcmp(k, "--size")) {
            a->size = atoi(v);
        } else if (!strcmp(k, "--frames")) {
            a->frames = atoi(v);
        } else if (!strcmp(k, "--out")) {
            a->out = v;
        } else if (!strcmp(k, "--ease")) {
            if (!strcmp(v, "linear")) {
                a->ease = EASE_LINEAR;
            } else if (!strcmp(v, "cubic")) {
                a->ease = EASE_IN_OUT_CUBIC;
            } else {
                return 0;
            }
        } else if (!strcmp(k, "--mode")) {
            if (!strcmp(v, "video")) {
                a->mode = MODE_VIDEO;
            } else {
                a->mode = MODE_IMAGE;
            }
        } else {
            return 0;
        }
    }

    return 1;
}

int main(int argc, char **argv) {
    Args args = {0};

    Image *src_original = NULL;
    Image *tgt_original = NULL;

    Image *src = NULL;
    Image *tgt = NULL;

    Mapping *mapping = NULL;

    int status = EXIT_FAILURE;

    // 1. Parse command-line arguments
    if (!parse_args(argc, argv, &args)) {
        print_usage(argv[0]);
        goto cleanup;
    }

    // 2. Load source image
    src_original = image_load(args.src_path);

    if (src_original == NULL) {
        fprintf(stderr, "Error: Failed to load source image.\n");
        goto cleanup;
    }

    // 3. Load target image
    tgt_original = image_load(args.tgt_path);

    if (tgt_original == NULL) {
        fprintf(stderr, "Error: Failed to load target image.\n");
        goto cleanup;
    }

    // 4. Resize source image
    src = image_resize(src_original, args.size, args.size);

    if (src == NULL) {
        fprintf(stderr, "Error: Failed to resize source image.\n");
        goto cleanup;
    }

    // 5. Resize target image
    tgt = image_resize(tgt_original, args.size, args.size);

    if (tgt == NULL) {
        fprintf(stderr, "Error: Failed to resize target image.\n");
        goto cleanup;
    }

    // 6. Create pixel mapping
    mapping = mapping_create(src, tgt);

    if (mapping == NULL) {
        fprintf(stderr, "Error: Failed to create pixel mapping.\n");
        goto cleanup;
    }

    // 7. Validate mapping
    if (!mapping_validate(mapping)) {
        fprintf(stderr, "Error: Invalid pixel mapping.\n");
        goto cleanup;
    }

    // 8. Configure animation
    AnimConfig config = {
        .frames = args.frames, .ease = args.ease, .out_dir = args.out_dir};

    // 9. Generate animation frames
    if (!animate_run(src, mapping, &config)) {
        fprintf(stderr, "Error: Failed to generate animation.\n");
        goto cleanup;
    }

    status = EXIT_SUCCESS;

cleanup:

    // 10. Release allocated resources
    image_free(src_original);
    image_free(tgt_original);

    image_free(src);
    image_free(tgt);

    mapping_free(mapping);

    return status;
}
