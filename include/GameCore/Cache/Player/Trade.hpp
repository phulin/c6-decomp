#pragma once

#include "xp2/types.hpp"
#include "GameCore/PlayerTrade/Reflection/Variants1.hpp"

namespace GameCore::Cache::Player {

class Trade {
public:
    Trade(GameCore::Cache::Player::Instance * pkPlayer);
    ~Trade();
    // XP2 declaration 0x27eedc0
    void Initialize(const GameCore::Player::Trade * pkTrade, bool bInitializeChildObjects);
    // XP2 declaration 0x27eedd0
    void Update(const GameCore::Player::Trade * pkTrade, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27eee50
    void Uninitialize();
    // XP2 declaration 0x27eee60
    static void Fill(const GameCore::Player::Trade * pkTrade, GameCore::PlayerTrade::Reflection::Variants1 * pkBuffer);
    void Update(const GameCore::Cache::PlayerTrade::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    int GetNumOutgoingRoutes() const;
    int GetOutgoingRouteCapacity() const;
    int CalcFavorPerTurnFromTradePartners() const;
    int GetLandRangeRefuel() const;
    int GetWaterRangeRefuel() const;
    c6::FixedPointT<8> GetInternationalYieldModifier(GameCore::YieldTypes eYield) const;
private:
    GameCore::Cache::Player::Instance * m_pkPlayer;  // 0x0
    GameCore::PlayerTrade::Reflection::Variants1 m_Variants;  // 0x8
};

} // namespace GameCore::Cache::Player
