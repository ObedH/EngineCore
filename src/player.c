#include "player.h"

void player_init(Player* player) {
    entity_init(&player->entity, 0);
}
void player_update(Player* player, float dt) {
    entity_update(&player->entity, dt);
}
void player_draw(Player* player) {
    entity_draw(&player->entity);
}