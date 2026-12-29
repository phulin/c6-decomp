#pragma once
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/IInstance.inl"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Map/Component/IInstance.hpp"
#include "HEXVecConstructors.inl"
#include "GameCore/Map/PlotIndex.inl"
#include "GameCore/Map/WrapCoordDifference.inl"
#include "GameCore/Map/Hexspace/Functions.hpp"
#include "GameCore/Map/Hexspace/Direction.hpp"
#include "GameCore/Map/IInstanceIsPlot.inl"
#include "GameCore/Map/IInstancePlotXY.inl"
#include "GameCore/Map/PlotDistance.inl"
#include "Data/TypedVariantManager.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Map/Area/Container.hpp"
#include "GameCore/Map/CityContainer.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Landmass/Container.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Region/Container.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/PlotYieldData.hpp"
#include "Hex/EnumerateNeighborhood.inl"
#include "TFGXInt2.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "CoreComponentContainerReader.inl"
#include "CoreComponentContainerWriter.inl"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/EdgeNeighborDir.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "String/Functions.hpp"
namespace GameCore::Map {
inline GameCore::MapSizeTypes IInstance::GetMapSize() const {
    return m_kConstants.m_eMapSizeType;
}
}
namespace GameCore::Map {
inline FGXInt2 IInstance::GetGridDimensions() const {
    return FGXInt2{GetGridWidth(), GetGridHeight()};
}
}
namespace GameCore::Map {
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
inline void GameCore::Map::IInstance::RegisterComponents() {
}
namespace GameCore::Map {
inline bool IInstance::AreSameArea(const GameCore::PlotCoord & coord1, const GameCore::PlotCoord & coord2) const {
    const auto * first = GetPlot(coord1);
    const auto * second = GetPlot(coord2);
    const auto * firstArea = first->GetArea();
    const auto * secondArea = second->GetArea();
    return firstArea->GetID() == secondArea->GetID();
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
    const int dx = std::abs(iDX);
    const int dy = std::abs(iDY);
    const int distance = (iDX ^ iDY) >= 0 ? dx + dy : std::max(dx, dy);
    if (distance > iRange) return nullptr;
    return EditPlotFromDelta(kLoc, iDX, iDY);
}
}
namespace GameCore::Map {
inline GameCore::Map::Plot::Instance * IInstance::EditAdjacentPlot(int iX, int iY, GameCore::DirectionTypes eDirection) {
    if (eDirection != DirectionTypes::NO_DIRECTION) {
        const int start = Hexspace::PlotXToX(iX, iY);
        const int hx = start + Hexspace::Direction::X(eDirection);
        const int y = iY + Hexspace::Direction::Y(eDirection);
        const int x = Hexspace::XToPlotX(hx, y);
        return EditPlot(x, y);
    }
    return EditPlot(iX, iY);
}
}
namespace GameCore::Map {
inline const GameCore::Map::Plot::Instance * IInstance::GetAdjacentPlot(int iX, int iY, GameCore::DirectionTypes eDirection) const {
    if (eDirection == DirectionTypes::NO_DIRECTION) return GetPlot(iX, iY);
    const int start = Hexspace::PlotXToX(iX, iY);
    const int hx = start + Hexspace::Direction::X(eDirection);
    const int y = iY + Hexspace::Direction::Y(eDirection);
    const int x = Hexspace::XToPlotX(hx, y);
    return GetPlot(x, y);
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
    D direction;
    if (yDifference > 0) direction = dx < 0 ? D::DIRECTION_NORTHWEST : D::DIRECTION_NORTHEAST;
    else if (yDifference != 0) direction = dx > 0 ? D::DIRECTION_SOUTHEAST : D::DIRECTION_SOUTHWEST;
    else if (dx > 0) direction = D::DIRECTION_EAST;
    else direction = dx < 0 ? D::DIRECTION_WEST : D::NO_DIRECTION;
    return direction;
}
}
namespace GameCore::Map {
inline GameCore::DirectionTypes IInstance::GetDirectionToPlot(const GameCore::PlotCoord & kSource, const GameCore::PlotCoord & kDest) const {
    const int x1 = Hexspace::PlotXToX(kSource.x, kSource.y);
    const int x2 = Hexspace::PlotXToX(kDest.x, kDest.y);
    const int dx = WrapCoordDifference(x2 - x1, GetGridWidth(), IsWrapX());
    using D = DirectionTypes;
    const int yDifference = kDest.y - kSource.y;
    D direction;
    if (yDifference > 0) direction = dx < 0 ? D::DIRECTION_NORTHWEST : D::DIRECTION_NORTHEAST;
    else if (yDifference != 0) direction = dx > 0 ? D::DIRECTION_SOUTHEAST : D::DIRECTION_SOUTHWEST;
    else if (dx > 0) direction = D::DIRECTION_EAST;
    else direction = dx < 0 ? D::DIRECTION_WEST : D::NO_DIRECTION;
    return direction;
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
inline void IInstance::IterateRingClockwise(const GameCore::PlotCoord & kLocation, uint iRange,
                                     std::function<void (const GameCore::Map::Plot::Instance *)> FUNC) const {
    IterateRingClockwise(kLocation.x, kLocation.y, iRange, FUNC);
}
}
