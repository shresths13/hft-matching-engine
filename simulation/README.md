# Market Microstructure Simulator

A deterministic synthetic market simulator powered by
the C++20 matching engine.

## Run

From the repository root:

    cmake --build build/release
    ./build/release/market_simulator

## Baseline experiment

- Simulation steps: 10,000
- Random seed: 42
- Executed trades: 13,112
- Total traded volume: 332,354
- Price range: 9,915-10,067 ticks
- Steps with executions: 66.25%

## Validation

- Sequential simulation steps
- Non-negative execution quantities
- Uncrossed order books
- Consistent bid-ask spreads
- Aggregate execution totals
- Byte-identical output on repeated local runs

## Limitations

Trading behaviors are simplified and synthetic.
Agents do not yet maintain independent portfolios,
inventory constraints or calibrated market dynamics.
The initial order book is empty.

## Configurable experiments

    ./build/release/market_simulator 100000 123 /tmp/hft_large.csv

Arguments:
- Steps: 1 to 1,000,000
- Seed: unsigned 32-bit integer
- Output: CSV file path

### Larger experiment

- Steps: 100,000
- Seed: 123
- Executed trades: 129,963
- Total traded volume: 3,315,436
- Final price: 10,064 ticks

The original seed-42 baseline remains byte-identical
on the tested local environment.
