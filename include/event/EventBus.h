#pragma once
#include <unordered_map>
#include <vector>
#include "Event.h"
#include "IEventListener.h"

class EventBus {
    private:
        // Maps an EventType to a list of listeners
        std::unordered_map<EventType, std::vector<IEventListener*>> listeners;

    public:
        // Modules call this to say "I want to hear about Market Ticks"
        void subscribe(EventType type, IEventListener *listener);

        // Modules call this to broadcast an event to the whole system
        void publish(const Event &event);
};