#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Cache/City/Trade.hpp"
#include "GameCore/Cache/City/EventStream/Entry.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/City/Trade.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Trade/Route.hpp"

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x2720bc0
Trade::Values::Values() {
    m_kVariants.m_bActiveTradingPosts.fill(false);
    m_kVariants.m_bInactiveTradingPosts.fill(false);
}

// Linux XP2 RVA 0x2720c30
Trade::Trade(GameCore::Cache::City::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x2720e60
void Trade::Update(const GameCore::Cache::City::EventStream::Entry & kEventData) {
    if (kEventData.m_kTrade.m_eCommand == EventStream::Command::UPDATE)
        m_kValues = kEventData.m_kTrade.m_kValues;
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

} // namespace GameCore::Cache::City

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x2720c40
void Trade::Initialize(const GameCore::City::Trade * pkCityTrade, bool bInitailizeChildObjects) {
    m_kValues.m_kVariants.m_bActiveTradingPosts.fill(false);
    Fill(pkCityTrade, m_kValues);
}

// Linux XP2 RVA 0x2720de0
void Trade::Update(const GameCore::City::Trade * pkCityTrade, bool bUpdateChildObjects, bool bSyncCheck) {
    if (bSyncCheck) Check(pkCityTrade, m_kValues);
    Fill(pkCityTrade, m_kValues);
}

// Linux XP2 RVA 0x2721000
void Trade::GetOutgoingRoutes(GameCore::Cache::City::Trade::RoutesVector & kRoutes) const {
    kRoutes = m_kValues.m_kOutgoingRoutes;
}

// Linux XP2 RVA 0x2721020
void Trade::GetIncomingRoutes(GameCore::Cache::City::Trade::RoutesVector & kRoutes) const {
    kRoutes = m_kValues.m_kIncomingRoutes;
}

// Linux XP2 RVA 0x2720e10
void Trade::Check(const GameCore::City::Trade * pkCityTrade, const GameCore::Cache::City::Trade::Values & kValues) {
    Values scratch;
    Fill(pkCityTrade, scratch);
}

} // namespace GameCore::Cache::City
