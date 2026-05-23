#include "Income.h"

Income::Income(string d, string desc, double amt, string src) : Transaction(d, desc, amt), source(src) {} 
double Income::setSignedAmount() const {
	return amount; // Return the positive amount for income
}

void Income::display() const {
	cout << "[INCOME] " << date << " | " << description << " | Source: " << source << " | Amount: +" << amount << " HUF" << endl;
}