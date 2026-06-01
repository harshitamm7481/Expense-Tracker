#include <iostream>
#include <vector>
#include <fstream>
#include <string>
using namespace std;
class Expense {
private:
    float amount;
    string category;
    string date;
public:
    void getData() {
        cout << "Enter amount: ";
        cin >> amount;
        cin.ignore();
        cout << "Enter category: ";
        getline(cin, category);
        cout << "Enter date (DD/MM/YYYY): ";
        getline(cin, date);
    }
    void showData() const {
        cout << "Amount: " << amount
             << " | Category: " << category
             << " | Date: " << date << endl;
    }
    float getAmount() const {
        return amount;
    }
    string getCategory() const {
        return category;
    }
    void saveToFile(ofstream &file) const {
        file << amount << "|" << category << "|" << date << endl;
    }
    bool loadFromFile(ifstream &file) {
        string line;
        if (!getline(file, line))
            return false;
        size_t pos1 = line.find('|');
        size_t pos2 = line.find('|', pos1 + 1);
        if (pos1 == string::npos || pos2 == string::npos)
            return false;
        amount = stof(line.substr(0, pos1));
        category = line.substr(pos1 + 1, pos2 - pos1 - 1);
        date = line.substr(pos2 + 1);
        return true;
    }
};
class ExpenseTracker {
private:
    vector<Expense> expenses;
public:
    void addExpense() {
        Expense e;
        e.getData();
        expenses.push_back(e);
        cout << "Expense Added!\n";
    }
    void displayExpenses() {
        if (expenses.empty()) {
            cout << "No expenses found!\n";
            return;
        }
        for (const auto &e : expenses)
            e.showData();
    }
    void totalExpense() {
        float total = 0;
        for (const auto &e : expenses)
            total += e.getAmount();
        cout << "Total Expense: " << total << endl;
    }
    void searchByCategory() {
        string cat;
        cout << "Enter category: ";
        cin.ignore();
        getline(cin, cat);
        bool found = false;
        for (const auto &e : expenses) {
            if (e.getCategory() == cat) {
                e.showData();
                found = true;
            }
        }
        if (!found)
            cout << "No records found!\n";
    }
    void saveToFile() {
        ofstream file("expenses.txt");
        if (!file) {
            cout << "Error opening file!\n";
            return;
        }
        for (const auto &e : expenses)
            e.saveToFile(file);
        file.close();
        cout << "Saved to file!\n";
    }
    void loadFromFile() {
        ifstream file("expenses.txt");
        if (!file) {
            cout << "No file found!\n";
            return;
        }
        expenses.clear();
        while (true) {
            Expense e;
            if (!e.loadFromFile(file))
               break;
            expenses.push_back(e);
        }
        file.close();
        cout << "Data loaded!\n";
    }
    void highestExpense() {
        if (expenses.empty()) {
            cout << "No data!\n";
            return;
        }
        Expense maxE = expenses[0];
        for (const auto &e : expenses) {
            if (e.getAmount() > maxE.getAmount())
                maxE = e;
        }
        cout << "Highest Expense:\n";
        maxE.showData();
    }
};
int main() {
    ExpenseTracker tracker;
    int choice;
    do {
        cout << "\n===== EXPENSE TRACKER =====\n";
        cout << "1. Add Expense\n";
        cout << "2. View Expenses\n";
        cout << "3. Show Total Expense\n";
        cout << "4. Search by Category\n";
        cout << "5. Save to File\n";
        cout << "6. Load from File\n";
        cout << "7. Highest Expense\n";
        cout << "8. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        switch (choice) {
            case 1:
                tracker.addExpense();
                break;
            case 2:
                tracker.displayExpenses();
                break;
            case 3:
                tracker.totalExpense();
                break;
            case 4:
                tracker.searchByCategory();
                break;
            case 5:
                tracker.saveToFile();
                break;
            case 6:
                tracker.loadFromFile();
                break;
            case 7:
                tracker.highestExpense();
                break;
            case 8:
                cout << "Goodbye!\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 8);
    return 0;
}
