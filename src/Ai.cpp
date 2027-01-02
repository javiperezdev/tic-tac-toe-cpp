#include "../include/Ai.hpp"
#include <cstdlib>
#include <iostream>

Ai::Ai() {}

void Ai::play(Board& board) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if(board.setCell(i, j, 'O')) {
                if (board.checkGameOver() == 'O') {
                    std::cout << "I am going to place O in " << i << ", " << j << " and win the human!" << '\n';
                    board.addMove();
                    return;
                }
                board.forceSetCell(i, j, ' ');
            }

            if(board.setCell(i, j, 'X')) {
                if (board.checkGameOver() == 'X') {
                    std::cout << "Human won if he places X in " << i << ", " << j << ". So I will place 'O' in that position!" << '\n';
                    board.forceSetCell(i, j, 'O');
                    board.addMove();
                    return;
                }
                
                board.forceSetCell(i, j, ' ');
            }
        }
    }

    std::cout << "I haven't found any critical play. So I will just set 'O' in a random position" << '\n';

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
