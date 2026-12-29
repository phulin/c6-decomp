#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::City {

class CityHexspace {
public:
    static const uint CURRENT_CITY_PLOT_RADIUS = 3;
    static const uint MAX_CITY_PLOT_RADIUS = 4;
    static const uint PLOTS_AT_MAX_CITY_PLOT_RADIUS = 61;
    static const int MAX_CITY_PLOT_DIAMETER = 9;
    static const int CITY_HOME_PLOT = 0;
private:
    static int m_aiCityPlotX[61];
    static int m_aiCityPlotY[61];
    static int m_aaiXYCityPlot[9][9];
public:
    // XP2 declaration 0x1fe6e30
    static uint ComputePlotsFromRadius(int iRadius);
    // XP2 declaration 0x1fe3bf0
    static uint GetNumPlots();
    // XP2 declaration 0x28c9030
    static int GetCityIndexFromPlot(const GameCore::City::Instance * pCity, GameCore::PlotCoord kPlotLocation);
    // XP2 declaration 0x28c9190
    static int GetCityIndexFromPlot(const GameCore::City::Instance * pCity, const GameCore::Map::Plot::Instance * pPlot);
    // XP2 declaration 0x28c90d0
    static int GetCityIndexFromPlot(GameCore::PlotCoord kCityLocation, GameCore::PlotCoord kPlotLocation, int iMapWidth, int iMapHeight, bool bWrapX, bool bWrapY);
    // XP2 declaration 0x28c9230
    static const GameCore::Map::Plot::Instance * GetPlotFromCityIndex(const GameCore::City::Instance * pCity, int iIndex);
    // XP2 declaration 0x28c9370
    static GameCore::Map::Plot::Instance * EditPlotFromCityIndex(const GameCore::City::Instance * pCity, int iIndex);
    // XP2 declaration 0x28c9260
    static const GameCore::Map::Plot::Instance * GetPlotFromCenterLocation(GameCore::PlotCoord kCityLocation, int iIndex);
    // XP2 declaration 0x28c93a0
    static GameCore::Map::Plot::Instance * EditPlotFromCenterLocation(GameCore::PlotCoord kCityLocation, int iIndex);
    // XP2 declaration 0x28c94b0
    static const GameCore::Map::Plot::Instance * FindClosestCityPlot(const GameCore::City::Instance & kCity, GameCore::PlotCoord kToLocation);
    // XP2 declaration 0x28c9590
    static GameCore::Map::Plot::Instance * EditClosestCityPlot(const GameCore::City::Instance & kCity, GameCore::PlotCoord kToLocation);
};

// Linux XP2 RVA 0x1fe6e30
inline uint CityHexspace::ComputePlotsFromRadius(int iRadius) {
    if (iRadius == 0) return 1;
    if (iRadius > 0) return 6u * iRadius + ComputePlotsFromRadius(iRadius - 1);
    return 0;
}

inline uint CityHexspace::GetNumPlots() {
    return ComputePlotsFromRadius(3);
}
}
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
