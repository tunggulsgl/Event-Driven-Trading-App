#pragma once
#include "strategy/IStrategy.h"

class SpreadStrategy : public IStrategy {
    private:
        double threshold;
        std::vector<TradeSignalEvent> pendingSignal;

    public:
        SpreadStrategy(double spreadThreshold);

        void onEvent(const MarketTickEvent &tick, const OrderBookManager &orderBook) override;

        std::vector<TradeSignalEvent> generateSignal() override;
};