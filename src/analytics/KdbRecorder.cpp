#include "../../include/analytics/KdbRecorder.h"
#include <iostream>

// KDB+ requires this macro before importing its header
#define KXVER 3
#include "../../include/analytics/k.h"

KdbRecorder::KdbRecorder(EventBus* bus, const std::string& h, int p) 
    : eventBus(bus), host(h), port(p), connected(false) {}

KdbRecorder::~KdbRecorder() {
    if (connected) {
        std::cout << "[KdbRecorder] Closing KDB+ socket connection.\n";
        // Next week we will cleanly close the handle, but for now we let the OS clean it up 
        // to avoid storing the kdbHandle as a raw integer in the header while testing.
    }
}

void KdbRecorder::connect() {
    std::cout << "[KdbRecorder] Attempting to connect to KDB+ at " << host << ":" << port << "...\n";
    
    // Open the connection to the q server (127.0.0.1 is safer than localhost on Windows)
    int kdbHandle = khp((S)"127.0.0.1", port);
    
    if (kdbHandle > 0) {
        connected = true;
        std::cout << "[KdbRecorder] SUCCESS: Connected to KDB+ Tick Plant.\n";
        
        // We will store the handle as a static variable just for this rapid integration test
        static int handle = kdbHandle;
    } else {
        std::cout << "[KdbRecorder] ERROR: Failed to connect to KDB+. Is the q server running?\n";
    }
}

void KdbRecorder::onEvent(const Event& event) {
    if (!connected) return;

    if (event.type == EventType::ORDER_FILL) {
        const auto& fillEvent = static_cast<const OrderFillEvent&>(event);
        
        // Format the exact q statement
        std::string qQuery = "`trades insert (.z.P; `" + fillEvent.symbol + "; `" 
                             + fillEvent.side + "; " 
                             + std::to_string(fillEvent.quantity) + "; " 
                             + std::to_string(fillEvent.fillPrice) + ")";

        // Re-open handle quickly for the static test (in production, we keep this open globally)
        int kdbHandle = khp((S)"127.0.0.1", port);
        if(kdbHandle > 0) {
            // Send the query asynchronously to KDB+
            // The negative handle makes it async. (K)0 means we pass no extra arguments.
            k(-kdbHandle, (S)qQuery.c_str(), (K)0);
            kclose(kdbHandle);
            std::cout << "[KDB+ RECORDER] Pushed trade to in-memory database.\n";
        }
    }
}