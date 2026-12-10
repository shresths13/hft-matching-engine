from pathlib import Path

from streamlit.testing.v1 import AppTest

ROOT = Path(__file__).resolve().parents[2]


def test_dashboard_loads():
    app = AppTest.from_file(
        str(ROOT / "dashboard.py"),
        default_timeout=60
    ).run()

    assert not app.exception
    assert not app.error
    assert len(app.metric) == 8
    assert len(app.tabs) == 4

    app.sidebar.slider[0].set_value(200).run()

    assert not app.exception
    assert not app.error
    assert app.sidebar.slider[0].value == 200
