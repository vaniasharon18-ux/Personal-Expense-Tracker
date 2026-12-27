
#include "expense.h"
#include <limits>
#include <sstream>

int main()
{
    ExpenseTracker tracker;
    int choice;

    do
    {
        cout << "\n====================================\n";
        cout << "       PERSONAL EXPENSE TRACKER\n";
        cout << "====================================\n";

        cout << "1. Add Expense\n";
        cout << "2. View All Expenses\n";
        cout << "3. Search Expense by Category\n";
        cout << "4. Delete Expense\n";
        cout << "5. View Total Spending\n";
        cout << "6. Monthly Expense Report\n";
        cout << "7. Set Monthly Budget\n";
        cout << "8. View Budget Status\n";
        cout << "9. Exit\n";

        cout << "\nEnter your choice: ";

        string value;
        getline(cin, value);

        stringstream ss(value);
        char extra;

        if (!(ss >> choice) || (ss >> extra))
        {
            cout << "Please enter a valid menu number.\n";
            continue;
        }

        switch (choice)
        {
            case 1:
                tracker.addExpense();
                break;

            case 2:
                tracker.viewExpenses();
                break;

            case 3:
                tracker.searchExpense();
                break;

            case 4:
                tracker.deleteExpense();
                break;

            case 5:
                tracker.showTotal();
                break;

            case 6:
                tracker.monthlyReport();
                break;

            case 7:
                tracker.setBudget();
                break;

            case 8:
                tracker.budgetStatus();
                break;

            case 9:
                cout << "\nThank you for using Personal Expense Tracker!\n";
                break;

            default:
                cout << "Invalid choice. Select 1 to 9.\n";
        }

    } while (choice != 9);

    return 0;
}
