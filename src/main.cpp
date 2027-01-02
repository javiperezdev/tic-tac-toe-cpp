#include "raylib.h"
#include "../include/Board.hpp"
#include "../include/Ai.hpp"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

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

void setDialog(char context, char*& dialogTitle, char*& dialogMessage) {
    switch (context) {
    case 'X':
        dialogTitle = "Winner";
        dialogMessage = "You won!";
        break;
    case 'O':
        dialogTitle = "Loser"; 
        dialogMessage = "You lost to AI!";
        break;
    default:
        dialogTitle = "Draw";
        dialogMessage = "You drawn to AI!";
        break;
    }
}

int main() {
    InitWindow(600, 600, "Tic-Tac-Toe");
    SetTargetFPS(60);

    Board board = Board();
    Ai ai = Ai();

    Texture2D xTexture = LoadTexture("assets/x.png");
    Texture2D oTexture = LoadTexture("assets/o.png");
    
    bool dialogOpen = false;
    char* dialogTitle = "";
    char* dialogMessage = "";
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
                char context = board.checkGameOver();
                std::cout << "context after my move: " << context << '\n';
                if (context != ' ') {
                    setDialog(context, dialogTitle, dialogMessage);
                    dialogOpen = true;
                }
                else {
                    ai.play(board);
                    context = board.checkGameOver();
                    std::cout << "context after ai move: " << context << '\n';
                    if (context != ' ') {
                        setDialog(context, dialogTitle, dialogMessage);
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
