#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Player/Trade.hpp"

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

public:
    // XP2 declaration 0x2c66bc0
    static void Construct();
    // XP2 declaration 0x2c66bd0
    void Destruct();
};

// Each simulation has its own global instance and event delivery.
struct Context {
    Instance monitor;
    void Send(Hash hash, const Event& data = {});
};
[[nodiscard]] Instance& EditInstance(Context&);

} // namespace c6::yield_monitor
