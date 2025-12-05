#ifndef INTERFACES_H
#define INTERFACES_H

#include <string>
#include <vector>

using namespace std;

void PrintTableHeader(const vector<string>& headers, const vector<int>& widths);
void PrintTableRow(const vector<string>& cells, const vector<int>& widths, int rowNum = -1);
void PrintTableSeparator(const vector<int>& widths, char lineChar = '=');
void PrintTableFooter(const vector<int>& widths);
void SecurePasswordInput(string& password, bool type, bool show, bool user, bool change);
void DrawMainMenu(int selectedOption, vector<string>& options);
void DrawOtherMenu(int selectedOption, vector<string>& options, bool user);

#endif