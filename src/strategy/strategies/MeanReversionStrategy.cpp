#include "../include/strategy/strategies/MeanReversionStrategy.h"
#include <iostream>

MeanReversionStrategy::MeanReversionStrategy(int window, double zThreshold)
: windowSize(window), zScoreThreshold(zThreshold), currentPosition(0) {}

double MeanReversionStrategy::calculateMean() const {
    if (priceHistory.empty()) return 0.0;
    double sum = std::accumulate(priceHistory.begin(), priceHistory.end(), 0.0);
    return sum / priceHistory.size();
}

double MeanReversionStrategy::calculateStdDev(double mean) const {
    if (priceHistory.size() < 2) return 0.0;
    double varianceSum = 0.0;
    for (double price : priceHistory) {
        varianceSum += (price - mean) * (price - mean);
    }
    return std::sqrt(varianceSum / priceHistory.size());
}

void MeanReversionStrategy::onEvent(const MarketTickEvent &tick, const OrderBookManager &orderBook) {
    pendingSignal.clear();

    // 1. Calculate the current mid-price
    double midPrice = (tick.ask + tick.bid) / 2.0;

    // 2. Update our rolling window memory
    priceHistory.push_back(midPrice);
    if (priceHistory.size() > windowSize) {
        priceHistory.pop_front(); // Remove the oldest price
    }

    // 3. We need a full window before we start trading
    if (priceHistory.size() < windowSize) {
        return;
    }

    // 4. Calculate Alpha (The Z-Score)
    double mean = calculateMean();
    double stdDev = calculateStdDev(mean);

    // 5. Prevent division by zero if price is perfectly flat
    if (stdDev == 0) return;

    // 6. Generate Signals based on statistical anomalies
    double zScore = (midPrice - mean) / stdDev;

    if (currentPosition == 0) {
        // We are FLAT. Look for entry signals
        if (zScore < -zScoreThreshold) {
            // Price is unusually low compared to recent history. Expect a bounce up.
            std::cout << "[MeanReversion] Z-Score " << zScore << " detected. Emitting BUY.\n";
            pendingSignal.push_back(TradeSignalEvent(tick.symbol, "BUY", 1.0));
            currentPosition = 1; // We are now LONG
        } else if (zScore > zScoreThreshold) {
            // Price is unusually high. Expect a drop down.
            std::cout << "[MeanReversion] Z-Score " << zScore << " detected. Emitting SELL.\n";
            pendingSignal.push_back(TradeSignalEvent(tick.symbol, "SELL", 1.0));
            currentPosition = -1; // We are now SHORT
        }
    } else if (currentPosition == 1) {
        // We are LONG. Look for Exit signal (Price reverts up to the mean).
        if (zScore >= 0.0) {
            std::cout << "[MeanReversion] Reverted to Mean (Z=" << zScore << "). Emitting SELL (Exit Long).\n";
            pendingSignal.push_back(TradeSignalEvent(tick.symbol, "SELL", 1.0));
            currentPosition = 0; // We are FLAT again
        }
    } else if (currentPosition == -1) {
        // We are SHORT. Look for Exit signal (Price reverts down to the mean).
        if (zScore <= 0.0) {
            std::cout << "[MeanReversion] Reverted to Mean (Z=" << zScore << "). Emitting BUY (Exit Short).\n";
            pendingSignal.push_back(TradeSignalEvent(tick.symbol, "BUY", 1.0));
            currentPosition = 0; // We are FLAT again
        }
    }

}

std::vector<TradeSignalEvent> MeanReversionStrategy::generateSignal() {
    return pendingSignal;
}
