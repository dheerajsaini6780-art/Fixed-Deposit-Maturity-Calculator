#include "Exceptions.hpp"
#include "Portfolio.hpp"
#include "RegularFD.hpp"
#include "SeniorFD.hpp"
#include "TaxSaverFD.hpp"

#include <cmath>
#include <array>
#include <iostream>
#include <limits>
#include <memory>
#include <string>

namespace {
int readInteger(const std::string& prompt, int minimum, int maximum) {
    while (true) {
        std::cout << prompt;
        int value = 0;
        if (std::cin >> value) {
            if (value >= minimum && value <= maximum) return value;
            std::cout << "Enter a whole number from " << minimum << " to " << maximum << ".\n";
        } else {
            if (std::cin.eof()) throw ValidationError("Input ended before all four deposits were entered.");
            std::cout << "Invalid number. Try again.\n";
            std::cin.clear();
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

double readAmount() {
    while (true) {
        std::cout << "Deposit amount (Rs.): ";
        double value = 0.0;
        if (std::cin >> value) {
            if (std::isfinite(value) && value > 0.0) return value;
            std::cout << "Amount must be a positive finite number.\n";
        } else {
            if (std::cin.eof()) throw ValidationError("Input ended before all four deposits were entered.");
            std::cout << "Invalid amount. Try again.\n";
            std::cin.clear();
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

std::string readLine(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string value;
        std::getline(std::cin, value);
        if (std::cin.eof() && value.empty()) throw ValidationError("Input ended before all four deposits were entered.");
        const std::size_t first = value.find_first_not_of(" \t\r\n");
        if (first != std::string::npos) {
            const std::size_t last = value.find_last_not_of(" \t\r\n");
            return value.substr(first, last - first + 1);
        }
        std::cout << "This field cannot be blank. Try again.\n";
    }
}

std::unique_ptr<Deposit> makeDeposit(int type, const std::string& customer,
                                     const std::string& account, double principal, int months) {
    switch (type) {
    case 1: return std::make_unique<RegularFD>(customer, account, principal, months);
    case 2: return std::make_unique<SeniorFD>(customer, account, principal, months);
    case 3: return std::make_unique<TaxSaverFD>(customer, account, principal, months);
    default: throw ValidationError("Choose deposit type 1, 2, or 3.");
    }
}
}

int main() {
    Portfolio portfolio;
    std::array<int, Portfolio::capacity> tenureMonths{};
    std::cout << "Fixed Deposit Maturity & Premature Closure Calculator\n"
              << "Example annual rates: Regular 6.80%, Senior Citizen 7.30%, Tax-Saver 7.10%\n";
    try {
        for (std::size_t i = 0; i < Portfolio::capacity; ++i) {
            std::cout << "\nDeposit " << i + 1 << " of " << Portfolio::capacity << '\n';
            const int type = readInteger("Type (1 Regular, 2 Senior Citizen, 3 Tax-Saver): ", 1, 3);
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            const std::string customer = readLine("Customer name: ");
            const std::string account = readLine("Account number: ");
            const double principal = readAmount();
            const int minimumMonths = type == 3 ? 60 : 1;
            const int months = readInteger("Duration in months: ", minimumMonths, 600);
            tenureMonths[i] = months;
            portfolio.add(makeDeposit(type, customer, account, principal, months));
        }

        portfolio.printMaturityStatement();
        std::cout << "\nOptional early-closure checks (enter 0 to skip):\n";
        for (std::size_t i = 0; i < Portfolio::capacity; ++i) {
            std::cout << "Deposit " << i + 1 << " - ";
            const int monthsHeld = readInteger("months held (0 to skip): ", 0, tenureMonths[i] - 1);
            if (monthsHeld != 0) portfolio.printPrematurePayout(i, monthsHeld);
        }
    } catch (const std::exception& error) {
        std::cerr << "Unable to complete the calculator: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
