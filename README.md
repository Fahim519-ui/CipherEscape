
# ENGG1340-Group219
## Members
| Name                     | UID        | Contribution                                                                              |
| ------------------------ | ---------- | ----------------------------------------------------------------------------------------- |
| Chen Yu Wai (Coco)       | 3036391900 | Collaborated on decryption logic (`decryptionalgorithms.cpp`, `.decryptionalgorithms.h`) and integrated the main execution flow in `main.cpp` |
| Fahim Ahmed              | 3036440622 | Developed the map system (`map.cpp`, `map.h`)                                             |
| Fan Lingjun (Finn)       | 3026290132 | Helped develop the map system (`map.cpp`, `map.h`) and created the project video          |
| Ek-anankul Wirith (Inns) | 3036325391 | Worked on user interface components (`startscreen.cpp`, `startscreen.h`) and created `README.md` |
| Khan Saleha              | 3036183729 | Worked on decryption logic (`decryptionalgorithms.cpp`, `decryptionalgorithms.h`) and integrated the main execution flow in `main.cpp` |

# Description
This C++ escape room game challenges players to explore a mysterious map in search of three keys needed to escape. While navigating the map, players must run from ghosts that chase them. Upon reaching each key, a puzzle appears — a series of ciphers that must be decoded to collect the key. Once all three keys are successfully obtained, the exit door opens, allowing the player to make their escape.
# Features of the game
1. Load and Save Player Data: The game supports saving data for up to five players. Players can load and save their scores through file input/output operations.
2. Randomized Key Placement: Keys are placed randomly each game, ensuring a different experience every time.
3. Randomized Ciphers: The ciphers players need to solve are randomly selected.
4. Multiple Difficulty Levels: Players can choose from three difficulty levels, each offering different decryption challenges.
5. Dynamic Memory Management: The game utilize vector to store and update data dynamically during gameplay.
6. Data Structures: Related variables and functions are grouped into structures to simplify the organization and management of different game components.
7. Organized Code Structure: The game is divided into separate source files, each handling different aspects of the gameplay.
# Non Standard Library
This game utilizes ncurses, which is a non standard C/C++ library. Ncurses is used for
1. Screen control and rendering
2. Input handling
3. Enhanced terminal UI management
# Quick Start Guide
* Clone the repository to your local folder<br/>
```
git clone https://github.com/Fahim519-ui/ENGG-1340-Group-Project.git
```
* Built the game
```
g++ -std=c++14 -pthread -o game mainfinal.cpp startscreen.cpp finalversionmap.cpp decryptionalgorithms.cpp -lncurses
```
* Run the game
```
./game
```
