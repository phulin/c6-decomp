#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Map/IInstance.hpp"

namespace GameCore::Cache::Map {

class CityPlots {
public:
    CityPlots(GameCore::Cache::Map::Instance * pkParent);
    ~CityPlots();
    bool Initialize();
    void Uninitialize();
    // XP2 declaration 0x27bb370
    const GameCore::Cache::City::Instance * GetWorkingCity(const Simulation::PlotCoord & kLocation) const;
    GameCore::Player::CityID GetWorkingCityID(const Simulation::PlotCoord & kLocation) const;
    // XP2 declaration 0x27bb440
    const GameCore::Cache::City::Instance * GetPurchasedByCity(const Simulation::PlotCoord & kLocation) const;
    GameCore::Player::CityID GetPurchasedByCityID(const Simulation::PlotCoord & kLocation) const;
    unsigned int GetPurchasedPlots(const GameCore::Player::CityID & kID, GameCore::Cache::Map::CityPlotArray & kOutput) const;
    static const GameCore::Cache::Map::Plot::CityAttributes & GetAttributes(unsigned int uiIndex);
    static GameCore::Cache::Map::Plot::CityAttributes & EditAttributes(unsigned int uiIndex);
    static unsigned int AllocateAttributes();
    static void DeallocateAttributes(unsigned int uiIndex);
private:
    bool m_Initialized;  // 0x0
    GameCore::Player::CityID m_kEmpty;  // 0x8
    GameCore::Cache::Map::Instance * m_pkParent;  // 0x10
};

} // namespace GameCore::Cache::Map
