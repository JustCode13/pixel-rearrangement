#include <math.h>
#include <stddef.h>
#include <stdint.h>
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

    size_t total_bytes = (size_t)w * (size_t)h * 3;

    uint8_t *pixels = calloc(total_bytes, sizeof(uint8_t));

    if (pixels == NULL) {
        free(image);
        return NULL;
    }

    image->width = w;
    image->height = h;
    image->channels = 3;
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

Color image_get_pixel(Image *img, int x, int y) {
    if (img == NULL || img->pixels == NULL || x < 0 || x >= img->width ||
        y < 0 || y >= img->height) {
        return (Color){0, 0, 0};
    }

    int index = (y * img->width + x) * img->channels;

    Color color;

    color.r = img->pixels[index];
    color.g = img->pixels[index + 1];
    color.b = img->pixels[index + 2];

    return color;
}

void image_set_pixel(Image *image_ptr, int x, int y, Color *color) {
    if (image_ptr == NULL || image_ptr->pixels == NULL || color == NULL ||
        x < 0 || x >= image_ptr->width || y < 0 || y >= image_ptr->height) {
        return;
    }

    int index = (y * image_ptr->width + x) * image_ptr->channels;

    image_ptr->pixels[index] = color->r;
    image_ptr->pixels[index + 1] = color->g;
    image_ptr->pixels[index + 2] = color->b;
}

Image *image_resize(Image *img, int new_w, int new_h) {
    if (img == NULL || img->pixels == NULL) {
        return NULL;
    }

    if (img->width < 1 || img->height < 1 || new_w < 1 || new_h < 1) {
        return NULL;
    }

    Image *dest_image = image_create(new_w, new_h);

    if (dest_image == NULL) {
        return NULL;
    }

    float scale_y = (float)img->height /
                    (float)new_h; // to know how much we are scaling the image
    float scale_x = (float)img->width / (float)new_w;

    // loop vertically and horzontally in new image

    for (int i = 0; i < new_h; i++) {
        for (int j = 0; j < new_w; j++) {
            float src_x = (j + 0.5f) * scale_x - 0.5f;
            float src_y = (i + 0.5f) * scale_y - 0.5f;

            if (src_x < 0)
                src_x = 0;

            if (src_x > img->width - 1)
                src_x = img->width - 1;

            if (src_y < 0)
                src_y = 0;

            if (src_y > img->height - 1)
                src_y = img->height - 1;

            int x0 = (int)floorf(src_x);
            int x1 = x0 + 1 > img->width - 1 ? img->width - 1 : x0 + 1;

            int y0 = (int)floorf(src_y);
            int y1 = y0 + 1 > img->height - 1 ? img->height - 1 : y0 + 1;

            Color color_tl = image_get_pixel(img, x0, y0);
            Color color_tr = image_get_pixel(img, x1, y0);
            Color color_bl = image_get_pixel(img, x0, y1);
            Color color_br = image_get_pixel(img, x1, y1);

            float dx = src_x - x0;
            float dy = src_y - y0;

            float top_r = color_tl.r * (1 - dx) + color_tr.r * dx;
            float top_g = color_tl.g * (1 - dx) + color_tr.g * dx;
            float top_b = color_tl.b * (1 - dx) + color_tr.b * dx;

            float bottom_r = color_bl.r * (1 - dx) + color_br.r * dx;
            float bottom_g = color_bl.g * (1 - dx) + color_br.g * dx;
            float bottom_b = color_bl.b * (1 - dx) + color_br.b * dx;

            uint8_t final_r = (uint8_t)(top_r * (1 - dy) + bottom_r * dy);
            uint8_t final_g = (uint8_t)(top_g * (1 - dy) + bottom_g * dy);
            uint8_t final_b = (uint8_t)(top_b * (1 - dy) + bottom_b * dy);

            Color final_color = {
                .r = final_r,
                .g = final_g,
                .b = final_b,
            };

            image_set_pixel(dest_image, j, i, &final_color);
        }
    }

    return dest_image;
}
