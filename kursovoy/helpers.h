#ifndef HELPERS_H
#define HELPERS_H

#include <string>
#include <vector>
#include <stdexcept>

using namespace std;

namespace Helpers {
    template<typename T>
    bool ValidateRange(T value, T min, T max) {
        return value >= min && value <= max;
    }
    static double SafeDivide(double numerator, double denominator) {
        if (denominator == 0) {
            throw runtime_error("Деление на ноль");
        }
        return numerator / denominator;
    }
    static int functionCallCount = 0;
    static void IncrementCallCount() {
        functionCallCount++;
    }
    static int GetCallCount() {
        return functionCallCount;
    }
}

string GenerateSalt();
string HashPassword(string s);
void Pause();
void SetConsoleColor(int color);
void SetCursorPosition(int x, int y);
void HideConsoleCursor();

#endif