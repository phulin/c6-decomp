#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Map/Region/Container.cpp.h"

namespace Serialization {

static const int CurrentVersion_Map_Region_Container = 1;

// Linux XP2 RVA 0x2d09830
OStream& operator<<(OStream& stream, const GameCore::Map::Region::Container& value) {
    stream << CurrentVersion_Map_Region_Container;
    stream << value.m_regions;
    stream << value.m_chokepoints;
    return stream;
}

// Linux XP2 RVA 0x2d09870
IStream& operator>>(IStream& stream, GameCore::Map::Region::Container& value) {
    int version;
    stream >> version;
    stream >> value.m_regions;
    stream >> value.m_chokepoints;
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/RegionSplitter.hpp"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "au/GameCore/Map/Region/Container.cpp.h"

namespace GameCore::Map {

// Linux XP2 RVA 0x2d09b10
const GameCore::Map::Region::Instance * Region::Container::Get(int id) const {
    return m_regions.Find(id);
}

// Linux XP2 RVA 0x2d09b70
const GameCore::Map::Region::Chokepoint * Region::Container::GetChokepoint(int id) const {
    return m_chokepoints.Find(id);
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

namespace GameCore::Map::Region {
Container::~Container() = default;
}
