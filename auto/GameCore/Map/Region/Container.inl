#pragma once
#include "GameCore/Map/Region/Container.hpp"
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
