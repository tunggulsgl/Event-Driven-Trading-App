#include "../include/analytics/TradeRecorder.h"
#include <iostream>

TradeRecorder::TradeRecorder(const std::string &path) {
    // Open the file in "trunc" mode (overwrites the file every time you run a new backtest)
    logFile.open(path, std::ios::out | std::ios::trunc);

    if (logFile.is_open()) {
        // Write the CSV header row
        logFile << "OrderID,Symbol,Side,Quantity,FillPrice\n";
        std::cout << "[TradeRecorder] Initialized. Logging trades to: " << path << "\n";
    } else {
        std::cerr << "[TradeRecorder] ERROR: Could not open " << path << " for writing.\n";
    }
}

TradeRecorder::~TradeRecorder() {
    if (logFile.is_open()) {
        logFile.close();
        std::cout << "[TradeRecorder] Log file saved and closed successfully.\n";
    }
}

void TradeRecorder::onEvent(const Event &event) {
    if (event.type == EventType::ORDER_FILL) {
        const auto &fill = static_cast<const OrderFillEvent&>(event);

        if (logFile.is_open()) {
            logFile << fill.orderId << ","
                    << fill.symbol << ","
                    << fill.side << ","
                    << fill.quantity << ","
                    << fill.fillPrice << "," << "\n";

            // Flush ensures the data is written to the disk immediately in case of a crash
            logFile.flush();
        }
    }
}
