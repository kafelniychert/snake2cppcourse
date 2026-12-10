#ifndef BOARD_H
#define BOARD_H


class Board {
public:
    Board();
private:
    int cell_[8][8];
    bool onBoard(int rank, int file) const;
};

#endif
