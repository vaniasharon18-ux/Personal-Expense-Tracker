#include "expense.h"
#include <fstream>
#include <iomanip>
#include <sstream>
#include <limits>
#include <algorithm>
#include <map>

namespace
{
    string getInput(string message)
    {
        string value;
        cout << message;
        getline(cin, value);
        return value;
    }

    double getAmount(string message)
    {
        while (true)
        {
            string value = getInput(message);
            stringstream ss(value);
            double amount;
            char extra;

            if (ss >> amount && !(ss >> extra) && amount > 0)
                return amount;

            cout << "Enter a valid amount greater than zero.\n";
        }
    }

    int getNumber(string message)
    {
        while (true)
        {
            string value = getInput(message);
            stringstream ss(value);
            int number;
            char extra;

            if (ss >> number && !(ss >> extra) && number > 0)
                return number;

            cout << "Enter a valid positive number.\n";
        }
    }

    string clean(string value)
    {
        for (char &c : value)
        {
            if (c == '|')
                c = '/';
        }
        return value;
    }

    bool validDate(string date)
    {
        if (date.size() != 10 ||
            date[2] != '-' || date[5] != '-')
            return false;

        int day, month, year;

        try
        {
            day = stoi(date.substr(0, 2));
            month = stoi(date.substr(3, 2));
            year = stoi(date.substr(6, 4));
        }
        catch (...)
        {
            return false;
        }

        for (int i = 0; i < 10; i++)
        {
            if (i == 2 || i == 5)
                continue;

            if (date[i] < '0' || date[i] > '9')
                return false;
        }

        if (year < 1 || month < 1 || month > 12)
            return false;

        int days[] = {31, 28, 31, 30, 31, 30,
                      31, 31, 30, 31, 30, 31};

        bool leap = (year % 400 == 0) ||
                    (year % 4 == 0 && year % 100 != 0);

        if (leap)
            days[1] = 29;

        return day >= 1 && day <= days[month - 1];
    }

    string getDate()
    {
        while (true)
        {
            string date = getInput("Enter date (DD-MM-YYYY): ");

            if (validDate(date))
                return date;

            cout << "Invalid date. Please try again.\n";
        }
    }
}

ExpenseTracker::ExpenseTracker()
{
    nextId = 1;
    loadExpenses();
    loadBudgets();
}

void ExpenseTracker::loadExpenses()
{
    ifstream file("expenses.txt");
    string line;

    while (getline(file, line))
    {
        stringstream ss(line);
        string id, amount, category, description, date;

        if (getline(ss, id, '|') &&
            getline(ss, amount, '|') &&
            getline(ss, category, '|') &&
            getline(ss, description, '|') &&
            getline(ss, date))
        {
            try
            {
                Expense e;
                e.id = stoi(id);
                e.amount = stod(amount);
                e.category = category;
                e.description = description;
                e.date = date;

                if (e.id <= 0 || e.amount <= 0 ||
                    !validDate(e.date))
                    continue;

                expenses.push_back(e);
                nextId = max(nextId, e.id + 1);
            }
            catch (...)
            {
                continue;
            }
        }
    }
}

void ExpenseTracker::saveExpenses()
{
    ofstream file("expenses.txt");

    if (!file)
    {
        cout << "Error saving expenses!\n";
        return;
    }

    for (const Expense &e : expenses)
    {
        file << e.id << "|"
             << e.amount << "|"
             << e.category << "|"
             << e.description << "|"
             << e.date << "\n";
    }
}

void ExpenseTracker::loadBudgets()
{
    ifstream file("budgets.txt");
    string month;
    double amount;

    while (file >> month >> amount)
    {
        if (month.size() == 7 && amount > 0)
            budgets[month] = amount;
    }
}

void ExpenseTracker::saveBudgets()
{
    ofstream file("budgets.txt");

    if (!file)
    {
        cout << "Error saving budgets!\n";
        return;
    }

    for (const auto &b : budgets)
        file << b.first << " " << b.second << "\n";
}

void ExpenseTracker::addExpense()
{
    Expense e;

    cout << "\n--- ADD EXPENSE ---\n";

    e.id = nextId++;
    e.amount = getAmount("Enter amount (Rs.): ");

    e.category = clean(getInput(
        "Enter category (Food/Travel/Shopping/Other): "));

    e.description = clean(getInput("Enter description: "));

    if (e.category.empty() || e.description.empty())
    {
        cout << "Category and description cannot be empty.\n";
        nextId--;
        return;
    }

    e.date = getDate();

    expenses.push_back(e);
    saveExpenses();

    cout << "\nExpense added successfully!\n";
}

void ExpenseTracker::viewExpenses()
{
    cout << "\n--- ALL EXPENSES ---\n";

    if (expenses.empty())
    {
        cout << "No expenses recorded yet.\n";
        return;
    }

    cout << left
         << setw(6) << "ID"
         << setw(12) << "Amount"
         << setw(15) << "Category"
         << setw(25) << "Description"
         << "Date\n";

    cout << string(75, '-') << "\n";

    cout << fixed << setprecision(2);

    for (const Expense &e : expenses)
    {
        cout << left
             << setw(6) << e.id
             << setw(12) << e.amount
             << setw(15) << e.category
             << setw(25) << e.description
             << e.date << "\n";
    }
}

void ExpenseTracker::searchExpense()
{
    string category = getInput(
        "\nEnter category to search: ");

    if (category.empty())
    {
        cout << "Category cannot be empty.\n";
        return;
    }

    bool found = false;

    cout << "\n--- SEARCH RESULTS ---\n";

    for (const Expense &e : expenses)
    {
        if (e.category == category)
        {
            cout << "ID: " << e.id
                 << " | Amount: Rs. " << e.amount
                 << " | Description: " << e.description
                 << " | Date: " << e.date << "\n";

            found = true;
        }
    }

    if (!found)
        cout << "No expenses found in this category.\n";
}

void ExpenseTracker::deleteExpense()
{
    int id = getNumber("\nEnter expense ID to delete: ");

    for (auto it = expenses.begin(); it != expenses.end(); ++it)
    {
        if (it->id == id)
        {
            expenses.erase(it);
            saveExpenses();

            cout << "Expense deleted successfully!\n";
            return;
        }
    }

    cout << "Expense ID not found.\n";
}

void ExpenseTracker::showTotal()
{
    double total = 0;

    for (const Expense &e : expenses)
        total += e.amount;

    cout << fixed << setprecision(2);
    cout << "\nTotal Spending: Rs. " << total << "\n";
}

void ExpenseTracker::monthlyReport()
{
    string month = getInput(
        "\nEnter month (MM-YYYY): ");

    if (month.size() != 7 || month[2] != '-')
    {
        cout << "Invalid format. Use MM-YYYY.\n";
        return;
    }

    try
    {
        int m = stoi(month.substr(0, 2));
        int y = stoi(month.substr(3, 4));

        if (m < 1 || m > 12 || y < 1 ||
            month[0] < '0' || month[0] > '9' ||
            month[1] < '0' || month[1] > '9' ||
            month[3] < '0' || month[3] > '9' ||
            month[4] < '0' || month[4] > '9' ||
            month[5] < '0' || month[5] > '9' ||
            month[6] < '0' || month[6] > '9')
        {
            cout << "Invalid month.\n";
            return;
        }
    }
    catch (...)
    {
        cout << "Invalid month.\n";
        return;
    }

    double total = 0;
    int count = 0;

    cout << "\n--- MONTHLY REPORT: " << month << " ---\n";

    for (const Expense &e : expenses)
    {
        if (e.date.substr(3, 7) == month)
        {
            cout << e.category << " | "
                 << e.description << " | Rs. "
                 << e.amount << "\n";

            total += e.amount;
            count++;
        }
    }

    cout << fixed << setprecision(2);
    cout << "\nNumber of expenses: " << count << "\n";
    cout << "Total spending: Rs. " << total << "\n";
}

void ExpenseTracker::setBudget()
{
    string month = getInput(
        "\nEnter month (MM-YYYY): ");

    if (month.size() != 7 || month[2] != '-')
    {
        cout << "Invalid format. Use MM-YYYY.\n";
        return;
    }

    try
    {
        int m = stoi(month.substr(0, 2));
        int y = stoi(month.substr(3, 4));

        if (m < 1 || m > 12 || y < 1 ||
            month[0] < '0' || month[0] > '9' ||
            month[1] < '0' || month[1] > '9' ||
            month[3] < '0' || month[3] > '9' ||
            month[4] < '0' || month[4] > '9' ||
            month[5] < '0' || month[5] > '9' ||
            month[6] < '0' || month[6] > '9')
        {
            cout << "Invalid month.\n";
            return;
        }
    }
    catch (...)
    {
        cout << "Invalid month.\n";
        return;
    }

    double amount = getAmount("Enter monthly budget (Rs.): ");

    budgets[month] = amount;
    saveBudgets();

    cout << "Monthly budget saved successfully!\n";
}

void ExpenseTracker::budgetStatus()
{
    string month = getInput(
        "\nEnter month (MM-YYYY): ");

    if (month.size() != 7 || month[2] != '-')
    {
        cout << "Invalid format. Use MM-YYYY.\n";
        return;
    }

    try
    {
        int m = stoi(month.substr(0, 2));
        int y = stoi(month.substr(3, 4));

        if (m < 1 || m > 12 || y < 1 ||
            month[0] < '0' || month[0] > '9' ||
            month[1] < '0' || month[1] > '9' ||
            month[3] < '0' || month[3] > '9' ||
            month[4] < '0' || month[4] > '9' ||
            month[5] < '0' || month[5] > '9' ||
            month[6] < '0' || month[6] > '9')
        {
            cout << "Invalid month.\n";
            return;
        }
    }
    catch (...)
    {
        cout << "Invalid month.\n";
        return;
    }

    if (budgets.find(month) == budgets.end())
    {
        cout << "No budget set for this month.\n";
        return;
    }

    double spent = 0;

    for (const Expense &e : expenses)
    {
        if (e.date.substr(3, 7) == month)
            spent += e.amount;
    }

    double budget = budgets[month];

    cout << fixed << setprecision(2);
    cout << "\nMonthly Budget: Rs. " << budget;
    cout << "\nTotal Spent: Rs. " << spent;
    cout << "\nRemaining: Rs. " << budget - spent << "\n";

    if (spent > budget)
        cout << "Warning: You exceeded your budget!\n";
    else
        cout << "You are within your budget!\n";
}
