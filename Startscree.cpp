#include "Startscreen.h"

HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
COORD cursorPos;

void SetCursorPosition(int x, int y) {    //set where will the text be printed
    cursorPos.X = x;
    cursorPos.Y = y;
    SetConsoleCursorPosition(console, cursorPos);
}


void SetTextColor(int text_color, int bg_color) {
    int color_total = (text_color + (bg_color * 16));
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color_total);
}

void DrawBox(int style, int x, int y, int width, int height, int bg_color, int fg_color,
    int shadow_type, int shadow_bg, int shadow_fg) {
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

void PrintMenuItems(int x, int y) {
    const string menu_items[] = {
        "==Main Menu==",
        "1. User info",
        "2. ",
        "3. ",
        "4. ",
        "5. Save",
        "6. Save and Exit",
        "7. Exit",
        "Press a choice between the range [1-7]"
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

int DrawMenu() {
    const string menu_items[] = {
        "==Main Menu==",
        "1. User info",
        "2. ",
        "3. ",
        "4. ",
        "5. Save",
        "6. Save and Exit",
        "7. Exit",
        "Press a choice between the range [1-7]"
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

void PrintUserinfo(int x, int y) {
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


Userinfo DrawUserinfo()
{
	// Draw user info box
	DrawBox(1, 1, 1, 118, 28, black, light_red);
	int menu_width = 0;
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
	for (int a = 0; a < 9; a++)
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
    if (choice == 1) {
		// Load user data
		SetTextColor(black, light_gray);
		SetCursorPosition(50, 27);
		cout << "Loading user data...";
		Sleep(500);
		// Load user data logic here
	}
    else if (choice == 2) {
        // Create new user
        SetTextColor(black, light_gray);
        SetCursorPosition(50, 27);
        cout << "Creating new user...";
        Sleep(500);
        // Create new user logic here
    }
    else {
		// Invalid choice
		SetTextColor(black, light_gray);
		SetCursorPosition(50, 27);
		cout << "Invalid choice. Please try again.";
		Sleep(500);
    }

    return newUserinfo;
}
