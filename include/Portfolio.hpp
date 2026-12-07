#pragma once

#include "Deposit.hpp"

#include <array>
#include <cstddef>
#include <memory>

class Portfolio {
public:
    static constexpr std::size_t capacity = 4;

    void add(std::unique_ptr<Deposit> deposit);
    void printMaturityStatement() const;
    void printPrematurePayout(std::size_t index, int monthsHeld) const;
    std::size_t size() const noexcept;

private:
    std::array<std::unique_ptr<Deposit>, capacity> deposits_{};
    std::size_t size_ = 0;
};
