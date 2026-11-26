#ifndef COLOR_H
#define COLOR_H

#include <stdint.h>

typedef struct Color {
    uint8_t r;
    uint8_t b;
    uint8_t g;
} Color;

typedef struct Hsl {
    float h;
    float s;
    float l;
} Hsl;

typedef struct SortKey {
    float lum;
    float hue;
    float sat;
    float lightness;
} SortKey;

typedef struct Image Image;

SortKey *color_make_key(Color *color);
void color_to_hsl(Color *color, SortKey *key);
float color_luminance(Color const *color);
Color *color_from_image(Image const *image, int index);
int color_key_compare(SortKey const *a, SortKey const *b);

#endif
