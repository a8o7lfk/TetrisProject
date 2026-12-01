# Tetris w konsoli (C++)

Prosta konsolowa wersja Tetrisa napisana w C++ w ramach nauki programowania obiektowego. Projekt nie korzysta z żadnych zewnętrznych bibliotek graficznych (typu SFML czy ncurses) – cała plansza jest rysowana w terminalu za pomocą zwykłych znaków ASCII i kodów ANSI.

## Jak to wygląda w terminalu

Plansza ma wymiary 10x20, a poszczególne elementy są oznaczone tak:
* `#` – ramka planszy
* `@` – klocek, którym aktualnie sterujesz
* `X` – klocki, które już spadły i leżą na dole
* `.` – puste pole

## Sterowanie

Gra działa w trybie *raw* terminala (nie trzeba klikać Entera po każdym ruchu). Steruje się klasycznie na **małych literach**:
* `a` – ruch w lewo
* `d` – ruch w prawo
* `s` – przyspieszenie spadania
* `w` – obrót klocka o 90 stopni

## Wymagania i kompilacja

Projekt korzysta z biblioteki `<termios.h>` oraz `<fcntl.h>` do obsługi klawiatury bez blokowania pętli gry, więc **działa na Linuxie i macOS** (na Windowsie trzeba odpalić przez WSL).

Zakładając strukturę folderów zgodną z nagłówkami (`include/Entities/`), kompilacja przez `g++` wygląda tak:

```bash
g++ *.cpp -o tetris
./tetris