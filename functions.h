#ifndef FUNCTIONS_H
#define FUNCTIONS_H
#define SIZE 3


typedef struct {
    char name[50];
    char sign;
    int gamesPlayed;
    int gamesWon;
    int gamesLost;
    int gamesTied;
    int gamesWithX;
    int gamesWithO;
    int totalSignsPlaced;
    float avgSignsPlaced;
} Player;

void initializeBoard(char board[SIZE][SIZE]);
void printBoard(char board[SIZE][SIZE]);
void saveGameHistory(char board[SIZE][SIZE], Player *players, int result, int historyCount);
int isWinner(char board[SIZE][SIZE], char mark);
int isDraw(char board[SIZE][SIZE]);
int isFree(char board[SIZE][SIZE], int row, int col);
void playerMove(char board[SIZE][SIZE], char mark, int *signCount);
int minimax(char board[SIZE][SIZE], int depth, int isMaximizing, char playerMark, char opponentMark);
void makeBestMove(char board[SIZE][SIZE], char mark, char opponentMark, int *signCount);
void computerMove(char board[SIZE][SIZE], char mark, char opponentMark, int *signCount);
void loadStats(Player *stats, const char *filename);
void updatePlayerStatistics(Player *player, int result, int signCount, const char *playerName);
void printStats(Player *stats, const char *name);

#endif //FUNCTIONS_H
