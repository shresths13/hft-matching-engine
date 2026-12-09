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

## Cancellation Baseline

20,000 resting buy orders across 100 price levels.
Randomized cancellation sequence using seed 42.
Three independent Release-build trials.

| Trial | Cancellations/sec | p50 (ns) | p95 (ns) | p99 (ns) |
|---|---:|---:|---:|---:|
| 1 | 230482.90 | 2791 | 14334 | 22167 |
| 2 | 286261.93 | 2625 | 9666 | 11666 |
| 3 | 286811.34 | 2625 | 9667 | 11625 |
| Median | 286261.93 | 2625 | 9667 | 11666 |

All 60,000 cancellation attempts succeeded.

This synthetic benchmark excludes order insertion time
and uses a progressively shrinking order book.

### Reproduction

    ./build/release/cancel_benchmark
