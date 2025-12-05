#include "menus.h"
#include "interfaces.h"
#include "admin.h"
#include "user.h"
#include "budget.h"
#include "helpers.h"
#include <iostream>
#include <conio.h>

using namespace std;

void MainMenu() {
    int option = 1;
    vector<string> options = { "Вход как администратор", "Вход как пользователь"};
    while (true) {
        DrawMainMenu(option, options);
        int key = _getch();
        if (key == 224) {
            key = _getch();
            if (key == 72 && option > 1) option--;
            else if (key == 72) option = options.size();
            if (key == 80 && option < options.size()) option++;
            else if (key == 80) option = 1;
        }
        else if (key == 27) {
            SetConsoleColor(10);
            cout << "Работа программы успешно завершена!\n";
            SetConsoleColor(7);
            SaveUsers();
            SaveTechnologies();
            SaveVotes();
            SaveDepartments();
            SaveBudget();
            return;
        }
        else if (key == 13) {
            system("cls");
            switch (option) {
            case 1:
                LoginAdmin();
                break;
            case 2:
                LoginUser();
                break;
            }
        }
    }
}