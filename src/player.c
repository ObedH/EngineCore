#include "player.h"
#include <raylib.h>

void player_init(Player* player) {
    entity_init(&player->entity, 0);
    player->movement_speed = 200.0f;
    entity_start_spr_anim(&player->entity, 1, 2, 0.5f, true);
    player->anim = IDLE;
}
void player_update(Player* player, float dt) {
    if(IsKeyDown(KEY_W)) entity_translate(&player->entity, 0, -player->movement_speed, dt);
    if(IsKeyDown(KEY_A)) {
        entity_translate(&player->entity, -player->movement_speed, 0, dt);
        player->entity.sprite.x_flip = true;
    }
    if(IsKeyDown(KEY_S)) entity_translate(&player->entity, 0, player->movement_speed, dt);
    if(IsKeyDown(KEY_D)) {
        entity_translate(&player->entity, player->movement_speed, 0, dt);
        player->entity.sprite.x_flip = false;
    }
    if(IsKeyDown(KEY_RIGHT) && player->anim != ATTACK) {
        entity_start_spr_anim(&player->entity, 7, 9, 0.1f, false);
        player->anim = ATTACK;
    }

    if(IsKeyDown(KEY_W) || IsKeyDown(KEY_A) || IsKeyDown(KEY_S) || IsKeyDown(KEY_D)) {
        if(player->anim != WALK || player->anim == ATTACK) {
            entity_start_spr_anim(&player->entity, 3, 6, 0.1f, true);
            player->anim = WALK;
        }
    }
    else {
        if(player->anim == WALK || (player->anim == ATTACK && !player->entity.sprite_anim.active)) {
            entity_start_spr_anim(&player->entity, 1, 2, 0.5f, true);
            player->anim = IDLE;
        }
    }

    entity_update(&player->entity, dt);
}
void player_draw(Player* player) {
    entity_draw(&player->entity);
}