#include "Transaction.h"

#include <utility>

Transaction::Transaction(std::string transactionDate, std::string transactionDescription,
                         double transactionAmount)
    : date(std::move(transactionDate)),
      description(std::move(transactionDescription)),
      amount(transactionAmount) {}