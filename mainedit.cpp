// g++ -std=c++11 -pthread -o decryptor main.cpp decryptionalgorithms.cpp

#include <iostream>
#include "decryptionalgorithms.h" // Include the header

#include <iostream>
#include <chrono>
#include <thread> // compile with flag -pthread to link pthread library
#include <atomic>
#include <string>

using namespace std;

atomic<bool> timerRunning(false); // Flag timerRunning indicates if the timer is running
atomic<double> totalPassed(0); // Shared variable to store the time passed

void timer() {
    auto start = chrono::steady_clock::now(); // Start the timer, record the start time // auto: automatic type deduction

    while (timerRunning) {
        this_thread::sleep_for(chrono::seconds(1)); // Sleep for 1 second
        auto now = chrono::steady_clock::now(); // record current time
        chrono::duration<double> passed = now - start; // Calculate time passed
        //cout << "\033[5;0H" << "Time passed: " << passed.count() << " seconds\n" << flush; // Update time passed // move cursor to row 5, col 0
        totalPassed.store(passed.count()); // Store the time passed in the atomic variable
    }

    cout << endl; // Move to the next line after timer stops
}

int main() {
    cout << "Ready to start? Press Enter to start the game and timer...";
    // Wait for user to press Enter indefinitely
    while (cin.get()!='\n') { // while no Enter is pressed
        cout << "\nPress Enter";
    }
    
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Ignore invalid input of size = max stream size (ignore all), stop ignoring characters when it encounters '\n'
    
    system("clear"); // clear console
    
    timerRunning = true; // Set the flag to start the timer

    // Start the timer in a separate thread
    thread timerThread(timer);

    // Start the game
    cout << "\033[7;0H"; // move cursor to row 7, col 0
    bool escaped = startDecryptionGame();

    // Stop the timer when the game ended
    timerRunning = false; // Stop the timer
    timerThread.join(); // Wait for the timer thread to finish

    // Display the final time passed
    if (escaped) {
        cout << "You took " << totalPassed << " seconds to escape!" << endl; // access to atomic variable totalPassed
    } else {
        cout << "It's only been " << totalPassed << " seconds. Why not try harder? " << endl;
    }
    
    return 0;
}
