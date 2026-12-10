import json

import numpy as np
import pandas as pd
import pytest

from analytics.metrics import (
    load_data,
    calculate_metrics,
    agent_activity,
)


@pytest.fixture
def sample():
    return pd.DataFrame({
        "step": [0, 1, 2, 3],
        "agent": [
            "market_maker", "noise_trader",
            "momentum_trader", "cancellation"
        ],
        "best_bid": [99, 109, 98, np.nan],
        "best_ask": [101, 111, 102, 101],
        "spread": [2, 2, 4, np.nan],
        "last_price": [100, 110, 100, 100],
        "trade_count": [0, 2, 1, 0],
        "volume": [0, 20, 10, 0],
        "cancelled": [0, 0, 0, 1],
    })


def test_trade_totals(sample):
    m = calculate_metrics(sample)
    assert m["total_trades"] == 3
    assert m["total_volume"] == 30


def test_price_return(sample):
    m = calculate_metrics(sample)
    assert m["price_return_pct"] == pytest.approx(0)


def test_log_returns(sample):
    m = calculate_metrics(sample)
    assert m["mean_log_return"] == pytest.approx(0)
    assert m["volatility_per_step"] == pytest.approx(
        np.log(1.1)
    )


def test_drawdown(sample):
    m = calculate_metrics(sample)
    assert m["maximum_price_drawdown_pct"] == pytest.approx(
        100 * (100 / 110 - 1)
    )


def test_spreads(sample):
    m = calculate_metrics(sample)
    assert m["mean_spread_ticks"] == pytest.approx(8 / 3)
    assert m["median_spread_ticks"] == 2
    assert m["p95_spread_ticks"] == pytest.approx(3.8)


def test_liquidity(sample):
    m = calculate_metrics(sample)
    assert m["two_sided_liquidity_pct"] == 75
    assert m["execution_step_pct"] == 50


def test_cancellation(sample):
    m = calculate_metrics(sample)
    assert m["cancellation_events"] == 1
    assert m["successful_cancellations"] == 1
    assert m["cancellation_success_pct"] == 100


def test_no_cancellation(sample):
    m = calculate_metrics(sample.iloc[:3])
    assert m["cancellation_success_pct"] is None


def test_agent_activity(sample):
    activity = agent_activity(sample)
    assert activity["events"].sum() == 4
    assert activity["trades"].sum() == 3
    assert activity["volume"].sum() == 30


def test_single_observation(sample):
    m = calculate_metrics(sample.iloc[:1])
    assert m["volatility_per_step"] is None
    assert m["return_autocorrelation_lag1"] is None
    json.dumps(m, allow_nan=False)


def test_valid_csv(sample, tmp_path):
    path = tmp_path / "valid.csv"
    sample.to_csv(path, index=False)
    assert len(load_data(path)) == 4


@pytest.mark.parametrize("problem", [
    "missing_column", "negative_price",
    "invalid_step", "empty", "infinite_price"
])
def test_invalid_csv(sample, tmp_path, problem):
    if problem == "missing_column":
        sample = sample.drop(columns=["spread"])
    elif problem == "negative_price":
        sample.loc[0, "last_price"] = -1
    elif problem == "invalid_step":
        sample.loc[0, "step"] = 99
    elif problem == "empty":
        sample = sample.iloc[:0]
    elif problem == "infinite_price":
        sample["last_price"] = sample["last_price"].astype(float)
        sample.loc[0, "last_price"] = np.inf

    path = tmp_path / "invalid.csv"
    sample.to_csv(path, index=False)

    with pytest.raises(ValueError):
        load_data(path)
