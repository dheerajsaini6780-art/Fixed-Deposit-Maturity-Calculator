# Project Requirements

## 1. Project purpose

Build a C++17 console application that estimates maturity values and early-closure payouts for a portfolio of four fixed deposits. The application supports Regular, Senior Citizen, and Tax-Saver deposits.

## 2. Functional requirements

### 2.1 Deposit entry

- Collect exactly four deposits during the program run.
- For each deposit, collect the customer name, account number, deposit type, principal amount, and term in months.
- Let the user select Regular FD, Senior Citizen FD, or Tax-Saver FD.
- Require a positive term. The supported input range is 1 to 600 months; Tax-Saver terms must be at least 60 months.

### 2.2 Validation and errors

- Reject blank customer names and account numbers.
- Reject principal amounts that are non-positive or not finite.
- Reject malformed or out-of-range menu, amount, and duration input with a clear message and allow the user to retry.
- Validate annual interest and penalty rates to ensure they are finite and between 0% and 100%.
- Reject early-closure periods that are zero or greater than or equal to the full deposit term.
- Report Tax-Saver lock-in violations with a dedicated exception and a readable message.

### 2.3 Maturity calculations

- Calculate maturity with quarterly compounding and fractional quarters for month-based terms:

  `Maturity amount = principal * (1 + annual rate / 4)^(tenure in months / 3)`

- Use these example annual rates:
  - Regular FD: 6.80%.
  - Senior Citizen FD: 7.30%.
  - Tax-Saver FD: 7.10%.

### 2.4 Early-closure calculations

- For a Regular FD, reduce the annual rate by 1.00 percentage point and calculate the amount for the months held.
- For a Senior Citizen FD, reduce the annual rate by 0.50 percentage point and calculate the amount for the months held.
- Do not allow early closure of a Tax-Saver FD before its five-year lock-in ends. The program must explain why the request is rejected.
- Allow the user to skip an early-closure check by entering `0` at the prompt.

### 2.5 Results

- Print each deposit's type, account number, customer name, principal, annual rate, term, interest earned, and maturity value.
- Print portfolio totals for principal, interest, and maturity value.
- For each requested early-closure check, print the payout estimate or the reason it is unavailable.
- Format monetary output to two decimal places.

## 3. Object-oriented design requirements

- Define `Deposit` as an abstract base class containing shared customer, account, principal, interest-rate, and term data.
- Give `Deposit` a virtual destructor and virtual operations for maturity amount, early-closure payout, and deposit type.
- Implement `RegularFD`, `SeniorFD`, and `TaxSaverFD` as derived classes that override the virtual operations with their own rules.
- Define `Portfolio` to own and process up to four deposits through `std::unique_ptr<Deposit>`.
- Define validation and lock-in exception types in `Exceptions.hpp`.
- Use polymorphism so the portfolio can process each deposit through the shared `Deposit` interface.

## 4. Program flow

1. Display the calculator title and example rates.
2. Prompt for and validate the details of four deposits.
3. Create the matching deposit object and add it to the portfolio.
4. Print the maturity statement and portfolio totals.
5. Offer an early-closure check for each deposit, with `0` available to skip.
6. Catch and display unrecoverable input or processing errors.

## 5. Build environment

- The project must compile as C++17.
- A compatible compiler, such as MinGW-w64 `g++`, must be available in `PATH`.
- The project uses the C++ standard library and has no third-party library requirement.
- Build and run commands are documented in `README.md`.

## 6. Calculation assumptions and limits

- Rates and penalties are example values for learning and are not bank offers.
- Interest is compounded quarterly. Month-based terms use fractional quarters.
- Tax deductions, bank-specific rounding, calendar day-count rules, and bank-specific compounding variations are outside the project's scope.
- Results are estimates and must not be presented as official bank quotations.
