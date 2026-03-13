#pragma once
#include <string>
#include <fstream>
#include "event/IEventListener.h"

class TradeRecorder : public IEventListener {
    private:
        std::ofstream logFile;

    public:
        TradeRecorder(const std::string &path);
        ~TradeRecorder();

        void onEvent(const Event &event) override;
};