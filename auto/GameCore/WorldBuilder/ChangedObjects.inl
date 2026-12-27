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
