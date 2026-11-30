#pragma once

#include <cstdint>
#include <random>
#include <string>

struct Tick {
    std::uint64_t seq;
    std::string symbol;
    double price;
    int quantity;
};

class PriceSimulator {
public:
    PriceSimulator(std::string symbol, double startPrice, double volatility, unsigned seed);
    Tick next();

private:
    std::string symbol_;
    double price_;
    double volatility_;
    std::uint64_t seq_{0};
    std::mt19937 rng_;
    std::normal_distribution<double> noise_{0.0, 1.0};
    std::uniform_int_distribution<int> qty_{1, 500};
};
