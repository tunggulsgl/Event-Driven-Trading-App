#pragma once
#include <string>
#include <unordered_map>
#include "event/EventBus.h"

// A snapshot of the current state for a single asset
struct MarketState {
    double bestBid = 0;
    double bestAsk = 0;

    // As you scale, you will add things here like:
    // double volume;
    // std::vector<double> bidDepth;
    // std::vector<double> askDepth;
};

class OrderBookManager : public IEventListener {
    private:
        // Stores the latest state for every symbol (e.g., "BTCUSD" -> MarketState)
        std::unordered_map<std::string, MarketState> book;

    public:
        void onEvent(const Event &event) override;

        // 2. Allow Read-Only querying for the strategies
        MarketState getMarketState(const std::string &symbol) const;
};