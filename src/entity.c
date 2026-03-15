#include "entity.h"
#include "gfx.h"
#include "assets.h"
#include "transform.h"

void entity_init(Entity* entity, SpriteID sprite_id) {
    entity->sprite = sprite_create(sprite_id);
    entity->transform = (PTransform){.x = 0, .y = 0, .scale_x = 50, .scale_y = 50, .rotation = 0};
    entity_start_anim(entity, (PTransform){.x = 100, .y = 0, .scale_x = 50, .scale_y = 40, .rotation = 30}, 1.0f);
}
void entity_update(Entity* entity, float dt) {
    if(entity->anim.active) {
        animation_update(&entity->anim, dt);
        entity->transform = animation_get_transform(&entity->anim);
    }
}
void entity_draw(Entity* entity) {
    gfx_draw_sprite(entity->sprite, entity->transform);
}
void entity_start_anim(Entity* entity, PTransform end, float duration) {
    entity->anim.end = end;
    entity->anim.active = true;
    entity->anim.elapsed = 0;
    entity->anim.duration = duration;
    entity->anim.start = entity->transform;
    entity->anim.loop = false;
}