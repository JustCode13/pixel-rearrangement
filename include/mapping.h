#ifndef MAPPING_H
#define MAPPING_H

typedef struct Mapping {
    int count;
    int *dest;
} Mapping;

#include "../include/color.h"
#include "../include/image.h"
#include "../include/sort.h"

Mapping *mapping_create(const Image *src, const Image *tgt);
void mapping_free(Mapping *mapping);
int mapping_validate(const Mapping *mapping);

#endif
