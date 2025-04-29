#include "Startscreen.h"

HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
COORD cursorPos;




vector<Userinfo> LoadUsers(const string& filename)
{
    vector<Userinfo> users(5); // max 5 users
    ifstream fin(filename);
    if (!fin.is_open()) {
        // file does not exist, initialize empty users
        for (auto& user : users) {
            user.Username = "None";
            user.Userscore = 0;
        }
        return users;
    }

    string name;
    int score;
    int count = 0;
    while (count < 5 && fin >> name >> score) {
        users[count].Username = name;
        users[count].Userscore = score;
        count++;
    }
    fin.close();

    // Fill remaining slots with placeholder
    for (int i = count; i < 5; i++) {
        users[i].Username = "None";
        users[i].Userscore = 0;
    }
    return users;
    return vector<Userinfo>();
}

void SaveUsers(const string& filename, const vector<Userinfo>& users)
{
    ofstream fout(filename, ios::trunc); // overwrite file
    for (const auto& user : users) {
        fout << user.Username << " " << user.Userscore << "\n";
    }
    fout.close();
}

void Savegame(Userinfo userinfo)
{
    const string filename = "users.txt";
	vector<Userinfo> users = LoadUsers(filename); // load existing users
	for (auto& user : users) { // update user data
		if (user.Username == userinfo.Username) {
			user.Userscore = userinfo.Userscore;
			break;
		}
	}
	SaveUsers(filename, users); // save updated users
}







void SetCursorPosition(int x, int y) {    //set where will the text be printed
    cursorPos.X = x;
    cursorPos.Y = y;
    SetConsoleCursorPosition(console, cursorPos);
}


void SetTextColor(int text_color, int bg_color) { //set text color
    int color_total = (text_color + (bg_color * 16));
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color_total);
}

void DrawBox(int style, int x, int y, int width, int height, int bg_color, int fg_color,
    int shadow_type, int shadow_bg, int shadow_fg) { //the boarder and the shadow
    const char box_chars[5][11] = {
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', '\xDA', '\xC4', '\xBF', '\xB3', '\xC0', '\xD9', '\xC3', '\xB4', '\xC2', '\xC1'},
        {' ', '\xC9', '\xCD', '\xBB', '\xBA', '\xC8', '\xBC', '\xCC', '\xB9', '\xC8', '\xCA'},
        {' ', '\xD5', '\xCD', '\xB8', '\xB3', '\xD4', '\xBE', '\xC6', '\xB5', '\xD1', '\xCF'},
        {' ', '\xD6', '\xC4', '\xB7', '\xBA', '\xD3', '\xBD', '\xC7', '\xB6', '\xD2', '\xD0'}
    };
    const char shadow_chars[4] = { ' ', '\xB0', '\xB1', '\xB2' };

    string top_line(width - 2, box_chars[style][2]);
    string content_line(width - 2, ' ');
    string shadow_line(width, shadow_chars[shadow_type]);

    // Draw top border
    SetCursorPosition(x, y);
    SetTextColor(fg_color, bg_color);
    cout << box_chars[style][1] << top_line << box_chars[style][3];

    // Draw sides
    for (int i = 1; i < height; i++) {
        SetCursorPosition(x, y + i);
        cout << box_chars[style][4] << content_line << box_chars[style][4];
        if (shadow_type) {
            SetTextColor(shadow_fg, shadow_bg);
            cout << shadow_chars[shadow_type];
            SetTextColor(fg_color, bg_color);
        }
    }

    // Draw bottom border
    SetCursorPosition(x, y + height - 1);
    cout << box_chars[style][5] << top_line << box_chars[style][6];

    // Draw shadow if enabled
    if (shadow_type) {
        SetTextColor(shadow_fg, shadow_bg);
        cout << shadow_chars[shadow_type];
        SetCursorPosition(x + 1, y + height);
        cout << shadow_line;
        SetTextColor(fg_color, bg_color);
    }
}

void PrintMenuItems(int x, int y) { //print the main menu items
    const string menu_items[] = {
        "==Main Menu==",
        "1. Select User",
        "2. Level 1",
        "3. Level 2",
        "4. level 3",
        "5. Save",
        "6. Save and Exit",
        "7. Exit",
        "Press a choice between [1-7]"
    };

    // Find longest menu item for centering
    size_t max_length = 0;
    for (const auto& item : menu_items) {
        if (item.length() > max_length) {
            max_length = item.length();
        }
    }

    // Print menu items
    SetCursorPosition(x, y);
    cout << menu_items[0];
    for (int i = 1; i < 9; i++) {
        SetCursorPosition(x, y + i);
        cout << menu_items[i];
    }
}

int DrawMenu() {// draw the main menu boarder and backgrown, the menu items are printed by calling the PrintMenuItems function
    const string menu_items[] = {
        "==Main Menu==",
        "1. Select User",
        "2. Level 1",
        "3. Level 2",
        "4. level 3",
        "5. Save",
        "6. Save and Exit",
        "7. Exit",
        "Press a choice between [1-7]"
    };
    DrawBox(1, 1, 1, 118, 28, black, light_red);
	int menu_width = 0;

    for (int a = 0; a < 9; a++)
    {
        if (menu_items[a].length() > menu_width)
            menu_width = menu_items[a].length(); // Find length of longest line
    }
    int menu_x = (120 - menu_width) / 2;

    // Draw menu box with shadow
    DrawBox(2, menu_x, 4, menu_width, 13, white, black, 1, light_gray, dark_gray);

    // Print menu items centered
    PrintMenuItems(menu_x + 2, 5);

    // Get user input
    int choice;

    SetTextColor(black, light_gray);
    SetCursorPosition(52, 20);
    cout << "Enter choice:  \b";
    cin >> choice;
    SetCursorPosition(50, 27);
    cout << "You chose option " << choice;
    

    SetTextColor(black, light_gray);
    SetCursorPosition(50, 27);
    Sleep(500);
    return choice;
}

void PrintUserinfo(int x, int y) { //print the user info menu items
    const string menu_items[] = {
        "==User Info==",
        "1. Saved Users",
        "2. New User",
        "3. Exit",
        "Press a choice between [1-3]"
	};

    // Find longest menu item for centering
    size_t max_length = 0;
    for (const auto& item : menu_items) {
        if (item.length() > max_length) {
            max_length = item.length();
        }
    }

    // Print menu items
    SetCursorPosition(x, y);
    cout << menu_items[0];
    for (int i = 1; i < 5; i++) {
        SetCursorPosition(x, y + i);
        cout << menu_items[i];
    }
}



Userinfo DrawUserinfo() // draw the user info menu boarder and backgrown, the menu items are printed by calling the PrintUserinfo function
{
    // Draw user info box
    DrawBox(1, 1, 1, 118, 28, black, light_red);
    int menu_width = 0;
    const string menu_items[] = {
        "==User Info==",
        "1. Saved Users",
        "2. New User",
        "3. Exit",
        "Press a choice between [1-3]"
    };
    for (int a = 0; a < 5; a++)
    {
        if (menu_items[a].length() > menu_width)
            menu_width = menu_items[a].length(); // Find length of longest line
    }
    int menu_x = (120 - menu_width) / 2;
    // Draw menu box with shadow
    DrawBox(2, menu_x, 4, menu_width, 13, white, black, 1, light_gray, dark_gray);
    // Print menu items centered
    PrintUserinfo(menu_x + 2, 5);

    Userinfo newUserinfo;
    // Get user input
    int choice;
    SetTextColor(black, light_gray);
    SetCursorPosition(52, 20);
    cout << "Enter choice:  \b";
    cin >> choice;
    SetCursorPosition(50, 27);
    cout << "You chose option " << choice;
    Sleep(500);
    while (choice != 3) {
        if (choice == 1) {
            // Load user data
            SetTextColor(black, light_gray);
            SetCursorPosition(50, 27);
            cout << "Loading user data...";
            Sleep(500);
            const string filename = "users.txt";
            vector<Userinfo> users = LoadUsers(filename);
            system("cls");
            DrawBox(1, 1, 1, 118, 28, black, light_red);
            DrawBox(2, menu_x, 4, menu_width, 13, white, black, 1, light_gray, dark_gray);
            SetCursorPosition(menu_x + 2, 5);
            cout << "Select a user to load (1-5):";
            for (int i = 0; i < 5; i++) { //output saved user data 
                SetCursorPosition(menu_x + 4, 7 + i);
                cout << (i + 1) << ". " << users[i].Username << " - Score: " << users[i].Userscore;
            }
            // Get user selection
            int user_choice = 0;

            while (true) {
                SetTextColor(black, light_gray);
                SetCursorPosition(52, 20);
                cout << "Enter choice:  \b";

                cin >> user_choice;

                if (user_choice >= 1 && user_choice <= 5) {
                    break;  // valid input, exit loop
                }
                else {
                    SetCursorPosition(50, 27);
                    cout << "Invalid choice. Please enter a number between 1 and 5.";
                    Sleep(1000);
                    SetCursorPosition(50, 27);
                    cout << string(40, ' ');  // clear error message

                    SetCursorPosition(52, 20);
                    cout << string(20, ' ');  // clear input prompt line
                }
            }

            Userinfo newUserinfo = users[user_choice - 1]; // load chosen user

            SetCursorPosition(menu_x + 2, 15);
            cout << "Loaded user: " << newUserinfo.Username << " with score " << newUserinfo.Userscore;
            Sleep(1500);
            return newUserinfo;
            break;
        }
        else if (choice == 2) {

            const string filename = "users.txt";
            vector<Userinfo> users = LoadUsers(filename);

            system("cls");
            DrawBox(1, 1, 1, 118, 28, black, light_red);
            DrawBox(2, menu_x, 4, menu_width, 13, white, black, 1, light_gray, dark_gray);

            SetTextColor(black, light_gray);
            SetCursorPosition(menu_x + 2, 5);
            cout << "Add New User";
            SetCursorPosition(menu_x + 2, 7);
            cout << "Choose user slot (1-5) to add new user:";

            // Show current users
            for (int i = 0; i < 5; i++) {
                SetCursorPosition(menu_x + 4, 9 + i);
                cout << (i + 1) << ". " << users[i].Username << " - Score: " << users[i].Userscore;
            }
            

            int slot = 0;
            while (true) {
                SetCursorPosition(menu_x + 2, 15);
                cout << "Enter slot number:  \b";
                cin >> slot;

                if (slot >= 1 && slot <= 5) {
                    break;
                }
                else {
                    SetCursorPosition(menu_x + 2, 16);
                    cout << "Invalid slot. Choose between 1 and 5.";
                    Sleep(1000);
                    SetCursorPosition(menu_x + 2, 16);
                    cout << string(40, ' '); // clear error message
                    SetCursorPosition(menu_x + 2, 15);
                    cout << string(30, ' '); // clear input line
                }
            }

            string new_name;
			SetCursorPosition(menu_x + 2, 17);
            cout << "Enter new username: ";
            getline(cin, new_name);
            while (true) {
                SetCursorPosition(menu_x + 2, 17);
                cout << "Enter new username: ";
         
                getline(cin, new_name);

                if (new_name.empty()) {
                    Sleep(1000);
                    SetCursorPosition(menu_x + 2, 18);
                    cout << "Username cannot be empty.";
                    Sleep(1000);
                    SetCursorPosition(menu_x + 2, 18);
                    cout << string(30, ' ');
                    continue;
                }

                bool duplicate = false;
                for (const auto& user : users) {
                    if (user.Username == new_name) {
                        duplicate = true;
                        break;
                    }
                }

                if (duplicate) {
                    SetCursorPosition(menu_x + 2, 18);
                    cout << "Username already exists. Try another.";
                    Sleep(1000);
                    SetCursorPosition(menu_x + 2, 18);
                    cout << string(40, ' ');
                    SetCursorPosition(menu_x + 2, 17);
                    cout << string(40, ' ');
                }
                else {
                    break;
                }
            }

            // Add user with score 0
            users[slot - 1].Username = new_name;
            users[slot - 1].Userscore = 0;

            SetCursorPosition(menu_x + 2, 19);
            cout << "User added to slot " << slot << " with score 0.";
            Sleep(1500);

            SaveUsers(filename, users);

            system("cls");
            DrawBox(1, 1, 1, 118, 28, black, light_red);
            DrawBox(2, menu_x, 4, menu_width, 13, white, black, 1, light_gray, dark_gray);
            PrintUserinfo(menu_x + 2, 5);
            Userinfo newUserinfo = users[slot - 1];
            return newUserinfo;
            break;
        }
        else {
            // Invalid choice
            SetTextColor(black, light_gray);
            SetCursorPosition(50, 27);
            cout << "Invalid choice. Please try again.";
            Sleep(500);
        }
        system("cls");
        DrawBox(1, 1, 1, 118, 28, black, light_red);

        for (int a = 0; a < 9; a++)
        {
            if (menu_items[a].length() > menu_width)
                menu_width = menu_items[a].length(); // Find length of longest line
        }

        DrawBox(2, menu_x, 4, menu_width, 13, white, black, 1, light_gray, dark_gray);
        // Print menu items centered
        PrintUserinfo(menu_x + 2, 5);
        SetTextColor(black, light_gray);
        SetCursorPosition(52, 20);
        cout << "Enter choice:  \b";
        cin >> choice;
        SetCursorPosition(50, 27);
        cout << "You chose option " << choice;
        Sleep(500);
    }
    const string filename = "users.txt";
    vector<Userinfo> users = LoadUsers(filename);
    newUserinfo = users[0];
    SetTextColor(black, light_gray);
    SetCursorPosition(52, 20);
    cout << "Defult to user 1";
    Sleep(1500);
    return newUserinfo;
}



  








