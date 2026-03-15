#include "gfx.h"
#include "main.h"

#include <raylib.h>

Sprite sprite_create(SpriteID id) {
    SpriteAsset sprite_a = assets_get_sprite(&assets, id);
    return (Sprite) {
        .id = sprite_a.id,
        .frame = 1,
        .frame_count = sprite_a.frame_count,
        .frame_time = sprite_a.frame_time,
        .frame_width = sprite_a.frame_width,
        .frame_height = sprite_a.frame_height
    };
}

void gfx_draw_sprite(Sprite sprite) {
    Texture2D tex = assets_get_texture(&assets, sprite.id);
    Rectangle src = {.x = sprite.frame_width * sprite.frame_count, .y = 0, .width = sprite.frame_width, .height = sprite.frame_height};
    Rectangle dst = {.x = 0, .y = 0, .width = 64, .height = 64};
    Vector2 origin = {.x = 0, .y = 0};
    DrawTexturePro(tex, src, dst, origin, 0, WHITE);
}