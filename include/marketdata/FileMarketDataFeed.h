#pragma once
#include <string>
#include "IMarketDataFeed.h"
#include "../event/EventBus.h"

class FileMarketDataFeed : public IMarketDataFeed {
    private:
        std::string filePath;
        EventBus *eventBus;

    public:
        FileMarketDataFeed(EventBus *bus, const std::string &path);

        void start() override;
};
