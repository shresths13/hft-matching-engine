import numpy as np
import plotly.express as px
import streamlit as st

from analytics.metrics import (
    load_data,
    calculate_metrics,
    agent_activity,
)

st.set_page_config(
    page_title="Market Microstructure Lab",
    page_icon="📈",
    layout="wide",
)

st.title("Market Microstructure Lab")
st.caption(
    "C++20 Matching Engine | Quantitative Research | "
    "Synthetic Market Simulation"
)

st.sidebar.header("Experiment controls")

uploaded = st.sidebar.file_uploader(
    "Upload simulation CSV", type=["csv"]
)

window = st.sidebar.slider(
    "Rolling volatility window",
    min_value=10,
    max_value=500,
    value=100,
    step=10,
)

try:
    df = load_data(
        uploaded if uploaded is not None
        else "simulation_results.csv"
    )
except Exception as exc:
    st.error(f"Unable to load dataset: {exc}")
    st.stop()

m = calculate_metrics(df)

st.sidebar.success(f"{len(df):,} simulation steps loaded")

def fmt(value, suffix=""):
    return "N/A" if value is None else f"{value:.2f}{suffix}"

a, b, c, d = st.columns(4)

a.metric("Executed trades", f"{m['total_trades']:,}")
b.metric("Traded volume", f"{m['total_volume']:,}")
c.metric("Price return", fmt(m["price_return_pct"], "%"))
d.metric(
    "Cancellation success",
    fmt(m["cancellation_success_pct"], "%")
)

a, b, c, d = st.columns(4)

a.metric("Final price", f"{m['final_price']:,.0f}")
b.metric("Mean spread", fmt(m["mean_spread_ticks"], " ticks"))
c.metric(
    "Two-sided liquidity",
    fmt(m["two_sided_liquidity_pct"], "%")
)
d.metric(
    "Maximum drawdown",
    fmt(m["maximum_price_drawdown_pct"], "%")
)

df = df.copy()
df["log_return"] = np.log(df["last_price"]).diff()
df["rolling_volatility"] = (
    df["log_return"].rolling(window).std() * 100
)
df["drawdown"] = (
    df["last_price"] / df["last_price"].cummax() - 1
) * 100

overview, liquidity, activity, data = st.tabs([
    "Market overview",
    "Liquidity and risk",
    "Event activity",
    "Raw data",
])

with overview:
    fig = px.line(
        df, x="step", y="last_price",
        title="Simulated price evolution",
        labels={"last_price": "Price (ticks)"}
    )
    fig.update_layout(
        xaxis_rangeslider_visible=True,
        template="plotly_dark"
    )
    st.plotly_chart(fig, use_container_width=True)

    left, right = st.columns(2)

    with left:
        st.plotly_chart(px.line(
            df, x="step", y="rolling_volatility",
            title="Rolling per-step volatility (%)",
            template="plotly_dark"
        ), use_container_width=True)

    with right:
        st.plotly_chart(px.histogram(
            df.dropna(subset=["log_return"]),
            x="log_return", nbins=80,
            title="Log return distribution",
            template="plotly_dark"
        ), use_container_width=True)

with liquidity:
    st.plotly_chart(px.line(
        df, x="step", y=["best_bid", "best_ask"],
        title="Best bid and ask",
        template="plotly_dark"
    ), use_container_width=True)

    left, right = st.columns(2)

    with left:
        st.plotly_chart(px.histogram(
            df.dropna(subset=["spread"]),
            x="spread", nbins=50,
            title="Bid-ask spread distribution",
            template="plotly_dark"
        ), use_container_width=True)

    with right:
        st.plotly_chart(px.area(
            df, x="step", y="drawdown",
            title="Price drawdown (%)",
            template="plotly_dark"
        ), use_container_width=True)

with activity:
    agents = agent_activity(df).reset_index()

    left, right = st.columns(2)

    with left:
        st.plotly_chart(px.pie(
            agents, names="agent", values="events",
            title="Simulation event distribution",
            hole=0.45,
            template="plotly_dark"
        ), use_container_width=True)

    with right:
        st.plotly_chart(px.bar(
            agents, x="agent", y="trades",
            color="agent",
            title="Trades triggered by event category",
            template="plotly_dark"
        ), use_container_width=True)

    st.dataframe(agents, use_container_width=True)

with data:
    st.dataframe(df, use_container_width=True)

    st.download_button(
        "Download enriched dataset",
        df.to_csv(index=False),
        file_name="market_analytics.csv",
        mime="text/csv"
    )

st.divider()
st.caption(
    "Research simulator. Synthetic data only. "
    "Price returns do not represent strategy profitability. "
    "Volatility is measured per simulation step."
)
