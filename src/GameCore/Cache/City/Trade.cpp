#include "GameCore/Cache/City/Trade.hpp"
#include "GameCore/Cache/City/EventStream/Entry.hpp"

#include "GameCore/Player/Trade.hpp"
#include "GameCore/Game/Initialization.hpp"

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x2720c30
Trade::Trade(GameCore::Cache::City::Instance * pkParent) : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x2720c40
void Trade::Initialize(const GameCore::City::Trade* city, bool, GameCore::Trade::Manager& trade, const Simulation::Initialization::Initializer& players) {
    m_kValues.m_kVariants.m_bActiveTradingPosts.fill(false);
    Fill(city, m_kValues, trade, players);
}

// Linux XP2 RVA 0x2720c80
void Trade::Fill(const GameCore::City::Trade* city, Values& values, GameCore::Trade::Manager& trade, const Simulation::Initialization::Initializer& players) {
    for (const auto id : players.GetWasEverAliveIDs()) {
        values.m_kVariants.m_bActiveTradingPosts[id] = city->HasActiveTradingPost(id, trade);
        values.m_kVariants.m_bInactiveTradingPosts[id] = city->HasInactiveTradingPost(id, trade);
    }
    values.m_kOutgoingRoutes.clear();
    values.m_kOutgoingRoutes.reserve(city->CountOutgoingRoutes(&trade));
    city->IterateOutgoingRoutes(&trade, [&](const GameCore::Trade::Route& route) {
        Fill(&route, values.m_kOutgoingRoutes.push_back(), trade);
    });
    values.m_kIncomingRoutes.clear();
    values.m_kIncomingRoutes.reserve(city->CountIncomingRoutes(&trade));
    city->IterateIncomingRoutes(&trade, [&](const GameCore::Trade::Route& route) {
        Fill(&route, values.m_kIncomingRoutes.push_back(), trade);
    });
}

// Linux XP2 RVA 0x2720de0
void Trade::Update(const GameCore::City::Trade* city, bool, bool syncCheck, GameCore::Trade::Manager& trade, const Simulation::Initialization::Initializer& players) {
    if (syncCheck) Check(city, m_kValues, trade, players);
    Fill(city, m_kValues, trade, players);
}

// Linux XP2 RVA 0x2720e10
void Trade::Check(const GameCore::City::Trade* city, const Values&, GameCore::Trade::Manager& trade, const Simulation::Initialization::Initializer& players) {
    Values scratch;
    Fill(city, scratch, trade, players);
}

// Linux XP2 RVA 0x2720e60
void Trade::Update(const GameCore::Cache::City::EventStream::Entry & kEventData) {
    if (kEventData.m_kTrade.m_eCommand == EventStream::Command::UPDATE)
        m_kValues = kEventData.m_kTrade.m_kValues;
}

// Linux XP2 RVA 0x2720ec0
void Trade::Fill(const GameCore::Trade::Route* route, GameCore::CityTrade::Reflection::CityRouteInfo1& values, GameCore::Trade::Manager& trade) {
    const auto origin = route->GetOriginCity();
    values.m_kOriginCity = {PlayerTypes(origin.owner), origin.id};
    const auto destination = route->GetDestinationCity();
    values.m_kDestinationCity = {PlayerTypes(destination.owner), destination.id};
    const GameCore::Player::UnitID trader{PlayerTypes(route->trader.owner), route->trader.id};
    values.m_kTraderUnit = trader;
    const auto count = trade.yield_count;
    values.m_axOriginYields.resize(count);
    values.m_axDestinationYields.resize(count);
    for (int i = 0; i < count; ++i) {
        values.m_axOriginYields[i] = FixedPointT<8>{route->GetOriginYieldAmount(trade, i)};
        values.m_axDestinationYields[i] = FixedPointT<8>{route->GetDestinationYieldAmount(trade, i)};
    }
}

// Linux XP2 RVA 0x2720fb0
GameCore::Cache::City::Instance * Trade::GetCity() const {
    return m_pkParent;
}

// Linux XP2 RVA 0x2720fc0
bool Trade::HasActiveTradingPost(GameCore::PlayerTypes ePlayer) const {
    return m_kValues.m_kVariants.m_bActiveTradingPosts[static_cast<int>(ePlayer)];
}

// Linux XP2 RVA 0x2720fe0
bool Trade::HasInactiveTradingPost(GameCore::PlayerTypes ePlayer) const {
    return m_kValues.m_kVariants.m_bInactiveTradingPosts[static_cast<int>(ePlayer)];
}

// Linux XP2 RVA 0x2721000
void Trade::GetOutgoingRoutes(Trade::RoutesVector & kRoutes) const {
    kRoutes = m_kValues.m_kOutgoingRoutes;
}

// Linux XP2 RVA 0x2721020
void Trade::GetIncomingRoutes(Trade::RoutesVector & kRoutes) const {
    kRoutes = m_kValues.m_kIncomingRoutes;
}

// Linux XP2 RVA 0x2720bc0
Trade::Values::Values() {
    m_kVariants.m_bActiveTradingPosts.fill(false);
    m_kVariants.m_bInactiveTradingPosts.fill(false);
}

} // namespace GameCore::Cache::City
