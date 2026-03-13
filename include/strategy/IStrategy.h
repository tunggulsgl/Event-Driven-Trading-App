#pragma once
#include <optional>
#include <vector>

#include "event/Event.h"
#include "orderbook/OrderBook.h"

class IStrategy {
    public:
        virtual ~IStrategy() = default;

        // Receive market data
        virtual void onEvent(const MarketTickEvent &tick, const OrderBookManager &orderBook) = 0;

    // NOW RETURNS A VECTOR: Empty = no trade, 1 item = standard trade, 2 items = pair trade
        virtual std::vector<TradeSignalEvent> generateSignal() = 0;
};

