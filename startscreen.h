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
int DrawMenu(); //draws the menu and returns the user's choice
void PrintMenuItems(int x, int y);// prints the menu items for the DrawMenu function at spacified x y position
void DrawBox(int style, int x, int y, int width, int height, int bg_color, int fg_color,
	int shadow_type = 0, int shadow_bg = 0, int shadow_fg = 0);//draws a box with shadow with specified style, position, size, and colors
void SetTextColor(int text_color = COLOR_WHITE, int bg_color = COLOR_BLACK); //set text color and background color as specify
void SetCursorPosition(int x, int y);// set cursor position at x y
void PrintUserinfo(int x, int y);// prints user info for the DrawUserinfo function at spacified x y position
Userinfo DrawUserinfo();// draws the user info menu and returns the selected user info
vector<Userinfo> LoadUsers(const string& filename);// loads user data from a file (filename) and returns a vector of Userinfo
void SaveUsers(const string& filename, const vector<Userinfo>& users); // saves user data to a file (filename) from a vector of Userinfo
void UpdateUserScore(const string& username, int score); // updates the score of a user in the vector containing user data
