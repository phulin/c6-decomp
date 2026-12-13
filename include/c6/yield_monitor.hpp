#pragma once

#include "c6/trade.hpp"

#include <utility>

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
        // Linux XP2 RVA 0x2c671b0
        TradeYieldsKey() : origin(trade::no_city), destination(trade::no_city) {}
        // Linux XP2 RVA 0x2c679d0
        TradeYieldsKey(const TradeYieldsKey&) = default;
        // Linux XP2 RVA 0x2c67a50
        TradeYieldsKey(TradeYieldsKey&&) noexcept = default;
        // Linux XP2 RVA 0x2c67af0
        TradeYieldsKey& operator=(const TradeYieldsKey&) = default;
        // Linux XP2 RVA 0x2c67ac0
        TradeYieldsKey& operator=(TradeYieldsKey&&) noexcept = default;
        TradeYieldsKey(CityID from, CityID to);
        bool operator<(const TradeYieldsKey&) const;
        bool operator!=(const TradeYieldsKey&) const;
    };
    struct TradeYields : TradeYieldsKey {
        trade::Amounts origin_yields{}, destination_yields{};
        // Linux XP2 RVA 0x2c66d80
        TradeYields() = default;
        // Linux XP2 RVA 0x2c67980
        TradeYields(const TradeYields&) = default;
        // Linux XP2 RVA 0x2c67a00
        TradeYields(TradeYields&&) noexcept = default;
        // Linux XP2 RVA 0x2c67770
        TradeYields& operator=(const TradeYields&) = default;
        // Linux XP2 RVA 0x2c67a80
        TradeYields& operator=(TradeYields&&) noexcept = default;
        // Linux XP2 RVA 0x2c67030
        ~TradeYields() = default;
        TradeYields(TradeYieldsKey key, trade::Amounts from = {}, trade::Amounts to = {})
            : TradeYieldsKey(key), origin_yields(std::move(from)), destination_yields(std::move(to)) {}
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
    GameCore::Player::CityID m_Origin;  // offset 0x0
    GameCore::Player::CityID m_Destination;  // offset 0x8
    // No separate body
    const bool operator==(const GameCore::YieldMonitor::Instance::TradeYieldsKey &) const;
};
}
#endif // XP2 scaffold
