#pragma once
#include <queue>

#include "event/EventBus.h"
#include "event/IEventListener.h"
#include "orderbook/OrderBook.h"

struct PendingOrder {
    long long executeAt;
    OrderExecutionEvent orderEvent;

    // We want the smallest timestamp at the top of the queue
    bool operator > (const PendingOrder &other) const {
        return executeAt > other.executeAt;
    }
};


class ExecutionEngine : public IEventListener {
    private:
        EventBus *eventBus;
        OrderBookManager *orderBook;
        int currentOrderId;

        // NEW: Network Delay Settings and State
        long long currentSimTime;
        long long networkLatencyMs;
        std::priority_queue<PendingOrder, std::vector<PendingOrder>, std::greater<PendingOrder>> pendingQueue;

    public:
        ExecutionEngine(EventBus *bus, OrderBookManager *book, long long latencyMs = 50);

        void onEvent(const Event &event) override;
};
