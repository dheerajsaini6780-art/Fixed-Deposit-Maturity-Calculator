#pragma once

#include "Deposit.hpp"

class RegularFD final : public Deposit {
public:
    RegularFD(std::string customerName, std::string accountNumber, double principal,
              int tenureMonths, double annualRate = 0.068, double penaltyRate = 0.01);
    double maturityAmount() const override;
    double prematurePayout(int monthsHeld) const override;
    std::string depositType() const override;

private:
    double penaltyRate_;
};
