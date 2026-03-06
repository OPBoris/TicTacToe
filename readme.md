                             Tic-Tac-Toe Game

Description

This is a command-line Tic-Tac-Toe game implemented in C. It supports multiple game modes and
features advanced functionality such as game statistics, AI for computer players, and game 
history tracking. The game is designed to be user-friendly and adheres to the rules of classic Tic-Tac-Toe.

Completed Tasks:
1. Main Task (30 points)
Two human players place their game signs on the playfield alternately.
The program ensures that only free places are accepted for a sign.
The program checks the playfield after each new sign if a winner can be determined.
Print out the gamefield in a nicely formatted way.
The player who starts is randomly selected.

2. Task (20 points)
Extend the program to allow either two human players or Human vs PC play.
The computer player shall be able to place signs in the playfield using an algorithm not only random.

3. Task (10 points)
Extend the program to allow a PC vs PC play mode.

4. Task (15 points)
Ask and save the names of the players and which sign they want to use.
Write the statistics of a player into a file named after the player.
If the file already exists update the statistics in the file. 
The statistics should include number of games played, won games, lost games, tie games, 
count of games with "X" sign, count of games with "O" sign and average signs placed.(fail:average signs isn't accurate)
After each game print out the statistic of the players.

5. Task (15 points)
Save the result of the playfield including player names into a file.
In the file at least 5 playfields should be next to each other.(fail: they are under each other)

6. Task (25 points) is not completed.

How to Build

Prerequisites:
GCC compiler
Standard C library

Compilation and execution:
To compile and execute the project, use the following commands:
1. gcc -std=c99 -Wall -Wextra -pedantic -Wno-unused-parameter functions.c main.c -o tic_tac_toe
2. ./tic_tac_toe

How to play:
The game is very easy to play. The command line is giving the instructions that are needed to be followed. 
Only two things are to keep in mind, by choosing your sign, you need to choose large X or O and second,
the coordinates must have space between.

File Structure:
main.c: Contains the main function and manages the game loop.
functions.c: Implements all game logic and helper functions.
functions.h: Header file declaring the functions and structures used.

Minimax Algorithm
The minimax algorithm is used for AI decision-making. It evaluates all possible moves and 
selects the one that maximizes the computer's chances of winning while minimizing the player's chances.
The idea and the structure of the algorithm is taken from www.geeksforgeeks.org. The original algorithm 
was made for C++ but it is edited for C by me. 

Author
Boris Opacic-Peric
