#pragma once

#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.h"
namespace GameCore::Map {
inline int Region::Container::GetCount() const {
    return m_regions.Size();
}
}
namespace GameCore::Map {
inline GameCore::Map::Region::Container::iterator Region::Container::begin() {
    return m_regions.Begin();
}
}
namespace GameCore::Map {
inline GameCore::Map::Region::Container::const_iterator Region::Container::begin() const {
    return m_regions.Begin();
}
}
namespace GameCore::Map {
inline GameCore::Map::Region::Container::iterator Region::Container::end() {
    return m_regions.End();
}
}
namespace GameCore::Map {
inline GameCore::Map::Region::Container::const_iterator Region::Container::end() const {
    return m_regions.End();
}
}
namespace GameCore::Map {
inline const GameCore::Map::Region::ChokepointArray & Region::Container::GetChokepoints() const {
    return m_chokepoints;
}
}
namespace GameCore::Map {
inline GameCore::Map::Region::ChokepointArray & Region::Container::EditChokepoints() {
    return m_chokepoints;
}
}
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
namespace GameCore::Map {
inline GameCore::Map::Region::Instance * Region::Container::Get(int id) {
    return m_regions.Find(id);
}
}

namespace GameCore::Map {
inline GameCore::Map::Region::Chokepoint * Region::Container::GetChokepoint(int id) {
    return m_chokepoints.Find(id);
}
}
