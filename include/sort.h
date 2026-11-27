#ifndef SORT_H
#define SORT_H

#include "color.h"

typedef struct SortEntry {
    int index;
    SortKey *key;
} SortEntry;

void sort_build_entries(Image *image, SortEntry *entries);

#endif
