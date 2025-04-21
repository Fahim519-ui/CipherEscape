//
//  main.cpp
//  gp 2113
//
//  Created by 范凌钧 on 2025/4/13.
//

#include <iostream>
#include <vector>
#include <ncurses.h>
#include <chrono>
#include <thread>
#include <stdlib.h>
#include <string>
using namespace std;

// Constants for the game board
const int width = 90;
const int height = 45;
const int aisle = 3;
int pacmanX = 1, pacmanY = 1;
const char wall = '+';
const char key='$';
const char rest = ' ';
bool gameover = false;

struct ghost{
    int x,y;
    int speed;
    char symbol;
};
vector<ghost> gh1;

void initghosts(vector<vector<char> >& map){
    ghost1={10,3,1,'@'};
    ghost2={70,37,1,'@'};
    for (ghost1,ghost2){
        map[ghost1.x][ghost1.y]=ghost1.symbol;
        map[ghost2.x][ghost2.y]=ghost2.symbol;
    }
}
void initialMap(vector<vector<char> >& map) {
    map.assign(height, vector<char>(width, rest));
    for (int i = 0; i < 90; i++) {
        map[0][i] = wall;
        map[44][i] = wall;
    }//revised
    for (int i = 0; i < 44; i++) {
        map[i][89] = wall;
        map[i][0] = wall;
    }//revised
    for (int i = 4; i < 17; i++) {
        map[i][4] = wall;
    }//revised
    for (int i = 20; i < 39; i++) {
        map[i][4] = wall;
    }//revised
    for (int i = 42; i < 43; i++) {
        map[i][4] = wall;
    }//revised
    for (int i = 4; i < 43; i++) {
        map[4][i] = wall;
    }
    for (int i = 4; i < 44; i++) {
        map[16][i] = wall;
    }
    for (int i = 47; i < 86; i++) {
        map[4][i] = wall;
    }
    for (int i = 4; i < 17; i++) {
        map[i][43] = wall;
    }
    for (int i = 4; i < 15; i++) {
        map[i][47] = wall;
    }
    for (int i = 4; i < 15; i++) {
        map[i][85] = wall;
    }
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
        map[20][i] = wall;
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
    map[pacmanX][pacmanY] = 'P';
}




void drawMap(const vector<vector<char> >& map) {
    clear(); // Clear the screen using ncurses
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            mvaddch(i, j, map[i][j]); // Draw each character at position (i, j)
        }
    }
    mvaddstr(50,4,"Hello world");
    refresh(); // Update the screen to show changes
}

void movePacman(vector<vector<char> >& map) {
    int newX = pacmanX, newY = pacmanY;
    int ch = getch();
    switch (ch) {
        case 'w': case 'W': newX--; break;
        case 's': case 'S': newX++; break;
        case 'a': case 'A': newY--; break;
        case 'd': case 'D': newY++; break;
        default: return;
    }
    if (map[newX][newY] != wall) { // Check for wall (using wall = '+', not '#')
        map[pacmanX][pacmanY] = ' ';
        pacmanX = newX;
        pacmanY = newY;
        map[pacmanX][pacmanY] = 'P';
    }
}
void moveghost(ghost& chase, int x,int y){
    
}

int main() {
    vector<vector<char> > map;
    initialMap(map);

    // Initialize ncurses before any drawing or input
    initscr();
    noecho();
    cbreak();
    timeout(0);
    keypad(stdscr, TRUE);
    curs_set(0);

    while (!gameover) {
        drawMap(map); // Redraw the map in each loop iteration
        movePacman(map);
        this_thread::sleep_for(chrono::milliseconds(10));
    }

    // Cleanup ncurses before exiting
    endwin();
    return 0;
}
