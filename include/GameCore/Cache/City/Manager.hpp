#pragma once

#include "XP2/Types.hpp"
#include <span>

namespace GameCore::Cache::City {

class Manager {
public:
    // DWARF: static const GameCore::Cache::City::Instance * GetCity(const GameCore::Player::ComponentID & kCityID);
    static const Instance* GetCity(const GameCore::Player::ComponentID& id, std::span<Player::Instance* const> players);
    // XP2 declaration 0x271c170
    static const GameCore::Cache::City::Instance * GetCityAt(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x271c1f0
    static const GameCore::Cache::District::Instance * GetDistrict(const GameCore::Player::ComponentID & kDistrictID);
    // XP2 declaration 0x271c260
    static const GameCore::Cache::District::Instance * GetDistrictAt(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x271c2e0
    static const GameCore::Cache::District::Instance * GetDistrictAt(unsigned int uiPlotIndex);
    // XP2 declaration 0x271c370
    static const GameCore::Cache::Map::Plot::CityAttributes & GetAttributes(const GameCore::Cache::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x271c390
    static const GameCore::Cache::Map::Plot::CityAttributes & GetAttributes(int iPlotIndex);
    // XP2 declaration 0x271c3c0
    static const GameCore::Cache::Map::Plot::CityAttributes & GetAttributes(int x, int y);
    // XP2 declaration 0x271c3f0
    static const GameCore::Cache::Map::Plot::CityAttributes & GetAttributes(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x271c410
    static int GetCityIndexFromPlot(const GameCore::Player::ComponentID & kCityID, const GameCore::PlotCoord & kLocation);
};

} // namespace GameCore::Cache::City
