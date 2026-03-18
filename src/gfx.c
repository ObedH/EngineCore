#include "gfx.h"
#include "main.h"
#include "transform.h"

#include <raylib.h>
#include <stdio.h>

Sprite sprite_create(SpriteID id) {
    SpriteAsset sprite_a = assets_get_sprite(&assets, id);
    return (Sprite) {
        .id = sprite_a.id,
        .frame = 1,
        .frame_count = sprite_a.frame_count,
        .frame_width = sprite_a.frame_width,
        .frame_height = sprite_a.frame_height
    };
}

void gfx_draw_sprite(Sprite sprite, PTransform PTransform) {
    // 1. Get texture from assets
    Texture2D tex = assets_get_texture(&assets, sprite.id); 

    // 2. Define source rectangle (frame from sprite sheet)
    Rectangle source = {
        .x = sprite.frame * sprite.frame_width,
        .y = 0,
        .width = sprite.frame_width,
        .height = sprite.frame_height
    };

    // 3. Define destination rectangle (position & size on screen)
    Rectangle dest = {
        .x = PTransform.x,
        .y = PTransform.y,
        .width = sprite.frame_width * PTransform.scale_x,
        .height = sprite.frame_height * PTransform.scale_y
    };
    if(sprite.x_flip) {
        source.width = -source.width;
    }
    if(sprite.y_flip) {
        source.height = -source.height;
    }

    // 4. Pivot/origin for rotation (center of the sprite)
    Vector2 origin = {
        .x = sprite.frame_width / 2.0f,
        .y = sprite.frame_height / 2.0f
    };

    // 5. Draw using DrawTexturePro
    DrawTexturePro(tex, source, dest, origin, PTransform.rotation, WHITE);
}

void sprite_animation_update(SpriteAnimation* anim, float dt) {
    if(!anim) return;

    anim->elapsed += dt;
    if(anim->loop) {
        while(anim->elapsed > anim->frame_duration * (anim->frame_end - anim->frame_start + 1)) {
            anim->elapsed -= anim->frame_duration * (anim->frame_end - anim->frame_start + 1);
        }
    }
    else if(anim->elapsed > anim->frame_duration * (anim->frame_end - anim->frame_start + 1)) {
        anim->elapsed = anim->frame_duration * (anim->frame_end - anim->frame_start + 1);
        anim->active = false;
    }
}

Sprite sprite_animation_get_sprite(SpriteAnimation anim, Sprite sprite) {
    if(!anim.active) return sprite;

    Sprite result = sprite;
    int frame = (int)(anim.elapsed / anim.frame_duration);
    result.frame = frame + anim.frame_start - 1;
    
    return result;
}