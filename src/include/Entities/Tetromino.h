#pragma once

class Tetromino {
    protected:
        int x, y;
        int matrix[4][4];
    public:
        // metody 
        int getX() {
            return x;
        }

        int getY() {
            return y;
        }
        
        int getMatrix(int row, int col) {
            return matrix[row][col];
        }
        
        void move(int dx, int dy);
        virtual void rotate() = 0;

        Tetromino(int x = 3, int y = 0); // polozenie figury na BOARD
        virtual ~Tetromino() {} //polimorfizm      
};