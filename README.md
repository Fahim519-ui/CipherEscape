# ENGG1340-Group219
## Members
Chen Yu Wai 3036391900, Ek-anankul Wirith 3036325391, Fahim Ahmed 3036440622, Fan Lingjun 3026290132, Khan Salena 3036183729
# Description
This C++ escape room game challenges players to explore a mysterious map in search of three keys needed to escape. While navigating the map, players must run from ghosts that chase them. Upon reaching each key, a puzzle appears — a series of ciphers that must be decoded to collect the key. Once all three keys are successfully obtained, the exit door opens, allowing the player to make their escape.
# Features of the game
1. Load and Save Player Data: The game supports saving data for up to five players. Players can load and save their scores through file input/output operations.
2. Randomized Key Placement: The positions of the keys are randomly generated each game, ensuring a different experience every time.
3. Randomized Ciphers: The chiphers that player need to solve are randomly selected.
4. Multiple Difficulty Levels: Players can choose from three difficulty levels, each offering different decription difficulty
5. Dynamic Memory Management: The game utilize vector to store and update data while the game is running.
6. Data structures: Related variables and functions are grouped into structures to simplify the organization and management of different game components.
7. Organized Code Structure: The game is divided into  separate source files, each handling different aspects of the gameplay. 
# Quick Start Guide
* First, clone this repository to your local folder<br/>
```
git clone https://github.com/Fahim519-ui/ENGG-1340-Group-Project.git
```
* Second, built the game
```
g++ -std=c++14 -pthread -o game mainfinal.cpp startscreen.cpp finalversionmap.cpp decryptionalgorithms.cpp -lncurses
```
* Finally, execute the game
```
./game
```

