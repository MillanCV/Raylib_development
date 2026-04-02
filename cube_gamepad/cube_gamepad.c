#include "raylib.h"
#include <stdlib.h>
#include <stdio.h>

#if defined(PLATFORM_WEB)
    #include <emscripten/emscripten.h>
#endif

#define MAX_BULLETS 32
#define GAME_W 640
#define GAME_H 360

typedef struct {
    Vector2 pos;
    Vector2 vel;
    bool active;
} Bullet;

typedef struct {
    int size;
    float floor_y;
    Vector2 pos;
    Vector2 vel;
    float speed;
    float gravity;
    float jumpForce;
    bool onGround;
    int facing;
    Bullet bullets[MAX_BULLETS];
    float shootCooldown;
    Music music;
    Sound shootSfx;
} GameState;

static GameState g = {0};
static RenderTexture2D screen;
static Font font;

void UpdateFrame(void) {
    float dt = GetFrameTime();
    UpdateMusicStream(g.music);
    float dx = 0.0f;

    // --- Cruceta / Stick izquierdo ---
    if (IsGamepadAvailable(0)) {
        // Stick analógico izquierdo (eje 0)
        float ax = GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_X);
        if (ax > 0.2f)  { dx += 1.0f; g.facing =  1; }
        if (ax < -0.2f) { dx -= 1.0f; g.facing = -1; }
        // Cruceta como botones (estándar en la mayoría de mandos)
        if (IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_RIGHT)) { dx += 1.0f; g.facing =  1; }
        if (IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_LEFT))  { dx -= 1.0f; g.facing = -1; }
        // Cruceta como eje (algunos mandos)
        float cx = GetGamepadAxisMovement(0, 6);
        if (cx > 0.5f)  { dx += 1.0f; g.facing =  1; }
        if (cx < -0.5f) { dx -= 1.0f; g.facing = -1; }
    }
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) { dx += 1.0f; g.facing =  1; }
    if (IsKeyDown(KEY_LEFT)  || IsKeyDown(KEY_A)) { dx -= 1.0f; g.facing = -1; }

    g.vel.x = dx * g.speed;

    // --- Salto ---
    bool jumpPressed = IsKeyPressed(KEY_SPACE) ||
                       (IsGamepadAvailable(0) && IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN));
    if (jumpPressed && g.onGround) {
        g.vel.y   = -g.jumpForce;
        g.onGround = false;
    }

    // --- Disparo ---
    g.shootCooldown -= dt;
    bool shootPressed = IsKeyPressed(KEY_LEFT_CONTROL) ||
                        (IsGamepadAvailable(0) && IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_LEFT));
    if (shootPressed && g.shootCooldown <= 0.0f) {
        for (int i = 0; i < MAX_BULLETS; i++) {
            if (!g.bullets[i].active) {
                g.bullets[i].active = true;
                g.bullets[i].pos    = (Vector2){ g.pos.x + g.size / 2.0f, g.pos.y + g.size / 2.0f };
                g.bullets[i].vel    = (Vector2){ g.facing * 450.0f, 0.0f };
                g.shootCooldown     = 0.2f;
                PlaySound(g.shootSfx);
                break;
            }
        }
    }

    // --- Fisica ---
    g.vel.y += g.gravity * dt;
    g.pos.x += g.vel.x * dt;
    g.pos.y += g.vel.y * dt;

    if (g.pos.y >= g.floor_y) {
        g.pos.y    = g.floor_y;
        g.vel.y    = 0.0f;
        g.onGround = true;
    }
    if (g.pos.x < 0)                    g.pos.x = 0;
    if (g.pos.x + g.size > GAME_W)      g.pos.x = GAME_W - g.size;

    // --- Balas ---
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (!g.bullets[i].active) continue;
        g.bullets[i].pos.x += g.bullets[i].vel.x * dt;
        if (g.bullets[i].pos.x < 0 || g.bullets[i].pos.x > GAME_W)
            g.bullets[i].active = false;
    }

    // --- Dibujar juego + HUD en textura 640x360 ---
    BeginTextureMode(screen);
        ClearBackground(BLACK);
        DrawRectangle(0, GAME_H - g.size, GAME_W, g.size, DARKBROWN);
        DrawRectangle((int)g.pos.x, (int)g.pos.y, g.size, g.size, RED);
        for (int i = 0; i < MAX_BULLETS; i++) {
            if (!g.bullets[i].active) continue;
            DrawCircle((int)g.bullets[i].pos.x, (int)g.bullets[i].pos.y, 4, YELLOW);
        }
        DrawTextEx(font, TextFormat("FPS %d", GetFPS()), (Vector2){4, 4}, 8, 1, WHITE);
        if (IsGamepadAvailable(0))
            DrawTextEx(font, TextFormat("PAD: %s", GetGamepadName(0)), (Vector2){4, 16}, 8, 1, GREEN);
        else
            DrawTextEx(font, "A/D MOVE  SPC JUMP  CTRL FIRE", (Vector2){4, 16}, 8, 1, YELLOW);
    EndTextureMode();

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
    InitWindow(GAME_W, GAME_H, "Cubo - Gamepad 2D");
#else
    int displayW = GAME_W, displayH = GAME_H;
    FILE *fbsize = fopen("/sys/class/graphics/fb0/virtual_size", "r");
    if (fbsize) { fscanf(fbsize, "%d,%d", &displayW, &displayH); fclose(fbsize); }
    // Limitar a 1080p: la Pi no puede con 4K60, la tele escala internamente
    if (displayW > 1920) { displayW = 1920; displayH = 1080; }
    InitWindow(displayW, displayH, "Cubo - Gamepad 2D");
    ToggleFullscreen();
#endif
    InitAudioDevice();

    screen = LoadRenderTexture(GAME_W, GAME_H);
    SetTextureFilter(screen.texture, TEXTURE_FILTER_POINT);
    font = LoadFontEx("resources/PressStart2P.ttf", 8, NULL, 0);
    SetTextureFilter(font.texture, TEXTURE_FILTER_POINT);

    g.size      = 30;
    g.floor_y   = GAME_H - g.size * 2;
    g.pos       = (Vector2){ GAME_W / 2.0f, g.floor_y };
    g.speed     = 200.0f;
    g.gravity   = 900.0f;
    g.jumpForce = 350.0f;
    g.onGround  = true;
    g.facing    = 1;

    g.music    = LoadMusicStream("resources/country.mp3");
    g.shootSfx = LoadSound("resources/coin.wav");
    SetMusicVolume(g.music, 1.0f);
    PlayMusicStream(g.music);

#if !defined(PLATFORM_WEB)
    SetTargetFPS(60);
#endif

#if defined(PLATFORM_WEB)
    emscripten_set_main_loop(UpdateFrame, 0, 1);
#else
    while (!WindowShouldClose())
        UpdateFrame();

    UnloadFont(font);
    UnloadRenderTexture(screen);
    UnloadMusicStream(g.music);
    UnloadSound(g.shootSfx);
    CloseAudioDevice();
    CloseWindow();
#endif

    return 0;
}
