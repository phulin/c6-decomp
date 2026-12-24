#include "GameCore/Trade/TradePathCacheData.hpp"

// Linux XP2 RVA 0x2c10d40
GameCore::PlayerTypes GameCore::Trade::TradePathCacheData::GetOwner() const { return m_ePlayerID; }

// Linux XP2 RVA 0x2c10d50
bool GameCore::Trade::TradePathCacheData::GetOwnerIsMajor() const { return m_bOwnerIsMajor; }

// Linux XP2 RVA 0x2c10d60
bool GameCore::Trade::TradePathCacheData::IsWaterRouteAllowed() const { return m_bWaterRouteAllowed; }

// Linux XP2 RVA 0x2c10da0
bool GameCore::Trade::TradePathCacheData::IsLandRouteAllowed() const { return m_bLandRouteAllowed; }

// Linux XP2 RVA 0x2c10d20
GameCore::RouteTypes GameCore::Trade::TradePathCacheData::GetBestRoute() const { return m_eBestRoute; }

namespace GameCore::Trade {

// Linux XP2 RVA 0x2c10d30
const Map::Player::Visibility::Instance & TradePathCacheData::GetPlayerVisibility() const {
    return *m_pkPlayerVisibility;
}

} // namespace GameCore::Trade
