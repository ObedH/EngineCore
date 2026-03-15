#ifndef PLAYER_H
#define PLAYER_H

#include "entity.h"

typedef struct {
    Entity entity;
} Player;
void player_init(Player* player);
void player_update(Player* player, float dt);
void player_draw(Player* player);



#endif