#include "Expense.h"
#include "Income.h"
#include <vector>

int main()
{
	Transaction *t1 = new Income("2026-03-27", "Monthly Salary", 500000, "Company X");
	Transaction *t2 = new Expense("2026-03-28", "Lidl Grocery", 12000, "Food");

	t1->display();
	t2->display();


	return 0;
}