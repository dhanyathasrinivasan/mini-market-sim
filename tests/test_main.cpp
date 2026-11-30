#include <cmath>
#include <iostream>
#include <stdexcept>
#include "MovingAverage.h"
#include "PriceSimulator.h"

static int failures = 0;

#define CHECK(cond)                                                          \
    do {                                                                     \
        if (!(cond)) {                                                       \
            std::cerr << "FAILED: " #cond " (line " << __LINE__ << ")\n";    \
            ++failures;                                                      \
        }                                                                    \
    } while (0)

void testMovingAverage() {
    MovingAverage ma(3);
    CHECK(!ma.ready());
    ma.add(10.0);
    ma.add(20.0);
    CHECK(!ma.ready());
    double v = ma.add(30.0);
    CHECK(ma.ready());
    CHECK(std::fabs(v - 20.0) < 1e-9);
    v = ma.add(40.0);
    CHECK(std::fabs(v - 30.0) < 1e-9);
    std::cout << "[PASS] MovingAverage window calculation\n";
}

void testMovingAverageInvalidWindow() {
    bool thrown = false;
    try {
        MovingAverage ma(0);
    } catch (const std::invalid_argument&) {
        thrown = true;
    }
    CHECK(thrown);
    std::cout << "[PASS] MovingAverage zero-window exception\n";
}

void testSimulatorIsDeterministic() {
    PriceSimulator a("TEST", 100.0, 0.01, 7);
    PriceSimulator b("TEST", 100.0, 0.01, 7);
    for (int i = 0; i < 100; ++i) {
        Tick ta = a.next();
        Tick tb = b.next();
        CHECK(ta.price == tb.price);
        CHECK(ta.quantity == tb.quantity);
    }
    std::cout << "[PASS] PriceSimulator deterministic seed\n";
}

int main() {
    std::cout << "Running Mini Market Simulator Tests...\n";
    testMovingAverage();
    testMovingAverageInvalidWindow();
    testSimulatorIsDeterministic();

    if (failures == 0) {
        std::cout << "ALL 3 TEST SUITES PASSED (100%)\n";
        return 0;
    }
    std::cerr << failures << " check(s) failed\n";
    return 1;
}
