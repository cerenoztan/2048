#include "gameboard.h"
#include <cstdlib>
#include <ctime>

GameBoard::GameBoard()
{
    //makes random tile positions different each game
    std::srand(std::time(nullptr));

    score = 0;
    bestScore = 0;


    clearBoard();

    //start of the game 
    //2 random tiles get the value 2
    addRandomTile();
    addRandomTile();
}

void GameBoard::clearBoard()
{
    for (int row = 0; row < 4; row++)
    {
        for (int col = 0; col < 4; col++)
        {
            board[row][col] = 0;
        }
    }
}

void GameBoard::addRandomTile()
{
    int emptyCells[16][2];
    int emptyCount = 0;

    for (int row = 0; row < 4; row++)
    {
        for (int col = 0; col < 4; col++)
        {
            if (board[row][col] == 0)
            {
                //the row and column information of empty cell
                emptyCells[emptyCount][0] = row;
                emptyCells[emptyCount][1] = col;
                emptyCount++;
            }
        }
    }

    if (emptyCount == 0)
    {
        
        return;//no tile added
    }
    
    int randomIndex = std::rand() % emptyCount;

    int row = emptyCells[randomIndex][0];
    int col = emptyCells[randomIndex][1];

    board[row][col] = 2;
}

int GameBoard::getCell(int row, int col) const
{
    return board[row][col];
}

//bool to know if successful movement or not
bool GameBoard::moveLeft()
{
    saveState();

    int oldBoard[4][4];

    //the coordinates of the old board
    for (int row = 0; row < 4; row++)
    {
        for (int col = 0; col < 4; col++)
        {
            oldBoard[row][col] = board[row][col];
        }
    }


    for (int row = 0; row < 4; row++)
    {
    
        slideRowLeft(row);
        //adds neighbour pairs that are equal 
        mergeRowLeft(row);
        slideRowLeft(row);
    }

    bool changed = false;

    //comparing new and old board
    for (int row = 0; row < 4; row++)
    {
        for (int col = 0; col < 4; col++)
        {
            if (oldBoard[row][col] != board[row][col])
            {
                changed = true;
            }
        }
    }
    //adding tile only for the successful movement
    if (changed)
    {
        addRandomTile();
    }

    return changed;
}

void GameBoard::slideRowLeft(int row)
{
    //temporary row
    int temp[4] = {0, 0, 0, 0};

    int index = 0;

    for (int col = 0; col < 4; col++)
    {
        //only for the cells that are not empty
        if (board[row][col] != 0)
        {
            temp[index] = board[row][col];
            index++;
        }
    }

    for (int col = 0; col < 4; col++)
    {
        //writing new row to the board
        board[row][col] = temp[col];
    }
}

void GameBoard::mergeRowLeft(int row)
{
    for (int col = 0; col < 3; col++)
    {
        if (board[row][col] != 0 &&
            board[row][col] == board[row][col + 1])
        {
            //multiplying left tile value by 2 
            board[row][col] *= 2;
            score += board[row][col];

            if (score > bestScore)
            {
                bestScore = score;
            }

            //deleting the right tile by setting it to 0
            board[row][col + 1] = 0;
        }
    }
}


void GameBoard::slideRowRight(int row)
{
    int temp[4] = {0, 0, 0, 0};

    int index = 3;

    for (int col = 3; col >= 0; col--)
    {
        if (board[row][col] != 0)
        {
            temp[index] = board[row][col];
            index--;
        }
    }

    for (int col = 0; col < 4; col++)
    {
        board[row][col] = temp[col];
    }
}

void GameBoard::mergeRowRight(int row)
{
    for (int col = 3; col > 0; col--)
    {
        if (board[row][col] != 0 &&
            board[row][col] == board[row][col - 1])
        {
            board[row][col] *= 2;
            score += board[row][col];
            if (score > bestScore)
            {
                bestScore = score;
            }
            board[row][col - 1] = 0;
        }
    }
}

bool GameBoard::moveRight()
{
    saveState();

    int oldBoard[4][4];

    for (int row = 0; row < 4; row++)
    {
        for (int col = 0; col < 4; col++)
        {
            oldBoard[row][col] = board[row][col];
        }
    }

    for (int row = 0; row < 4; row++)
    {
        slideRowRight(row);
        mergeRowRight(row);
        slideRowRight(row);
    }

    bool changed = false;

    for (int row = 0; row < 4; row++)
    {
        for (int col = 0; col < 4; col++)
        {
            if (oldBoard[row][col] != board[row][col])
            {
                changed = true;
            }
        }
    }

    if (changed)
    {
        addRandomTile();
    }

    return changed;
}

void GameBoard::slideColumnUp(int col)
{
    int temp[4] = {0, 0, 0, 0};

    int index = 0;

    for (int row = 0; row < 4; row++)
    {
        if (board[row][col] != 0)
        {
            temp[index] = board[row][col];
            index++;
        }
    }

    for (int row = 0; row < 4; row++)
    {
        board[row][col] = temp[row];
    }
}

void GameBoard::mergeColumnUp(int col)
{
    for (int row = 0; row < 3; row++)
    {
        if (board[row][col] != 0 &&
            board[row][col] == board[row + 1][col])
        {
            board[row][col] *= 2;
            score += board[row][col];
            if (score > bestScore)
            {
                bestScore = score;
            }
            board[row + 1][col] = 0;
        }
    }
}
bool GameBoard::moveUp()
{
    saveState();

    int oldBoard[4][4];

    for (int row = 0; row < 4; row++)
    {
        for (int col = 0; col < 4; col++)
        {
            oldBoard[row][col] = board[row][col];
        }
    }

    for (int col = 0; col < 4; col++)
    {
        slideColumnUp(col);
        mergeColumnUp(col);
        slideColumnUp(col);
    }

    bool changed = false;

    for (int row = 0; row < 4; row++)
    {
        for (int col = 0; col < 4; col++)
        {
            if (oldBoard[row][col] != board[row][col])
            {
                changed = true;
            }
        }
    }

    if (changed)
    {
        addRandomTile();
    }

    return changed;
}

void GameBoard::slideColumnDown(int col)
{
    int temp[4] = {0, 0, 0, 0};

    int index = 3;

    for (int row = 3; row >= 0; row--)
    {
        if (board[row][col] != 0)
        {
            temp[index] = board[row][col];
            index--;
        }
    }

    for (int row = 0; row < 4; row++)
    {
        board[row][col] = temp[row];
    }
}

void GameBoard::mergeColumnDown(int col)
{
    for (int row = 3; row > 0; row--)
    {
        if (board[row][col] != 0 &&
            board[row][col] == board[row - 1][col])
        {
            board[row][col] *= 2;
            score += board[row][col];
            if (score > bestScore)
            {
                bestScore = score;
            }
            board[row - 1][col] = 0;
        }
    }
}
bool GameBoard::moveDown()
{
    saveState();

    int oldBoard[4][4];

    for (int row = 0; row < 4; row++)
    {
        for (int col = 0; col < 4; col++)
        {
            oldBoard[row][col] = board[row][col];
        }
    }

    for (int col = 0; col < 4; col++)
    {
        slideColumnDown(col);
        mergeColumnDown(col);
        slideColumnDown(col);
    }

    bool changed = false;

    for (int row = 0; row < 4; row++)
    {
        for (int col = 0; col < 4; col++)
        {
            if (oldBoard[row][col] != board[row][col])
            {
                changed = true;
            }
        }
    }

    if (changed)
    {
        addRandomTile();
    }

    return changed;
}

int GameBoard::getScore() const
{
    return score;
}


bool GameBoard::isGameOver() const
{
    for (int row = 0; row < 4; row++)
    {
        for (int col = 0; col < 4; col++)
        {
            if (board[row][col] == 0)
            {
                return false;
            }
        }
    }

    //same side tiles mean a move is still possible
    for (int row = 0; row < 4; row++)
    {
        for (int col = 0; col < 3; col++)
        {
            if (board[row][col] == board[row][col + 1])
            {
                return false;
            }
        }
    }

    for (int col = 0; col < 4; col++)
    {
        for (int row = 0; row < 3; row++)
        {
            if (board[row][col] == board[row + 1][col])
            {
                return false;
            }
        }
    }

    return true;
}

void GameBoard::reset()
{
    //starts a new game but keeps best score
    score = 0;
    history.clear();

    clearBoard();

    addRandomTile();
    addRandomTile();
}

bool GameBoard::hasWon() const
{
    for (int row = 0; row < 4; row++)
    {
        for (int col = 0; col < 4; col++)
        {
            if (board[row][col] == 2048)
            {
                return true;
            }
        }
    }

    return false;
}

int GameBoard::getBestScore() const
{
    return bestScore;
}

void GameBoard::saveState()
{
    BoardState state;

    //copies the current board for undo
    for (int row = 0; row < 4; row++)
    {
        for (int col = 0; col < 4; col++)
        {
            state.board[row][col] = board[row][col];
        }
    }

    state.score = score;

    history.push_back(state);
}

bool GameBoard::undo()
{
    if (history.empty())
    {
        return false;
    }

    //gets the last saved board
    BoardState lastState = history.back();

    for (int row = 0; row < 4; row++)
    {
        for (int col = 0; col < 4; col++)
        {
            board[row][col] = lastState.board[row][col];
        }
    }

    score = lastState.score;

    history.pop_back();

    return true;
}