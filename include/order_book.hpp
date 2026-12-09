#pragma once

#include "order.hpp"
#include <deque>
#include <functional>
#include <map>
#include <optional>
#include <cstddef>
#include <unordered_set>
#include <vector>

namespace hft {

struct PriceLevel {
    Price price;
    Quantity quantity;
    std::size_t order_count;
};

class OrderBook {
public:
    std::vector<Trade> submit(Order order);
    bool cancel(OrderId id);

    std::optional<Price> best_bid() const;
    std::optional<Price> best_ask() const;
    std::optional<Price> spread() const;

    std::vector<PriceLevel> bid_depth() const;
    std::vector<PriceLevel> ask_depth() const;

private:
    std::map<Price, std::deque<Order>, std::greater<Price>> bids_;
    std::map<Price, std::deque<Order>> asks_;
    std::unordered_set<OrderId> seen_ids_;
};

}
