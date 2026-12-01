#include "Expense.h"

#include <iostream>
#include <utility>

Expense::Expense(std::string date, std::string description, double amount, std::string category)
    : Transaction(std::move(date), std::move(description), amount),
      category(std::move(category)) {}

double Expense::setSignedAmount() const {
    return -amount;
}

void Expense::display() const {
    std::cout << "[EXPENSE] " << date << " | " << description << " | Category: "
              << category << " | Amount: -" << amount << " HUF\n";
}