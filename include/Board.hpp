#pragma once

class Board {
    private:
        char board[3][3];
        int moves;
        bool gameOver;
    public:
        Board(); 
        bool setCell(int x, int y, char shape);
        void forceSetCell(int x, int y, char shape);
        char getCell(int x, int y) const;
        void clear();
        void addMove();
        int getMoves() const;
        bool isFull() const;
        bool isGameOver() const;
        void setGameOver();
        char checkGameOver();
};