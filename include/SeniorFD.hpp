#pragma once

#include "Deposit.hpp"

class SeniorFD final : public Deposit {
public:
    SeniorFD(std::string customerName, std::string accountNumber, double principal,
             int tenureMonths, double annualRate = 0.073, double penaltyRate = 0.005);
    double maturityAmount() const override;
    double prematurePayout(int monthsHeld) const override;
    std::string depositType() const override;

private:
    double penaltyRate_;
};
