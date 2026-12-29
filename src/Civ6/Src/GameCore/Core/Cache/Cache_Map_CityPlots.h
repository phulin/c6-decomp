#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Map {

using CityPlotArray = eastl::vector<int, eastl::allocator>;

} // namespace GameCore::Cache::Map

namespace GameCore::Cache::City { class Instance; }
namespace GameCore::Cache::Map { class Instance; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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
    ~CityPlots();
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

inline CityPlots::~CityPlots() = default;
}
