/**
 *@file functions.c
*@brief Contains functions for managing the game logic and statistics.
 */

#include <stdio.h>
#include <string.h>
#include "functions.h"
#define MAX_HISTORY 50
#define FILENAME "history.txt"

/**
 * @brief Initializes the game board with empty spaces.
 * @param board The game board to initialize.
 */
void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = ' ';
        }
    }
}

/**
 * @brief Prints the game board to the console.
 * @param board The game board to print.
 */
void printBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) {
            for (int k = 0; k < SIZE; k++) {
                printf("---");
                if (k < SIZE - 1) printf("+");
            }
            printf("\n");
        }
    }
    printf("\n");
}

/**
 * @brief Saves the game history to a file.
 *
 * This function reads the previous game history from the file, adds a new game and saves it back to the file.
 * If the file does not exist, it is created. Each new game is saved with game number, player names, current
 * state of the board and the result of the game.
 *
 * @param board The game board state.
 * @param players Array of players participating in the game.
 * @param result The result of the game (1 for player 1 win, -1 for player 2 win, 0 for draw).
 * @param historyCount The current history count to log.
 */
void saveGameHistory(char board[SIZE][SIZE], Player *players, int result, int historyCount) {
    FILE *file = fopen(FILENAME, "r+");
    if (file == NULL) {
        file = fopen(FILENAME, "w");
        if (file == NULL) {
            fprintf(stderr, "File could not be created\n");
            return;
        }
    }

    ///< Reading existing historical data
    char line[1024];
    char history[MAX_HISTORY][1024];
    int historySize = 0;

    while (fgets(line, sizeof(line), file)) {
        if (historySize < MAX_HISTORY) {
            strcpy(history[historySize], line);
            historySize++;
        }
    }

    ///< Moving(Removing) the history if it is full
    if (historySize == MAX_HISTORY) {
        for (int i = 1; i < MAX_HISTORY; i++) {
            strcpy(history[i - 1], history[i]);
        }
        historySize--;
    }

    fclose(file);

    ///< Reopening the file for writing
    file = fopen(FILENAME, "w");
    for (int i = 0; i < historySize; i++) {
        fprintf(file, "%s", history[i]);
    }

    fprintf(file, "Game %d: %s vs %s\n", historyCount, players[0].name, players[1].name);
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            fprintf(file, "%c ", board[i][j]);
        }
        fprintf(file, "\n");
    }
    fprintf(file, "Result: ");
    if (result == 1) {
        fprintf(file, "%s wins!\n", players[0].name);
    } else if (result == -1) {
        fprintf(file, "%s wins!\n", players[1].name);
    } else {
        fprintf(file, "Draw\n");
    }
    fclose(file);
}

/**
 * @brief Checks if a player has won the game.
 * @param board The game board to check.
 * @param mark The mark of the player ('X' or 'O').
 * @return 1 if the player has won, 0 otherwise.
 */
int isWinner(char board[SIZE][SIZE], char mark) {
    for (int i = 0; i < SIZE; i++) {
        if ((board[i][0] == mark && board[i][1] == mark && board[i][2] == mark) ||
            (board[0][i] == mark && board[1][i] == mark && board[2][i] == mark)) {
            return 1;
        }
    }
    if ((board[0][0] == mark && board[1][1] == mark && board[2][2] == mark) ||
        (board[0][2] == mark && board[1][1] == mark && board[2][0] == mark)) {
        return 1;
    }
    return 0;
}

/**
 * @brief Checks if the game is a draw.
 * @param board The game board to check.
 * @return 1 if the game is a draw, 0 otherwise.
 */
int isDraw(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                return 0;
            }
        }
    }
    return 1;
}

/**
 * @brief Checks if a specific cell is free.
 * @param board The game board to check.
 * @param row The row index of the cell.
 * @param col The column index of the cell.
 */
int isFree(char board[SIZE][SIZE], int row, int col) {
    return board[row][col] == ' ';
}

/**
 * @brief Handles the player's move by updating the game board.
 * @param board The game board to update.
 * @param mark The player's mark ('X' or 'O').
 * @param signCount Pointer to the counter for the number of placed marks.
 */
void playerMove(char board[SIZE][SIZE], char mark, int *signCount) {
    int row, col;

    while (1) {
        printf("Enter row (1-3) and column (1-3): ");
        scanf("%d %d", &row, &col);

        ///< Adjusting Input to 0-based Index
        row--;
        col--;

        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && isFree(board, row, col)) {
            board[row][col] = mark;
            (*signCount)++;
            break;
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
}

/**
 * @brief Implements the minimax algorithm to calculate the best move.
 * @param board The game board.
 * @param depth The current depth in the game tree.
 * @param isMaximizing Boolean indicating if the player is maximizing.
 * @param playerMark The player's mark ('X' or 'O').
 * @param opponentMark The opponent's mark ('X' or 'O').
 * @return The best score for the current state.
 */
int minimax(char board[SIZE][SIZE], int depth, int isMaximizing, char playerMark, char opponentMark) {
    ///< If the player using playerMark has won, return a positive value decreased by depth.
    ///< This means that the deeper the level (the later the win), the smaller the value.
    if (isWinner(board, playerMark)) return 10 - depth;
    ///< If the opponent using opponentMark has won, return a negative value increased by depth.
    ///< This means that the deeper the level, the more negative the result.
    if (isWinner(board, opponentMark)) return depth - 10;

    if (isDraw(board)) return 0;

    ///< If the current player is maximizing (trying to get the best result):
    if (isMaximizing) {
        int bestScore = -1000; ///< // Initial best score is very low (practically -∞)

        ///< Check all possible moves on the board
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (isFree(board, i, j)) {
                    board[i][j] = playerMark;

                    ///< Call minimax recursively for the next move, but now the opponent plays
                    int score = minimax(board, depth + 1, 0, playerMark, opponentMark);
                    ///< Reset the position to empty after calculating the score
                    board[i][j] = ' ';
                    ///< Update the best score (maximize it)
                    bestScore = (score > bestScore) ? score : bestScore;
                }
            }
        }
        return bestScore; ///< // Return the best score the player could achieve
        ///< If the current player is minimizing (trying to reduce the score):
    } else {
        int bestScore = 1000; ///< // Initial best score is very high (practically +∞)
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (isFree(board, i, j)) {
                    board[i][j] = opponentMark;
                    int score = minimax(board, depth + 1, 1, playerMark, opponentMark);
                    board[i][j] = ' ';
                    bestScore = (score < bestScore) ? score : bestScore;
                }
            }
        }
        return bestScore; ///< // Return the best score the opponent´s could achieve
    }
}

/**
 * @brief Determines and performs the best move for the computer.
 * @param board The game board to update.
 * @param mark The computer's mark ('X' or 'O').
 * @param opponentMark The opponent's mark ('X' or 'O').
 * @param signCount Pointer to the counter for the number of placed marks.
 */
void makeBestMove(char board[SIZE][SIZE], char mark, char opponentMark, int *signCount) {
    int bestScore = -1000;
    int bestRow = -1, bestCol = -1; ///< // Initialize variables to store the best row and column for the move

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (isFree(board, i, j)) {
                board[i][j] = mark; ///< Temporarily make the move for the current player

                ///< Call the minimax function to evaluate the move and get the score for this move
                int score = minimax(board, 0, 0, mark, opponentMark);
                board[i][j] = ' '; ///< Undo the move (reset the board position)

                ///< If the current move gives a better score, update the best score and position
                if (score > bestScore) {
                    bestScore = score;
                    bestRow = i;
                    bestCol = j;
                }
            }
        }
    }

    board[bestRow][bestCol] = mark; ///< // Make the best move (place the player's mark at the best position found)
    (*signCount)++;
}

/**
 * @brief Performs the computer's move using the best strategy.
 * @param board The game board to update.
 * @param mark The computer's mark ('X' or 'O').
 * @param opponentMark The opponent's mark ('X' or 'O').
 * @param signCount Pointer to the counter for the number of placed marks.
 */
void computerMove(char board[SIZE][SIZE], char mark, char opponentMark, int *signCount) {
    makeBestMove(board, mark, opponentMark, signCount);
}

/**
 * @brief Loads player statistics from a file.
 * @param stats Pointer to the player's statistics structure.
 * @param filename The name of the file containing statistics.
 */
void loadStats(Player *stats, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file) {
        fscanf(file, "%d %d %d %d %d %d %d %f",
               &stats->gamesPlayed, &stats->gamesWon, &stats->gamesLost,
               &stats->gamesTied, &stats->gamesWithX, &stats->gamesWithO,
               &stats->totalSignsPlaced, &stats->avgSignsPlaced);
        fclose(file);
    } else {
        stats->gamesPlayed = 0;
        stats->gamesWon = 0;
        stats->gamesLost = 0;
        stats->gamesTied = 0;
        stats->gamesWithX = 0;
        stats->gamesWithO = 0;
        stats->totalSignsPlaced = 0;
        stats->avgSignsPlaced = 0.0;
    }
}

/**
 * @brief Updates the player's statistics after a game.
 * @param player Pointer to the player's statistics structure.
 * @param result The result of the game (1 for win, -1 for loss, 0 for draw).
 * @param signCount The number of marks placed by the player.
 * @param playerName The name of the player.
 */
void updatePlayerStatistics(Player *player, int result, int signCount, const char *playerName) {
    char filename[100];
    ///< Format the filename using the player's name and ".txt" extension
    snprintf(filename, sizeof(filename), "%s.txt", playerName);

    FILE *file = fopen(filename, "w");
    if (file) {
        fprintf(file, "Games Played: %d\nGames Won: %d\nGames Lost: %d\nGames Tied: %d\nGames With X: %d\nGames With O: %d\nTotal Signs Placed %d\nAverage Signs Placed: %.2f\n",
                player->gamesPlayed, player->gamesWon, player->gamesLost, player->gamesTied, player->gamesWithX, player->gamesWithO, player->totalSignsPlaced, player->avgSignsPlaced);
        fclose(file);
    }

    player->gamesPlayed++;
    player->totalSignsPlaced += signCount;
    player->avgSignsPlaced = (float)player->totalSignsPlaced / player->gamesPlayed;

    if (player->sign == 'X') {
        player->gamesWithX++;
    } else {
        player->gamesWithO++;
    }

    if (result == 1) {
        player->gamesWon++;
    } else if (result == -1) {
        player->gamesLost++;
    } else {
        player->gamesTied++;
    }
}

/**
 * @brief Prints the player's statistics to the console.
 * @param stats Pointer to the player's statistics structure.
 * @param name The name of the player.
 */
void printStats(Player *stats, const char *name) {
    printf("\nStatistic for %s:\n", stats->name);
    printf("Games Played: %d\n", stats->gamesPlayed);
    printf("Won Games: %d\n", stats->gamesWon);
    printf("Lost Games: %d\n", stats->gamesLost);
    printf("Draw Games: %d\n", stats->gamesTied);
    printf("Games With 'X': %d\n", stats->gamesWithX);
    printf("Games With 'O': %d\n", stats->gamesWithO);
    printf("Total Signs Placed: %d\n", stats->totalSignsPlaced);
    printf("Average Signs Placed: %.2f\n", stats->avgSignsPlaced);
}