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

struct termios orig_termios; // zapisujemy oryginalne ustawienia konsoli 
int orig_flags;

void enableRawMode() {
    tcgetattr(STDIN_FILENO, &orig_termios); // terminal control get attributes(czytaj ustawienia klawiatury a potem wklej ich do zmiennej orig_termios)
    struct termios raw = orig_termios; // kopia ustawien

    raw.c_lflag &= ~(ICANON | ECHO); // flagi odpowiadajace: ICANON(naciskanie enter), echo(litery nie wyswietlaja sie na ekranie)
    tcsetattr(STDIN_FILENO, TCSANOW, &raw); // uzywamy ustawienia ktore wlasnie skonfigurowalismy 

    orig_flags = fcntl(STDIN_FILENO, F_GETFL, 0); // analog _kbhit() ustawia ten tryb "nieblokujacy"
    fcntl(STDIN_FILENO, F_SETFL, orig_flags | O_NONBLOCK); // analog _kbhit()
}

void disableRawMode() {
    tcsetattr(STDIN_FILENO, TCSANOW, &orig_termios);
    fcntl(STDIN_FILENO, F_SETFL, orig_flags);
}

int main() {
    srand(time(NULL)); // inicjalizacja generatora liczb losowych
    char button = ' ';

    Board board(10, 20); // stworzenie obiektu, board 10x20 
    Tetromino* currentPiece = new Zshape(); // stworzenie nowego wskaznika(na figure) typu Tetromino i wydzielenie pamieci

    enableRawMode();
    std::cout << "\033[2J\033[H"; // oczyszczenie konsoli i przemieszczenie kursoru w lewy gorny rog 

    while (true) {
        if (board.isCollision(currentPiece, 0, 0)) {
            std::cout << "\033[2J\033[HGame Over\n";
            delete currentPiece;
            break; 
        }

        board.draw(currentPiece);

        int ch = getchar();
        if (ch != EOF) {
            button = static_cast<char>(ch);
        }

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
    disableRawMode();
    return 0;
}

