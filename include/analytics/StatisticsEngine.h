#pragma once
#include <iomanip>
#include <string>
#include "portfolio/Portfolio.h"

class StatisticsEngine : public IEventListener {
    private:
        int totalFills;
        double totalVolumeTraded;
        PortfolioEngine *portfolio; // Pointer to query final PnL at the end

    public:
        // We pass the Portfolio pointer so we can read the final PnL
        StatisticsEngine(PortfolioEngine *port);

        void onEvent(const Event& event) override;

        // Call this at the very end of your main.cpp
        void printTearSheet();
};
