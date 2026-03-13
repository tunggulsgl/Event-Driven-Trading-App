#pragma once
#include "strategy/IStrategy.h"
#include <cmath>
#include <deque>
#include <numeric>
#include <string>

class MeanReversionStrategy : public IStrategy {
    private:
        int windowSize;
        double zScoreThreshold;
        // --- NEW: Track our internal state ---
        int currentPosition; // 0 = Flat, 1 = Long, -1 = Short
        // Memory: Stores the last N mid-prices
        std::deque<double>priceHistory;
        std::vector<TradeSignalEvent> pendingSignal;

        double calculateMean() const;
        double calculateStdDev(double mean) const;

    public:
        MeanReversionStrategy(int window, double zThreshold);

        // Using your updated interface signature
        void onEvent(const MarketTickEvent &tick, const OrderBookManager &orderBook) override;

        std::vector<TradeSignalEvent> generateSignal() override;
};