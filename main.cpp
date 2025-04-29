#include "Startscreen.h"
#include<iostream>
using namespace std;
int main() {
	Userinfo uinfo;//create a user info object to store current user data who will be playing the game
	int uchoice;// variable to store the user choice from the menu
	uchoice = DrawMenu();// call the function to draw the main menu and get the user choice
    while (uchoice != 7) {
		if (uchoice == 1) {
			// Call function for handeling user data
			cout << "Option 1 User data" << endl;
			Sleep(500);
			uinfo = DrawUserinfo();// call the function to draw the user info menu and get the user data
		}
		else if (uchoice == 2) {
			// Call function for game level 1
			cout << "Option 2 Level 1 for save data test score 100" << endl;
			Sleep(500);
			uinfo.Userscore = 100;
		}
		else if (uchoice == 3) {
			// Call function for game level 2
			cout << "Option 3 Level 2" << endl;
			Sleep(500);
		}
		else if (uchoice == 4) {
			// Call function for game level 3
			cout << "Option 4 Level 3" << endl;
			Sleep(500);
		}
		else if (uchoice == 5) {
			// Call function for saving
			cout << "Option 5 Save" << endl;
			Sleep(500);
			Savegame(uinfo);//save user data who is playing the game
		}
		else if (uchoice == 6) {
			// Call function for save and exit
			cout << "Option 6 Save and Exit." << endl;
			Sleep(500);
			Savegame(uinfo);//save user data who is playing the game
			break;// exit the program
		}
		else if (uchoice == 7) {
			// exit the program
			cout << "Exiting..." << endl;
			Sleep(500);
		}
		else {//error message for invalid input
			cout << "Invalid choice. Please try again." << endl;
			Sleep(500);
		}
		Clearscreen();
		uchoice = DrawMenu();// let the user choose again from the menu

    }
    Clearscreen();
    cout << "End " << uchoice << endl;
    return 0;
}
