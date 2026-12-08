# Fixed Deposit Maturity & Premature Closure Calculator

A C++17 console application that estimates the maturity value and early-closure payout of fixed deposits. The program accepts four deposits, applies rules for each deposit type, and prints an individual statement with portfolio totals.

## Features

- Supports Regular, Senior Citizen, and Tax-Saver fixed deposits.
- Calculates maturity using quarterly compound interest.
- Estimates early-closure payouts for Regular and Senior Citizen deposits using the example rate reductions.
- Enforces the Tax-Saver minimum term of 60 months and its early-closure lock-in.
- Checks customer and account details, amounts, terms, and numeric input.
- Prints each deposit's principal, interest rate, term, interest earned, and maturity value, followed by portfolio totals.
- Uses an abstract base class, derived classes, virtual functions, exceptions, and smart pointers.

## Deposit rules

| Deposit type | Example annual rate | Early-closure rule |
| --- | ---: | --- |
| Regular FD | 6.80% | Reduces the annual rate by 1.00 percentage point. |
| Senior Citizen FD | 7.30% | Reduces the annual rate by 0.50 percentage point. |
| Tax-Saver FD | 7.10% | Requires at least 60 months and cannot be closed before its lock-in ends. |

These rates and rules are illustrative and are not bank offers.

## Requirements

- A C++17 compiler, such as MinGW-w64 `g++`.
- The compiler must be available in the terminal's `PATH`.
- No third-party libraries are required; the application uses the C++ standard library.

## Build and run

Open this project folder in VS Code, choose **Terminal > New Terminal**, and run these commands in PowerShell from the project root:

```powershell
New-Item -ItemType Directory -Force build | Out-Null
g++ -std=c++17 -Wall -Wextra -Wpedantic -I include src/Deposit.cpp src/RegularFD.cpp src/SeniorFD.cpp src/TaxSaverFD.cpp src/Portfolio.cpp src/main.cpp -o build/fd_calculator.exe
if ($LASTEXITCODE -eq 0) { .\build\fd_calculator.exe }
```

When prompted, enter details for four deposits. Select `1` for Regular, `2` for Senior Citizen, or `3` for Tax-Saver. Enter the term in months; Tax-Saver terms must be at least 60 months. After the maturity statement, enter months held to request an early-closure estimate, or enter `0` to skip that deposit.

## Project structure

```text
include/
  Deposit.hpp       Shared deposit interface and data
  RegularFD.hpp     Regular deposit type
  SeniorFD.hpp      Senior Citizen deposit type
  TaxSaverFD.hpp    Tax-Saver deposit type
  Portfolio.hpp     Four-deposit portfolio interface
  Exceptions.hpp    Validation and lock-in exceptions
src/
  main.cpp          Console input and program flow
  Deposit.cpp       Shared validation and interest calculation
  RegularFD.cpp    Regular deposit rules
  SeniorFD.cpp     Senior Citizen deposit rules
  TaxSaverFD.cpp   Tax-Saver rules
  Portfolio.cpp    Portfolio storage and printed statements
README.md          Project overview and run instructions
REQUIREMENTS.md    Functional and technical requirements
```

## Calculation scope

Maturity is calculated with quarterly compounding, using fractional quarters for terms measured in months:

`Maturity amount = principal * (1 + annual rate / 4)^(tenure in months / 3)`

The calculator is an educational estimate. It does not include tax deductions, bank-specific rounding, calendar day-count rules, or other bank-specific compounding methods.
