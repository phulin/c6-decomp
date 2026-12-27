#pragma once
#include "GameCore/Map/Region/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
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
