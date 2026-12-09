#pragma once

#include "order.hpp"
#include <deque>
#include <functional>
#include <map>
#include <unordered_set>
#include <vector>

namespace hft {

class OrderBook {
public:
    std::vector<Trade> submit(Order order);

private:
    std::map<Price, std::deque<Order>, std::greater<Price>> bids_;
    std::map<Price, std::deque<Order>> asks_;
    std::unordered_set<OrderId> seen_ids_;
};

}
