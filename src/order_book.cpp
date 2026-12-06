#include "orderbook/order_book.hpp"
#include <stdexcept>

namespace ob {
    Order::Order(OrderType type, uint64_t price, uint64_t quantity, uint64_t id)
    {
        this->type = type;
        this->price = price;
        this->quantity = quantity;
        this->id = id;
    }

    bool Order::operator<(const Order& other) const {
        if(this->type != other.type){
            throw std::runtime_error("Comparison must be between two equivalent order types");
        }
        switch(type){
            case OrderType::Buy:
                return price < other.price;
            case OrderType::Sell:
                return price > other.price;
            default:
                throw std::runtime_error("Unsupported order type in comparison!");
        } 
    }

    void OrderBook::addOrder(Order order){
        if(order.type == OrderType::Buy){
            buys.push(order);
        } else if(order.type == OrderType::Sell){
            sells.push(order);
        }   
    }

    std::optional<Order> OrderBook::getBestBuy() const {
        if(buys.empty()){
            return std::optional<Order>();
        }
        return buys.top();
    }

    std::optional<Order> OrderBook::getBestSell() const {
        if(sells.empty()){
            return std::optional<Order>();
        }
        return sells.top();
    }

} // namespace ob
