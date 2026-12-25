#include "raylib.h"

int main() {
    InitWindow(600, 600, "Tic-Tac-Toe");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(Color{30, 30, 46, 255});
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
