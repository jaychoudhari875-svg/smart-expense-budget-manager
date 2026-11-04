# Smart Expense & Budget Manager

A C++ console app for planning a monthly budget, tracking spending, and getting warnings before you overspend. My first C++ project.

## Features
- Set a monthly budget and plan expenses in three categories:
  - **Fixed**: rent, fees (planned amount only)
  - **Essential**: food, travel (planned amount + maximum limit)
  - **Non-Essential**: shopping, movies (planned amount + maximum limit)
- Add, edit and delete transactions
- Edit and delete expenses; planned expenses can never exceed the budget
- Spending status for each expense: Normal, 90% Warning, Fully Used, Planned Exceeded, Maximum Limit Reached
- Sort expenses by name or planned amount
- Final report: planned vs actual for every expense, plus most and least spent
- Data is saved to `budget_data.txt` and can be loaded the next time you run it
- Invalid input (letters, negative amounts, wrong menu numbers) is rejected instead of crashing

## How to run
```bash
cd tests
clang++ -std=c++17 test4.cpp -o test4
./test4
```

## Project structure
| File | What it does |
|---|---|
| `include/Transaction.h` | One payment: amount, date, comment |
| `include/Expense.h` | An expense with its transactions, limits and warnings |
| `include/Budget.h` | The whole budget: expenses, summary, sorting, report, save/load |
| `include/Input.h` | Safe input functions (`readNumber`, `readInt`, `readText`) |
| `tests/test4.cpp` | The main program with the menus |

## What I learned
- Classes, constructors and `const` member functions
- Throwing and catching exceptions for invalid data
- Handling bad `cin` input
- `vector`, `sort` with compare functions
- Reading and writing files with `ifstream` / `ofstream`