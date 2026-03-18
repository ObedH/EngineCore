#include "transform.h"

void transform_animation_update(PTransformAnimation* anim, float dt) {
    if (!anim) return;

    anim->elapsed += dt;

    if (anim->loop) {
        while (anim->elapsed > anim->duration)
            anim->elapsed -= anim->duration;
    } else if (anim->elapsed > anim->duration) {
        anim->elapsed = anim->duration;
        anim->active = false;
    }
}

PTransform transform_animation_get_transform(PTransformAnimation* anim) {
    float t = anim->duration > 0 ? anim->elapsed / anim->duration : 1.0f;

    // Linear interpolation
    PTransform result;
    result.x = anim->start.x + (anim->end.x - anim->start.x) * t;
    result.y = anim->start.y + (anim->end.y - anim->start.y) * t;
    result.rotation = anim->start.rotation + (anim->end.rotation - anim->start.rotation) * t;
    result.scale_x = anim->start.scale_x + (anim->end.scale_x - anim->start.scale_x) * t;
    result.scale_y = anim->start.scale_y + (anim->end.scale_y - anim->start.scale_y) * t;

    return result;
}
