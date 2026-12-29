#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x278a6a0
inline GameCore::PlayerTypes Instance::GetOwner() const {
    return m_kVariants.m_eOwner;
}

} // namespace GameCore::Cache::Unit
