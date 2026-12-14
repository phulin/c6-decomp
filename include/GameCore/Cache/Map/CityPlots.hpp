#pragma once

#include "xp2/types.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::Cache::Map {

class CityPlots {
public:
    // XP2 declaration 0x27bb230
    CityPlots(GameCore::Cache::Map::Instance * pkParent);
    // XP2 declaration 0x27bb270
    ~CityPlots();
    // XP2 declaration 0x27bb280
    bool Initialize();
    // XP2 declaration 0x27bb300
    void Uninitialize();
    // XP2 declaration 0x27bb370
    const GameCore::Cache::City::Instance * GetWorkingCity(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x27bb3f0
    GameCore::Player::CityID GetWorkingCityID(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x27bb440
    const GameCore::Cache::City::Instance * GetPurchasedByCity(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x27bb4c0
    GameCore::Player::CityID GetPurchasedByCityID(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x27bb510
    unsigned int GetPurchasedPlots(const GameCore::Player::CityID & kID, GameCore::Cache::Map::CityPlotArray & kOutput) const;
    // XP2 declaration 0x27bb5b0
    static const GameCore::Cache::Map::Plot::CityAttributes & GetAttributes(unsigned int uiIndex);
    // XP2 declaration 0x27bb5f0
    static GameCore::Cache::Map::Plot::CityAttributes & EditAttributes(unsigned int uiIndex);
    // XP2 declaration 0x27bb630
    static unsigned int AllocateAttributes();
    // XP2 declaration 0x27bb640
    static void DeallocateAttributes(unsigned int uiIndex);
private:
    bool m_Initialized;  // 0x0
    GameCore::Player::CityID m_kEmpty;  // 0x8
    GameCore::Cache::Map::Instance * m_pkParent;  // 0x10
};

} // namespace GameCore::Cache::Map
