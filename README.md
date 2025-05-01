# ENGG1340-Group219
## Members
EK-ANANKUL WIRITH 3036325391 KHAN Salena 303....
# Description
This C++ game is an escape room game. Player wwil be placed in a map, where they need to move around to collect all the keys to escape. WHile they are moving in the map, gost will be chasing them. When they reach the keys, the puzzle will appear and they will need ot solve a puzzle in order to collect the keys. The puzzle is a set of ciphers that need to be decoded. When all 3 keys are collected, the exit will open and the player can escape.
# Features of the game
1. The game can save up to 5 players' data. Players can select their name and load their saved score. THis is done by file input/output, where players' data is stored, load, and updated.
2. The game store players' data in a vector of structures while the game is running. The members in the structure are reposible for players' name and score. This allow the game to have dynamic memory management and data strutures for storing data while it is running.
4. The positions of the keys are randomly generated to ensure that the game will be different every time.
5. There are 3 dificulty levels for players to choose from. Each difficulty level has, ...
6. The game consist of 6 files, differnt parts of the game are seperated to different files to make it easier to read. There also is a makefile to enable easy installation.
# Quick Start Guide
* First, clone this repository to your local folder<br/>
```
git clone https://github.com/Fahim519-ui/ENGG-1340-Group-Project.git
```
* Second, built the game with the makefile
```
make game
```
* Finally, execute the game
```
./game
```

