#pragma once
#include <iostream>
#include <string>
#include <windows.h>
#include<chrono>
#include<vector>
#include<fstream>
#include <limits>


using namespace std;

// Color
enum ConsoleColors {
    black,          //  0
    dark_blue,      //  1
    dark_green,     //  2
    dark_cyan,      //  3
    dark_red,       //  4
    dark_magenta,   //  5
    dark_yellow,    //  6
    light_gray,     //  7
    dark_gray,      //  8
    light_blue,     //  9
    light_green,    // 10
    light_cyan,     // 11
    light_red,      // 12
    light_magenta,  // 13
    light_yellow,   // 14
    white           // 15
};
struct Userinfo{   // user data
    string Username;
    int Userscore;

};
// Function declarations
int DrawMenu();
void PrintMenuItems(int x, int y);
void DrawBox(int style, int x, int y, int width, int height, int bg_color, int fg_color,
    int shadow_type = 0, int shadow_bg = 0, int shadow_fg = 0);
void SetTextColor(int text_color = 7, int bg_color = 0);
void SetCursorPosition(int x, int y);
void PrintUserinfo(int x, int y);
Userinfo DrawUserinfo();//get user data
vector<Userinfo> LoadUsers(const string& filename);
void SaveUsers(const string& filename, const vector<Userinfo>& users);
void Savegame(Userinfo userinfo);