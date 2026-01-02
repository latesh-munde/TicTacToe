#include "stdafx.h"
#include "TicTacToe.h"

/*
 * Constructor
 * -----------
 * Sets up the main window properties,
 * initializes the UI, and starts a new game.
 */
TicTacToe::TicTacToe(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("Tic Tac Toe");
    setFixedSize(300, 420);

    setupUI();       // Build UI elements
    onResetClicked(); // Initialize game state
}

TicTacToe::~TicTacToe()
{
}


/*
 * setupUI()
 * ---------
 * Creates all visual components and layouts:
 *  - Title, status, and info labels
 *  - 3x3 game grid
 *  - Reset button
 */
void TicTacToe::setupUI()
{
    mCentralWidget = new QWidget(this);
    setCentralWidget(mCentralWidget);

    // Game title
    mTitleLabel = new QLabel("Tic Tac Toe", this);
    mTitleLabel->setAlignment(Qt::AlignCenter);
    mTitleLabel->setStyleSheet("font-size: 18px; font-weight: bold;");

    // Status label (turn / result)
    mStatusLabel = new QLabel("Player X's Turn", this);
    mStatusLabel->setAlignment(Qt::AlignCenter);
    mStatusLabel->setStyleSheet("font-size: 14px;");

    // Extra information label (optional use)
    mInfoLabel = new QLabel("X: 0 | O: 0", this);
    mInfoLabel->setAlignment(Qt::AlignCenter);
    mInfoLabel->setStyleSheet("font-size: 12px;");

    // Grid layout for game buttons
    mGridLayout = new QGridLayout();
    mGridLayout->setSpacing(5);

    QFont btnFont;
    btnFont.setPointSize(24);
    btnFont.setBold(true);

    // Create 9 buttons for the Tic Tac Toe grid
    for (int i = 0; i < 9; i++) {
        mButtons[i] = new QPushButton("", this);
        mButtons[i]->setFixedSize(80, 80);
        mButtons[i]->setFont(btnFont);

        int row = i / 3;
        int col = i % 3;
        mGridLayout->addWidget(mButtons[i], row, col);

        // Connect each button to the same slot
        connect(mButtons[i], &QPushButton::clicked,
            this, &TicTacToe::onCellClicked);
    }

    // Reset button
    mResetButton = new QPushButton("Reset Game", this);
    mResetButton->setFixedHeight(40);
    connect(mResetButton, &QPushButton::clicked,
        this, &TicTacToe::onResetClicked);

    // Main vertical layout
    mMainlLayout = new QVBoxLayout(mCentralWidget);
    mMainlLayout->addWidget(mTitleLabel);
    mMainlLayout->addWidget(mStatusLabel);
    mMainlLayout->addWidget(mInfoLabel);
    mMainlLayout->addSpacing(10);
    mMainlLayout->addLayout(mGridLayout);
    mMainlLayout->addSpacing(10);
    mMainlLayout->addWidget(mResetButton);
}


/*
 * onCellClicked()
 * ----------------
 * Handles a player's move:
 *  - Identifies clicked button
 *  - Updates board and UI
 *  - Checks win or draw
 *  - Switches player
 */
void TicTacToe::onCellClicked()
{
    if (mGameOver)
        return;

    QPushButton* clickedButton =
        qobject_cast<QPushButton*>(sender());

    if (!clickedButton)
        return;

    int index = -1;
    for (int i = 0; i < 9; i++) {
        if (mButtons[i] == clickedButton) {
            index = i;
            break;
        }
    }

    if (index == -1)
        return;

    clickedButton->setText(QString(mCurrentPlayer));
    clickedButton->setEnabled(false);
    mBoard[index] = mCurrentPlayer;

    if (checkWin(mCurrentPlayer)) {
        endGame(QString("Player %1 Wins!").arg(mCurrentPlayer));
        return;
    }

    if (checkDraw()) {
        endGame("It's a Draw!");
        return;
    }

    mCurrentPlayer = (mCurrentPlayer == 'X') ? 'O' : 'X';
    mStatusLabel->setText(QString("Player %1's Turn").arg(mCurrentPlayer));
}


/*
 * onResetClicked()
 * ----------------
 * Clears the board and resets all UI elements
 * to start a fresh game.
 */
void TicTacToe::onResetClicked()
{
    mCurrentPlayer = 'X';
    mGameOver = false;

    for (int i = 0; i < 9; i++) {
        mBoard[i] = ' ';
        mButtons[i]->setText("");
        mButtons[i]->setEnabled(true);
        mButtons[i]->setStyleSheet("");
    }

    mStatusLabel->setText("Player X's Turn");
}


/*
 * checkWin()
 * ----------
 * Checks all possible winning combinations.
 * Highlights winning cells if a win is detected.
 */
bool TicTacToe::checkWin(char player)
{
    static const int winPatterns[8][3] =
    {
        {0,1,2},{3,4,5},{6,7,8},
        {0,3,6},{1,4,7},{2,5,8},
        {0,4,8},{2,4,6}
    };

    for (const auto& pattern : winPatterns) {
        if (mBoard[pattern[0]] == player &&
            mBoard[pattern[1]] == player &&
            mBoard[pattern[2]] == player) {

            for (int i = 0; i < 3; i++)
                mButtons[pattern[i]]->setStyleSheet(
                    "background-color: lightgreen;");
            return true;
        }
    }
    return false;
}


/*
 * checkDraw()
 * -----------
 * Returns true if all cells are filled
 * and no player has won.
 */
bool TicTacToe::checkDraw()
{
    for (int i = 0; i < 9; i++) {
        if (mBoard[i] == ' ')
            return false;
    }
    return true;
}


/*
 * endGame()
 * ---------
 * Ends the game by disabling input
 * and showing the final message.
 */
void TicTacToe::endGame(const QString& message)
{
    mGameOver = true;
    mStatusLabel->setText(message);

    for (int i = 0; i < 9; i++)
        mButtons[i]->setEnabled(false);
}
