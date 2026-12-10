# Multi-Seed Market Microstructure Experiments

## Methodology

Ten seeded simulations, each containing 100,000 steps,
produce a combined dataset of one million observations.

Eight market metrics are summarized using sample means,
sample standard deviations, ranges and 95% Student's
t confidence intervals with nine degrees of freedom.

## Reproduce

From the repository root, after building the release
simulator and installing the analytics dependencies:

```bash
for seed in 42 123 456 789 1024 2026 3141 4096 7777 9999; do
    ./build/release/market_simulator 100000 "$seed" "/tmp/hft_seed_${seed}.csv" || break
done

python -m experiments.analyze_seeds
python -m pytest analytics/tests experiments/tests -v
```

## Findings

- Mean executed trades per run: 99,164.2
- Mean bid-ask spread: 8.14 ticks
- Mean two-sided liquidity: 85.32%
- Mean cancellation success: 97.31%
- Mean simulated price return: -0.98%
- Mean maximum price drawdown: -9.25%

Liquidity and cancellation success exhibit relatively
low cross-seed variability compared with price returns.

## Limitations

These experiments use synthetic market dynamics.
Confidence intervals are approximate and assume
independent runs and an approximately normal
sampling distribution of the mean.

Results do not establish real-world market behavior
or strategy profitability.

Raw simulation datasets are not committed.
Aggregated results are retained for inspection.

Six automated statistical tests verify sample
statistics, confidence intervals and invalid inputs.

## Research visualizations

Regenerate all six figures using:

`python -m experiments.plot_results`

Each figure compares ten seeded simulation runs,
the cross-seed mean, and its estimated 95% confidence
interval.

![Price returns](figures/price_return_pct.png)

![Volatility](figures/volatility_per_step.png)

![Maximum drawdown](figures/maximum_price_drawdown_pct.png)

![Mean spread](figures/mean_spread_ticks.png)

![Two-sided liquidity](figures/two_sided_liquidity_pct.png)

![Cancellation success](figures/cancellation_success_pct.png)

The confidence intervals estimate uncertainty in the
mean across simulation runs, not prediction intervals
for individual outcomes or real financial markets.
