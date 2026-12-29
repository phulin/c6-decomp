#pragma once
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Component.h"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/WrapCoordDifference.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Area_Container.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Landmass_Container.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.h"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/EnumerateNeighborhood.inl"
#include "CivTech/Libs/Types/Types_BaseMath.parts/TFGXInt2.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container_Serializer.parts/CoreComponentContainerReader.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container_Serializer.parts/CoreComponentContainerWriter.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/String/Common/String_Base.h"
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
