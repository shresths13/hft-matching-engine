#include "order.hpp"
#include <iostream>

int main() {
    const hft::Order order{
        1,
        hft::Side::Buy,
        hft::OrderType::Limit,
        10025,
        100
    };

    std::cout << "HFT Matching Engine v0.1.0\n";
    std::cout << "Order ID: " << order.id << '\n';
    std::cout << "Price (ticks): " << order.price << '\n';
    std::cout << "Quantity: " << order.quantity << '\n';

    return 0;
}
