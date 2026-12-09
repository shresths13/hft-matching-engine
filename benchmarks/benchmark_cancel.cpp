#include "order_book.hpp"
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

using namespace hft;
using Clock = std::chrono::steady_clock;

int main() {
    constexpr std::size_t N = 20000;

    OrderBook book;
    std::vector<OrderId> ids(N);
    std::iota(ids.begin(), ids.end(), OrderId{1});

    for (auto id : ids) {
        book.submit({
            id, Side::Buy, OrderType::Limit,
            10000 + static_cast<Price>(id % 100),
            100
        });
    }

    std::mt19937 rng(42);
    std::shuffle(ids.begin(), ids.end(), rng);

    std::vector<double> latencies;
    latencies.reserve(N);

    std::size_t cancelled = 0;
    const auto start = Clock::now();

    for (auto id : ids) {
        const auto t0 = Clock::now();
        bool success = book.cancel(id);
        const auto t1 = Clock::now();

        latencies.push_back(
            std::chrono::duration<double, std::nano>(
                t1 - t0
            ).count()
        );

        cancelled += success;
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
    std::cout << "=== Cancellation Benchmark ===\n";
    std::cout << "Initial resting orders: " << N << '\n';
    std::cout << "Cancelled: " << cancelled << '\n';
    std::cout << "Throughput: " << N / elapsed
              << " cancellations/sec\n";
    std::cout << "p50 latency: " << percentile(0.50)
              << " ns\n";
    std::cout << "p95 latency: " << percentile(0.95)
              << " ns\n";
    std::cout << "p99 latency: " << percentile(0.99)
              << " ns\n";

    return cancelled == N && book.bid_depth().empty()
        ? 0 : 1;
}
