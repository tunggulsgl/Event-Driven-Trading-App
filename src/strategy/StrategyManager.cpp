#include "../include/strategy/StrategyManager.h"

StrategyManager::StrategyManager(EventBus *bus, const OrderBookManager *book)  : eventBus(bus), orderBook(book) {}

void StrategyManager::registerStrategy(std::unique_ptr<IStrategy> strategy) {
    strategies.push_back(std::move(strategy));
}

void StrategyManager::onEvent(const Event &event) {
    // We only care about Market Ticks here
    if (event.type == EventType::MARKET_TICK) {
        // Safely cast the generic Event to a MarketTickEvent
        const auto &tick = static_cast<const MarketTickEvent&>(event);

        for (auto &strategy : strategies) {
            // 1. Feed the data
            // Pass the tick AND the read-only order book state
            strategy->onEvent(tick, *orderBook);

            // 2. Ask for a decision
            auto signals = strategy -> generateSignal();

            // 3. Publish to the bus if a signal was generated
            for (const auto &signal : signals) {
                eventBus->publish(signal);
            }
        }

    }
}
