#pragma once

#include "c6/trade.hpp"

namespace c6 {
class Processor;
namespace plot_yield { struct Rules; }
}

namespace c6::yield_monitor {

using trade::CityID;
using Hash = std::uint32_t;

struct Event {
    Hash request = 0;
    CityID origin = trade::no_city, destination = trade::no_city;
};

struct Instance;
struct Binding {
    Hash hash;
    void (Instance::*handler)(const Event&);
    void (*cache)();
};

struct Instance {
    struct TradeYieldsKey {
        CityID origin, destination;
        TradeYieldsKey(CityID from, CityID to);
        bool operator<(const TradeYieldsKey&) const;
        bool operator!=(const TradeYieldsKey&) const;
    };
    struct TradeYields : TradeYieldsKey {
        trade::Amounts origin_yields{}, destination_yields{};
    };

    const plot_yield::Rules& terrain;
    trade::Manager& trade;
    const Processor& turns;
    std::vector<std::vector<std::int32_t>> plot_yields{};
    std::vector<TradeYields> trade_yields{};
    std::vector<Binding> bindings{};
    std::function<void(Hash, PlotCoord)> report_plot{};
    std::function<void(Hash)> report_all{};
    std::function<void(Hash, CityID, CityID)> report_trade{};

    void Initialize();
    void Uninitialize();
    void RegisterEvents();
    void InitializePlotYields();
    void InitializeTradeYields();
    void OnTradeRouteAdded(const trade::Route&);
    void CheckForPlotYieldChanges();
    void CheckForTradeYieldChanges();
    void OnMessagesProcessed(const Event&);
    void OnTradeRouteActivityChanged(const Event&);
    void OnTunerRequestUpdate(const Event&);
    void OnRandomEventOccurred(const Event&);
};

// Each simulation has its own global instance and event delivery.
struct Context {
    Instance monitor;
    void Send(Hash hash, const Event& data = {});
};
[[nodiscard]] Instance& EditInstance(Context&);

} // namespace c6::yield_monitor

#if 0 // XP2 scaffold
// GameCore::YieldMonitor::Instance
namespace GameCore::YieldMonitor {
class Instance {
public:
    // XP2 declaration 0x2c66bc0
    Instance();
    // XP2 declaration 0x2c66bd0
    ~Instance();
private:
    // No separate body
    Instance(const GameCore::YieldMonitor::Instance &);
    // No separate body
    const GameCore::YieldMonitor::Instance & operator=(const GameCore::YieldMonitor::Instance &);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::YieldMonitor::Instance::TradeYields
namespace GameCore::YieldMonitor {
struct Instance::TradeYields : public GameCore::YieldMonitor::Instance::TradeYieldsKey {
public:
    // XP2 declaration 0x2c66d80
    TradeYields();
    // XP2 declaration 0x2c67030
    ~TradeYields();
    // XP2 declaration 0x2c67770
    GameCore::YieldMonitor::Instance::TradeYields & operator=(const GameCore::YieldMonitor::Instance::TradeYields &);
    // XP2 declaration 0x2c67980
    TradeYields(const GameCore::YieldMonitor::Instance::TradeYields &);
    // XP2 declaration 0x2c67a00
    TradeYields(GameCore::YieldMonitor::Instance::TradeYields &&);
    // XP2 declaration 0x2c67a80
    GameCore::YieldMonitor::Instance::TradeYields & operator=(GameCore::YieldMonitor::Instance::TradeYields &&);
    GameCore::YieldIndexList<GameCore::FixedPoint> m_axOriginYields;  // offset 0x10
    GameCore::YieldIndexList<GameCore::FixedPoint> m_axDestinationYields;  // offset 0x30
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::YieldMonitor::Instance::TradeYieldsKey
namespace GameCore::YieldMonitor {
struct Instance::TradeYieldsKey {
public:
    // XP2 declaration 0x2c679d0
    TradeYieldsKey(const GameCore::YieldMonitor::Instance::TradeYieldsKey &);
    // XP2 declaration 0x2c67a50
    TradeYieldsKey(GameCore::YieldMonitor::Instance::TradeYieldsKey &&);
    // XP2 declaration 0x2c67ac0
    GameCore::YieldMonitor::Instance::TradeYieldsKey & operator=(GameCore::YieldMonitor::Instance::TradeYieldsKey &&);
    // XP2 declaration 0x2c67af0
    GameCore::YieldMonitor::Instance::TradeYieldsKey & operator=(const GameCore::YieldMonitor::Instance::TradeYieldsKey &);
    // XP2 declaration 0x2c671b0
    TradeYieldsKey();
    GameCore::Player::CityID m_Origin;  // offset 0x0
    GameCore::Player::CityID m_Destination;  // offset 0x8
    // No separate body
    const bool operator==(const GameCore::YieldMonitor::Instance::TradeYieldsKey &) const;
};
}
#endif // XP2 scaffold
