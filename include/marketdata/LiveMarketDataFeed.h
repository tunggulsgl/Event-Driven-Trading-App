#pragma once
#include <string>
#include <iostream>
#include <ixwebsocket/IXNetSystem.h>
#include <ixwebsocket/IXWebSocket.h>

#include "IMarketDataFeed.h"
#include "event/EventBus.h"

class LiveMarketDataFeed : public IMarketDataFeed {
    private:
        EventBus *eventBus;
        std::string streamUrl;
        ix::WebSocket webSocket;

        // The callback that fires every time Binance sends us a message
        void onMessageReceived(const std::string &message);

    public:
        LiveMarketDataFeed(EventBus *bus, const std::string &symbol);

        void start() override;
};
