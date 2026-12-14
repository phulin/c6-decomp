#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Player/Trade.hpp"

#include <utility>

namespace GameCore::Phase { class Processor; }
namespace GameCore::Map::Improvement { struct Yields; }

namespace Simulation::YieldMonitor {

using Trade::CityID;
using Hash = std::uint32_t;

struct Event {
    Hash request = 0;
    CityID origin = Trade::no_city, destination = Trade::no_city;
};

}

namespace GameCore::YieldMonitor { struct Instance; }

namespace Simulation::YieldMonitor {
struct Binding {
    Hash hash;
    void (GameCore::YieldMonitor::Instance::*handler)(const Event&);
    void (*cache)();
};

}

namespace GameCore::YieldMonitor {

struct Instance {
    struct TradeYieldsKey {
        Simulation::YieldMonitor::CityID origin, destination;
        // Linux XP2 RVA 0x2c671b0
        TradeYieldsKey() : origin(Simulation::Trade::no_city), destination(Simulation::Trade::no_city) {}
        // Linux XP2 RVA 0x2c679d0
        TradeYieldsKey(const TradeYieldsKey&) = default;
        // Linux XP2 RVA 0x2c67a50
        TradeYieldsKey(TradeYieldsKey&&) noexcept = default;
        // Linux XP2 RVA 0x2c67af0
        TradeYieldsKey& operator=(const TradeYieldsKey&) = default;
        // Linux XP2 RVA 0x2c67ac0
        TradeYieldsKey& operator=(TradeYieldsKey&&) noexcept = default;
        TradeYieldsKey(Simulation::YieldMonitor::CityID from, Simulation::YieldMonitor::CityID to);
        bool operator<(const TradeYieldsKey&) const;
        bool operator!=(const TradeYieldsKey&) const;
    };
    struct TradeYields : TradeYieldsKey {
        Simulation::Trade::Amounts origin_yields{}, destination_yields{};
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
        TradeYields(TradeYieldsKey key, Simulation::Trade::Amounts from = {}, Simulation::Trade::Amounts to = {})
            : TradeYieldsKey(key), origin_yields(std::move(from)), destination_yields(std::move(to)) {}
    };

    const GameCore::Map::Improvement::Yields& terrain;
    GameCore::Trade::Manager& trade;
    const GameCore::Phase::Processor& turns;
    std::vector<std::vector<std::int32_t>> plot_yields{};
    std::vector<TradeYields> trade_yields{};
    std::vector<Simulation::YieldMonitor::Binding> bindings{};
    std::function<void(Simulation::YieldMonitor::Hash, Simulation::PlotCoord)> report_plot{};
    std::function<void(Simulation::YieldMonitor::Hash)> report_all{};
    std::function<void(Simulation::YieldMonitor::Hash, Simulation::YieldMonitor::CityID, Simulation::YieldMonitor::CityID)> report_trade{};

    void Initialize();
    void Uninitialize();
    void RegisterEvents();
    void InitializePlotYields();
    void InitializeTradeYields();
    void OnTradeRouteAdded(const GameCore::Trade::Route&);
    void CheckForPlotYieldChanges();
    void CheckForTradeYieldChanges();
    void OnMessagesProcessed(const Simulation::YieldMonitor::Event&);
    void OnTradeRouteActivityChanged(const Simulation::YieldMonitor::Event&);
    void OnTunerRequestUpdate(const Simulation::YieldMonitor::Event&);
    void OnRandomEventOccurred(const Simulation::YieldMonitor::Event&);

public:
    // XP2 declaration 0x2c66bc0
    static void Construct();
    // XP2 declaration 0x2c66bd0
    void Destruct();
};

} // namespace GameCore::YieldMonitor

namespace Simulation::YieldMonitor {

// Each simulation has its own global instance and event delivery.
struct Context {
    GameCore::YieldMonitor::Instance monitor;
    void Send(Hash hash, const Event& data = {});
};
[[nodiscard]] GameCore::YieldMonitor::Instance& EditInstance(Context&);

} // namespace Simulation::YieldMonitor
