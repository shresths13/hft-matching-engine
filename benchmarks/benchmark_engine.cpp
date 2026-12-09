#include "order_book.hpp"
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace hft;
using Clock = std::chrono::steady_clock;

int main() {
    constexpr std::size_t N = 100000;

    OrderBook book;
    std::vector<double> latencies;
    latencies.reserve(N);

    std::size_t trade_count = 0;

    const auto start = Clock::now();

    for (std::size_t i = 0; i < N; ++i) {
        Order order{
            i + 1,
            i % 2 == 0 ? Side::Sell : Side::Buy,
            OrderType::Limit,
            10000,
            100
        };

        const auto t0 = Clock::now();
        auto trades = book.submit(order);
        const auto t1 = Clock::now();

        latencies.push_back(
            std::chrono::duration<double, std::nano>(
                t1 - t0
            ).count()
        );

        trade_count += trades.size();
    }

    const double elapsed =
        std::chrono::duration<double>(
            Clock::now() - start
        ).count();

    std::sort(latencies.begin(), latencies.end());

    auto percentile = [&](double p) {
        return latencies[
            static_cast<std::size_t>(p * (N - 1))
        ];
    };

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "=== Matching Engine Benchmark ===\n";
    std::cout << "Orders: " << N << '\n';
    std::cout << "Trades: " << trade_count << '\n';
    std::cout << "Elapsed: " << elapsed << " s\n";
    std::cout << "Throughput: " << N / elapsed
              << " orders/sec\n";
    std::cout << "p50 latency: " << percentile(0.50)
              << " ns\n";
    std::cout << "p95 latency: " << percentile(0.95)
              << " ns\n";
    std::cout << "p99 latency: " << percentile(0.99)
              << " ns\n";

    return trade_count == N / 2 ? 0 : 1;
}
