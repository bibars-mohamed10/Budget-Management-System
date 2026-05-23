#pragma once
#ifndef EXPENSE_H
#define EXPENSE_H

#include "Transaction.h"


class Expense : public Transaction // Inherit from Transaction class
{
private:
	string category; // Category of the expense

public:
	Expense(string d, string desc, double amt, string cat);
	void display() const override;
	double setSignedAmount() const override; // Override to return the negative amount for expenses
	string getSpecificField() const override { return category; }

};


#endif // !1