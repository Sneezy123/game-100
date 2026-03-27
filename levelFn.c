#include <raylib.h>
#include <stdlib.h>

#include "gameHelper.c"

// Struct descriptions

struct Ball {
    Vector2 position;
    Vector2 velocity;
    Vector2 accelaration;
    int radius;
};

// Function declarations
int create_level(int gridSizeX, int gridSizeY, char* title, char* description, Font font, int fontSize, Color gridColor, Color fontColor);

int handleBall(struct Ball* ball, Vector2 additionalForces);

int drawBall(struct Ball* ball, Color fillColor, Color strokeColor, int strokeWidth);

int drawGoal(struct Rectangle goal, Color color, Font font);

int checkWin(struct Rectangle goal, struct Ball ball);

// Implementations

int drawGrid(int lineCountX, int lineCountY, Color color) {
    int stepX = GetScreenWidth() / (lineCountX + 1);
    int stepY = GetScreenHeight() / (lineCountY + 1);
    for (int i = 0; i < lineCountY + 1; i++) {
        DrawLine(0, stepY * i, GetScreenWidth(), stepY * i, color);
    }

    for (int i = 0; i < lineCountX + 1; i++) {
        DrawLine(stepX * i, 0, stepX * i, GetScreenHeight(), color);
    }
    return EXIT_SUCCESS;
}

int create_level(int gridSizeX, int gridSizeY, char* title, char* description, Font font, int fontSize, Color gridColor, Color fontColor) {
    drawGrid(gridSizeX, gridSizeY, gridColor);

    // Draw Text centered
    Vector2 textSize = MeasureTextEx(font, title, fontSize, 1);
    Vector2 descriptionSize = MeasureTextEx(font, description, (int)(fontSize / 2), 1);
    DrawTextEx(font, title, (Vector2){(float)GetScreenWidth() / 2 - textSize.x / 2, (float)GetScreenHeight() / 2 - textSize.y / 2}, fontSize, 1,
               fontColor);
    DrawTextEx(font, description,
               (Vector2){(float)GetScreenWidth() / 2 - descriptionSize.x / 2, (float)GetScreenHeight() / 2 - descriptionSize.y / 2 + fontSize},
               (int)(fontSize / 2), 1, fontColor);

    return EXIT_SUCCESS;
}

int handleBall(struct Ball* ball, Vector2 additionalForces) {
    float Dt = (1.0f / 240.0f);

    // Verlet integrator to more accurately calculate acceleration, velocity and
    // position of the ball.
    float _accX = additionalForces.x;
    float _accY = GRAVITY + additionalForces.y;
    Vector2 acceleration = (Vector2){_accX, _accY};

    ball->position.x += ball->velocity.x * Dt + 0.5f * ball->accelaration.x * Dt * Dt;
    ball->position.y += ball->velocity.y * Dt + 0.5f * ball->accelaration.y * Dt * Dt;

    ball->velocity.y += 0.5f * (ball->accelaration.y + acceleration.y) * Dt;
    ball->velocity.x += 0.5f * (ball->accelaration.x + acceleration.x) * Dt;

    ball->accelaration = acceleration;

    // Handle floor bouncing
    float floorY = SCREEN_HEIGHT - ball->radius;
    if (ball->position.y >= floorY) {
        ball->velocity.y *= -1;
        ball->position.y = SCREEN_HEIGHT - ball->radius;
    }

    // Handle wall bouncing
    float wallLeft = ball->radius;
    float wallRight = SCREEN_WIDTH - ball->radius;
    if (ball->position.x <= wallLeft || ball->position.x >= wallRight) {
        ball->velocity.x *= -1;
        if (ball->position.x <= wallLeft) ball->position.x = wallLeft;
        if (ball->position.x >= wallRight) ball->position.x = wallRight;
    }

    return EXIT_SUCCESS;
}

int drawBall(struct Ball* ball, Color fillColor, Color strokeColor, int strokeWidth) {
    DrawCircleV(ball->position, ball->radius + strokeWidth, strokeColor);
    DrawCircleV(ball->position, ball->radius, fillColor);
    return EXIT_SUCCESS;
}

int drawGoal(struct Rectangle goal, Color color, Font font) {
    DrawRectangleRec(goal, color);
    Vector2 measure = MeasureTextEx(font, "Move here", 32, 1);
    int centerX = goal.x + (int)(goal.width / 2);
    DrawTextEx(font, "Move here", (Vector2){centerX - measure.x / 2, goal.y - 40}, 32, 1, GRAY);
    return EXIT_SUCCESS;
}

int checkWin(struct Rectangle goal, struct Ball ball) {
    bool isColliding = CheckCollisionCircleRec(ball.position, ball.radius, goal);

    return isColliding;
}
