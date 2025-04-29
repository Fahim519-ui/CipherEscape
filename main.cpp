//
//  main.cpp
//  gp 2113
//
//  Created by 范凌钧 on 2025/4/13.
//

#include <iostream>
#include <vector>
using namespace std;

// Constants for the game board
const int width = 90;
const int height = 90;
// Game board symbols
const char wall = '+';
const char rest = ' ';
const char GHOST = 'G';

void initialMap(vector<vector<char>>& map){
    // 2D vector of height number of rows and width number of rest per row
    map.assign(height, vector<char>(width,rest));
    // top and bottom
    for (int i=0;i<90;i++){
        map[0][i]=wall;
        map[89][i]=wall;
    }
    // left and right
    for (int i=0;i<90;i++){
        map[i][89]=wall;
        map[i][0]=wall;
    }
    for (int i=4;i<42;i++){
        map[i][4]=wall;
    }
    for (int i=45;i<64;i++){
        map[i][4]=wall;
    }
    for (int i=67;i<86;i++){
        map[i][4]=wall;
    }
    for (int i=4;i<44;i++){
        map[4][i]=wall;
    }
    for (int i=4;i<44;i++){
        map[41][i]=wall;
    }
    for (int i=47;i<86;i++){
        map[4][i]=wall;
    }
    for(int i=4;i<42;i++){
        map[i][43]=wall;}
    for(int i=4;i<40;i++){
        map[i][47]=wall;
    }
    for(int i=4;i<37;i++){
        map[i][85]=wall;
    }
    for(int i=0;i<6;i++){
        map[36][80+i]=wall;
    }
    map[37][80]=map[38][80]=map[39][80]=wall;
    for (int i=48;i<80;i++){
        map[39][i]=wall;}
    for (int i=4;i<27;i++){
        map[45][i]=wall;
    }
    for(int i=4;i<27;i++){
        map[63][i]=wall;}
    for(int i=4;i<27;i++){
        map[67][i]=wall;}
    for (int i=30;i<54;i++){
        map[45][i]=wall;
    }
    for (int i=46;i<75;i++){
        map[i][26]=wall;
    }
    for (int i=46;i<72;i++){
        map[i][30]=wall;
    }
    for (int i=30;i<54;i++){
        map[71][i]=wall;}
    for (int i=46;i<71;i++){
        map[i][53]=wall;
    }
    for (int i=27;i<38;i++){
        map[75][i]=wall;
    }
    for (int i=5;i<38;i++){
        map[85][i]=wall;
    }
    for (int i=76;i<85;i++){
        map[i][37]=wall;
    }
    for (int i=76;i<85;i++){
        map[i][41]=wall;
    }
    for (int i=41;i<58;i++){
        map[76][i]=wall;
    }
    for (int i=45;i<86;i++){
        map[85][i]=wall;
    }
    for (int i=84;i>57;i--){
        map[i][85]=wall;
    }
    for (int i=76;i>57;i--){
        map[i][57]=wall;
    }
    for (int i=58;i<85;i++){
        map[58][i]=wall;
    }
    for (int i=42;i<55;i++){
        if(i==47){
            continue;
        }
        map[i][58]=wall;
    }
    for (int i=42;i<55;i++){
        map[i][63]=wall;
    }
    for (int i=42;i<55;i++){
        if(i==50){
            continue;
        }
        map[i][68]=wall;
    }
    for (int i=74;i<84;i++){
        map[42][i]=wall;
    }
    for (int i=74;i<84;i++){
        map[47][i]=wall;}
    for (int i=74;i<84;i++){
        map[52][i]=wall;}
}


void drawMap(const vector<vector<char>>& map) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            cout << map[i][j] ;
        }
        cout << endl;
    }
}


int main(){
    vector<vector<char>> map; // 2D vector 
    initialMap(map);
    drawMap(map);
    return 0;
}
