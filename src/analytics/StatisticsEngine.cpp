#include "analytics/StatisticsEngine.h"
#include <iostream>

StatisticsEngine::StatisticsEngine(PortfolioEngine *portfolioEngine) : portfolio(portfolioEngine), totalFills(0), totalVolumeTraded(0) {}

void StatisticsEngine::onEvent(const Event &event) {
    if (event.type == EventType::ORDER_FILL) {
        const auto& fill = static_cast<const OrderFillEvent&>(event);

        // Track total number of executions
        totalFills++;

        // Track total dollar volume traded (Price * Quantity)
        totalVolumeTraded += (fill.fillPrice * fill.quantity);
    }
}

void StatisticsEngine::printTearSheet() {
    std::cout << "\n==========================================\n";
    std::cout << "          BACKTEST TEAR SHEET             \n";
    std::cout << "==========================================\n";
    std::cout << "Total Fills:       " << totalFills << "\n";

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Total Volume:     $" << totalVolumeTraded << "\n";
    std::cout << "------------------------------------------\n";

    double portfolioRealized = 0.0;
    double portfolioUnrealized = 0.0;

    if (portfolio) {
        // Loop through every asset in the portfolio
        for (const auto& pair : portfolio->getPositions()) {
            const std::string& symbol = pair.first;
            const Position& pos = pair.second;

            double assetTotal = pos.realizedPnL + pos.unrealizedPnL;
            portfolioRealized += pos.realizedPnL;
            portfolioUnrealized += pos.unrealizedPnL;

            std::cout << "Asset: " << symbol
                      << " | Net Qty: " << pos.quantity
                      << " | Gross PnL: $" << assetTotal << "\n";
        }

        std::cout << "------------------------------------------\n";
        std::cout << "TOTAL REALIZED:   $" << portfolioRealized << "\n";
        std::cout << "TOTAL UNREALIZED: $" << portfolioUnrealized << "\n";
        std::cout << "NET PORTFOLIO PnL:$" << (portfolioRealized + portfolioUnrealized) << "\n";
    }
    std::cout << "==========================================\n";
}
