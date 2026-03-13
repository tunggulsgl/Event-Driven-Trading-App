#pragma once
#include "event/EventBus.h"
#include "event/IEventListener.h"

class RiskManager : public IEventListener {
    private:
        EventBus *eventBus;

        double maxOrderSize;
        double maxNetPosition;

        std::unordered_map<std::string, double> currentPositions;

    public:
        RiskManager(EventBus *bus, double maxSize, double maxPosition);

        void onEvent(const Event &event) override;
};
