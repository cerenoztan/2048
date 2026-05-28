#pragma once

#include <QWidget>
#include <QLabel>
#include <QKeyEvent>
#include <QTimer>


#include "gameboard.h"

class MainWindow : public QWidget
{
public:
    explicit MainWindow(QWidget *parent = nullptr);

protected:
    void keyPressEvent(QKeyEvent *event) override;

private:
    GameBoard gameBoard;
    QLabel *cells[4][4];

    QLabel *scoreLabel;
    QLabel *bestLabel;

    bool gameEnded;

    void updateBoardDisplay();
    void makeRandomMove();
    void restartTimer();
    void checkGameState();
    bool hardMode;
    QTimer *hardTimer;
};
