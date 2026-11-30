#include "PriceSimulator.h"
#include <cmath>
#include <utility>

PriceSimulator::PriceSimulator(std::string symbol, double startPrice, double volatility, unsigned seed)
    : symbol_(std::move(symbol)),
      price_(startPrice),
      volatility_(volatility),
      rng_(seed) {}

Tick PriceSimulator::next() {
    price_ *= std::exp(volatility_ * noise_(rng_));
    price_ = std::round(price_ * 100.0) / 100.0;
    if (price_ < 0.01) {
        price_ = 0.01;
    }
    return Tick{++seq_, symbol_, price_, qty_(rng_)};
}
