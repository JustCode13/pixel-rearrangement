#include <stdio.h>
#include <stdlib.h>

#include "../include/color.h"
#include "../include/image.h"
#include "../include/sort.h"

static int entry_compare(const void *a, const void *b) {
    SortKey const *key1 = (SortKey *)a;
    SortKey const *key2 = (SortKey *)b;

    int result = color_key_compare(key1, key2);

    return result;
}

SortEntry *sort_build_entries(const Image *image) {
    if (image == NULL) {
        return NULL;
    }

    unsigned int total_pixels_size = image->width * image->height;

    SortEntry *entries = malloc(sizeof(SortEntry) * total_pixels_size);

    if (entries == NULL) {
        return NULL;
    }

    for (unsigned int i = 0; i < total_pixels_size; i++) {
        entries[i].index = i;

        Color *color = color_from_image(image, i);
        SortKey *key = color_make_key(color);

        entries[i].key = key;
    }

    return entries;
}

void sort_entries(SortEntry *entries, size_t entries_count) {
    qsort(entries, entries_count, sizeof(SortEntry), entry_compare);
}
