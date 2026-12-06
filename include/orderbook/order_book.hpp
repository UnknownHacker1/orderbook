#pragma once

#include <cstdint>
#include <queue>
#include <optional>

namespace ob {

    enum OrderType {Buy, Sell};

    struct Order {
        OrderType type;
        uint64_t price;
        uint64_t quantity;
        uint64_t id;

        Order(OrderType type, uint64_t price, uint64_t quantity, uint64_t id);
        bool operator<(const Order& other) const;
        
    };

    class OrderBook {
    public:
        void addOrder(Order order);
        std::optional<Order> getBestBuy() const;
        std::optional<Order> getBestSell() const; 
    private:
        std::priority_queue<Order> buys, sells;
    };

} // namespace ob
