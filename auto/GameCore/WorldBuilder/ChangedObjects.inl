#pragma once
#include "GameCore/WorldBuilder/ChangedObjects.hpp"
#include "GameCore/WorldBuilder/ChangedObjectEntry.inl"
#include "GameCore/Player/ComponentID.inl"
namespace GameCore::WorldBuilder {
inline ChangedObjectEntry* ChangedObjects::Edit(GameCore::Player::ComponentID kID) {
    const auto it = m_kEntries.find(kID.GetBits());
    return it == m_kEntries.end() ? nullptr : &it->second;
}
}
#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameCore/WorldBuilder/ValueChangeHandler.inl"
#include "GameCore/WorldBuilder/ValueChangedEntry.inl"
#include "GameCore/WorldBuilder/ValueEntry.inl"
#include "Data/TypedVariantManager.hpp"
#include "GameCore/Lua/API.hpp"
#include "MSVC2012.inl"
namespace GameCore::WorldBuilder {
inline void ChangedObjects::Remove(GameCore::Player::ComponentID kID) {
    const auto it = m_kEntries.find(kID.GetBits());
    if (it != m_kEntries.end()) m_kEntries.erase(it);
}
}
