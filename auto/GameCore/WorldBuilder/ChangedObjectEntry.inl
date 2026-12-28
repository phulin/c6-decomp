#pragma once
#include "GameCore/WorldBuilder/ChangedObjectEntry.hpp"
#include "GameCore/WorldBuilder/ChangedObjects.hpp"
#include "GameCore/WorldBuilder/ChangedObjectEntry.inl"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameCore/WorldBuilder/ValueChangeHandler.inl"
#include "GameCore/WorldBuilder/ValueChangedEntry.inl"
#include "GameCore/WorldBuilder/ValueEntry.inl"
#include "Data/TypedVariantManager.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Lua/API.hpp"
#include "MSVC2012.inl"
namespace GameCore::WorldBuilder {
inline ChangedObjectEntry& ChangedObjectEntry::operator=(ChangedObjectEntry&& rhs) {
    m_kID = rhs.m_kID;
    m_kValueEdits = std::move(rhs.m_kValueEdits);
    return *this;
}
}
namespace GameCore::WorldBuilder {
inline ChangedObjectEntry::ChangedObjectEntry(GameCore::Player::ComponentID kID) : m_kID(kID) {}
}
namespace GameCore::WorldBuilder {
inline const ValueChangedEntry* ChangedObjectEntry::Find(uint uiType, const char* pszName) const {
    if (pszName) {
        for (auto& entry : m_kValueEdits) {
            if (entry.GetType() == uiType && Platform::strcmp(entry.GetOriginal().GetName(), pszName) == 0) return &entry;
        }
    }
    return nullptr;
}
}
namespace GameCore::WorldBuilder {
inline ValueChangedEntry* ChangedObjectEntry::Edit(uint uiType) {
    for (auto& entry : m_kValueEdits) {
        if (entry.GetType() == uiType) return &entry;
    }
    return nullptr;
}
}
