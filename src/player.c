#include "player.h"
#include <raylib.h>

void player_init(Player* player) {
    entity_init(&player->entity, 0);
    player->movement_speed = 200.0f;
}
void player_update(Player* player, float dt) {
    if(IsKeyDown(KEY_W)) entity_translate(&player->entity, 0, -player->movement_speed, dt);
    if(IsKeyDown(KEY_A)) entity_translate(&player->entity, -player->movement_speed, 0, dt);
    if(IsKeyDown(KEY_S)) entity_translate(&player->entity, 0, player->movement_speed, dt);
    if(IsKeyDown(KEY_D)) entity_translate(&player->entity, player->movement_speed, 0, dt);
    entity_update(&player->entity, dt);
}
void player_draw(Player* player) {
    entity_draw(&player->entity);
}