#include "Civ6/Src/GameCore/Core/Common/City_Utility.parts/CityHexspace.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/WrapCoordDifference.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "au/GameCore/City/CityHexspace.cpp.h"

namespace GameCore::City {

// Linux XP2 RVA 0x28c9030
int CityHexspace::GetCityIndexFromPlot(const GameCore::City::Instance * pCity, GameCore::PlotCoord kPlotLocation) {
    const GameCore::Map::Instance & kMap = GameCore::Map::Get();
    return GetCityIndexFromPlot(pCity->GetLocation(), kPlotLocation, kMap.GetGridWidth(),
        kMap.GetGridHeight(), kMap.IsWrapX(), kMap.IsWrapY());
}

// Linux XP2 RVA 0x28c90d0
int CityHexspace::GetCityIndexFromPlot(GameCore::PlotCoord kCityLocation, GameCore::PlotCoord kPlotLocation,
    int iMapWidth, int iMapHeight, bool bWrapX, bool bWrapY) {
    const int iDX = kPlotLocation.x - kCityLocation.x;
    const int iWrappedDX = GameCore::Map::WrapCoordDifference(iDX, static_cast<uint>(iMapWidth), bWrapX);
    const int iDY = kPlotLocation.y - kCityLocation.y;
    int iWrappedDY = GameCore::Map::WrapCoordDifference(iDY, static_cast<uint>(iMapHeight), bWrapY);
    const int iCityHexX = GameCore::Map::Hexspace::PlotXToX(kCityLocation);
    const int iPlotHexX = GameCore::Map::Hexspace::PlotXToX(kCityLocation.x + iWrappedDX,
        kCityLocation.y + iWrappedDY) - iCityHexX;
    int iWrappedHexX = GameCore::Map::WrapCoordDifference(iPlotHexX, static_cast<uint>(iMapWidth), bWrapX);
    const int iDistance = GameCore::Map::Hexspace::Distance(iWrappedHexX, iWrappedDY);
    if (iDistance > 4) return -1;
    const uint uiRow = static_cast<uint>(iWrappedHexX + 4);
    const uint uiColumn = static_cast<uint>(iWrappedDY + 4);
    return m_aaiXYCityPlot[uiRow][uiColumn];
}

// Linux XP2 RVA 0x28c9190
int CityHexspace::GetCityIndexFromPlot(const GameCore::City::Instance * pCity,
    const GameCore::Map::Plot::Instance * pPlot) {
    const GameCore::Map::Instance & kMap = GameCore::Map::Get();
    return GetCityIndexFromPlot(pCity->GetLocation(), pPlot->GetLocation(), kMap.GetGridWidth(),
        kMap.GetGridHeight(), kMap.IsWrapX(), kMap.IsWrapY());
}

// Linux XP2 RVA 0x28c9230
const GameCore::Map::Plot::Instance * CityHexspace::GetPlotFromCityIndex(const GameCore::City::Instance * pCity,
    int iIndex) {
    return GetPlotFromCenterLocation(pCity->GetLocation(), iIndex);
}

// Linux XP2 RVA 0x28c9260
const GameCore::Map::Plot::Instance * CityHexspace::GetPlotFromCenterLocation(GameCore::PlotCoord kCityLocation,
    int iIndex) {
    if (!kCityLocation.IsValid()) return nullptr;
    const GameCore::Map::Instance & kMap = GameCore::Map::Get();
    if ((iIndex < 0 || iIndex >= static_cast<int>(GetNumPlots()))) return nullptr;
    const int iDeltaHexX = m_aiCityPlotX[iIndex];
    const int iDeltaHexY = m_aiCityPlotY[iIndex];
    const int iCityHexX = GameCore::Map::Hexspace::PlotXToX(kCityLocation);
    const int iPlotHexX = iCityHexX + iDeltaHexX;
    const int iPlotY = kCityLocation.y + iDeltaHexY;
    int iGridWidth;
    int iGridHeight;
    bool bWrapX;
    bool bWrapY;
    int iWrappedPlotX;
    int iWrappedPlotY;
    return kMap.GetPlot((iGridWidth = kMap.GetGridWidth(),
        iGridHeight = kMap.GetGridHeight(), bWrapX = kMap.IsWrapX(), bWrapY = kMap.IsWrapY(),
        iWrappedPlotX = GameCore::Map::CoordRange(GameCore::Map::Hexspace::XToPlotX(iPlotHexX, iPlotY), iGridWidth, bWrapX),
        iWrappedPlotY = GameCore::Map::CoordRange(iPlotY, iGridHeight, bWrapY),
        iWrappedPlotX < 0 || iWrappedPlotY >= iGridHeight || iWrappedPlotX >= iGridWidth || iWrappedPlotY < 0
            ? GameCore::PlotCoord()
            : GameCore::PlotCoord(iWrappedPlotX, iWrappedPlotY)));
}

// Linux XP2 RVA 0x28c9370
GameCore::Map::Plot::Instance * CityHexspace::EditPlotFromCityIndex(const GameCore::City::Instance * pCity,
    int iIndex) {
    return EditPlotFromCenterLocation(pCity->GetLocation(), iIndex);
}

// Linux XP2 RVA 0x28c93a0
GameCore::Map::Plot::Instance * CityHexspace::EditPlotFromCenterLocation(GameCore::PlotCoord kCityLocation,
    int iIndex) {
    if (!kCityLocation.IsValid()) return nullptr;
    GameCore::Map::Instance & kMap = GameCore::Map::Edit();
    if ((iIndex < 0 || iIndex >= static_cast<int>(GetNumPlots()))) return nullptr;
    const int iDeltaHexX = m_aiCityPlotX[iIndex];
    const int iDeltaHexY = m_aiCityPlotY[iIndex];
    const int iCityHexX = GameCore::Map::Hexspace::PlotXToX(kCityLocation);
    const int iPlotHexX = iCityHexX + iDeltaHexX;
    const int iPlotY = kCityLocation.y + iDeltaHexY;
    int iGridWidth;
    int iGridHeight;
    bool bWrapX;
    bool bWrapY;
    int iWrappedPlotX;
    int iWrappedPlotY;
    return kMap.EditPlot((iGridWidth = kMap.GetGridWidth(),
        iGridHeight = kMap.GetGridHeight(), bWrapX = kMap.IsWrapX(), bWrapY = kMap.IsWrapY(),
        iWrappedPlotX = GameCore::Map::CoordRange(GameCore::Map::Hexspace::XToPlotX(iPlotHexX, iPlotY), iGridWidth, bWrapX),
        iWrappedPlotY = GameCore::Map::CoordRange(iPlotY, iGridHeight, bWrapY),
        iWrappedPlotX < 0 || iWrappedPlotY >= iGridHeight || iWrappedPlotX >= iGridWidth || iWrappedPlotY < 0
            ? GameCore::PlotCoord()
            : GameCore::PlotCoord(iWrappedPlotX, iWrappedPlotY)));
}

} // namespace GameCore::City

namespace GameCore::City {

// Offsets of each city plot from the center, ordered by ring.
int CityHexspace::m_aiCityPlotX[61] = {
    0,
    0, 1, 1, 0, -1, -1,
    0, 1, 2, 2, 2, 1, 0, -1, -2, -2, -2, -1,
    0, 1, 2, 3, 3, 3, 3, 2, 1, 0, -1, -2, -3, -3, -3, -3, -2, -1,
    0, 1, 2, 3, 4, 4, 4, 4, 4, 3, 2, 1, 0, -1, -2, -3, -4, -4, -4, -4, -4, -3, -2, -1,
};

int CityHexspace::m_aiCityPlotY[61] = {
    0,
    1, 0, -1, -1, 0, 1,
    2, 1, 0, -1, -2, -2, -2, -1, 0, 1, 2, 2,
    3, 2, 1, 0, -1, -2, -3, -3, -3, -3, -2, -1, 0, 1, 2, 3, 3, 3,
    4, 3, 2, 1, 0, -1, -2, -3, -4, -4, -4, -4, -4, -3, -2, -1, 0, 1, 2, 3, 4, 4, 4, 4,
};

// City plot index by column and row, or -1 outside the city.
int CityHexspace::m_aaiXYCityPlot[9][9] = {
    {-1, -1, -1, -1, 53, 54, 55, 56, 57},
    {-1, -1, -1, 52, 31, 32, 33, 34, 58},
    {-1, -1, 51, 30, 15, 16, 17, 35, 59},
    {-1, 50, 29, 14, 5, 6, 18, 36, 60},
    {49, 28, 13, 4, 0, 1, 7, 19, 37},
    {48, 27, 12, 3, 2, 8, 20, 38, -1},
    {47, 26, 11, 10, 9, 21, 39, -1, -1},
    {46, 25, 24, 23, 22, 40, -1, -1, -1},
    {45, 44, 43, 42, 41, -1, -1, -1, -1},
};

} // namespace GameCore::City
