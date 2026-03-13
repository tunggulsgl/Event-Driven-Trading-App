#include "../include/marketdata/LiveMarketDataFeed.h"

#include <chrono>
#include <thread>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

LiveMarketDataFeed::LiveMarketDataFeed(EventBus *bus, const std::string &symbol)
: eventBus(bus) {
    // 1. Kraken Secure WebSocket URL
    streamUrl = "wss://ws.kraken.com";

    // 2. Initialize Networking
    ix::initNetSystem();
    webSocket.setUrl(streamUrl);

    // 3. TURN ENCRYPTION BACK ON
    ix::SocketTLSOptions tlsOptions;
    tlsOptions.tls = true;
    tlsOptions.caFile = "NONE"; // Bypass Windows CA certificate checks
    webSocket.setTLSOptions(tlsOptions);

    // 4. Set the Callbacks
    webSocket.setOnMessageCallback([this](const ix::WebSocketMessagePtr& msg) {

        if (msg->type == ix::WebSocketMessageType::Open) {
            std::cout << "\n[LiveMarketData] SUCCESS: Connected to Kraken!\n";

            // Subscribe to the High-Frequency Spread Channel
            json subscribeMsg = {
                {"event", "subscribe"},
                {"pair", {"XBT/USD"}},
                {"subscription", {{"name", "spread"}}} // CHANGED HERE
            };

            webSocket.send(subscribeMsg.dump());
            std::cout << "[LiveMarketData] Sent subscription request for XBT/USD...\n";
        }
        else if (msg->type == ix::WebSocketMessageType::Message) {
            // ADD the routing to our parser:
            this->onMessageReceived(msg->str);
        }
        else if (msg->type == ix::WebSocketMessageType::Error) {
            std::cout << "\n[LiveMarketData] ERROR: " << msg->errorInfo.reason << "\n";
        }
    });
}

void LiveMarketDataFeed::onMessageReceived(const std::string &message) {
    try {
        json payload = json::parse(message.begin(), message.end());

        // 1. Ignore Heartbeats and Status objects
        if (!payload.is_array()) return;

        // 2. Extract the Spread Array from Index 1
        auto data = payload[1];

        // 3. Kraken 'spread' format: [bid, ask, timestamp, bid_volume, ask_volume]
        double bid = std::stod(data[0].get<std::string>());
        double ask = std::stod(data[1].get<std::string>());

        // 4. Extract Symbol
        std::string symbol = payload[3].get<std::string>();

        // 5. Generate Internal Timestamp
        auto now = std::chrono::system_clock::now();
        long long timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count();

        // 6. Publish to EventBus
        MarketTickEvent tick(timestamp, symbol, bid, ask);
        eventBus->publish(tick);

        std::cout << "[LIVE TICK] " << symbol << " | Bid: $" << bid << " | Ask: $" << ask << "    \r" << std::flush;

    } catch (const std::exception& e) {
        // Silently ignore malformed packets
    }
}

void LiveMarketDataFeed::start() {
    std::cout << "[LiveMarketData] Connecting to " << streamUrl << "...\n";
    webSocket.start();

    // Keep the main thread alive while the background socket listens
    while (true) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

}

