#include "Tetromino.h"
#pragma once

class Oshape : public Tetromino {
    public: 
        Oshape();
        void rotate() override; // <- override, zmienia metode w klasie pochodnej
};

class Ishape : public Tetromino {
    public: 
        Ishape();
        void rotate() override;
};

class Lshape : public Tetromino {
    public: 
        Lshape();
        void rotate() override;
};

class Jshape : public Tetromino {
    public: 
        Jshape();
        void rotate() override;
};

class Tshape: public Tetromino {
    public:
        Tshape();
        void rotate() override;
};

class Sshape: public Tetromino {
    public:
        Sshape();
        void rotate() override;
};

class Zshape: public Tetromino {
    public:
        Zshape();
        void rotate() override;
};