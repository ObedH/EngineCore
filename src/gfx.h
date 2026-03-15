#ifndef GFX_H
#define GFX_H

#include "assets.h"
#include "transform.h"

typedef struct {
    TextureID id;

    int frame;
    int frame_count;

    float frame_time;
    float frame_timer;

    int frame_width;
    int frame_height;
} Sprite;

Sprite sprite_create(SpriteID id);
void gfx_draw_sprite(Sprite sprite, PTransform transform);

#endif