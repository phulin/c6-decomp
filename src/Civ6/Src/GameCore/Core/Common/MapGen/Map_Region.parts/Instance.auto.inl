#pragma once
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
namespace GameCore::Map {
inline GameCore::IDType Region::Instance::GetArea() const {
    return m_area;
}
}
namespace GameCore::Map {
inline GameCore::Map::Region::Instance::const_iterator Region::Instance::begin() const {
    return m_joinedRegions.begin();
}
}
namespace GameCore::Map {
inline GameCore::Map::Region::Instance::const_iterator Region::Instance::end() const {
    return m_joinedRegions.end();
}
}
