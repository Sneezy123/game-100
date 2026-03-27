// Main function
#include <stdbool.h>
#include <stdlib.h>

#include "levelFn.c"
#include "raylib.h"

int main(void) {
    setup();
    Font FONT = LoadFontEx("/usr/share/fonts/noto/NotoSans-Bold.ttf", 64, NULL, 0);

    struct Ball ball = {.position = (Vector2){(int)(SCREEN_WIDTH / 2), (int)(SCREEN_HEIGHT / 2)}, .velocity = (Vector2){0, 0}, .radius = 50};

    Rectangle goal = (Rectangle){SCREEN_WIDTH - 100, SCREEN_HEIGHT - 10, 10, 10};

    int win = 0;
    while (!WindowShouldClose()) {
        float frameTime = GetFrameTime();
        accu += frameTime;

        const char* fpsText = TextFormat("FPS: %i", GetFPS());
        Vector2 sideForce = (Vector2){0.0f, 0.0f};

        if (IsKeyDown(KEY_LEFT))
            sideForce.x = -100.0f;
        else if (IsKeyDown(KEY_RIGHT))
            sideForce.x = 100.0f;

        while (accu >= (1.0f / 240.0f)) {
            handleBall(&ball, sideForce);
            win = checkWin(goal, ball);
            accu -= (1.0f / 240.0f);
        }
        BeginDrawing();
        ClearBackground(RAYWHITE);
        if (!win) {
            create_level(9, 6, "Level 1", "Use the left and right arrow keys to move", FONT, 64, LIGHTGRAY, GRAY);
            drawBall(&ball, RED, GetColor(0xea6f79ff), 5);
            drawGoal(goal, BLACK, FONT);
        } else {
            ball.velocity = (Vector2){0, 0};
            create_level(9, 6, "Level 1 completed!", "", FONT, 64, LIGHTGRAY, GRAY);
        }
        DrawTextEx(FONT, fpsText, (Vector2){0.0f, 0.0f}, 16, 1, GRAY);
        EndDrawing();
    }

    UnloadFont(FONT);
    CloseWindow();

    return EXIT_SUCCESS;
}
