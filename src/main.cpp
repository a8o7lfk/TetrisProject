#include "include/Entities/Board.h"
#include "include/Entities/Shapes.h"

#include <iostream>
#include <cstdlib> // generatory radnomowych liczb na podstawie czasu
#include <ctime>
#include <thread> // sleep_for 
#include <chrono> // std::chrono::milliseconds 
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#include <cstdio>

int main() {
    srand(time(NULL)); // inicjalizacja generatora
    char button;

    Board board(10, 20); // stworzenie obiektu, board 10x20 
    Tetromino* currentPiece = new Zshape(); // stworzenie nowego wskaznika(currentPiece) typu Tetromino i wydzielenie pamieci

    std::cout << "\033[2J\033[H"; // oczyszczenie konsoli i przemieszczenie kursoru w lewy gorny rog 

    while (true) {
        if (board.isCollision(currentPiece, 0, 0)) {
            std::cout << "\033[2J"; 
            std::cout << "Game Over";
            delete currentPiece;
            break; 
        }

        board.draw(currentPiece);

        if (_kbhit())
            button = _getch();

        if (button == 'a') {
            if (!(board.isCollision(currentPiece, -1, 0)))
                currentPiece->move(-1, 0);
        }

        if (button == 'd') {
            if (!(board.isCollision(currentPiece, 1, 0)))
                currentPiece->move(1, 0);
        }

        if (button == 'w') {
            currentPiece->rotate();
            if (board.isCollision(currentPiece, 0, 0)) {
                currentPiece->rotate();
                currentPiece->rotate();
                currentPiece->rotate();
            }
        }
        if (button == 's') {
            if (!(board.isCollision(currentPiece, 0, 1)))
                currentPiece->move(0, 1);
        }

        if (!(board.isCollision(currentPiece, 0, 1))) {
            currentPiece->move(0, 1);
        } else {
            int r = std::rand() % 7;
            board.lockPiece(currentPiece);
            board.clearLines();
            delete currentPiece;
            if (r == 0) 
                currentPiece = new Tshape();
            else if (r == 1) 
                currentPiece = new Ishape();
            else if (r == 2) 
                currentPiece = new Lshape();
            else if (r == 3)
                currentPiece = new Jshape();
            else if (r == 4)
                currentPiece = new Oshape();
            else if (r == 5)
                currentPiece = new Sshape();
            else if (r == 6)
                currentPiece = new Zshape();
        }
        button = ' ';
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
}

