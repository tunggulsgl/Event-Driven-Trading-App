#pragma once
#include <unordered_map>

#include "event/IEventListener.h"

struct Position {
    double quantity = 0.00;
    double averagePrice = 0.00;
    double realizedPnL = 0.00;
    double unrealizedPnL = 0.00;
};

class PortfolioEngine : public IEventListener {
    private:
        std::unordered_map<std::string, Position> positions;

    public:
        void onEvent(const Event &event) override;

        const std::unordered_map<std::string, Position>& getPositions() const;
};