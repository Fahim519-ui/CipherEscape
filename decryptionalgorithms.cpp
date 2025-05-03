#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <ctime>
#include <cstdlib>
#include <map>
#include <limits>
#include <random>
#include <ncurses.h>
#include <chrono>
#include <thread>
#include <atomic>
#include "decryptionalgorithms.h"

using namespace std;

atomic<bool> timerRunning(false);
atomic<double> totalPassed(0);

void timer() {
    auto start = chrono::steady_clock::now();
    while (timerRunning) {
        this_thread::sleep_for(chrono::seconds(1));
        auto now = chrono::steady_clock::now();
        chrono::duration<double> passed = now - start;
        totalPassed.store(passed.count());
    }
}

// Caesar Cipher Question Bank
map<string, map<string, vector<Question>>> caesarBank = {
    {"easy",
        {{"caesar",
            {
                Question("wkdr sc dro locd", "math is the best", "Shift by 10"),
                Question("ngbk g mxkgz ckkqktj", "have a great weekend", "Shift by 6"),
                Question("mjqqt jajwdtsj", "hello everyone", "Shift by 5"),
                Question("exwwhuiolhv", "butterflies", "Shift by 3"),
                Question("slcls bw", "level up", "Shift by 7"),
                Question("hsr’x kmzi yt", "don't give up", "Shift by 4"),
                Question("tegoeki jsyrh", "package found", "Shift by 4"),
                Question("lork oy uvkt", "file is open", "Shift by 6"),
                Question("vqkm bzg!", "nice try!", "Shift by 8"),
                Question("xmm xa nenw", "odd or even", "Shift by 9")
            }
        }}
    },
    {"medium",
        {{"caesar",
            {
                Question("nduzs ftq ymb fa ftq faiqd", "bring the map to the tower", "Shift by 12"),
                Question("jxu tew sxqiut jxu sqj", "the dog chased the cat", "Shift by 10"),
                Question("lg tw gj fgl lg tw", "to be or not to be", "Shift by 8"),
                Question("max wktzhg atl tptdxgxw", "the dragon has awakened", "Shift by 7"),
                Question("vevixp treefk sv tivrkvu fi uvjkifpvu", "energy cannot be created or destroyed", "Shift by 9"),
                Question("xcznn dn api!", "chess is fun!", "Shift by 5"),
                Question("qeb qobxprob fp yrofba", "the treasure is buried", "Shift by 3")
            }
        }}
    },

    {"hard", // key 1.3
        { // sub-map
            // key 2
            {"caesar",
                // vector of Questions
                {
                Question("Dmiluz kuwmgmkwt twayfk af 5 efazlmk", "Launch sequence begins in 5 minutes", ""),
                Question("FIVF MFE PYV XVVUWO AB WJXBCDL", "OPEN THE FILE HIDDEN IN DESKTOP", ""),
                Question("GUR GEHWG VF OHVIRQ VA GUR PBQR", "THE TRUTH IS BURIED IN THE CODE", ""),
                Question("HWTTPVSQ NXH PL SZWVTFJH", "SPEEDING CARS CAN BE DANGEROUS", ""),
                Question("OLEV ILOZ DQXKX OE LBYXE XG KVUB", "EVERY STEP TAKES YOU CLOSER TO YOUR GOAL", "Shift by 10"),
                Question("DZWE LWIH JXLBB, JXFLH FQ JXHWG DQNB", "MIND OVER MATTER, FOCUS ON YOUR DREAMS", "Shift by 19"),
                Question("IUNJSAZB WJ WDCVK, ZRQ XGKNGA WJ GGUC", "KNOWLEDGE IS POWER, BUT WISDOM IS KING", "Shift by 22")
                }
            }
        }
    },


    {"easy",
        {{"atbash",
            {
                Question("YIRMT GSV OHRG", "BRING THE LIGHT", ""),
                Question("URMW GSV GIFS", "FIND THE TRUTH", ""),
                Question("MVMVI TFRV FK", "NEVER GIVE UP", ""),
                Question("NZPV BLF NFIH", "MAKE YOUR MARK", ""),
                Question("XIRGVH BLF UFGIRV", "CREATE YOUR FUTURE", ""),
                Question("OVZFV GSV KZHG", "LEAVE THE PAST", ""),
                Question("VMRLB GSV NLMTG", "ENJOY THE MOMENT", ""),
                Question("ORFE RM KFVZX", "LIVE IN PEACE", ""),
                Question("UFOOLD BLF GZHG", "FOLLOW YOUR HEART", ""),
                Question("WRXPFIBV GSV DLIOW", "DISCOVER THE WORLD", "")
            }
        }}
    },
    {"medium",
        {{"atbash",
            {
                Question("VIVIB WZB RH Z MFD LKKGLIRF", "EVERY DAY IS A NEW OPPORTUNITY", ""),
                Question("HFXXHHV Xlfh Xlfn RMGW SLIW", "SUCCESS COMES FROM HARD WORK", ""),
                Question("SIZW GRNV MVMVI OZGHR YFUWLI WZ", "HARD TIMES NEVER LAST BUT PEOPLE DO", ""),
                Question("GSV QFGSRV YVOVMNT GL GSRHV DLF QVXLFRV", "THE FUTURE BELONGS TO THOSE WHO BELIEVE", ""),
                Question("WLM'G TFRV FK MWGS XLFIF TLIVM", "DON'T GIVE UP JUST KEEP GOING", ""),
                Question("ORFE ZFTS WZB GL GSV UFOOZG", "LIVE EACH DAY TO THE FULLEST", ""),
                Question("GSV LMVY OHRGSRH ZIV GSV LFMH FLD", "THE ONLY LIMITS ARE THE ONES YOU SET", ""),
                Question("YVVOFRV RM BLFHSVOO ZMW ZOO DFOO", "BELIEVE IN YOURSELF AND ALL WILL BE WELL", ""),
                Question("GSV YVHGR DFB GL KIRWVGR GSV QFGSRV RH GL XZIRGV RG", "THE BEST WAY TO PREDICT THE FUTURE IS TO CREATE IT", ""),
                Question("WL DZGHR BLF OLEV ZMW OLEV DZGHR BLF WL", "DO WHAT YOU LOVE AND LOVE WHAT YOU DO", "")
            }
        }}
    },
    {"hard",
        {{"atbash",
            {
                Question("BLF XZM'G XZTVWV GSV DLIWOE YB WRLMG GSV ZFNV GSRMT", "YOU CAN'T CHANGE THE WORLD", ""),
                Question("GSV WZIRMVHG LU GSV MRSRG RH LMVZ Z OMWFMVGGV LU GSV NRM", "THE DARKNESS OF THE NIGHT IS ONLY A BLINDNESS", ""),
                Question("GSV ZIRXGRGIRG LU GSV ZMXVGRG DLIWO RH Z IVNZRMXZOV UZG GSRXM FMTVSRMTVI", "THE ARCHITECTURE OF THE ANCIENT WORLD", ""),
                Question("GSV DLFXGBRG LU ORGVH RM Z ZXPFLFN RH XLFHGVMG ZMW UFMGRG", "THE VELOCITY OF LIGHT IN A VACUUM IS CONSTANT", ""),
                Question("GSV KZFMJ HLMZGZG ML. 14 RM X HFIIZM RMTLG RH Z NZFGHRKCZV", "THE PIANO SONATA NO. 14 IN C SHARP MINOR", ""),
                Question("ZNZGZGRGHR ZMW KSRHGRX ZIV GDL HZNV RHFG", "MATHEMATICS AND PHYSICS ARE TWO SIDES OF THE SAME COIN", ""),
                Question("GSV JFGNZHM ZNVXZRHGRG GSRXVMRHRG RHXLFMSH GSV MZGRG LU ZHGGRF ZMW VLMVLB", "THE QUANTUM MECHANICS THEORY EXPLAINS THE NATURE", "")
            }
        }}
    }
};

// Morse Code Question Bank
map<string, map<string, vector<Question>>> morseBank = {
    {"easy",
        {{"morse",
            {
                Question(".- .--. .--. .-.. . / .--. .. .", "APPLE PIE", ""),
                Question(".--. .-. --- .--- . -.-. - / .-. .- -.", "PROJECT RAN", ""),
                Question("-- .. .-.. -.. / - . .-", "MILD TEA", ""),
                Question(".... --- -- . / .-. ..- -.", "HOME RUN", ""),
                Question("-.. . . .--. / - .... .. -. -.-", "DEEP THINK", ""),
                Question("--. . .-.. .- -.-. . / -.-. .... --- .-.. .-", "GELAC CHOLA", ""),
                Question("... - .-. .- -. --. . / .-.-.-", "STRANGE.", ""),
                Question(".-. .- -.- . / -.-. --- -.. .", "RAKE CODE", "")
            }
        }}
    },
    {"medium",
        {{"morse",
            {
                Question("- --- .--. / ... . -.-. .-. . - / ..-. .. .-.. .", "TOP SECRET FILE", ""),
                Question("- .... . / -.-. --- -.. . / .-- --- .-. -.- ...", "THE CODE WORKS", ""),
                Question("... . . / -.-- --- ..- / ... --- --- -.", "SEE YOU SOON", ""),
                Question(".... --- .-.. -.. / - .... . / .-.. .. -. .", "HOLD THE LINE", ""),
                Question("- .-. -.-- / .- --. .- .. -. / .-.. .- - . .-. ", "TRY AGAIN LATER", ""),
                Question("-.. --- / -.-- --- ..- / -.-. --- -.. .", "DO YOU CODE", ""),
                Question("..-. .. -. -.. / - .... . / .- -. ... .-- . .-.", "FIND THE ANSWER", "")
            }
        }}
    },
    {"hard",
        {{"morse",
            {
                Question("- .... .-. . .- - / .... .- ... / -.-. --- -- .", "THREAT HAS COME", ""),
                Question("-- .. ... ... .. --- -. / .. -. -.-. --- -- .--. .-.. . - . / -.-- . -", "MISSION INCOMPLETE YET", ""),
                Question("--. .- -- . / --- ...- . .-.", "GAME OVER", ""),
                Question("-.- . . .--. / .. - / ... . -.-. .-. . -", "KEEP IT SECRET", ""),
                Question(".- .-.. .-.. / .... --- .--. . ... / .-.. --- ... –", "ALL HOPES LOST", ""),
                Question("-. --- - / -- ..- -.-. .... / - .. -- .", "NOT MUCH TIME", ""),
                Question("..-. .. -. .- .-.. / ... - .- --. . / -.-. .-.. . .- .-.", "FINAL STAGE CLEAR", "")
            }
        }}
    }
};

// Utility Functions
string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s;
}

void clearInputBuffer() { // clear the input buffer
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

bool askQuestions(const map<string, map<string, vector<Question>>>& bank, const string& level, const string& type, int& score) { // print the questions and check the answers, the questions are selected from the question bank
    vector<Question> questions = bank.at(level).at(type);
    random_device rd;
    mt19937 g(rd());

    shuffle(questions.begin(), questions.end(), g);

    int correct = 0;
    int questionIndex = 0;
    
    while (questionIndex < questions.size() && correct < 3) {
        const Question& q = questions[questionIndex];
        int attempts = 0;
        string answer;
        bool skipQuestion = false;

        while (!skipQuestion && attempts < 3) {
            endwin(); // Exit ncurses mode
            cout << "\nEncrypted Message: " << q.encrypted << endl;

            if (type == "caesar") {
                if (level == "easy") {
                    cout << "Hint: " << q.hint << endl;
                } else if (level == "medium") {
                    cout << "Hint: Try brute force..." << endl;
                    if (attempts >= 1) cout << "Extra Hint: " << q.hint << endl;
                } else if (level == "hard") {
                    cout << "Hint: " << q.hint << endl;
                }
            }

            cout << "Your Answer: ";
            getline(cin, answer);

            if (toLower(answer) == toLower(q.decrypted)) {
                cout << "Correct!" << endl;
                correct++;
                break;
            } else {
                attempts++;
                cout << "Incorrect. ";
                
                if (attempts >= 3) {
                    cout << "You've had 3 attempts.\n";
                    cout << "Would you like to try a different question or quit? (different/quit): ";
                    string choice;
                    getline(cin, choice);
                    
                    if (toLower(choice) == "quit") {
                        initscr(); // Re-enter ncurses mode
                        return false;
                    } else {
                        skipQuestion = true;
                        cout << "Moving to next question...\n";
                    }
                } else {
                    cout << "Try again. (" << attempts << "/3 attempts)\n";
                }
            }
        }
        initscr(); // Re-enter ncurses mode
        questionIndex++;
    }

    if (correct >= 3) {
        endwin();
        cout << "\nCongratulations! You've solved 3 puzzles and collected the key!\n" << endl;
        cout << "Time taken: " << totalPassed << " seconds" << endl;
        this_thread::sleep_for(chrono::milliseconds(100)); // for better display before switching screen
        initscr();
        return true;
    } else {
        endwin();
        cout << "\nYou did not solve enough puzzles. To collect the key, you need to solve 3 puzzles correctly.\n";
        cout << "You solved " << correct << " out of 3 required puzzles.\n" << endl;
        cout << "Time taken: " << totalPassed << " seconds" << endl;
        this_thread::sleep_for(chrono::milliseconds(100)); // for better display before switching screen
        initscr();
        return false;
    }
}

bool startDecryptionGame(const string& difficulty, int& score) { //start the decryption part of the game base on the difficulty level and updated score which is passed by reference
    bool escaped = false;
    string type = "caesar"; // Default to Caesar for simplicity

    if (caesarBank.count(difficulty) == 0) {
        endwin();
        cout << "Invalid difficulty. Returning to map.\n";
        initscr();
        return false;
    }

    // Start timer
    timerRunning = true;
    thread timerThread(timer);

    escaped = askQuestions(caesarBank, difficulty, type, score);

    // Stop timer
    timerRunning = false;
    timerThread.join();
    
    if (escaped) {
        score += 100; // Increment score
    }

    return escaped;
}
