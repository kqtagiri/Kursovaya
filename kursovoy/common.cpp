#include "common.h"
#include "interfaces.h"
#include "helpers.h"
#include "classes.h"
#include "budget.h"
#include "templates.h"
#include "mistakes.h"
#include <iostream>
#include <algorithm>
#include <map>
#include <memory>
#include <conio.h>
#include <stdexcept>

using namespace std;

void AddTechnology() {
    try {
        string name;
        double cost;
        int usefulness, profitability, risks;
        SetConsoleColor(13);
        cout << "Введите название технологии: ";
        SetConsoleColor(7);
        name = WithRussianLetters();
        SetConsoleColor(13);
        cout << "\nВведите стоимость разработки (млн руб): ";
        SetConsoleColor(7);
        do {
            cost = Int();
            if (cost <= 0) {
                SetConsoleColor(12);
                cout << "\nСтоимость должна быть положительной: ";
                SetConsoleColor(7);
            }
        } while (cost <= 0);
        SetConsoleColor(13);
        cout << "\nВведите оценку полезности (1-10): ";
        SetConsoleColor(7);
        do {
            usefulness = Int();
            if (usefulness < 1 || usefulness > 10) {
                SetConsoleColor(12);
                cout << "\nНеверный ввод. Оценка должна быть от 1 до 10: ";
                SetConsoleColor(7);
            }
        } while (usefulness < 1 || usefulness > 10);
        if (!Helpers::ValidateRange(usefulness, 1, 10)) {
            throw out_of_range("Полезность должна быть от 1 до 10");
        }
        SetConsoleColor(13);
        cout << "\nВведите оценку прибыльности (1-10): ";
        SetConsoleColor(7);
        do {
            profitability = Int();
            if (profitability < 1 || profitability > 10) {
                SetConsoleColor(12);
                cout << "\nНеверный ввод. Оценка должна быть от 1 до 10: ";
                SetConsoleColor(7);
            }
        } while (profitability < 1 || profitability > 10);
        SetConsoleColor(13);
        cout << "\nВведите оценку рисков (1-10): ";
        SetConsoleColor(7);
        do {
            risks = Int();
            if (risks < 1 || risks > 10) {
                SetConsoleColor(12);
                cout << "\nНеверный ввод. Оценка должна быть от 1 до 10: ";
                SetConsoleColor(7);
            }
        } while (risks < 1 || risks > 10);
        Technology newTech(name, cost, usefulness, profitability, risks);
        technologies.push_back(newTech);
        SetConsoleColor(10);
        cout << "\nТехнология успешно добавлена!\n";
        SetConsoleColor(7);
        Helpers::IncrementCallCount();
    }
    catch (const exception& e) {
        SetConsoleColor(12);
        cout << "Ошибка при добавлении технологии: " << e.what() << endl;
        SetConsoleColor(7);
        Pause();
        throw;
    }
}

void OutputAllTechnologies() {
    if (technologies.empty()) {
        SetConsoleColor(12);
        cout << "Нет данных о технологиях.\n";
        SetConsoleColor(7);
        return;
    }
    vector<string> headers = { "№", "Название технологии", "Стоимость", "Полезность", "Прибыльность", "Риски", "Рейтинг", "Бюджет" };
    vector<int> widths = { 6, 30, 15, 15, 15, 10, 10, 15 };
    for (int i = 0; i < technologies.size(); i++) {
        widths[0] = max(widths[0], (int)to_string(i + 1).length());
        widths[1] = max(widths[1], (int)technologies[i].GetName().length() + 2);
        widths[2] = max(widths[2], (int)to_string((int)technologies[i].GetCost()).length() + 8);
        widths[6] = max(widths[6], (int)to_string((int)technologies[i].GetRating()).length() + 6);
        widths[7] = max(widths[7], (int)to_string((int)technologies[i].GetAllocatedBudget()).length() + 8);
    }
    vector<int> minWidths = { 6, 25, 12, 12, 12, 8, 10, 15 };
    for (int i = 0; i < widths.size(); i++) {
        if (widths[i] < minWidths[i]) {
            widths[i] = minWidths[i];
        }
    }
    PrintTableHeader(headers, widths);
    for (int i = 0; i < technologies.size(); ++i) {
        vector<string> row = {
            to_string(i + 1),
            technologies[i].GetName(),
            to_string((int)technologies[i].GetCost()) + " млн",
            to_string(technologies[i].GetUsefulness()) + "/10",
            to_string(technologies[i].GetProfitability()) + "/10",
            to_string(technologies[i].GetRisks()) + "/10",
            to_string(technologies[i].GetRating()).substr(0, 4) + "%",
            to_string(technologies[i].GetAllocatedBudget()).substr(0, 5) + " млн"
        };
        PrintTableRow(row, widths);
        if (i < technologies.size() - 1) {
            PrintTableSeparator(widths, '-');
        }
    }
    PrintTableFooter(widths);
}

void EditTechnology(int index) {
    if (index < 0 || index >= technologies.size()) {
        SetConsoleColor(12);
        cout << "Неверный индекс!\n";
        SetConsoleColor(7);
        return;
    }
    int option = 1;
    vector<string> options = {
        "Изменить название", "Изменить стоимость", "Изменить полезность",
        "Изменить прибыльность", "Изменить риски"
    };
    while (true) {
        system("cls");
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
            return;
        }
        else if (key == 13) {
            system("cls");
            switch (option) {
            case 1: {
                SetConsoleColor(13);
                cout << "Текущее название: " << technologies[index].GetName() << endl;
                cout << "Введите новое название: ";
                SetConsoleColor(7);
                string newName;
                newName = WithRussianLetters();
                technologies[index].SetName(newName);
                SetConsoleColor(10);
                cout << "\nНазвание изменено!\n";
                SetConsoleColor(7);
                break;
            }
            case 2: {
                SetConsoleColor(13);
                cout << "Текущая стоимость: " << technologies[index].GetCost() << " млн руб" << endl;
                cout << "Введите новую стоимость (млн руб): ";
                SetConsoleColor(7);
                double newCost;
                do {
                    newCost = Int();
                    if (newCost <= 0) {
                        SetConsoleColor(12);
                        cout << "\nСтоимость должна быть положительной: ";
                        SetConsoleColor(7);
                    }
                } while (newCost <= 0);
                technologies[index].SetCost(newCost);
                SetConsoleColor(10);
                cout << "\nСтоимость изменена!\n";
                SetConsoleColor(7);
                break;
            }
            case 3: {
                SetConsoleColor(13);
                cout << "Текущая полезность: " << technologies[index].GetUsefulness() << "/10" << endl;
                cout << "Введите новую оценку полезности (1-10): ";
                SetConsoleColor(7);
                int newUsefulness;
                do {
                    newUsefulness = Int();
                    if (newUsefulness < 1 || newUsefulness > 10) {
                        SetConsoleColor(12);
                        cout << "\nНеверный ввод. Оценка должна быть от 1 до 10: ";
                        SetConsoleColor(7);
                    }
                } while (newUsefulness < 1 || newUsefulness > 10);
                technologies[index].SetUsefulness(newUsefulness);
                SetConsoleColor(10);
                cout << "\nПолезность изменена!\n";
                SetConsoleColor(7);
                break;
            }
            case 4: {
                SetConsoleColor(13);
                cout << "Текущая прибыльность: " << technologies[index].GetProfitability() << "/10" << endl;
                cout << "Введите новую оценку прибыльности (1-10): ";
                SetConsoleColor(7);
                int newProfitability;
                do {
                    newProfitability = Int();
                    if (newProfitability < 1 || newProfitability > 10) {
                        SetConsoleColor(12);
                        cout << "\nНеверный ввод. Оценка должна быть от 1 до 10: ";
                        SetConsoleColor(7);
                    }
                } while (newProfitability < 1 || newProfitability > 10);
                technologies[index].SetProfitability(newProfitability);
                SetConsoleColor(10);
                cout << "\nПрибыльность изменена!\n";
                SetConsoleColor(7);
                break;
            }
            case 5: {
                SetConsoleColor(13);
                cout << "Текущие риски: " << technologies[index].GetRisks() << "/10" << endl;
                cout << "Введите новую оценку рисков (1-10): ";
                SetConsoleColor(7);
                int newRisks;
                do {
                    newRisks = Int();
                    if (newRisks < 1 || newRisks > 10) {
                        SetConsoleColor(12);
                        cout << "\nНеверный ввод. Оценка должна быть от 1 до 10: ";
                        SetConsoleColor(7);
                    }
                } while (newRisks < 1 || newRisks > 10);
                technologies[index].SetRisks(newRisks);
                SetConsoleColor(10);
                cout << "\nРиски изменены!\n";
                SetConsoleColor(7);
                break;
            }
            }
            Pause();
        }
    }
}

void DeleteTechnology() {
    if (technologies.empty()) {
        SetConsoleColor(12);
        cout << "Нет технологий для удаления.\n";
        SetConsoleColor(7);
        return;
    }
    OutputAllTechnologies();
    SetConsoleColor(13);
    cout << "Введите номер технологии для удаления (1-" << technologies.size() << "): ";
    SetConsoleColor(7);
    int index = Int();
    if (index < 1 || index > technologies.size()) {
        SetConsoleColor(12);
        cout << "\nНеверный номер!\n";
        SetConsoleColor(7);
        return;
    }
    votes.erase(remove_if(votes.begin(), votes.end(),
        [&](const Vote& vote) { return vote.technologyName == technologies[index - 1].GetName(); }),
        votes.end());
    technologies.erase(technologies.begin() + index - 1);
    SetConsoleColor(10);
    cout << "\nТехнология успешно удалена!\n";
    SetConsoleColor(7);
}

void ManageTechnologiesMenu() {
    int techOption = 1;
    vector<string> techOptions = {
        "Добавить технологию", "Редактировать технологию",
        "Удалить технологию", "Просмотреть все технологии",
        "Поиск технологий", "Сортировка технологий", "Фильтрация технологий"
    };
    while (true) {
        DrawOtherMenu(techOption, techOptions, 0);
        int key = _getch();
        if (key == 224) {
            key = _getch();
            if (key == 72 && techOption > 1) techOption--;
            else if (key == 72) techOption = techOptions.size();
            if (key == 80 && techOption < techOptions.size()) techOption++;
            else if (key == 80) techOption = 1;
        }
        else if (key == 27) {
            return;
        }
        else if (key == 13) {
            system("cls");
            switch (techOption) {
            case 1:
                AddTechnology();
                SaveTechnologies();
                break;
            case 2: {
                if (technologies.empty()) {
                    SetConsoleColor(12);
                    cout << "Нет технологий для редактирования.\n";
                    SetConsoleColor(7);
                }
                else {
                    OutputAllTechnologies();
                    SetConsoleColor(13);
                    cout << "Введите номер технологии для редактирования (1-"
                        << technologies.size() << "): ";
                    SetConsoleColor(7);
                    int index = Int();
                    if (index >= 1 && index <= technologies.size()) {
                        EditTechnology(index - 1);
                        SaveTechnologies();
                    }
                    else {
                        SetConsoleColor(12);
                        cout << "\nНеверный номер!\n";
                        SetConsoleColor(7);
                    }
                }
                break;
            }
            case 3:
                DeleteTechnology();
                SaveTechnologies();
                SaveVotes();
                break;
            case 4:
                OutputAllTechnologies();
                break;
            case 5:
                SearchTechnology(false);
                break;
            case 6:
                SortTechnologies(false);
                break;
            case 7:
                FilterTechnologies(false);
                break;
            }
            Pause();
        }
    }
}

void SearchTechnology(bool user) {
    if (technologies.empty()) {
        SetConsoleColor(12);
        cout << "Нет технологий для поиска.\n";
        SetConsoleColor(7);
        return;
    }
    int option = 1;
    vector<string> options = {
        "Поиск по названию", "Поиск по стоимости", "Поиск по рейтингу",
        "Поиск по выделенному бюджету"
    };
    while (true) {
        DrawOtherMenu(option, options, user);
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
            vector<Technology> foundTechnologies;
            if (option == 5) return;
            SearchOptionsHandler(option, foundTechnologies);
            if (!foundTechnologies.empty()) {
                SetConsoleColor(10);
                cout << "\nНайдено технологий: " << foundTechnologies.size() << "\n\n";
                SetConsoleColor(7);
                vector<string> techHeaders = { "№", "Название технологии", "Стоимость", "Полезность", "Прибыльность", "Риски", "Рейтинг", "Бюджет" };
                vector<int> techWidths = { 4, 25, 12, 12, 12, 8, 10, 15 };
                for (int i = 0; i < foundTechnologies.size(); i++) {
                    techWidths[0] = max(techWidths[0], (int)to_string(i + 1).length());
                    techWidths[1] = max(techWidths[1], (int)foundTechnologies[i].GetName().length());
                    techWidths[2] = max(techWidths[2], (int)to_string((int)foundTechnologies[i].GetCost()).length() + 4);
                    techWidths[6] = max(techWidths[6], (int)to_string((int)foundTechnologies[i].GetRating()).length() + 2);
                    techWidths[7] = max(techWidths[7], (int)to_string((int)foundTechnologies[i].GetAllocatedBudget()).length() + 4);
                }
                PrintTableHeader(techHeaders, techWidths);
                for (int i = 0; i < foundTechnologies.size(); ++i) {
                    vector<string> row = {
                        to_string(i + 1),
                        foundTechnologies[i].GetName(),
                        to_string((int)foundTechnologies[i].GetCost()) + " млн",
                        to_string(foundTechnologies[i].GetUsefulness()),
                        to_string(foundTechnologies[i].GetProfitability()),
                        to_string(foundTechnologies[i].GetRisks()),
                        to_string((int)foundTechnologies[i].GetRating()).substr(0, 4) + "%",
                        to_string((int)foundTechnologies[i].GetAllocatedBudget()).substr(0, 5) + " млн"
                    };
                    if (i < foundTechnologies.size() - 1) {
                        PrintTableRow(row, techWidths, i + 1);
                        PrintTableSeparator(techWidths, '-');
                    }
                    else {
                        PrintTableRow(row, techWidths, i + 1);
                    }
                }
                PrintTableFooter(techWidths);
            }
            else {
                SetConsoleColor(12);
                cout << "\nТехнологии не найдены!\n";
                SetConsoleColor(7);
            }
            Pause();
        }
    }
}

void SortTechnologies(bool user) {
    if (technologies.empty()) {
        SetConsoleColor(12);
        cout << "Нет технологий для сортировки.\n";
        SetConsoleColor(7);
        return;
    }
    int option = 1;
    vector<string> options = {
        "Сортировать по названию", "Сортировать по стоимости",
        "Сортировать по рейтингу", "Сортировать по выделенному бюджету",
        "Сортировать по полезности", "Сортировать по прибыльности",
        "Сортировать по рискам"
    };
    while (true) {
        DrawOtherMenu(option, options, user);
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
            if (option == 8) return;
            int orderOption = 1;
            vector<string> orderOptions = { "По возрастанию", "По убыванию" };
            while (true) {
                system("cls");
                SetConsoleColor(13);
                cout << "Выберите порядок сортировки:\n";
                SetConsoleColor(7);
                for (int i = 0; i < orderOptions.size(); i++) {
                    cout << (i + 1 == orderOption ? "> " : "  ") << orderOptions[i] << endl;
                }
                key = _getch();
                if (key == 224) {
                    key = _getch();
                    if (key == 72 && orderOption > 1) orderOption--;
                    else if (key == 72) orderOption = orderOptions.size();
                    if (key == 80 && orderOption < orderOptions.size()) orderOption++;
                    else if (key == 80) orderOption = 1;
                }
                else if (key == 13) {
                    break;
                }
            }
            bool ascending = (orderOption == 1);
            SortOptionsHandler(option, ascending);
            SetConsoleColor(10);
            cout << "Технологии отсортированы!\n";
            SetConsoleColor(7);
            OutputAllTechnologies();
            SaveTechnologies();
            Pause();
            return;
        }
    }
}

void SearchOptionsHandler(int option, vector<Technology>& foundTechnologies) {
    switch (option) {
    case 1: {
        SetConsoleColor(13);
        cout << "Введите название для поиска: ";
        SetConsoleColor(7);
        string searchName = WithRussianLetters();
        for (const auto& tech : technologies) {
            if (TransformToLower(tech.GetName()).find(TransformToLower(searchName)) != string::npos) {
                foundTechnologies.push_back(tech);
            }
        }
        break;
    }
    case 2: {
        SetConsoleColor(13);
        cout << "Введите минимальную стоимость (млн руб): ";
        SetConsoleColor(7);
        double minCost = Int();
        cout << "\nВведите максимальную стоимость (млн руб): ";
        double maxCost = Int();
        for (const auto& tech : technologies) {
            if (tech.GetCost() >= minCost && tech.GetCost() <= maxCost) {
                foundTechnologies.push_back(tech);
            }
        }
        break;
    }
    case 3: {
        SetConsoleColor(13);
        cout << "Введите минимальный рейтинг (%): ";
        SetConsoleColor(7);
        double minRating = Int();
        cout << "\nВведите максимальный рейтинг (%): ";
        double maxRating = Int();
        for (const auto& tech : technologies) {
            if (tech.GetRating() >= minRating && tech.GetRating() <= maxRating) {
                foundTechnologies.push_back(tech);
            }
        }
        break;
    }
    case 4: {
        SetConsoleColor(13);
        cout << "Введите минимальный выделенный бюджет (млн руб): ";
        SetConsoleColor(7);
        double minBudget = Int();
        cout << "\nВведите максимальный выделенный бюджет (млн руб): ";
        double maxBudget = Int();
        for (const auto& tech : technologies) {
            if (tech.GetAllocatedBudget() >= minBudget && tech.GetAllocatedBudget() <= maxBudget) {
                foundTechnologies.push_back(tech);
            }
        }
        break;
    }
    }
}

void SortOptionsHandler(int option, bool ascending) {
    switch (option) {
    case 1:
        sort(technologies.begin(), technologies.end(),
            [ascending](const Technology& a, const Technology& b) {
                string nameA = TransformToLower(a.GetName());
                string nameB = TransformToLower(b.GetName());
                return ascending ? nameA < nameB : nameA > nameB;
            });
        break;
    case 2:
        sort(technologies.begin(), technologies.end(),
            [ascending](const Technology& a, const Technology& b) {
                return ascending ? a.GetCost() < b.GetCost() : a.GetCost() > b.GetCost();
            });
        break;
    case 3:
        sort(technologies.begin(), technologies.end(),
            [ascending](const Technology& a, const Technology& b) {
                return ascending ? a.GetRating() < b.GetRating() : a.GetRating() > b.GetRating();
            });
        break;
    case 4:
        sort(technologies.begin(), technologies.end(),
            [ascending](const Technology& a, const Technology& b) {
                return ascending ? a.GetAllocatedBudget() < b.GetAllocatedBudget()
                    : a.GetAllocatedBudget() > b.GetAllocatedBudget();
            });
        break;
    case 5:
        sort(technologies.begin(), technologies.end(),
            [ascending](const Technology& a, const Technology& b) {
                return ascending ? a.GetUsefulness() < b.GetUsefulness()
                    : a.GetUsefulness() > b.GetUsefulness();
            });
        break;
    case 6:
        sort(technologies.begin(), technologies.end(),
            [ascending](const Technology& a, const Technology& b) {
                return ascending ? a.GetProfitability() < b.GetProfitability()
                    : a.GetProfitability() > b.GetProfitability();
            });
        break;
    case 7:
        sort(technologies.begin(), technologies.end(),
            [ascending](const Technology& a, const Technology& b) {
                return ascending ? a.GetRisks() < a.GetRisks()
                    : a.GetRisks() > b.GetRisks();
            });
        break;
    }
}

void FilterTechnologies(bool user) {
    if (technologies.empty()) {
        SetConsoleColor(12);
        cout << "Нет технологий для фильтрации.\n";
        SetConsoleColor(7);
        Pause();
        return;
    }

    system("cls");
    SetConsoleColor(14);
    cout << "+===================================+\n";
    cout << "|       ФИЛЬТРАЦИЯ ТЕХНОЛОГИЙ       |\n";
    cout << "+===================================+\n\n";
    SetConsoleColor(7);
    cout << "Оставьте поле пустым или введите -1, чтобы пропустить параметр\n\n";
    string nameFilter;
    SetConsoleColor(13);
    cout << "Фильтр по названию (или части названия): ";
    SetConsoleColor(7);
    nameFilter = StringForFilter();
    double minCost = -1, maxCost = -1;
    SetConsoleColor(13);
    cout << "\nМинимальная стоимость (млн руб, или -1 чтобы пропустить): ";
    SetConsoleColor(7);
    minCost = DoubleForFilter();
    SetConsoleColor(13);
    cout << "\nМаксимальная стоимость (млн руб, или -1 чтобы пропустить): ";
    SetConsoleColor(7);
    maxCost = DoubleForFilter();
    int minUsefulness = -1, maxUsefulness = -1;
    SetConsoleColor(13);
    cout << "\nМинимальная полезность (1-10, или -1 чтобы пропустить): ";
    SetConsoleColor(7);
    minUsefulness = IntForFilter();
    SetConsoleColor(13);
    cout << "\nМаксимальная полезность (1-10, или -1 чтобы пропустить): ";
    SetConsoleColor(7);
    maxUsefulness = IntForFilter();
    int minProfitability = -1, maxProfitability = -1;
    SetConsoleColor(13);
    cout << "\nМинимальная прибыльность (1-10, или -1 чтобы пропустить): ";
    SetConsoleColor(7);
    minProfitability = IntForFilter();
    SetConsoleColor(13);
    cout << "\nМаксимальная прибыльность (1-10, или -1 чтобы пропустить): ";
    SetConsoleColor(7);
    maxProfitability = IntForFilter();
    int minRisks = -1, maxRisks = -1;
    SetConsoleColor(13);
    cout << "\nМинимальные риски (1-10, или -1 чтобы пропустить): ";
    SetConsoleColor(7);
    minRisks = IntForFilter();
    SetConsoleColor(13);
    cout << "\nМаксимальные риски (1-10, или -1 чтобы пропустить): ";
    SetConsoleColor(7);
    maxRisks = IntForFilter();
    double minRating = -1, maxRating = -1;
    SetConsoleColor(13);
    cout << "\nМинимальный рейтинг % (или -1 чтобы пропустить): ";
    SetConsoleColor(7);
    minRating = DoubleForFilter();
    SetConsoleColor(13);
    cout << "\nМаксимальный рейтинг % (или -1 чтобы пропустить): ";
    SetConsoleColor(7);
    maxRating = DoubleForFilter();
    double minBudget = -1, maxBudget = -1;
    SetConsoleColor(13);
    cout << "\nМинимальный выделенный бюджет (млн руб, или -1 чтобы пропустить): ";
    SetConsoleColor(7);
    minBudget = DoubleForFilter();
    SetConsoleColor(13);
    cout << "\nМаксимальный выделенный бюджет (млн руб, или -1 чтобы пропустить): ";
    SetConsoleColor(7);
    maxBudget = DoubleForFilter();
    system("cls");
    SetConsoleColor(10);
    cout << "+===================================+\n";
    cout << "|       РЕЗУЛЬТАТЫ ФИЛЬТРАЦИИ       |\n";
    cout << "+===================================+\n\n";
    SetConsoleColor(7);
    vector<Technology> filteredTechnologies;
    int count = 0;
    for (const auto& tech : technologies) {
        bool check = true;
        if (check && !nameFilter.empty() &&
            TransformToLower(tech.GetName()).find(TransformToLower(nameFilter)) == string::npos) {
            check = false;
        }
        if (check && minCost != -1 && tech.GetCost() < minCost) {
            check = false;
        }
        if (check && maxCost != -1 && tech.GetCost() > maxCost) {
            check = false;
        }
        if (check && minUsefulness != -1 && tech.GetUsefulness() < minUsefulness) {
            check = false;
        }
        if (check && maxUsefulness != -1 && tech.GetUsefulness() > maxUsefulness) {
            check = false;
        }
        if (check && minProfitability != -1 && tech.GetProfitability() < minProfitability) {
            check = false;
        }
        if (check && maxProfitability != -1 && tech.GetProfitability() > maxProfitability) {
            check = false;
        }
        if (check && minRisks != -1 && tech.GetRisks() < minRisks) {
            check = false;
        }
        if (check && maxRisks != -1 && tech.GetRisks() > maxRisks) {
            check = false;
        }
        if (check && minRating != -1 && tech.GetRating() < minRating) {
            check = false;
        }
        if (check && maxRating != -1 && tech.GetRating() > maxRating) {
            check = false;
        }
        if (check && minBudget != -1 && tech.GetAllocatedBudget() < minBudget) {
            check = false;
        }
        if (check && maxBudget != -1 && tech.GetAllocatedBudget() > maxBudget) {
            check = false;
        }
        if (check) {
            filteredTechnologies.push_back(tech);
            count++;
        }
    }
    if (count == 0) {
        SetConsoleColor(12);
        cout << "Технологии, соответствующие критериям, не найдены.\n";
        SetConsoleColor(7);
        Pause();
        return;
    }
    cout << "Найдено технологий: " << count << "\n\n";
    vector<string> headers = { "№", "Название технологии", "Стоимость", "Полезность", "Прибыльность", "Риски", "Рейтинг", "Бюджет" };
    vector<int> widths = { 4, 25, 12, 12, 12, 8, 10, 15 };
    for (int i = 0; i < filteredTechnologies.size(); i++) {
        widths[0] = max(widths[0], (int)to_string(i + 1).length());
        widths[1] = max(widths[1], (int)filteredTechnologies[i].GetName().length());
        widths[2] = max(widths[2], (int)to_string((int)filteredTechnologies[i].GetCost()).length() + 4);
        widths[6] = max(widths[6], (int)to_string((int)filteredTechnologies[i].GetRating()).length() + 2);
        widths[7] = max(widths[7], (int)to_string((int)filteredTechnologies[i].GetAllocatedBudget()).length() + 4);
    }
    PrintTableHeader(headers, widths);
    for (int i = 0; i < filteredTechnologies.size(); ++i) {
        vector<string> row = {
            to_string(i + 1),
            filteredTechnologies[i].GetName(),
            to_string((int)filteredTechnologies[i].GetCost()) + " млн",
            to_string(filteredTechnologies[i].GetUsefulness()),
            to_string(filteredTechnologies[i].GetProfitability()),
            to_string(filteredTechnologies[i].GetRisks()),
            to_string((int)filteredTechnologies[i].GetRating()).substr(0, 4) + "%",
            to_string((int)filteredTechnologies[i].GetAllocatedBudget()).substr(0, 5) + " млн"
        };
        if (i < filteredTechnologies.size() - 1) {
            PrintTableRow(row, widths, i + 1);
            PrintTableSeparator(widths, '-');
        }
        else {
            PrintTableRow(row, widths, i + 1);
        }
    }
    PrintTableFooter(widths);
    cout << "\n";
    SetConsoleColor(13);
    cout << "СТАТИСТИКА ПО ОТФИЛЬТРОВАННЫМ ТЕХНОЛОГИЯМ:\n";
    SetConsoleColor(7);
    if (!filteredTechnologies.empty()) {
        double totalCost = 0, totalRating = 0, totalBudget = 0;
        double minCostFiltered = filteredTechnologies[0].GetCost();
        double maxCostFiltered = filteredTechnologies[0].GetCost();
        double minRatingFiltered = filteredTechnologies[0].GetRating();
        double maxRatingFiltered = filteredTechnologies[0].GetRating();
        for (const auto& tech : filteredTechnologies) {
            totalCost += tech.GetCost();
            totalRating += tech.GetRating();
            totalBudget += tech.GetAllocatedBudget();
            if (tech.GetCost() < minCostFiltered) minCostFiltered = tech.GetCost();
            if (tech.GetCost() > maxCostFiltered) maxCostFiltered = tech.GetCost();
            if (tech.GetRating() < minRatingFiltered) minRatingFiltered = tech.GetRating();
            if (tech.GetRating() > maxRatingFiltered) maxRatingFiltered = tech.GetRating();
        }
        vector<string> statsHeaders = { "ПАРАМЕТР", "ЗНАЧЕНИЕ" };
        vector<int> statsWidths = { 30, 25 };
        PrintTableHeader(statsHeaders, statsWidths);
        PrintTableRow({ "Количество технологий", to_string(filteredTechnologies.size()) }, statsWidths);
        PrintTableSeparator(statsWidths, '-');
        PrintTableRow({ "Общая стоимость", to_string((int)totalCost) + " млн руб" }, statsWidths);
        PrintTableSeparator(statsWidths, '-');
        PrintTableRow({ "Средняя стоимость", to_string(totalCost / filteredTechnologies.size()).substr(0, 6) + " млн руб" }, statsWidths);
        PrintTableSeparator(statsWidths, '-');
        PrintTableRow({ "Минимальная стоимость", to_string((int)minCostFiltered) + " млн руб" }, statsWidths);
        PrintTableSeparator(statsWidths, '-');
        PrintTableRow({ "Максимальная стоимость", to_string((int)maxCostFiltered) + " млн руб" }, statsWidths);
        PrintTableSeparator(statsWidths, '-');
        PrintTableRow({ "Средний рейтинг", to_string(totalRating / filteredTechnologies.size()).substr(0, 4) + "%" }, statsWidths);
        PrintTableSeparator(statsWidths, '-');
        PrintTableRow({ "Общий выделенный бюджет", to_string((int)totalBudget) + " млн руб" }, statsWidths);
        PrintTableSeparator(statsWidths, '-');
        PrintTableRow({ "Процент бюджета от общ. стоим.", to_string((totalBudget / totalCost) * 100).substr(0, 4) + "%" }, statsWidths);
        PrintTableFooter(statsWidths);
    }
}

void OutputUsers() {
    if (users.empty()) {
        SetConsoleColor(12);
        cout << "Нет зарегистрированных пользователей.\n";
        SetConsoleColor(7);
        return;
    }
    vector<string> headers = { "№", "Логин", "Пароль (хэш)", "Отдел", "Статус" };
    vector<int> widths = { 4, 15, 15, 20, 12 };
    for (int i = 0; i < users.size(); i++) {
        widths[0] = max(widths[0], (int)to_string(i + 1).length());
        widths[1] = max(widths[1], (int)users[i].GetUsername().length());
        widths[2] = max(widths[2], (int)users[i].GetPassword().length());
        widths[3] = max(widths[3], (int)users[i].GetDepartment().length());
    }
    PrintTableHeader(headers, widths);
    for (int i = 0; i < users.size(); ++i) {
        string status = users[i].GetStatus() ? "Активен" : "Заблокирован";
        vector<string> row = {
            to_string(i + 1),
            users[i].GetUsername(),
            users[i].GetPassword().substr(0, 12) + "...",
            users[i].GetDepartment(),
            status
        };
        if (i < users.size() - 1) {
            PrintTableRow(row, widths, i + 1);
            PrintTableSeparator(widths, '-');
        }
        else {
            PrintTableRow(row, widths, i + 1);
        }
    }
    PrintTableFooter(widths);
}

void ChangeUserPassword(int pos) {
    string password = "";
    SetConsoleColor(13);
    cout << "Для смены пароля введите текущий пароль: ";
    SetConsoleColor(7);
    SecurePasswordInput(password, 1, 0, 1, 1);
    system("cls");
    if (HashPassword(password + users[pos].GetSalt()) != users[pos].GetPassword()) {
        SetConsoleColor(12);
        cout << "Ошибка: Неверный пароль!\n";
        SetConsoleColor(7);
        return;
    }
    password.clear();
    SecurePasswordInput(password, 0, 1, 1, 0);
    system("cls");
    users[pos].SetPassword(HashPassword(password + users[pos].GetSalt()));
    SetConsoleColor(10);
    cout << "Пароль успешно изменен!\n";
    SetConsoleColor(7);
}

void StartVoting() {
    if (technologies.empty()) {
        SetConsoleColor(12);
        cout << "Ошибка: Нет технологий для голосования!\n";
        SetConsoleColor(7);
        return;
    }
    votingActive = true;
    votes.clear();
    SetConsoleColor(10);
    cout << "Голосование начато! Пользователи могут теперь голосовать.\n";
    SetConsoleColor(7);
    SaveVotes();
}

void VoteForTechnology(int userIndex) {
    if (!votingActive) {
        SetConsoleColor(12);
        cout << "Голосование не активно!\n";
        SetConsoleColor(7);
        return;
    }
    if (technologies.empty()) {
        SetConsoleColor(12);
        cout << "Нет технологий для голосования!\n";
        SetConsoleColor(7);
        return;
    }
    string username = users[userIndex].GetUsername();
    vector<string> votedTechnologies;
    for (const auto& vote : votes) {
        if (vote.username == username) {
            votedTechnologies.push_back(vote.technologyName);
        }
    }
    system("cls");
    SetConsoleColor(14);
    cout << "ГОЛОСОВАНИЕ ЗА ТЕХНОЛОГИИ\n";
    cout << "===========================\n\n";
    SetConsoleColor(7);
    cout << "Оцените технологии от 1 до 10 баллов\n";
    cout << "Вы уже проголосовали за " << votedTechnologies.size()
        << " из " << technologies.size() << " технологий\n\n";
    vector<string> headers = { "№", "Технология", "Стоимость", "Полезность", "Прибыльность", "Риски", "Статус" };
    vector<int> widths = { 6, 35, 15, 15, 15, 10, 12 };
    for (const auto& tech : technologies) {
        widths[1] = max(widths[1], (int)tech.GetName().length() + 2);
    }
    PrintTableHeader(headers, widths);
    for (int i = 0; i < technologies.size(); i++) {
        string status = "Ожидает оценки";
        bool alreadyVoted = false;
        for (const auto& votedTech : votedTechnologies) {
            if (votedTech == technologies[i].GetName()) {
                status = "Проголосовано";
                alreadyVoted = true;
                for (const auto& vote : votes) {
                    if (vote.username == username && vote.technologyName == technologies[i].GetName()) {
                        status = "Оценка: " + to_string(vote.score) + "/10";
                        break;
                    }
                }
                break;
            }
        }
        vector<string> row = {
            to_string(i + 1),
            technologies[i].GetName(),
            to_string((int)technologies[i].GetCost()) + " млн",
            to_string(technologies[i].GetUsefulness()) + "/10",
            to_string(technologies[i].GetProfitability()) + "/10",
            to_string(technologies[i].GetRisks()) + "/10",
            status
        };
        if (alreadyVoted) {
            SetConsoleColor(8);
            PrintTableRow(row, widths);
            SetConsoleColor(7);
        }
        else {
            PrintTableRow(row, widths);
        }
        if (i < technologies.size() - 1) {
            PrintTableSeparator(widths, '-');
        }
    }
    PrintTableFooter(widths);
    if (votedTechnologies.size() == technologies.size()) {
        cout << "\n";
        SetConsoleColor(10);
        cout << "Вы уже проголосовали за все доступные технологии!\n";
        cout << "Спасибо за участие в голосовании.\n";
        SetConsoleColor(7);
        Pause();
        return;
    }
    while (true) {
        cout << "\nВведите номер технологии для оценки (1-" << technologies.size() << ")\n";
        cout << "Или 0 для завершения голосования: ";
        int choice = Int();
        if (choice == 0) {
            if (votedTechnologies.size() > 0) {
                SetConsoleColor(10);
                cout << "\nСпасибо за участие в голосовании!\n";
                cout << "Вы проголосовали за " << votedTechnologies.size() << " технологий.\n";
                SetConsoleColor(7);
            }
            else {
                SetConsoleColor(12);
                cout << "\nВы не проголосовали ни за одну технологию.\n";
                SetConsoleColor(7);
            }
            Pause();
            return;
        }
        if (choice < 1 || choice > technologies.size()) {
            SetConsoleColor(12);
            cout << "\nНеверный номер! Попробуйте снова.\n";
            SetConsoleColor(7);
            continue;
        }
        int techIndex = choice - 1;
        string selectedTechName = technologies[techIndex].GetName();
        bool alreadyVotedForThis = false;
        for (const auto& votedTech : votedTechnologies) {
            if (votedTech == selectedTechName) {
                alreadyVotedForThis = true;
                break;
            }
        }
        if (alreadyVotedForThis) {
            int existingScore = 0;
            for (const auto& vote : votes) {
                if (vote.username == username && vote.technologyName == selectedTechName) {
                    existingScore = vote.score;
                    break;
                }
            }
            SetConsoleColor(14);
            cout << "\nВы уже голосовали за эту технологию!\n";
            cout << "Ваша текущая оценка: " << existingScore << "/10\n";
            SetConsoleColor(7);
            cout << "Хотите изменить оценку? (1 - Да, 0 - Нет): ";
            int changeChoice = Int();
            if (changeChoice == 1) {
                for (auto it = votes.begin(); it != votes.end(); ) {
                    if (it->username == username && it->technologyName == selectedTechName) {
                        it = votes.erase(it);
                    }
                    else {
                        ++it;
                    }
                }
                votedTechnologies.erase(remove(votedTechnologies.begin(), votedTechnologies.end(), selectedTechName), votedTechnologies.end());
            }
            else {
                cout << "\nВозвращаемся к выбору технологий.\n";
                Pause();
                system("cls");
                break;
            }
        }
        system("cls");
        SetConsoleColor(14);
        cout << "ТЕХНОЛОГИЯ: " << technologies[techIndex].GetName() << "\n";
        cout << string(50, '=') << "\n\n";
        SetConsoleColor(7);
        vector<string> techHeaders = { "Параметр", "Значение" };
        vector<int> techWidths = { 40, 50 };
        PrintTableHeader(techHeaders, techWidths);
        PrintTableRow({ "Стоимость", to_string(technologies[techIndex].GetCost()) + " млн руб" }, techWidths);
        PrintTableSeparator(techWidths, '-');
        PrintTableRow({ "Полезность", to_string(technologies[techIndex].GetUsefulness()) + "/10" }, techWidths);
        PrintTableSeparator(techWidths, '-');
        PrintTableRow({ "Прибыльность", to_string(technologies[techIndex].GetProfitability()) + "/10" }, techWidths);
        PrintTableSeparator(techWidths, '-');
        PrintTableRow({ "Риски", to_string(technologies[techIndex].GetRisks()) + "/10" }, techWidths);
        PrintTableFooter(techWidths);
        cout << "\n";
        SetConsoleColor(13);
        cout << "Введите оценку от 1 до 10: ";
        SetConsoleColor(7);
        int score;
        do {
            score = Int();
            if (score < 1 || score > 10) {
                SetConsoleColor(12);
                cout << "\nНеверный ввод. Оценка должна быть от 1 до 10: ";
                SetConsoleColor(7);
            }
        } while (score < 1 || score > 10);
        Vote newVote(username, selectedTechName, score);
        votes.push_back(newVote);
        votedTechnologies.push_back(selectedTechName);
        SetConsoleColor(10);
        if (alreadyVotedForThis) {
            cout << "\nВаша оценка обновлена!\n";
        }
        else {
            cout << "\nВаш голос учтен!\n";
        }
        cout << "Вы проголосовали за " << votedTechnologies.size()
            << " из " << technologies.size() << " технологий\n";
        SetConsoleColor(7);
        Pause();
        system("cls");
        if (votedTechnologies.size() == technologies.size()) {
            SetConsoleColor(10);
            cout << "Поздравляем! Вы проголосовали за все технологии!\n";
            cout << "Спасибо за активное участие в голосовании.\n";
            SetConsoleColor(7);
            Pause();
            return;
        }
        SetConsoleColor(14);
        cout << "ГОЛОСОВАНИЕ ЗА ТЕХНОЛОГИИ\n";
        cout << "===========================\n\n";
        SetConsoleColor(7);
        cout << "Оцените технологии от 1 до 10 баллов\n";
        cout << "Вы уже проголосовали за " << votedTechnologies.size()
            << " из " << technologies.size() << " технологий\n\n";
        PrintTableHeader(headers, widths);
        for (int i = 0; i < technologies.size(); i++) {
            string status = "Ожидает оценки";
            bool alreadyVoted = false;
            for (const auto& votedTech : votedTechnologies) {
                if (votedTech == technologies[i].GetName()) {
                    alreadyVoted = true;
                    for (const auto& vote : votes) {
                        if (vote.username == username && vote.technologyName == technologies[i].GetName()) {
                            status = "Оценка: " + to_string(vote.score) + "/10";
                            break;
                        }
                    }
                    break;
                }
            }
            vector<string> row = {
                to_string(i + 1),
                technologies[i].GetName(),
                to_string((int)technologies[i].GetCost()) + " млн",
                to_string(technologies[i].GetUsefulness()) + "/10",
                to_string(technologies[i].GetProfitability()) + "/10",
                to_string(technologies[i].GetRisks()) + "/10",
                status
            };
            if (alreadyVoted) {
                SetConsoleColor(8);
                PrintTableRow(row, widths);
                SetConsoleColor(7);
            }
            else {
                PrintTableRow(row, widths);
            }

            if (i < technologies.size() - 1) {
                PrintTableSeparator(widths, '-');
            }
        }
        PrintTableFooter(widths);
    }
}

void ViewVotingResults(bool isAdmin) {
    if (votes.empty()) {
        SetConsoleColor(12);
        cout << "Нет данных о голосовании.\n";
        SetConsoleColor(7);
        return;
    }
    map<string, pair<int, int>> voteResults;
    map<string, int> departmentVotes;
    for (const auto& vote : votes) {
        string department = "Неизвестный отдел";
        for (const auto& user : users) {
            if (user.GetUsername() == vote.username) {
                department = user.GetDepartment();
                break;
            }
        }
        int weight = 1;
        for (const auto& dept : departments) {
            if (dept.GetName() == department) {
                weight = dept.GetWeight();
                break;
            }
        }
        voteResults[vote.technologyName].first += vote.score * weight;
        voteResults[vote.technologyName].second++;
        departmentVotes[department]++;
    }
    SetConsoleColor(14);
    cout << "РЕЗУЛЬТАТЫ ГОЛОСОВАНИЯ\n";
    cout << "======================\n\n";
    SetConsoleColor(7);
    cout << "Общее количество голосов: " << votes.size() << "\n\n";
    SetConsoleColor(13);
    cout << "Голоса по отделам:\n";
    SetConsoleColor(7);
    vector<string> deptHeaders = { "ОТДЕЛ", "ГОЛОСОВ" };
    vector<int> deptWidths = { 30, 20 };
    PrintTableHeader(deptHeaders, deptWidths);
    for (const auto& deptVote : departmentVotes) {
        PrintTableRow({ deptVote.first, to_string(deptVote.second) }, deptWidths);
        if (&deptVote != &*departmentVotes.rbegin()) {
            PrintTableSeparator(deptWidths, '-');
        }
    }
    PrintTableFooter(deptWidths);
    cout << "\n";
    SetConsoleColor(13);
    cout << "Результаты по технологиям:\n";
    SetConsoleColor(7);
    vector<string> techHeaders = { "Технология", "Средний балл", "Голосов", "Взвешенный" };
    vector<int> techWidths = { 25, 12, 12, 12 };
    PrintTableHeader(techHeaders, techWidths);
    for (const auto& result : voteResults) {
        double avgScore = (double)result.second.first / result.second.second;
        double weightedScore = (double)result.second.first / (result.second.second * 3);
        vector<string> row = {
            result.first,
            to_string(avgScore).substr(0, 4),
            to_string(result.second.second),
            to_string(weightedScore).substr(0, 4)
        };
        PrintTableRow(row, techWidths);
        if (&result != &*voteResults.rbegin()) {
            PrintTableSeparator(techWidths, '-');
        }
    }
    PrintTableFooter(techWidths);
    if (isAdmin) {
        cout << "\n";
        SetConsoleColor(13);
        cout << "Детали голосования:\n";
        SetConsoleColor(7);
        vector<string> detailHeaders = { "Пользователь", "Технология", "Оценка" };
        vector<int> detailWidths = { 20, 25, 10 };
        PrintTableHeader(detailHeaders, detailWidths);
        for (const auto& vote : votes) {
            PrintTableRow({ vote.username, vote.technologyName, to_string(vote.score) + "/10" }, detailWidths);
            if (&vote != &*votes.rbegin()) {
                PrintTableSeparator(detailWidths, '-');
            }
        }
        PrintTableFooter(detailWidths);
    }
}

void SetCompanyBudget() {
    SetConsoleColor(13);
    cout << "Текущий бюджет: " << companyBudget << " млн руб" << endl;
    cout << "Введите новый бюджет компании (млн руб): ";
    SetConsoleColor(7);
    double newBudget;
    do {
        newBudget = Int();
        if (newBudget < 0) {
            SetConsoleColor(12);
            cout << "\nБюджет не может быть отрицательным: ";
            SetConsoleColor(7);
        }
    } while (newBudget < 0);
    companyBudget = newBudget;
    if (!budgetManager) {
        budgetManager = make_shared<BudgetManager>(companyBudget);
    }
    else {
        budgetManager->SetTotalBudget(companyBudget);
    }
    SetConsoleColor(10);
    cout << "\nБюджет компании установлен!\n";
    SetConsoleColor(7);
    SaveBudget();
}

void CalculateBudgetDistribution() {
    if (companyBudget <= 0) {
        SetConsoleColor(12);
        cout << "Бюджет компании не установлен!\n";
        SetConsoleColor(7);
        return;
    }
    if (technologies.empty()) {
        SetConsoleColor(12);
        cout << "Нет технологий для распределения бюджета!\n";
        SetConsoleColor(7);
        return;
    }
    if (votes.empty()) {
        SetConsoleColor(12);
        cout << "Нет данных голосования для расчета!\n";
        SetConsoleColor(7);
        return;
    }
    for (auto& tech : technologies) {
        double objectiveScore = tech.CalculateObjectiveScore();
        double votingScore = 0;
        int totalWeight = 0;
        int voteCount = 0;
        for (const auto& vote : votes) {
            if (vote.technologyName == tech.GetName()) {
                string voterDepartment = "";
                for (const auto& user : users) {
                    if (user.GetUsername() == vote.username) {
                        voterDepartment = user.GetDepartment();
                        break;
                    }
                }
                int weight = 1;
                for (const auto& dept : departments) {
                    if (dept.GetName() == voterDepartment) {
                        weight = dept.GetWeight();
                        break;
                    }
                }
                votingScore += vote.score * weight;
                totalWeight += weight;
                voteCount++;
            }
        }
        double normalizedVotingScore = 0;
        if (voteCount > 0 && totalWeight > 0) {
            normalizedVotingScore = (votingScore / totalWeight);
        }
        double finalRating = (objectiveScore * 0.6 + normalizedVotingScore * 0.4) * 10;
        tech.SetRating(finalRating);
    }
    vector<Technology*> approvedTechnologies;
    double totalRating = 0;
    for (auto& tech : technologies) {
        if (tech.GetRating() >= 40) {
            approvedTechnologies.push_back(&tech);
            totalRating += tech.GetRating();
        }
    }
    if (approvedTechnologies.empty()) {
        SetConsoleColor(12);
        cout << "Нет технологий с рейтингом выше 40%!\n";
        SetConsoleColor(7);
        return;
    }
    for (auto tech : approvedTechnologies) {
        double share = tech->GetRating() / totalRating;
        double allocated = companyBudget * share;
        if (allocated > tech->GetCost()) {
            allocated = tech->GetCost();
        }
        tech->SetAllocatedBudget(allocated);
    }
    bool redistributed = true;
    int iteration = 0;
    const int MAX_ITERATIONS = 100;
    while (redistributed && iteration < MAX_ITERATIONS) {
        redistributed = false;
        iteration++;
        double remainingBudget = companyBudget;
        for (auto tech : approvedTechnologies) {
            remainingBudget -= tech->GetAllocatedBudget();
        }
        if (remainingBudget > 0.01) {
            vector<Technology*> underfunded;
            double underfundedRating = 0;
            for (auto tech : approvedTechnologies) {
                if (tech->GetAllocatedBudget() < tech->GetCost()) {
                    underfunded.push_back(tech);
                    underfundedRating += tech->GetRating();
                }
            }
            if (!underfunded.empty()) {
                for (auto tech : underfunded) {
                    double additional = remainingBudget * (tech->GetRating() / underfundedRating);
                    double newAllocation = tech->GetAllocatedBudget() + additional;

                    if (newAllocation > tech->GetCost()) {
                        newAllocation = tech->GetCost();
                    }
                    tech->SetAllocatedBudget(newAllocation);
                }
                redistributed = true;
            }
        }
    }
    SetConsoleColor(10);
    cout << "Распределение бюджета рассчитано!\n";
    SetConsoleColor(7);
    SaveTechnologies();
}

void GenerateReport() {
    bool budgetDistributed = false;
    for (const auto& tech : technologies) {
        if (tech.GetAllocatedBudget() > 0 && tech.GetRating() > 0) {
            budgetDistributed = true;
            break;
        }
    }
    if (!budgetDistributed) {
        SetConsoleColor(12);
        cout << "Ошибка: Распределение бюджета не было выполнено!\n";
        cout << "Сначала выполните 'Распределение бюджета' в меню администратора.\n";
        SetConsoleColor(7);
        return;
    }
    system("cls");
    SetConsoleColor(14);
    cout << "+=================================================+\n";
    cout << "|          ОТЧЕТ О РАСПРЕДЕЛЕНИИ БЮДЖЕТА          |\n";
    cout << "+=================================================+\n\n";
    SetConsoleColor(7);
    cout << "Общий бюджет компании: " << companyBudget << " млн руб\n";
    cout << "Количество технологий: " << technologies.size() << "\n";
    cout << "Количество голосов: " << votes.size() << "\n\n";
    SetConsoleColor(10);
    cout << "УТВЕРЖДЕНО К ФИНАНСИРОВАНИЮ:\n\n";
    SetConsoleColor(7);
    vector<string> approvedHeaders = { "Технология", "Бюджет", "%", "Рейтинг", "Этап разработки" };
    vector<int> approvedWidths = { 35, 15, 8, 12, 35 };
    for (const auto& tech : technologies) {
        if (tech.GetRating() >= 40) {
            approvedWidths[0] = max(approvedWidths[0], (int)tech.GetName().length() + 2);
            approvedWidths[4] = max(approvedWidths[4], 25);
        }
    }
    PrintTableHeader(approvedHeaders, approvedWidths);
    double totalAllocated = 0;
    int approvedCount = 0;
    for (const auto& tech : technologies) {
        if (tech.GetRating() >= 40) {
            approvedCount++;
            double percentage = (tech.GetAllocatedBudget() / tech.GetCost()) * 100;
            string developmentStage;
            if (percentage >= 90) {
                developmentStage = "Полная разработка продукта";
            }
            else if (percentage >= 60) {
                developmentStage = "Создание MVP";
            }
            else if (percentage >= 30) {
                developmentStage = "Разработка прототипа";
            }
            else {
                developmentStage = "Начальные исследования";
            }
            vector<string> row = {
                tech.GetName(),
                to_string((int)tech.GetAllocatedBudget()) + " млн",
                to_string((int)percentage) + "%",
                to_string((int)tech.GetRating()).substr(0, 4) + "%",
                developmentStage
            };
            PrintTableRow(row, approvedWidths);
            totalAllocated += tech.GetAllocatedBudget();
            if (approvedCount < approvedCount) {
                PrintTableSeparator(approvedWidths, '-');
            }
        }
    }
    PrintTableFooter(approvedWidths);
    cout << "\n";
    SetConsoleColor(12);
    cout << "ОТКЛОНЕНО:\n\n";
    SetConsoleColor(7);
    bool hasRejected = false;
    int count = 0;
    vector<string> rejectedHeaders = { "Технология", "Рейтинг", "Причина" };
    vector<int> rejectedWidths = { 35, 12, 25 };
    PrintTableHeader(rejectedHeaders, rejectedWidths);
    for (const auto& tech : technologies) {
        if (tech.GetRating() < 40) {
            count++;
            hasRejected = true;
            PrintTableRow({ tech.GetName(), to_string((int)tech.GetRating()).substr(0, 4) + "%", "Низкий рейтинг" }, rejectedWidths);
            if(count + approvedCount != technologies.size())
                PrintTableSeparator(rejectedWidths, '-');
        }
    }
    if (!hasRejected) {
        PrintTableRow({ "Нет отклоненных технологий", "", "" }, rejectedWidths);
        PrintTableSeparator(rejectedWidths, '-');
    }
    PrintTableFooter(rejectedWidths);
    cout << "\n";
    SetConsoleColor(13);
    cout << "ИТОГИ РАСПРЕДЕЛЕНИЯ:\n";
    SetConsoleColor(7);
    vector<string> finalHeaders = { "Параметр", "Значение" };
    vector<int> finalWidths = { 40, 50 };
    PrintTableHeader(finalHeaders, finalWidths);
    PrintTableRow({ "Утверждено технологий", to_string(approvedCount) + " из " + to_string(technologies.size()) }, finalWidths);
    PrintTableSeparator(finalWidths, '-');
    PrintTableRow({ "Выделено бюджета", to_string((int)totalAllocated) + " млн руб из " + to_string((int)companyBudget) + " млн руб" }, finalWidths);
    PrintTableSeparator(finalWidths, '-');
    PrintTableRow({ "Остаток бюджета", to_string((int)(companyBudget - totalAllocated)) + " млн руб" }, finalWidths);
    PrintTableSeparator(finalWidths, '-');
    if (companyBudget - totalAllocated < 0.1) {
        SetConsoleColor(10);
        PrintTableRow({ "Статус распределения", "Бюджет распределен полностью" }, finalWidths);
        SetConsoleColor(7);
    }
    else {
        SetConsoleColor(12);
        PrintTableRow({ "Статус распределения", "Бюджет распределен не полностью" }, finalWidths);
        SetConsoleColor(7);
    }
    PrintTableFooter(finalWidths);
}

void ManageDepartments() {
    int option = 1;
    vector<string> options;
    for (const auto& dept : departments) {
        options.push_back(dept.GetName() + " (вес: " + to_string(dept.GetWeight()) + ")");
    }
    options.push_back("Добавить отдел");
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
            return;
        }
        else if (key == 13) {
            if (option == options.size()) {
                system("cls");
                SetConsoleColor(13);
                cout << "Введите название нового отдела: ";
                SetConsoleColor(7);
                string name = WithRussianLetters();
                SetConsoleColor(13);
                cout << "\nВведите вес отдела (1-5): ";
                SetConsoleColor(7);
                int weight;
                do {
                    weight = Int();
                    if (weight < 1 || weight > 5) {
                        SetConsoleColor(12);
                        cout << "\nВес должен быть от 1 до 5: ";
                        SetConsoleColor(7);
                    }
                } while (weight < 1 || weight > 5);
                departments.push_back(Department(name, weight));
                SaveDepartments();
                SetConsoleColor(10);
                cout << "\nОтдел добавлен!\n";
                SetConsoleColor(7);
                Pause();
                return;
            }
            else {
                system("cls");
                SetConsoleColor(13);
                cout << "Текущий вес отдела " << departments[option - 1].GetName()
                    << ": " << departments[option - 1].GetWeight() << endl;
                cout << "Введите новый вес (1-5): ";
                SetConsoleColor(7);
                int newWeight;
                do {
                    newWeight = Int();
                    if (newWeight < 1 || newWeight > 5) {
                        SetConsoleColor(12);
                        cout << "\nВес должен быть от 1 до 5: ";
                        SetConsoleColor(7);
                    }
                } while (newWeight < 1 || newWeight > 5);
                departments[option - 1].SetWeight(newWeight);
                SaveDepartments();
                SetConsoleColor(10);
                cout << "\nВес отдела изменен!\n";
                SetConsoleColor(7);
                Pause();
                return;
            }
        }
    }
}

void ShowStatistics() {
    SetConsoleColor(14);
    cout << "СТАТИСТИКА СИСТЕМЫ\n";
    cout << "==================\n\n";
    SetConsoleColor(7);
    vector<string> statsHeaders = { "Параметр", "Значение" };
    vector<int> statsWidths = { 40, 50 };
    PrintTableHeader(statsHeaders, statsWidths);
    PrintTableRow({ "Количество технологий", to_string(technologies.size()) }, statsWidths);
    PrintTableSeparator(statsWidths, '-');
    PrintTableRow({ "Количество пользователей", to_string(users.size()) }, statsWidths);
    PrintTableSeparator(statsWidths, '-');
    PrintTableRow({ "Количество голосов", to_string(votes.size()) }, statsWidths);
    PrintTableSeparator(statsWidths, '-');
    PrintTableRow({ "Общий бюджет", to_string(companyBudget) + " млн руб" }, statsWidths);
    PrintTableSeparator(statsWidths, '-');
    PrintTableRow({ "Вызовов функций", to_string(Helpers::GetCallCount()) }, statsWidths);
    if (budgetManager) {
        PrintTableSeparator(statsWidths, '-');
        PrintTableRow({ "Экземпляров BudgetManager", to_string(BudgetManager::GetInstanceCount()) }, statsWidths);
    }
    PrintTableFooter(statsWidths);
    if (!technologies.empty()) {
        cout << "\n";
        SetConsoleColor(14);
        cout << "СТАТИСТИКА ПО ТЕХНОЛОГИЯМ\n";
        cout << "=========================\n\n";
        SetConsoleColor(7);
        auto maxCostTech = max_element(technologies.begin(), technologies.end(),
            [](const Technology& a, const Technology& b) {
                return a.GetCost() < b.GetCost();
            });
        auto minCostTech = min_element(technologies.begin(), technologies.end(),
            [](const Technology& a, const Technology& b) {
                return a.GetCost() < b.GetCost();
            });
        PrintTableHeader({ "Характеристика", "Значение" }, statsWidths);
        PrintTableRow({ "Самая дорогая технология", maxCostTech->GetName() + " (" + to_string((int)maxCostTech->GetCost()) + " млн руб)" }, statsWidths);
        PrintTableSeparator(statsWidths, '-');
        PrintTableRow({ "Самая дешевая технология", minCostTech->GetName() + " (" + to_string((int)minCostTech->GetCost()) + " млн руб)" }, statsWidths);
        double totalCost = 0, totalRating = 0;
        int approvedCount = 0;
        for (const auto& tech : technologies) {
            totalCost += tech.GetCost();
            totalRating += tech.GetRating();
            if (tech.GetRating() >= 40) approvedCount++;
        }
        PrintTableSeparator(statsWidths, '-');
        PrintTableRow({ "Средняя стоимость", to_string(totalCost / technologies.size()).substr(0, 6) + " млн руб" }, statsWidths);
        PrintTableSeparator(statsWidths, '-');
        PrintTableRow({ "Средний рейтинг", to_string(totalRating / technologies.size()).substr(0, 4) + "%" }, statsWidths);
        PrintTableSeparator(statsWidths, '-');
        PrintTableRow({ "Утверждено технологий", to_string(approvedCount) + " из " + to_string(technologies.size()) +
                      " (" + to_string(approvedCount * 100.0 / technologies.size()).substr(0, 4) + "%)" }, statsWidths);
        PrintTableFooter(statsWidths);
    }
    if (!votes.empty()) {
        cout << "\n";
        SetConsoleColor(14);
        cout << "СТАТИСТИКА ПО ГОЛОСОВАНИЮ\n";
        cout << "=========================\n\n";
        SetConsoleColor(7);
        map<string, int> techVoteCount;
        for (const auto& vote : votes) {
            techVoteCount[vote.technologyName]++;
        }
        if (!techVoteCount.empty()) {
            auto mostVoted = max_element(techVoteCount.begin(), techVoteCount.end(),
                [](const pair<string, int>& a, const pair<string, int>& b) {
                    return a.second < b.second;
                });
            PrintTableHeader({ "Характеристика", "Значение" }, statsWidths);
            PrintTableRow({ "Наиболее популярная технология", mostVoted->first + " (" + to_string(mostVoted->second) + " голосов)" }, statsWidths);
            PrintTableFooter(statsWidths);
        }
    }
}