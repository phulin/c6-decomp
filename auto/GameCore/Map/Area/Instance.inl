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
