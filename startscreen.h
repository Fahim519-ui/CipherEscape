#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <ncurses.h>
#include<map>

using namespace std;

// Color enums for ncurses
enum ConsoleColors {
    black = COLOR_BLACK,
    white = COLOR_WHITE,
    light_red = COLOR_RED,
    light_gray = COLOR_WHITE,
    dark_gray = COLOR_BLACK
};

struct Userinfo {
    string Username;
    int Userscore;
};

// Function declarations
int DrawMenu();
void PrintMenuItems(int x, int y);
void DrawBox(int style, int x, int y, int width, int height, int bg_color, int fg_color,
             int shadow_type = 0, int shadow_bg = 0, int shadow_fg = 0);
void SetTextColor(int text_color = COLOR_WHITE, int bg_color = COLOR_BLACK);
void SetCursorPosition(int x, int y);
void PrintUserinfo(int x, int y);
Userinfo DrawUserinfo();
vector<Userinfo> LoadUsers(const string& filename);
void SaveUsers(const string& filename, const vector<Userinfo>& users);
void UpdateUserScore(const string& username, int score);
