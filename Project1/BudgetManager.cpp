#include "BudgetManager.h"
#include "Income.h"
#include "Expense.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <stdexcept>

BudgetManager::BudgetManager() : count(0), capacity(10) {
	ledger = new Transaction* [capacity]; // Allocate memory for the ledger
	if (ledger == nullptr) {
		throw runtime_error("Error: Failed to allocate memory for ledger.");
	}
}

void BudgetManager::resize() {
	if (ledger == nullptr) {
		throw runtime_error("Error: Ledger is not initialized.");
	}
	capacity *= 2; // Double the capacity
	Transaction** newLedger = new Transaction* [capacity]; // Allocate new memory for the resized ledger
	if (newLedger == nullptr) {
		throw runtime_error("Error: Failed to allocate memory for resized ledger.");
	}
	for(int i = 0; i < count; i++)
		newLedger[i] = ledger[i]; // Copy existing transactions to the new ledger
	delete[] ledger; // Free the old ledger memory
	ledger = newLedger; // Point to the new ledger
	cout << "Ledger resized to capacity: " << capacity << endl; // Debug message for resizing
}

bool isValidDate(const string& date) {
	if (date.length() != 10 || date[4] != '-' || date[7] != '-')
		return false; // Check for correct format YYYY-MM-DD
	string yearStr = date.substr(0, 4); // Extract the year part of the date
	string monthStr = date.substr(5, 2); // Extract the month part of the date
	string dayStr = date.substr(8, 2); // Extract the day part of the date
	try {
		int year = stoi(yearStr);
		int month = stoi(monthStr);
		int day = stoi(dayStr);
		if (year < 1900 || year > 2026)
			return false; // Validate year range
		if (month < 1 || month > 12)
			return false; // Validate month range
		if (day < 1 || day > 31)
			return false; // Validate day range (basic check)
	}
	catch (const exception&) {
		return false; // Handle conversion errors
	}
	return true; // Date is valid
}

void BudgetManager::addIncome(string date, string description, double amount, string source) {
	if (!isValidDate(date)) {
		throw invalid_argument("Invalid date format. Please use YYYY-MM-DD."); // Inform the user about invalid date format
	}

	if (amount < 0) {
		throw invalid_argument("Amount cannot be negative for income."); // Inform the user about negative amount for income
	}

	if (count >= capacity) // Check if resizing is needed before adding a new transaction
		resize();

	ledger[count++] = new Income(date, description, amount, source); // Add the new income transaction
}


void BudgetManager::addExpense(string date, string description, double amount, string category) {
	if (!isValidDate(date)) {
		throw invalid_argument("Invalid date format. Please use YYYY-MM-DD."); // Inform the user about invalid date format
	}

	if (amount < 0) {
		throw invalid_argument("Amount cannot be negative for expense."); // Inform the user about negative amount for expense
	}

	if (count >= capacity) // Check if resizing is needed before adding a new transaction
		resize();

	ledger[count++] = new Expense(date, description, amount, category); // Add the new expense transaction
}

void BudgetManager::showAll() const {
	if (count == 0) {
		cout << "No transactions to display." << endl; // Inform the user if there are no transactions
		return;
	}
	
	cout << "\n--- Financial Report ---" << endl; // Header for the financial report
	double totalBalance = 0.0; // Variable to keep track of the total balance
	for (int i = 0; i < count; i++) {
		ledger[i]->display(); // Display each transaction
		totalBalance += ledger[i]->setSignedAmount(); // Update the total balance based on the transaction amount
	}
	cout << "------------------------" << endl; // Footer for the financial report
	cout << "Total Balance: " << totalBalance << endl; // Display the total balance
}


void BudgetManager::saveToFile(const string& filename) const {
	ofstream outFile(filename); // Open the file for writing
	if (!outFile)
		throw runtime_error("Error: Could not open file for writing."); // Handle file opening errors

	for(int i = 0; i < count; i++){
		if (dynamic_cast<Income*>(ledger[i])) {
			outFile << "I, " << ledger[i]->getDate() << ","
				    << ledger[i]->getDescription() << ","
					<< ledger[i]->getAmount() << ","
					<< ledger[i]->getSpecificField() << endl; // Save income transactions with an "I" prefix
		}

		else {
			outFile << "E, " << ledger[i]->getDate() << ","
				<< ledger[i]->getDescription() << ","
				<< ledger[i]->getAmount() << ","
				<< ledger[i]->getSpecificField() << endl; // Save expense transactions with an "E" prefix

		}
	}
	outFile.close(); // Close the file after writing
	cout << "System: Data saved successfully to " << filename << endl; // Debug message for successful save
}

void BudgetManager::loadFromFile(const string& filename) {
	ifstream inFile(filename);

	if (!inFile){
		cout << "System: No existing data file found. Starting with an empty ledger." << endl; // Inform the user if no file is found
		return;
	}

	string line;
		while (getline(inFile, line)) {
			if (line.empty())
				continue; // Skip empty lines

			stringstream ss(line);
			string type, date, desc, amtStr, specific;
			getline(ss, type, ',');
			getline(ss, date, ',');
			getline(ss, desc, ',');
			getline(ss, amtStr, ',');
			getline(ss, specific, ',');

			double amount = stod(amtStr); // Convert the amount string to a double

			if (type == "I")
				addIncome(date, desc, amount, specific); // Add income transaction if the type is "I"
			else if(type == "E")
				addExpense(date, desc, amount, specific); // Add expense transaction if the type is "E"
			else
			cout << "System: Unrecognized transaction type in file: " << type << endl; // Handle unrecognized transaction types
	}

	inFile.close(); // Close the file after reading
	cout << "System: Data loaded successfully. Total items: " << count << endl; // Debug message for successful load
}

BudgetManager::~BudgetManager() {
	for (int i = 0; i < count; i++)
		delete ledger[i]; // Clean up each transaction in the ledger

	delete[] ledger; // Free the ledger memory

	cout << "BudgetManager destroyed, all transactions cleaned up." << endl; // Debug message for destructor
}