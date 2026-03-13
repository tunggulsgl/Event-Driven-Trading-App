#include <iostream>
#include "../include/execution/ExecutionEngine.h"

ExecutionEngine::ExecutionEngine(EventBus *bus, OrderBookManager *book, long long latencyMs) :
eventBus(bus), orderBook(book), currentOrderId(0), currentSimTime(0), networkLatencyMs(latencyMs) {}

void ExecutionEngine::onEvent(const Event &event) {

    // --- 1. ADVANCE SIMULATION TIME & PROCESS PENDING ORDERS ---
    if (event.type == EventType::MARKET_TICK) {
        const auto &tick = static_cast<const MarketTickEvent&>(event);

        // Advance the universe clock
        currentSimTime = tick.timestamp;

        // Process any orders that have "arrived" at the exchange
        while (!pendingQueue.empty() && currentSimTime >= pendingQueue.top().executeAt) {
            // Get the order that is ready to execute
            PendingOrder pending = pendingQueue.top();
            pendingQueue.pop();

            int orderId = ++currentOrderId;

            // Fetch the market price at THIS exact moment (after the latency delay!)
            MarketState currentState = orderBook->getMarketState(pending.orderEvent.symbol);
            double fillPrice = 0.00;

            if (pending.orderEvent.side == "BUY") {
                fillPrice = currentState.bestAsk; // We pay the higher Ask price
            } else if (pending.orderEvent.side == "SELL") {
                fillPrice = currentState.bestBid; // We receive the lower Bid price
            }

            // Safety check just in case the order book is empty
            if (fillPrice == 0.0) {
                std::cout << "[ExecutionEngine] ERROR: No market data found for " << pending.orderEvent.symbol << ". Trade failed.\n";
                continue; // Move to the next order instead of completely returning
            }

            std::cout << "[ExecutionEngine] SUCCESS: Order ID "
                      << orderId << " Filled at $" << fillPrice
                      << " (Latency: " << networkLatencyMs << "ms)\n";

            // Publish the Fill Event back to the bus
            OrderFillEvent fillEvent(orderId, pending.orderEvent.symbol, pending.orderEvent.side, pending.orderEvent.quantity, fillPrice);
            eventBus->publish(fillEvent);
        }
    }

    // --- 2. RECEIVE NEW ORDERS & ADD TO QUEUE ---
    else if (event.type == EventType::ORDER_EXECUTION) {
        const auto &execEvent = static_cast<const OrderExecutionEvent&>(event);

        // Calculate exactly when this order will reach the exchange
        long long arrivalTime = currentSimTime + networkLatencyMs;

        std::cout << "[ExecutionEngine] ROUTING: " << execEvent.side << " "
                  << execEvent.quantity << " " << execEvent.symbol
                  << " (Will arrive at Exchange at ts=" << arrivalTime << ")...\n";

        // Push the order into the latency priority queue instead of executing immediately
        pendingQueue.push({arrivalTime, execEvent});
    }
}
