#include "map.h"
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

vector <Ghost> ghosts = {
    Ghost({{3, 3}, {3, 45}, {18, 45}, {18, 3}}, 'G'), // Simplified path
    Ghost({{16, 55}, {16, 70}, {31, 70}, {31, 55}}, 'G') // Simplified path
};

// MAP INITIALIZATION
bool ValidPosition(int x, int y, const vector<vector<char> >& map){ // checks if position x y is within map bounds and walkable (space or door)
    return x >= 0 && x < height &&
           y >= 0 && y < width &&
           (map[x][y] == rest || map[x][y] == door); // Allow movement through ' ', '$', 'D'
}
bool GhostValidPosition(int x, int y, const vector<vector<char>>& map){ // checks if position x y is within map bounds and walkable (space or door)
    return x >= 0 && x < height &&
           y >= 0 && y < width &&
           (map[x][y] == rest || map[x][y] == door || map[x][y] == 'P'); // Allow movement through ' ', '$', 'D'
}
bool Noghost(int x,int y){ // checks if position x y is free from ghost patrol areas
    if(x>=3&&x<=18&&y>=3&&y<=45){
        return false;}
    if(x>=16&&x<=31&&y>=55&&y<=70){
        return false;
    }
    return true;
}
void initialMap(vector<vector<char> >& map) { // initializes the game map with walls, keys, doors, ghosts, and player position
    keyleft = 3;
    // create empty map filled with spaces
    map.assign(height, vector<char>(width, rest));
    // Border walls (top and bottom)
    for (int i = 0; i < 90; i++) {
        map[0][i] = wall;
        map[44][i] = wall;
    }
    // Side Borders
    for (int i = 0; i < 44; i++) {
        map[i][89] = wall;
        map[i][0] = wall;
    }
    //complex maze structure construction
    // vertical walls on left side
    for (int i = 4; i < 17; i++) {
        if(i==7){
            continue;
        }
        else{map[i][4] = wall;}
    }
    for (int i = 20; i < 39; i++) {
        map[i][4] = wall;
    }
    for (int i = 42; i < 43; i++) {
        map[i][4] = wall;
    }
    for (int i = 4; i < 43; i++) {
        map[4][i] = wall;
    }
    for (int i = 4; i < 44; i++) {
        map[16][i] = wall;
    }
    for (int i = 47; i < 86; i++) {
        if(i==56){
            continue;
        }
        else{map[4][i] = wall;}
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
    while (keys_placed < 3) {
        int x = rand() % (height - 10) +5;
        int y= rand() % (width - 10) +5 ; // avoid edges
        if (ValidPosition(x, y, map) &&
            none_of(forbidden.begin(), forbidden.end(), [x, y](auto p) {
            return abs(p.first - x) < 3 && abs(p.second -y) < 3;
            })&&Noghost(x,y)) {
            map[x][y] = key;
            forbidden.emplace_back(x, y);
            keys_placed++;
        }
    }
    // Ghost initialization
    for (auto& ghost : ghosts){
        for (const auto& p : ghost.path){
            if (!ValidPosition(p.first, p.second, map)){
                endwin();
                cout << "Error: Invalid ghost waypoint (" << p.first << "," << p.second << ")" << endl;
                exit(1);
            }
        }
        if (!ValidPosition(ghost.x, ghost.y, map)){
            ghost.x = pacmanX + 5;
            ghost.y = pacmanY + 5;
        }
        map[ghost.x][ghost.y] = ghost.display;
    }
    map[pacmanX][pacmanY] = 'P';
}

void drawMap(vector<vector<char>>& map) { // renders the current game map to the screen using ncurses
    clear(); // Clear the screen using ncurses
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            mvaddch(i, j, map[i][j]);
        }
    }
    mvprintw(50,8,"%d $ left.",keyleft);
    mvprintw(height +2, 1, "Press Q to quit");
    if(keyleft==0){
        mvprintw(51,8,"Door is open");
        map[21][84]='D';
    }
    refresh(); // Update the screen to show changes
}

bool solvePuzzle(int keyNumber, const string& difficulty, int& score) { // starts the puzzle for a key, returns true if solved successfully and updates score
    return startDecryptionGame(difficulty, score);
}

void movePacman(vector<vector<char>>& map, const string& difficulty, int& score) { // processes player input and moves Pacman on the map according to difficulty
    int newX = pacmanX, newY = pacmanY;
    int ch = getch();
    switch (ch) {
        case 'w': case 'W': newX--; break;
        case 's': case 'S': newX++; break;
        case 'a': case 'A': newY--; break;
        case 'd': case 'D': newY++; break;
        case 'q': case 'Q': // new quit command
            gameover = true;
            return; // Immediate effect
        default: return;
    }
    // boundary checks
    if (newX < 0 || newX >= height || newY < 0 || newY >= width){
        return; // ignore movement outside the map
    }
    if (map[newX][newY]=='D'){
        gameover=true;
        pacmanX=newX;
        pacmanY=newY; // for final result display
    }
    // Check for key collection
    if (map[newX][newY] == key){
        if (solvePuzzle(keyleft, difficulty, score)) {
            
            // scoring system moved to decryptionalgorithms.cpp
            //score +=100;
            keyleft --;
            map[newX][newY]=rest;
        }
    }
    if (map[newX][newY] != wall && map[newX][newY] != key && map[newX][newY] != door) { // if not solved 3 puzzles, P will not be updated and key will still be there. if door, 'D' won't be replaced by 'P' for final result display
        map[pacmanX][pacmanY] = rest;
        pacmanX=newX;
        pacmanY=newY;
        map[pacmanX][pacmanY]='P';
    }
}

// Updated Ghost movement
void MoveGhost(Ghost& ghost, vector<vector<char>>& map){ //moves a ghost along its path on the map, updating its position
    int original_x = ghost.x;
    int original_y = ghost.y;
    char original_cell = (map[original_x][original_y] == ghost.display) ? rest : map[original_x][original_y];
    
    auto target = ghost.path[ghost.current_target];
    int dx = target.first - ghost.x;
    dx = (dx > 0) ? 1 : ((dx < 0) ? -1 : 0);
    int dy = target.second - ghost.y;
    dy = (dy > 0) ? 1 : ((dy < 0) ? -1 : 0);
    
    if (GhostValidPosition(ghost.x + dx, ghost.y + dy, map)){
        // Move to new position
        ghost.x += dx;
        ghost.y += dy;
        map[original_x][original_y] = original_cell;
        map[ghost.x][ghost.y] = ghost.display;
    } else {
        // Collision with wall: move to previous waypoint
        int prev_target = (ghost.current_target == 0) ? ghost.path.size() - 1 : ghost.current_target - 1;
        ghost.current_target = prev_target;
        // Update target for next iteration
        target = ghost.path[ghost.current_target];
        dx = target.first - ghost.x;
        dx = (dx > 0) ? 1 : ((dx < 0) ? -1 : 0);
        dy = target.second - ghost.y;
        dy = (dy > 0) ? 1 : ((dy < 0) ? -1 : 0);
        if (GhostValidPosition(ghost.x + dx, ghost.y + dy, map)){
            ghost.x += dx;
            ghost.y += dy;
            map[original_x][original_y] = original_cell;
            map[ghost.x][ghost.y] = ghost.display;
        }
    }

    
    // Check if reached target waypoint
    if (ghost.x == target.first && ghost.y == target.second){
        ghost.current_target = (ghost.current_target + 1) % ghost.path.size();
    }
    // restore original cell including keys
}

/*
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
    
    // Game loop
    while (!gameover) {
        drawMap(map); // Redraw the map in each loop iteration
        movePacman(map); // handle input and movement
        // immediate collision check after player movement
        for (auto& ghost : ghosts){
            MoveGhost(ghost, map);
        }
        // ghost movement and collision check
        for (auto& ghost : ghosts){
            if (ghost.x == pacmanX && ghost.y == pacmanY){
                gameover = true;
                break;
            }
        }
        this_thread::sleep_for(chrono::milliseconds(50)); // Slower for visibility
    }
    // Cleanup ncurses before exiting
    endwin(); // end ncurses
    cout << "Final Score: " << score << endl; //score display
    return 0;
}
*/
