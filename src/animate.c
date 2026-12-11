#include <stdio.h>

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
    for (size_t i = 0;
         i < (size_t)canvas->width * canvas->height * canvas->channels; i++) {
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

int animate_run(Image *src, const Mapping *m, const AnimConfig *cfg) {
    if (!src || !m || !cfg || !cfg->out_dir)
        return 0;

    if (cfg->frames <= 0 || m->count != src->width * src->height)
        return 0;

    Image *canvas = image_create(src->width, src->height);

    if (!canvas)
        return 0;

    char filename[512];

    for (int i = 0; i < cfg->frames; i++) {
        float t;

        if (cfg->frames == 1) {
            t = 0.1f;
        } else {
            t = (float)i / (float)(cfg->frames - 1);

            float eased_t = animate_ease(cfg->ease, t);

            animate_render_frame(src, m, eased_t, canvas);

            int written = snprintf(filename, sizeof(filename), "%s/frame_%04d",
                                   cfg->out_dir, i);

            if (written < 0 || (size_t)written >= sizeof(filename)) {
                image_free(canvas);
                return 0;
            }

            if (image_save(filename, canvas) != 1) {
                image_free(canvas);
                return 0;
            }
        }
    }

    image_free(canvas);

    return 1;
}

int animate_save_final(Image *src, const Mapping *m, const char *path) {
    if (!src || !m || !path) {
        return 0;
    }

    if (m->count != src->height * src->width) {
        return 0;
    }

    Image *canvas = image_create(src->width, src->height);

    if (!canvas) {
        return 0;
    }

    animate_render_frame(src, m, 1.0f, canvas);

    int ok = image_save((char *)path, canvas);

    image_free(canvas);

    return ok == 1 ? 1 : 0;
}
