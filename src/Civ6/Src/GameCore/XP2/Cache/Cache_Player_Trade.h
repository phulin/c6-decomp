#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Instance; }
namespace GameCore::Cache::PlayerTrade::EventStream { class Entry; }
namespace GameCore::Player { class Trade; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerTrade_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::Player {

class Trade {
    GameCore::Cache::Player::Instance * m_pkPlayer;
    GameCore::PlayerTrade::Reflection::Variants1 m_Variants;
public:
    // XP2 declaration 0x27eeda0
    Trade(GameCore::Cache::Player::Instance * pkPlayer);
    // XP2 declaration 0x27eedb0
    ~Trade();
    // XP2 declaration 0x27eedc0
    void Initialize(const GameCore::Player::Trade * pkTrade, bool bInitializeChildObjects);
    // XP2 declaration 0x27eee50
    void Uninitialize();
    // XP2 declaration 0x27eedd0
    void Update(const GameCore::Player::Trade * pkTrade, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27eef20
    void Update(const GameCore::Cache::PlayerTrade::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27eef30
    int GetNumOutgoingRoutes() const;
    // XP2 declaration 0x27eef40
    int GetOutgoingRouteCapacity() const;
    // XP2 declaration 0x27eef50
    int CalcFavorPerTurnFromTradePartners() const;
    // XP2 declaration 0x27eef60
    int GetLandRangeRefuel() const;
    // XP2 declaration 0x27eef70
    int GetWaterRangeRefuel() const;
    // XP2 declaration 0x27eef80
    GameCore::FixedPoint GetInternationalYieldModifier(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x27eee60
    static void Fill(const GameCore::Player::Trade * pkTrade, GameCore::PlayerTrade::Reflection::Variants1 * pkBuffer);
};

} // namespace GameCore::Cache::Player

#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#ifndef _MSC_VER
namespace GameCore::Cache::Player {
inline int Trade::GetNumOutgoingRoutes() const {
    return m_Variants.m_iNumOutgoingRoutes;
}
}
namespace GameCore::Cache::Player {
inline int Trade::GetOutgoingRouteCapacity() const {
    return m_Variants.m_iOutgoingRouteCapacity;
}
}
#endif
