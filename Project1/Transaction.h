#ifndef TRANSACTION_H
#define TRANSACTION_H
using namespace std;

#include <string>
#include <iostream>

class Transaction {
protected:
	string date;
	string description;
	double amount;

public:
	Transaction(string d, string desc, double amt); // Constructor
	virtual ~Transaction(); // Virtual destructor

	virtual void display() const = 0; // Pure virtual function for displaying transaction details

	double getAmount() const { return amount; }
	string getDate() const { return date; }
};


#endif