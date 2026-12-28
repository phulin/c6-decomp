#pragma once
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/City/CityHexspace.inl"
namespace GameCore::City {
inline uint CityHexspace::GetNumPlots() {
    return ComputePlotsFromRadius(3);
}
}
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/IInstance.hpp"
#include "GameCore/Map/WrapCoordDifference.inl"
#include "GameCore/Map/Hexspace/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/PlotCoordXY.inl"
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
