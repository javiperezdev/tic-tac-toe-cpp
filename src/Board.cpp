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


