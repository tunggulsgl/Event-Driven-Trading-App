#pragma once
#include "../event/IEventListener.h"
#include "../event/EventBus.h"
#include <string>

class KdbRecorder : public IEventListener {
private:
    EventBus* eventBus;
    std::string host;
    int port;
    bool connected;
    
    // NOTE: Next week, we will add the actual KDB+ connection handle here!
    // int kdbHandle; 

public:
    KdbRecorder(EventBus* bus, const std::string& h = "localhost", int p = 5000);
    ~KdbRecorder();

    void connect();
    void onEvent(const Event& event) override;
};