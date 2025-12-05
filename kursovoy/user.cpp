#include "user.h"
#include "interfaces.h"
#include "common.h"
#include "budget.h"
#include "helpers.h"
#include <iostream>
#include <conio.h>

using namespace std;

void UserMenu(int pos) {
    int option = 1;
    vector<string> options = {
        "Посмотреть каталог технологий", "Проголосовать",
        "Посмотреть результаты голосования", "Поиск технологий",
        "Сортировка технологий", "Фильтрация технологий", "Сменить пароль"
    };
    while (true) {
        DrawOtherMenu(option, options, 1);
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
                OutputAllTechnologies();
                break;
            case 2:
                VoteForTechnology(pos);
                SaveVotes();
                break;
            case 3:
                ViewVotingResults(false);
                break;
            case 4:
                SearchTechnology(true);
                break;
            case 5:
                SortTechnologies(true);
                break;
            case 6:
                FilterTechnologies(true);
                break;
            case 7:
                ChangeUserPassword(pos);
                SaveUsers();
                break;
            }
            Pause();
        }
    }
}

void LoginUser() {
    int option = 1;
    vector<string> options = { "Войти в систему","Зарегистрироваться" };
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
            return;
        }
        else if (key == 13) {
            system("cls");
            switch (option) {
            case 1: {
                string username, password = "";
                SetConsoleColor(14);
                cout << "Введите логин: ";
                SetConsoleColor(7);
                username = LettersWithInt();
                system("cls");
                SecurePasswordInput(password, 1, 0, 1, 0);
                system("cls");
                bool found = false;
                for (int i = 0; i < users.size(); i++) {
                    if (TransformToLower(users[i].GetUsername()) == TransformToLower(username) && users[i].GetPassword() == HashPassword(password + users[i].GetSalt())) {
                        if (users[i].GetStatus()) {
                            currentUser = users[i];
                            SetConsoleColor(10);
                            cout << "Авторизация успешна! Добро пожаловать, " << username << "!\n";
                            SetConsoleColor(7);
                            Pause();
                            UserMenu(i);
                            return;
                        }
                        else {
                            SetConsoleColor(12);
                            cout << "Ваш аккаунт заблокирован администратором.\n";
                            SetConsoleColor(7);
                            Pause();
                            return;
                        }
                    }
                }
                SetConsoleColor(12);
                cout << "Неверный логин или пароль!\n";
                SetConsoleColor(7);
                Pause();
                break;
            }
            case 2: {
                string username, password = "", department;
                bool usernameExists;
                int deptOption = 1;
                vector<string> deptOptions;
                for (const auto& dept : departments) {
                    deptOptions.push_back(dept.GetName());
                }
                if (deptOptions.empty()) {
                    deptOptions = { "R&D", "Менеджмент", "Другие отделы" };
                }
                do {
                    usernameExists = false;
                    SetConsoleColor(14);
                    cout << "Придумайте логин: ";
                    SetConsoleColor(7);
                    username = LettersWithInt();
                    for (int i = 0; i < users.size(); i++) {
                        if (TransformToLower(users[i].GetUsername()) == TransformToLower(username)) {
                            usernameExists = true;
                            SetConsoleColor(12);
                            cout << '\n' << "Этот логин уже занят!\n";
                            SetConsoleColor(7);
                            Pause();
                            break;
                        }
                    }
                } while (usernameExists);
                system("cls");
                while (true) {
                    system("cls");
                    SetConsoleColor(14);
                    cout << "ВЫБЕРИТЕ ОТДЕЛ:\n\n";
                    SetConsoleColor(7);
                    vector<string> deptHeaders = { "№", "ОТДЕЛ" };
                    vector<int> deptWidths = { 6, 40 };
                    PrintTableHeader(deptHeaders, deptWidths);
                    for (int i = 0; i < deptOptions.size(); i++) {
                        string number = to_string(i + 1);
                        PrintTableRow({ number, deptOptions[i] }, deptWidths);
                        if (i < deptOptions.size() - 1) {
                            PrintTableSeparator(deptWidths, '-');
                        }
                    }
                    PrintTableFooter(deptWidths);
                    cout << "\nВведите номер отдела (1-" << deptOptions.size() << "): ";
                    int choice = Int();
                    if (choice >= 1 && choice <= deptOptions.size()) {
                        department = deptOptions[choice - 1];
                        break;
                    }
                    else {
                        SetConsoleColor(12);
                        cout << "\nНеверный номер! Попробуйте снова.\n";
                        SetConsoleColor(7);
                        Pause();
                    }
                }
                system("cls");
                string salt = GenerateSalt();
                SecurePasswordInput(password, 0, 1, 1, 0);
                password = HashPassword(password + salt);
                users.emplace_back(username, password, salt, department);
                system("cls");
                SetConsoleColor(10);
                cout << "Регистрация успешна! Теперь вы можете войти в систему.\n";
                SetConsoleColor(7);
                SaveUsers();
                Pause();
                return;
            }
            }
        }
    }
}