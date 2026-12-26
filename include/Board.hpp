#pragma once

class Board {
    private:
        char board[3][3];
    public:
        Board(); 
        void setCell(int x, int y, char shape);
        char getCell(int x, int y) const;
        void clear();
};