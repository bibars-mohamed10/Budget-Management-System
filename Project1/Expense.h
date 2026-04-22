#pragma once
#ifndef EXPENSE_H
#define EXPENSE_H

#include "Transaction.h"


class Expense : public Transaction // Inherit from Transaction class
{
private:
	string category;

public:
	Expense(string d, string desc, double amt, string cat);
	void display() const override; 

};


#endif // !1