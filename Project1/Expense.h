#pragma once
#ifndef EXPENSE_H
#define EXPENSE_H

#include "Transaction.h"

class Expense : public Transaction {
private:
    std::string category;

public:
    Expense(std::string date, std::string description, double amount, std::string category);
    void display() const override;
    double setSignedAmount() const override;
    const std::string& getSpecificField() const override { return category; }
};


#endif