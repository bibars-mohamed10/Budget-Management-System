#include "Income.h"

#include <iostream>
#include <utility>

Income::Income(std::string date, std::string description, double amount, std::string source)
    : Transaction(std::move(date), std::move(description), amount),
      source(std::move(source)) {}

double Income::setSignedAmount() const {
    return amount;
}

void Income::display() const {
    std::cout << "[INCOME] " << date << " | " << description << " | Source: "
              << source << " | Amount: +" << amount << " HUF\n";
}