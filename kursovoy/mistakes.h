#ifndef MiSTAKES_H
#define MISTAKES_H
#include <iostream>
#include <windows.h>
#include <iomanip>
#include <string>
#include <conio.h>
#include <vector>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <map>
#include <memory> 
#include <stdexcept>

int Int();
double Double();
std::string OnlySmallLetters();
std::string OnlyHighLetters();
std::string OnlyLetters();
std::string LettersWithInt();
std::string WithRussianLetters();
std::string StringForFilter();
int IntForFilter();
double DoubleForFilter();
std::string OnlyRussianLetters();
char PasswordLetters();
std::string TransformToLower(std::string s);
void SortCollection(std::vector<int>& collection);

#endif