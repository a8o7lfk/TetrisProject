```mermaid
classDiagram
    class Shapes {
        <<enumeration>>
        I
        O
        T
        S
        Z
        J
        L
    }

    class Tetromino {
        -int matrix[4][4]
        -int x
        -int y
        +getX() int
        +getY() int
        +getMatrix(int row, int col) int
        +move(int dx, int dy) void
        +rotate() void
        
    }

    class Board {
        -int width
        -int height
        -int** grid
        +isCollision(Tetromino* piece, int dx, int dy) bool
        +lockPiece(Tetromino* piece) void
        +clearLines() void
    }

    Tetromino ..> Shapes : używa
    Board ..> Tetromino : sprawdza kolizje
```