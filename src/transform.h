#ifndef TRANSFORM_H
#define TRANSFORM_H

#include <stdbool.h>

typedef struct {
    float x, y;        // position on screen
    float rotation;    // rotation in degrees
    float scale_x;     // horizontal scale
    float scale_y;     // vertical scale
} PTransform;

typedef struct {
    PTransform start;
    PTransform end;
    float duration;
    float elapsed;
    bool loop;
    bool active;
} PTransformAnimation;
void animation_update(PTransformAnimation* anim, float dt);
PTransform animation_get_transform(PTransformAnimation* anim);




#endif