//
//  main.cpp
//  gp 2113
//
//  Created by 范凌钧 on 2025/4/13.
//

//
//  main.cpp
//  gp 2113
//
//  Created by 范凌钧 on 2025/4/13.
//
// Pac-man style Game
// Objective: Collect all keys to unlock the door and escape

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
using namespace std;

// Constants for the game board
const int width = 90; //maze horizontal size
const int height = 45; //maze vertical size
int pacmanX = 22, pacmanY = 61;
const char wall = '+';
const char key='$';
const char rest = ' '; // walkable space
const char door = 'D'; //exit symbol
const char ghost_char = 'G';

// Game state
int playerX = 22, playerY = 61;
bool gameover = false;
int keyleft=5;
int score = 0; // scoring system

template <typename T>
T clamp(T value, T min_val, T max_val) {
    return (value < min_val) ? min_val : (value > max_val) ? max_val : value;
}

// Ghost system structure
struct Ghost {
    int x;
    int y;
    vector<pair<int, int>> path;
    int current_target;
    char display;
    //constructor
    Ghost(vector<pair<int, int>> waypoints, char disp)
        : path(waypoints), display(disp), current_target(0) {
            x = path[0].first;
            y = path[0].second;
    }
    
};
vector <Ghost> ghosts = {
Ghost({{17, 25}, {17, 83}, {22, 83}, {22, 75}}, 'G'), // Horizontal movement
Ghost({{27, 75}, {27, 83}, {32, 83}, {32, 75}}, 'H') // Vertical movement
};


// MAP INITIALIZATION
bool ValidPosition(int x, int y, const vector<vector<char> >& map){
    return x >= 0 && x < height &&
        y >= 0 && y < width &&
        map[x][y] == rest;
}
void placedoor(vector<vector<char> >& map){ // secure door placememnt
    for (int r= 20; r < 25; r++){
        for (int c = 80; c< 88; c++){
            if (ValidPosition(r, c, map)){
                map[r][c] = door;
                return;
            }
        }
    }
}
void initialMap(vector<vector<char> >& map) {
    keyleft = 3;
    // create empty map filled with spaces
    map.assign(height, vector<char>(width, rest));
    // Border walls (top and bottom)
    for (int i = 0; i < 90; i++) {
        map[0][i] = wall;
        map[44][i] = wall;
    }// Side Borders
    for (int i = 0; i < 44; i++) {
        map[i][89] = wall;
        map[i][0] = wall;
    }//complex maze structure construction
    // vertical walls on left side
    for (int i = 4; i < 17; i++) {
        if(i==7){
            continue;
        }
        else{map[i][4] = wall;}
    }// More vertical sections
    for (int i = 20; i < 39; i++) {
        map[i][4] = wall;
    }// Horizontal walls
    for (int i = 42; i < 43; i++) {
        map[i][4] = wall;
    }
    for (int i = 4; i < 43; i++) {
        map[4][i] = wall;
    }
    for (int i = 4; i < 44; i++) {
        map[16][i] = wall;
    }// Right side maze structure
    for (int i = 47; i < 86; i++) {
        if(i==56){ // Gap at column 56
            continue;
        }
        else{map[4][i] = wall;}
    } // Vertical chambers
    for (int i = 4; i < 17; i++) {
        map[i][43] = wall;
    }
    for (int i = 4; i < 15; i++) {
        map[i][47] = wall;
    }
    for (int i = 4; i < 15; i++) {
        map[i][85] = wall;
    } // Special structures
    for (int i = 0; i < 6; i++) {
        map[14][80 + i] = wall;
    }
    map[22][85] = map[23][85] = map[24][85] = wall;
    for (int i = 48; i < 80; i++) {
        map[14][i] = wall;
    }
    for (int i = 4; i < 27; i++) {
        map[20][i] = wall;
    }
    for (int i = 4; i < 27; i++) {
        map[38][i] = wall;
    }
    for (int i = 4; i < 17; i++) {
        map[42][i] = wall;
    }
    for (int i = 30; i < 54; i++) {
        if(i==40){
            continue;
        }
        else{map[20][i] = wall;}
    }
    for (int i = 21; i < 43; i++) {
        if(i==36||i==35){
            continue;
        }
        map[i][26] = wall;
    }
    for (int i = 21; i < 43; i++) {
        map[i][30] = wall;
    }
    for (int i = 30; i < 54; i++) {
        map[42][i] = wall;
    }
    for (int i = 21; i < 42; i++) {
        map[i][53] = wall;
    }
    for (int i = 27; i < 38; i++) {
        map[42][i] = wall;
    }
    for (int i = 5; i < 38; i++) {
        map[42][i] = wall;
    }
    for (int i = 42; i > 32; i--) {
        map[i][85] = wall;
    }
    for (int i = 42; i > 32; i--) {
        map[i][57] = wall;
    }
    for (int i = 58; i < 85; i++) {
        map[33][i] = wall;
    }
    for (int i = 17; i < 30; i++) {
        if (i == 22) {
            continue;
        }
        map[i][58] = wall;
    }
    for (int i = 17; i < 30; i++) {
        map[i][63] = wall;
    }
    for (int i = 17; i < 30; i++) {
        if (i == 25) {
            continue;
        }
        map[i][68] = wall;
    }
    for (int i = 74; i < 84; i++) {
        map[17][i] = wall;
    }
    for (int i = 74; i < 84; i++) {
        map[22][i] = wall;
    }
    for (int i = 74; i < 84; i++) {
        map[27][i] = wall;
    }
    // validate key placement
    vector<pair<int, int>> forbidden = {{pacmanX, pacmanY}};
    int keys_placed = 0;
    while (keys_placed < 3){
        int x = rand() % (height - 10) +5;
        int y= rand() % (width - 10) +5 ; // avoid edges
        if (ValidPosition(x, y, map) &&
            none_of(forbidden.begin(), forbidden.end(), [x, y](auto p) {
            return abs(p.first - x) < 3 && abs(p.second -y) < 3;
            })) {
            map[x][y] = key;
            forbidden.emplace_back(x, y);
            keys_placed++;
        }
    }
    // Ghost initialization
    for (auto& ghost : ghosts){
        if (!ValidPosition(ghost.x, ghost.y, map)){
            ghost.x = pacmanX + 5;
            ghost.y = pacmanY + 5;
        }
        map[ghost.x][ghost.y] = ghost.display;
    }
    placedoor(map);
    map[pacmanX][pacmanY] = 'P';
}

void drawMap( vector<vector<char>>& map) {
    clear(); // Clear the screen using ncurses
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (map[i][j] == 'P'){
                attron(COLOR_PAIR(1));
                mvaddch(i, j, map[i][j]);
                attroff(COLOR_PAIR(1));
            } else if (map[i][j] == 'G' || map[i][j] == 'H'){ 
                attron(COLOR_PAIR(2));
                mvaddch(i, j, map[i][j]); // Draw each character at position (i, j)
                attroff(COLOR_PAIR(2));
            } else {
                mvaddch(i, j, map[i][j]);
            }
        }
    }
    mvprintw(50,8,"%d $ left.",keyleft);
    if(keyleft==0){
        mvprintw(51,8,"Door is open");
        map[21][84]='D';    
    }
    refresh(); // Update the screen to show changes
}

void movePacman(vector<vector<char>>& map) {
    int newX = pacmanX, newY = pacmanY;
    int ch = getch();
    switch (ch) {
        case 'w': case 'W': newX--; break;
        case 's': case 'S': newX++; break;
        case 'a': case 'A': newY--; break;
        case 'd': case 'D': newY++; break;
        default: return;
    }
    // boundary checks
    if (newX < 0 || newX >= height || newY < 0 || newY >= width){
        return; // ignore movement outisde the map
    }
    // Check for key collection
    if (map[newX][newY] == key){
        // scoring system
        score +=100;
        keyleft --;
    }
    if (map[newX][newY] != wall) {
        map[pacmanX][pacmanY] = rest;
        pacmanX=newX;
        pacmanY=newY;
        map[pacmanX][pacmanY]='P';
        
        if(map[newX][newY]=='D'){
            gameover=true;
        }
    }
}
// Ghost movement
void MoveGhost(Ghost& ghost, vector<vector<char>>& map){
    int original_x = ghost.x;
    int original_y = ghost.y;
    char prev_char = map[original_x][original_y]; //store current cell
    
    auto target = ghost.path[ghost.current_target];
    int dx = clamp(target.first - ghost.x, -1, 1);
    int dy = clamp(target.second - ghost.y, -1, 1);
    if (ValidPosition(ghost.x + dx, ghost.y+dy, map)){
        ghost.x +=dx;
        ghost.y += dy;
    }
    if (ghost.x == target.first && ghost.y == target.second){
        ghost.current_target = (ghost.current_target + 1) % ghost.path.size();
    }
    // update map only if position changed
    if (original_x != ghost.x || original_y != ghost.y){
        map[original_x][original_y] = prev_char;
    }
    map[ghost.x][ghost.y] = ghost.display;
}

int main() {
    srand(time(NULL));
    vector<vector<char> > map;
    initialMap(map);

    // Initialize ncurses before any drawing or input
    initscr(); // start curses mode
    noecho(); // don't echo input
    cbreak(); // immediate key input
    timeout(0); //non blocking input
    keypad(stdscr, TRUE); // enable special keys
    curs_set(0); //hide cursor
    start_color();
    init_pair(1, COLOR_YELLOW, COLOR_BLACK); //Pac-man
    init_pair(2, COLOR_RED, COLOR_BLACK); //Ghosts

    // Game loop
    while (!gameover) {
        drawMap(map); // Redraw the map in each loop iteration
        movePacman(map); // handle input and movement
        
        this_thread::sleep_for(chrono::milliseconds(10)); // control game speed
        // ghost movement
        for (auto& ghost : ghosts){
            MoveGhost(ghost, map);
            if (ghost.x == pacmanX && ghost.y == pacmanY){ // when ghost catches up with player game is over
                gameover = true;
            }
        }
    }

    // Cleanup ncurses before exiting
    endwin(); // end ncurses
    cout << "Final Score: " << score << endl; //score display
    return 0;
}
