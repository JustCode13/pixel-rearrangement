#include <stdio.h>
#include <stdlib.h>

#include "../include/mapping.h"

Mapping *mapping_create(int count) {
    Mapping *mapping = malloc(sizeof(Mapping));

    if (mapping == NULL) {
        return NULL;
    }

    int *dest = malloc(sizeof(int) * count);

    if (dest == NULL) {
        free(mapping);
        return NULL;
    }

    mapping->count = count;
    mapping->dest = dest;

    return mapping;
}

void mapping_free(Mapping *mapping) {
    if (mapping == NULL) {
        return;
    }

    free(mapping->dest);
    free(mapping);
}
