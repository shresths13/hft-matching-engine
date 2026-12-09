#include "order_book.hpp"
#include <algorithm>
#include <stdexcept>

namespace hft {

std::vector<Trade> OrderBook::submit(Order order) {
    if (order.quantity == 0 ||
        (order.type == OrderType::Limit && order.price <= 0)) {
        throw std::invalid_argument("Invalid order");
    }

    if (!seen_ids_.insert(order.id).second) {
        throw std::invalid_argument("Duplicate order ID");
    }

    std::vector<Trade> trades;

    auto match = [&](auto& opposite, auto crosses) {
        while (order.quantity > 0 && !opposite.empty()) {
            auto level = opposite.begin();

            if (order.type == OrderType::Limit &&
                !crosses(level->first)) {
                break;
            }

            auto& resting = level->second.front();
            const auto filled =
                std::min(order.quantity, resting.quantity);

            trades.push_back({
                order.side == Side::Buy ? order.id : resting.id,
                order.side == Side::Sell ? order.id : resting.id,
                resting.price,
                filled
            });

            order.quantity -= filled;
            resting.quantity -= filled;

            if (resting.quantity == 0) {
                level->second.pop_front();
            }

            if (level->second.empty()) {
                opposite.erase(level);
            }
        }
    };

    if (order.side == Side::Buy) {
        match(asks_, [&](Price price) {
            return order.price >= price;
        });

        if (order.quantity > 0 &&
            order.type == OrderType::Limit) {
            bids_[order.price].push_back(order);
        }
    } else {
        match(bids_, [&](Price price) {
            return order.price <= price;
        });

        if (order.quantity > 0 &&
            order.type == OrderType::Limit) {
            asks_[order.price].push_back(order);
        }
    }

    return trades;
}

}

namespace hft {

bool OrderBook::cancel(OrderId id) {
    auto remove_order = [&](auto& levels) {
        for (auto level = levels.begin();
             level != levels.end(); ++level) {

            auto& orders = level->second;

            auto it = std::find_if(
                orders.begin(), orders.end(),
                [&](const Order& order) {
                    return order.id == id;
                }
            );

            if (it != orders.end()) {
                orders.erase(it);

                if (orders.empty()) {
                    levels.erase(level);
                }

                return true;
            }
        }

        return false;
    };

    return remove_order(bids_) || remove_order(asks_);
}

}
