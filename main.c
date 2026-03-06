/**
 * @file main.c
* @brief Main entry point for the game application.
 *
 * This program allows players to play a tic-tac-toe style game in various modes
 * (Human vs Human, Human vs PC, PC vs PC).
 * It tracks player statistics, allows replaying games, and saves game history.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "functions.h"

/**
* @brief Main function that drives the game application.
 *
 * The function initializes game settings, handles user inputs for player names and game mode,
 * and executes the game loop. It also manages player statistics and game history.
 *
 * @return int Exit status of the program.
 */

int main() {
    srand(time(NULL)); // Initialize random seed

    char board[SIZE][SIZE];
    Player players[2];
    int gameMode;
    int signCount;
    char filename[100];


    printf("Enter Player 1 name: ");
    scanf("%s", players[0].name);
    printf("Player 1, choose your sign (X/O): ");
    scanf(" %c", &players[0].sign); // Using " %c" to consume any newline characters

    while (players[0].sign != 'X' && players[0].sign != 'O') {
        printf("Invalid sign. Please choose either X or O: ");
        scanf(" %c", &players[0].sign);
    }

    // Assign Player 2's sign automatically
    players[1].sign = (players[0].sign == 'X') ? 'O' : 'X';

    printf("Enter Player 2 name: ");
    scanf("%s", players[1].name);

    // Initialize filename for player 1
    snprintf(filename, sizeof(filename), "%s.txt", players[0].name);
    loadStats(&players[0], filename);

    // Initialize filename for player 2
    snprintf(filename, sizeof(filename), "%s.txt", players[1].name);
    loadStats(&players[1], filename);

    players[0].totalSignsPlaced = 0;
    players[1].totalSignsPlaced = 0;


    printf("Choose game mode:\n1. Human vs Human\n2. Human vs PC\n3. PC vs PC\n");
    scanf("%d", &gameMode);

    // Randomly choose the starting player
    int currentPlayer = rand() % 2;
    printf("%s (%c) starts!\n", players[currentPlayer].name, players[currentPlayer].sign);

    // Main game loop
    int historyCount = 1;
    while (1) {
        initializeBoard(board);
        signCount = 0;

        while (1) {
            printBoard(board); ///< Display the current state of the board.

            // Handle player or PC moves based on game mode
            if (gameMode == 1 || (gameMode == 2 && currentPlayer == 0)) {
                printf("%s (%c), make your move.\n", players[currentPlayer].name, players[currentPlayer].sign);
                playerMove(board, players[currentPlayer].sign, &signCount);
            } else {
                printf("PC (%c) is making its move...\n", players[currentPlayer].sign);
                computerMove(board, players[currentPlayer].sign, players[1 - currentPlayer].sign, &signCount);
            }

            if (isWinner(board, players[currentPlayer].sign)) {
                printBoard(board);
                printf("%s (%c) wins!\n", players[currentPlayer].name, players[currentPlayer].sign);

                updatePlayerStatistics(&players[currentPlayer], 1, signCount, players[currentPlayer].name); // Winner
                updatePlayerStatistics(&players[1 - currentPlayer], -1, signCount, players[1 - currentPlayer].name); // Loser
                saveGameHistory(board, players, 1, historyCount);  // Save game stats
                historyCount++;
                break;
            }

            if (isDraw(board)) {
                printBoard(board);
                printf("It's a draw!\n");

                // Tie
                updatePlayerStatistics(&players[0], 0, signCount, players[0].name);
                updatePlayerStatistics(&players[1], 0, signCount, players[1].name);
                saveGameHistory(board, players, 0, historyCount);  // Save game state
                historyCount++;
                break;
            }

            currentPlayer = 1 - currentPlayer; // Switch player
        }


        printStats(&players[0], players[0].name);
        printStats(&players[1], players[1].name);

        // Prompt to play again
        char playAgain;
        printf("\nPlay another game? (y/n): ");
        getchar(); // Consume newline character
        scanf("%c", &playAgain);

        if (playAgain != 'y' && playAgain != 'Y') break;

        printf("Choose game mode:\n1. Human vs Human\n2. Human vs PC\n3. PC vs PC\n");
        scanf("%d", &gameMode);
    }

    return 0;
}
