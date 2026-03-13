#pragma once
#include <vector>
#include <memory>
#include "event/EventBus.h"
#include "strategy/IStrategy.h"

class StrategyManager : public IEventListener {
    private:
        std::vector<std::unique_ptr<IStrategy>> strategies;
        EventBus *eventBus;
        const OrderBookManager *orderBook;

    public:
        StrategyManager(EventBus *bus, const OrderBookManager *book);

        // Add a new strategy to the portfolio
        void registerStrategy(std::unique_ptr<IStrategy> strategy);

        // Inherited from IEventListener - this is where events enter the Manager
        void onEvent(const Event &event) override;
};