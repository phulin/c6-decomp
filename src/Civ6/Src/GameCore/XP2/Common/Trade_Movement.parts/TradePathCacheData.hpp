#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Player::Visibility { class Instance; }
namespace GameCore::Pathfinder { class WorkingNode; }
namespace GameCore::Player { class Instance; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Trade {

struct TradePathCacheData {
    GameCore::PlayerTypes m_ePlayerID;
    const GameCore::Player::Instance * m_pkPlayer;
    uint m_uiModifiers;
    const GameCore::Map::Player::Visibility::Instance * m_pkPlayerVisibility;
    bool m_bIsHuman;
    bool m_bWaterRouteAllowed;
    bool m_bLandRouteAllowed;
    bool m_bOwnerIsMajor;
    int m_iBaseRange;
    int m_iLandRangeRefuel;
    int m_iWaterRangeRefuel;
    int m_iDestinationDistrictRangeRefuel;
    GameCore::RouteTypes m_eBestRoute;
    GameCore::Pathfinder::WorkingNode * m_pkLastRangeSource;
    GameCore::Pathfinder::WorkingNode * m_pkLastRangeDest;
    GameCore::FixedPoint m_xLastMovementRange;
    bool m_bLastMovementRefueled;
    bool m_abIsAtWarWith[64];
    // XP2 declaration 0x2c10d40
    GameCore::PlayerTypes GetOwner() const;
    const GameCore::Player::Instance & GetOwnerInstance() const;
    // XP2 declaration 0x2c10d50
    bool GetOwnerIsMajor() const;
    GameCore::PlayerTypes GetPlayer() const;
    const GameCore::Player::Instance & GetPlayerInstance() const;
    bool IsHuman() const;
    // XP2 declaration 0x2c10d60
    bool IsWaterRouteAllowed() const;
    // XP2 declaration 0x2c10da0
    bool IsLandRouteAllowed() const;
    // XP2 declaration 0x2c10d30
    const GameCore::Map::Player::Visibility::Instance & GetPlayerVisibility() const;
    // XP2 declaration 0x2c10d20
    GameCore::RouteTypes GetBestRoute() const;
};

} // namespace GameCore::Trade
