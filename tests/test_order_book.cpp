#include <catch2/catch_test_macros.hpp>

#include "orderbook/order_book.hpp"


TEST_CASE("make sure an empty order has no best buy or best sell") {
    ob::OrderBook orderBook;
    
    auto bestBuy = orderBook.getBestBuy();
    REQUIRE(!bestBuy.has_value());

    auto bestSell = orderBook.getBestSell();
    REQUIRE(!bestSell.has_value());

}

TEST_CASE("test that best buys and best sells work when they are being added together"){
    ob::OrderBook orderBook;

    orderBook.addOrder(ob::Order(ob::OrderType::Buy, 10, 100, 238919));
    orderBook.addOrder(ob::Order(ob::OrderType::Sell, 20, 239, 1293829));
    orderBook.addOrder(ob::Order(ob::OrderType::Buy, 20, 239, 123121));
    orderBook.addOrder(ob::Order(ob::OrderType::Sell, 10, 100, 2562352));
    
    REQUIRE(orderBook.getBestBuy().value().price == 20);
    REQUIRE(orderBook.getBestSell().value().price == 10);
}

TEST_CASE("test that the sorting works properly"){
    ob::OrderBook orderBook;

    orderBook.addOrder(ob::Order(ob::OrderType::Buy, 20, 239, 123121));
    orderBook.addOrder(ob::Order(ob::OrderType::Sell, 10, 100, 2562352));
    orderBook.addOrder(ob::Order(ob::OrderType::Buy, 10, 100, 238919));
    orderBook.addOrder(ob::Order(ob::OrderType::Sell, 20, 239, 1293829));

    
    REQUIRE(orderBook.getBestBuy().value().price == 20);
    REQUIRE(orderBook.getBestSell().value().price == 10);   
}