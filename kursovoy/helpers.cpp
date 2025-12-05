#include "helpers.h"
#include "mistakes.h"
#include <windows.h>
#include <iostream>
#include <ctime>
#include <cstdlib>
#include <stdexcept>

using namespace std;

string GenerateSalt() {
    string randomSalt = "";
    string alph = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    srand(time(0));
    int temp;
    for (int i = 0; i < 500; i++) {
        temp = rand() % 62;
        randomSalt += alph[temp];
    }
    return randomSalt;
}

string HashPassword(string ssalt) {
    string alph = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    long long sum = 0;
    string hash = "";
    for (int i = 0; i < ssalt.size(); i++) {
        sum += ssalt[i];
    }
    while (sum) {
        hash += alph[sum % alph.size()];
        sum /= 2;
    }
    return hash;
}

void Pause() {
    SetConsoleColor(8);
    cout << "\nНажмите любую клавишу чтобы продолжить...";
    _getch();
    system("cls");
    SetConsoleColor(7);
}

void SetConsoleColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void SetCursorPosition(int x, int y) {
    COORD coord = { static_cast<SHORT>(x), static_cast<SHORT>(y) };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void HideConsoleCursor() {
    HANDLE handleOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(handleOutput, &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(handleOutput, &cursorInfo);
}