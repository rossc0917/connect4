// Connect 4 AI Benchmark
// Run make test_benchmark to compile and run benchmark

#include <iostream>
#include <vector>
#include <limits>
#include <chrono>
#include <random>
#include <algorithm>
#include <cstdint>

using namespace std;

// Energy Matrix
const int energy[6][7] = {
    {3, 4, 5, 7, 5, 4, 3},
    {4, 6, 8, 10, 8, 6, 4},
    {5, 8, 11, 13, 11, 8, 5},
    {5, 8, 11, 13, 11, 8, 5},
    {4, 6, 8, 10, 8, 6, 4},
    {3, 4, 5, 7, 5, 4, 3}
};

void initializeBoard(char board[6][7]) {
    for (int row = 0; row < 6; ++row) {
        for (int col = 0; col < 7; ++col) {
            board[row][col] = '.';
        }
    }
}

bool is_full(char board[6][7]) {
    for (int col = 0; col < 7; ++col) {
        if (board[0][col] == '.') {
            return false;
        }
    }
    return true;
}

bool check_for_Connect_4(char board[6][7], int playerNumber) {
    char gamePiece = (playerNumber == 0) ? 'X' : 'O';

    for (int row = 5; row >= 0; --row) {
        for (int col = 6; col >= 0; --col) {
            if (col >= 3 &&
                board[row][col] == gamePiece &&
                board[row][col - 1] == gamePiece &&
                board[row][col - 2] == gamePiece &&
                board[row][col - 3] == gamePiece) {
                return true;
            }
            if (row >= 3 &&
                board[row][col] == gamePiece &&
                board[row - 1][col] == gamePiece &&
                board[row - 2][col] == gamePiece &&
                board[row - 3][col] == gamePiece) {
                return true;
            }
            if (row >= 3 && col >= 3 &&
                board[row][col] == gamePiece &&
                board[row - 1][col - 1] == gamePiece &&
                board[row - 2][col - 2] == gamePiece &&
                board[row - 3][col - 3] == gamePiece) {
                return true;
            }
            if (row >= 3 && col <= 3 &&
                board[row][col] == gamePiece &&
                board[row - 1][col + 1] == gamePiece &&
                board[row - 2][col + 2] == gamePiece &&
                board[row - 3][col + 3] == gamePiece) {
                return true;
            }
        }
    }
    return false;
}

int get_next_available_row(char board[6][7], int col) {
    for (int row = 5; row >= 0; --row) {
        if (board[row][col] == '.') {
            return row;
        }
    }
    return -1;
}

int evaluateWindow(char c1, char c2, char c3, char c4) {
    int xCount = (c1 == 'X') + (c2 == 'X') + (c3 == 'X') + (c4 == 'X');
    int oCount = (c1 == 'O') + (c2 == 'O') + (c3 == 'O') + (c4 == 'O');
    int emptyCount = (c1 == '.') + (c2 == '.') + (c3 == '.') + (c4 == '.');

    if (xCount > 0 && oCount > 0) {
        return 0;
    }

    if (xCount == 3 && emptyCount == 1) return 15;
    if (xCount == 2 && emptyCount == 2) return 4;

    if (oCount == 3 && emptyCount == 1) return -20;
    if (oCount == 2 && emptyCount == 2) return -5;

    return 0;
}


// ==================== NEW MODEL ====================
int heuristicEvaluation_new(char board[6][7]) {
    int score = 0;

    for (int row = 0; row < 6; ++row) {
        for (int col = 0; col < 7; ++col) {
            if (board[row][col] == 'X') {
                score += energy[row][col];
            } else if (board[row][col] == 'O') {
                score -= energy[row][col];
            }
        }
    }

    for (int row = 0; row < 6; ++row) {
        for (int col = 0; col < 4; ++col) {
            score += evaluateWindow(board[row][col], board[row][col + 1],
                                    board[row][col + 2], board[row][col + 3]);
        }
    }

    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 7; ++col) {
            score += evaluateWindow(board[row][col], board[row + 1][col],
                                    board[row + 2][col], board[row + 3][col]);
        }
    }

    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 4; ++col) {
            score += evaluateWindow(board[row][col], board[row + 1][col + 1],
                                    board[row + 2][col + 2], board[row + 3][col + 3]);
        }
    }

    for (int row = 3; row < 6; ++row) {
        for (int col = 0; col < 4; ++col) {
            score += evaluateWindow(board[row][col], board[row - 1][col + 1],
                                    board[row - 2][col + 2], board[row - 3][col + 3]);
        }
    }
    return score;
}

const int COL_ORDER[7] = {3, 2, 4, 1, 5, 0, 6};

int minimax_new(char board[6][7], int depth, int alpha, int beta, bool isMaximizingPlayer) {
    if (check_for_Connect_4(board, 0)) return 1000 - depth;
    if (check_for_Connect_4(board, 1)) return -1000 + depth;
    if (is_full(board)) return 0;
    if (depth >= 8) return heuristicEvaluation_new(board); // Set to 8 or 9 as desired

    if (isMaximizingPlayer) {
        int maxEval = INT16_MIN;
        for (int col : COL_ORDER) {
            if (board[0][col] == '.') {
                int row = get_next_available_row(board, col);
                board[row][col] = 'X';
                int value = minimax_new(board, depth + 1, alpha, beta, false);
                board[row][col] = '.';

                maxEval = max(maxEval, value);
                if (value >= beta) break;
                alpha = max(alpha, maxEval);
            }
        }
        return maxEval;
    } else {
        int minEval = INT16_MAX;
        for (int col : COL_ORDER) {
            if (board[0][col] == '.') {
                int row = get_next_available_row(board, col);
                board[row][col] = 'O';
                int value = minimax_new(board, depth + 1, alpha, beta, true);
                board[row][col] = '.';

                minEval = min(minEval, value);
                if (value <= alpha) break;
                beta = min(beta, minEval);
            }
        }
        return minEval;
    }
}

int get_best_move_new(char board[6][7], char aiPiece) {
    int bestCol = -1;
    if (aiPiece == 'X') {
        int bestScore = INT16_MIN;
        for (int col : COL_ORDER) {
            if (board[0][col] == '.') {
                int row = get_next_available_row(board, col);
                board[row][col] = 'X';
                int score = minimax_new(board, 0, INT16_MIN, INT16_MAX, false);
                board[row][col] = '.';
                if (score > bestScore) {
                    bestScore = score;
                    bestCol = col;
                }
            }
        }
    } else {
        int bestScore = INT16_MAX;
        for (int col : COL_ORDER) {
            if (board[0][col] == '.') {
                int row = get_next_available_row(board, col);
                board[row][col] = 'O';
                int score = minimax_new(board, 0, INT16_MIN, INT16_MAX, true);
                board[row][col] = '.';
                if (score < bestScore) {
                    bestScore = score;
                    bestCol = col;
                }
            }
        }
    }
    return bestCol;
}

// ==================== OLD MODEL ====================
int heuristicEvaluation_old(char board[6][7], char gamePiece) {
    int score = 0;
    for (int row = 0; row < 6; ++row) {
        for (int col = 0; col < 7; ++col) {
            if (board[row][col] == gamePiece) {
                score += energy[row][col];
            }
        }
    }
    return score;
}

int minimax_old(char board[6][7], int depth, bool isMaximizingPlayer) {
    if (check_for_Connect_4(board, 0)) return 1000 - depth;
    if (check_for_Connect_4(board, 1)) return -1000 + depth;
    if (is_full(board)) return 0;
    if (depth >= 6) return heuristicEvaluation_old(board, isMaximizingPlayer ? 'X' : 'O');

    if (isMaximizingPlayer) {
        int maxEval = INT16_MIN;
        for (int col = 0; col < 7; ++col) {
            if (board[0][col] == '.') {
                int row = get_next_available_row(board, col);
                board[row][col] = 'X';
                int eval = minimax_old(board, depth + 1, false);
                maxEval = max(maxEval, eval);
                board[row][col] = '.';
            }
        }
        return maxEval;
    } else {
        int minEval = INT16_MAX;
        for (int col = 0; col < 7; ++col) {
            if (board[0][col] == '.') {
                int row = get_next_available_row(board, col);
                board[row][col] = 'O';
                int eval = minimax_old(board, depth + 1, true);
                minEval = min(minEval, eval);
                board[row][col] = '.';
            }
        }
        return minEval;
    }
}

int get_best_move_old(char board[6][7], char aiPiece) {
    int bestCol = -1;
    if (aiPiece == 'X') {
        int bestScore = INT16_MIN;
        for (int col = 0; col < 7; ++col) {
            if (board[0][col] == '.') {
                int row = get_next_available_row(board, col);
                board[row][col] = 'X';
                int score = minimax_old(board, 0, false);
                board[row][col] = '.';
                if (score > bestScore) {
                    bestScore = score;
                    bestCol = col;
                }
            }
        }
    } else {
        int bestScore = INT16_MAX;
        for (int col = 0; col < 7; ++col) {
            if (board[0][col] == '.') {
                int row = get_next_available_row(board, col);
                board[row][col] = 'O';
                int score = minimax_old(board, 0, true);
                board[row][col] = '.';
                if (score < bestScore) {
                    bestScore = score;
                    bestCol = col;
                }
            }
        }
    }
    return bestCol;
}

// ==================== SIMULATOR ====================
void drop_silent(char board[6][7], char piece, int col) {
    int row = get_next_available_row(board, col);
    if (row != -1) board[row][col] = piece;
}

// Returns: 1 if New Model wins, -1 if Old Model wins, 0 if Draw
int simulate_single_game(bool newIsX, int openingSeed, int randomPlies) {
    char board[6][7];
    initializeBoard(board);
    mt19937 rng(static_cast<unsigned int>(openingSeed));
    uniform_int_distribution<int> dist(0, 6);

    int simTurn = 0;
    while (simTurn < randomPlies) {
        int col = dist(rng);
        if (board[0][col] == '.') {
            drop_silent(board, (simTurn % 2 == 0) ? 'X' : 'O', col);
            simTurn++;
        }
    }

    while (!is_full(board)) {
        bool isXTurn = (simTurn % 2 == 0);
        char piece = isXTurn ? 'X' : 'O';
        int playerNum = isXTurn ? 0 : 1;

        bool isNewTurn = (isXTurn && newIsX) || (!isXTurn && !newIsX);
        int chosenCol = isNewTurn ? get_best_move_new(board, piece)
                                  : get_best_move_old(board, piece);

        drop_silent(board, piece, chosenCol);

        if (check_for_Connect_4(board, playerNum)) {
            return isNewTurn ? 1 : -1;
        }
        simTurn++;
    }
    return 0;
}

void run_simulation(int numPairs) {
    int newWins = 0, oldWins = 0, draws = 0;
    int newWinsAsX = 0, newWinsAsO = 0;

    auto start = chrono::steady_clock::now();

    for (int i = 0; i < numPairs; ++i) {
        // Play each random 3-move opening from BOTH sides for a fair test
        int res1 = simulate_single_game(true, 1000 + i, 3);
        if (res1 == 1) { newWins++; newWinsAsX++; }
        else if (res1 == -1) oldWins++;
        else draws++;

        int res2 = simulate_single_game(false, 1000 + i, 3);
        if (res2 == 1) { newWins++; newWinsAsO++; }
        else if (res2 == -1) oldWins++;
        else draws++;

        cout << "Completed pair " << (i + 1) << "/" << numPairs << "\r" << flush;
    }

    auto end = chrono::steady_clock::now();
    auto sec = chrono::duration_cast<chrono::seconds>(end - start).count();
    int total = numPairs * 2;

    cout << "\n=== Simulation Results (" << total << " games in " << sec << "s) ===\n";
    cout << "New Model Wins: " << newWins << " (" << (100.0 * newWins / total) << "%) "
         << "[As X: " << newWinsAsX << ", As O: " << newWinsAsO << "]\n";
    cout << "Old Model Wins: " << oldWins << " (" << (100.0 * oldWins / total) << "%)\n";
    cout << "Draws:          " << draws   << " (" << (100.0 * draws / total)   << "%)\n";
}

int main() {
    // Run 25 pairs (50 total games: 25 as 'X' and 25 as 'O')
    run_simulation(50);
    return 0;
}