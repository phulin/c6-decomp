#include "GameCore/Player/ComponentID.inl"
#include "FAutoVariableAccess.inl"
#include "Serialization/FieldStreams.inl"
#include "GameCore/Map/Terrain/Manager.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Feature/Volcano.hpp"
#include "GameCore/Map/Generator.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Reflection/CoastalLowLand1.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Map/Terrain/CoastalLowlandDataModel.hpp"
#include "GameCore/Map/Territory/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/XP2/Map/Instance.hpp"
#include "Platform/Memory.hpp"
#include "RecycledIDContainer.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2df0110
void GameCore::Map::Terrain::Manager::Uninitialize() {
}

namespace GameCore::Map::Terrain {

const int Manager_CurrentVersion = 6;

// Linux XP2 RVA 0x2df1410
static bool IsNamedTerritoryInList(
    const eastl::vector<NamedTerritory, eastl::allocator>& list, int type) {
    const auto* current = list.begin();
    const auto* end = list.end();
    while (current != end) {
        if (current->m_eNamedTerritory == type) return true;
        ++current;
    }
    return false;
}

// Linux XP2 RVA 0x21d5420
const GameCore::Map::Terrain::CoastalLowlandDataModel & Manager::GetCoastalLowlands() const {
    return m_kCoastalLowlandData;
}

// Linux XP2 RVA 0x285fb80
bool Manager::IsFlooded(int plot) const {
    return GetCoastalLowlands().IsFlooded(plot);
}

// Linux XP2 RVA 0x285fc60
GameCore::Map::Terrain::CoastalLowlandDataHandler & Manager::EditCoastalLowlands() {
    return m_kCoastalLowlandData;
}

// Linux XP2 RVA 0x2861e60
GameCore::CoastalLowlandTypes Manager::GetCoastalLowlandType(int plot) const {
    return GetCoastalLowlands().GetCoastalLowlandType(plot);
}

// Linux XP2 RVA 0x2861e80
bool Manager::IsSubmerged(int plot) const {
    return GetCoastalLowlands().IsSubmerged(plot);
}

// Linux XP2 RVA 0x2dedb50
GameCore::Map::Terrain::Manager * Manager::CreateComponent(GameCore::Map::IInstance * parent) {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.cpp",
        280, 0x33, 0) Manager(parent);
}

// Linux XP2 RVA 0x2df0120
void Manager::Reset() {
    m_aDeserts.edit().clear();
    m_aMountainRanges.edit().clear();
    m_aNamedLakes.edit().clear();
    m_aNamedOceans.edit().clear();
    m_aNamedSeas.edit().clear();
}

} // namespace GameCore::Map::Terrain

#include "GameCore/Map/Functions.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2deda20
const GameCore::Map::Terrain::Manager & Terrain::Manager::Get() {
    return *static_cast<const Terrain::Manager*>(Map::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2deda40
const GameCore::Map::Terrain::Manager & Terrain::Manager::Get(const GameCore::Map::IInstance * pkParent) {
    return *static_cast<const Terrain::Manager*>(pkParent->GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2deda60
const GameCore::Map::Terrain::Manager & Terrain::Manager::Get(const GameCore::Map::IInstance & kParent) {
    return *static_cast<const Terrain::Manager*>(kParent.GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2deda80
GameCore::Map::Terrain::Manager & Terrain::Manager::Edit() {
    return *static_cast<Terrain::Manager*>(Map::EditInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2dedaa0
GameCore::Map::Terrain::Manager & Terrain::Manager::Edit(GameCore::Map::IInstance * pkParent) {
    return *static_cast<Terrain::Manager*>(pkParent->EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2dedac0
GameCore::Map::Terrain::Manager & Terrain::Manager::Edit(GameCore::Map::IInstance & kParent) {
    return *static_cast<Terrain::Manager*>(kParent.EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2df0100
void Terrain::Manager::Initialize(GameCore::Map::IInstance * pkParent) {
    m_pkParent = pkParent;
    Reset();
}

} // namespace GameCore::Map

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2df2770
const XP2::Map::Instance & Manager::GetParent() const {
    return *static_cast<const XP2::Map::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x2974540
void Manager::FloodCoast(CoastalLowlandTypes eLowlandType, RandomEventTypes eEvent) {
    EditCoastalLowlands().FloodCoast(eLowlandType, eEvent);
}

// Linux XP2 RVA 0x2974560
void Manager::SubmergeCoast(CoastalLowlandTypes eLowlandType, RandomEventTypes eEvent) {
    EditCoastalLowlands().SubmergeCoast(eLowlandType, eEvent);
}

// Linux XP2 RVA 0x2bd7ac0
void Manager::ClearCoastalFlooding(const City::Instance * pkCity) {
    EditCoastalLowlands().ClearCoastalFlooding(pkCity);
}

// Linux XP2 RVA 0x2ccea80
void Manager::ClearCoastalFlooding(const GameCore::Player::CityID kCityID) {
    EditCoastalLowlands().ClearCoastalFlooding(kCityID);
}

// Linux XP2 RVA 0x2df1220
bool Manager::IsDesertInGame(NamedDesertTypes eDesert) const {
    auto current = m_aDeserts.get().begin();
    for (; current != m_aDeserts.get().end(); ++current)
        if (current->m_eDesert == eDesert) return true;
    return false;
}

// Linux XP2 RVA 0x2df1380
bool Manager::IsMountainInGame(NamedMountainTypes eMountain) const {
    auto current = m_aMountainRanges.get().begin();
    for (; current != m_aMountainRanges.get().end(); ++current)
        if (current->m_eMountainRange == eMountain) return true;
    return false;
}

// Linux XP2 RVA 0x2df13e0
bool Manager::IsLakeInGame(NamedLakeTypes eLake) const {
    return IsNamedTerritoryInList(m_aNamedLakes.get(), static_cast<int>(eLake));
}

// Linux XP2 RVA 0x2df13f0
bool Manager::IsOceanInGame(NamedOceanTypes eOcean) const {
    return IsNamedTerritoryInList(m_aNamedOceans.get(), static_cast<int>(eOcean));
}

// Linux XP2 RVA 0x2df1400
bool Manager::IsSeaInGame(NamedSeaTypes eSea) const {
    return IsNamedTerritoryInList(m_aNamedSeas.get(), static_cast<int>(eSea));
}

// Linux XP2 RVA 0x2df1450
bool Manager::FillCache(int plot, Reflection::CoastalLowLand1* out) const {
    if (!out) return false;
    const auto* lowland = GetCoastalLowlands().GetCoastalLowLand(plot);
    if (!lowland) return false;
    *out = *lowland;
    return true;
}

// Linux XP2 RVA 0x2df02b0
bool Manager::Write(Serialization::OStream& out) const {
    out << Manager_CurrentVersion;
    out << m_kCoastalLowlandData.GetList();
    out << m_aDeserts;
    out << m_aMountainRanges;
    out << m_aNamedLakes;
    out << m_aNamedOceans;
    out << m_aNamedSeas;
    return true;
}

} // namespace GameCore::Map::Terrain
