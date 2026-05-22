#include "mainwindow.h"

#include <QGridLayout>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QPushButton>
#include <QString>
#include <QVBoxLayout>
#include <QFont>
#include <QWidget>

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

MainWindow::MainWindow(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle("2048");
    resize(430, 560);

    setStyleSheet("background-color: #faf8ef;");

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

    auto *scoreLabel = new QLabel("SCORE\n0", this);
    scoreLabel->setAlignment(Qt::AlignCenter);
    scoreLabel->setFixedSize(70, 50);
    scoreLabel->setStyleSheet(
        "background-color: #bbada0;"
        "color: white;"
        "border-radius: 6px;"
        "font-weight: bold;"
    );

    auto *bestLabel = new QLabel("BEST\n0", this);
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

    if (event->key() == Qt::Key_Left || event->key() == Qt::Key_A)
    {
        moved = gameBoard.moveLeft();
    }
    else if (event->key() == Qt::Key_Right || event->key() == Qt::Key_D)
    {
        moved = gameBoard.moveRight();
    }

    if (moved)
    {
        updateBoardDisplay();
    }
}

void MainWindow::updateBoardDisplay()
{
    for (int row = 0; row < 4; row++)
    {
        for (int col = 0; col < 4; col++)
        {
            int value = gameBoard.getCell(row, col);

            if (value == 0)
            {
                cells[row][col]->setText("");
            }
            else
            {
                cells[row][col]->setText(QString::number(value));
            }

            QString textColor = value <= 4 ? "#776e65" : "#f9f6f2";

            cells[row][col]->setStyleSheet(
                "background-color: " + getTileColor(value) + ";"
                "border-radius: 6px;"
                "color: " + textColor + ";"
            );
        }
    }
}