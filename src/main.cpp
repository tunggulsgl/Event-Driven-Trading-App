#include <iostream>
#include <memory>
#include <string>

// Include all our built components
#include "../include/event/EventBus.h"
#include "../include/orderbook/OrderBook.h"
#include "../include/strategy/StrategyManager.h"
#include "../include/strategy/strategies/SpreadStrategy.h"
#include "../include/risk/RiskManager.h"
#include "../include/execution/ExecutionEngine.h"
#include "../include/portfolio/Portfolio.h"
#include "../include/analytics/StatisticsEngine.h"
#include "analytics/KdbRecorder.h"
#include "analytics/TradeRecorder.h"
#include "marketdata/FileMarketDataFeed.h"
#include "marketdata/LiveMarketDataFeed.h"
#include "strategy/strategies/MeanReversionStrategy.h"
#include "strategy/strategies/PairsTradingStrategy.h"

int main() {

    std::cout << "==========================================\n";
    std::cout << "      INITIALIZING QUANT ENGINE v1.0      \n";
    std::cout << "==========================================\n\n";
    // 1. Initialize the Core Infrastructure
    EventBus eventBus;

    // 2. Initialize the Modules
    OrderBookManager orderBook;
    StrategyManager strategyManager(&eventBus, &orderBook);
    // RiskManager riskManager(&eventBus, 10.0, 50.0); // Max order 10, Max Pos 50
    // Try something larger (e.g., Max Order Size = 1000 units, Max Net Position = 5000 units):
    RiskManager riskManager(&eventBus, 1000.0, 5000.0);

    ExecutionEngine executionEngine(&eventBus, &orderBook);
    PortfolioEngine portfolioEngine;
    StatisticsEngine statisticEngine(&portfolioEngine);
    // It will create a "trade_log.csv" in your data folder
    TradeRecorder tradeRecorder("../data/trade_log.csv");

    // 3. Initialize the Database Adapter
    KdbRecorder kdbRecorder(&eventBus, "127.0.0.1", 5000);
    kdbRecorder.connect();

    // 4. The Pub/Sub Wiring (This is the magic)
    // Who listens to MARKET_TICK?
    eventBus.subscribe(EventType::MARKET_TICK, &orderBook);
    eventBus.subscribe(EventType::MARKET_TICK, &strategyManager);
    eventBus.subscribe(EventType::MARKET_TICK, &portfolioEngine);
    eventBus.subscribe(EventType::MARKET_TICK, &executionEngine);

    // Who listens to TRADE_SIGNAL?
    eventBus.subscribe(EventType::TRADE_SIGNAL, &riskManager);

    // Who listens to ORDER_EXECUTION?
    eventBus.subscribe(EventType::ORDER_EXECUTION, &executionEngine);

    // Who listens to ORDER_FILL?
    eventBus.subscribe(EventType::ORDER_FILL, &portfolioEngine);
    eventBus.subscribe(EventType::ORDER_FILL, &statisticEngine);
    eventBus.subscribe(EventType::ORDER_FILL, &tradeRecorder);
    // Wire KDB+ into the bus so it hears every filled trade
    eventBus.subscribe(EventType::ORDER_FILL, &kdbRecorder);

    // 5. Load the Alpha
    // Spread threshold = 0.05. If ask - bid > 0.05, buy 1 unit.
    //strategyManager.registerStrategy(std::make_unique<SpreadStrategy>(0.05));

    // Load the new Alpha:
    // Window Size = 5 ticks, Z-Score Threshold = 1.5
    // strategyManager.registerStrategy(std::make_unique<MeanReversionStrategy>(5, 1.5));

    // Load the new Pairs Alpha
    // Track the relationship between BTC and ETH. Window = 5, Threshold = 1.5
    // strategyManager.registerStrategy(std::make_unique<PairsTradingStrategy>("BTCUSD", "ETHUSD", 5, 1.5));
    // UNCOMMENT THIS: Load the Mean Reversion Alpha
    // Window Size = 5 ticks, Z-Score Threshold = 1.5
    strategyManager.registerStrategy(std::make_unique<MeanReversionStrategy>(5, 1.5));

    // ---------------------------------------------------------
    // 6. RUNNING THE SIMULATION
    // ---------------------------------------------------------

    //std::cout << "--- Starting CSV Backtest ---\n";
    // Adjust the path "../data/ticks.csv" based on where you run your executable from
    // FileMarketDataFeed dataFeed(&eventBus, "../data/ticks.csv");
    //FileMarketDataFeed dataFeed(&eventBus, "../data/latency_ticks.csv");
    //dataFeed.start(); // This triggers the cascade for all rows in the file!

    std::cout << "--- Starting LIVE Trading Engine ---\n";
    // Initialize the Live Feed instead of the CSV Feed
    LiveMarketDataFeed liveFeed(&eventBus, "XBT/USD");

    // Start the infinite WebSocket loop!
    liveFeed.start();

    // 4. Print the final results!
    statisticEngine.printTearSheet();

    return 0;
}
