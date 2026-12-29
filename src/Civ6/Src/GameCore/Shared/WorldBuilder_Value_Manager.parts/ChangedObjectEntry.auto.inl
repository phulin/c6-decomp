#pragma once
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueEntry.inl"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Reconstruction/src/MSVC2012.inl"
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
