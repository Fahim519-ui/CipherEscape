// g++ -std=c++14 -pthread -o game main.cpp startscreen.cpp map.cpp decryptionalgorithms.cpp -lncurses
// ./game

#include <iostream>
#include <thread>
#include <chrono>
#include <atomic>
#include <limits>
#include "startscreen.h"
#include "map.h"
#include "decryptionalgorithms.h"

using namespace std;

int main() {
    // Initialize ncurses
    initscr();
    echo();
    cbreak();
    keypad(stdscr, TRUE);
    curs_set(0);
    start_color();
    init_pair(1, COLOR_WHITE, COLOR_BLACK);

    Userinfo currentUser;
    bool userSelected = false;
    int score = 0;

    while (true) {
        int choice = DrawMenu();
        clear();
        refresh();

        if (choice == 1) {
            currentUser = DrawUserinfo();
            userSelected = true;
            mvprintw(23, 35, "User %s selected. Press any key to continue.", currentUser.Username.c_str());
            refresh();
            getch();
        } else if (choice >= 2 && choice <= 4) {
            if (!userSelected) {
                mvprintw(23, 35, "Please select a user first (Option 1). Press any key to continue.");
                refresh();
                getch();
                continue;
            }

            string difficulty;
            if (choice == 2) difficulty = "easy";
            else if (choice == 3) difficulty = "medium";
            else difficulty = "hard";

            // Initialize map
            vector<vector<char>> map;
            score = currentUser.Userscore;
            initialMap(map);

            // Initialize ncurses for map
            timeout(0); // Non-blocking input for game loop

            // Game loop
            while (!gameover) {
                drawMap(map);
                movePacman(map, difficulty, score);
                for (auto& ghost : ghosts) {
                    MoveGhost(ghost, map);
                    if (ghost.x == pacmanX && ghost.y == pacmanY) {
                        gameover = true;
                        break; // exit from the loop
                    }
                }
                if (gameover) break;
                this_thread::sleep_for(chrono::milliseconds(50));
            }

            clear();

            if (keyleft == 0 && map[pacmanX][pacmanY] == door) {
                mvprintw(23, 20, "Congratulations! You escaped! Final Score: %d", score);
            } else {
                mvprintw(23, 20, "Game Over! You were caught by a ghost. Final Score: %d", score);
            }
            currentUser.Userscore=score;

            mvprintw(24, 20, "Press Enter to return to menu...");
            refresh();
            timeout(-1);

            
            int ch;
            do {
                ch = getch();
            } while (ch != '\n' && ch != '\r');

            // Reset game state variables
            
            gameover = false;
            keyleft = 3;

            
        } else if (choice == 5 || choice == 6) {
            if (!userSelected) {
                mvprintw(23, 35, "Please select a user first (Option 1). Press any key to continue.");
                refresh();
                getch();
                continue;
            }
            UpdateUserScore(currentUser.Username, score);
            mvprintw(23, 35, "User %s's score saved. Press any key to continue.", currentUser.Username.c_str());
            refresh();
            getch();
            if (choice == 6) break;
        } else if (choice == 7) {
            break;
        } else {
            mvprintw(23, 35, "Invalid choice. Press any key to continue.");
            refresh();
            getch();
        }
    }

    endwin();
    cout << "Thanks for playing!" << endl;
    return 0;
}
