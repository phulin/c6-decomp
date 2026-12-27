#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/Cache/City/Manager.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/PlotCoord.hpp"
#include "au/GameCore/Cache/City/CityIndex.cpp.h"

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x271c410
int Manager::GetCityIndexFromPlot(const GameCore::Player::ComponentID& kCityID, const PlotCoord& kPlot) {
    if (const auto* pkCity = GetCity(kCityID)) {
        const auto& kMap = Context::GetMap();
        return GameCore::City::CityHexspace::GetCityIndexFromPlot(pkCity->GetLocation(), kPlot, kMap.GetGridWidth(),
                                                                kMap.GetGridHeight(), kMap.IsWrapX(), kMap.IsWrapY());
    }
    return -1;
}

} // namespace GameCore::Cache::City
