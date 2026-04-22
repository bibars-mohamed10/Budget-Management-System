#include "Income.h"

Income::Income(string d, string desc, double amt, string src) : Transaction(d, desc, amt), source(src) {} 

void Income::display() const {
	cout << "[INCOME] " << date << " | " << description << " | Source: " << source << " | Amount: +" << amount << " HUF" << endl;
}