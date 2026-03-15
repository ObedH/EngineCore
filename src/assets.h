#ifndef ASSETS_H
#define ASSETS_H

#include <raylib.h>

typedef int TextureID;
typedef int SoundID;
typedef int SpriteID;

typedef struct {
    Texture2D texture;
    char path[256];
} TextureAsset;

typedef struct {
    TextureID id;

    int frame_count;
    float frame_time;

    int frame_width;
    int frame_height;
} SpriteAsset;

typedef struct {
    Sound sound;
    char path[256];
} SoundAsset;

typedef struct {
    Font font;
    char path[256];
} FontAsset;

typedef struct {
    TextureAsset textures[256];
    SpriteAsset sprites[256];
    SoundAsset sounds[128];
    FontAsset fonts[32];

    int texture_count;
    int sprite_count;
    int sound_count;
    int font_count;

    TextureID test_image;
    SpriteID test_sprite;
} Assets;

void assets_load(Assets* assets);
TextureID assets_load_texture(Assets* assets, const char* path);
Texture2D assets_get_texture(Assets* assets, TextureID id);
SpriteID assets_load_sprite(Assets* assets, TextureID id, int frame_width, int frame_height, int frame_count, float frame_time);
SpriteAsset assets_get_sprite(Assets* assets, SpriteID id);
void assets_unload(Assets* assets);

#endif