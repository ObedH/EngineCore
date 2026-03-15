#include "game.h"
#include "main.h"
#include "gfx.h"
#include "transform.h"

void game_init(Game* game) {
    player_init(&game->player);
}
void game_render(Game* game) {
    player_draw(&game->player);
}
void game_update(Game* game, float dt) {
    player_update(&game->player, dt);
}