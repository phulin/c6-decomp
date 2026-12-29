#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Territory_Container.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Map_Generator.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Territory.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "au/GameCore/Map/Territory/Container.cpp.h"

namespace GameCore::Map::Territory {

const int CurrentVersion_GameCore_Map_Territory_Container = 1;

// Linux XP2 RVA 0x2d1e300
GameCore::Map::Territory::Container * Container::CreateComponent(GameCore::Map::IInstance * owner) {
    return new (Platform::GetMemBlockType(),
        C6_SRC_CORE_COMMON_MAP_GEN("Territory_Container.cpp"),
        21, 0x33, 0) Container(owner);
}

} // namespace GameCore::Map::Territory

namespace GameCore::Map {

// Linux XP2 RVA 0x2d1e5d0
GameCore::Map::Territory::Instance * Territory::Container::Get(GameCore::Map::Territory::IDType iID) {
    return m_kTerritories.Find(iID);
}

} // namespace GameCore::Map

#include "Reconstruction/inc/GameCore/Map/Functions.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2d1e290
void Territory::Container::RegisterComponent(
    const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Map::EditInstance().RegisterComponent(pszComponentID, kFunc);
}

// Linux XP2 RVA 0x2d1e8f0
void Territory::Container::Initialize(GameCore::Map::IInstance * pkParent) {
    m_pkParent = pkParent;
    m_kPlotTerritories.resize(pkParent->GetPlotCount());
    m_kPlotTerritories.assign(m_pkParent->GetPlotCount(), ~0u);
}

// Linux XP2 RVA 0x2d1e210
const GameCore::Map::Territory::Container & Territory::Container::Get(const GameCore::Map::IInstance & kParent) {
    return *static_cast<const Territory::Container*>(kParent.GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2d1e230
GameCore::Map::Territory::Container & Territory::Container::Edit() {
    return *static_cast<Territory::Container*>(Map::EditInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2d1e250
GameCore::Map::Territory::Container & Territory::Container::Edit(GameCore::Map::IInstance * pkParent) {
    return *static_cast<Territory::Container*>(pkParent->EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2d1e270
GameCore::Map::Territory::Container & Territory::Container::Edit(GameCore::Map::IInstance & kParent) {
    return *static_cast<Territory::Container*>(kParent.EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2d1e640
GameCore::Map::Territory::Instance * Territory::Container::First(int * pIterIdx, bool bRev) {
    return bRev ? m_kTerritories.EndIndex(pIterIdx) : m_kTerritories.BeginIndex(pIterIdx);
}

// Linux XP2 RVA 0x2d1e680
GameCore::Map::Territory::Instance * Territory::Container::Next(int * pIterIdx, bool bRev) {
    return bRev ? m_kTerritories.PrevIndex(pIterIdx) : m_kTerritories.NextIndex(pIterIdx);
}

} // namespace GameCore::Map

namespace GameCore::Map::Territory {

// Linux XP2 RVA 0x2d1e5e0
GameCore::Map::Territory::Instance * Container::Add() {
    Instance* entry = nullptr;
    const auto id = m_kTerritories.Add(&entry);
    entry->SetID(id);
    return entry;
}

// Linux XP2 RVA 0x2d1e940
void Container::Uninitialize() {
    m_kTerritories.Clear();
    m_kPlotTerritories.clear();
    m_kPlotTerritories.clear();
}

// Linux XP2 RVA 0x2d1e970
void Container::Reset() {
    m_kPlotTerritories.resize(m_pkParent->GetPlotCount());
    m_kPlotTerritories.assign(m_pkParent->GetPlotCount(), ~0u);
    m_kTerritories.Clear();
}

// Linux XP2 RVA 0x2d1ea50
const GameCore::Map::Territory::Instance * Container::GetAtPlot(int iPlotIndex) const {
    if (unsigned(iPlotIndex) >= m_kPlotTerritories.size()) return nullptr;
    const auto id = m_kPlotTerritories[iPlotIndex];
    if (id != ~0u) return m_kTerritories.Find(id);
    return nullptr;
}

// Linux XP2 RVA 0x2d1eaa0
const GameCore::Map::Territory::Instance * Container::GetAtPlot(const GameCore::PlotCoord & kLocation) const {
    return GetAtPlot(GetParent().GetPlotIndex(kLocation));
}

// Linux XP2 RVA 0x2d1ead0
GameCore::Map::Territory::Instance * Container::EditAtPlot(int iPlotIndex) {
    if (unsigned(iPlotIndex) >= m_kPlotTerritories.size()) return nullptr;
    const auto id = m_kPlotTerritories[iPlotIndex];
    if (id != ~0u) return m_kTerritories.Find(id);
    return nullptr;
}

// Linux XP2 RVA 0x2d1eb20
GameCore::Map::Territory::Instance * Container::EditAtPlot(const GameCore::PlotCoord & kLocation) {
    return EditAtPlot(GetParent().GetPlotIndex(kLocation));
}

// Linux XP2 RVA 0x2d1eb50
void Container::SetAtPlot(int iPlotIndex, GameCore::Map::Territory::Instance * pkInstance) {
    if (unsigned(iPlotIndex) < m_kPlotTerritories.size())
        m_kPlotTerritories[iPlotIndex] = pkInstance->GetID();
}

// Linux XP2 RVA 0x2d1eb90
void Container::SetAtPlot(const GameCore::PlotCoord & kLocation, GameCore::Map::Territory::Instance * pkInstance) {
    SetAtPlot(GetParent().GetPlotIndex(kLocation), pkInstance);
}

// Linux XP2 RVA 0x2d1ea10
bool Container::Write(Serialization::OStream& out) const {
    out << CurrentVersion_GameCore_Map_Territory_Container;
    out << m_kTerritories;
    out << m_kPlotTerritories;
    return true;
}

// Linux XP2 RVA 0x2d1e9d0
bool Container::Read(Serialization::IStream& in, unsigned) {
    int version;
    in >> version;
    in >> m_kTerritories;
    in >> m_kPlotTerritories;
    return true;
}

} // namespace GameCore::Map::Territory

namespace GameCore::Map::Territory {

uint Container::ms_uiComponentIndex = ~0u;

} // namespace GameCore::Map::Territory

namespace GameCore::Map {

// Linux XP2 RVA 0x2d1e1d0
const GameCore::Map::Territory::Container & Territory::Container::Get() {
    return *static_cast<const Territory::Container*>(Map::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2d1e1f0
const GameCore::Map::Territory::Container & Territory::Container::Get(const GameCore::Map::IInstance * pkParent) {
    return *static_cast<const Territory::Container*>(pkParent->GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2d1e5c0
const GameCore::Map::Territory::Instance * Territory::Container::Get(GameCore::Map::Territory::IDType iID) const {
    return m_kTerritories.Find(iID);
}

// Linux XP2 RVA 0x2d1e610
void Territory::Container::Remove(GameCore::Map::Territory::IDType iID) {
    m_kTerritories.Remove(iID);
}

// Linux XP2 RVA 0x2d1e620
const GameCore::Map::Territory::Instance * Territory::Container::First(int * pIterIdx, bool bRev) const {
    return bRev ? m_kTerritories.EndIndex(pIterIdx) : m_kTerritories.BeginIndex(pIterIdx);
}

// Linux XP2 RVA 0x2d1e660
const GameCore::Map::Territory::Instance * Territory::Container::Next(int * pIterIdx, bool bRev) const {
    return bRev ? m_kTerritories.PrevIndex(pIterIdx) : m_kTerritories.NextIndex(pIterIdx);
}

} // namespace GameCore::Map

namespace GameCore::Map::Territory {

// Linux XP2 RVA 0x2d1e430
int Container::GetLandCount() const {
    const auto water = Types::GetIndex(TerrainClassTypes::TERRAIN_CLASS_WATER);
    int count = 0;
    for (auto it = m_kTerritories.Begin(); it != m_kTerritories.End(); ++it)
        if (!((*it).GetPrimaryTerrainClass() == water)) ++count;
    return count;
}

// Linux XP2 RVA 0x2d1e4e0
int Container::GetCountOfSize(int iPlotCount, bool bMustBeLand) const {
    const auto water = Types::GetIndex(TerrainClassTypes::TERRAIN_CLASS_WATER);
    int count = 0;
    for (auto territory : m_kTerritories)
        if (territory.GetPlotCount() >= iPlotCount && (!bMustBeLand || territory.GetPrimaryTerrainClass() != water))
            ++count;
    return count;
}

// Linux XP2 RVA 0x2d1e6a0
const GameCore::Map::Territory::Instance * Container::FindLargest(bool bCheckWater) const {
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

// Linux XP2 RVA 0x2d1e770
int Container::GetSizeNthSmallest(int n, bool bMustBeLand) {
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

} // namespace GameCore::Map::Territory
