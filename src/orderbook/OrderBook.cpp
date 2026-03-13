#include "../include/orderbook/OrderBook.h"

void OrderBookManager::onEvent(const Event &event) {
    if (event.type == EventType::MARKET_TICK) {
        const auto &tick = static_cast<const MarketTickEvent&>(event);

        book[tick.symbol].bestAsk = tick.ask;
        book[tick.symbol].bestBid = tick.bid;
    }
}

MarketState OrderBookManager::getMarketState(const std::string &symbol) const {
    auto it = book.find(symbol);
    if (it != book.end()) {
        return it->second; // Return the current state
    }
    // Return empty state if symbol not found
    return MarketState();
}
