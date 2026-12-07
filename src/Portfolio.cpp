#include "Portfolio.hpp"

#include "Exceptions.hpp"

#include <iomanip>
#include <iostream>
#include <stdexcept>

void Portfolio::add(std::unique_ptr<Deposit> deposit) {
    if (!deposit) throw ValidationError("Cannot add an empty deposit to the portfolio.");
    if (size_ == capacity) throw std::length_error("The portfolio can contain exactly four deposits.");
    deposits_[size_++] = std::move(deposit);
}

void Portfolio::printMaturityStatement() const {
    std::cout << "\n================ FIXED DEPOSIT MATURITY STATEMENT ================\n"
              << std::left << std::setw(20) << "Deposit type" << std::setw(15) << "Account"
              << std::setw(20) << "Customer" << std::right << std::setw(15) << "Principal"
              << std::setw(11) << "Rate" << std::setw(12) << "Tenure"
              << std::setw(16) << "Interest" << std::setw(18) << "Maturity value" << '\n'
              << std::string(127, '-') << '\n';

    double totalPrincipal = 0.0;
    double totalInterest = 0.0;
    double totalMaturity = 0.0;
    for (std::size_t i = 0; i < size_; ++i) {
        const Deposit* deposit = deposits_[i].get();
        const double maturity = deposit->maturityAmount();
        const double interest = maturity - deposit->principal();
        totalPrincipal += deposit->principal();
        totalInterest += interest;
        totalMaturity += maturity;
        std::cout << std::left << std::setw(20) << deposit->depositType()
                  << std::setw(15) << deposit->accountNumber()
                  << std::setw(20) << deposit->customerName()
                  << std::right << std::fixed << std::setprecision(2)
                  << std::setw(15) << deposit->principal()
                  << std::setw(10) << deposit->annualRate() * 100.0 << '%'
                  << std::setw(9) << deposit->tenureMonths() << " mo"
                  << std::setw(16) << interest << std::setw(18) << maturity << '\n';
    }
    std::cout << std::string(127, '-') << '\n'
              << std::left << std::setw(55) << "PORTFOLIO TOTAL"
              << std::right << std::setw(23) << "" << std::setw(15) << totalPrincipal
              << std::setw(16) << totalInterest << std::setw(18) << totalMaturity << '\n'
              << std::string(127, '=') << '\n';
}

void Portfolio::printPrematurePayout(std::size_t index, int monthsHeld) const {
    if (index >= size_) throw std::out_of_range("Deposit index is outside the portfolio.");
    const Deposit* deposit = deposits_[index].get();
    try {
        const double payout = deposit->prematurePayout(monthsHeld);
        std::cout << deposit->accountNumber() << " after " << monthsHeld
                  << " months: premature payout Rs. " << std::fixed << std::setprecision(2)
                  << payout << '\n';
    } catch (const std::exception& error) {
        std::cout << deposit->accountNumber() << " after " << monthsHeld
                  << " months: closure rejected - " << error.what() << '\n';
    }
}

std::size_t Portfolio::size() const noexcept { return size_; }
