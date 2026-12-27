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
inline bool IInstance::IsPlot(uint index) const {
    return index < GetPlotCount();
}
}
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
