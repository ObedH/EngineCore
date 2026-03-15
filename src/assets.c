#include "assets.h"
#include <stdio.h>
#include <string.h>

void assets_load(Assets* assets) {
    if(!assets) {
        fprintf(stderr, "Assets is null!\n");
        return;
    }
    assets->test_image = assets_load_texture(assets, "spritesheet.png");
    assets->test_sprite = assets_load_sprite(assets, assets->test_image, 8, 8, 16, 0.5f);
}

TextureID assets_load_texture(Assets* assets, const char* path) {

    if(!assets) {
        fprintf(stderr, "Assets is null!\n");
        return -1;
    }
    if(!path) {
        fprintf(stderr, "Path is null!\n");
        return -1;
    }

    if(assets->texture_count >= sizeof(assets->textures) / sizeof(assets->textures[0])) {
        fprintf(stderr, "No more space for texture assets (MAX:%zu)\n", sizeof(assets->textures) / sizeof(assets->textures[0]));
        return -1;
    }

    TextureAsset* tex = &assets->textures[assets->texture_count];

    tex->texture = LoadTexture(path);
    if(tex->texture.id == 0) {
        fprintf(stderr, "Failed to load texture %s\n", path);
        return -1;
    }
    strncpy(tex->path, path, sizeof(tex->path));
    tex->path[sizeof(tex->path)-1] = '\0';

    return assets->texture_count++;
}
Texture2D assets_get_texture(Assets* assets, TextureID id) {
    if(!assets) {
        fprintf(stderr, "Assets is null!\n");
        return (Texture2D){0};
    }
    if(id < 0 || id >= assets->texture_count) {
        fprintf(stderr, "Texture ID out of range: %d (MAX:%d)\n", id, assets->texture_count);
        return (Texture2D){0};
    }

    return assets->textures[id].texture;
}

SpriteID assets_load_sprite(Assets* assets, TextureID id, int frame_width, int frame_height, int frame_count, float frame_time) {
    if(!assets) {
        fprintf(stderr, "Assets is null!\n");
        return -1;
    }
    if(id == -1) {
        fprintf(stderr, "ID is negative!\n");
        return -1;
    }
    if(assets->sprite_count >= sizeof(assets->sprites) / sizeof(assets->sprites[0])) {
        fprintf(stderr, "No more space for sprite assets (MAX:%zu)\n", sizeof(assets->sprites) / sizeof(assets->sprites[0]));
        return -1;
    }
    if(frame_width <= 0 || frame_height <= 0) {
        fprintf(stderr, "Invalid frame dimension! (%dx%d)\n", frame_width, frame_height);
        return -1;
    }
    if(frame_count <= 0) {
        fprintf(stderr, "Invalid frame count! %d\n", frame_count);
        return -1;
    }
    if(frame_time <= 0) {
        fprintf(stderr, "Invalid frame time! %f\n", frame_time);
        return -1;
    }

    SpriteAsset sprite = {
        .id = id,
        .frame_count = frame_count,
        .frame_time = frame_time,
        .frame_width = frame_width,
        .frame_height = frame_height
    };

    assets->sprites[assets->sprite_count] = sprite;

    return assets->sprite_count++;
}
SpriteAsset assets_get_sprite(Assets* assets, SpriteID id) {
    if(!assets) {
        fprintf(stderr, "Assets is null!\n");
        return (SpriteAsset){0};
    }
    if(id < 0 || id >= assets->sprite_count) {
        fprintf(stderr, "Sprite ID out of range: %d (MAX:%d)\n", id, assets->sprite_count);
        return (SpriteAsset){0};
    }

    return assets->sprites[id];
}

void assets_unload(Assets* assets) {
    if(!assets) {
        fprintf(stderr, "Assets is null!\n");
        return;
    }

    for(int i = 0; i < assets->texture_count; i ++) {
        UnloadTexture(assets->textures[i].texture);
    }
}