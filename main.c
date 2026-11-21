#include <stdio.h>

#include "include/image.h"

int main(int argc, char *argv[]) {

    if (argc < 1) {
        return -1;
    }

    Image image_ptr;

    if (image_create(&image_ptr, 1920, 1080) != 0) {
        return -1;
    }

    if (image_save(argv[1], &image_ptr) != 0) {
        return -1;
    }

    image_free(&image_ptr);

    return 0;
}
