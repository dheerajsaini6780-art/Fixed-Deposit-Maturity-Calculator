#include "Deposit.hpp"

#include "Exceptions.hpp"

#include <cmath>
#include <utility>

Deposit::Deposit(std::string customerName, std::string accountNumber, double principal,
                 double annualRate, int tenureMonths)
    : customerName_(std::move(customerName)), accountNumber_(std::move(accountNumber)),
      principal_(principal), annualRate_(annualRate), tenureMonths_(tenureMonths) {
    if (customerName_.empty()) throw ValidationError("Customer name cannot be empty.");
    if (accountNumber_.empty()) throw ValidationError("Account number cannot be empty.");
    if (!std::isfinite(principal_) || principal_ <= 0.0)
        throw ValidationError("Deposit amount must be a positive finite number.");
    if (!std::isfinite(annualRate_) || annualRate_ < 0.0 || annualRate_ > 1.0)
        throw ValidationError("Annual interest rate must be between 0% and 100%.");
    if (tenureMonths_ <= 0)
        throw ValidationError("Duration must be at least one month.");
}

double Deposit::compoundAmount(double rate, int months) const {
    return principal_ * std::pow(1.0 + rate / 4.0, static_cast<double>(months) / 3.0);
}

void Deposit::validateEarlyClosurePeriod(int monthsHeld) const {
    if (monthsHeld <= 0 || monthsHeld >= tenureMonths_)
        throw ValidationError("Early closure must be after month 0 and before maturity.");
}

const std::string& Deposit::customerName() const noexcept { return customerName_; }
const std::string& Deposit::accountNumber() const noexcept { return accountNumber_; }
double Deposit::principal() const noexcept { return principal_; }
double Deposit::annualRate() const noexcept { return annualRate_; }
int Deposit::tenureMonths() const noexcept { return tenureMonths_; }
