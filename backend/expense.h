
#ifndef EXPENSE_H
#define EXPENSE_H

#include <iostream>
#include <vector>
#include <string>
#include <map>
using namespace std;

struct Expense
{
    int id;
    double amount;
    string category;
    string description;
    string date;
};

class ExpenseTracker
{
private:
    vector<Expense> expenses;
    int nextId;
    map<string, double> budgets;
    void loadExpenses();
    void saveExpenses();
    void loadBudgets();
    void saveBudgets();

public:
    ExpenseTracker();

    void addExpense();
    void viewExpenses();
    void searchExpense();
    void deleteExpense();
    void showTotal();
    void monthlyReport();
    void setBudget();
    void budgetStatus();
};

#endif
