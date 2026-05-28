#include "mainwindow.h"
#include <QVector>
#include <cstdlib>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QPushButton>
#include <QString>
#include <QVBoxLayout>
#include <QFont>
#include <QWidget>
#include <QMessageBox>



QString getTileColor(int value)
{
    if (value == 0) return "#cdc1b4";
    if (value == 2) return "#eee4da";
    if (value == 4) return "#ede0c8";
    if (value == 8) return "#f2b179";
    if (value == 16) return "#f59563";
    if (value == 32) return "#f67c5f";
    if (value == 64) return "#f65e3b";
    if (value == 128) return "#edcf72";
    if (value == 256) return "#edcc61";
    if (value == 512) return "#edc850";
    if (value == 1024) return "#edc53f";
    if (value == 2048) return "#edc22e";

    return "#3c3a32";
}

MainWindow::MainWindow(QWidget *parent): QWidget(parent){

    setWindowTitle("2048");
    resize(430, 560);

    setStyleSheet("background-color: #faf8ef;");

    gameEnded = false;
    hardMode = false;

    hardTimer = new QTimer(this);
    hardTimer->setInterval(5000);

    connect(hardTimer, &QTimer::timeout, this, &MainWindow::makeRandomMove);

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(30, 25, 30, 25);
    mainLayout->setSpacing(12);

    auto *topLayout = new QHBoxLayout();

    auto *titleLabel = new QLabel("2048", this);

    QFont titleFont;
    titleFont.setPointSize(30);
    titleFont.setBold(true);

    titleLabel->setFont(titleFont);
    titleLabel->setStyleSheet("color: #776e65;");

    scoreLabel = new QLabel("SCORE\n0", this);
    scoreLabel->setAlignment(Qt::AlignCenter);
    scoreLabel->setFixedSize(70, 50);
    scoreLabel->setStyleSheet(
        "background-color: #bbada0;"
        "color: white;"
        "border-radius: 6px;"
        "font-weight: bold;"
    );

    bestLabel = new QLabel("BEST\n0", this);
    bestLabel->setAlignment(Qt::AlignCenter);
    bestLabel->setFixedSize(70, 50);
    bestLabel->setStyleSheet(
        "background-color: #bbada0;"
        "color: white;"
        "border-radius: 6px;"
        "font-weight: bold;"
    );

    topLayout->addWidget(titleLabel);
    topLayout->addStretch();
    topLayout->addWidget(scoreLabel);
    topLayout->addWidget(bestLabel);

    mainLayout->addLayout(topLayout);

    auto *subtitle = new QLabel("Join the tiles, get to 2048!", this);
    subtitle->setStyleSheet("color: #776e65;");
    mainLayout->addWidget(subtitle);

    auto *modeLayout = new QHBoxLayout();

    auto *normalButton = new QPushButton("Normal", this);
    auto *unlimitedButton = new QPushButton("Unlimited", this);
    auto *hardButton = new QPushButton("Hard", this);

    modeLayout->addWidget(normalButton);
    modeLayout->addWidget(unlimitedButton);
    modeLayout->addWidget(hardButton);
    modeLayout->addStretch();

    mainLayout->addLayout(modeLayout);

    auto *controlLayout = new QHBoxLayout();

    auto *undoButton = new QPushButton("↶ Undo (U)", this);
    auto *restartButton = new QPushButton("↻ Restart (R)", this);

    controlLayout->addWidget(undoButton);
    controlLayout->addWidget(restartButton);
    controlLayout->addStretch();

    mainLayout->addLayout(controlLayout);

    //restart makes a fresh board
    connect(restartButton, &QPushButton::clicked, this, [this]() {
        gameBoard.reset();
        gameEnded = false;
        updateBoardDisplay();
        restartTimer();
    });

    //undo goes back one move
    connect(undoButton, &QPushButton::clicked, this, [this]() {
        if (gameBoard.undo())
        {
            updateBoardDisplay();
        }
    });

    connect(hardButton, &QPushButton::clicked, this, [this]() {
        hardMode = true;
        gameEnded = false;
        restartTimer();
    });

    connect(normalButton, &QPushButton::clicked, this, [this]() {
        hardMode = false;
        hardTimer->stop();
    });

    connect(unlimitedButton, &QPushButton::clicked, this, [this]() {
        hardMode = false;
        hardTimer->stop();
    });



    QString buttonStyle =
        "QPushButton {"
        "background-color: #8f7a66;"
        "color: white;"
        "border: none;"
        "border-radius: 5px;"
        "padding: 6px 10px;"
        "font-weight: bold;"
        "}";

    normalButton->setStyleSheet(buttonStyle);
    unlimitedButton->setStyleSheet(buttonStyle);
    hardButton->setStyleSheet(buttonStyle);
    undoButton->setStyleSheet(buttonStyle);
    restartButton->setStyleSheet(buttonStyle);

    QWidget *boardWidget = new QWidget(this);
    boardWidget->setFixedSize(360, 360);
    boardWidget->setStyleSheet(
        "background-color: #bbada0;"
        "border-radius: 8px;"
    );

    auto *gridLayout = new QGridLayout(boardWidget);
    gridLayout->setSpacing(8);
    gridLayout->setContentsMargins(8, 8, 8, 8);

    QFont cellFont;
    cellFont.setPointSize(24);
    cellFont.setBold(true);

    //builds the 4 by 4 tile grid
    for (int row = 0; row < 4; row++)
    {
        for (int col = 0; col < 4; col++)
        {
            QLabel *cell = new QLabel(boardWidget);

            cells[row][col] = cell;

            cell->setAlignment(Qt::AlignCenter);
            cell->setFixedSize(80, 80);
            cell->setFont(cellFont);

            gridLayout->addWidget(cell, row, col);
        }
    }

    mainLayout->addWidget(boardWidget, 0, Qt::AlignCenter);
    mainLayout->addStretch();

    updateBoardDisplay();
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    bool moved = false;

    //arrow keys and wasd use the same moves
    if (event->key() == Qt::Key_Left || event->key() == Qt::Key_A)
    {
        moved = gameBoard.moveLeft();
    }
    else if (event->key() == Qt::Key_Right || event->key() == Qt::Key_D)
    {
        moved = gameBoard.moveRight();
    }
    else if (event->key() == Qt::Key_Up || event->key() == Qt::Key_W)
    {
        moved = gameBoard.moveUp();
    }
    else if (event->key() == Qt::Key_Down || event->key() == Qt::Key_S)
    {
        moved = gameBoard.moveDown();
    }

    if (event->key() == Qt::Key_R)
    {
        gameBoard.reset();
        gameEnded = false;
        updateBoardDisplay();
        return;
    }

    if (gameEnded)
    {
        return;
    }

    if (event->key() == Qt::Key_U)
    {
        if (gameBoard.undo())
        {
            updateBoardDisplay();
        }

        return;
    }

    //show game result only after a real move
    if (moved)
    {
        updateBoardDisplay();
        checkGameState();
        restartTimer();
    }
}






void MainWindow::updateBoardDisplay()
{
    scoreLabel->setText("SCORE\n" + QString::number(gameBoard.getScore()));
    bestLabel->setText("BEST\n" + QString::number(gameBoard.getBestScore()));

    for (int row = 0; row < 4; row++)
    {
        for (int col = 0; col < 4; col++)
        {
            int value = gameBoard.getCell(row, col);

            if (value == 0)
            {
                //empty cells stay blank
                cells[row][col]->setText("");
            }
            else
            {
                cells[row][col]->setText(QString::number(value));
            }

            QString textColor = value <= 4 ? "#776e65" : "#f9f6f2";

            //small values need dark text for contrast
            cells[row][col]->setStyleSheet(
                "background-color: " + getTileColor(value) + ";"
                "border-radius: 6px;"
                "color: " + textColor + ";"
            );

 
        }
    }
}

void MainWindow::makeRandomMove()
{
    if (!hardMode || gameEnded)
    {
        return;
    }

    QVector<int> possibleMoves;

    GameBoard testLeft = gameBoard;
    if (testLeft.moveLeft()) possibleMoves.append(0);

    GameBoard testRight = gameBoard;
    if (testRight.moveRight()) possibleMoves.append(1);

    GameBoard testUp = gameBoard;
    if (testUp.moveUp()) possibleMoves.append(2);

    GameBoard testDown = gameBoard;
    if (testDown.moveDown()) possibleMoves.append(3);

    if (possibleMoves.isEmpty())
    {
        checkGameState();
        return;
    }

    int direction = possibleMoves[std::rand() % possibleMoves.size()];

    bool moved = false;

    if (direction == 0)
        moved = gameBoard.moveLeft();
    else if (direction == 1)
        moved = gameBoard.moveRight();
    else if (direction == 2)
        moved = gameBoard.moveUp();
    else if (direction == 3)
        moved = gameBoard.moveDown();

    if (moved)
    {
        updateBoardDisplay();
        checkGameState();
    }

    restartTimer();
}

void MainWindow::restartTimer()
{
    if (hardMode && !gameEnded)
    {
        hardTimer->start();
    }
    else
    {
        hardTimer->stop();
    }
}

void MainWindow::checkGameState()
{
    if (gameBoard.hasWon())
    {
        gameEnded = true;
        hardTimer->stop();
        QMessageBox::information(this, "You Win!", "You reached 2048!");
    }
    else if (gameBoard.isGameOver())
    {
        gameEnded = true;
        hardTimer->stop();
        QMessageBox::information(this, "Game Over", "No more moves available!");
    }
}