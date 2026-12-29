#include "Civ6/Src/GameCore/Core/Common/MapGen/Landmass_Container.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Map/Landmass/Container.cpp.h"

namespace Serialization {

static const int CurrentVersion_Map_Landmass_Container = 1;

// Linux XP2 RVA 0x2ceeb30
OStream& operator<<(OStream& stream, const GameCore::Map::Landmass::Container& value) {
    stream << CurrentVersion_Map_Landmass_Container;
    stream << value.m_kLandmasses;
    return stream;
}

// Linux XP2 RVA 0x2ceeb60
IStream& operator>>(IStream& stream, GameCore::Map::Landmass::Container& value) {
    int version;
    stream >> version;
    stream >> value.m_kLandmasses;
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Landmass_Container.parts/Container.inl"
#include "au/GameCore/Map/Landmass/Container.cpp.h"

namespace GameCore::Map {

// Linux XP2 RVA 0x2ceee10
const GameCore::Map::Landmass::Instance * Landmass::Container::Get(int iID) const {
    return m_kLandmasses.Find(iID);
}

// Linux XP2 RVA 0x2ceeef0
void Landmass::Container::Clear() {
    m_kLandmasses.Clear();
}

} // namespace GameCore::Map

namespace GameCore::Map::Landmass {

// Linux XP2 RVA 0x2ceeb90
Container::Container(Map::Instance* parent) : m_pkParent(parent) {
    m_kLandmasses.Reserve(16);
}

// Linux XP2 RVA 0x2ceee30
GameCore::Map::Landmass::Instance * Container::Add() {
    Instance* entry = nullptr;
    const auto id = m_kLandmasses.Add(&entry);
    entry->SetID(id);
    return entry;
}

} // namespace GameCore::Map::Landmass
