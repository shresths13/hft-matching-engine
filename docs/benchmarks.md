# Matching Engine Performance

## Initial Baseline

Date: December 9, 2026

### Environment

- Architecture: Apple ARM64
- Compiler: Apple Clang 21.0.0
- Language: C++20
- Build configuration: Release
- Execution: Single-threaded

### Workload

100,000 alternating buy and sell limit orders
at an identical price and quantity.

| Metric | Result |
|---|---:|
| Orders submitted | 100,000 |
| Trades executed | 50,000 |
| Throughput | 5,907,052 orders/sec |
| p50 latency | 84 ns |
| p95 latency | 209 ns |
| p99 latency | 250 ns |
| Correctness test cases | 7/7 |

### Reproduction

    cmake -S . -B build/release -G Ninja -DCMAKE_BUILD_TYPE=Release
    cmake --build build/release
    ./build/release/engine_benchmark

### Limitations

- Single benchmark run.
- Synthetic workload with shallow market depth.
- No network, persistence, or exchange gateway overhead.
- Per-order timing includes measurement overhead.
- Results may vary across hardware and system load.

Future benchmarks will include deeper order books,
mixed workloads, cancellation latency, and repeated trials.
