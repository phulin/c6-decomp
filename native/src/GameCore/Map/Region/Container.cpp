#include "GameCore/Map/Region/Container.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Region/Chokepoint.hpp"
#include "GameCore/Map/Region/Instance.hpp"
#include "GameCore/Map/Region/RegionSplitter.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Pathfinder/Instance.hpp"

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d09920
Container::~Container() = default;

} // namespace GameCore::Map::Region

namespace GameCore::Map {

// Linux XP2 RVA 0x2127a20
int Region::Container::GetCount() const {
    return m_regions.Size();
}

// Linux XP2 RVA 0x2d09b10
const GameCore::Map::Region::Instance * Region::Container::Get(int id) const {
    return m_regions.Find(id);
}

// Linux XP2 RVA 0x2d09b20
GameCore::Map::Region::Instance * Region::Container::Get(int id) {
    return m_regions.Find(id);
}

// Linux XP2 RVA 0x2d09b60
void Region::Container::Remove(int id) {
    m_regions.Remove(id);
}

// Linux XP2 RVA 0x2d09b70
const GameCore::Map::Region::Chokepoint * Region::Container::GetChokepoint(int id) const {
    return m_chokepoints.Find(id);
}

// Linux XP2 RVA 0x2d09b80
GameCore::Map::Region::Chokepoint * Region::Container::GetChokepoint(int id) {
    return m_chokepoints.Find(id);
}

// Linux XP2 RVA 0x2d09bc0
void Region::Container::RemoveChokepoint(int id) {
    m_chokepoints.Remove(id);
}

// Linux XP2 RVA 0x2d06470
GameCore::Map::Region::Container::iterator Region::Container::begin() {
    return m_regions.Begin();
}

// Linux XP2 RVA 0x2127a30
GameCore::Map::Region::Container::const_iterator Region::Container::begin() const {
    return m_regions.Begin();
}

// Linux XP2 RVA 0x2d06480
GameCore::Map::Region::Container::iterator Region::Container::end() {
    return m_regions.End();
}

// Linux XP2 RVA 0x2127a40
GameCore::Map::Region::Container::const_iterator Region::Container::end() const {
    return m_regions.End();
}

// Linux XP2 RVA 0x2d06410
const GameCore::Map::Region::ChokepointArray & Region::Container::GetChokepoints() const {
    return m_chokepoints;
}

// Linux XP2 RVA 0x2d07180
GameCore::Map::Region::ChokepointArray & Region::Container::EditChokepoints() {
    return m_chokepoints;
}

// Linux XP2 RVA 0x2d09910
void Region::Container::Initialize() {
    m_regions.Reserve(16);
}

} // namespace GameCore::Map
