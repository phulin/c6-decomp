#pragma once
#include "GameCore/WorldBuilder/ValueChangedEntry.hpp"
#include "GameCore/WorldBuilder/ValueChangedEntry.inl"
namespace GameCore::WorldBuilder {
inline ValueChangedEntry::ValueChangedEntry(uint uiType) : m_kType(uiType) {}
}
