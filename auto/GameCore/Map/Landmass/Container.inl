#pragma once
#include "GameCore/Map/Landmass/Container.hpp"
#include "ASL/StdLib/Sort.inl"
#include "GameCore/Map/Landmass/Container.inl"
#include "GameCore/Map/Landmass/Instance.inl"
#include "GameCore/Map/Landmass/Instance.hpp"
namespace GameCore::Map {
inline int Landmass::Container::GetSizeNthSmallest(int n, bool bMustBeLand) const {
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
}
namespace GameCore::Map {
inline GameCore::Map::Landmass::Instance * Landmass::Container::Get(int iID) {
    return m_kLandmasses.Find(iID);
}
}
namespace GameCore::Map {
inline void Landmass::Container::Remove(int iID) {
    m_kLandmasses.Remove(iID);
}
}
namespace GameCore::Map {
inline const GameCore::Map::Landmass::Instance * Landmass::Container::First(int * pIterIdx, bool bRev) const {
    return bRev ? m_kLandmasses.EndIndex(pIterIdx) : m_kLandmasses.BeginIndex(pIterIdx);
}
}
namespace GameCore::Map {
inline GameCore::Map::Landmass::Instance * Landmass::Container::First(int * pIterIdx, bool bRev) {
    return bRev ? m_kLandmasses.EndIndex(pIterIdx) : m_kLandmasses.BeginIndex(pIterIdx);
}
}
namespace GameCore::Map {
inline const GameCore::Map::Landmass::Instance * Landmass::Container::Next(int * pIterIdx, bool bRev) const {
    return bRev ? m_kLandmasses.PrevIndex(pIterIdx) : m_kLandmasses.NextIndex(pIterIdx);
}
}
namespace GameCore::Map {
inline GameCore::Map::Landmass::Instance * Landmass::Container::Next(int * pIterIdx, bool bRev) {
    return bRev ? m_kLandmasses.PrevIndex(pIterIdx) : m_kLandmasses.NextIndex(pIterIdx);
}
}
namespace GameCore::Map::Landmass {
inline int Container::GetCountOfSize(int iPlotCount, bool bMustBeLand) const {
    int count = 0;
    for (auto mass : m_kLandmasses)
        if (mass.GetPlotCount() >= iPlotCount && (!bMustBeLand || !mass.IsWater())) ++count;
    return count;
}
}
