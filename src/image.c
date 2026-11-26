#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION

#include "../include/color.h"
#include "../include/image.h"
#include "../include/stb_image.h"
#include "../include/stb_image_write.h"

Image *image_create(int w, int h) {
    if (w < 1 || h < 1) {
        return NULL;
    }

    Image *image = malloc(sizeof(Image));

    if (image == NULL) {
        return NULL;
    }

    size_t total_pixels = (w * h) * 3;

    uint8_t *pixels = calloc(total_pixels, sizeof(uint8_t));

    if (pixels == NULL) {
        free(image);
        return NULL;
    }

    image->width = w;
    image->height = h;
    image->pixels = pixels;

    return image;
}

Image *image_load(const char *image_path) {
    Image *image = malloc(sizeof(Image));

    if (image == NULL) {
        return NULL;
    }

    image->pixels = stbi_load(image_path, &image->width, &image->height,
                              &image->channels, 0);
    if (image->pixels == NULL) {

        printf("Failed to load image: %s\n", stbi_failure_reason());
        free(image);
        return NULL;
    }

    return image;
}

int image_save(char *file_path, const Image *image_ptr) {
    int success = stbi_write_png(file_path, image_ptr->width, image_ptr->height,
                                 image_ptr->channels, image_ptr->pixels,
                                 image_ptr->width * image_ptr->channels);

    if (success) {
        fprintf(stdout, "Image saved successfully!\n");
        return 1;
    } else {
        fprintf(stderr, "Failed to save image\n");
        return -1;
    }
}

void image_free(Image *image_ptr) {
    image_ptr->width = 0;
    image_ptr->height = 0;
    image_ptr->channels = 0;

    stbi_image_free(image_ptr->pixels);
}

Color *image_get_pixel(Image *img, int x, int y) {
    if (x < 0 || x >= img->width || y < 0 || y >= img->height) {
        return NULL;
    }

    int index = (y * img->width + x) * img->channels;

    Color *color = malloc(sizeof(Color));

    if (color == NULL) {
        return NULL;
    }

    color->r = (uint8_t)img->pixels[index];
    color->g = (uint8_t)img->pixels[index + 1];
    color->b = (uint8_t)img->pixels[index + 2];

    return color;
}

void image_set_pixel(Image *image_ptr, int x, int y, Color *color) {
    if (x < 0 || x >= image_ptr->width || y < 0 || y >= image_ptr->height) {
        return;
    }

    int index = (y * image_ptr->width + x) * image_ptr->channels;

    image_ptr->pixels[index] = color->r;
    image_ptr->pixels[index + 1] = color->g;
    image_ptr->pixels[index + 2] = color->b;
}
