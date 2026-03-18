#ifndef GFX_H
#define GFX_H

#include "assets.h"
#include "transform.h"

typedef struct {
    TextureID id;

    int frame;
    int frame_count;

    float frame_timer;

    int frame_width;
    int frame_height;

    bool x_flip;
    bool y_flip;
} Sprite;

typedef struct {
    int frame_start;
    int frame_end;
    
    float frame_duration;
    float elapsed;

    bool loop;
    bool active;
} SpriteAnimation;

Sprite sprite_create(SpriteID id);
void gfx_draw_sprite(Sprite sprite, PTransform transform);

void sprite_animation_update(SpriteAnimation* sprite_anim, float dt);
Sprite sprite_animation_get_sprite(SpriteAnimation sprite_anim, Sprite sprite);

#endif