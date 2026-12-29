#include "raylib.h"
#include "../include/Board.hpp"
#include <cstdlib>

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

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

void play(Board& board) {
    bool isOSet = false;

    while (!isOSet) {
        int randomX = rand() % 3;
        int randomY = rand() % 3;

        if (board.setCell(randomX, randomY, 'O')){
            isOSet = true;
            board.addMove();
        }    
    }    
}

bool checkGameOver(Board& board, const char*& title, const char*& message) {
    int winningLines[8][3][2] = {
        {{0, 0}, {0, 1}, {0, 2}},
        {{1, 0}, {1, 1}, {1, 2}},
        {{2, 0}, {2, 1}, {2, 2}},

        {{0, 0}, {1, 0}, {2, 0}},
        {{0, 1}, {1, 1}, {2, 1}},
        {{0, 2}, {1, 2}, {2, 2}},

        {{0, 0}, {1, 1}, {2, 2}},
        {{0, 2}, {1, 1}, {2, 0}}
    };

    for (int i = 0; i < 8; i++) {
        int a1 = winningLines[i][0][0];
        int a2 = winningLines[i][0][1];

        int b1 = winningLines[i][1][0];
        int b2 = winningLines[i][1][1];

        int c1 = winningLines[i][2][0];
        int c2 = winningLines[i][2][1];

        char firstCell = board.getCell(a1, a2);

        if ((firstCell != ' ') &&
            (firstCell == board.getCell(b1, b2)) &&
            (firstCell == board.getCell(c1, c2))) {
            if (firstCell == 'X') {
                title = "Winner";
                message = "You won!";
            }
            else {
                title = "Loser";
                message = "AI won!";
            }
            return true;
        }
    }

    if (board.isFull()) {
        title = "Draw";
        message = "Drawn against AI!";
        return true;
    }

    return false;
}

int main() {
    InitWindow(600, 600, "Tic-Tac-Toe");
    SetTargetFPS(60);

    Board board = Board();
    Texture2D xTexture = LoadTexture("assets/x.png");
    Texture2D oTexture = LoadTexture("assets/o.png");
    bool dialogOpen = false;
    const char* dialogTitle = "";
    const char* dialogMessage = "";
    int dialogOption = -1;

    while (!board.isGameOver() && !WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(WHITE);       
        DrawLine(0, 200, 600, 200, BLACK);
        DrawLine(0, 400, 600, 400, BLACK);
        DrawLine(200, 0, 200, 600, BLACK);
        DrawLine(400, 0, 400, 600, BLACK);

        if (!dialogOpen && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            Vector2 mousePos = GetMousePosition();

            int x = (int)mousePos.x / 200; 
            int y = (int)mousePos.y / 200;
            
            if (board.setCell(x, y, 'X')) {
                board.addMove();
                if (checkGameOver(board, dialogTitle, dialogMessage)) {
                    dialogOpen = true;
                }
                else {
                    play(board);
                    if (checkGameOver(board, dialogTitle, dialogMessage)) {
                        dialogOpen = true;
                    }
                }
            }    
        }

        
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

        if (dialogOpen) {
            DrawRectangle(0, 0, 600, 600, Fade(BLACK, 0.35f));
            GuiMessageBox(
                (Rectangle){ 150, 225, 300, 150 },
                dialogTitle,
                dialogMessage,
                "Play again;Exit",
                &dialogOption
            );

            if (dialogOption != -1) {
                if (dialogOption == 1) {
                    board.clear();
                    dialogOpen = false;
                }
                else {
                    board.setGameOver();
                }
                dialogOption = -1;
            }
        }
        
        EndDrawing();
        
    }

    UnloadTexture(xTexture);
    UnloadTexture(oTexture);
    CloseWindow();
    return 0;
}
