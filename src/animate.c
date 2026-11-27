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
