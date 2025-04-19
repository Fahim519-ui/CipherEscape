#include "Startscreen.h"
#include<iostream>
using namespace std;
int main() {
    int uchoice;
    uchoice=DrawMenu();
    system("cls");
	cout << "Your choice is: " << uchoice << endl;
    uchoice = DrawMenu();
    return 0;
}