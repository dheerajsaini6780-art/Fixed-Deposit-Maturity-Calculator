#pragma once

#include "Deposit.hpp"

class TaxSaverFD final : public Deposit {
public:
    TaxSaverFD(std::string customerName, std::string accountNumber, double principal,
               int tenureMonths = 60, double annualRate = 0.071);
    double maturityAmount() const override;
    double prematurePayout(int monthsHeld) const override;
    std::string depositType() const override;
};
