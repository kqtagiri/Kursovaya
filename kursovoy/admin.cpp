#include "admin.h"
#include "interfaces.h"
#include "common.h"
#include "budget.h"
#include "helpers.h"
#include <iostream>
#include <conio.h>

using namespace std;

void AdminMenu() {
    int option = 1;
    vector<string> options = {
        "Управление технологиями", "Настроить голосование", "Установить бюджет",
        "Рассчитать распределение", "Сформировать отчет", "Управление отделами",
        "Просмотреть пользователей", "Управление доступом", "Статистика системы"
    };
    while (true) {
        DrawOtherMenu(option, options, 0);
        int key = _getch();
        if (key == 224) {
            key = _getch();
            if (key == 72 && option > 1) option--;
            else if (key == 72) option = options.size();
            if (key == 80 && option < options.size()) option++;
            else if (key == 80) option = 1;
        }
        else if (key == 27) {
            system("cls");
            return;
        }
        else if (key == 13) {
            system("cls");
            switch (option) {
            case 1:
                ManageTechnologiesMenu();
                break;
            case 2:
                StartVoting();
                break;
            case 3:
                SetCompanyBudget();
                break;
            case 4:
                CalculateBudgetDistribution();
                break;
            case 5:
                GenerateReport();
                break;
            case 6:
                ManageDepartments();
                break;
            case 7:
                if (users.empty()) {
                    SetConsoleColor(12);
                    cout << "Нет зарегистрированных пользователей.\n";
                    SetConsoleColor(7);
                }
                else {
                    OutputUsers();
                }
                break;
            case 8: {
                if (users.empty()) {
                    SetConsoleColor(12);
                    cout << "Нет зарегистрированных пользователей.\n";
                    SetConsoleColor(7);
                    break;
                }
                OutputUsers();
                SetConsoleColor(13);
                cout << "Введите номер пользователя для блокировки/разблокировки (1-"
                    << users.size() << "): ";
                SetConsoleColor(7);
                int index = Int();
                if (index < 1 || index > users.size()) {
                    SetConsoleColor(12);
                    cout << "\nНеверный номер!\n";
                    SetConsoleColor(7);
                    break;
                }
                if (users[index - 1].GetStatus()) {
                    users[index - 1].Ban();
                    SetConsoleColor(12);
                    cout << "\nПользователь заблокирован!\n";
                    SetConsoleColor(7);
                }
                else {
                    users[index - 1].Unban();
                    SetConsoleColor(10);
                    cout << "\nПользователь разблокирован!\n";
                    SetConsoleColor(7);
                }
                SaveUsers();
                break;
            }
            case 9:
                ShowStatistics();
                break;
            }
            Pause();
        }
    }
}

void LoginAdmin() {
    while (true) {
        string username, password = "";
        SetConsoleColor(4);
        cout << "Введите логин администратора: ";
        SetConsoleColor(7);
        username = LettersWithInt();
        system("cls");
        SecurePasswordInput(password, 1, 0, 0, 0);
        system("cls");
        password += "admiWGANJAWKMJ142142rcn13212412secretsaltrqdwcv68tyig675br75ebrutY6t56BETH87gyhbui87EDBVDFabhere43ttrfvdcDIJFGURWPKFEJWIRK4329tew8dsvjr";
        if (TransformToLower(username) == "admin" && HashPassword(password) == "vkfcbaaFUxlfcb") {
            SetConsoleColor(4);
            cout << "Авторизация успешна! Добро пожаловать, администратор!\n";
            SetConsoleColor(7);
            Pause();
            AdminMenu();
            return;
        }
        else {
            SetConsoleColor(12);
            cout << "Неверный логин или пароль!\n";
            SetConsoleColor(7);
            Pause();
            return;
        }
    }
}