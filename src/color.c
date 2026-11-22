#include <math.h>
#include <stdlib.h>

#include "../include/color.h"
#include "../include/image.h"

Color *color_from_image(Image *image, int index) {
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
