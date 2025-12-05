#include "budget.h"
#include "classes.h"
#include <fstream>
#include <iostream>

using namespace std;

void SaveUsers() {
    ofstream file("users.txt");
    if (file.is_open()) {
        for (const auto& user : users) {

            file << user << "\n";
        }
        file.close();
    }
    else {
        cerr << "Ошибка сохранения пользователей!\n";
    }
}

void SaveTechnologies() {
    ofstream file("technologies.txt");
    if (file.is_open()) {
        for (const auto& tech : technologies) {
            file << tech << "\n";
        }
        file.close();
    }
    else {
        cerr << "Ошибка сохранения технологий!\n";
    }
}

void SaveVotes() {
    ofstream file("votes.txt");
    if (file.is_open()) {
        for (const auto& vote : votes) {
            file << vote << "\n";
        }
        file.close();
    }
    else {
        cerr << "Ошибка сохранения голосов!\n";
    }
}

void SaveDepartments() {
    ofstream file("departments.txt");
    if (file.is_open()) {
        for (const auto& dept : departments) {
            file << dept << "\n";
        }
        file.close();
    }
    else {
        cerr << "Ошибка сохранения отделов!\n";
    }
}

void SaveBudget() {
    ofstream file("budget.txt");
    if (file.is_open()) {
        file << companyBudget;
        file.close();
    }
    else {
        cerr << "Ошибка сохранения бюджета!\n";
    }
}

void LoadUsers() {
    ifstream file("users.txt");
    if (file.is_open()) {
        User user;
        while (file >> user) {
            users.push_back(user);
        }
        file.close();
    }
}

void LoadTechnologies() {
    ifstream file("technologies.txt");
    if (file.is_open()) {
        Technology tech;
        while (file >> tech) {
            technologies.push_back(tech);
        }
        file.close();
    }
    if (technologies.empty()) {
        technologies = {
            Technology("Искусственный интеллект", 150, 9, 8, 3),
            Technology("Квантовые вычисления", 500, 10, 7, 5),
            Technology("Блокчейн", 80, 7, 9, 4),
            Technology("Интернет вещей", 60, 8, 7, 2),
            Technology("5G сети", 200, 9, 8, 3),
            Technology("Виртуальная реальность", 120, 8, 6, 4),
            Technology("Автономные автомобили", 300, 9, 7, 6),
            Technology("Биотехнологии", 180, 10, 9, 5),
            Technology("Зеленые технологии", 90, 8, 6, 3),
            Technology("Кибербезопасность", 110, 9, 8, 4),
            Technology("Робототехника", 250, 8, 7, 5),
            Technology("Наноматериалы", 170, 7, 8, 4),
            Technology("Умные города", 220, 9, 7, 3),
            Technology("Водородная энергетика", 280, 8, 6, 5),
            Technology("Космические технологии", 400, 9, 5, 7)
        };
    }
}

void LoadVotes() {
    ifstream file("votes.txt");
    if (file.is_open()) {
        Vote vote;
        while (file >> vote) {
            votes.push_back(vote);
        }
        file.close();
    }
}

void LoadDepartments() {
    ifstream file("departments.txt");
    if (file.is_open()) {
        Department dept;
        while (file >> dept) {
            departments.push_back(dept);
        }
        file.close();
    }
    if (departments.empty()) {
        departments = {
            Department("R&D", 3),
            Department("Менеджмент", 2),
            Department("Другие отделы", 1)
        };
    }
}

void LoadBudget() {
    ifstream file("budget.txt");
    if (file.is_open()) {
        file >> companyBudget;
        file.close();
    }
}