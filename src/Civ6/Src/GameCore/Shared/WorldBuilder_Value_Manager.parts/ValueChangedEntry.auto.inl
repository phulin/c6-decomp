#pragma once
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
namespace GameCore::WorldBuilder {
inline ValueChangedEntry::ValueChangedEntry(uint uiType) : m_kType(uiType) {}
}
