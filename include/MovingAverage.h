#pragma once

#include <cstddef>
#include <deque>
#include <stdexcept>

class MovingAverage {
public:
    explicit MovingAverage(std::size_t window) : window_(window) {
        if (window == 0) {
            throw std::invalid_argument("window must be > 0");
        }
    }

    double add(double value) {
        values_.push_back(value);
        sum_ += value;
        if (values_.size() > window_) {
            sum_ -= values_.front();
            values_.pop_front();
        }
        return value_();
    }

    bool ready() const { return values_.size() == window_; }
    double value() const { return value_(); }

private:
    double value_() const {
        return values_.empty() ? 0.0 : sum_ / static_cast<double>(values_.size());
    }

    std::size_t window_;
    std::deque<double> values_;
    double sum_{0.0};
};
