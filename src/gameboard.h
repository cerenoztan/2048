#pragma once

class GameBoard
{
public:
    GameBoard();

    int getCell(int row, int col) const;
    bool moveLeft();
    bool moveRight();

private:
    int board[4][4];

    void clearBoard();
    void addRandomTile();


    void slideRowLeft(int row);
    void mergeRowLeft(int row);

    void slideRowRight(int row);
    void mergeRowRight(int row);
};