#ifndef ENTITY_H
#define ENTITY_H

#include "gfx.h"
#include "transform.h"
#include "assets.h"

typedef struct {
    Sprite sprite;
    PTransform transform;
    PTransformAnimation anim;
} Entity;

void entity_init(Entity* entity, SpriteID sprite_id);
void entity_update(Entity* entity, float dt);
void entity_draw(Entity* entity);
void entity_start_anim(Entity* entity, PTransform end, float duration);
void entity_translate(Entity* entity, float x, float y, float dt);


#endif