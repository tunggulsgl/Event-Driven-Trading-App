#include <iostream>
#include <cmath>

#include "../include/risk/RiskManager.h"

RiskManager::RiskManager(EventBus *bus, double maxSize, double maxPosition) :
        eventBus(bus), maxOrderSize(maxSize), maxNetPosition(maxPosition) {}

void RiskManager::onEvent(const Event &event) {
    if (event.type == EventType::TRADE_SIGNAL) {
        const auto &signal = static_cast<const TradeSignalEvent&>(event);

        // --- RISK CHECK 1: Fat Finger / Max Order Size ---
        if (signal.quantity > maxOrderSize) {
                std::cout << "[RiskManager] REJECTED: Order size "
                            << signal.quantity
                            << " exceeds max limit of "
                            << maxOrderSize << " for "
                            << signal.symbol << "\n";

                return; // Drop the event. It dies here.
        }

        double positionChange = signal.side == "BUY" ? signal.quantity : -signal.quantity;
        double projectedPosition = currentPositions[signal.symbol] + positionChange;

        // --- RISK CHECK 2: Max Net Position Limit ---
        if (std::abs(projectedPosition) > maxNetPosition) {
                std::cout << "[RiskManager] REJECTED: Projected position " << projectedPosition
                            << " exceeds limit of "
                            << maxNetPosition << " for "
                            << signal.symbol << std::endl;

                return;
        }

        // --- ALL CHECKS PASSED ---
        // Update our internal risk tracker
        currentPositions[signal.symbol] = projectedPosition;

        std::cout << "[RiskManager] APPROVED: Routing "
                    << signal.side << " "
                    << signal.quantity << " "
                    << signal.symbol << " to Execution Engine.\n";

        eventBus -> publish(OrderExecutionEvent(signal.symbol, signal.side, signal.quantity));
    }
}
