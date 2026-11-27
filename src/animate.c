#include "../include/animate.h"

float animate_ease(EaseType type, float t) {
    if (type == EASE_LINEAR) {
        return t;
    }

    float f;

    if (t < 0.5) {
        f = 4 * powf(t, 3.0);
    } else {
        f = 1 - powf(-2 * t + 2, 3.0) / 2;
    }

    return f;
}

void animate_render_frame(Image *src, const Mapping *m, float t,
                          Image *canvas) {
    for (size_t i = 0; i < canvas->width * canvas->height * canvas->channels;
         i++) {
        canvas->pixels[i] = 0;
    }

    size_t total_source_pixels = src->height * src->width;

    for (size_t i = 0; i < total_source_pixels; i++) {
        int x = i % src->width;
        int y = i / src->width;

        int dest_ind = m->dest[i];

        int end_x = dest_ind % src->width;
        int end_y = dest_ind / src->width;

        int x_current = roundf((float)x + ((float)end_x - (float)x) * t);
        int y_current = roundf((float)y + ((float)end_y - (float)y) * t);

        Color color = image_get_pixel(src, x, y);

        image_set_pixel(canvas, x_current, y_current, &color);
    }
}
