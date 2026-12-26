#include "raylib.h"

int main() {
    InitWindow(600, 600, "Tic-Tac-Toe");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(Color{255, 255, 255, 255});
        DrawLine(0, 200, 600, 200, BLACK);
        DrawLine(0, 400, 600, 400, BLACK);
        DrawLine(200, 0, 200, 600, BLACK);
        DrawLine(400, 0, 400, 600, BLACK);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
