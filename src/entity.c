#include "entity.h"
#include "gfx.h"
#include "assets.h"
#include "transform.h"

void entity_init(Entity* entity, SpriteID sprite_id) {
    entity->sprite = sprite_create(sprite_id);
    entity->transform = (PTransform){.x = 0, .y = 0, .scale_x = 10, .scale_y = 10, .rotation = 0};
}
void entity_update(Entity* entity, float dt) {
    if(entity->trans_anim.active) {
        transform_animation_update(&entity->trans_anim, dt);
        entity->transform = transform_animation_get_transform(&entity->trans_anim);
    }
    if(entity->sprite_anim.active) {
        sprite_animation_update(&entity->sprite_anim, dt);
        entity->sprite = sprite_animation_get_sprite(entity->sprite_anim, entity->sprite);
    }
}
void entity_draw(Entity* entity) {
    gfx_draw_sprite(entity->sprite, entity->transform);
}
void entity_start_trans_anim(Entity* entity, PTransform end, float duration) {
    entity->trans_anim.end = end;
    entity->trans_anim.active = true;
    entity->trans_anim.elapsed = 0;
    entity->trans_anim.duration = duration;
    entity->trans_anim.start = entity->transform;
    entity->trans_anim.loop = false;
}
void entity_translate(Entity* entity, float x, float y, float dt) {
    entity->transform.x += x * dt;
    entity->transform.y += y * dt;
}
void entity_start_spr_anim(Entity* entity, int frame_start, int frame_end, float frame_duration, bool loop) {
    entity->sprite_anim.active = true;
    entity->sprite_anim.elapsed = 0;
    entity->sprite_anim.frame_start = frame_start;
    entity->sprite_anim.frame_end = frame_end;
    entity->sprite_anim.frame_duration = frame_duration;
    entity->sprite_anim.loop = loop;
}