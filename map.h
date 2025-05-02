#ifndef GAME_H
#define GAME_H

#include <iostream>
#include <vector>
#include <ncurses.h> // console I/O handling
#include <chrono> // Time management
#include <thread> // sleep functionality
#include <stdlib.h>
#include <string>
#include <cstdlib> // random number generation
#include <algorithm>
#include <utility>
#include <cmath> //for std::abs
#include <ctime>
#include "decryptionalgorithms.h"
using namespace std;

// Constants for the game board
extern const int width;
extern const int height;
extern const char wall;
extern const char key;
extern const char rest;
extern const char door;
extern const char ghost_char;

// Game state variables
extern int pacmanX, pacmanY;
extern int playerX, playerY;
extern bool gameover;
extern int keyleft;
extern int score;

// Ghost structure
struct Ghost {
    int x;
    int y;
    vector<std::pair<int, int>> path;
    int current_target;
    char display;
    Ghost(vector<pair<int, int>> waypoints, char disp) : path(waypoints), display(disp), current_target(0) {
        x = path[0].first;
        y = path[0].second;
    }
};

//
// Initialize ghosts step 1
extern vector<Ghost> ghosts;

/*
// Ghost constructor
Ghost::Ghost(std::vector<std::pair<int, int>> waypoints, char disp)
    : path(waypoints), display(disp), current_target(0) {
    x = path[0].first;
    y = path[0].second;
}
 */

// Function declarations
bool ValidPosition(int x, int y, const vector<vector<char>>& map);
bool Noghost(int x, int y);
void initialMap(vector<vector<char>>& map);
void drawMap(vector<vector<char>>& map);
void movePacman(vector<vector<char>>& map, const string& difficulty);
void MoveGhost(Ghost& ghost, vector<vector<char>>& map);
bool solvePuzzle(int keyNumber, const string& difficulty, int& score);

#endif
