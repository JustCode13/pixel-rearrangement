#include <stdio.h>
#include <stdlib.h>

#include "../include/mapping.h"

Mapping *mapping_create(const Image *src, const Image *tgt) {
    if (src == NULL || tgt == NULL || src->height != tgt->height ||
        src->width != tgt->width) {
        return NULL;
    }

    size_t total_count = src->height * src->width;

    SortEntry *src_entries = sort_build_entries(src);
    SortEntry *tgt_entries = sort_build_entries(tgt);

    sort_entries(src_entries, total_count);
    sort_entries(tgt_entries, total_count);

    if (src_entries == NULL || tgt_entries == NULL) {
        return NULL;
    }

    Mapping *mapping = malloc(sizeof(Mapping));

    if (mapping == NULL) {
        return NULL;
    }

    int *dest = malloc(sizeof(int) * total_count);

    if (dest == NULL) {
        free(mapping);
        return NULL;
    }

    mapping->count = total_count;
    mapping->dest = dest;

    for (size_t i = 0; i < total_count; i++) {
        mapping->dest[src_entries[i].index] = tgt_entries[i].index;
    }

    free(src_entries);
    free(tgt_entries);

    return mapping;
}

void mapping_free(Mapping *mapping) {
    if (mapping == NULL) {
        return;
    }

    free(mapping->dest);
    free(mapping);
}

int mapping_validate(const Mapping *mapping) {
    if (mapping == NULL || mapping->dest == NULL || mapping->count < 1) {
        return 1;
    }

    int *seen = calloc(mapping->count, sizeof(int));

    if (seen == NULL) {
        return 1;
    }

    for (int i = 0; i < mapping->count; i++) {
        int dest_index = mapping->dest[i];

        if (dest_index < 0 || dest_index >= mapping->count) {
            free(seen);
            return 1;
        }

        if (seen[mapping->dest[i]] == 1) {
            free(seen);
            return 1;
        }

        seen[mapping->dest[i]] = 1;
    }

    free(seen);

    return 0;
}

// int mapping_apply(Image *src_image, Mapping *mapping, Image *output_img) {
//     int total_pixels = src_image->width * src_image->height;
//
//     if (mapping->count != total_pixels ||
//         total_pixels != output_img->height * output_img->width ||
//         src_image->channels != output_img->channels) {
//         return -1;
//     }
//
//     for (int i = 0; i < total_pixels; i++) {
//
//         Color *color = color_from_image(src_image, i);
//
//         if (color == NULL) {
//             return -1;
//         }
//
//         int offset = mapping->dest[i] * output_img->channels;
//
//         output_img->pixels[offset] = color->r;
//         output_img->pixels[offset + 1] = color->g;
//         output_img->pixels[offset + 2] = color->b;
//
//         free(color);
//     }
//
//     return 0;
// }
