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

// Linux XP2 RVA 0x2ceebd0
int Container::GetCountOfSize(int iPlotCount, bool bMustBeLand) const {
    int count = 0;
    for (auto mass : m_kLandmasses)
        if (mass.GetPlotCount() >= iPlotCount && (!bMustBeLand || !mass.IsWater())) ++count;
    return count;
}

} // namespace GameCore::Map::Landmass

namespace GameCore::Map {

// Linux XP2 RVA 0x2ceecb0
int Landmass::Container::GetSizeNthSmallest(int n, bool bMustBeLand) const {
    if (static_cast<int>(m_kLandmasses.Size()) < n) return -1;

    eastl::vector<int> sizes;
    for (const auto& landmass : m_kLandmasses) {
        if (!bMustBeLand || !landmass.IsWater()) sizes.push_back(landmass.GetPlotCount());
    }
    if (static_cast<int>(sizes.size()) < n) return -1;

    ASL::StdLib::Sort::sort(sizes.begin(), sizes.end(),
        // Linux XP2 RVA 0x2cef3e0
        [](int a, int b) { return a > b; });
    return sizes[n - 1];
}

// Linux XP2 RVA 0x2ceee20
GameCore::Map::Landmass::Instance * Landmass::Container::Get(int iID) {
    return m_kLandmasses.Find(iID);
}

// Linux XP2 RVA 0x2ceee60
void Landmass::Container::Remove(int iID) {
    m_kLandmasses.Remove(iID);
}

// Linux XP2 RVA 0x2ceee70
const GameCore::Map::Landmass::Instance * Landmass::Container::First(int * pIterIdx, bool bRev) const {
    return bRev ? m_kLandmasses.EndIndex(pIterIdx) : m_kLandmasses.BeginIndex(pIterIdx);
}

// Linux XP2 RVA 0x2ceee90
GameCore::Map::Landmass::Instance * Landmass::Container::First(int * pIterIdx, bool bRev) {
    return bRev ? m_kLandmasses.EndIndex(pIterIdx) : m_kLandmasses.BeginIndex(pIterIdx);
}

// Linux XP2 RVA 0x2ceeeb0
const GameCore::Map::Landmass::Instance * Landmass::Container::Next(int * pIterIdx, bool bRev) const {
    return bRev ? m_kLandmasses.PrevIndex(pIterIdx) : m_kLandmasses.NextIndex(pIterIdx);
}

// Linux XP2 RVA 0x2ceeed0
GameCore::Map::Landmass::Instance * Landmass::Container::Next(int * pIterIdx, bool bRev) {
    return bRev ? m_kLandmasses.PrevIndex(pIterIdx) : m_kLandmasses.NextIndex(pIterIdx);
}

} // namespace GameCore::Map
