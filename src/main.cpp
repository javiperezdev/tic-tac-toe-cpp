#include "raylib.h"
#include "../include/Board.hpp"
#include <iostream>

int getCenteredDimension(int dimension) {
    switch (dimension) {
        case 0: 
            return 100;
        case 1:
            return 300;
        case 2: 
            return 500;
    }
}

int main() {
    InitWindow(600, 600, "Tic-Tac-Toe");
    SetTargetFPS(60);

    Board board = Board();

    while (!WindowShouldClose()) {
        Texture2D xTexture = LoadTexture("assets/x.png");
        Texture2D oTexture = LoadTexture("assets/o.png");

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            Vector2 mousePos = GetMousePosition();

            int col = (int)mousePos.x / 200; 
            int row = (int)mousePos.y / 200;
            
            if (board.getCell(col, row) == ' ') {
                board.setCell(col, row, 'X');
            }    

        }

        BeginDrawing();
        ClearBackground(WHITE);       
        DrawLine(0, 200, 600, 200, BLACK);
        DrawLine(0, 400, 600, 400, BLACK);
        DrawLine(200, 0, 200, 600, BLACK);
        DrawLine(400, 0, 400, 600, BLACK);

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board.getCell(i, j) == ' ') continue;

                int x = getCenteredDimension(i) - (xTexture.width / 2);
                int y = getCenteredDimension(j) - (xTexture.height / 2);


                if (board.getCell(i, j) == 'X') {
                    DrawTexture(xTexture, x, y, BLUE);
                }

                else {
                    DrawTexture(oTexture, x, y, RED);
                }   
            }
        }
        
        EndDrawing();
        UnloadTexture(xTexture);
        UnloadTexture(oTexture);
    }

    CloseWindow();
    return 0;
}
