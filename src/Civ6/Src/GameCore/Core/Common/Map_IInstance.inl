#pragma once

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include <algorithm>
#include <cstdlib>

namespace GameCore::Map {

// Linux XP2 RVA 0x2143600
inline int IInstance::GetPlotIndexFromDelta(GameCore::PlotCoord kLoc, int iDX, int iDY) const {
    const int hx = Hexspace::PlotXToX(kLoc.x, kLoc.y) + iDX;
    const int y = kLoc.y + iDY;
    const int x = Hexspace::XToPlotX(hx, y);
    return IsPlot(x, y) ? GetPlotIndex(x, y) : -1;
}

// Linux XP2 RVA 0x2143560
inline int IInstance::GetPlotIndexFromDeltaWithRangeCheck(GameCore::PlotCoord kLoc, int iDX, int iDY, int iRange) const {
    const int dx = std::abs(iDX);
    const int dy = std::abs(iDY);
    const int distance = (iDX ^ iDY) >= 0 ? dx + dy : std::max(dx, dy);
    if (distance > iRange) return -1;
    return GetPlotIndexFromDelta(kLoc, iDX, iDY);
}

// Linux XP2 RVA 0x2004e60
inline int IInstance::GetPlotDistance(int iX1, int iY1, int iX2, int iY2) const {
    const int iHexX1 = Hexspace::PlotXToX(iX1, iY1);
    const int iHexX2 = Hexspace::PlotXToX(iX2, iY2);
    const int iDX = iHexX2 - iHexX1;
    const int iDY = iY2 - iY1;
    int iDistance = Hexspace::Distance(iDX, iDY);
    if (IsWrapX()) {
        const int iGridWidth = GetGridWidth();
        const int iWrappedDistanceL = Hexspace::Distance(iDX - iGridWidth, iDY);
        int iWrappedDistanceR = Hexspace::Distance(iDX + iGridWidth, iDY);
        if (iWrappedDistanceL < iWrappedDistanceR) iWrappedDistanceR = iWrappedDistanceL;
        if (iDistance >= iWrappedDistanceR) iDistance = iWrappedDistanceR;
    }
    return iDistance;
}

// Linux XP2 RVA 0x2003680
inline int IInstance::GetPlotDistance(const GameCore::PlotCoord & kSource, const GameCore::PlotCoord & kDest) const {
    return GetPlotDistance(kSource.x, kSource.y, kDest.x, kDest.y);
}

inline const GameCore::Map::Plot::Instance * IInstance::GetPlotFromDelta(GameCore::PlotCoord kLoc, int iDX, int iDY) const {
    const int hx = Hexspace::PlotXToX(kLoc.x, kLoc.y) + iDX;
    const int y = kLoc.y + iDY;
    const int x = Hexspace::XToPlotX(hx, y);
    return GetPlot(x, y);
}
}
namespace GameCore::Map {
inline const GameCore::Map::Plot::Instance * IInstance::GetPlotAtHex(int iHexX, int iHexY) const {
    return GetPlot(Hexspace::XToPlotX(iHexX, iHexY), iHexY);
}
}

namespace GameCore::Map {
inline GameCore::Map::Plot::Instance * IInstance::EditAdjacentPlot(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) {
    return EditAdjacentPlot(kLocation.x, kLocation.y, eDirection);
}
}
namespace GameCore::Map {
inline GameCore::Map::Plot::Instance * IInstance::EditPlotFromDelta(GameCore::PlotCoord kLoc, int iDX, int iDY) {
    const int hx = Hexspace::PlotXToX(kLoc.x, kLoc.y) + iDX;
    const int y = kLoc.y + iDY;
    const int x = Hexspace::XToPlotX(hx, y);
    return EditPlot(x, y);
}
}
namespace GameCore::Map {
inline GameCore::Map::Plot::Instance * IInstance::EditPlotFromDeltaWithRangeCheck(GameCore::PlotCoord kLoc, int iDX, int iDY, int iRange) {
    const int distance = (iDX >= 0) == (iDY >= 0)
        ? std::abs(iDX) + std::abs(iDY)
        : (std::abs(iDX) >= std::abs(iDY) ? std::abs(iDX) : std::abs(iDY));
    if (distance > iRange) return nullptr;
    return EditPlotFromDelta(kLoc, iDX, iDY);
}
}
namespace GameCore::Map {
inline GameCore::Map::Plot::Instance * IInstance::EditAdjacentPlot(int iX, int iY, GameCore::DirectionTypes eDirection) {
    if (eDirection == DirectionTypes::NO_DIRECTION) return EditPlot(iX, iY);
    iX = Hexspace::PlotXToX(iX, iY);
    iX += Hexspace::Direction::X(eDirection);
    iY += Hexspace::Direction::Y(eDirection);
    iX = Hexspace::XToPlotX(iX, iY);
    return EditPlot(iX, iY);
}
}
namespace GameCore::Map {
inline const GameCore::Map::Plot::Instance * IInstance::GetAdjacentPlot(int iX, int iY, GameCore::DirectionTypes eDirection) const {
    if (eDirection == DirectionTypes::NO_DIRECTION) return GetPlot(iX, iY);
    iX = Hexspace::PlotXToX(iX, iY);
    iX += Hexspace::Direction::X(eDirection);
    iY += Hexspace::Direction::Y(eDirection);
    iX = Hexspace::XToPlotX(iX, iY);
    return GetPlot(iX, iY);
}
}
namespace GameCore::Map {
inline const GameCore::Map::Plot::Instance * IInstance::GetAdjacentPlot(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) const {
    return GetAdjacentPlot(kLocation.x, kLocation.y, eDirection);
}
}
namespace GameCore::Map {
inline GameCore::PlotCoord IInstance::GetAdjacentPlotLocation(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) const {
    if (eDirection == DirectionTypes::NO_DIRECTION) return kLocation;
    const int start = Hexspace::PlotXToX(kLocation.x, kLocation.y);
    const int hx = start + Hexspace::Direction::X(eDirection);
    const int y = kLocation.y + Hexspace::Direction::Y(eDirection);
    const int x = Hexspace::XToPlotX(hx, y);
    return PlotCoord{CoordRange(x, GetGridWidth(), IsWrapX()), CoordRange(y, GetGridHeight(), IsWrapY())};
}
}
namespace GameCore::Map {
#ifdef _MSC_VER
// The XP2 river methods share one out-of-line conversion from plot indices.
__declspec(noinline)
#endif
inline int IInstance::GetAdjacentPlotIndex(int iIndex, GameCore::DirectionTypes eDirection) const {
    if (eDirection == DirectionTypes::NO_DIRECTION) return iIndex;
    auto location = GetPlotXY(iIndex);
    location = GetAdjacentPlotLocation(location, eDirection);
    return GetPlotIndex(location);
}
}
namespace GameCore::Map {
inline int IInstance::GetPlotDistance(int iSourceIndex, int iDestIndex) const {
    const auto source = GetPlotXY(iSourceIndex);
    const auto dest = GetPlotXY(iDestIndex);
    return GetPlotDistance(source.x, source.y, dest.x, dest.y);
}
}
namespace GameCore::Map {
inline GameCore::DirectionTypes IInstance::GetDirectionToPlot(int iSourceX, int iSourceY, int iDestX, int iDestY) const {
    const int x1 = Hexspace::PlotXToX(iSourceX, iSourceY);
    const int x2 = Hexspace::PlotXToX(iDestX, iDestY);
    const int dx = WrapCoordDifference(x2 - x1, GetGridWidth(), IsWrapX());
    using D = DirectionTypes;
    const int yDifference = iDestY - iSourceY;
    if (yDifference > 0) {
        return dx >= 0 ? D::DIRECTION_NORTHEAST : D::DIRECTION_NORTHWEST;
    } else if (yDifference == 0) {
        if (dx > 0) return D::DIRECTION_EAST;
        if (dx == 0) return D::NO_DIRECTION;
        return D::DIRECTION_WEST;
    }
    return dx > 0 ? D::DIRECTION_SOUTHEAST : D::DIRECTION_SOUTHWEST;
}
}
namespace GameCore::Map {
inline GameCore::DirectionTypes IInstance::GetDirectionToPlot(const GameCore::PlotCoord & kSource, const GameCore::PlotCoord & kDest) const {
    const int x1 = Hexspace::PlotXToX(kSource.x, kSource.y);
    const int x2 = Hexspace::PlotXToX(kDest.x, kDest.y);
    const int dx = WrapCoordDifference(x2 - x1, GetGridWidth(), IsWrapX());
    using D = DirectionTypes;
    const int yDifference = kDest.y - kSource.y;
    if (yDifference > 0) {
        return dx >= 0 ? D::DIRECTION_NORTHEAST : D::DIRECTION_NORTHWEST;
    } else if (yDifference == 0) {
        if (dx > 0) return D::DIRECTION_EAST;
        if (dx == 0) return D::NO_DIRECTION;
        return D::DIRECTION_WEST;
    }
    return dx > 0 ? D::DIRECTION_SOUTHEAST : D::DIRECTION_SOUTHWEST;
}
}
namespace GameCore::Map {
inline GameCore::DirectionTypes IInstance::GetDirectionToPlot(int iSource, int iDest) const {
    const auto source = GetPlotXY(iSource);
    const auto dest = GetPlotXY(iDest);
    return GetDirectionToPlot(source, dest);
}
}

namespace GameCore::Map {

inline const GameCore::Map::Plot::Instance * IInstance::GetPlotFromDeltaWithRangeCheck(GameCore::PlotCoord kLoc, int iDX, int iDY, int iRange) const {
    const int distance = (iDX >= 0) == (iDY >= 0)
        ? std::abs(iDX) + std::abs(iDY)
        : (std::abs(iDX) >= std::abs(iDY) ? std::abs(iDX) : std::abs(iDY));
    if (distance > iRange) return nullptr;
    return GetPlotFromDelta(kLoc, iDX, iDY);
}

// XP2 inlines the hex overload at 0x2d1ac91 (lines 63–64).
inline __attribute__((always_inline)) const Plot::Instance* IInstance::GetPlot(const HEXVec_i& kLocation) const {
    const PlotCoord loc(Hexspace::XToPlotX(kLocation.i, kLocation.j), kLocation.j);
    return GetPlot(loc);
}

} // namespace GameCore::Map
