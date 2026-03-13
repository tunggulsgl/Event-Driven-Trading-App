#pragma once
#include "Event.h"

class IEventListener {
    public:
        virtual ~IEventListener() = default;

        // The single entry point for any incoming event
        virtual void onEvent(const Event &event) = 0;
};