#include "../include/Board.hpp"
#include <stdexcept>

Board::Board() {
    clear();
}  

bool Board::setCell(int x, int y, char shape) {
    if (x >= 3 || x < 0 || y >= 3 || y < 0) {
        throw std::out_of_range("The position accesed is not valid!");
    }
    if (getCell(x, y) == ' ') {
        board[x][y] = shape;
        return true;
    }    
    return false;
}

void Board::forceSetCell(int x, int y, char shape) {
    if (x >= 3 || x < 0 || y >= 3 || y < 0) {
        throw std::out_of_range("The position accesed is not valid!");
    }

    board[x][y] = shape;
}

char Board::getCell(int x, int y) const {
    if (x >= 3 || x < 0 || y >= 3 || y < 0) {
        throw std::out_of_range("The position accesed is not valid!");
    }
    
    return board[x][y];
}

void Board::clear() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = ' ';
        }
    }

    gameOver = false;
    moves = 0;
}

void Board::addMove() {
    moves++;
}

int Board::getMoves() const {
    return moves;
}

bool Board::isFull() const {
    return (getMoves() >= 9);
}

bool Board::isGameOver() const {
    return gameOver;
}

void Board::setGameOver() {
    gameOver = true;
}

char Board::checkGameOver() {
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

        char firstCell = getCell(a1, a2);

        if ((firstCell != ' ') &&
            (firstCell == getCell(b1, b2)) &&
            (firstCell == getCell(c1, c2))) {
            if (firstCell == 'X') {
                return 'X';
            }
            else {
                return 'O';
            }
        }
    }

    if (isFull()) {
        return 'D';
    }

    return ' ';
}


