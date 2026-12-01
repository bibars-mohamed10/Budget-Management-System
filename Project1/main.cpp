#include "BudgetManager.h"

#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string value;
    if (!std::getline(std::cin, value)) {
        throw std::runtime_error("Input ended unexpectedly.");
    }
    return value;
}

double readAmount() {
    const std::string input = readLine("Enter Amount (HUF): ");
    std::istringstream parser(input);
    double amount = 0.0;
    if (!(parser >> amount)) {
        throw std::invalid_argument("Enter a valid numeric amount.");
    }
    parser >> std::ws;
    if (!parser.eof()) {
        throw std::invalid_argument("Enter only the amount, without extra characters.");
    }
    return amount;
}

} // namespace

int main() {
    BudgetManager manager;
    const std::string filename = "budget_data.txt";

    try {
        manager.loadFromFile(filename);
    } catch (const std::exception& error) {
        std::cerr << "Could not load saved budget data: " << error.what() << '\n';
        return 1;
    }

    int choice = 0;
    while (choice != 4) {
        std::cout << "\n==== Budget Manager ====\n"
                  << "1. Add Income\n"
                  << "2. Add Expense\n"
                  << "3. Show Financial Report\n"
                  << "4. Save and Exit\n"
                  << "Enter your choice (1-4): ";

        try {
            if (!(std::cin >> choice)) {
                if (std::cin.eof()) {
                    break;
                }
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                throw std::invalid_argument("Enter a number between 1 and 4.");
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            if (choice == 1) {
                const std::string date = readLine("Enter Date (YYYY-MM-DD): ");
                const std::string description = readLine("Enter Description: ");
                const double amount = readAmount();
                const std::string source = readLine("Enter Income Source: ");
                manager.addIncome(date, description, amount, source);
            } else if (choice == 2) {
                const std::string date = readLine("Enter Date (YYYY-MM-DD): ");
                const std::string description = readLine("Enter Description: ");
                const double amount = readAmount();
                const std::string category = readLine("Enter Expense Category: ");
                manager.addExpense(date, description, amount, category);
            } else if (choice == 3) {
                manager.showAll();
            } else if (choice != 4) {
                std::cout << "Unknown selection. Choose an option from 1 to 4.\n";
            }
        } catch (const std::exception& error) {
            std::cerr << "Input error: " << error.what() << '\n';
        }
    }

    try {
        manager.saveToFile(filename);
    } catch (const std::exception& error) {
        std::cerr << "Could not save budget data: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
