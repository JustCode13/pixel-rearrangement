#ifndef IMAGE_H
#define IMAGE_H

typedef struct Image {
    int width;
    int height;
    int channels;

    unsigned char *pixels;
} Image;

int image_load(char *image_path, Image *image_ptr);
int image_save(char *file_name, Image *image_ptr);
void image_free(Image *image_ptr);
int image_get_pixel(Image *image_ptr, int x, int y, unsigned int *pixels);
int image_set_pixel(Image *image_ptr, int x, int y, unsigned int *pixels);
int image_create(Image *image_ptr, int width, int height);

#endif
