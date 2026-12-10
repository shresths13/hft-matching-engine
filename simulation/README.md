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

## Active-order cancellation and initial liquidity

The simulator now initializes 200 resting orders across
20 price levels and uses four event categories:

- Market making: 30%
- Noise trading: 30%
- Momentum trading: 30%
- Cancellation: 10%

A vector and hash index maintain active cancellation
candidates with expected constant-time selection
and removal.

### Cancellation experiment

10,000 steps, seed 42:

| Metric | Naive tracking | Active tracking |
|---|---:|---:|
| Cancellation events | 1015 | 1028 |
| Successful cancellations | 99 | 986 |
| Success rate | 9.75% | 95.91% |
| Executed trades | 11785 | 10093 |
| Traded volume | 299407 | 262359 |

Cancellation success improved by 86.16 percentage points.

Debug builds verify active-order membership, index
consistency and resting-order counts after every step.

Debug and release simulation outputs were byte-identical
in the tested environment.

These results describe synthetic market behavior,
not real exchange cancellation rates. Earlier baseline
experiments refer to previous simulator versions.
