#include "../include/strategy/strategies/SpreadStrategy.h"

SpreadStrategy::SpreadStrategy(double spreadThreshold) : threshold(spreadThreshold) {}

void SpreadStrategy::onEvent(const MarketTickEvent &tick, const OrderBookManager &orderBook) {
    pendingSignal.clear();

    double spread = tick.ask - tick.bid;

    if (spread > threshold) {
        pendingSignal.push_back(TradeSignalEvent(tick.symbol, "BUY", 1.0));
    }

}

std::vector<TradeSignalEvent> SpreadStrategy::generateSignal() {
    return pendingSignal;
}
