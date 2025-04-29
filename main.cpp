#include "Startscreen.h"
#include<iostream>
using namespace std;
int main() {
	Userinfo uinfo;//get user save data
    int uchoice;
    uchoice=DrawMenu();
    while (uchoice != 7) {
		if (uchoice == 1) {
			// Call function for option 1
			cout << "Option 1 selected." << endl;
			Sleep(500);
			uinfo = DrawUserinfo();
		}
		else if (uchoice == 2) {
			// Call function for option 2
			cout << "Option 2 selected." << endl;
			Sleep(500);
		}
		else if (uchoice == 3) {
			// Call function for option 3
			cout << "Option 3 selected." << endl;
			Sleep(500);
		}
		else if (uchoice == 4) {
			// Call function for option 4
			cout << "Option 4 selected." << endl;
			Sleep(500);
		}
		else if (uchoice == 5) {
			// Call function for option 5
			cout << "Option 5 selected." << endl;
			Sleep(500);
			Savegame(uinfo);//save user data
		}
		else if (uchoice == 6) {
			// Call function for option 6
			cout << "Option 6 selected." << endl;
			Sleep(500);
			Savegame(uinfo);//save user data
			break;
		}
		else if (uchoice == 7) {
			// Exit the program
			cout << "Exiting..." << endl;
		}
		else {
			cout << "Invalid choice. Please try again." << endl;
			Sleep(500);
		}
		system("cls");
		uchoice = DrawMenu();

    }
    system("cls");
	cout << "End " << uchoice << endl;
    return 0;
}