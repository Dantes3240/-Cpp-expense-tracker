#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

struct Expense {
    std::string date;     // YYYY-MM-DD
    std::string category; // e.g., Food, Transport, Tools
    double amount = 0.0;
    std::string note;
};

constexpr const char* DATA_FILE = "expenses.csv";

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

std::string sanitizeCsv(const std::string& value) {
    std::string out = value;
    for (char& ch : out) {
        if (ch == ',') {
            ch = ';';
        }
    }
    return out;
}

std::vector<Expense> loadExpenses(const std::string& filename) {
    std::vector<Expense> expenses;
    std::ifstream in(filename);
    if (!in.is_open()) {
        return expenses;
    }

    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) {
            continue;
        }
        std::stringstream ss(line);
        std::string date, category, amountStr, note;

        if (std::getline(ss, date, ',') &&
            std::getline(ss, category, ',') &&
            std::getline(ss, amountStr, ',') &&
            std::getline(ss, note)) {
            try {
                Expense e;
                e.date = date;
                e.category = category;
                e.amount = std::stod(amountStr);
                e.note = note;
                expenses.push_back(e);
            } catch (...) {
                // Skip malformed rows instead of crashing
            }
        }
    }
    return expenses;
}

bool saveExpenses(const std::string& filename, const std::vector<Expense>& expenses) {
    std::ofstream out(filename);
    if (!out.is_open()) {
        return false;
    }
    for (const auto& e : expenses) {
        out << sanitizeCsv(e.date) << ','
            << sanitizeCsv(e.category) << ','
            << std::fixed << std::setprecision(2) << e.amount << ','
            << sanitizeCsv(e.note) << '\n';
    }
    return true;
}

void addExpense(std::vector<Expense>& expenses) {
    Expense e;
    std::cout << "Date (YYYY-MM-DD): ";
    std::getline(std::cin, e.date);

    std::cout << "Category (e.g., Food, Transport, Hosting): ";
    std::getline(std::cin, e.category);

    while (true) {
        std::cout << "Amount: ";
        if (std::cin >> e.amount && e.amount >= 0.0) {
            clearInput();
            break;
        }
        std::cout << "Invalid amount. Enter a non-negative number.\n";
        clearInput();
    }

    std::cout << "Note: ";
    std::getline(std::cin, e.note);

    expenses.push_back(e);
    if (saveExpenses(DATA_FILE, expenses)) {
        std::cout << "Saved.\n";
    } else {
        std::cout << "Warning: Could not write to " << DATA_FILE << ".\n";
    }
}

void listExpenses(const std::vector<Expense>& expenses) {
    if (expenses.empty()) {
        std::cout << "No expenses recorded yet.\n";
        return;
    }

    double total = 0.0;
    std::cout << "\n#   Date        Category        Amount     Note\n";
    std::cout << "-----------------------------------------------------------\n";
    for (size_t i = 0; i < expenses.size(); ++i) {
        const auto& e = expenses[i];
        total += e.amount;
        std::cout << std::left << std::setw(4) << (i + 1)
                  << std::setw(12) << e.date
                  << std::setw(16) << e.category
                  << std::right << std::setw(9) << std::fixed << std::setprecision(2) << e.amount
                  << "   " << std::left << e.note << '\n';
    }
    std::cout << "-----------------------------------------------------------\n";
    std::cout << "Total: " << std::fixed << std::setprecision(2) << total << "\n\n";
}

int main() {
    std::vector<Expense> expenses = loadExpenses(DATA_FILE);

    while (true) {
        std::cout << "=== C++ Expense Tracker ===\n"
                  << "1. Add expense\n"
                  << "2. List expenses & total\n"
                  << "3. Exit\n"
                  << "Choice: ";

        int choice = 0;
        if (!(std::cin >> choice)) {
            std::cout << "Please enter 1, 2, or 3.\n";
            clearInput();
            continue;
        }
        clearInput();

        if (choice == 1) {
            addExpense(expenses);
        } else if (choice == 2) {
            listExpenses(expenses);
        } else if (choice == 3) {
            std::cout << "Goodbye.\n";
            break;
        } else {
            std::cout << "Invalid choice.\n";
        }
    }

    return 0;
}
