#ifndef CAMERA_H
#define CAMERA_H

#include <raylib.h>
#include "transform.h"

typedef struct {
    Camera2D camera;
    PTransform transform;
    PTransformAnimation anim;
} PCamera;