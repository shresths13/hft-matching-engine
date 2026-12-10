import argparse
import json

import numpy as np
import pandas as pd


def load_data(path):
    df = pd.read_csv(path)

    required = {
        "step", "agent", "best_bid", "best_ask",
        "spread", "last_price", "trade_count",
        "volume", "cancelled"
    }

    missing = required - set(df.columns)
    if missing:
        raise ValueError(f"Missing columns: {missing}")

    if df.empty:
        raise ValueError("Empty simulation dataset")

    if not np.isfinite(df["last_price"]).all():
        raise ValueError("Non-finite prices")

    if (df["last_price"] <= 0).any():
        raise ValueError("Prices must be positive")

    if not np.array_equal(df["step"], np.arange(len(df))):
        raise ValueError("Invalid simulation step sequence")

    return df


def calculate_metrics(df):
    prices = df["last_price"].astype(float)
    returns = np.log(prices).diff().dropna()

    spreads = df["spread"].dropna()
    cancellations = df[df["agent"] == "cancellation"]

    peak = prices.cummax()
    drawdown = prices / peak - 1

    def safe(value):
        return float(value) if np.isfinite(value) else None

    return {
        "simulation_steps": len(df),
        "total_trades": int(df["trade_count"].sum()),
        "total_volume": int(df["volume"].sum()),
        "initial_observed_price": float(prices.iloc[0]),
        "final_price": float(prices.iloc[-1]),
        "price_return_pct": float(
            100 * (prices.iloc[-1] / prices.iloc[0] - 1)
        ),
        "mean_log_return": safe(returns.mean()),
        "volatility_per_step": safe(returns.std()),
        "return_autocorrelation_lag1": safe(
            returns.autocorr(lag=1)
        ) if len(returns) > 2 else None,
        "maximum_price_drawdown_pct": float(
            100 * drawdown.min()
        ),
        "mean_spread_ticks": safe(spreads.mean()),
        "median_spread_ticks": safe(spreads.median()),
        "p95_spread_ticks": safe(spreads.quantile(0.95)),
        "two_sided_liquidity_pct": float(
            100 * (
                df["best_bid"].notna()
                & df["best_ask"].notna()
            ).mean()
        ),
        "execution_step_pct": float(
            100 * (df["trade_count"] > 0).mean()
        ),
        "cancellation_events": len(cancellations),
        "successful_cancellations": int(
            cancellations["cancelled"].sum()
        ),
        "cancellation_success_pct": (
            float(100 * cancellations["cancelled"].mean())
            if len(cancellations) else None
        ),
    }


def agent_activity(df):
    return df.groupby("agent").agg(
        events=("step", "count"),
        trades=("trade_count", "sum"),
        volume=("volume", "sum"),
        cancellations=("cancelled", "sum"),
    )


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument(
        "path", nargs="?", default="simulation_results.csv"
    )
    args = parser.parse_args()

    df = load_data(args.path)

    print("=== MARKET STATISTICS ===")
    print(json.dumps(
        calculate_metrics(df), indent=2, allow_nan=False
    ))

    print("\n=== AGENT EVENT ACTIVITY ===")
    print(agent_activity(df).to_string())


if __name__ == "__main__":
    main()
