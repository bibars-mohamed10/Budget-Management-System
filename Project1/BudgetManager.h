#ifndef BUDGETMANAGER_H
#define BUDGETMANAGER_H

#include "Transaction.h"

#include <memory>
#include <string>
#include <vector>

class BudgetManager {
private:
    std::vector<std::unique_ptr<Transaction>> ledger;

public:
    BudgetManager() = default;
    BudgetManager(const BudgetManager&) = delete;
    BudgetManager& operator=(const BudgetManager&) = delete;

    void addIncome(std::string date, std::string description, double amount, std::string source);
    void addExpense(std::string date, std::string description, double amount, std::string category);
    void showAll() const;

    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
};

#endif
