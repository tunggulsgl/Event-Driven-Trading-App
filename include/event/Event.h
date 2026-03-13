#pragma once
#include <string>

// Define all possible event types in the system
enum class EventType {
    MARKET_TICK,
    TRADE_SIGNAL,
    ORDER_EXECUTION,
    ORDER_FILL
};

// Base Event struct
struct Event {
    EventType type;
    virtual ~Event() = default;

    protected:
    Event(EventType t) : type(t) {}
};

// Example of a specific event: MarketTick
struct MarketTickEvent : public Event {
    long long timestamp;
    std::string symbol;
    double bid;
    double ask;

    MarketTickEvent(long long ts, const std::string &sym, double b, double a) :
    Event(EventType::MARKET_TICK), timestamp(ts), symbol(sym), bid(b), ask(a) {}
};

struct TradeSignalEvent : public Event {
    std::string symbol;
    std::string side;
    double quantity;

    TradeSignalEvent(const std::string &sym, const std::string &s, double qty) :
    Event(EventType::TRADE_SIGNAL), symbol(sym), side(s), quantity(qty) {}
};

struct OrderExecutionEvent : public Event {
    std::string symbol;
    std::string side;
    double quantity;

    OrderExecutionEvent(const std::string &sym, const std::string &s, double qty) :
    Event(EventType::ORDER_EXECUTION), symbol(sym), side(s), quantity(qty) {}
};

struct OrderFillEvent : public Event {
    int orderId;
    std::string symbol;
    std::string side;
    double quantity;
    double fillPrice; // The actual price we got from the exchange

    OrderFillEvent(int id, const std::string &sym, const std::string &s, double qty, double price) :
    Event(EventType::ORDER_FILL), orderId(id), symbol(sym), side(s), quantity(qty) , fillPrice(price){}
};



