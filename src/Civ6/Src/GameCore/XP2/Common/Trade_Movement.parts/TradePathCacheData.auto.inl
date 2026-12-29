#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Trade_Movement.parts/TradePathCacheData.hpp"
inline GameCore::PlayerTypes GameCore::Trade::TradePathCacheData::GetOwner() const { return m_ePlayerID; }
inline bool GameCore::Trade::TradePathCacheData::GetOwnerIsMajor() const { return m_bOwnerIsMajor; }
inline bool GameCore::Trade::TradePathCacheData::IsWaterRouteAllowed() const { return m_bWaterRouteAllowed; }
inline bool GameCore::Trade::TradePathCacheData::IsLandRouteAllowed() const { return m_bLandRouteAllowed; }
inline GameCore::RouteTypes GameCore::Trade::TradePathCacheData::GetBestRoute() const { return m_eBestRoute; }
namespace GameCore::Trade {
inline const Map::Player::Visibility::Instance & TradePathCacheData::GetPlayerVisibility() const {
    return *m_pkPlayerVisibility;
}
}
