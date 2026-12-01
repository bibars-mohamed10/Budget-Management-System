# Budget Management System

A lightweight C++20 command-line app for recording income and expenses,
reviewing your balance, and keeping transactions between runs.

## Features

- Record income with a source and expenses with a category
- Review every transaction and your current net balance in HUF
- Validate dates and amounts before adding transactions
- Automatically load saved transactions at startup and save on exit
- Preserve commas and quotation marks in transaction descriptions
- Read existing save files created by earlier versions

## Requirements

- A C++20 compiler
- Or Visual Studio with the C++ desktop development workload and the v145 toolset

## Build and run

Clone the repository and move into its directory:

```bash
git clone https://github.com/bibars-mohamed10/Budget-Management-System.git
cd Budget-Management-System
```

### Visual Studio

1. Open `Budget Management System.slnx`.
2. Select the `x64` platform and `Debug` configuration.
3. Build and run the `Project1` application.

### GCC or MinGW

From the repository root, compile the application:

```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic \
  Project1/main.cpp \
  Project1/BudgetManager.cpp \
  Project1/Transaction.cpp \
  Project1/Income.cpp \
  Project1/Expense.cpp \
  -o budget-manager
```

Run it from the same directory:

```bash
./budget-manager
```

On Windows PowerShell, run `.\budget-manager.exe` instead.

## Using the application

Choose an option from the menu:

| Option | Action |
| --- | --- |
| 1 | Add income |
| 2 | Add an expense |
| 3 | Show the financial report and net balance |
| 4 | Save and exit |

Enter dates as `YYYY-MM-DD` and amounts as non-negative numbers. The program
reports totals in HUF.

## Saved data

Transactions are loaded from and saved to `budget_data.txt` in the program's
current working directory. The file is local financial data and is ignored by
Git; keep a separate backup if you need one.

## Project structure

```text
Project1/
├── main.cpp             # Command-line menu and input
├── BudgetManager.h/.cpp # Ledger, validation, reporting, and persistence
├── Transaction.h/.cpp   # Shared transaction interface
├── Income.h/.cpp        # Income transaction
├── Expense.h/.cpp       # Expense transaction
└── Project1.vcxproj     # Visual Studio C++ project
```

## License

No license file is included yet.
