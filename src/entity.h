#ifndef ENTITY_H
#define ENTITY_H

#include "gfx.h"
#include "transform.h"
#include "assets.h"

typedef struct {
    Sprite sprite;
    SpriteAnimation sprite_anim;
    PTransform transform;
    PTransformAnimation trans_anim;
} Entity;

void entity_init(Entity* entity, SpriteID sprite_id);
void entity_update(Entity* entity, float dt);
void entity_draw(Entity* entity);

void entity_start_trans_anim(Entity* entity, PTransform end, float duration);
void entity_translate(Entity* entity, float x, float y, float dt);

void entity_start_spr_anim(Entity* entity, int frame_start, int frame_end, float frame_duration, bool loop);

#endif