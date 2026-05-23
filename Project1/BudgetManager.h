#pragma once
#ifndef BUDGETMANAGER_H
#define BUDGETMANAGER_H
#include "Transaction.h"
#include <string>

class BudgetManager
{
private:
	Transaction** ledger; // Pointer to an array of pointers to Transaction objects
	int count; // Count of transactions and capacity of the ledger
	int capacity; // Capacity of the ledger

	void resize(); // Private method to resize the ledger when capacity is reached
public:
	BudgetManager(); // Private constructor to prevent instantiation
	~BudgetManager(); // Destructor to clean up resources

	void addIncome(string date, string description, double amount, string source); // Method to add an income transaction
	void addExpense(string date, string description, double amount, string category); // Method to add an expense transaction
	void showAll() const; // Method to display all transactions

	void saveToFile(const string& filename) const; // Method to save transactions to a file
	void loadFromFile(const string& filename); // Method to load transactions from a file
};

#endif