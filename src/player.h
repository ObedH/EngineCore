#ifndef PLAYER_H
#define PLAYER_H

#include "entity.h"

typedef enum {
    IDLE,
    WALK,
    ATTACK
} PlayerAnimation;

typedef struct {
    Entity entity;
    float movement_speed;
    PlayerAnimation anim;
} Player;
void player_init(Player* player);
void player_update(Player* player, float dt);
void player_draw(Player* player);



#endif