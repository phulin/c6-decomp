#pragma once

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueEntry.inl"

namespace GameCore::WorldBuilder {

// Linux XP2 RVA 0x2d75630
inline ValueEntry& ValueChangedEntry::EditOriginal() { return m_kOriginal; }

// Linux XP2 RVA 0x2d75640
inline const ValueEntry& ValueChangedEntry::GetCurrent() const { return m_kChanged.IsValid() ? m_kChanged : m_kOriginal; }

// Linux XP2 RVA 0x2d75670
inline ValueEntry& ValueChangedEntry::EditChanged() { return m_kChanged; }

// Linux XP2 RVA 0x2d5cbf0
inline const ValueEntry& ValueChangedEntry::GetChanged() const { return m_kChanged; }

// Linux XP2 RVA 0x2d66f80
inline uint ValueChangedEntry::GetType() const { return m_kType; }

// Linux XP2 RVA 0x2d66f90
inline const ValueEntry& ValueChangedEntry::GetOriginal() const { return m_kOriginal; }

} // namespace GameCore::WorldBuilder
