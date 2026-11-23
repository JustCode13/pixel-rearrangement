#include <stdio.h>

#include "../include/sort.h"

void sort_build_entries(Image *image, SortEntry *entries) {
    unsigned int total_pixels_size = image->width * image->height;

    for (unsigned int i = 0; i < total_pixels_size; i++) {
        entries[i].index = i;

        Color *color = color_from_image(image, i);
        SortKey *key = color_make_key(color);

        entries[i].key = key;
    }
}
