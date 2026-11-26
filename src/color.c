#include <math.h>
#include <stdint.h>
#include <stdlib.h>

#include "../include/color.h"
#include "../include/image.h"

Color *color_from_image(Image const *image, int index) {
    int offset = index * image->channels;

    Color *color = malloc(sizeof(Color));

    if (color == NULL) {
        return NULL;
    }

    color->r = image->pixels[offset];
    color->g = image->pixels[offset + 1];
    color->b = image->pixels[offset + 2];

    return color;
}

float color_luminance(Color const *color) {
    uint8_t r = (uint8_t)color->r * 0.299;
    uint8_t g = (uint8_t)color->g * 0.587;
    uint8_t b = (uint8_t)color->b * 0.114;

    float lum = r + g + b;

    return lum;
}

void color_to_hsl(Color *color, SortKey *key) {
    double R = color->r / 255.0;
    double G = color->g / 255.0;
    double B = color->b / 255.0;

    double max = R > G ? (R > B ? R : B) : (G > B ? G : B);
    double min = R < G ? (R < B ? R : B) : (G < B ? G : B);

    double difference = max - min;

    double lightness = (max + min) / 2.0;

    double saturation = 0.0;

    if (difference != 0.0) {
        saturation = difference / (1.0 - fabs(2.0 * lightness - 1.0));
    }

    double hue = 0.0;

    if (difference != 0.0) {
        if (max == R) {
            hue = 60.0 * ((G - B) / difference);
        } else if (max == G) {
            hue = 60.0 * (2.0 + (B - R) / difference);
        } else {
            hue = 60.0 * (4.0 + (R - G) / difference);
        }
    }

    if (hue < 0.0) {
        hue += 360.0;
    }

    key->hue = (float)hue;
    key->sat = (float)saturation;
    key->lightness = (float)lightness;
}

SortKey *color_make_key(Color *color) {
    float lum = color_luminance(color);

    SortKey *sortkey = malloc(sizeof(SortKey));

    if (sortkey == NULL) {
        return NULL;
    }

    color_to_hsl(color, sortkey);

    sortkey->lum = lum;

    return sortkey;
}

int color_key_compare(SortKey const *key1, SortKey const *key2) {
    if (key1->lum < key2->lum) {
        return -1;
    } else if (key1->lum > key2->lum) {
        return 1;
    } else {
        if (key1->hue < key2->hue) {
            return -1;
        } else if (key1->hue > key2->hue) {
            return 1;
        } else {
            if (key1->sat < key2->sat) {
                return -1;
            } else if (key1->sat > key2->sat) {
                return 1;
            } else
                return 0;
        }
    }

    return 0;
}
