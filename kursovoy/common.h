#ifndef COMMON_H
#define COMMON_H

#include <string>
#include <vector>
#include "classes.h"

using namespace std;

void AddTechnology();
void OutputAllTechnologies();
void EditTechnology(int index);
void DeleteTechnology();
void ManageTechnologiesMenu();
void SearchTechnology(bool user);
void SortTechnologies(bool user);
void SearchOptionsHandler(int option, vector<Technology>& foundTechnologies);
void SortOptionsHandler(int option, bool ascending);
void OutputUsers();
void ChangeUserPassword(int pos);
void StartVoting();
void VoteForTechnology(int userIndex);
void ViewVotingResults(bool isAdmin);
void SetCompanyBudget();
void CalculateBudgetDistribution();
void GenerateReport();
void ManageDepartments();
void ShowStatistics();
void FilterTechnologies(bool user);

#endif