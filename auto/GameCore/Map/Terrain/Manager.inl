#pragma once
#include "GameCore/Map/Terrain/Manager.hpp"
#include "GameCore/Definition/Map.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Terrain/CoastalLowlandDataModel.hpp"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Map/Terrain/CoastalLowlandDataHandler.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Territory/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/XP2/Map/Instance.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Map/Territory/Instance.inl"
#include "GameCore/Player/CityID.hpp"
namespace GameCore::Map::Terrain {
inline const GameCore::Map::Terrain::CoastalLowlandDataModel & Manager::GetCoastalLowlands() const {
    return m_kCoastalLowlandData;
}
}
namespace GameCore::Map::Terrain {
inline bool Manager::IsFlooded(int plot) const {
    return GetCoastalLowlands().IsFlooded(plot);
}
}
namespace GameCore::Map::Terrain {
inline GameCore::Map::Terrain::CoastalLowlandDataHandler & Manager::EditCoastalLowlands() {
    return m_kCoastalLowlandData;
}
}
namespace GameCore::Map::Terrain {
inline GameCore::CoastalLowlandTypes Manager::GetCoastalLowlandType(int plot) const {
    return GetCoastalLowlands().GetCoastalLowlandType(plot);
}
}
namespace GameCore::Map::Terrain {
inline bool Manager::IsSubmerged(int plot) const {
    return GetCoastalLowlands().IsSubmerged(plot);
}
}
namespace GameCore::Map::Terrain {
inline void Manager::FloodCoast(CoastalLowlandTypes eLowlandType, RandomEventTypes eEvent) {
    EditCoastalLowlands().FloodCoast(eLowlandType, eEvent);
}
}
namespace GameCore::Map::Terrain {
inline void Manager::SubmergeCoast(CoastalLowlandTypes eLowlandType, RandomEventTypes eEvent) {
    EditCoastalLowlands().SubmergeCoast(eLowlandType, eEvent);
}
}
namespace GameCore::Map::Terrain {
inline void Manager::ClearCoastalFlooding(const City::Instance * pkCity) {
    EditCoastalLowlands().ClearCoastalFlooding(pkCity);
}
}
namespace GameCore::Map::Terrain {
inline void Manager::ClearCoastalFlooding(const GameCore::Player::CityID kCityID) {
    EditCoastalLowlands().ClearCoastalFlooding(kCityID);
}
}
#include "FAutoVariableAccess.inl"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/IInstance.inl"
inline void GameCore::Map::Terrain::Manager::Uninitialize() {
}
namespace GameCore::Map {
inline const GameCore::Map::Terrain::Manager & Terrain::Manager::Get(const GameCore::Map::IInstance * pkParent) {
    return *static_cast<const Terrain::Manager*>(pkParent->GetComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Map {
inline const GameCore::Map::Terrain::Manager & Terrain::Manager::Get(const GameCore::Map::IInstance & kParent) {
    return *static_cast<const Terrain::Manager*>(kParent.GetComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Map {
inline GameCore::Map::Terrain::Manager & Terrain::Manager::Edit(GameCore::Map::IInstance * pkParent) {
    return *static_cast<Terrain::Manager*>(pkParent->EditComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Map {
inline GameCore::Map::Terrain::Manager & Terrain::Manager::Edit(GameCore::Map::IInstance & kParent) {
    return *static_cast<Terrain::Manager*>(kParent.EditComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Map::Terrain {
inline const XP2::Map::Instance & Manager::GetParent() const {
    return *static_cast<const XP2::Map::Instance*>(m_pkParent);
}
}
namespace GameCore::Map::Terrain {
inline bool Manager::IsDesertInGame(NamedDesertTypes eDesert) const {
    auto current = m_aDeserts.get().begin();
    for (; current != m_aDeserts.get().end(); ++current)
        if (current->m_eDesert == eDesert) return true;
    return false;
}
}
namespace GameCore::Map::Terrain {
inline bool Manager::IsMountainInGame(NamedMountainTypes eMountain) const {
    auto current = m_aMountainRanges.get().begin();
    for (; current != m_aMountainRanges.get().end(); ++current)
        if (current->m_eMountainRange == eMountain) return true;
    return false;
}
}
