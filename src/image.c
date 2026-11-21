#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION

#include "../include/image.h"
#include "../include/stb_image.h"
#include "../include/stb_image_write.h"

#include <string.h>

int image_load(char *image_path, Image *image_ptr) {
    image_ptr->pixels = stbi_load(image_path, &image_ptr->width,
                                  &image_ptr->height, &image_ptr->channels, 0);

    if (image_ptr->pixels == NULL) {
        printf("Failed to load image: %s\n", stbi_failure_reason());
        return 1;
    }

    printf("Image loaded successfully!\n");
    printf("Width: %d\n", image_ptr->width);
    printf("Height: %d\n", image_ptr->height);
    printf("Channels: %d\n", image_ptr->channels);
    printf("Image[0]: %d\n", image_ptr->pixels[0]);
    printf("Image[0]: %d\n", image_ptr->pixels[1]);
    printf("Image[0]: %d\n", image_ptr->pixels[2]);

    return 0;
}

int image_save(char *file_name, Image *image_ptr) {
    int success = stbi_write_png(file_name, image_ptr->width, image_ptr->height,
                                 image_ptr->channels, image_ptr->pixels,
                                 image_ptr->width * image_ptr->channels);

    if (success) {
        fprintf(stdout, "Image saved successfully!\n");
    } else {
        fprintf(stderr, "Failed to save image\n");
    }

    return 0;
}

void image_free(Image *image_ptr) {
    image_ptr->width = 0;
    image_ptr->height = 0;
    image_ptr->channels = 0;

    stbi_image_free(image_ptr->pixels);
}

int image_get_pixel(Image *image_ptr, int x, int y, unsigned int *pixels) {
    if (x < 0 || x >= image_ptr->width || y < 0 || y >= image_ptr->height) {
        return 1;
    }

    int index = (y * image_ptr->width + x) * image_ptr->channels;

    unsigned int r = image_ptr->pixels[index];
    unsigned int g = image_ptr->pixels[index + 1];
    unsigned int b = image_ptr->pixels[index + 2];

    pixels[0] = r;
    pixels[1] = g;
    pixels[2] = b;

    return 0;
}

int image_set_pixel(Image *image_ptr, int x, int y, unsigned int *pixels) {
    if (x < 0 || x >= image_ptr->width || y < 0 || y >= image_ptr->height) {
        return 1;
    }

    int index = (y * image_ptr->width + x) * image_ptr->channels;

    image_ptr->pixels[index] = pixels[0];
    image_ptr->pixels[index + 1] = pixels[1];
    image_ptr->pixels[index + 2] = pixels[2];

    return 0;
}

int image_create(Image *image_ptr, int width, int height) {

    if (width <= 0 || height <= 0) {
        return -1;
    }

    size_t required_mem = (size_t)height * width * 3;

    unsigned char *mem = calloc(required_mem, 1);

    if (mem == NULL) {
        return -1;
    }

    image_ptr->width = width;
    image_ptr->height = height;
    image_ptr->channels = 3;
    image_ptr->pixels = mem;

    return 0;
}
