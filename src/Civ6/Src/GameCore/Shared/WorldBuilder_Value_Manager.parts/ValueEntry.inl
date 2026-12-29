#pragma once

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"

namespace GameCore::WorldBuilder {

// Linux XP2 RVA 0x2d40330
inline const Data::TypedVariant& ValueEntry::GetValue() const { return m_kValue; }

// Linux XP2 RVA 0x2d5cc00
inline bool ValueEntry::IsValid() const { return m_bIsValid; }

// Linux XP2 RVA 0x2d66fa0
inline const char* ValueEntry::GetName() const { return m_szName.c_str(); }

} // namespace GameCore::WorldBuilder
