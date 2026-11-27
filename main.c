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
