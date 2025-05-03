#include "startscreen.h"

vector<Userinfo> LoadUsers(const string& filename) { // loads user data from a file (filename) and returns a vector of Userinfo
    vector<Userinfo> users(5);
    ifstream fin(filename);
    if (!fin.is_open()) {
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

    for (int i = count; i < 5; i++) {
        users[i].Username = "None";
        users[i].Userscore = 0;
    }
    return users;
}

void SaveUsers(const string& filename, const vector<Userinfo>& users) { // saves user data to a file (filename) from a vector of Userinfo
    ofstream fout(filename, ios::trunc);
    for (const auto& user : users) {
        fout << user.Username << " " << user.Userscore << "\n";
    }
    fout.close();
}

void UpdateUserScore(const string& username, int score) { // updates the score of a user in the vector containing user data
    vector<Userinfo> users = LoadUsers("users.txt");
    for (auto& user : users) {
        if (user.Username == username) {
            user.Userscore = score;
            break;
        }
    }
    SaveUsers("users.txt", users);
}

void SetCursorPosition(int x, int y) { // set cursor position at x y
    move(y, x);
}



void SetTextColor(int text_color, int bg_color) { // set text color and background color as specify
    static bool colors_initialized = false;
    static int next_pair = 1;
    static std::map<std::pair<int, int>, int> color_pairs;

    if (!colors_initialized) {
        if (has_colors()) {
            start_color();
            colors_initialized = true;
        } else {
            // Terminal does not support colors
            return;
        }
    }

    auto key = std::make_pair(text_color, bg_color);
    if (color_pairs.find(key) == color_pairs.end()) {

        init_pair(next_pair, text_color, bg_color);
        color_pairs[key] = next_pair;
        next_pair++;

        if (next_pair >= COLOR_PAIRS) {
            next_pair = 1; 
        }
    }

   
    attroff(A_COLOR);
   
  
    attron(COLOR_PAIR(color_pairs[key]));
}




void DrawBox(int style, int x, int y, int width, int height, int bg_color, int fg_color,
             int shadow_type, int shadow_bg, int shadow_fg) { //draws a box with shadow with specified style, position, size, and colors
    const char box_chars[5][11] = {
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', '+', '-', '+', '|', '+', '+', '+', '-', '+', '+'},
        {' ', '+', '=', '+', '|', '+', '+', '+', '=', '+', '='},
        {' ', '+', '=', '+', '|', '+', '+', '+', '|', '+', '+'},
        {' ', '+', '-', '+', '|', '+', '+', '+', '|', '+', '+'}
    };

    const char shadow_chars[4] = { ' ', '.', ':', '#' };


    string top_line(width - 2, box_chars[style][2]);
    string content_line(width - 2, ' ');
    string shadow_line(width, shadow_chars[shadow_type]);

    SetTextColor(fg_color, bg_color);
    SetCursorPosition(x, y);
    printw("%c%s%c", box_chars[style][1], top_line.c_str(), box_chars[style][3]);

    for (int i = 1; i < height; i++) {
        SetCursorPosition(x, y + i);
        printw("%c%s%c", box_chars[style][4], content_line.c_str(), box_chars[style][4]);
        if (shadow_type) {
            SetTextColor(shadow_fg, shadow_bg);
            printw("%c", shadow_chars[shadow_type]);
            SetTextColor(fg_color, bg_color);
        }
    }

    SetCursorPosition(x, y + height - 1);
    printw("%c%s%c", box_chars[style][5], top_line.c_str(), box_chars[style][6]);

    if (shadow_type) {
        SetTextColor(shadow_fg, shadow_bg);
        printw("%c", shadow_chars[shadow_type]);
        SetCursorPosition(x + 1, y + height);
        printw("%s", shadow_line.c_str());
        SetTextColor(fg_color, bg_color);
    }
}

void PrintMenuItems(int x, int y) { // prints the menu items for the DrawMenu function at spacified x y position
    const string menu_items[] = {
        "==Main Menu==",
        "1. User info",
        "2. Play (Easy)",
        "3. Play (Medium)",
        "4. Play (Hard)",
        "5. Save",
        "6. Save and Exit",
        "7. Exit",
        "Press a choice between the range [1-7]"
    };

    SetCursorPosition(x, y);
    printw("%s", menu_items[0].c_str());
    for (int i = 1; i < 9; i++) {
        SetCursorPosition(x, y + i);
        printw("%s", menu_items[i].c_str());
    }
}

int DrawMenu() { //draws the menu and returns the user's choice
    const string menu_items[] = {
        "==Main Menu==",
        "1. User info",
        "2. Play (Easy)",
        "3. Play (Medium)",
        "4. Play (Hard)",
        "5. Save",
        "6. Save and Exit",
        "7. Exit",
        "Press a choice between the range [1-7]"
    };
    int menu_width = 0;
    for (const auto& item : menu_items) {
        if (item.length() > menu_width)
            menu_width = item.length();
    }
    int menu_x = (120 - menu_width) / 2;

    clear();
    DrawBox(1, 1, 1, 118, 28, black, light_red);
    DrawBox(2, menu_x, 4, menu_width, 13, white, black, 1, light_gray, dark_gray);
    PrintMenuItems(menu_x + 2, 5);
    int choice;
    SetTextColor(black, light_gray);
    SetCursorPosition(45, 20);
    printw("Enter choice and press Enter: ");
    refresh();
    scanw("%d", &choice);
    mvprintw(23, 39, "Choice %d selected. Press any key to continue.", choice);
    refresh();
    getch();
    return choice;
}

void PrintUserinfo(int x, int y) { // prints user info for the DrawUserinfo function at spacified x y position
    const string menu_items[] = {
        "==User Info==",
        "1. Have data",
        "2. New user",
        "3. ",
        "4. ",
        "5. ",
        "6. ",
        "7. Exit",
        "Press a choice between the range [1-7]"
    };

    SetCursorPosition(x, y);
    printw("%s", menu_items[0].c_str());
    for (int i = 1; i < 9; i++) {
        SetCursorPosition(x, y + i);
        printw("%s", menu_items[i].c_str());
    }
}

Userinfo DrawUserinfo() { // draws the user info menu and returns the selected user info
    const string menu_items[] = {
        "==User Info==",
        "1. Have data",
        "2. New user",
        "3. ",
        "4. ",
        "5. ",
        "6. ",
        "7. Exit",
        "Press a choice between the range [1-7]"
    };
    int menu_width = 0;
    for (const auto& item : menu_items) {
        if (item.length() > menu_width)
            menu_width = item.length();
    }
    int menu_x = (120 - menu_width) / 2;

    clear();
    DrawBox(1, 1, 1, 118, 28, black, light_red);
    DrawBox(2, menu_x, 4, menu_width, 13, white, black, 1, light_gray, dark_gray);
    PrintUserinfo(menu_x + 2, 5);

    Userinfo newUserinfo;
    int choice;
    SetTextColor(black, light_gray);
    SetCursorPosition(45, 20);
    printw("Enter choice and press Enter: ");
    refresh();
    scanw("%d", &choice);
    mvprintw(23, 39, "Choice %d selected. Press any key to continue.", choice);
    refresh();
    getch();

    while (choice != 7) {
        if (choice == 1) {
            SetTextColor(black, light_gray);
            SetCursorPosition(50, 27);
            printw("Loading user data...");
            refresh();
            const string filename = "users.txt";
            vector<Userinfo> users = LoadUsers(filename);
            clear();
            DrawBox(1, 1, 1, 118, 28, black, light_red);
            DrawBox(2, menu_x, 4, menu_width, 13, white, black, 1, light_gray, dark_gray);
            SetCursorPosition(menu_x + 2, 5);
            printw("Select a user to load (1-5):");
            for (int i = 0; i < 5; i++) {
                SetCursorPosition(menu_x + 4, 7 + i);
                printw("%d. %s - Score: %d", i + 1, users[i].Username.c_str(), users[i].Userscore);
            }
            int user_choice;
            while (true) {
                SetTextColor(black, light_gray);
                SetCursorPosition(45, 20);
                printw("Enter choice and press Enter: ");
                refresh();
                scanw("%d", &user_choice);
                mvprintw(23, 39, "Choice %d selected. Press any key to continue.", user_choice);
                refresh();
                getch();
                if (user_choice >= 1 && user_choice <= 5) {
                    break;
                } else {
                    SetCursorPosition(50, 27);
                    printw("Invalid choice. Please enter 1-5.");
                    refresh();
                }
            }
            newUserinfo = users[user_choice - 1];
            SetCursorPosition(menu_x + 2, 25);
            printw("Loaded user: %s with score %d", newUserinfo.Username.c_str(), newUserinfo.Userscore);
            refresh();
            return newUserinfo;
        } else if (choice == 2) {
            SetTextColor(black, light_gray);
            SetCursorPosition(50, 27);
            printw("Creating new user...");
            refresh();
            clear();
            DrawBox(1, 1, 1, 118, 28, black, light_red);
            DrawBox(2, menu_x, 4, menu_width, 13, white, black, 1, light_gray, dark_gray);
            SetTextColor(black, light_gray);
            SetCursorPosition(42, 5);
            printw("Enter Username: ");
            refresh();
            char username[50];
            getstr(username);
            newUserinfo.Username = username;
            newUserinfo.Userscore = 0;
            vector<Userinfo> users = LoadUsers("users.txt");
            for (auto& user : users) {
                if (user.Username == "None") {
                    user = newUserinfo;
                    break;
                }
            }
            SaveUsers("users.txt", users);
            SetCursorPosition(42, 7);
            printw("User %s created.", newUserinfo.Username.c_str());
            refresh();
            return newUserinfo;
        } else {
            SetTextColor(black, light_gray);
            SetCursorPosition(50, 27);
            printw("Invalid choice. Please try again.");
            refresh();
        }
        clear();
        DrawBox(1, 1, 1, 118, 28, black, light_red);
        DrawBox(2, menu_x, 4, menu_width, 13, white, black, 1, light_gray, dark_gray);
        PrintUserinfo(menu_x + 2, 5);
        SetTextColor(black, light_gray);

        SetCursorPosition(45, 20);
        printw("Enter choice and press Enter: ");
        refresh();
        scanw("%d", &choice);
        mvprintw(23, 39, "Choice %d selected. Press any key to continue.", choice);
        refresh();
        getch();

    }
    return newUserinfo;
}
