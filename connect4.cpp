// Connect 4 AI - Version 3 //

#include <iostream>
#include <vector>
#include <limits>
#include <thread>
#include <chrono>
#include <cstdint>
#include <algorithm>

using namespace std;

int turn = 0;

// Energy Matrix
const int energy[6][7] = {
    {3, 4, 5, 7, 5, 4, 3},
    {4, 6, 8, 10, 8, 6, 4},
    {5, 8, 11, 13, 11, 8, 5},
    {5, 8, 11, 13, 11, 8, 5},
    {4, 6, 8, 10, 8, 6, 4},
    {3, 4, 5, 7, 5, 4, 3}
};

void setupGame() {
    int turnChoice = -1;

    cout << "Please select your game piece.\n";
    cout << "0 = Player 0   1 = Player 1\n";

    while (true) {
        cout << "Enter your choice (0 or 1): ";

        if (cin >> turnChoice) {
            if (turnChoice == 0) {
                cout << "You have selected: Player 0. You will go first.\n";
                turn--;
                break;
            } else if (turnChoice == 1) {
                cout << "You have selected: Player 1. You will go second.\n";
                break;
            } else {
                cout << "Invalid option. Please select another game piece.\n";
            }
        } else {
            cout << "Invalid input. Please enter 0 or 1.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}


// Initialize Game Board
void initializeBoard(char board[6][7]) {
    for (int row = 0; row < 6; ++row) {
        for (int col = 0; col < 7; ++col) {
            board[row][col] = '.';
        }
    }
}

// Checking for full board
bool is_full(char board[6][7]) {
    for (int col = 0; col < 7; ++col) {
        if (board[0][col] == '.') {
            return false;
        }
    }
    return true;
}

// Printing the current board
void print_board(char board[6][7]) {
    for (int row = 0; row < 6; ++row) {
        for (int col = 0; col < 7; ++col) {
            cout << board[row][col] << " ";
        }
        cout << endl;
    } 
}

// Insert a piece into the board
void insert_piece(char board[6][7], char gamePiece, int column) {
    int emptyRow = 0;

    while (true) {
        if (column >= 0 && column <= 6) {
            break;
        }

        cout << "Invalid column. Please select a column between 0 and 6.\n";
        cout << "Select a column (0-6) to place your game piece: ";

        if (!(cin >> column)) {
            cout << "Invalid input. Please enter a number between 0 and 6.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    if(board[0][column] != '.') {
        cout << "This column is full. Please select a different column: \n";
        turn--;
        print_board(board);
        return;
    }

    for (int row = 5; row >= 0; --row) {
        if (board[row][column] == '.') {
            emptyRow = row;
            break;
        }
    }

    board[emptyRow][column] = gamePiece;
    print_board(board);
    cout << endl;
}

// Function for performing a turn
void perform_turn(char board[6][7], int playerNum) {
    char gamePiece = (playerNum == 0) ? 'X' : 'O';
    int columnSelection;
    
    print_board(board);

    while (true) {
        cout << "Select a column (0-6) to place your game piece: ";
        
        if (cin >> columnSelection) {
            if (columnSelection >= 0 && columnSelection <= 6) {
                cout << "You selected column: " << columnSelection << endl;
                insert_piece(board, gamePiece, columnSelection);
                break;
            } else {
                cout << "Invalid column. Please select a column between 0 and 6.\n";
            }
        } else {
            cout << "Invalid input. Please enter an integer between 0 and 6.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

// Checking for Connect 4
bool check_for_Connect_4 (char board[6][7], int playerNumber) {
    char gamePiece = (playerNumber == 0) ? 'X' : 'O';

    for (int row = 5; row >= 0; --row) {
        for (int col = 6; col >= 0; --col) {

            // Case 1: check for straight in the same row (go from right to left)
            if (col >= 3) { 
                if (board[row][col] == gamePiece &&
                    board[row][col - 1] == gamePiece &&
                    board[row][col - 2] == gamePiece &&
                    board[row][col - 3] == gamePiece) {
                    return true;
                }
            }

            // Case 2: check for straight in same col (go from bottom to top)
            if (row >= 3) {
                if (board[row][col] == gamePiece &&
                    board[row - 1][col] == gamePiece &&
                    board[row - 2][col] == gamePiece &&
                    board[row - 3][col] == gamePiece) {
                    return true;
                }
            }

            // Case 3: Check for diagonal from bottom-left to top-right
            if (row >= 3 && col >= 3) {
                if (board[row][col] == gamePiece &&
                    board[row - 1][col - 1] == gamePiece &&
                    board[row - 2][col - 2] == gamePiece &&
                    board[row - 3][col - 3] == gamePiece) {
                    return true;
                }
            }

            // Case 4: Check for diagonal from top-left to bottom-right
            if (row >= 3 && col <= 3) { 
                if (board[row][col] == gamePiece &&
                    board[row - 1][col + 1] == gamePiece &&
                    board[row - 2][col + 2] == gamePiece &&
                    board[row - 3][col + 3] == gamePiece) {
                    return true;
                }
            }
        }
    }

    return false;
}

// Helper function - Find the next available row in a column
int get_next_available_row(char board[6][7], int col) {
    for (int row = 5; row >= 0; --row) {
        if (board[row][col] == '.') {
            return row;
        }
    }
    return -1; // Should not reach here if called correctly
}

// Helper: scores a single 4-square line (horizontal, vertical, or diagonal)
int evaluateWindow(char c1, char c2, char c3, char c4) {
    int xCount = (c1 == 'X') + (c2 == 'X') + (c3 == 'X') + (c4 == 'X');
    int oCount = (c1 == 'O') + (c2 == 'O') + (c3 == 'O') + (c4 == 'O');
    int emptyCount = (c1 == '.') + (c2 == '.') + (c3 == '.') + (c4 == '.');

    // Blocked line: neither player can complete 4-in-a-row here
    if (xCount > 0 && oCount > 0) {
        return 0;
    }

    if (xCount == 3 && emptyCount == 1) return 15;   // 3-in-a-row threat
    if (xCount == 2 && emptyCount == 2) return 4;    // 2-in-a-row

    if (oCount == 3 && emptyCount == 1) return -20;  // Opponent threat
    if (oCount == 2 && emptyCount == 2) return -5;   // Opponent 2-in-a-row

    return 0;
}

int heuristicEvaluation(char board[6][7]) {
    int score = 0;

    // 1. Scoring based on the energy matrix and piece alignments
    for (int row = 0; row < 6; ++row) {
        for (int col = 0; col < 7; ++col) {
            if (board[row][col] == 'X') {
                score += energy[row][col];
            } else if (board[row][col] == 'O') {
                score -= energy[row][col];
            }
        }
    }

     // 2. Active threat detection across all 69 four-cell windows
    // Horizontal windows
    for (int row = 0; row < 6; ++row) {
        for (int col = 0; col < 4; ++col) {
            score += evaluateWindow(board[row][col], board[row][col + 1],
                                    board[row][col + 2], board[row][col + 3]);
        }
    }

    // Vertical windows
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 7; ++col) {
            score += evaluateWindow(board[row][col], board[row + 1][col],
                                    board[row + 2][col], board[row + 3][col]);
        }
    }

    // Diagonal windows (top-left to bottom-right)
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 4; ++col) {
            score += evaluateWindow(board[row][col], board[row + 1][col + 1],
                                    board[row + 2][col + 2], board[row + 3][col + 3]);
        }
    }

    // Diagonal windows (bottom-left to top-right)
    for (int row = 3; row < 6; ++row) {
        for (int col = 0; col < 4; ++col) {
            score += evaluateWindow(board[row][col], board[row - 1][col + 1],
                                    board[row - 2][col + 2], board[row - 3][col + 3]);
        }
    }
    return score;
}

const int COL_ORDER[7] = {3, 2, 4, 1, 5, 0, 6};

int minimax(char board[6][7], int depth, int alpha, int beta, bool isMaximizingPlayer) {
    if (check_for_Connect_4(board, 0)) {
        return 1000 - depth;
    }

    if (check_for_Connect_4(board, 1)) {
        return -1000 + depth;
    }

    if (is_full(board)) {
        return 0;
    }

    if (depth >= 8) {
        return heuristicEvaluation(board);
    }

    if (isMaximizingPlayer) {
        int maxEval = INT16_MIN;
        for (int col : COL_ORDER) {
            if ((board[0][col]) == '.') {
                int row = get_next_available_row(board, col);
                board[row][col] = 'X';

                int value = minimax(board, depth + 1, alpha, beta, false);

                board[row][col] = '.';

                maxEval = max(maxEval, value);
                if (value >= beta) {
                    break;
                }
                alpha = max(alpha, maxEval);
            }
        }

        return maxEval;
    } else {
        int minEval = INT16_MAX;
        for (int col : COL_ORDER) {
            if ((board[0][col]) == '.') {
                int row = get_next_available_row(board, col);
                board[row][col] = 'O';

                int value = minimax(board, depth + 1, alpha, beta, true);
          
                board[row][col] = '.';

                minEval = min(minEval, value);
                if (value <= alpha) {
                    break;
                }
                beta = min(beta, minEval);
            }
        }

        return minEval;
    }

    // Create a decision board with weights for usefulness of each position on the board
    // base cases:
    // Case 1: if the current state leads to the AI winning, set its value to positive infinity
    // Case 2: if the current state leads to player winning, set its value to negative infinity
    // Case 3: if the current state leads to a draw, set its value to 0

    // if it is AI's (maximizing player's) turn, set the current winning probability to negative infinity 
    // recursively call minimax to find the best resulting value from each play made.
    // if it is less than the current best, then prune the branch and do not move further. 

    // if it is the human player's (minimizing player's) turn, set the current value to positive infinity
    // recursively call minimax with the maximizing player to find the best resulting value.
    // if the score is worse than the current range, then prune the branch.
}

int get_best_move(char board[6][7]) {
    int bestScore = INT16_MIN;
    int bestCol = -1; 

    for (int col : COL_ORDER) {
        if (board[0][col] == '.') {
            int row = get_next_available_row(board, col);
            board[row][col] = 'X';
            int score = minimax(board, 0, INT16_MIN, INT16_MAX, false);
            board[row][col] = '.';
            if (score > bestScore) {
                bestScore = score;
                bestCol = col;
            }
        }
    }

    return bestCol;
}

int main() {

    int gameState = 0;
    
    while (gameState == 0) {
        turn = 0;
        setupGame();

        char board[6][7];

        initializeBoard(board);

        while (!is_full(board)) {
            int playerNum = 0;

            if (turn % 2 == 0) {
                playerNum = 0;
                cout << "Computer's Turn:\n";
                
                auto start = chrono::steady_clock::now();
                int chosenCol = get_best_move(board);
                auto end = chrono::steady_clock::now();
                
                auto durationMs = chrono::duration_cast<chrono::milliseconds>(end - start).count();
                cout << "AI thought for " << durationMs << " ms (selected column " << chosenCol << ")\n";

                insert_piece(board, 'X', chosenCol);
            } else {
                playerNum = 1;
                perform_turn(board, playerNum);
            }

            if (turn >= 6) {
                if (check_for_Connect_4(board, playerNum)) {
                    cout << "Player " << playerNum << " wins!\n";
                    break;
                }
            }

            if(is_full(board)) {
                cout << "Result: Tie\n";
            }

            ++turn;
        }
        
        char playAgain;
        cout << "Would you like to play again? (Y/N)\n";
        cin >> playAgain;
        if (playAgain != 'Y' && playAgain != 'y') {
            gameState++;
        } 
    }

    return 0;
}