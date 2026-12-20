#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/YieldMonitor/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Processor.hpp"

#include <algorithm>

namespace Simulation::YieldMonitor {

// Linux XP2 RVA 0x2c66940
GameCore::YieldMonitor::Instance& EditInstance(Context& game) { return game.monitor; }

void Context::Send(Hash hash, const Event& data) {
    for (auto binding : monitor.bindings)
        if (binding.hash == hash) (monitor.*binding.handler)(data);
}

}

namespace GameCore::YieldMonitor {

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
    // Linux XP2 RVA 0x2c66950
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
    for (Simulation::YieldMonitor::Hash i = 0; i < count; ++i) {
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
    for (Simulation::YieldMonitor::Hash i = 0; i < count; ++i) {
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
Instance::TradeYieldsKey::TradeYieldsKey(Simulation::YieldMonitor::CityID from, Simulation::YieldMonitor::CityID to) : origin(from), destination(to) {}

// Linux XP2 RVA 0x2c67660
bool Instance::TradeYieldsKey::operator<(const TradeYieldsKey& rhs) const {
    const auto bits = [](Simulation::YieldMonitor::CityID key) {
        return GameCore::Player::ComponentID{GameCore::PlayerTypes(key.owner), key.id, GameCore::Player::ComponentID::CITY}.GetBits();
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
    trade.IterateRoutes([this](const GameCore::Trade::Route& route) { OnTradeRouteAdded(route); });
}

// Linux XP2 RVA 0x2c66740
void Instance::OnTradeRouteAdded(const GameCore::Trade::Route& route) {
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
    // Linux XP2 RVA 0x2c66a30
    const auto visit = [this](const GameCore::Trade::Route& route) {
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
    };
    trade.IterateRoutes(visit);
}

// Linux XP2 RVA 0x2c66450
void Instance::OnTradeRouteActivityChanged(const Simulation::YieldMonitor::Event& event) {
    const TradeYieldsKey key{event.origin, event.destination};
    const auto row = std::lower_bound(trade_yields.begin(), trade_yields.end(), key);
    if (row == trade_yields.end() || *row != key) {
        if (const auto* route = trade.GetRoute(key.origin, key.destination)) OnTradeRouteAdded(*route);
    } else {
        trade_yields.erase(row);
    }
}

// Linux XP2 RVA 0x2c66430
void Instance::OnMessagesProcessed(const Simulation::YieldMonitor::Event&) {
    if (!turns.GetActiveHumanPlayerCount()) return;
    CheckForPlotYieldChanges();
    CheckForTradeYieldChanges();
}

// Linux XP2 RVA 0x2c665a0
void Instance::OnTunerRequestUpdate(const Simulation::YieldMonitor::Event& event) {
    if (event.request && event.request != 0xd9a34c75) return;
    CheckForPlotYieldChanges();
    CheckForTradeYieldChanges();
}

// Linux XP2 RVA 0x2c665d0
void Instance::OnRandomEventOccurred(const Simulation::YieldMonitor::Event&) {
    CheckForPlotYieldChanges();
    CheckForTradeYieldChanges();
}

// XP2 pending 0x2c66bc0
void Instance::Construct() {
    /* XP2 assembly
    0x2c66bc0: xorps  xmm0,xmm0
    0x2c66bc3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2c66bc7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2c66bcb: movups XMMWORD PTR [rdi],xmm0
    0x2c66bce: ret
    */
    ::xp2::unimplemented(0x2c66bc0);
}

// XP2 pending 0x2c66bd0
void Instance::Destruct() {
    /* XP2 assembly
    0x2c66bd0: push   rbx
    0x2c66bd1: mov    rbx,rdi
    0x2c66bd4: lea    rdi,[rbx+0x18]
    0x2c66bd8: call   1f72cd0 <std::__1::__vector_base<GameCore::YieldMonitor::Instance::TradeYields, std::__1::allocator<GameCore::YieldMonitor::Instance::TradeYields> >::~__vector_base()@plt>
    0x2c66bdd: mov    rdi,rbx
    0x2c66be0: pop    rbx
    0x2c66be1: jmp    1f9abc0 <std::__1::__vector_base<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, std::__1::allocator<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> > >::~__vector_base()@plt>
    */
    ::xp2::unimplemented(0x2c66bd0);
}

// Linux XP2 RVA 0x2c671b0
Instance::TradeYieldsKey::TradeYieldsKey() : origin(Simulation::Trade::no_city), destination(Simulation::Trade::no_city) {}

Instance::TradeYields::TradeYields(TradeYieldsKey key, Simulation::Trade::Amounts from, Simulation::Trade::Amounts to)
    : TradeYieldsKey(key), origin_yields(std::move(from)), destination_yields(std::move(to)) {}

} // namespace GameCore::YieldMonitor
