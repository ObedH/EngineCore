#include "player.h"
#include <raylib.h>

void player_init(Player* player) {
    entity_init(&player->entity, 0);
}
void player_update(Player* player, float dt) {
    if(IsKeyDown(KEY_D)) {
        entity_start_anim(&player->entity, (PTransform){.x = player->entity.transform.x + 50, .y = player->entity.transform.y, .scale_x = player->entity.transform.scale_x, .scale_y = player->entity.transform.scale_y, .rotation = player->entity.transform.rotation}, 1.0f);
    }
    entity_update(&player->entity, dt);
}
void player_draw(Player* player) {
    entity_draw(&player->entity);
}