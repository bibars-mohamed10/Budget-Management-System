#pragma once
#ifndef INCOME_H
#define INCOME_H

#include "Transaction.h"

class Income : public Transaction {
private:
    std::string source;

public:
    Income(std::string date, std::string description, double amount, std::string source);
    void display() const override;
    double setSignedAmount() const override;
    const std::string& getSpecificField() const override { return source; }
};

#endif