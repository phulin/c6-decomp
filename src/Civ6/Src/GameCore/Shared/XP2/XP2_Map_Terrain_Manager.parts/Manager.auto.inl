#pragma once
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Territory.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Target/Target_Map_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Territory.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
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
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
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
