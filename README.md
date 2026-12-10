# Market Microstructure Lab

## Dashboard Preview

![Market Microstructure Dashboard](docs/images/dashboard.png)

![C++](https://img.shields.io/badge/C++-20-00599C?logo=cplusplus)
![Python](https://img.shields.io/badge/Python-3.12-3776AB?logo=python)
![Streamlit](https://img.shields.io/badge/Streamlit-Dashboard-FF4B4B?logo=streamlit)
![CI](https://github.com/shresths13/hft-matching-engine/actions/workflows/ci.yml/badge.svg)

A high-performance C++20 exchange matching engine,
multi-agent market simulator, and quantitative research
platform for studying market microstructure, order execution,
and low-latency software engineering.

## Performance Highlights

| Metric | Measured Result |
|---|---:|
| Baseline matching throughput | 5.91M orders/sec |
| Optimized cancellation throughput | 6.25M orders/sec |
| Cancellation throughput improvement | 21.8x |
| Optimized median cancellation latency | 125 ns |
| Optimized p99 cancellation latency | 208 ns |
| Simulation observations | 1,000,000 |
| Python automated tests | 23 |

Performance measurements use synthetic, single-threaded,
in-memory workloads on Apple ARM64 hardware.
Cancellation results are medians across three trials.

## Architecture

```mermaid
flowchart TD
    A[Market Making Events] --> E[C++20 Matching Engine]
    B[Noise Trading Events] --> E
    C[Momentum Trading Events] --> E
    D[Cancellation Events] --> E
    E --> F[Price-Time Priority Order Book]
    F --> G[Trades and Market Depth]
    G --> H[Simulation CSV]
    H --> I[Python Analytics]
    I --> J[Streamlit Dashboard]
    I --> K[Multi-Seed Statistical Analysis]
    K --> L[Research Visualizations]
```

## Core Features

### Exchange Matching Engine

- Price-time priority limit order book
- Market and limit order execution
- Partial fills and order cancellation
- Bid-ask spread and aggregated market depth
- Hash-indexed active-order lookup
- Stable linked-list iterators
- Automated correctness tests

### Synthetic Market Simulation

- Configurable simulation length and random seeds
- Market making, noise trading and momentum trading
- Active-order cancellation events
- Deterministic CSV output in the tested environment
- Debug-mode consistency assertions

### Quantitative Analytics

- Log returns and per-step volatility
- Maximum price drawdown
- Bid-ask spread distributions
- Two-sided market liquidity
- Cancellation success rates
- Event-category trading activity
- Cross-seed statistical confidence intervals

### Interactive Dashboard

The Streamlit dashboard provides eight headline metrics,
interactive charts, CSV uploads, configurable rolling
volatility, liquidity analysis and raw data inspection.

## Cancellation Optimization

The original cancellation implementation scanned resting
orders. The optimized implementation uses a hash index
and stable linked-list iterators.

Expected order lookup is O(1), price-level lookup is
O(log L), and linked-list removal is O(1).

| Metric | Baseline | Optimized |
|---|---:|---:|
| Throughput/sec | 286,262 | 6,249,430 |
| p50 latency | 2,625 ns | 125 ns |
| p95 latency | 9,667 ns | 167 ns |
| p99 latency | 11,666 ns | 208 ns |

This represents a 21.8x throughput improvement and
a 98.2% reduction in p99 cancellation latency
under the tested synthetic workload.

See [benchmark methodology](docs/benchmarks.md).

## Experimental Research

Ten independent seeded simulations of 100,000 steps
each were analyzed using sample statistics and
approximate 95% Student's t confidence intervals.

| Metric | Cross-Seed Mean |
|---|---:|
| Executed trades per run | 99,164.2 |
| Bid-ask spread | 8.14 ticks |
| Two-sided liquidity | 85.32% |
| Cancellation success | 97.31% |
| Simulated price return | -0.98% |
| Maximum price drawdown | -9.25% |

### Market Liquidity

![Liquidity](experiments/figures/two_sided_liquidity_pct.png)

### Cancellation Success

![Cancellation](experiments/figures/cancellation_success_pct.png)

### Price Return Variability

![Returns](experiments/figures/price_return_pct.png)

See the [complete experimental methodology](experiments/README.md)
for all six figures, statistical results and limitations.

## Technology Stack

- C++20
- CMake and Ninja
- Python 3.12
- NumPy and Pandas
- Streamlit and Plotly
- Matplotlib
- Pytest and CTest
- GitHub Actions

## Quick Start

### Build the matching engine

```bash
git clone https://github.com/shresths13/hft-matching-engine.git
cd hft-matching-engine

cmake -S . -B build/release -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/release
```

### Run a market simulation

```bash
./build/release/market_simulator 10000 42 simulation_results.csv
```

### Launch the analytics dashboard

```bash
python3.12 -m venv .venv
source .venv/bin/activate
python -m pip install -r analytics/requirements.txt

python -m streamlit run dashboard.py
```

### Run benchmarks

```bash
./build/release/engine_benchmark
./build/release/cancel_benchmark
```

### Run automated tests

```bash
cmake -S . -B build/debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build/debug
ctest --test-dir build/debug --output-on-failure

python -m pytest analytics/tests experiments/tests -v
```

## Repository Structure

| Directory | Purpose |
|---|---|
| include/ | Order models and order book interfaces |
| src/ | Matching engine implementation |
| tests/ | C++ correctness tests |
| benchmarks/ | Performance measurement |
| simulation/ | Synthetic market simulator |
| analytics/ | Quantitative metrics and tests |
| experiments/ | Statistical experiments and figures |
| docs/ | Benchmark methodology |
| .github/workflows/ | Continuous integration |

## Documentation

- [Matching Engine Benchmarks](docs/benchmarks.md)
- [Market Simulator](simulation/README.md)
- [Quantitative Analytics](analytics/README.md)
- [Multi-Seed Experiments](experiments/README.md)

## Limitations

This project is an educational and research simulation,
not a production exchange or live trading system.

- Synthetic market behavior is not calibrated to real exchanges.
- Benchmarks exclude networking and persistence overhead.
- Hash indexing introduces additional memory overhead.
- Agents do not maintain independent portfolios.
- Simulated price returns do not represent strategy profitability.
- Confidence intervals estimate uncertainty across simulated runs,
  not real-world financial outcomes.

## Risk Analytics Preview

![Risk analytics](docs/images/risk-analytics.png)

## Future Development

- Agent-level inventory and portfolio accounting
- Historical market data replay
- Additional order types
- Mixed-workload performance benchmarks
- Memory consumption profiling
- Exchange connectivity simulation

## Author

**Shresth Singh**

Computer Science and Statistics & Data Science
University of Massachusetts Amherst

[GitHub](https://github.com/shresths13) |
[LinkedIn](https://www.linkedin.com/in/shresthsingh/)
