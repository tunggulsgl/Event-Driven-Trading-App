#pragma once
#include "marketdata/MarketTick.h"

class IMarketDataListener {
    public:
        virtual ~IMarketDataListener() = default;
        virtual void onMarketTick(const quant::MarketTick &tick) = 0;
};