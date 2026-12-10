from pathlib import Path

import matplotlib
matplotlib.use("Agg")

import matplotlib.pyplot as plt
import pandas as pd

ROOT = Path(__file__).resolve().parent
data = pd.read_csv(ROOT / "results/seed_metrics.csv")
summary = pd.read_csv(
    ROOT / "results/statistical_summary.csv"
).set_index("metric")

output = ROOT / "figures"
output.mkdir(exist_ok=True)

plt.style.use("ggplot")

metrics = [
    ("price_return_pct", "Price return (%)", 1),
    ("volatility_per_step", "Per-step volatility (%)", 100),
    ("maximum_price_drawdown_pct", "Maximum drawdown (%)", 1),
    ("mean_spread_ticks", "Mean spread (ticks)", 1),
    ("two_sided_liquidity_pct", "Two-sided liquidity (%)", 1),
    ("cancellation_success_pct", "Cancellation success (%)", 1),
]

for metric, label, scale in metrics:
    fig, ax = plt.subplots(figsize=(10, 5))

    values = data[metric] * scale
    stats = summary.loc[metric]

    ax.bar(data["seed"].astype(str), values,
           color="#2563eb", alpha=0.85)

    ax.axhline(stats["mean"] * scale,
               color="#dc2626", linestyle="--",
               label="Cross-seed mean")

    ax.axhspan(stats["ci95_lower"] * scale,
               stats["ci95_upper"] * scale,
               color="#dc2626", alpha=0.12,
               label="95% CI for mean")

    ax.set_title(label, fontsize=16, fontweight="bold")
    ax.set_xlabel("Random seed")
    ax.set_ylabel(label)
    ax.legend()
    fig.tight_layout()

    fig.savefig(output / f"{metric}.png",
                dpi=180, bbox_inches="tight")
    plt.close(fig)

print("Generated", len(metrics), "research figures")
