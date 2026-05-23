#include "Expense.h"

Expense::Expense(string d, string desc, double amt, string cat) : Transaction(d, desc, amt), category(cat) {}
double Expense::setSignedAmount() const {
	return -amount; // Return the negative amount for expenses
}

void Expense::display() const {
	cout << "[EXPENSE] " << date << " | " << description << " | Category: " << category << " | Amount: -" << amount << " HUF" << endl;
}