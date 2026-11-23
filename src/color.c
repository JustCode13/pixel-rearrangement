#include <math.h>
#include <stdlib.h>

#include "../include/color.h"
#include "../include/image.h"

Color *color_from_image(Image const *image, int index) {
    int offset = index * image->channels;

    Color *color = malloc(sizeof(Color));

    if (color == NULL) {
        return NULL;
    }

    color->r = offset;
    color->g = offset + 1;
    color->b = offset + 2;

    return color;
}

float color_luminance(Color const *color) {
    int r = (int)color->r * 0.299;
    int g = (int)color->g * 0.587;
    int b = (int)color->b * 0.114;

    float lum = r + g + b;

    return lum;
}
