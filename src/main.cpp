#include "order_book.hpp"
#include <iostream>

int main() {
    hft::OrderBook book;

    book.submit({1, hft::Side::Sell,
                 hft::OrderType::Limit, 10000, 50});

    book.submit({2, hft::Side::Sell,
                 hft::OrderType::Limit, 10000, 30});

    const auto trades = book.submit({
        3, hft::Side::Buy,
        hft::OrderType::Limit, 10000, 60
    });

    for (const auto& trade : trades) {
        std::cout << "Trade: buy=" << trade.buy_order_id
                  << " sell=" << trade.sell_order_id
                  << " price=" << trade.price
                  << " quantity=" << trade.quantity
                  << '\n';
    }
}
