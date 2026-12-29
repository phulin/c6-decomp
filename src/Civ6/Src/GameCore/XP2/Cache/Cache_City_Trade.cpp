#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Trade.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Reconstruction/inc/GameCore/Definitions/GetYieldDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "au/GameCore/Cache/City/Trade.cpp.h"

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

// Linux XP2 RVA 0x2720c80
void Trade::Fill(const GameCore::City::Trade * pkCityTrade, GameCore::Cache::City::Trade::Values & kValues) {
    for (const auto ePlayer : GameCore::Player::Manager::GetInstance().GetWasEverAliveIDs()) {
        kValues.m_kVariants.m_bActiveTradingPosts[static_cast<int>(ePlayer)] = pkCityTrade->HasActiveTradingPost(ePlayer);
        kValues.m_kVariants.m_bInactiveTradingPosts[static_cast<int>(ePlayer)] = pkCityTrade->HasInactiveTradingPost(ePlayer);
    }

    kValues.m_kOutgoingRoutes.clear();
    kValues.m_kOutgoingRoutes.reserve(pkCityTrade->CountOutgoingRoutes());
    // Linux XP2 RVA 0x2721110
    pkCityTrade->IterateOutgoingRoutes([&kValues](const GameCore::Trade::Route & kRoute) {
        auto & kRouteInfo = kValues.m_kOutgoingRoutes.push_back();
        Fill(&kRoute, kRouteInfo);
    });

    kValues.m_kIncomingRoutes.clear();
    kValues.m_kIncomingRoutes.reserve(pkCityTrade->CountIncomingRoutes());
    // Linux XP2 RVA 0x2721200
    pkCityTrade->IterateIncomingRoutes([&kValues](const GameCore::Trade::Route & kRoute) {
        auto & kRouteInfo = kValues.m_kIncomingRoutes.push_back();
        Fill(&kRoute, kRouteInfo);
    });
}

// Linux XP2 RVA 0x2720ec0
void Trade::Fill(const GameCore::Trade::Route * pkRoute, GameCore::CityTrade::Reflection::CityRouteInfo1 & kValues) {
    kValues.m_kOriginCity = pkRoute->GetOriginCity();
    kValues.m_kDestinationCity = pkRoute->GetDestinationCity();
    kValues.m_kTraderUnit = pkRoute->m_kTraderUnit;

    const int iYieldCount = GameCore::Definitions::GetYieldDefinitions().GetCount();
    kValues.m_axOriginYields.resize(iYieldCount);
    kValues.m_axDestinationYields.resize(iYieldCount);
    for (int iYield = 0; iYield != iYieldCount; ++iYield) {
        const auto eYield = static_cast<GameCore::YieldTypes>(iYield);
        kValues.m_axOriginYields[iYield] = pkRoute->GetOriginYieldAmount(eYield);
        kValues.m_axDestinationYields[iYield] = pkRoute->GetDestinationYieldAmount(eYield);
    }
}

// Linux XP2 RVA 0x2720e10
void Trade::Check(const GameCore::City::Trade * pkCityTrade, const GameCore::Cache::City::Trade::Values & kValues) {
    Values scratch;
    Fill(pkCityTrade, scratch);
}

} // namespace GameCore::Cache::City
