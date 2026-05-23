#include "BudgetManager.h"
#include "Expense.h"
#include "Income.h"
#include <vector>
#include <iostream>

using namespace std;
int main()
{
	BudgetManager manager; // Create an instance of the BudgetManager class
	string filename = "budget_data.txt";
	
	manager.loadFromFile(filename); // Load existing transactions from the file

	int choice = 0;
	while (choice != 4){
		cout << "\n==== Budget Manager ====\n"
			 << "1. Add Income\n"
			 << "2. Add Expense\n"
			 << "3. Show All Transactions\n"
			 << "4. Save and Exit\n"
			 << "Enter your choice (1-4): ";

		try {
			if (!(cin >> choice)) {
				cin.clear(); // Clear the error state
				cin.ignore(10000, '\n'); // Ignore invalid input
				throw invalid_argument("Invalid input. Please enter a number between 1 and 4."); // Handle non-integer input
			}

			if (choice == 1) {
				string date, desc, source;
				double amount;
				cout << "Enter Date (YYYY-MM-DD): "; cin >> date;
				cout << "Enter Description: "; cin.ignore(); getline(cin, desc);
				cout << "Enter Amount (HUF): "; cin >> amount;
				cout << "Enter Income Source: "; cin.ignore(); getline(cin, source);

				manager.addIncome(date, desc, amount, source); // Add a new income transaction
			}
			
			else if (choice == 2) {
				string date, desc, category;
				double amount;
				cout << "Enter Date (YYYY-MM-DD): "; cin >> date;
				cout << "Enter Description: "; cin.ignore(); getline(cin, desc);
				cout << "Enter Amount (HUF): "; cin >> amount;
				cout << "Enter Expense Category: "; cin.ignore(); getline(cin, category);

				manager.addExpense(date, desc, amount, category); // Add a new income transaction
			}
			else if (choice == 3) {
				manager.showAll();
			}
			else if (choice == 4) {
				// Choice 4 handled by loop statement
			}
			else{
				cout << "Unknown selection option. Try again." << endl;
			}
		}
		catch (const exception& e) {
			cerr << "\n>>> Exception Caught: " << e.what() << " <<<\n" << endl;
		}
	}
	
	try {
		manager.saveToFile(filename);
	}
	catch (const exception& e) {
		cerr << "Failed to auto-save file data on exit: " << e.what() << endl;
	}
	return 0;
}