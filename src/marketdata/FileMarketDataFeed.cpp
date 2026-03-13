#include <fstream>
#include <sstream>
#include <iostream>
#include "marketdata/FileMarketDataFeed.h"

FileMarketDataFeed::FileMarketDataFeed(EventBus *bus, const std::string &path) : eventBus(bus), filePath(path) {}

void FileMarketDataFeed::start() {
    std::ifstream file(filePath);

    if (!file.is_open()) {
        std::cerr << "[FileMarketDataFeed] ERROR: Could not open file: " << filePath << "\n";
        return;
    }

    std::cout << "[FileMarketDataFeed] Starting historical data playback...\n";

    std::string line;
    int tickCount = 0;

    // Read the file line by line
    while (std::getline(file, line)) {
        // Skip empty lines or header rows (if you add one later)
        if (line.empty() || line.find("Symbol") != std::string::npos) continue;

        std::stringstream ss(line);
        std::string tsStr, symbol, bidStr, askStr;

        // Parse cv format: Symbol, Bid, Ask
        std::getline(ss, tsStr, ',');
        std::getline(ss, symbol, ',');
        std::getline(ss, bidStr, ',');
        std::getline(ss, askStr, ',');

        try {
            long long timestamp = std::stoll(tsStr);
            double bid = std::stod(bidStr);
            double ask = std::stod(askStr);

            // Publish the tick to the rest of the system
            MarketTickEvent tick(timestamp, symbol, bid, ask);
            eventBus -> publish(tick);

            tickCount++;
        } catch (std::exception &e) {
            std::cerr << "[FileMarketDataFeed] WARNING: Failed to parse line: " << line << "\n";
        }

    }

    std::cout << "[FileMarketDataFeed] Playback complete. Processed " << tickCount << " ticks.\n";
}
