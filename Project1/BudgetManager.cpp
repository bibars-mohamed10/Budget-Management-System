#include "BudgetManager.h"

#include "Expense.h"
#include "Income.h"

#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {

bool isValidDate(const std::string& date) {
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') {
        return false;
    }

    for (std::size_t index = 0; index < date.size(); ++index) {
        if (index != 4 && index != 7 && (date[index] < '0' || date[index] > '9')) {
            return false;
        }
    }

    const int year = std::stoi(date.substr(0, 4));
    const int month = std::stoi(date.substr(5, 2));
    const int day = std::stoi(date.substr(8, 2));
    if (year < 1900 || month < 1 || month > 12 || day < 1) {
        return false;
    }

    const bool isLeapYear = year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
    const int daysInMonth[] = {31, isLeapYear ? 29 : 28, 31, 30, 31, 30,
                               31, 31, 30, 31, 30, 31};
    return day <= daysInMonth[month - 1];
}

bool isValidAmount(double amount) {
    return std::isfinite(amount) && amount >= 0.0;
}

void validateTransaction(const std::string& date, double amount) {
    if (!isValidDate(date)) {
        throw std::invalid_argument("Enter a real date in YYYY-MM-DD format (year 1900 or later).");
    }
    if (!isValidAmount(amount)) {
        throw std::invalid_argument("Amount must be a finite, non-negative number.");
    }
}

std::string trim(std::string value) {
    const std::string whitespace = " \t\r\n";
    const std::size_t first = value.find_first_not_of(whitespace);
    if (first == std::string::npos) {
        return {};
    }
    const std::size_t last = value.find_last_not_of(whitespace);
    return value.substr(first, last - first + 1);
}

double parseAmount(const std::string& value) {
    std::istringstream input(value);
    double amount = 0.0;
    if (!(input >> amount)) {
        throw std::invalid_argument("Amount is not a valid number.");
    }
    input >> std::ws;
    if (!input.eof() || !isValidAmount(amount)) {
        throw std::invalid_argument("Amount must be a finite, non-negative number.");
    }
    return amount;
}

bool parseQuotedRecord(const std::string& line, char& type, std::string& date,
                       std::string& description, double& amount, std::string& specific) {
    std::istringstream input(line);
    char separator = '\0';
    if (!input.get(type) || !input.get(separator) || separator != ',') {
        return false;
    }

    const auto readQuotedField = [&input](std::string& value) {
        input >> std::ws;
        return input.peek() == '"' && static_cast<bool>(input >> std::quoted(value));
    };

    if (!readQuotedField(date)) {
        return false;
    }
    input >> std::ws;
    if (!input.get(separator) || separator != ',' || !readQuotedField(description)) {
        return false;
    }
    input >> std::ws;
    if (!input.get(separator) || separator != ',') {
        return false;
    }
    input >> std::ws;
    if (!(input >> amount)) {
        return false;
    }
    input >> std::ws;
    if (!input.get(separator) || separator != ',' || !readQuotedField(specific)) {
        return false;
    }

    input >> std::ws;
    return input.eof();
}

} // namespace

void BudgetManager::addIncome(std::string date, std::string description, double amount,
                              std::string source) {
    validateTransaction(date, amount);
    ledger.push_back(std::make_unique<Income>(
        std::move(date), std::move(description), amount, std::move(source)));
}

void BudgetManager::addExpense(std::string date, std::string description, double amount,
                               std::string category) {
    validateTransaction(date, amount);
    ledger.push_back(std::make_unique<Expense>(
        std::move(date), std::move(description), amount, std::move(category)));
}

void BudgetManager::showAll() const {
    if (ledger.empty()) {
        std::cout << "No transactions to display.\n";
        return;
    }

    std::cout << "\n--- Financial Report ---\n";
    double totalBalance = 0.0;
    for (const auto& transaction : ledger) {
        transaction->display();
        totalBalance += transaction->setSignedAmount();
    }
    std::cout << "------------------------\n"
              << "Total Balance: " << totalBalance << " HUF\n";
}

void BudgetManager::saveToFile(const std::string& filename) const {
    std::ofstream outFile(filename);
    if (!outFile) {
        throw std::runtime_error("Could not open the budget file for writing: " + filename);
    }

    outFile << std::setprecision(std::numeric_limits<double>::max_digits10);
    for (const auto& transaction : ledger) {
        const char type = dynamic_cast<const Income*>(transaction.get()) ? 'I' : 'E';
        outFile << type << ',' << std::quoted(transaction->getDate()) << ','
                << std::quoted(transaction->getDescription()) << ','
                << transaction->getAmount() << ','
                << std::quoted(transaction->getSpecificField()) << '\n';
        if (!outFile) {
            throw std::runtime_error("Failed while writing the budget file: " + filename);
        }
    }
    outFile.close();
    if (!outFile) {
        throw std::runtime_error("Failed to finish writing the budget file: " + filename);
    }

    std::cout << "Data saved to " << filename << ".\n";
}

void BudgetManager::loadFromFile(const std::string& filename) {
    std::ifstream inFile(filename);
    if (!inFile) {
        std::error_code error;
        const bool fileExists = std::filesystem::exists(filename, error);
        if (error) {
            throw std::runtime_error("Could not check for a budget file: " + error.message());
        }
        if (fileExists) {
            throw std::runtime_error("Could not open the budget file for reading: " + filename);
        }
        std::cout << "No saved data found. Starting with an empty ledger.\n";
        return;
    }

    std::vector<std::unique_ptr<Transaction>> loadedTransactions;
    std::string line;
    std::size_t lineNumber = 0;
    while (std::getline(inFile, line)) {
        ++lineNumber;
        if (line.empty()) {
            continue;
        }

        char type = '\0';
        std::string date;
        std::string description;
        std::string specific;
        double amount = 0.0;

        const bool isLegacyRecord =
            line.size() >= 2 && line[1] == ',' && (line.size() < 3 || line[2] != '"');
        if (isLegacyRecord) {
            std::istringstream input(line);
            std::string typeText;
            std::string amountText;
            if (!std::getline(input, typeText, ',') ||
                !std::getline(input, date, ',') ||
                !std::getline(input, description, ',') ||
                !std::getline(input, amountText, ',') ||
                !std::getline(input, specific)) {
                throw std::runtime_error("Malformed budget data on line " +
                                         std::to_string(lineNumber) + ".");
            }
            typeText = trim(std::move(typeText));
            if (typeText.size() != 1) {
                throw std::runtime_error("Invalid transaction type on line " +
                                         std::to_string(lineNumber) + ".");
            }
            type = typeText[0];
            date = trim(std::move(date));
            description = trim(std::move(description));
            specific = trim(std::move(specific));
            amount = parseAmount(trim(std::move(amountText)));
        } else if (!parseQuotedRecord(line, type, date, description, amount, specific)) {
            throw std::runtime_error("Malformed budget data on line " +
                                     std::to_string(lineNumber) + ".");
        }

        if (type != 'I' && type != 'E') {
            throw std::runtime_error("Unknown transaction type on line " +
                                     std::to_string(lineNumber) + ".");
        }
        if (!isValidDate(date)) {
            throw std::runtime_error("Invalid date on line " + std::to_string(lineNumber) + ".");
        }
        if (!isValidAmount(amount)) {
            throw std::runtime_error("Invalid amount on line " + std::to_string(lineNumber) + ".");
        }

        if (type == 'I') {
            loadedTransactions.push_back(
                std::make_unique<Income>(date, description, amount, specific));
        } else {
            loadedTransactions.push_back(
                std::make_unique<Expense>(date, description, amount, specific));
        }
    }

    if (inFile.bad()) {
        throw std::runtime_error("Failed while reading the budget file: " + filename);
    }

    ledger.insert(ledger.end(),
                  std::make_move_iterator(loadedTransactions.begin()),
                  std::make_move_iterator(loadedTransactions.end()));
    std::cout << "Loaded " << loadedTransactions.size() << " transaction(s) from "
              << filename << ".\n";
}
