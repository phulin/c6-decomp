#include "RecycledIDContainer.inl"
#include "Types/Vector.inl"
#include "GameCore/Map/Region/Container.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Region/Chokepoint.hpp"
#include "GameCore/Map/Region/Instance.inl"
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

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d098b0
Container::Container(Map::Instance* map) : m_map(map) {
    Initialize();
}

// Linux XP2 RVA 0x2d09940
void Container::Uninitialize() {
    for (auto& region : m_regions) region.Uninitialize();
    for (auto& point : m_chokepoints) point.Uninitialize();
    Clear();
}

// Linux XP2 RVA 0x2d09a50
int Container::GetCountOfSize(int iPlotCount, bool bSkipCheckpoints) const {
    int count = 0;
    for (auto region : m_regions)
        if (region.GetPlotCount() >= iPlotCount) ++count;
    return count;
}

// Linux XP2 RVA 0x2d09a30
void Container::Clear() {
    m_regions.Clear();
    m_chokepoints.Clear();
}

// Linux XP2 RVA 0x2d09b30
GameCore::Map::Region::Instance * Container::Add() {
    Instance* entry = nullptr;
    const auto id = m_regions.Add(&entry);
    entry->SetID(id);
    return entry;
}

// Linux XP2 RVA 0x2d09b90
GameCore::Map::Region::Chokepoint * Container::AddChokepoint() {
    Chokepoint* entry = nullptr;
    const auto id = m_chokepoints.Add(&entry);
    entry->SetID(id);
    return entry;
}

} // namespace GameCore::Map::Region
