#pragma once

class IMarketDataFeed {
    public:
        virtual ~IMarketDataFeed() = default;

        // The function that starts the data pumping process
        virtual void start() = 0;
};