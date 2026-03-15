#include <stdio.h>
#include <raylib.h>
#include "config.h"
#include "assets.h"
#include "game.h"

#if defined(PLATFORM_WEB)
    #include <emscripten/emscripten.h>
#endif

Assets assets;
Game game;

void UpdateDrawFrame(void) {

    float dt = GetFrameTime();
    // ----- Update -----
    game_update(&game, dt);

    // ----- Draw -----
    BeginDrawing();
    ClearBackground(RAYWHITE);
    game_render(&game);
    EndDrawing();
}

int main(int argc, const char** argv) {
    (void)argc;
    (void)argv;

    printf("Hello world!\n");

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Raylib game");
    assets_load(&assets);
    game_init(&game);

    #if defined(PLATFORM_WEB)
        emscripten_set_main_loop(UpdateDrawFrame, 60, 1);
    #else
        SetTargetFPS(60);       // Set our game to run at 60 frames-per-second
        //--------------------------------------------------------------------------------------

        // Main game loop
        while (!WindowShouldClose())    // Detect window close button or ESC key
        {
            UpdateDrawFrame();
        }
    #endif

    CloseWindow();
    assets_unload(&assets);

    return 0;
}