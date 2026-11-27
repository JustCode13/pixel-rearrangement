#ifndef SORT_H
#define SORT_H

#include "color.h"

#include <stdlib.h>

typedef struct SortEntry {
    int index;
    SortKey *key;
} SortEntry;

SortEntry *sort_build_entries(const Image *image);
void sort_entries(SortEntry *entries, size_t entries_count);

#endif
