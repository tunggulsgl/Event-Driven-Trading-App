#include "../include/event/EventBus.h"

void EventBus::subscribe(EventType type, IEventListener *listener) {
    listeners[type].push_back(listener);
}

void EventBus::publish(const Event &event) {
    auto it = listeners.find(event.type);
    if (it != listeners.end()) {
        for (auto *listener : it->second) {
            listener->onEvent(event);
        }
    }
}

