#include <iostream>
#include <vector>
#include <string>
#include <algorithm> // transform() function, shuffle() function
#include <ctime> // time() function
#include <cstdlib> // rand() function, srand() function
#include <map>
#include <limits>
#include <random>
#include "decryptionalgorithms.h" // Include the header file

using namespace std;


// Caesar Cipher Question Bank
// map initialization: map<key, value> identifier = { {key, value}, {key, value} };
map<string, map<string, vector<Question>>> caesarBank = {
    {"easy", // key 1.1
        { // sub-map = value of map 1
            // key 2
            {"caesar",
                // vector of Questions
                {
                Question("wkdr sc dro locd", "math is the best", "Shift by 10"),
                Question("ngbk g mxkgz ckkqktj", "have a great weekend", "Shift by 6"),
                Question("mjqqt jajwdtsj", "hello everyone", "Shift by 5"),
                Question("exwwhuiolhv", "butterflies", "Shift by 3"),
                Question("slcls bw", "level up", "Shift by 7"),
                Question("hsr’x kmzi yt", "don’t give up", "Shift by 4"),
                Question("tegoeki jsyrh", "package found", "Shift by 4"),
                Question("lork oy uvkt", "file is open", "Shift by 6"),
                Question("vqkm bzg!", "nice try!", "Shift by 8"),
                Question("xmm xa nenw", "odd or even", "Shift by 9")
                }
            }
        }
    },
    // hints missing for medium and hard
    {"medium", // key 1.2
        { // sub-map
            // key 2
            {"caesar",
                // vector of Questions
                {
                Question("nduzs ftq ymb fa ftq faiqd", "bring the map to the tower", "Shift by 12"),
                Question("jxu tew sxqiut jxu sqj", "the dog chased the cat", "Shift by 10"),
                Question("lg tw gj fgl lg tw", "to be or not to be", "Shift by 8"),
                Question("max wktzhg atl tptdxgxw", "the dragon has awakened", "Shift by 7"),
                Question("vevixp treefk sv tivrkvu fi uvjkifpvu", "energy cannot be created or destroyed", "Shift by 9"),
                Question("xcznn dn api!", "chess is fun!", "Shift by 5"),
                Question("qeb qobxprob fp yrofba", "the treasure is buried", "Shift by 3")
                }
            }
        }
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
    }
};

// Atbash Cipher Question Bank - separate definition
map<string, map<string, vector<Question>>> atbashBank = {
    {"easy", // key 1.1
        { // sub-map
            // key 2
            {"atbash",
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
            }
        }
    },
    {"medium",
        {
            {"atbash",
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
            }
        }
    },
    {"hard",
        {
            {"atbash",
                {
                Question("BLF XZM'G XZTVWV GSV DLIWOE YB WRLMG GSV ZFNV GSRMT", "YOU CAN'T CHANGE THE WORLD", ""),
                Question("GSV WZIRMVHG LU GSV MRSRG RH LMVZ Z OMWFMVGGV LU GSV NRM", "THE DARKNESS OF THE NIGHT IS ONLY A BLINDNESS", ""),
                Question("GSV ZIRXGRGIRG LU GSV ZMXVGRG DLIWO RH Z IVNZRMXZOV UZG GSRXM FMTVSRMTVI", "THE ARCHITECTURE OF THE ANCIENT WORLD", ""),
                Question("GSV DLFXGBRG LU ORGVH RM Z ZXPFLFN RH XLFHGVMG ZMW UFMGRG", "THE VELOCITY OF LIGHT IN A VACUUM IS CONSTANT", ""),
                Question("GSV KZFMJ HLMZGZG ML. 14 RM X HFIIZM RMTLG RH Z NZFGHRKCZV", "THE PIANO SONATA NO. 14 IN C SHARP MINOR", ""),
                Question("ZNZGZGRGHR ZMW KSRHGRX ZIV GDL HZNV RHFG", "MATHEMATICS AND PHYSICS ARE TWO SIDES OF THE SAME COIN", ""),
                Question("GSV JFGNZHM ZNVXZRHGRG GSRXVMRHRG RHXLFMHS GSV MZGRG LU ZHGGRF ZMW VLMVLB", "THE QUANTUM MECHANICS THEORY EXPLAINS THE NATURE", "")
                }
            }
        }
    }
};

// Morse Code Question Bank
map<string, map<string, vector<Question>>> morseBank = {
    {"easy",
        {
            {"morse",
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
            }
        }
    },
    {"medium",
        {
            {"morse",
                {
                Question("- --- .--. / ... . -.-. .-. . - / ..-. .. .-.. .", "TOP SECRET FILE", ""),
                Question("- .... . / -.-. --- -.. . / .-- --- .-. -.- ...", "THE CODE WORKS", ""),
                Question("... . . / -.-- --- ..- / ... --- --- -.", "SEE YOU SOON", ""),
                Question(".... --- .-.. -.. / - .... . / .-.. .. -. .", "HOLD THE LINE", ""),
                Question("- .-. -.-- / .- --. .- .. -. / .-.. .- - . .-. ", "TRY AGAIN LATER", ""),
                Question("-.. --- / -.-- --- ..- / -.-. --- -.. .", "DO YOU CODE", ""),
                Question("..-. .. -. -.. / - .... . / .- -. ... .-- . .-.", "FIND THE ANSWER", "")
                }
            }
        }
    },
    {"hard",
        {
            {"morse",
                {
                Question("- .... .-. . .- - / .... .- ... / -.-. --- -- .", "THREAT HAS COME", ""),
                Question("-- .. ... ... .. --- -. / .. -. -.-. --- -- .--. .-.. . - . / -.-- . -", "MISSION INCOMPLETE YET", ""),
                Question("--. .- -- . / --- ...- . .-.", "GAME OVER", ""),
                Question("-.- . . .--. / .. - / ... . -.-. .-. . -", "KEEP IT SECRET", ""),
                Question(".- .-.. .-.. / .... --- .--. . ... / .-.. --- ... –", "ALL HOPES LOST", ""),
                Question("-. --- - / -- ..- -.-. .... / - .. -- .", "NOT MUCH TIME", ""),
                Question("..-. .. -. .- .-.. / ... - .- --. . / -.-. . .- .-.", "FINAL STAGE CLEAR", "")
                }
            }
        }
    }
};

// --- Utility Functions ---
string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(), ::tolower); // <algorithm>, transform function iterates from starting pt to ending pt and applies the function on them and store in storing pt, transform(starting pt, ending pt, storing pt, function), :: = global version of the function (avoid name clashes), tolower = a function that converts a character to lowercase
    return s;
}

void clearInputBuffer() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Ignore invalid input of size = max stream size (ignore all), stop ignoring characters when it encounters '\n'
}

bool askQuestions(const map<string, map<string, vector<Question>>>& bank, const string& level, const string& type) {
    vector<Question> questions = bank.at(level).at(type); // = bank[level][type] (but at() function check if the key exits, won't create a key if not exist)
    random_device rd; // create a random_device object called rd, random_device generates a random seed
    mt19937 g(rd()); // create a Mersenne Twister engine object named g = Random number generator, rd() provides a random seed value to g (ensures that g produces a different sequence of numbers each time the program is run

    shuffle(questions.begin(), questions.end(), g); // Use shuffle instead of random_shuffle // <algorithm>, randomly rearranges the elements in the questions vector

    int correct = 0;
    int questionIndex = 0;
    
    while (questionIndex < questions.size() && correct < 3) { // need to solve 3 puzzles to escaped the room
        const Question& q = questions[questionIndex];
        int attempts = 0;
        string answer;
        bool skipQuestion = false;

        while (!skipQuestion && attempts < 3) { // user input different || attempted 3 times
            cout << "\nEncrypted Message: " << q.encrypted << endl;

            // Logic for hints based on cipher and level
            // easy: direct hint, medium: incorrect once then hint, hard: direct hint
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
                        cout << "Returning to main menu...\n";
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
        
        questionIndex++; // user input different
    }

    if (correct >= 3) {
        cout << "\n Congratulations! You've solved 3 puzzles and escaped the room!\n" << endl;
        return true;
    } else {
        cout << "\nYou did not solve enough puzzles. To escape, you need to solve 3 puzzles correctly.\n";
        cout << "You solved " << correct << " out of 3 required puzzles. Returning to main menu.\n" << endl;
        return false;
    }
}

bool startDecryptionGame() {
    bool escaped=false; // coco
    while (!escaped) {
        cout << "\n=== Decryption Challenge: Escape Room ===\n";
        cout << "To escape the room, you must solve 3 puzzles correctly!\n";
        cout << "Choose a decryption type:\n1. Caesar Cipher\n2. Atbash Cipher\n3. Morse Code\n4. Exit\n";
        cout << "Enter choice: ";

        int typeChoice;
        
        // Check if input is valid
        if (!(cin >> typeChoice)) {
            cout << "Invalid choice. Please enter a number.\n";
            cin.clear(); // Clear error flags, allowing for further input attempts
            clearInputBuffer();
            continue;
        }
        
        clearInputBuffer();

        if (typeChoice == 4) break;

        string type;
        switch (typeChoice) {
            case 1: type = "caesar"; break;
            case 2: type = "atbash"; break;
            case 3: type = "morse"; break;
            default:
                cout << "Invalid choice. Please select a valid option.\n";
                continue;
        }

        cout << "Select difficulty (easy / medium / hard): ";
        string level;
        getline(cin, level);
        level = toLower(level);

        if ((type == "caesar" && caesarBank.count(level) == 0) ||
            (type == "atbash" && atbashBank.count(level) == 0) ||
            (type == "morse" && morseBank.count(level) == 0)) {
            cout << "Invalid level. Returning to main menu.\n";
            continue;
        }

        if (type == "caesar") {
            escaped = askQuestions(caesarBank, level, type);
        } else if (type == "atbash") {
            escaped = askQuestions(atbashBank, level, type);
        } else if (type == "morse") {
            escaped = askQuestions(morseBank, level, type);
        }
    }
    return escaped;
}
