#ifndef ANIMATE_H
#define ANIMATE_H

#include <math.h>

#include "image.h"
#include "mapping.h"

typedef enum EaseType {
    EASE_LINEAR,
    EASE_IN_OUT_CUBIC,
} EaseType;

typedef enum AnimType {
    ANIM_DIRECT,
    ANIM_WAVE,
    ANIM_SCATTER,
} AnimType;

typedef struct AnimConfig {
    int frames;
    EaseType ease;
    AnimType type;
    const char *out_dir;
} AnimConfig;

float animate_ease(EaseType type, float t);
void animate_render_frame(Image *src, const Mapping *m, float t, Image *canvas,
                          AnimType type);
int animate_run(Image *src, const Mapping *m, const AnimConfig *cfg);
int animate_save_final(Image *src, const Mapping *m, const char *path,
                       const AnimConfig *cfg);
#endif
