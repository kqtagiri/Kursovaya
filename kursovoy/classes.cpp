#include "classes.h"
#include "helpers.h"
#include "mistakes.h"
#include <stdexcept>
#include <sstream>
#include <algorithm>

Department::Department() : name(""), weight(1) {}
Department::Department(string n, int w) : name(n), weight(w) {}
Department::Department(const Department& other) : name(other.name), weight(other.weight) {}
string Department::GetName() const { return name; }
int Department::GetWeight() const { return weight; }
void Department::SetName(string n) { name = n; }
void Department::SetWeight(int w) { weight = w; }
bool Department::operator<(const Department& other) const {
    return weight < other.weight;
}
bool Department::operator==(const Department& other) const {
    return name == other.name;
}
ostream& operator<<(ostream& os, const Department& dept) {
    os << dept.name << "|" << dept.weight;
    return os;
}
istream& operator>>(istream& is, Department& dept) {
    string line;
    if (getline(is, line)) {
        int pos = line.find('|');
        if (pos != string::npos) {
            dept.name = line.substr(0, pos);
            dept.weight = stoi(line.substr(pos + 1));
        }
    }
    return is;
}

Technology::Technology() : cost(0), usefulness(0), profitability(0), risks(0), techRating(0), allocatedBudget(0) {}
Technology::Technology(string n, double c, int u, int p, int r)
    : techName(n), cost(c), usefulness(u), profitability(p), risks(r), techRating(0), allocatedBudget(0) {}

Technology::Technology(const Technology& other)
    : techName(other.techName), cost(other.cost), usefulness(other.usefulness),
    profitability(other.profitability), risks(other.risks),
    techRating(other.techRating), allocatedBudget(other.allocatedBudget) {}

string Technology::GetName() const { return techName; }
double Technology::GetCost() const { return cost; }
int Technology::GetUsefulness() const { return usefulness; }
int Technology::GetProfitability() const { return profitability; }
int Technology::GetRisks() const { return risks; }
double Technology::GetRating() const { return techRating; }
double Technology::GetAllocatedBudget() const { return allocatedBudget; }
void Technology::SetName(string n) { techName = n; }
void Technology::SetCost(double c) { cost = c; }
void Technology::SetUsefulness(int u) { usefulness = u; }
void Technology::SetProfitability(int p) { profitability = p; }
void Technology::SetRisks(int r) { risks = r; }
void Technology::SetRating(double r) { techRating = r; }
void Technology::SetAllocatedBudget(double b) { allocatedBudget = b; }

double Technology::CalculateObjectiveScore() const {
    return (usefulness * 0.4 + profitability * 0.35 + (10 - risks) * 0.25);
}
double Technology::CalculatePriority() const {
    return (usefulness + profitability) / 2.0;
}
void Technology::DisplayInfo() const {
    cout << "Технология: " << techName << ", Стоимость: " << cost
        << " млн руб, Рейтинг: " << techRating << "%";
}
string Technology::GetType() const {
    return "Technology";
}
int Technology::GetTotalTechnologiesCount() {
    static int count = 0;
    return count;
}
ostream& operator<<(ostream& os, const Technology& tech) {
    os << tech.techName << "|" << tech.cost << "|" << tech.usefulness << "|"
        << tech.profitability << "|" << tech.risks << "|" << tech.techRating << "|"
        << tech.allocatedBudget;
    return os;
}
istream& operator>>(istream& is, Technology& tech) {
    string line;
    if (getline(is, line)) {
        vector<string> tokens;
        stringstream ss(line);
        string token;
        while (getline(ss, token, '|')) {
            tokens.push_back(token);
        }
        if (tokens.size() >= 5) {
            tech.techName = tokens[0];
            tech.cost = stod(tokens[1]);
            tech.usefulness = stoi(tokens[2]);
            tech.profitability = stoi(tokens[3]);
            tech.risks = stoi(tokens[4]);
            if (tokens.size() > 5) tech.techRating = stod(tokens[5]);
            if (tokens.size() > 6) tech.allocatedBudget = stod(tokens[6]);
        }
    }
    return is;
}

AdvancedTechnology::AdvancedTechnology(const string& n, double c, int u, int p, int r,
    const string& cat)
    : advName(n), advCost(c), advUsefulness(u), advProfitability(p),
    advRisks(r), advRating(0), advAllocatedBudget(0), category(cat) {
    researchArea = make_unique<string>("Общие исследования");
}

AdvancedTechnology::~AdvancedTechnology() = default;

void AdvancedTechnology::CalculateRating() {
    try {
        double baseRating = CalculateObjectiveScore() * 10;
        if (!Helpers::ValidateRange(baseRating, 0.0, 100.0)) {
            throw out_of_range("Рейтинг вне допустимого диапазона");
        }
        if (category == "AI") baseRating *= 1.1;
        else if (category == "Quantum") baseRating *= 1.2;
        advRating = min(baseRating, 100.0);
        Helpers::IncrementCallCount();
    }
    catch (const exception& e) {
        SetConsoleColor(12);
        cerr << "Ошибка при расчете рейтинга: " << e.what() << endl;
        SetConsoleColor(7);
        advRating = 0;
    }
}

void AdvancedTechnology::DisplayInfo() const {
    cout << "Продвинутая технология: " << advName << ", Стоимость: " << advCost
        << " млн руб, Рейтинг: " << advRating << "%"
        << ", Категория: " << category;
    if (researchArea) {
        cout << ", Область исследований: " << *researchArea;
    }
}

string AdvancedTechnology::GetType() const {
    return "AdvancedTechnology";
}

void AdvancedTechnology::SetResearchArea(const string& area) {
    if (researchArea) {
        *researchArea = area;
    }
}

string AdvancedTechnology::GetCategory() const {
    return category;
}

double AdvancedTechnology::CalculateObjectiveScore() const {
    double baseScore = (advUsefulness * 0.4 + advProfitability * 0.35 + (10 - advRisks) * 0.25);
    return baseScore * 1.05;
}

double AdvancedTechnology::CalculatePriority() const {
    double basePriority = (advUsefulness + advProfitability) / 2.0;
    if (category == "AI") return basePriority * 1.2;
    if (category == "Quantum") return basePriority * 1.3;
    return basePriority;
}

string AdvancedTechnology::GetName() const { return advName; }
double AdvancedTechnology::GetCost() const { return advCost; }
int AdvancedTechnology::GetUsefulness() const { return advUsefulness; }
int AdvancedTechnology::GetProfitability() const { return advProfitability; }
int AdvancedTechnology::GetRisks() const { return advRisks; }
double AdvancedTechnology::GetRating() const { return advRating; }
double AdvancedTechnology::GetAllocatedBudget() const { return advAllocatedBudget; }
void AdvancedTechnology::SetName(string n) { advName = n; }
void AdvancedTechnology::SetCost(double c) { advCost = c; }
void AdvancedTechnology::SetUsefulness(int u) { advUsefulness = u; }
void AdvancedTechnology::SetProfitability(int p) { advProfitability = p; }
void AdvancedTechnology::SetRisks(int r) { advRisks = r; }
void AdvancedTechnology::SetRating(double r) { advRating = r; }
void AdvancedTechnology::SetAllocatedBudget(double b) { advAllocatedBudget = b; }

User::User() : status(true), department("Другие отделы") {}
User::User(string l, string p, string s, string d)
    : username(l), password(p), salt(s), status(true), department(d) {}

User::User(const User& other)
    : username(other.username), password(other.password),
    salt(other.salt), status(other.status), department(other.department) {}

void User::Ban() { status = false; }
void User::Unban() { status = true; }

string User::GetUsername() const { return username; }
string User::GetPassword() const { return password; }
bool User::GetStatus() const { return status; }
string User::GetSalt() const { return salt; }
string User::GetDepartment() const { return department; }
void User::SetUsername(string l) { username = l; }
void User::SetPassword(string p) { password = p; }
void User::SetStatus(bool a) { status = a; }
void User::SetDepartment(string d) { department = d; }

bool User::operator==(const User& other) const {
    return TransformToLower(username) == TransformToLower(other.username);
}

bool User::operator<(const User& other) const {
    return TransformToLower(username) < TransformToLower(other.username);
}

ostream& operator<<(ostream& os, const User& user) {
    os << user.username << "|" << user.password << "|" << user.salt << "|"
        << user.status << "|" << user.department;
    return os;
}

istream& operator>>(istream& is, User& user) {
    string line;
    if (getline(is, line)) {
        vector<string> tokens;
        stringstream ss(line);
        string token;
        while (getline(ss, token, '|')) {
            tokens.push_back(token);
        }
        if (tokens.size() >= 5) {
            user.username = tokens[0];
            user.password = tokens[1];
            user.salt = tokens[2];
            user.status = (tokens[3] == "1" || tokens[3] == "true");
            user.department = tokens[4];
        }
    }
    return is;
}

Vote::Vote() : score(0) {}
Vote::Vote(const string& u, const string& t, int s) : username(u), technologyName(t), score(s) {}

ostream& operator<<(ostream& os, const Vote& vote) {
    os << vote.username << "|" << vote.technologyName << "|" << vote.score;
    return os;
}

istream& operator>>(istream& is, Vote& vote) {
    string line;
    if (getline(is, line)) {
        stringstream ss(line);
        string token;
        vector<string> tokens;
        while (getline(ss, token, '|')) {
            tokens.push_back(token);
        }
        if (tokens.size() >= 3) {
            vote.username = tokens[0];
            vote.technologyName = tokens[1];
            vote.score = stoi(tokens[2]);
        }
    }
    return is;
}

int BudgetManager::instanceCount = 0;

BudgetManager::BudgetManager(double budget) : totalBudget(budget) {
    instanceCount++;
}

BudgetManager::~BudgetManager() {
    instanceCount--;
}

void BudgetManager::AddVotable(shared_ptr<AdvancedTechnology> votable) {
    if (!votable) {
        throw invalid_argument("Пустой указатель на votable");
    }
    votables.push_back(votable);
}

void BudgetManager::DistributeBudget() {
    if (votables.empty()) {
        throw runtime_error("Нет объектов для распределения бюджета");
    }
    try {
        for (auto& votable : votables) {
            votable->CalculateRating();
        }
    }
    catch (const exception& e) {
        SetConsoleColor(12);
        cerr << "Ошибка распределения бюджета: " << e.what() << endl;
        SetConsoleColor(7);
        throw;
    }
}

void BudgetManager::DisplayAll() const {
    for (const auto& votable : votables) {
        votable->DisplayInfo();
        cout << endl;
    }
}

int BudgetManager::GetInstanceCount() {
    return instanceCount;
}

double BudgetManager::GetTotalBudget() const { return totalBudget; }
void BudgetManager::SetTotalBudget(double budget) { totalBudget = budget; }