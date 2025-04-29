#pragma once
#include <iostream>// input output handeling
#include <string>//enable the use of string
#include <cstdio>//enable C-style input/output functions, such as printf, scanf, fopen, etc.
#include<chrono>// enable the use of sleep function
#include<vector>//for storing users data
#include<fstream>//file input/output operations
#include <limits>
#include<unistd.h>// enable the use of sleep function
#include<thread>// enable mutiple process to run at once


using namespace std;

// Color
enum ConsoleColors { // list of colors for the text and background in the game menu
    black =0 ,
    dark_blue,
    dark_green,
    dark_cyan,
    dark_red,
    dark_magenta,
    dark_yellow,
    light_gray,
    dark_gray,
    light_blue,
    light_green,
    light_cyan,
    light_red,
    light_magenta,
    light_yellow,
    white
};
struct Userinfo {   // struct to manage user data
    string Username;
    int Userscore;

};
// Function declarations
int DrawMenu(); // draw the main menu, the menu items are printed by calling the PrintMenuItems function, the boarder and backgrown are prited by the DrawBox function
void PrintMenuItems(int x, int y);//print the main menu items
void DrawBox(int style, int x, int y, int width, int height, int bg_color, int fg_color,
	int shadow_type = 0, int shadow_bg = 0, int shadow_fg = 0);// draw the boarder and the backgrown
void SetTextColor(int text_color = ConsoleColors::light_gray, int bg_color = ConsoleColors::black);// set text color and its background color
void SetCursorPosition(int x, int y);// set where will the text be printed
void PrintUserinfo(int x, int y);// print the user info menu items
Userinfo DrawUserinfo();//draw the user info menu, the menu items are printed by calling the PrintUserinfo function, the boarder and backgrown are prited by the DrawBox function
vector<Userinfo> LoadUsers(const string& filename); // load users data from file
void SaveUsers(const string& filename, const vector<Userinfo>& users);// save users data to file
void Savegame(Userinfo userinfo);// push user data to the vector containg users data then save it to file

void Clearscreen();// clear the screen
void Sleep(int ms);// sleep for a given time
