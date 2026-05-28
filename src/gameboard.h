#pragma once
#include <vector>


struct BoardState
{
    int board[4][4];
    int score;
};

class GameBoard
{
public:
    GameBoard();
    

    int getCell(int row, int col) const;
    bool moveLeft();
    bool moveRight();
    bool moveUp();
    bool moveDown();

    int getScore() const;

    bool isGameOver() const;
    bool hasWon() const;

    void reset();

    int getBestScore() const;

    bool undo();


    
private:
    int board[4][4];
    int score;
    int bestScore;

    //keeps old boards for undo
    std::vector<BoardState> history;

    //saves the board before a move
    void saveState();

    void clearBoard();
    void addRandomTile();


    void slideRowLeft(int row);
    void mergeRowLeft(int row);

    void slideRowRight(int row);
    void mergeRowRight(int row);

    void slideColumnUp(int col);
    void mergeColumnUp(int col);

    void slideColumnDown(int col);
    void mergeColumnDown(int col);

    
    
};