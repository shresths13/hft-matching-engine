import argparse
from pathlib import Path

import numpy as np
import pandas as pd

from analytics.metrics import load_data, calculate_metrics

SEEDS = [42, 123, 456, 789, 1024, 2026,
         3141, 4096, 7777, 9999]

METRICS = [
    "total_trades",
    "total_volume",
    "price_return_pct",
    "volatility_per_step",
    "maximum_price_drawdown_pct",
    "mean_spread_ticks",
    "two_sided_liquidity_pct",
    "cancellation_success_pct",
]


def summarize(results):
    if len(results) != 10:
        raise ValueError("Expected exactly 10 simulation runs")

    summary = []

    for metric in METRICS:
        values = results[metric].to_numpy(dtype=float)

        if not np.isfinite(values).all():
            raise ValueError(f"Invalid values for {metric}")

        mean = values.mean()
        std = values.std(ddof=1)

        # Student's t critical value: 95% CI, 9 df
        margin = 2.262157 * std / np.sqrt(len(values))

        summary.append({
            "metric": metric,
            "runs": len(values),
            "mean": mean,
            "std": std,
            "minimum": values.min(),
            "maximum": values.max(),
            "ci95_lower": mean - margin,
            "ci95_upper": mean + margin,
        })

    return pd.DataFrame(summary)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--input-dir", default="/tmp")
    parser.add_argument("--output-dir", default="experiments/results")
    args = parser.parse_args()

    rows = []

    for seed in SEEDS:
        path = Path(args.input_dir) / f"hft_seed_{seed}.csv"
        df = load_data(path)

        if len(df) != 100000:
            raise ValueError(f"Unexpected row count for seed {seed}")

        metrics = calculate_metrics(df)
        rows.append({"seed": seed, **metrics})

    results = pd.DataFrame(rows)
    summary = summarize(results)

    output = Path(args.output_dir)
    output.mkdir(parents=True, exist_ok=True)

    results.to_csv(output / "seed_metrics.csv", index=False)
    summary.to_csv(output / "statistical_summary.csv", index=False)

    print(summary.to_string(index=False))
    print("\nValidated runs:", len(results))
    print("Total simulation steps:", results["simulation_steps"].sum())


if __name__ == "__main__":
    main()
