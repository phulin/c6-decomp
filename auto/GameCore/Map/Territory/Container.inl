#pragma once
#include "GameCore/Map/Territory/Container.hpp"
namespace GameCore::Map {
inline int Territory::Container::GetCount() const {
    return m_kTerritories.Size();
}
}
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Territory/Instance.inl"
#include "Serialization/FieldStreams.inl"
#include "ASL/StdLib/Sort.inl"
#include "GameCore/Types/Functions.hpp"
#include "RecycledIDContainer.inl"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Feature/Volcano.hpp"
#include "GameCore/Map/Generator.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Platform/Memory.hpp"
#include "RecycledIDContainer.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "GameCore/Map/Functions.hpp"
namespace GameCore::Map::Territory {
inline Container::Container(GameCore::Map::IInstance * owner)
    : IInstance(owner) {}
}
namespace GameCore::Map {
inline const GameCore::Map::Territory::Instance * Territory::Container::Get(GameCore::Map::Territory::IDType iID) const {
    return m_kTerritories.Find(iID);
}
}
namespace GameCore::Map {
inline void Territory::Container::Remove(GameCore::Map::Territory::IDType iID) {
    m_kTerritories.Remove(iID);
}
}
namespace GameCore::Map {
inline const GameCore::Map::Territory::Container & Territory::Container::Get() {
    return *static_cast<const Territory::Container*>(Map::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Map {
inline const GameCore::Map::Instance & Territory::Container::GetParent() const {
    return *static_cast<Map::Instance*>(m_pkParent);
}
}
namespace GameCore::Map {
inline const GameCore::Map::Territory::Instance * Territory::Container::First(int * pIterIdx, bool bRev) const {
    return bRev ? m_kTerritories.EndIndex(pIterIdx) : m_kTerritories.BeginIndex(pIterIdx);
}
}
namespace GameCore::Map {
inline const GameCore::Map::Territory::Instance * Territory::Container::Next(int * pIterIdx, bool bRev) const {
    return bRev ? m_kTerritories.PrevIndex(pIterIdx) : m_kTerritories.NextIndex(pIterIdx);
}
}
namespace GameCore::Map::Territory {
inline int Container::GetSizeNthSmallest(int n, bool bMustBeLand) {
    if (static_cast<int>(m_kTerritories.Size()) < n) return -1;

    eastl::vector<int> sizes;
    sizes.reserve(m_kTerritories.Size());
    const auto water = Types::GetIndex(TerrainClassTypes::TERRAIN_CLASS_WATER);
    for (const auto& territory : m_kTerritories) {
        if (bMustBeLand && territory.GetPrimaryTerrainClass() != water) continue;
        sizes.push_back(territory.GetPlotCount());
    }
    if (static_cast<int>(sizes.size()) < n) return -1;

    ASL::StdLib::Sort::sort(sizes.begin(), sizes.end(),
        // Linux XP2 RVA 0x2d1f0a0
        [](int a, int b) { return a > b; });
    return sizes[n - 1];
}
}
namespace GameCore::Map::Territory {
inline int Container::GetLandCount() const {
    const auto water = Types::GetIndex(TerrainClassTypes::TERRAIN_CLASS_WATER);
    int count = 0;
    for (auto it = m_kTerritories.Begin(); it != m_kTerritories.End(); ++it)
        if (!((*it).GetPrimaryTerrainClass() == water)) ++count;
    return count;
}
}
namespace GameCore::Map::Territory {
inline const GameCore::Map::Territory::Instance * Container::FindLargest(bool bCheckWater) const {
    const auto water = Types::GetIndex(TerrainClassTypes::TERRAIN_CLASS_WATER);
    const Instance* largest = nullptr;
    int size = 0;
    for (auto it = m_kTerritories.Begin(); it != m_kTerritories.End(); ++it) {
        const Instance& territory = *it;
        if ((territory.GetPrimaryTerrainClass() == water) != bCheckWater) continue;
        const int plots = territory.GetPlotCount();
        largest = plots > size ? &territory : largest;
        size = plots > size ? plots : size;
    }
    return largest;
}
}
namespace GameCore::Map::Territory {
inline int Container::GetCountOfSize(int iPlotCount, bool bMustBeLand) const {
    const auto water = Types::GetIndex(TerrainClassTypes::TERRAIN_CLASS_WATER);
    int count = 0;
    for (auto territory : m_kTerritories)
        if (territory.GetPlotCount() >= iPlotCount && (!bMustBeLand || territory.GetPrimaryTerrainClass() != water))
            ++count;
    return count;
}
}
namespace GameCore::Map::Territory {
inline Container::~Container() = default;
}
namespace GameCore::Map {
inline const GameCore::Map::Territory::Container & Territory::Container::Get(const GameCore::Map::IInstance * pkParent) {
    return *static_cast<const Territory::Container*>(pkParent->GetComponentByIndex(ms_uiComponentIndex));
}
}
