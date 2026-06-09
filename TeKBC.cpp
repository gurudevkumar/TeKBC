#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <cstdlib>
#include <cctype>
#include <windows.h>
#include <conio.h>
 
using namespace std;
 
// ─── Data Structure ───────────────────────────────────────────────────────────
struct Quiz {
    char str[300];
    char a[50];
    char b[50];
    char c[50];
    char d[50];
    char right;
};
 
// ─── Global State ─────────────────────────────────────────────────────────────
Quiz q;
static int life_50   = 1;
static int life_skip = 1;
 
// ─── Console Helpers ──────────────────────────────────────────────────────────
void gotoxy(short x, short y) {
    COORD pos = {x, y};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}
 
int wherex() {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    return csbi.dwCursorPosition.X;
}
 
int wherey() {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    return csbi.dwCursorPosition.Y;
}
 
// ─── Forward Declarations ─────────────────────────────────────────────────────
char showQuestion(int n);
void help();
void rules();
void homepage();
int  startGame();
int  editScore(int n);
int  lifelines();
char isValidTimer(char option, int timer, int time);
char isValidNoTimer(char option);
 
// ─── Homepage ─────────────────────────────────────────────────────────────────
void homepage() {
    system("cls");
    cout << "\t\t\tC++ PROGRAM QUIZ GAME\n";
    cout << "\n\t\t________________________________________";
    cout << "\n\t\t\t   WELCOME ";
    cout << "\n\t\t\t      to ";
    cout << "\n\t\t\t   THE GAME ";
    cout << "\n\t\t________________________________________";
    cout << "\n\t\t________________________________________";
    cout << "\n\t\t   BECOME A CROREPATI!!!!!!!!!!!    ";
    cout << "\n\t\t________________________________________";
    cout << "\n\t\t________________________________________";
    cout << "\n\t\t > Press S to start the game";
    cout << "\n\t\t > Press H for help            ";
    cout << "\n\t\t > Press Q to quit             ";
    cout << "\n\t\t________________________________________\n\n";
}
 
// ─── Help Screen ──────────────────────────────────────────────────────────────
void help() {
    system("cls");
    cout << "It is a Technical Quiz Game consisting of C programming questions!!\n";
    cout << "\nThere are total 15 questions. Answer all correctly to become a Crorepati.";
    cout << "\n\nYou get 30 seconds for the first 5 questions, 60 seconds for the next 5.";
    cout << "\nAfter that you have unlimited time.";
    cout << "\n\nLifelines:";
    cout << "\n  50-50 : Choose 2 answers for the same question.";
    cout << "\n  SKIP  : Request a different question.";
    cout << "\n\nYou can quit anytime and keep your current prize money.";
    cout << "\nWrong answer? You fall back to the last checkpoint:";
    cout << "\n  Q1-5  wrong → Rs. 0";
    cout << "\n  Q6-10 wrong → Rs. 10,000";
    cout << "\n  Q11-15 wrong → Rs. 3,20,000";
    cout << "\n\n\n\tPress any key to return to Welcome page!!";
    _getch();
    homepage();
    char choice = toupper(_getch());
    // re-enter main loop (handled in main)
}
 
// ─── Rules Screen ─────────────────────────────────────────────────────────────
void rules() {
    system("cls");
    cout << "\nThere are total 15 questions. Answer all correctly to become a Crorepati.";
    cout << "\n\nYou get 30 seconds for the first 5 questions, 60 seconds for the next 5.";
    cout << "\nAfter that you have unlimited time.";
    cout << "\n\nLifelines:";
    cout << "\n  50-50 : Choose 2 answers for the same question.";
    cout << "\n  SKIP  : Request a different question.";
    cout << "\n\nYou can quit anytime and keep your current prize money.";
    cout << "\nWrong answer falls back to the last checkpoint.";
    cout << "\n\n\n\tPress any key to Start!!";
    _getch();
}
 
// ─── Prize Money Table ────────────────────────────────────────────────────────
int editScore(int n) {
    int prizes[] = {
        1000, 2000, 3000, 5000, 10000,
        20000, 40000, 80000, 160000, 320000,
        640000, 1250000, 2500000, 5000000, 10000000
    };
    return prizes[n];
}
 
// ─── Show Question from File ──────────────────────────────────────────────────
char showQuestion(int n) {
    ifstream fp("Quiz.txt", ios::binary);
    if (!fp) {
        cout << "\nERROR: Could not open Quiz.txt! Make sure it exists in the same folder.\n";
        _getch();
        exit(1);
    }
    streampos offset = sizeof(q) * n;
    fp.seekg(offset);
    fp.read(reinterpret_cast<char*>(&q), sizeof(q));
    fp.close();
 
    cout << "\n" << q.str << "\n\n";
    cout << left;
    cout.width(30); cout << q.a;
    cout.width(30); cout << q.b << "\n";
    cout.width(30); cout << q.c;
    cout.width(30); cout << q.d << "\n";
 
    return q.right;
}
 
// ─── Lifeline Menu ────────────────────────────────────────────────────────────
int lifelines() {
    int lifeline = 0;
    if (life_50)   cout << "\nPress 1 for 50-50\t";
    if (life_skip) cout << "Press 2 for SKIP\t";
    lifeline = _getche();
    while (lifeline != '1' && lifeline != '2') {
        cout << "\nPlease enter a valid choice!\t";
        lifeline = _getche();
    }
    if (lifeline == '1') { life_50--;   return 1; }
    else                 { life_skip--; return 2; }
}
 
// ─── Input Validation (with timer) ───────────────────────────────────────────
char isValidTimer(char option, int timer, int timeLimit) {
    bool hasLifeline = (life_50 || life_skip);
    auto isValidChar = [&](char c) {
        if (hasLifeline)
            return (c=='A'||c=='B'||c=='C'||c=='D'||c=='Q'||c=='L');
        else
            return (c=='A'||c=='B'||c=='C'||c=='D'||c=='Q');
    };
 
    if (!isValidChar(option)) {
        cout << "\nPlease enter a valid choice!\t";
        int x = wherex(), y = wherey();
        for (int i = timer; i <= timeLimit; i++) {
            gotoxy(75, 4);
            cout << i;
            gotoxy(x, y);
            if (!isValidChar(option)) {
                if (_kbhit()) option = toupper(_getch());
                Sleep(1000);
            } else break;
        }
        gotoxy(x, y);
    }
    return option;
}
 
// ─── Input Validation (no timer) ─────────────────────────────────────────────
char isValidNoTimer(char option) {
    bool hasLifeline = (life_50 || life_skip);
    auto isValid = [&](char c) {
        if (hasLifeline)
            return (c=='A'||c=='B'||c=='C'||c=='D'||c=='Q'||c=='L');
        else
            return (c=='A'||c=='B'||c=='C'||c=='D'||c=='Q');
    };
    if (!isValid(option)) {
        cout << "\nPlease enter a valid choice!\t";
        while (!isValid(option))
            option = toupper(_getch());
    }
    return option;
}
 
// ─── Main Game Loop ───────────────────────────────────────────────────────────
int startGame() {
    int prize = 0;
    bool arr[15] = {false};
    char answer, option = '0';
 
    system("cls");
    rules();
    system("cls");
 
    srand(static_cast<unsigned>(time(0)));
 
    for (int i = 0; i < 15; i++) {
        system("cls");
 
        // Show available lifelines
        cout << "\n\tAvailable Lifelines: ";
        if (life_50)               cout << "\t50-50";
        if (life_skip)             cout << "\tSKIP";
        if (!life_50 && !life_skip) cout << "No Lifelines Available!!";
        if (life_50 || life_skip)  cout << "\n\tPress Q to quit and L for lifeline!!\n";
        else                       cout << "\n\tPress Q to quit!!\n";
 
        // Pick a random unused question
        int r;
        for (int j = 0; j < 10; ++j) {
            r = rand() % 15;
            if (!arr[r]) { arr[r] = true; break; }
            else j--;
        }
 
        int money = editScore(i);
        cout << "\nQ. " << (i+1) << "\t\tPrize Money: " << money << "\t\tWinning: " << prize << "\n";
 
        answer = showQuestion(r);
        cout << "\nChoose your answer: ";
        int x = wherex(), y = wherey();
 
        option = '0';
 
        // ── Timer logic by level ──────────────────────────────────────────
        if (i < 5) {
            // 30 seconds
            for (int timer = 1; timer <= 30; timer++) {
                gotoxy(75, 4);
                cout << timer;
                gotoxy(x, y);
                if (_kbhit()) {
                    option = toupper(_getch());
                    option = isValidTimer(option, timer, 30);
                    break;
                }
                Sleep(1000);
            }
            if (option == '0') { cout << "Sorry, you ran out of time!!"; i--; }
            prize = 0;
        }
        else if (i < 10) {
            // 60 seconds
            for (int timer = 1; timer <= 60; timer++) {
                gotoxy(75, 4);
                cout << timer;
                gotoxy(x, y);
                if (_kbhit()) {
                    option = toupper(_getch());
                    option = isValidTimer(option, timer, 60);
                    break;
                }
                Sleep(1000);
            }
            if (option == '0') { cout << "Sorry, you ran out of time!!"; i--; }
            prize = 10000;
        }
        else {
            // No timer
            option = toupper(_getch());
            option = isValidNoTimer(option);
            prize = 320000;
        }
 
        Sleep(1000);
 
        // ── Handle choice ─────────────────────────────────────────────────
        if (option == 'Q') {
            break;
        }
        else if (option == 'L') {
            int ll = lifelines();
            if (ll == 1) {
                // 50-50: two chances
                cout << "\nChoose your first option: ";
                option = toupper(_getch());
                if (option == answer) {
                    cout << "Correct Answer!!";
                    Sleep(2000);
                    prize = editScore(i);
                } else {
                    cout << "\nChoose your second option: ";
                    option = toupper(_getch());
                    if (option == answer) {
                        cout << "Correct Answer!!";
                        Sleep(2000);
                        prize = editScore(i);
                    } else {
                        cout << "Wrong Answer!!";
                        break;
                    }
                }
            } else {
                // SKIP: redo this question slot
                i--;
                Sleep(2000);
                continue;
            }
        }
        else if (option != answer) {
            if (option != '0') cout << "Wrong Answer!!";
            break;
        }
        else {
            cout << "Correct Answer!!";
            Sleep(2000);
            prize = editScore(i);
        }
    }
    return prize;
}
 
// ─── Entry Point ──────────────────────────────────────────────────────────────
int main() {
    string playerName;
    int prize = 0;
    char choice;
 
    while (true) {
        homepage();
        choice = toupper(_getch());
 
        if (choice == 'Q') {
            exit(0);
        } else if (choice == 'H') {
            system("cls");
            cout << "It is a Technical Quiz Game consisting of C programming questions!!\n";
            cout << "\nThere are total 15 questions. Answer all correctly to become a Crorepati.";
            cout << "\n\nYou get 30 seconds for the first 5 questions, 60 seconds for the next 5.";
            cout << "\nAfter that you have unlimited time.";
            cout << "\n\nLifelines:";
            cout << "\n  50-50 : Choose 2 answers for the same question.";
            cout << "\n  SKIP  : Request a different question.";
            cout << "\n\nYou can quit anytime and keep your current prize money.";
            cout << "\nWrong answer? You fall back to the last checkpoint:";
            cout << "\n  Q1-5  wrong → Rs. 0";
            cout << "\n  Q6-10 wrong → Rs. 10,000";
            cout << "\n  Q11-15 wrong → Rs. 3,20,000";
            cout << "\n\n\n\tPress any key to return to Welcome page!!";
            _getch();
        } else if (choice == 'S') {
            system("cls");
            cout << "\n\n\n\n\n\t\t\tEnter your name: ";
            getline(cin, playerName);
            prize = startGame();
 
            // ── Result ────────────────────────────────────────────────────
            if (prize == 0)
                cout << "\n\n\t\t Sorry!! " << playerName << "\n\n\t\tYou didn't win any money.";
            else if (prize == 10000000)
                cout << "\n\n\t\t Congratulations!!! " << playerName << " you are now a Crorepati!"
                     << "\n\n\t\tYou Won Rs. " << prize;
            else
                cout << "\n\n\t\t Congratulations!!! " << playerName
                     << "\n\n\t\tYou Won Rs. " << prize;
 
            cout << "\n\n\tPress any key to exit...";
            _getch();
            break;
        } else {
            cout << "Please enter a valid choice!!";
            _getch();
        }
    }
    return 0;
}