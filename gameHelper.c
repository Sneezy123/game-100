#include <raylib.h>
#include <stdlib.h>

#include "constants.c"

float accu = 0.0f;
int setup() {
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Titel fuer das Fenster");
    SetTargetFPS(120);

    return 0;
}
