#ifndef COLOR_H
#define COLOR_H

#include "image.h"

typedef struct Color {
    unsigned char r;
    unsigned char b;
    unsigned char g;
} Color;

typedef struct SortKey {
    float lum;
    float hue;
    float sat;
} SortKey;

#endif
