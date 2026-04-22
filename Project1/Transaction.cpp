#include "Transaction.h"

Transaction::Transaction(string d, string desc, double amt) : date(d), description(desc), amount(amt) {}

Transaction::~Transaction() {
	cout << "Cleaning up transaction: " << description << endl; 
}