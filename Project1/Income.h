#pragma once
#ifndef INCOME_H
#define INCOME_H
	
#include "Transaction.h"

class Income : public Transaction // Inherit from Transaction class
{
private:
	string source; // Source of the income

public:
	Income(string d, string desc, double amt, string src); // Constructor to initialize income details

	void display() const override; // Override the display function to show income details
	double setSignedAmount() const override; // Override to return the positive amount for income
	string getSpecificField() const override { return source; } // Override to return the source of the income for display
};

#endif