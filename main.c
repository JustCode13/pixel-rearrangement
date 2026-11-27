#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "include/animate.h"
#include "include/color.h"

typedef struct Args {
    const char *src_path;
    const char *tgt_path;
    int size;
    int frames;
    EaseType ease;
    const char *out_dir;
} Args;

void print_usage(const char *prog) {
    printf("USAGE: src_img tgt_img --size N --frames N --ease linear|cubit "
           "--out dir");

    return;
}

static int parse_args(int argc, char **argv, Args *out) {
    // 1. Initialize defaults
    out->size = 256;
    out->frames = 60;
    out->ease = EASE_LINEAR;
    out->out_dir = "output/frames";

    // 2. Validate argument count
    if (argc != 11 || out == NULL) {
        return 0;
    }

    // 3. Read image paths
    out->src_path = argv[1];
    out->tgt_path = argv[2];

    // 4. Validate and parse --size
    if (strcmp(argv[3], "--size") != 0) {
        return 0;
    }

    char *end;
    errno = 0;
    long size = strtol(argv[4], &end, 10);

    if (errno != 0 || *end != '\0' || size <= 0 || size > INT_MAX) {
        return 0;
    }

    out->size = (int)size;

    // 5. Validate and parse --frames
    if (strcmp(argv[5], "--frames") != 0) {
        return 0;
    }

    errno = 0;
    long frames = strtol(argv[6], &end, 10);

    if (errno != 0 || *end != '\0' || frames < 2 || frames > INT_MAX) {
        return 0;
    }

    out->frames = (int)frames;

    // 6. Validate and parse --ease
    if (strcmp(argv[7], "--ease") != 0) {
        return 0;
    }

    if (strcmp(argv[8], "linear") == 0) {
        out->ease = EASE_LINEAR;
    } else if (strcmp(argv[8], "cubic") == 0) {
        out->ease = EASE_IN_OUT_CUBIC;
    } else {
        return 0;
    }

    // 7. Validate and read --out
    if (strcmp(argv[9], "--out") != 0 || argv[10][0] == '\0') {
        return 0;
    }

    out->out_dir = argv[10];

    return 1;
}

int main(void) {
    Color colors1[] = {
        {0, 0, 0}, {255, 255, 255}, {255, 0, 0}, {0, 255, 0}, {128, 128, 128}};

    SortKey *key1 = color_make_key(&colors1[0]);
    SortKey *key2 = color_make_key(&colors1[1]);

    int result = color_key_compare(key1, key2);

    if (result < 0) {
        printf("key1 comes before key2\n");
    } else if (result > 0) {
        printf("key2 comes before key1\n");
    } else {
        printf("They are equal\n");
    }

    return 0;
}
