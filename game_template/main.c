#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>

#if defined(PLATFORM_WEB)
    #include <emscripten/emscripten.h>
#endif

#define GAME_W 640
#define GAME_H 360

static RenderTexture2D screen;
static Font font;

// -----------------------------------------------------------------
// Pon aqui el estado del juego
// -----------------------------------------------------------------

void UpdateFrame(void) {
    // ----- Logica -----


    // ----- Dibujo (dentro de la textura 640x360) -----
    BeginTextureMode(screen);
        ClearBackground(BLACK);

        // Dibuja aqui

        DrawTextEx(font, TextFormat("FPS %d", GetFPS()), (Vector2){4, 4}, 8, 1, WHITE);
    EndTextureMode();

    // ----- Escalar a pantalla -----
    BeginDrawing();
        ClearBackground(BLACK);
        DrawTexturePro(
            screen.texture,
            (Rectangle){ 0, 0, GAME_W, -GAME_H },
            (Rectangle){ 0, 0, GetScreenWidth(), GetScreenHeight() },
            (Vector2){ 0, 0 }, 0.0f, WHITE
        );
    EndDrawing();
}

int main(void) {
#if !defined(PLATFORM_WEB)
    putenv("ALSA_CARD=vc4hdmi0");
#endif

    SetConfigFlags(FLAG_VSYNC_HINT);

#if defined(PLATFORM_WEB)
    InitWindow(GAME_W, GAME_H, "Mi Juego");
#else
    int displayW = GAME_W, displayH = GAME_H;
    FILE *fbsize = fopen("/sys/class/graphics/fb0/virtual_size", "r");
    if (fbsize) { fscanf(fbsize, "%d,%d", &displayW, &displayH); fclose(fbsize); }
    if (displayW > 1920) { displayW = 1920; displayH = 1080; }
    InitWindow(displayW, displayH, "Mi Juego");
    ToggleFullscreen();
#endif

    InitAudioDevice();

    screen = LoadRenderTexture(GAME_W, GAME_H);
    SetTextureFilter(screen.texture, TEXTURE_FILTER_POINT);

    font = LoadFontEx("resources/PressStart2P.ttf", 8, NULL, 0);
    SetTextureFilter(font.texture, TEXTURE_FILTER_POINT);

    SetTargetFPS(60);

#if defined(PLATFORM_WEB)
    emscripten_set_main_loop(UpdateFrame, 0, 1);
#else
    while (!WindowShouldClose())
        UpdateFrame();

    UnloadFont(font);
    UnloadRenderTexture(screen);
    CloseAudioDevice();
    CloseWindow();
#endif

    return 0;
}
