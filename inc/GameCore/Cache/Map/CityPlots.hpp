#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::City { class Instance; }
namespace GameCore::Cache::Map { class Instance; }
namespace GameCore { struct PlotCoord; }

#include "GameCore/Cache/Map/CityPlotArray.hpp"
#include "GameCore/Cache/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/CityID.hpp"
#include "uint.hpp"

namespace GameCore::Cache::Map {

class CityPlots {
    enum Values { EMPTY_CITY_ATTRIBUTES = 0, };
protected:
    bool m_Initialized;
    GameCore::Player::CityID m_kEmpty;
    GameCore::Cache::Map::Instance * m_pkParent;
public:
    // XP2 declaration 0x27bb230
    CityPlots(GameCore::Cache::Map::Instance * pkParent);
    // XP2 declaration 0x27bb270
    ~CityPlots() = default;
    // XP2 declaration 0x27bb280
    bool Initialize();
    bool IsInitialized() const;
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
    uint GetPurchasedPlots(const GameCore::Player::CityID & kID, GameCore::Cache::Map::CityPlotArray & kOutput) const;
    // XP2 declaration 0x27bb5b0
    static const GameCore::Cache::Map::Plot::CityAttributes & GetAttributes(uint uiIndex);
    // XP2 declaration 0x27bb5f0
    static GameCore::Cache::Map::Plot::CityAttributes & EditAttributes(uint uiIndex);
    // XP2 declaration 0x27bb630
    static uint AllocateAttributes();
    // XP2 declaration 0x27bb640
    static void DeallocateAttributes(uint uiIndex);
};

} // namespace GameCore::Cache::Map
