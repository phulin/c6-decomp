#pragma once
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

namespace GameCore::Map {
inline int Area::Instance::GetCoastalHillMountainCount() const {
    return m_iCoastalHillMtnCount;
}
}
