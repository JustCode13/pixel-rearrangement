#include <stdio.h>
#include <stdlib.h>

#include "../include/color.h"
#include "../include/image.h"
#include "../include/sort.h"

static int entry_compare(const void *pa, const void *pb) {
    SortEntry const *a = (const SortEntry *)pa;
    SortEntry const *b = (const SortEntry *)pb;

    int c = color_key_compare(a->key, b->key);

    if (c != 0) {
        return c;
    }

    if (a->index < b->index) {
        return -1;
    }

    if (a->index > b->index) {
        return 1;
    }

    return 0;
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
