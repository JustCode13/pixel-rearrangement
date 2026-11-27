#ifndef IMAGE_H
#define IMAGE_H

#include <stdint.h>

#include "color.h"

typedef struct Image {
    int width;
    int height;
    int channels;

    uint8_t *pixels;
} Image;

Image *image_load(const char *image_path);
int image_save(char *file_path, const Image *image_ptr);
void image_free(Image *image_ptr);
Color image_get_pixel(Image *img, int x, int y);
void image_set_pixel(Image *image_ptr, int x, int y, Color *color);
// int image_create(Image *image_ptr, int width, int height);
Image *image_create(int w, int h);
Image *image_resize(Image *img, int new_w, int new_h);

#endif
