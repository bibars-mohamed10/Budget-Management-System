#include "Expense.h"

Expense::Expense(string d, string desc, double amt, string cat) : Transaction(d, desc, amt), category(cat) {}

void Expense::display() const {
	cout << "[EXPENSE] " << date << " | " << description << " | Category: " << category << " | Amount: -" << amount << " HUF" << endl;
}