#include "GameCore/Map/Landmass/Instance.inl"
#include "GameCore/Map/Landmass/Instance.hpp"
#include "RecycledIDContainer.inl"
#include "ASL/StdLib/Sort.inl"
#include "GameCore/Map/Landmass/Container.hpp"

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

// Linux XP2 RVA 0x2ceee10
const GameCore::Map::Landmass::Instance * Landmass::Container::Get(int iID) const {
    return m_kLandmasses.Find(iID);
}

// Linux XP2 RVA 0x2ceee20
GameCore::Map::Landmass::Instance * Landmass::Container::Get(int iID) {
    return m_kLandmasses.Find(iID);
}

// Linux XP2 RVA 0x2ceee60
void Landmass::Container::Remove(int iID) {
    m_kLandmasses.Remove(iID);
}

// Linux XP2 RVA 0x2ceeef0
void Landmass::Container::Clear() {
    m_kLandmasses.Clear();
}

// Linux XP2 RVA 0x2d13520
const GameCore::Map::Landmass::LandmassArray & Landmass::Container::GetLandmasses() const {
    return m_kLandmasses;
}

} // namespace GameCore::Map

namespace GameCore::Map {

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

namespace GameCore::Map::Landmass {

// Linux XP2 RVA 0x2ceeb90
Container::Container(Map::Instance* parent) : m_pkParent(parent) {
    m_kLandmasses.Reserve(16);
}

// Linux XP2 RVA 0x2ceebd0
int Container::GetCountOfSize(int iPlotCount, bool bMustBeLand) const {
    int count = 0;
    for (auto mass : m_kLandmasses)
        if (mass.GetPlotCount() >= iPlotCount && (!bMustBeLand || !mass.IsWater())) ++count;
    return count;
}

// Linux XP2 RVA 0x2ceee30
GameCore::Map::Landmass::Instance * Container::Add() {
    Instance* entry = nullptr;
    const auto id = m_kLandmasses.Add(&entry);
    entry->SetID(id);
    return entry;
}

} // namespace GameCore::Map::Landmass
