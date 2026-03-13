#include <iostream>
#include "../include/portfolio/Portfolio.h"

void PortfolioEngine::onEvent(const Event &event) {
    // --- 1. HANDLE CONFIRMED FILLS ---
    if (event.type == EventType::ORDER_FILL) {
        const auto &fill = static_cast<const OrderFillEvent&>(event);

        Position &pos = positions[fill.symbol];

        double fillQty = fill.side == "BUY" ? fill.quantity : -fill.quantity;
        // Calculate Realized PnL if we are closing a position
        // (Simple logic: if current position and fill have different signs, we are reducing exposure)
        if ((pos.quantity > 0 && fillQty < 0) || (pos.quantity < 0 && fillQty > 0)) {
            // Closing out (or partially closing)
            //double closedQty = std::min(std::abs(fill.quantity), pos.quantity);
            double closedQty = std::min(std::abs(fill.quantity), std::abs(pos.quantity));

            double direction = (pos.quantity > 0) ? 1.0 : -1.0;

            // Profit = (Exit Price - Entry Price) * Shares * Direction
            double tradePnL = (fill.fillPrice - pos.averagePrice) * closedQty * direction;

            pos.realizedPnL += tradePnL;
        }

        // Update Average Price if we are adding into a position
        if (pos.quantity == 0 || (pos.quantity > 0 && fillQty > 0) || (pos.quantity < 0 && fillQty < 0)) {
            double totalCost = std::abs(pos.quantity) * pos.averagePrice + (std::abs(fillQty) * fill.fillPrice);
            pos.averagePrice = totalCost / (std::abs(pos.quantity) + std::abs(fillQty));
        }

        // Update nett quantity
        pos.quantity += fillQty;

        // --- ADD THIS FIX ---
        // If we are completely flat, we have no paper PnL!
        if (pos.quantity == 0.0) {
            pos.unrealizedPnL = 0.0;
        }

        std::cout << "[Portfolio] FILL PROCESSED: " << fill.symbol
              << " | Net Qty: " << pos.quantity
              << " | Avg Price: $" << pos.averagePrice
              << " | Realized PnL: $" << pos.realizedPnL << "\n";

        // --- 2. MARK-TO-MARKET (Update Unrealized PnL) ---
    } else if (event.type == EventType::MARKET_TICK) {
        const auto &tick = static_cast<const MarketTickEvent&>(event);

        // Only calculate if we actually hold a position in this asset
        if (positions.find(tick.symbol) != positions.end() && positions[tick.symbol].quantity != 0) {
            Position &pos = positions[tick.symbol];
            // Use Mid-Price for Mark-to-Market valuation
            double midPrice = (tick.bid + tick.ask)/2.0;
            double direction = (pos.quantity > 0) ? 1.0 : -1.0;
            pos.unrealizedPnL = (midPrice - pos.averagePrice) * std::abs(pos.quantity) * direction;

            // Uncomment to see live PnL updates on every tick (Warning: Spammy in production!)
            // std::cout << "[Portfolio] MTM Update: " << tick.symbol
            //          << " | Unrealized PnL: $" << pos.unrealizedPnL << "\n";

        }
    }
}

const std::unordered_map<std::string, Position> &PortfolioEngine::getPositions() const {
    return positions;
}