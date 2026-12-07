#include "TaxSaverFD.hpp"

#include "Exceptions.hpp"

#include <stdexcept>
#include <utility>

TaxSaverFD::TaxSaverFD(std::string customerName, std::string accountNumber, double principal,
                       int tenureMonths, double annualRate)
    : Deposit(std::move(customerName), std::move(accountNumber), principal, annualRate, tenureMonths) {
    if (tenureMonths < 60)
        throw ValidationError("Tax-Saver FD requires a minimum five-year (60-month) tenure.");
}

double TaxSaverFD::maturityAmount() const { return compoundAmount(annualRate(), tenureMonths()); }

double TaxSaverFD::prematurePayout(int monthsHeld) const {
    validateEarlyClosurePeriod(monthsHeld);
    throw LockInViolation("Tax-Saver FD cannot be closed before its five-year lock-in ends.");
}

std::string TaxSaverFD::depositType() const { return "Tax-Saver FD"; }
