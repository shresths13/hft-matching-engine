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

## Hash-Indexed Cancellation Optimization

Replaced linear order scanning with an unordered hash
index and stable linked-list iterators.

Cancellation now uses expected O(1) order lookup,
O(log L) price-level lookup, and O(1) list removal.

### Results

Median of three runs with 20,000 resting orders:

| Metric | Baseline | Optimized |
|---|---:|---:|
| Throughput (orders/sec) | 286261.93 | 6249429.74 |
| p50 latency (ns) | 2625 | 125 |
| p95 latency (ns) | 9667 | 167 |
| p99 latency (ns) | 11666 | 208 |

- 21.8x cancellation throughput improvement.
- 95.2% reduction in median cancellation latency.
- 98.2% reduction in p99 cancellation latency.
- All seven existing correctness tests passed.

Optimized throughput across three runs:
5091758.58, 6249429.74, 7163108.27 orders/sec.

These are synthetic, single-threaded, in-memory
benchmarks and do not represent end-to-end exchange
or network latency. The index adds memory overhead.
