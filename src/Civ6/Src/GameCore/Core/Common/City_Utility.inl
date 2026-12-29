#pragma once

#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"

namespace GameCore::City {

// Linux XP2 RVA 0x1fe6e30
inline uint CityHexspace::ComputePlotsFromRadius(int iRadius) {
    if (iRadius == 0) return 1;
    if (iRadius > 0) return 6u * iRadius + ComputePlotsFromRadius(iRadius - 1);
    return 0;
}

} // namespace GameCore::City

namespace GameCore::City {
inline uint CityHexspace::GetNumPlots() {
    return ComputePlotsFromRadius(3);
}
}
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/WrapCoordDifference.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
namespace GameCore::City {
inline const GameCore::Map::Plot::Instance * CityHexspace::FindClosestCityPlot(const GameCore::City::Instance & kCity,
    GameCore::PlotCoord kToLocation) {
    if (!kToLocation.IsValid()) return nullptr;
    const GameCore::Map::Instance & kMap = GameCore::Map::Get();
    const GameCore::PlayerTypes ePlayer = kCity.GetOwner();
    const int iNumPlotsAroundCity = GetNumPlots();
    const GameCore::Map::Plot::Instance * pkClosestPlot = nullptr;
    int iClosestDistance = 0x7fffffff;
    for (int iI = 0; iI < iNumPlotsAroundCity; ++iI) {
        const GameCore::Map::Plot::Instance * pPlot = GetPlotFromCityIndex(&kCity, iI);
        if (pPlot && pPlot->GetOwner() == ePlayer) {
            const int iDist = kMap.GetPlotDistance(kToLocation, pPlot->GetLocation());
            if (iDist < iClosestDistance) {
                iClosestDistance = iDist;
                pkClosestPlot = pPlot;
            }
        }
    }
    return pkClosestPlot;
}
}
namespace GameCore::City {
inline GameCore::Map::Plot::Instance * CityHexspace::EditClosestCityPlot(const GameCore::City::Instance & kCity,
    GameCore::PlotCoord kToLocation) {
    if (!kToLocation.IsValid()) return nullptr;
    const GameCore::Map::Instance & kMap = GameCore::Map::Get();
    const int iNumPlotsAroundCity = GetNumPlots();
    GameCore::Map::Plot::Instance * pkClosestPlot = nullptr;
    int iClosestDistance = 0x7fffffff;
    for (int iI = 0; iI < iNumPlotsAroundCity; ++iI) {
        GameCore::Map::Plot::Instance * pPlot = EditPlotFromCityIndex(&kCity, iI);
        if (pPlot) {
            const int iDist = kMap.GetPlotDistance(kToLocation, pPlot->GetLocation());
            if (iDist < iClosestDistance) {
                iClosestDistance = iDist;
                pkClosestPlot = pPlot;
            }
        }
    }
    return pkClosestPlot;
}
}
