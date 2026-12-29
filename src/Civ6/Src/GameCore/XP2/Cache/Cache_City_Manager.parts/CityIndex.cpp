#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Manager.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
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
