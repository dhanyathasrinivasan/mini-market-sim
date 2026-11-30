#include <cstdlib>
#include <iomanip>
#include <iostream>
#include "MovingAverage.h"
#include "PriceSimulator.h"

int main(int argc, char* argv[]) {
    int ticks = 20;
    if (argc > 1) {
        ticks = std::atoi(argv[1]);
        if (ticks <= 0) {
            std::cerr << "Usage: simulator [tick_count]\n";
            return 1;
        }
    }

    PriceSimulator sim("GBPJPY", 208.65, 0.002, 42);
    MovingAverage sma(5);

    std::cout << "========================================\n";
    std::cout << "   MINI MARKET SIMULATOR (GBPJPY)       \n";
    std::cout << "========================================\n";
    std::cout << std::fixed << std::setprecision(3);

    for (int i = 0; i < ticks; ++i) {
        Tick t = sim.next();
        double avg = sma.add(t.price);
        std::cout << "#" << t.seq << " " << t.symbol
                  << " price=" << t.price
                  << " qty=" << t.quantity
                  << " sma5=" << avg << (sma.ready() ? "" : " (warming up)")
                  << "\n";
    }
    std::cout << "========================================\n";
    std::cout << "End of the code";
    return 0;
}
// Testing Git Hook
// Live GitHub Webhook Push
