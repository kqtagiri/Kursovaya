#include "mistakes.h"
#include "abstract.h"
#include "templates.h"
#include "classes.h"
#include "helpers.h"
#include "budget.h"
#include "menus.h"

using namespace std;

vector<User> users;
vector<Technology> technologies;
vector<Vote> votes;
vector<Department> departments;
double companyBudget = 0;
bool votingActive = false;
User currentUser;
shared_ptr<BudgetManager> budgetManager;

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    HideConsoleCursor();
    try {
        LoadUsers();
        LoadTechnologies();
        LoadVotes();
        LoadDepartments();
        LoadBudget();
        if (companyBudget > 0) {
            budgetManager = make_shared<BudgetManager>(companyBudget);
        }
        MainMenu();
        SaveUsers();
        SaveTechnologies();
        SaveVotes();
        SaveDepartments();
        SaveBudget();
    }
    catch (const exception& e) {
        SetConsoleColor(12);
        cerr << "Критическая ошибка: " << e.what() << endl;
        SetConsoleColor(7);
        return 1;
    }
    return 0;
}