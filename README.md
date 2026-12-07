# Fixed Deposit Maturity & Premature Closure Calculator

A C++17 student console project that calculates maturity values and early-closure payouts for four Regular, Senior Citizen, and Tax-Saver deposits. It demonstrates inheritance, virtual functions, function overriding, and exception handling.

## Features

- Virtual `Deposit` base class and overridden rules in `RegularFD`, `SeniorFD`, and `TaxSaverFD`.
- Quarterly compounding with a statement of principal, interest, maturity amounts, and portfolio totals.
- Early-closure penalties for Regular and Senior Citizen FDs.
- Five-year Tax-Saver lock-in enforced with `LockInViolation`.
- Input validation for customer/account details, deposit type, amount, and duration.
- Portfolio ownership and processing through base-class pointers.

Example rates and penalties are for learning purposes, not bank offers. See [REQUIREMENTS.md](REQUIREMENTS.md) for calculation assumptions and rules.

## Build and run in the VS Code PowerShell terminal

Open this project folder in VS Code, choose **Terminal > New Terminal**, then run:

```powershell
New-Item -ItemType Directory -Force build | Out-Null
g++ -std=c++17 -Wall -Wextra -Wpedantic -I include src/Deposit.cpp src/RegularFD.cpp src/SeniorFD.cpp src/TaxSaverFD.cpp src/Portfolio.cpp src/main.cpp -o build/fd_calculator.exe
if ($LASTEXITCODE -eq 0) { .\build\fd_calculator.exe }
```

This requires a C++17 compiler such as MinGW-w64 `g++` available in `PATH`. Enter details for four deposits when prompted. Choose `1` for Regular, `2` for Senior Citizen, or `3` for Tax-Saver. Tax-Saver tenure must be at least 60 months. At the end, enter months held for an early-closure estimate or `0` to skip.

## Project structure

```text
FD-Calculator/
├── include/
│   ├── Deposit.hpp
│   ├── RegularFD.hpp
│   ├── SeniorFD.hpp
│   ├── TaxSaverFD.hpp
│   ├── Exceptions.hpp
│   └── Portfolio.hpp
├── src/
│   ├── Deposit.cpp
│   ├── RegularFD.cpp
│   ├── SeniorFD.cpp
│   ├── TaxSaverFD.cpp
│   ├── Portfolio.cpp
│   └── main.cpp
├── README.md
├── .gitignore
└── REQUIREMENTS.md
```
