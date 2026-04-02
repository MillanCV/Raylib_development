#include "raylib.h"
#include <string.h>

#ifdef PLATFORM_WEB
#include <emscripten/emscripten.h>
#endif

#define COLS 200
#define ROWS 112
#define TARGET_FPS 60

static int current[ROWS][COLS];
static int next[ROWS][COLS];
static int cell_w, cell_h;
static int paused = 0;

void randomize() {
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            current[r][c] = (GetRandomValue(0, 3) == 0) ? 1 : 0;
}

void step() {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            int neighbors = 0;
            for (int dr = -1; dr <= 1; dr++)
                for (int dc = -1; dc <= 1; dc++) {
                    if (dr == 0 && dc == 0) continue;
                    int nr = (r + dr + ROWS) % ROWS;
                    int nc = (c + dc + COLS) % COLS;
                    neighbors += current[nr][nc];
                }
            int alive = current[r][c];
            if (alive)
                next[r][c] = (neighbors == 2 || neighbors == 3) ? 1 : 0;
            else
                next[r][c] = (neighbors == 3) ? 1 : 0;
        }
    }
    memcpy(current, next, sizeof(current));
}

void loop_frame() {
    if (IsKeyPressed(KEY_R)) randomize();
    if (IsKeyPressed(KEY_SPACE)) {
        paused = !paused;
        SetTargetFPS(paused ? 0 : TARGET_FPS);
    }

    if (!paused) step();

    BeginDrawing();
        ClearBackground(BLACK);
        for (int r = 0; r < ROWS; r++)
            for (int c = 0; c < COLS; c++)
                if (current[r][c])
                    DrawRectangle(c * cell_w, r * cell_h, cell_w - 1, cell_h - 1, GREEN);
        DrawFPS(10, 10);
    EndDrawing();
}

int main() {
    SetConfigFlags(FLAG_VSYNC_HINT);
    InitWindow(1920, 1080, "Game of Life");
    SetTargetFPS(TARGET_FPS);

    cell_w = GetScreenWidth()  / COLS;
    cell_h = GetScreenHeight() / ROWS;

    SetRandomSeed((unsigned int)(GetTime() * 1000));
    randomize();

#ifdef PLATFORM_WEB
    emscripten_set_main_loop(loop_frame, 0, 1);
#else
    while (!WindowShouldClose()) loop_frame();
    CloseWindow();
#endif

    return 0;
}
