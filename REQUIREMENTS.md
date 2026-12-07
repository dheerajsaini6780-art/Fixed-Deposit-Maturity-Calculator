# Fixed Deposit Maturity & Premature Closure Calculator

## Purpose

Create a C++17 console application that calculates maturity values and premature-closure payouts for Regular, Senior Citizen, and Tax-Saver fixed deposits. The portfolio processes four deposits through the shared `Deposit` interface.

## Functional requirements

1. Collect exactly four deposits from the user.
2. Collect the customer name, account number, principal, tenure in months, and deposit type for each deposit.
3. Calculate maturity using quarterly compounding: `P * (1 + annualRate / 4)^(tenureMonths / 3)`.
4. Use example annual rates of 6.80% for Regular FD, 7.30% for Senior Citizen FD, and 7.10% for Tax-Saver FD.
5. Apply a 1.00 percentage-point rate reduction to Regular FD early closures and a 0.50 percentage-point reduction to Senior Citizen FD early closures.
6. Enforce a minimum 60-month Tax-Saver tenure and throw `LockInViolation` if early closure is requested.
7. Reject blank names/accounts, non-positive or non-finite principal, invalid rates, invalid durations, and malformed menu or numeric input with clear messages.
8. Print each deposit's principal, rate, tenure, interest earned, and maturity amount, plus portfolio totals.
9. Allow optional early-closure estimates and report the payout or exception reason.

## Object-oriented requirements

- `Deposit` is an abstract base class with a virtual destructor and virtual `maturityAmount()`, `prematurePayout()`, and `depositType()` functions.
- `RegularFD`, `SeniorFD`, and `TaxSaverFD` override the virtual functions with deposit-specific rules.
- `Portfolio` owns and processes four deposits through base-class pointers using `std::unique_ptr<Deposit>`.
- `Exceptions.hpp` defines validation and Tax-Saver lock-in exceptions.

## Calculation assumptions and scope

- Interest is compounded quarterly using fractional quarters for month-based tenures.
- Rates and penalties are illustrative values, not bank offers.
- Tax deductions, bank-specific rounding, calendar day-count rules, and compounding variations are outside this project's scope.

## Build and run

From the project root in a VS Code PowerShell terminal:

```powershell
New-Item -ItemType Directory -Force build | Out-Null
g++ -std=c++17 -Wall -Wextra -Wpedantic -I include src/Deposit.cpp src/RegularFD.cpp src/SeniorFD.cpp src/TaxSaverFD.cpp src/Portfolio.cpp src/main.cpp -o build/fd_calculator.exe
if ($LASTEXITCODE -eq 0) { .\build\fd_calculator.exe }
```
