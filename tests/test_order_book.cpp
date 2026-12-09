#include "order_book.hpp"
#include <stdexcept>
#include <iostream>

using namespace hft;

void check(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

void test_fifo() {
    OrderBook book;
    book.submit({1, Side::Sell, OrderType::Limit, 100, 50});
    book.submit({2, Side::Sell, OrderType::Limit, 100, 30});

    auto trades = book.submit({
        3, Side::Buy, OrderType::Limit, 100, 60
    });

    check(trades.size() == 2, "Expected two trades");
    check(trades[0].sell_order_id == 1, "FIFO violated");
    check(trades[0].quantity == 50, "Incorrect first fill");
    check(trades[1].sell_order_id == 2, "Incorrect second seller");
    check(trades[1].quantity == 10, "Incorrect partial fill");

    auto remaining = book.submit({
        4, Side::Buy, OrderType::Market, 0, 20
    });

    check(remaining.size() == 1, "Missing remaining order");
    check(remaining[0].quantity == 20, "Incorrect remainder");
}

void test_price_priority() {
    OrderBook book;
    book.submit({1, Side::Sell, OrderType::Limit, 105, 10});
    book.submit({2, Side::Sell, OrderType::Limit, 100, 10});

    auto trades = book.submit({
        3, Side::Buy, OrderType::Limit, 110, 10
    });

    check(trades.size() == 1, "Expected one trade");
    check(trades[0].sell_order_id == 2, "Price priority violated");
    check(trades[0].price == 100, "Incorrect execution price");
}

void test_non_crossing() {
    OrderBook book;
    book.submit({1, Side::Sell, OrderType::Limit, 110, 10});

    auto trades = book.submit({
        2, Side::Buy, OrderType::Limit, 100, 10
    });

    check(trades.empty(), "Non-crossing orders matched");
}

void test_market_order() {
    OrderBook book;
    book.submit({1, Side::Buy, OrderType::Limit, 100, 10});

    auto trades = book.submit({
        2, Side::Sell, OrderType::Market, 0, 15
    });

    check(trades.size() == 1, "Market order failed");
    check(trades[0].quantity == 10, "Incorrect market fill");

    auto next = book.submit({
        3, Side::Buy, OrderType::Limit, 100, 5
    });

    check(next.empty(), "Market remainder incorrectly rested");
}

void test_duplicate_id() {
    OrderBook book;
    book.submit({1, Side::Buy, OrderType::Limit, 100, 10});

    bool rejected = false;
    try {
        book.submit({1, Side::Buy, OrderType::Limit, 100, 10});
    } catch (const std::invalid_argument&) {
        rejected = true;
    }

    check(rejected, "Duplicate ID accepted");
}


void test_cancellation() {
    OrderBook book;

    book.submit({1, Side::Sell, OrderType::Limit, 100, 50});
    book.submit({2, Side::Sell, OrderType::Limit, 100, 30});

    check(book.cancel(1), "Cancellation failed");
    check(!book.cancel(1), "Repeated cancellation accepted");
    check(!book.cancel(999), "Unknown order cancelled");

    auto trades = book.submit({
        3, Side::Buy, OrderType::Market, 0, 40
    });

    check(trades.size() == 1, "Incorrect trade count");
    check(trades[0].sell_order_id == 2, "Cancelled order matched");
    check(trades[0].quantity == 30, "Incorrect fill quantity");
    check(!book.cancel(2), "Filled order still active");
}


void test_market_depth() {
    OrderBook book;

    check(!book.best_bid(), "Empty bid should be absent");
    check(!book.spread(), "Empty spread should be absent");

    book.submit({1, Side::Buy, OrderType::Limit, 99, 20});
    book.submit({2, Side::Buy, OrderType::Limit, 99, 30});
    book.submit({3, Side::Buy, OrderType::Limit, 98, 10});
    book.submit({4, Side::Sell, OrderType::Limit, 101, 40});

    check(book.best_bid() == 99, "Incorrect best bid");
    check(book.best_ask() == 101, "Incorrect best ask");
    check(book.spread() == 2, "Incorrect spread");

    auto bids = book.bid_depth();

    check(bids.size() == 2, "Incorrect depth size");
    check(bids[0].price == 99, "Incorrect depth ordering");
    check(bids[0].quantity == 50, "Incorrect aggregate quantity");
    check(bids[0].order_count == 2, "Incorrect order count");

    book.cancel(1);

    check(book.bid_depth()[0].quantity == 30,
          "Depth not updated after cancellation");

    book.submit({5, Side::Buy, OrderType::Market, 0, 15});

    check(book.ask_depth()[0].quantity == 25,
          "Depth not updated after execution");
}

int main() {
    test_fifo();
    test_price_priority();
    test_non_crossing();
    test_market_order();
    test_duplicate_id();
    test_cancellation();
    test_market_depth();

    std::cout << "All 7 matching engine tests passed\n";
}
