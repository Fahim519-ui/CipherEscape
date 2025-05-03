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
bool ValidPosition(int x, int y, const vector<vector<char>>& map);  // checks if position x y is within map bounds and walkable (space or door)
bool Noghost(int x, int y); // checks if position x y is free from ghost patrol areas
void initialMap(vector<vector<char>>& map); // initializes the game map with walls, keys, doors, ghosts, and player position
void drawMap(vector<vector<char>>& map); // renders the current game map to the screen using ncurses
void movePacman(vector<vector<char>>& map, const string& difficulty, int& score); // processes player input and moves Pacman on the map according to difficulty
void MoveGhost(Ghost& ghost, vector<vector<char>>& map); //moves a ghost along its path on the map, updating its position
bool solvePuzzle(int keyNumber, const string& difficulty, int& score); // starts the puzzle for a key, returns true if solved successfully and updates score

#endif
