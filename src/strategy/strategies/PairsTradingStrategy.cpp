#include "../include/strategy/strategies/PairsTradingStrategy.h"
#include <iostream>

PairsTradingStrategy::PairsTradingStrategy(const std::string &a, const std::string &b, int window, double zThreshold)
    : assetA(a), assetB(b), windowSize(window), zScoreThreshold(zThreshold), currentPosition(0), entryQtyA(0), entryQtyB(0) {}

double PairsTradingStrategy::calculateMean() const {
    if (ratioHistory.empty()) return 0.0;
    double sum = std::accumulate(ratioHistory.begin(), ratioHistory.end(), 0.0);
    return sum / ratioHistory.size();
}

double PairsTradingStrategy::calculateStdDev(double mean) const {
    if (ratioHistory.size() < 2) return 0.0;
    double varianceSum = 0.0;
    for (double ratio : ratioHistory) {
        varianceSum += (ratio - mean) * (ratio - mean);
    }
    return sqrt(varianceSum / ratioHistory.size());
}

void PairsTradingStrategy::onEvent(const MarketTickEvent &tick, const OrderBookManager &orderBook) {
    pendingSignal.clear();

    if (tick.symbol != assetA && tick.symbol != assetB) return;

    // Use the OrderBook to get the CURRENT state of both assets simultaneously!
    MarketState stateA = orderBook.getMarketState(assetA);
    MarketState stateB = orderBook.getMarketState(assetB);

    // If we don't have data for both assets yet, we cannot calculate a ratio
    if (stateA.bestAsk == 0.0 && stateB.bestAsk == 0.0) return;

    double midA = (stateA.bestAsk + stateA.bestBid) / 2.0;
    double midB = (stateB.bestAsk + stateB.bestBid) / 2.0;
    double ratio = midA / midB;

    // Pick a dollar amount we want to expose to each leg of the trade
    double targetNotional = 1000.0;

    // Calculate how many coins equals $1,000 based on CURRENT mid-prices
    double qtyA = targetNotional / midA;
    double qtyB = targetNotional / midB;

    ratioHistory.push_back(ratio);

    if (ratioHistory.size() > windowSize) {
        ratioHistory.pop_front();
    }

    if (ratioHistory.size() < windowSize) return;

    double mean = calculateMean();
    double stdDev = calculateStdDev(mean);
    if (stdDev == 0) return;

    double zScore = (ratio - mean) / stdDev;

    if (currentPosition == 0) {
        if (zScore < -zScoreThreshold) {
            // Save the exact quantities we are entering with!
            entryQtyA = qtyA;
            entryQtyB = qtyB;

            // Ratio crashed: Asset A is undervalued relative to Asset B
            std::cout << "[PairsTrading] Z=" << zScore << ". Long Spread: BUY " << assetA << ", SELL " << assetB << "\n";
            pendingSignal.push_back(TradeSignalEvent(assetA, "BUY", entryQtyA));
            pendingSignal.push_back(TradeSignalEvent(assetB, "SELL", entryQtyB));

            currentPosition = 1;
        } else if (zScore > zScoreThreshold) {
            // Save the exact quantities we are entering with!
            entryQtyA = qtyA;
            entryQtyB = qtyB;

            // Ratio spiked: Asset A is overvalued relative to Asset B
            std::cout << "[PairsTrading] Z=" << zScore << ". Short Spread: SELL " << assetA << ", BUY " << assetB << "\n";
            pendingSignal.push_back(TradeSignalEvent(assetA, "SELL", entryQtyA));
            pendingSignal.push_back(TradeSignalEvent(assetB, "BUY", entryQtyB));

            currentPosition = -1;
        }
    } else if (currentPosition == 1 && zScore >= 0.0) {
        // Exit Long Spread
        std::cout << "[PairsTrading] Mean Reversion. Exiting Spread.\n";
        pendingSignal.push_back(TradeSignalEvent(assetA, "SELL", entryQtyA));
        pendingSignal.push_back(TradeSignalEvent(assetB, "BUY", entryQtyB));

        currentPosition = 0;
    } else if (currentPosition == -1 && zScore <= 0.0) {
        // Exit Short Spread
        std::cout << "[PairsTrading] Mean Reversion. Exiting Spread.\n";
        pendingSignal.push_back(TradeSignalEvent(assetA, "BUY", entryQtyA));
        pendingSignal.push_back(TradeSignalEvent(assetB, "SELL", entryQtyB));

        currentPosition = 0;
    }
}

std::vector<TradeSignalEvent> PairsTradingStrategy::generateSignal() {
    return pendingSignal;
}
