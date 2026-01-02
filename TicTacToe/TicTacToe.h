#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_TicTacToe.h"

/*
 * TicTacToe class
 * ----------------
 * This class represents the main window of the Tic Tac Toe game.
 * It handles:
 *  - UI creation
 *  - Game logic (turns, win, draw)
 *  - User interactions (button clicks, reset)
 */
class TicTacToe : public QMainWindow
{
    Q_OBJECT

public:
    // Constructor: initializes the window and UI
    TicTacToe(QWidget* parent = nullptr);

    // Destructor
    ~TicTacToe();

private:
    /*
     * setupUI()
     * ----------
     * Creates all UI components (labels, buttons, layouts)
     * and arranges them inside the main window.
     */
    void setupUI();

    /*
     * checkWin(player)
     * ----------------
     * Checks if the given player ('X' or 'O') has won the game.
     * Returns true if a winning pattern is found.
     */
    bool checkWin(char player);

    /*
     * checkDraw()
     * -----------
     * Checks if the board is full and no player has won.
     * Returns true if the game is a draw.
     */
    bool checkDraw();

    /*
     * endGame(message)
     * ----------------
     * Ends the game by disabling all buttons
     * and displaying the final result message.
     */
    void endGame(const QString& message);

private:
    // ---------- UI Labels ----------
    QLabel* mTitleLabel;   // Displays game title
    QLabel* mStatusLabel;  // Shows current turn or game result
    QLabel* mInfoLabel;    // Reserved for extra info (score, etc.)

    // ---------- Buttons ----------
    QPushButton* mButtons[9];  // 3x3 Tic Tac Toe grid buttons
    QPushButton* mResetButton; // Resets the game

    // ---------- Layouts ----------
    QWidget* mCentralWidget;   // Central widget of the window
    QVBoxLayout* mMainlLayout; // Main vertical layout
    QGridLayout* mGridLayout;  // Grid layout for game board

    // ---------- Game State ----------
    char mCurrentPlayer; // Stores current player ('X' or 'O')
    char mBoard[9];      // Internal board state
    bool mGameOver;      // Indicates if game has ended

private slots:
    /*
     * onCellClicked()
     * ---------------
     * Triggered when a grid button is clicked.
     * Handles move placement, win/draw checks,
     * and player switching.
     */
    void onCellClicked();

    /*
     * onResetClicked()
     * ----------------
     * Resets the board and game state to start a new game.
     */
    void onResetClicked();
};
