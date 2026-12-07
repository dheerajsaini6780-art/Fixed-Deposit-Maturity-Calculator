#include "RegularFD.hpp"

#include "Exceptions.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

RegularFD::RegularFD(std::string customerName, std::string accountNumber, double principal,
                     int tenureMonths, double annualRate, double penaltyRate)
    : Deposit(std::move(customerName), std::move(accountNumber), principal, annualRate, tenureMonths),
      penaltyRate_(penaltyRate) {
    if (!std::isfinite(penaltyRate_) || penaltyRate_ < 0.0 || penaltyRate_ > 1.0)
        throw ValidationError("Penalty rate must be between 0% and 100%.");
}

double RegularFD::maturityAmount() const { return compoundAmount(annualRate(), tenureMonths()); }

double RegularFD::prematurePayout(int monthsHeld) const {
    validateEarlyClosurePeriod(monthsHeld);
    return compoundAmount(std::max(0.0, annualRate() - penaltyRate_), monthsHeld);
}

std::string RegularFD::depositType() const { return "Regular FD"; }
