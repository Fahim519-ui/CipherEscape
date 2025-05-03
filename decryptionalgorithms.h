#ifndef DECRYPTIONALGORITHMS_H
#define DECRYPTIONALGORITHMS_H

#include <vector>
#include <string>
#include <map>

using namespace std;

// Define the structure for questions (can be used for all cipher types)
struct Question {
    string encrypted;
    string decrypted;
    string hint;
    
    Question(const string enc, const string dec, const string h = "") : 
        encrypted(enc), decrypted(dec), hint(h) {} // after colon = initialiser list: encrypted(enc) initializes the encrypted member with the value of enc, decrypted(dec) initializes the decrypted member with the value of dec, hint(h) initializes the hint member with the value of h
};

// Declare the question bank for each cipher type and difficulty level
// keyword extern declares a variable or function that is defined in another source file
extern map<string, map<string, vector<Question>>> caesarBank;
extern map<string, map<string, vector<Question>>> atbashBank;
extern map<string, map<string, vector<Question>>> morseBank;

// Declare the function signatures
bool startDecryptionGame(const string& difficulty, int& score); //start the decryption part of the game base on the difficulty level and updated score which is passed by reference
bool askQuestions(const map<string, map<string, vector<Question>>>& bank, const string& level, const string& type); // print the questions and check the answers, the questions are selected from the question bank
string toLower(string s); // convert string to lower case
void clearInputBuffer(); // clear the input buffer

#endif
