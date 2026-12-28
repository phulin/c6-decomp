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
