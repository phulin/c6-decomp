#pragma once
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/Area/Instance.inl"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
namespace GameCore::Map {
inline int Area::Instance::GetCoastalPlotCount() const {
    return m_iCoastalPlotCount;
}
}
namespace GameCore::Map {
inline int Area::Instance::GetRiverEdgeCount() const {
    return m_iRiverEdgeCount;
}
}
namespace GameCore::Map {
inline int Area::Instance::GetResourceCount(GameCore::ResourceTypes eResource) const {
    return m_aiResourceCount[static_cast<uint>(eResource)];
}
}
namespace GameCore::Map {
inline int Area::Instance::GetTotalNaturalWonders() const {
    return m_iNaturalWonderCount;
}
}
namespace GameCore::Map {
inline int Area::Instance::GetImprovementCount(GameCore::ImprovementTypes eImprovement) const {
    return m_aiImprovementCount[static_cast<uint>(eImprovement)];
}
}
namespace GameCore::Map {
inline const GameCore::Map::Area::Boundaries & Area::Instance::GetBoundaries() const {
    return m_Boundaries;
}
}
namespace GameCore::Map::Area {
inline bool Instance::HasNoFlatCoast() const {
    return GetCoastalPlotCount() == GetCoastalHillMountainCount();
}
}
#include "GameCore/Context/Globals.hpp"
namespace GameCore::Map::Area {
inline void Instance::Uninitialize() { Reset(); }
}
namespace GameCore::Map {
inline int Area::Instance::GetCoastalHillMountainCount() const {
    return m_iCoastalHillMtnCount;
}
}
namespace GameCore::Map::Area {
inline void Instance::GetTopAndBottomLatitudes(int * piTopLatitude, int * piBottomLatitude) const {
    const auto* map = Context::Globals::GetMap();
    const int height = map->GetGridHeight();
    const bool vertical = !map->IsWrapX() && map->IsWrapY();
    const int top = vertical ? m_Boundaries.m_iEastEdge : m_Boundaries.m_iNorthEdge;
    const int bottom = vertical ? m_Boundaries.m_iWestEdge : m_Boundaries.m_iSouthEdge;
    int topPercent = top * 100;
    int bottomPercent = bottom * 100;
    topPercent /= height;
    bottomPercent /= height;
    const int north = map->GetTopLatitude();
    const int south = map->GetBottomLatitude();
    const int span = north - south;
    const int topLatitude = std::abs(topPercent * span / 100 + south);
    const int bottomLatitude = std::abs(bottomPercent * span / 100 + south);
    if (piTopLatitude) *piTopLatitude = topLatitude;
    if (piBottomLatitude) *piBottomLatitude = bottomLatitude;
}
}
namespace GameCore::Map::Area {
inline int Instance::GetAreaMaxLatitude() const {
    int top, bottom;
    GetTopAndBottomLatitudes(&top, &bottom);
    return top <= bottom ? bottom : top;
}
}
namespace GameCore::Map::Area {
inline int Instance::GetAreaMinLatitude() const {
    int top, bottom;
    GetTopAndBottomLatitudes(&top, &bottom);
    return std::min(bottom, top);
}
}
