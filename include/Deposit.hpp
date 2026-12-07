#pragma once

#include <string>

class Deposit {
public:
    Deposit(std::string customerName, std::string accountNumber, double principal,
            double annualRate, int tenureMonths);
    virtual ~Deposit() = default;

    virtual double maturityAmount() const = 0;
    virtual double prematurePayout(int monthsHeld) const = 0;
    virtual std::string depositType() const = 0;

    const std::string& customerName() const noexcept;
    const std::string& accountNumber() const noexcept;
    double principal() const noexcept;
    double annualRate() const noexcept;
    int tenureMonths() const noexcept;

protected:
    double compoundAmount(double rate, int months) const;
    void validateEarlyClosurePeriod(int monthsHeld) const;

private:
    std::string customerName_;
    std::string accountNumber_;
    double principal_;
    double annualRate_;
    int tenureMonths_;
};
