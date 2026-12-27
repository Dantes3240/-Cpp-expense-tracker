# C++ Expense Tracker (CLI)

A lightweight command-line expense tracker in C++17 with CSV persistence and defensive input parsing.

## Features
- Add expenses with date, category, amount, and note
- Persist records automatically to `expenses.csv`
- Print a formatted table and running total
- Guard against invalid numeric input and malformed CSV rows

## Build & Run
```bash
g++ -std=c++17 -Wall -Wextra -O2 main.cpp -o expense_tracker
./expense_tracker
  ``` 
