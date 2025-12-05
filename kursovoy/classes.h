#ifndef CLASSES_H
#define CLASSES_H

#include <string>
#include <vector>
#include <memory>
#include "abstract.h"
#include "mistakes.h"

using namespace std;

class Department {
private:
    string name;
    int weight;
public:
    Department();
    Department(string n, int w);
    Department(const Department& other);
    string GetName() const;
    int GetWeight() const;
    void SetName(string n);
    void SetWeight(int w);
    bool operator<(const Department& other) const;
    bool operator==(const Department& other) const;
    friend ostream& operator<<(ostream& os, const Department& dept);
    friend istream& operator>>(istream& is, Department& dept);
};

class Technology : public IEntity {
private:
    string techName;
    double cost;
    int usefulness;
    int profitability;
    int risks;
    double techRating;
    double allocatedBudget;
public:
    Technology();
    Technology(string n, double c, int u, int p, int r);
    Technology(const Technology& other);
    virtual ~Technology() = default;
    string GetName() const;
    double GetCost() const;
    int GetUsefulness() const;
    int GetProfitability() const;
    int GetRisks() const;
    double GetRating() const;
    double GetAllocatedBudget() const;
    void SetName(string n);
    void SetCost(double c);
    void SetUsefulness(int u);
    void SetProfitability(int p);
    void SetRisks(int r);
    void SetRating(double r);
    void SetAllocatedBudget(double b);
    double CalculateObjectiveScore() const;
    virtual double CalculatePriority() const;
    void DisplayInfo() const override;
    string GetType() const override;
    static int GetTotalTechnologiesCount();
    friend ostream& operator<<(ostream& os, const Technology& tech);
    friend istream& operator>>(istream& is, Technology& tech);
};

class AdvancedTechnology : public IEntity {
private:
    string advName;
    double advCost;
    int advUsefulness;
    int advProfitability;
    int advRisks;
    double advRating;
    double advAllocatedBudget;
    string category;
    unique_ptr<string> researchArea;
public:
    AdvancedTechnology(const string& n, double c, int u, int p, int r,
        const string& cat);
    ~AdvancedTechnology() override;
    void CalculateRating();
    void DisplayInfo() const override;
    string GetType() const override;
    void SetResearchArea(const string& area);
    string GetCategory() const;
    double CalculateObjectiveScore() const;
    double CalculatePriority() const;
    string GetName() const;
    double GetCost() const;
    int GetUsefulness() const;
    int GetProfitability() const;
    int GetRisks() const;
    double GetRating() const;
    double GetAllocatedBudget() const;
    void SetName(string n);
    void SetCost(double c);
    void SetUsefulness(int u);
    void SetProfitability(int p);
    void SetRisks(int r);
    void SetRating(double r);
    void SetAllocatedBudget(double b);
};

class User {
private:
    string username;
    string password;
    string salt;
    bool status;
    string department;
public:
    User();
    User(string l, string p, string s, string d);
    User(const User& other);
    void Ban();
    void Unban();
    string GetUsername() const;
    string GetPassword() const;
    bool GetStatus() const;
    string GetSalt() const;
    string GetDepartment() const;
    void SetUsername(string l);
    void SetPassword(string p);
    void SetStatus(bool a);
    void SetDepartment(string d);
    bool operator==(const User& other) const;
    bool operator<(const User& other) const;
    friend ostream& operator<<(ostream& os, const User& user);
    friend istream& operator>>(istream& is, User& user);
};

struct Vote {
    string username;
    string technologyName;
    int score;
    Vote();
    Vote(const string& u, const string& t, int s);
    friend ostream& operator<<(ostream& os, const Vote& vote);
    friend istream& operator>>(istream& is, Vote& vote);
};

class BudgetManager {
private:
    vector<shared_ptr<AdvancedTechnology>> votables;
    double totalBudget;
    static int instanceCount;
public:
    BudgetManager(double budget);
    ~BudgetManager();
    void AddVotable(shared_ptr<AdvancedTechnology> votable);
    void DistributeBudget();
    void DisplayAll() const;
    static int GetInstanceCount();
    double GetTotalBudget() const;
    void SetTotalBudget(double budget);
};

extern vector<User> users;
extern vector<Technology> technologies;
extern vector<Vote> votes;
extern vector<Department> departments;
extern double companyBudget;
extern bool votingActive;
extern User currentUser;
extern shared_ptr<BudgetManager> budgetManager;

#endif