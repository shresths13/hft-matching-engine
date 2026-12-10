#include "order_book.hpp"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <stdexcept>

using namespace hft;

int main(int argc, char* argv[]) {
    int steps = 10000;
    unsigned int seed = 42;
    std::string output = "simulation_results.csv";

    try {
        if (argc > 4) {
            throw std::invalid_argument("Too many arguments");
        }

        if (argc > 1) {
            std::size_t pos;
            std::string arg = argv[1];
            steps = std::stoi(arg, &pos);
            if (pos != arg.size() || steps < 1 || steps > 1000000)
                throw std::invalid_argument("Invalid step count");
        }

        if (argc > 2) {
            std::size_t pos;
            std::string arg = argv[2];
            auto value = std::stoll(arg, &pos);
            if (pos != arg.size() || value < 0 || value > 4294967295LL)
                throw std::invalid_argument("Invalid seed");
            seed = static_cast<unsigned int>(value);
        }

        if (argc > 3) output = argv[3];

    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n'
                  << "Usage: market_simulator [steps] [seed] [output.csv]\n";
        return 1;
    }

    OrderBook book;
    std::mt19937 rng(seed);

    std::uniform_int_distribution<int> agent_dist(0, 2);
    std::uniform_int_distribution<int> qty_dist(1, 100);
    std::uniform_int_distribution<int> offset_dist(1, 10);
    std::bernoulli_distribution buy_dist(0.5);

    std::ofstream csv(output);

    if (!csv) {
        std::cerr << "Unable to open output file\n";
        return 1;
    }

    csv << "step,agent,best_bid,best_ask,spread,"
           "last_price,trade_count,volume\n";

    OrderId next_id = 1;
    Price last_price = 10000;
    Price previous_price = last_price;

    long long total_trades = 0;
    long long total_volume = 0;

    for (int step = 0; step < steps; ++step) {
        int agent = agent_dist(rng);
        Quantity qty = qty_dist(rng);
        std::vector<Trade> trades;

        const char* agent_name;

        if (agent == 0) {
            agent_name = "market_maker";

            Price offset = offset_dist(rng);

            auto buys = book.submit({
                next_id++, Side::Buy, OrderType::Limit,
                last_price - offset, qty
            });

            auto sells = book.submit({
                next_id++, Side::Sell, OrderType::Limit,
                last_price + offset, qty
            });

            trades.insert(trades.end(), buys.begin(), buys.end());
            trades.insert(trades.end(), sells.begin(), sells.end());

        } else {
            Side side;

            if (agent == 1) {
                agent_name = "noise_trader";
                side = buy_dist(rng) ? Side::Buy : Side::Sell;
            } else {
                agent_name = "momentum_trader";
                side = last_price == previous_price
                    ? (buy_dist(rng) ? Side::Buy : Side::Sell)
                    : (last_price > previous_price
                        ? Side::Buy : Side::Sell);
            }

            trades = book.submit({
                next_id++, side, OrderType::Market, 0, qty
            });
        }

        long long volume = 0;

        for (const auto& trade : trades) {
            previous_price = last_price;
            last_price = trade.price;
            volume += trade.quantity;
        }

        total_trades += trades.size();
        total_volume += volume;

        csv << step << ',' << agent_name << ',';

        if (auto bid = book.best_bid()) csv << *bid;
        csv << ',';
        if (auto ask = book.best_ask()) csv << *ask;
        csv << ',';
        if (auto spread = book.spread()) csv << *spread;

        csv << ',' << last_price
            << ',' << trades.size()
            << ',' << volume << '\n';
    }

    csv.close();

    if (!csv) {
        std::cerr << "Failed to write simulation output\n";
        return 1;
    }

    std::cout << "Simulation completed\n"
              << "Steps: " << steps << '\n'
              << "Random seed: " << seed << '\n'
              << "Total trades: " << total_trades << '\n'
              << "Total volume: " << total_volume << '\n'
              << "Final price: " << last_price << '\n'
              << "Output: " << output << '\n';
}
