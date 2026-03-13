#pragma once
#include "../include/strategy/IStrategy.h"
#include <deque>
#include <numeric>
#include <cmath>
#include <string>

class PairsTradingStrategy : public IStrategy {
    private:
        std::string assetA;
        std::string assetB;

        int windowSize;
        double zScoreThreshold;

        // State: 0 = Flat, 1 = Long A / Short B, -1 = Short A / Long B
        int currentPosition;

        // NEW: Remember exactly how many coins we traded
        double entryQtyA;
        double entryQtyB;

        std::deque<double> ratioHistory;
        std::vector<TradeSignalEvent> pendingSignal;

        double calculateMean() const;
        double calculateStdDev(double mean) const;

    public:
        PairsTradingStrategy(const std::string &a, const std::string &b, int w, double threshold);

        void onEvent(const MarketTickEvent &tick, const OrderBookManager &orderBook) override;

        std::vector<TradeSignalEvent> generateSignal() override;
};

