import numpy as np
import pandas as pd
import pytest

from experiments.analyze_seeds import METRICS, summarize


def make_results(values):
    return pd.DataFrame({
        metric: values for metric in METRICS
    })


def test_constant_observations():
    result = summarize(make_results([5.0] * 10))

    assert len(result) == len(METRICS)
    assert np.allclose(result["mean"], 5)
    assert np.allclose(result["std"], 0)
    assert np.allclose(result["ci95_lower"], 5)
    assert np.allclose(result["ci95_upper"], 5)


def test_known_sample_statistics():
    result = summarize(make_results(list(range(1, 11))))

    assert np.allclose(result["mean"], 5.5)
    assert np.allclose(result["std"], 3.027650354)
    assert np.allclose(result["minimum"], 1)
    assert np.allclose(result["maximum"], 10)
    assert np.allclose(result["ci95_lower"], 3.33415, atol=1e-5)
    assert np.allclose(result["ci95_upper"], 7.66585, atol=1e-5)


def test_invalid_sample_size():
    with pytest.raises(ValueError):
        summarize(make_results([1.0] * 9))


@pytest.mark.parametrize("invalid", [np.nan, np.inf, -np.inf])
def test_nonfinite_observations(invalid):
    with pytest.raises(ValueError):
        summarize(make_results([1.0] * 9 + [invalid]))
