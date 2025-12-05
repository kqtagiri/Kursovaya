#include "interfaces.h"
#include "helpers.h"
#include "mistakes.h"
#include <iostream>
#include <iomanip>
#include <conio.h>
#include <windows.h>

using namespace std;

void PrintTableHeader(const vector<string>& headers, const vector<int>& widths) {
    cout << "+";
    for (int i = 0; i < widths.size(); i++) {
        cout << string(widths[i] + 2, '=') << (i == widths.size() - 1 ? "+" : "=");
    }
    cout << "\n";
    cout << "|";
    for (int i = 0; i < headers.size(); i++) {
        cout << " " << left << setw(widths[i]) << headers[i] << " |";
    }
    cout << "\n";
    cout << "+";
    for (int i = 0; i < widths.size(); i++) {
        cout << string(widths[i] + 2, '=') << (i == widths.size() - 1 ? "+" : "=");
    }
    cout << "\n";
}

void PrintTableRow(const vector<string>& cells, const vector<int>& widths, int rowNum) {
    cout << "|";
    for (int i = 0; i < cells.size(); i++) {
        string cellContent = cells[i];
        if (cellContent.length() > (size_t)widths[i]) {
            cellContent = cellContent.substr(0, widths[i] - 3) + "...";
        }
        if (i == 0 && rowNum > 0) {
            SetConsoleColor(11);
            cout << " " << left << setw(widths[i]) << cellContent;
            SetConsoleColor(7);
            cout << " |";
        }
        else {
            cout << " " << left << setw(widths[i]) << cellContent << " |";
        }
    }
    cout << "\n";
}

void PrintTableSeparator(const vector<int>& widths, char lineChar) {
    cout << "+";
    for (int i = 0; i < widths.size(); i++) {
        cout << string(widths[i] + 2, lineChar) << (i == widths.size() - 1 ? "+" : "+");
    }
    cout << "\n";
}

void PrintTableFooter(const vector<int>& widths) {
    cout << "+";
    for (int i = 0; i < widths.size(); i++) {
        cout << string(widths[i] + 2, '=') << (i == widths.size() - 1 ? "+" : "=");
    }
    cout << "\n";
}

void SecurePasswordInput(string& password, bool type, bool show, bool user, bool change) {
    password.clear();
    int x, MAXLENGTH = 32, strength = 0;
    char symbol = ' ';
    bool Upper = false, Digit = false;
    if (user) {
        SetConsoleColor(14);
    }
    else {
        SetConsoleColor(4);
    }
    if (!change) {
        if (!type) {
            cout << "Ïðèäóìàéòå ïàðîëü: ";
            x = 19;
        }
        else {
            cout << "Ââåäèòå ïàðîëü: ";
            x = 16;
        }
    }
    else {
        x = 41;
    }
    SetConsoleColor(7);
    while (symbol != 13) {
        SetConsoleColor(7);
        bool Upper = false, Digit = false;
        strength = 0;
        symbol = PasswordLetters();
        SetCursorPosition(x + password.size(), 0);
        if (symbol == 13) {
            break;
        }
        if (symbol == 8) {
            if (!password.empty()) {
                password.pop_back();
                cout << "\b \b";
            }
        }
        else if (password.size() == MAXLENGTH) {
            continue;
        }
        else {
            password += symbol;
            cout << '*';
        }
        if (show) {
            for (int i = 0; i < password.size(); i++) {
                if (password[i] >= '0' && password[i] <= '9') {
                    Digit = true;
                }
                else if (password[i] >= 'A' && password[i] <= 'Z') {
                    Upper = true;
                }
            }
            SetCursorPosition(0, 1);
            cout << string(20, ' ');
            SetCursorPosition(0, 1);
            if (Upper)
                strength++;
            if (Digit)
                strength++;
            switch (strength) {
            case 0:
                SetConsoleColor(12);
                cout << "Ñëàáûé ïàðîëü";
                break;
            case 1:
                if (password.size() >= 6) {
                    SetConsoleColor(14);
                    cout << "Ñðåäíèé ïàðîëü";
                }
                else {
                    SetConsoleColor(12);
                    cout << "Ñëàáûé ïàðîëü";
                }
                break;
            case 2:
                if (password.size() >= 10) {
                    SetConsoleColor(10);
                    cout << "Ñëîæíûé ïàðîëü";
                }
                else if (password.size() >= 6) {
                    SetConsoleColor(14);
                    cout << "Ñðåäíèé ïàðîëü";
                }
                else {
                    SetConsoleColor(12);
                    cout << "Ñëàáûé ïàðîëü";
                }
                break;
            }
        }
    }
}

void DrawMainMenu(int selectedOption, vector<string>& options) {
    SetCursorPosition(0, 0);
    cout << '+' << string(28, '=') << '+' << endl;
    cout << "| ";
    SetConsoleColor(14);
    cout << setw(19) << right << "ÃËÀÂÍÎÅ ÌÅÍÞ";
    SetConsoleColor(7);
    cout << setw(9) << " |" << left << endl;
    cout << '+' << string(28, '=') << '+' << endl;
    for (int i = 0; i < options.size(); i++) {
        cout << "| ";
        if (i + 1 == selectedOption) {
            SetConsoleColor(14);
            cout << "> " << setw(24) << options[i];
            SetConsoleColor(7);
            cout << " |" << endl;
        }
        else {
            cout << "  " << setw(24) << options[i] << " |" << endl;
        }
    }
    cout << '+' << string(28, '=') << '+' << endl;
}

void DrawOtherMenu(int selectedOption, vector<string>& options, bool user) {
    SetCursorPosition(0, 0);
    cout << '+' << string(41, '=') << '+' << endl;
    cout << "| ";
    if (!user) {
        SetConsoleColor(4);
        cout << setw(29) << right << "ÌÅÍÞ ÀÄÌÈÍÈÑÒÐÀÒÎÐÀ";
        SetConsoleColor(7);
        cout << setw(12) << " |" << left << endl;
    }
    else {
        SetConsoleColor(14);
        cout << setw(28) << right << "ÌÅÍÞ ÏÎËÜÇÎÂÀÒÅËß";
        SetConsoleColor(7);
        cout << setw(13) << " |" << left << endl;
    }
    cout << '+' << string(41, '=') << '+' << endl;
    for (int i = 0; i < options.size(); i++) {
        cout << "| ";
        if (i + 1 == selectedOption) {
            if (!user)
                SetConsoleColor(4);
            else
                SetConsoleColor(14);
            cout << "> " << setw(37) << options[i];
            SetConsoleColor(7);
            cout << " |" << endl;
        }
        else {
            cout << "  " << setw(37) << options[i] << " |" << endl;
        }
    }
    cout << '+' << string(41, '=') << '+' << endl;
}