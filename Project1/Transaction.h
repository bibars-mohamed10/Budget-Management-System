#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>

class Transaction {
protected:
    std::string date;
    std::string description;
    double amount;

public:
    Transaction(std::string date, std::string description, double amount);
    virtual ~Transaction() = default;

    virtual void display() const = 0;
    virtual double setSignedAmount() const = 0;

    double getAmount() const { return amount; }
    const std::string& getDate() const { return date; }
    const std::string& getDescription() const { return description; }
    virtual const std::string& getSpecificField() const = 0;
};


#endif