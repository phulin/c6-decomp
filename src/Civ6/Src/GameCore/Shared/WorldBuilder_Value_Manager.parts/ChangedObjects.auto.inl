#pragma once
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
namespace GameCore::WorldBuilder {
inline ChangedObjectEntry* ChangedObjects::Edit(GameCore::Player::ComponentID kID) {
    const auto it = m_kEntries.find(kID.GetBits());
    return it == m_kEntries.end() ? nullptr : &it->second;
}
}
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueEntry.inl"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Reconstruction/src/MSVC2012.inl"
namespace GameCore::WorldBuilder {
inline void ChangedObjects::Remove(GameCore::Player::ComponentID kID) {
    const auto it = m_kEntries.find(kID.GetBits());
    if (it != m_kEntries.end()) m_kEntries.erase(it);
}
}
