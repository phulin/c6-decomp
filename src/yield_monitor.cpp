#include "c6/yield_monitor.hpp"
#include "c6/plot_yield.hpp"
#include "c6/turn.hpp"

#include <algorithm>

namespace c6::yield_monitor {

// Linux XP2 RVA 0x2c66940
Instance& EditInstance(Context& game) { return game.monitor; }

void Context::Send(Hash hash, const Event& data) {
    for (auto binding : monitor.bindings)
        if (binding.hash == hash) (monitor.*binding.handler)(data);
}

// Linux XP2 RVA 0x2c660d0
void Instance::Initialize() {
    InitializePlotYields();
    InitializeTradeYields();
    RegisterEvents();
}

// Linux XP2 RVA 0x2c663d0
void Instance::Uninitialize() {
    plot_yields.clear();
    plot_yields.shrink_to_fit();
}

// Linux XP2 RVA 0x2c662b0
void Instance::RegisterEvents() {
    const auto ignore = [] {};
    bindings.push_back({0x9ea4c222, &Instance::OnMessagesProcessed, ignore});
    bindings.push_back({0x5d706996, &Instance::OnTradeRouteActivityChanged, ignore});
    bindings.push_back({0x2b5a0873, &Instance::OnTunerRequestUpdate, ignore});
    bindings.push_back({0xe869c8ff, &Instance::OnRandomEventOccurred, ignore});
}

// Linux XP2 RVA 0x2c660f0
void Instance::InitializePlotYields() {
    const auto count = terrain.map.GetPlotCount();
    const auto observer = turns.local_observer;
    plot_yields.resize(count);
    for (Hash i = 0; i < count; ++i) {
        const auto& plot = *terrain.map.GetPlot(i);
        auto& row = plot_yields[i];
        row.assign(terrain.defs.yields.size(), 0);
        for (std::int32_t y = 0; y < std::ssize(row); ++y)
            row[y] = terrain.GetYield(plot, y, observer, false);
    }
}

// Linux XP2 RVA 0x2c665f0
void Instance::CheckForPlotYieldChanges() {
    const auto count = terrain.map.GetPlotCount();
    const auto observer = turns.local_observer;
    bool any = false;
    for (Hash i = 0; i < count; ++i) {
        auto& row = plot_yields.at(i);
        const auto& plot = *terrain.map.GetPlot(i);
        bool changed = false;
        for (std::int32_t y = 0; y < std::ssize(terrain.defs.yields); ++y) {
            const auto amount = terrain.GetYield(plot, y, observer, false);
            if (row.at(y) != amount) {
                row[y] = amount;
                changed = true;
            }
        }
        if (changed) {
            if (report_plot) report_plot(0x1f943311, plot.GetLocation());
            any = true;
        }
    }
    if (any && report_all) report_all(0x8fef0d8e);
}

// Linux XP2 RVA 0x2c67050
Instance::TradeYieldsKey::TradeYieldsKey(CityID from, CityID to) : origin(from), destination(to) {}

// Linux XP2 RVA 0x2c67660
bool Instance::TradeYieldsKey::operator<(const TradeYieldsKey& rhs) const {
    const auto bits = [](CityID key) {
        return NotificationTarget{static_cast<std::int16_t>(key.owner), 2, key.id}.GetBits();
    };
    if (bits(origin) != bits(rhs.origin)) return bits(origin) < bits(rhs.origin);
    return bits(destination) < bits(rhs.destination);
}

// Linux XP2 RVA 0x2c67090
bool Instance::TradeYieldsKey::operator!=(const TradeYieldsKey& rhs) const {
    return origin != rhs.origin || destination != rhs.destination;
}

// Linux XP2 RVA 0x2c661f0
void Instance::InitializeTradeYields() {
    trade_yields.clear();
    trade.IterateRoutes([this](const trade::Route& route) { OnTradeRouteAdded(route); });
}

// Linux XP2 RVA 0x2c66740
void Instance::OnTradeRouteAdded(const trade::Route& route) {
    TradeYields row{{route.GetOriginCity(), route.GetDestinationCity()}};
    row.destination_yields.resize(trade.yield_count);
    row.origin_yields.resize(trade.yield_count);
    for (std::int32_t y = 0; y < trade.yield_count; ++y) {
        row.origin_yields[y] = route.GetOriginYieldAmount(trade, y);
        row.destination_yields[y] = route.GetDestinationYieldAmount(trade, y);
    }
    const auto pos = std::upper_bound(trade_yields.begin(), trade_yields.end(), row);
    trade_yields.insert(pos, row);
}

// Linux XP2 RVA 0x2c668b0
void Instance::CheckForTradeYieldChanges() {
    trade.IterateRoutes([this](const trade::Route& route) {
        const TradeYieldsKey key{route.GetOriginCity(), route.GetDestinationCity()};
        const auto row = std::lower_bound(trade_yields.begin(), trade_yields.end(), key);
        // The XP2 visitor only checks for end, even if the next key differs.
        if (row == trade_yields.end()) return;
        bool changed = false;
        for (std::int32_t y = 0; y < trade.yield_count; ++y) {
            const auto origin = route.GetOriginYieldAmount(trade, y);
            if (row->origin_yields.at(y) != origin) {
                row->origin_yields[y] = origin;
                changed = true;
            }
            const auto destination = route.GetDestinationYieldAmount(trade, y);
            if (row->destination_yields.at(y) != destination) {
                row->destination_yields[y] = destination;
                changed = true;
            }
        }
        if (changed && report_trade)
            report_trade(0x14deda5a, route.GetOriginCity(), route.GetDestinationCity());
    });
}

// Linux XP2 RVA 0x2c66450
void Instance::OnTradeRouteActivityChanged(const Event& event) {
    const TradeYieldsKey key{event.origin, event.destination};
    const auto row = std::lower_bound(trade_yields.begin(), trade_yields.end(), key);
    if (row == trade_yields.end() || *row != key) {
        if (const auto* route = trade.GetRoute(key.origin, key.destination)) OnTradeRouteAdded(*route);
    } else {
        trade_yields.erase(row);
    }
}

// Linux XP2 RVA 0x2c66430
void Instance::OnMessagesProcessed(const Event&) {
    if (!turns.GetActiveHumanPlayerCount()) return;
    CheckForPlotYieldChanges();
    CheckForTradeYieldChanges();
}

// Linux XP2 RVA 0x2c665a0
void Instance::OnTunerRequestUpdate(const Event& event) {
    if (event.request && event.request != 0xd9a34c75) return;
    CheckForPlotYieldChanges();
    CheckForTradeYieldChanges();
}

// Linux XP2 RVA 0x2c665d0
void Instance::OnRandomEventOccurred(const Event&) {
    CheckForPlotYieldChanges();
    CheckForTradeYieldChanges();
}

} // namespace c6::yield_monitor

#if 0 // XP2 scaffold
// GameCore::YieldMonitor::Instance
// XP2 pending 0x2c66bc0
GameCore::YieldMonitor::Instance::Instance() {
    throw "TODO: reconstruct 0x2c66bc0";
}
// XP2 pending 0x2c66bd0
GameCore::YieldMonitor::Instance::~Instance() {
    throw "TODO: reconstruct 0x2c66bd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::YieldMonitor::Instance::TradeYields
// XP2 pending 0x2c66d80
GameCore::YieldMonitor::Instance::TradeYields::TradeYields() {
    throw "TODO: reconstruct 0x2c66d80";
}
// XP2 pending 0x2c67030
GameCore::YieldMonitor::Instance::TradeYields::~TradeYields() {
    throw "TODO: reconstruct 0x2c67030";
}
// XP2 pending 0x2c67770
GameCore::YieldMonitor::Instance::TradeYields & GameCore::YieldMonitor::Instance::TradeYields::operator=(const GameCore::YieldMonitor::Instance::TradeYields &) {
    throw "TODO: reconstruct 0x2c67770";
}
// XP2 pending 0x2c67980
GameCore::YieldMonitor::Instance::TradeYields::TradeYields(const GameCore::YieldMonitor::Instance::TradeYields &) {
    throw "TODO: reconstruct 0x2c67980";
}
// XP2 pending 0x2c67a00
GameCore::YieldMonitor::Instance::TradeYields::TradeYields(GameCore::YieldMonitor::Instance::TradeYields &&) {
    throw "TODO: reconstruct 0x2c67a00";
}
// XP2 pending 0x2c67a80
GameCore::YieldMonitor::Instance::TradeYields & GameCore::YieldMonitor::Instance::TradeYields::operator=(GameCore::YieldMonitor::Instance::TradeYields &&) {
    throw "TODO: reconstruct 0x2c67a80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::YieldMonitor::Instance::TradeYieldsKey
// XP2 pending 0x2c679d0
GameCore::YieldMonitor::Instance::TradeYieldsKey::TradeYieldsKey(const GameCore::YieldMonitor::Instance::TradeYieldsKey &) {
    throw "TODO: reconstruct 0x2c679d0";
}
// XP2 pending 0x2c67a50
GameCore::YieldMonitor::Instance::TradeYieldsKey::TradeYieldsKey(GameCore::YieldMonitor::Instance::TradeYieldsKey &&) {
    throw "TODO: reconstruct 0x2c67a50";
}
// XP2 pending 0x2c67ac0
GameCore::YieldMonitor::Instance::TradeYieldsKey & GameCore::YieldMonitor::Instance::TradeYieldsKey::operator=(GameCore::YieldMonitor::Instance::TradeYieldsKey &&) {
    throw "TODO: reconstruct 0x2c67ac0";
}
// XP2 pending 0x2c67af0
GameCore::YieldMonitor::Instance::TradeYieldsKey & GameCore::YieldMonitor::Instance::TradeYieldsKey::operator=(const GameCore::YieldMonitor::Instance::TradeYieldsKey &) {
    throw "TODO: reconstruct 0x2c67af0";
}
// XP2 pending 0x2c671b0
GameCore::YieldMonitor::Instance::TradeYieldsKey::TradeYieldsKey() {
    throw "TODO: reconstruct 0x2c671b0";
}
#endif // XP2 scaffold
