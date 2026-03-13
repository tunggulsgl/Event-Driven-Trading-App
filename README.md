# Event-Driven C++ Quantitative Trading Engine

A high-frequency trading (HFT) simulation engine built in modern C++20. This system utilizes a fully decoupled event-driven architecture to ingest live WebSocket market data, generate statistical alpha, manage risk, simulate network-latency executions, and persist trade data in real-time to a KDB+ time-series database.

## 🏗 Architecture Overview

The core of this system is built on an **Event-Driven Architecture (EDA)**. Instead of tightly coupled object method calls, modules communicate asynchronously by publishing and subscribing to a central `EventBus`.

### System Components

1. **Live Market Data Feed (`ixwebsocket`):** * Connects securely via TLS (`wss://`) to Kraken's high-frequency `spread` (Top-of-Book) channel.
    * Parses live JSON payloads (`nlohmann/json`) into native C++ structs and publishes `MarketTickEvent` objects to the Event Bus.
2. **Alpha Engine (Mean Reversion):** * Listens for market ticks and calculates a rolling Z-Score.
    * Emits `OrderSignalEvent` objects when statistical anomalies exceed configured thresholds.
3. **Risk Manager:** * Intercepts order signals to enforce position limits and prevent over-leveraging or fat-finger errors before execution routing.
4. **Execution Simulator:** * Models real-world exchange mechanics by queuing approved orders and simulating deterministic network latency (e.g., 50ms) before filling them against the live spread.
5. **Portfolio & PnL Tracker:** * Subscribes to `OrderFillEvent` updates to maintain real-time net inventory and calculate realized/unrealized Profit and Loss.
6. **KDB+ Persistence Layer (`KdbRecorder`):** * Utilizes the native KX C-API (`k.h`, `c.lib`) to open a TCP/IPC socket to an in-memory KDB+ Tick Plant.
    * Streams execution fills asynchronously to the database for ultra-low latency recording.

## 🚀 Architectural Benefits

* **Extreme Decoupling:** Modules are completely completely blind to one another's implementation. You can hot-swap the `LiveMarketDataFeed` for a historical `FileMarketDataFeed` (for backtesting) without altering a single line of the trading strategy or execution logic.
* **Non-Blocking I/O:** The KDB+ recorder utilizes asynchronous, fire-and-forget message passing (`k(-handle, ...)`). This guarantees that database writes will never block the critical path of the main Alpha Engine thread during high-volatility market bursts.
* **Scalability:** New strategies, analytics engines, or database adapters can be added simply by subscribing a new module to the `EventBus`, requiring zero modifications to existing core components.
* **Deterministic Replay:** By capturing and persisting raw events, the system allows for exact state reconstruction and deterministic backtesting of trading strategies against historical tick data.

## 🛠 Tech Stack

* **Language:** C++20
* **Build System:** CMake & vcpkg
* **Networking:** ixwebsocket, OpenSSL
* **Data Parsing:** nlohmann/json
* **Database:** KDB+/q (KX Systems)

## ⚙️ Getting Started

### Prerequisites
* Windows/Linux with a C++20 compatible compiler (MSVC, GCC, Clang).
* [vcpkg](https://github.com/microsoft/vcpkg) for dependency management.
* [KDB+ Personal Edition](https://kx.com/kdb-personal-edition/) installed and running locally.

### KDB+ Database Setup
1. Launch the KDB+ server on port 5000:
   ```bash
   q -p 5000

2. Initialize the trade schema in the q) prompt:
   trades:([] time:`timestamp$(); sym:`symbol$(); side:`symbol$(); qty:`float$(); price:`float$())

3. Build Instructions:
   # Clone the repository
   git clone [https://github.com/yourusername/EventDrivenTradingApp.git](https://github.com/yourusername/EventDrivenTradingApp.git)

   cd EventDrivenTradingApp

   # Build using CMake and vcpkg
   mkdir build && cd build
   cmake .. -DCMAKE_TOOLCHAIN_FILE=[path-to-vcpkg]/scripts/buildsystems/vcpkg.cmake
   cmake --build .
    
   # Run the engine
   ./EvenDrivenTradingApp 