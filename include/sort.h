#ifndef SORT_H
#define SORT_H

#include "color.h"

typedef struct SortEntry {
    int index;
    SortKey *key;
} SortEntry;

SortEntry *sort_build_entries(const Image *image);

#endif
