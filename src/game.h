#ifndef GAME_H
#define GAME_H

#include "player.h"

typedef struct {
    Player player;
} Game;
void game_init(Game* game);
void game_render(Game* game);
void game_update(Game* game, float dt);

#endif